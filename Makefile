# =============================================================================
#  ZenitUI — Makefile frontend for CMake
#
#  This Makefile contains NO build logic. It delegates every step to CMake
#  in $(BUILD_DIR). Target names are preserved from the legacy Makefile so
#  the developer workflow is unchanged.
# =============================================================================

TEXT_BACKEND ?= full
BUILD_DIR    ?= build

BUILD_TYPE   ?= Release
CMAKE        ?= cmake
BACKEND      ?= raylib
FORCE_CONFIG ?= 0

WEB_BUILD_DIR ?= $(BUILD_DIR)/web
WEB_BACKEND   ?= sdl3_opengl
WEB_PORT      ?= 5173
EMCMAKE       ?= emcmake

ifeq ($(OS),Windows_NT)
  PYTHON ?= python
else
  PYTHON ?= python3
endif

ifeq ($(OS),Windows_NT)
  EXE   := .exe
  NPROC := $(NUMBER_OF_PROCESSORS)
else
  EXE   :=
  NPROC := $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
endif

JOBS       ?= $(NPROC)
CTEST_JOBS ?= 1

ifeq ($(VERBOSE),1)
  CTEST_VERBOSE_FLAGS := -V
else
  CTEST_VERBOSE_FLAGS := --output-on-failure
endif
CTEST_FLAGS := $(CTEST_VERBOSE_FLAGS) --no-tests=error

ifdef BUILD
  BUILD_TYPE := $(if $(filter debug,$(BUILD)),Debug,Release)
endif

# Prefer Ninja: fast, single-config, deterministic output paths.
ifneq ($(shell command -v ninja 2>/dev/null),)
  CMAKE_GEN := -G Ninja
endif

CMAKE_FLAGS := $(CMAKE_GEN) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DZENITUI_TEXT_BACKEND=$(TEXT_BACKEND) -Wno-deprecated
BUILD_CMD   := $(CMAKE) --build $(BUILD_DIR) --parallel $(JOBS)

# --- Compiler forwarding ------------------------------------------------
# GNU Make defines built-in defaults (CC=cc, CXX=g++), so check $(origin ...).
ifneq ($(filter command line environment environment override,$(origin CC)),)
  ZENITUI_CC := $(CC)
endif
ifneq ($(filter command line environment environment override,$(origin CXX)),)
  ZENITUI_CXX := $(CXX)
endif

ifdef ZENITUI_USE_MINGW
  ZENITUI_CC  := gcc
  ZENITUI_CXX := g++
endif

# Pair C compiler automatically when only CXX is passed.
ifeq ($(ZENITUI_CC),)
  ifeq ($(ZENITUI_CXX),g++)
    ZENITUI_CC := gcc
  else ifeq ($(ZENITUI_CXX),clang++)
    ZENITUI_CC := clang
  endif
endif

# On Windows outside a Visual Studio Developer Prompt, avoid CMake+Ninja
# picking an uninitialized cl.exe when MinGW gcc/g++ are on PATH.
ifeq ($(OS),Windows_NT)
  ifeq ($(ZENITUI_CC),)
    ifeq ($(ZENITUI_CXX),)
      ifeq ($(VSINSTALLDIR),)
        ifneq ($(shell command -v gcc 2>/dev/null),)
          ZENITUI_CC  := gcc
          ZENITUI_CXX := g++
        endif
      endif
    endif
  endif
endif

ifneq ($(ZENITUI_CC),)
  CMAKE_FLAGS += -DCMAKE_C_COMPILER=$(ZENITUI_CC)
endif
ifneq ($(ZENITUI_CXX),)
  CMAKE_FLAGS += -DCMAKE_CXX_COMPILER=$(ZENITUI_CXX)
endif
ZENITUI_COMPILER := $(if $(ZENITUI_CC)$(ZENITUI_CXX),$(ZENITUI_CC):$(ZENITUI_CXX),default)
COMPILER_MARKER  := $(BUILD_DIR)/.compiler
CONFIG_MARKER    := $(BUILD_DIR)/.config

# Wipe $(BUILD_DIR) when the compiler changes, then record the new one.
define ensure_compiler
	@mkdir -p $(BUILD_DIR)
	@if [ -f $(COMPILER_MARKER) ] && [ "$$(cat $(COMPILER_MARKER))" != "$(ZENITUI_COMPILER)" ]; then \
	    echo "[make] Compiler changed -> wiping $(BUILD_DIR)"; \
	    rm -rf $(BUILD_DIR); \
	    mkdir -p $(BUILD_DIR); \
	fi
	@echo "$(ZENITUI_COMPILER)" > $(COMPILER_MARKER)
endef

# Configure only when cache is missing or requested options changed.
# Ninja still auto-reconfigures whenever any CMakeLists.txt is edited.
define configure
	$(call ensure_compiler)
	@WANT_CFG="$(BUILD_TYPE)|$(ZENITUI_COMPILER)|$(TEXT_BACKEND)|$(1)"; \
	if [ "$(FORCE_CONFIG)" = "1" ] || [ ! -f "$(BUILD_DIR)/CMakeCache.txt" ] || [ ! -f "$(CONFIG_MARKER)" ] || [ "$$(cat $(CONFIG_MARKER))" != "$$WANT_CFG" ]; then \
	    $(CMAKE) -S . -B $(BUILD_DIR) $(CMAKE_FLAGS) $(1) && \
	    printf '%s' "$$WANT_CFG" > $(CONFIG_MARKER); \
	fi
endef

WEB_CMAKE_FLAGS   := $(CMAKE_GEN) -DCMAKE_BUILD_TYPE=$(BUILD_TYPE) -DZENITUI_TEXT_BACKEND=$(TEXT_BACKEND) -Wno-deprecated
WEB_BUILD_CMD     := $(CMAKE) --build $(WEB_BUILD_DIR) --parallel $(JOBS)
WEB_CONFIG_MARKER := $(WEB_BUILD_DIR)/.config

define configure_web
	@mkdir -p $(WEB_BUILD_DIR)
	@WANT_CFG="$(BUILD_TYPE)|$(TEXT_BACKEND)|$(1)"; \
	if [ "$(FORCE_CONFIG)" = "1" ] || [ ! -f "$(WEB_BUILD_DIR)/CMakeCache.txt" ] || [ ! -f "$(WEB_CONFIG_MARKER)" ] || [ "$$(cat $(WEB_CONFIG_MARKER))" != "$$WANT_CFG" ]; then \
	    $(EMCMAKE) $(CMAKE) -S . -B $(WEB_BUILD_DIR) $(WEB_CMAKE_FLAGS) $(1) && \
	    printf '%s' "$$WANT_CFG" > $(WEB_CONFIG_MARKER); \
	fi
endef

# --- Targets -----------------------------------------------------------------
all: libzenit tests

libzenit:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target ZenitUI

tests:
	$(call configure,-DZENITUI_BUILD_TESTS=ON -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target ZenitTests

test: tests
	@ctest --test-dir $(BUILD_DIR) -j$(CTEST_JOBS) -Q || \
	    (ctest --test-dir $(BUILD_DIR) --rerun-failed --output-on-failure; exit 1)
	@echo "All tests passed (TEXT_BACKEND=$(TEXT_BACKEND))"

test-verbose: tests
	@ctest --test-dir $(BUILD_DIR) $(CTEST_FLAGS) -j$(CTEST_JOBS)

examples:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=ON -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_EXAMPLES_BACKEND=$(BACKEND) -DZENITUI_DEMO_BACKEND=$(BACKEND) -DZENITUI_BACKENDS="")
	@$(BUILD_CMD)

run-%:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=ON -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_EXAMPLES_BACKEND=$(BACKEND) -DZENITUI_DEMO_BACKEND=$(BACKEND) -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target $*
	@./$(BUILD_DIR)/examples/bin/$*/main$(EXE)

bench:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=ON -DZENITUI_BENCH_BACKEND="" -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target ZenitBenchmarks

bench-run: bench
	@./$(BUILD_DIR)/benchmarks/bin/bench$(EXE)

bench-backend:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=ON -DZENITUI_BENCH_BACKEND=$(BACKEND) -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target ZenitBenchmarksBackend

bench-backend-run: bench-backend
	@./$(BUILD_DIR)/benchmarks/bin/bench_$(BACKEND)$(EXE)

bench-update: bench
	@./$(BUILD_DIR)/benchmarks/bin/bench$(EXE) --update

clean:
	rm -rf $(BUILD_DIR) obj bin lib examples/bin benchmarks/bin dist

rebuild: clean all

dist:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_INSTALL=ON -DZENITUI_BACKENDS="")
	@$(BUILD_CMD)
	@rm -rf "$(CURDIR)/dist/$(TEXT_BACKEND)"
	@$(CMAKE) --install $(BUILD_DIR) --prefix "$(CURDIR)/dist/$(TEXT_BACKEND)"
	@echo "Installed ZenitUI ($(TEXT_BACKEND)) -> dist/$(TEXT_BACKEND)"

dist-all:
	@$(MAKE) dist TEXT_BACKEND=full
	@$(MAKE) dist TEXT_BACKEND=lite

docgen:
	$(call configure,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=OFF -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_BACKENDS="")
	@$(BUILD_CMD) --target zenit_docgen
	@./$(BUILD_DIR)/zenit_docgen$(EXE) $(BUILD_DIR)/docs

docs: docgen
	cmake -DWEB_DEMOS_DIR="$(CURDIR)/$(WEB_BUILD_DIR)/examples/bin" -P docs/gen_examples.cmake
	cmake -P docs/gen_backends.cmake
	doxygen Doxyfile
	@if [ -d "$(WEB_BUILD_DIR)/examples/bin" ]; then \
	    rm -rf "$(BUILD_DIR)/docs/html/demos"; \
	    mkdir -p "$(BUILD_DIR)/docs/html/demos"; \
	    cp -r "$(WEB_BUILD_DIR)/examples/bin/." "$(BUILD_DIR)/docs/html/demos/"; \
	    echo "[docs] Embedded WebAssembly demos -> $(BUILD_DIR)/docs/html/demos/"; \
	fi

docs-web:
	@$(MAKE) web-examples
	@$(MAKE) docs

docs-serve:
	@echo "Serving $(BUILD_DIR)/docs/html on http://127.0.0.1:$(WEB_PORT)/"
	@$(PYTHON) -m http.server $(WEB_PORT) --bind 127.0.0.1 --directory $(BUILD_DIR)/docs/html

shaders:
	cmake -P tools/compile_shaders.cmake

web-examples:
	$(call configure_web,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=ON -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_INSTALL=OFF -DZENITUI_EXAMPLES_BACKEND=$(WEB_BACKEND) -DZENITUI_DEMO_BACKEND=$(WEB_BACKEND) -DZENITUI_BACKENDS="")
	@$(WEB_BUILD_CMD)

web-build-%:
	$(call configure_web,-DZENITUI_BUILD_TESTS=OFF -DZENITUI_BUILD_EXAMPLES=ON -DZENITUI_BUILD_BENCHMARKS=OFF -DZENITUI_INSTALL=OFF -DZENITUI_EXAMPLES_BACKEND=$(WEB_BACKEND) -DZENITUI_DEMO_BACKEND=$(WEB_BACKEND) -DZENITUI_BACKENDS="")
	@$(WEB_BUILD_CMD) --target $*

web-serve:
	@echo "Serving $(WEB_BUILD_DIR)/examples/bin on http://127.0.0.1:$(WEB_PORT)/"
	@$(PYTHON) -m http.server $(WEB_PORT) --bind 127.0.0.1 --directory $(WEB_BUILD_DIR)/examples/bin

web-run-%: web-build-%
	@echo "Open http://127.0.0.1:$(WEB_PORT)/$*/ (Ctrl+C to stop)"
	@$(PYTHON) -m http.server $(WEB_PORT) --bind 127.0.0.1 --directory $(WEB_BUILD_DIR)/examples/bin

web-clean:
	rm -rf $(WEB_BUILD_DIR)

.PHONY: all libzenit tests test-verbose test examples run-% bench bench-run bench-backend bench-backend-run bench-update clean rebuild dist dist-all docgen docs docs-web docs-serve shaders web-examples web-build-% web-run-% web-serve web-clean