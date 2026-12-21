# Generates build/docs/generated_examples.dox from examples/*/
# Run via: cmake -P docs/gen_examples.cmake

get_filename_component(ROOT_DIR "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
set(EXAMPLES_DIR "${ROOT_DIR}/examples")
set(OUT_DIR "${ROOT_DIR}/build/docs")
set(OUT_FILE "${OUT_DIR}/generated_examples.dox")
if(NOT DEFINED WEB_DEMOS_DIR)
    set(WEB_DEMOS_DIR "${ROOT_DIR}/build/web/examples/bin")
endif()

set(DEMO_HTML_TEMPLATE [=[
\htmlonly
<div class="zenit-demo-card" data-demo-url="demos/@ENTRY@/index.html">
  <style>
    .zenit-demo-card {
      margin: 1rem 0 1.5rem;
      border: 1px solid var(--separator-color, #2d3343);
      border-radius: var(--border-radius-medium, 8px);
      overflow: hidden;
      background: var(--page-background-color, #11131a);
    }
    .zenit-demo-bar {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 0.75rem;
      padding: 0.5rem 0.85rem;
      border-bottom: 1px solid var(--separator-color, #2d3343);
      background: var(--code-background, #181b24);
      font-size: 0.85rem;
    }
    .zenit-demo-title {
      display: flex;
      align-items: center;
      gap: 0.5rem;
      font-weight: 600;
    }
    .zenit-demo-badge {
      font-size: 0.72rem;
      font-weight: 600;
      padding: 0.12rem 0.45rem;
      border-radius: 999px;
      background: var(--primary-color, #3b82f6);
      color: #ffffff;
    }
    .zenit-demo-actions {
      display: flex;
      align-items: center;
      gap: 0.45rem;
    }
    .zenit-demo-btn {
      cursor: pointer;
      border: 1px solid var(--separator-color, #333b4f);
      background: transparent;
      color: inherit;
      padding: 0.25rem 0.65rem;
      border-radius: 6px;
      font-size: 0.8rem;
      text-decoration: none;
      line-height: 1.4;
    }
    .zenit-demo-btn:hover {
      border-color: var(--primary-color, #3b82f6);
    }
    .zenit-demo-btn-primary {
      background: var(--primary-color, #3b82f6);
      border-color: var(--primary-color, #3b82f6);
      color: #ffffff;
      font-weight: 600;
      padding: 0.55rem 1.2rem;
      font-size: 0.92rem;
    }
    .zenit-demo-stage {
      position: relative;
      width: 100%;
      aspect-ratio: 16 / 10;
      min-height: 460px;
      max-height: 760px;
      background: #0f1117;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 0.65rem;
      color: #c9d1e0;
      text-align: center;
      padding: 1rem;
      box-sizing: border-box;
    }
    .zenit-demo-stage iframe {
      position: absolute;
      inset: 0;
      width: 100%;
      height: 100%;
      border: 0;
      display: block;
    }
    .zenit-demo-hint {
      font-size: 0.8rem;
      opacity: 0.72;
      max-width: 420px;
    }
    .zenit-demo-hidden { display: none !important; }
  </style>
  <div class="zenit-demo-bar">
    <div class="zenit-demo-title">
      <span class="zenit-demo-badge">WebGL 2</span>
      <span>Live Demo &mdash; @ENTRY@</span>
    </div>
    <div class="zenit-demo-actions">
      <button type="button" class="zenit-demo-btn zenit-demo-reload zenit-demo-hidden">Reload</button>
      <button type="button" class="zenit-demo-btn zenit-demo-stop zenit-demo-hidden">Stop</button>
      <a class="zenit-demo-btn" href="demos/@ENTRY@/index.html" target="_blank" rel="noopener">Fullscreen &#8599;</a>
    </div>
  </div>
  <div class="zenit-demo-stage">
    <button type="button" class="zenit-demo-btn zenit-demo-btn-primary zenit-demo-launch">&#9654; Launch Live Demo</button>
    <div class="zenit-demo-hint">Runs the real C++ example compiled to WebAssembly + WebGL 2. Loaded on demand.</div>
  </div>
  <script>
    (function () {
      var card = document.currentScript.parentElement;
      var url = card.getAttribute('data-demo-url');
      var stage = card.querySelector('.zenit-demo-stage');
      var launchBtn = card.querySelector('.zenit-demo-launch');
      var hint = card.querySelector('.zenit-demo-hint');
      var reloadBtn = card.querySelector('.zenit-demo-reload');
      var stopBtn = card.querySelector('.zenit-demo-stop');
      var iframe = null;

      function mount() {
        if (window.location.protocol === 'file:') {
          hint.textContent = 'WebAssembly demos require HTTP(S). Serve the docs locally with: make docs-serve';
          return;
        }
        if (iframe) iframe.remove();
        iframe = document.createElement('iframe');
        iframe.src = url;
        iframe.allowFullscreen = true;
        iframe.title = '@ENTRY@ live demo';
        launchBtn.classList.add('zenit-demo-hidden');
        hint.classList.add('zenit-demo-hidden');
        reloadBtn.classList.remove('zenit-demo-hidden');
        stopBtn.classList.remove('zenit-demo-hidden');
        stage.appendChild(iframe);
        iframe.addEventListener('load', function () {
          try { iframe.contentWindow.focus(); } catch (e) {}
        });
      }

      function unmount() {
        if (iframe) { iframe.remove(); iframe = null; }
        launchBtn.classList.remove('zenit-demo-hidden');
        hint.classList.remove('zenit-demo-hidden');
        reloadBtn.classList.add('zenit-demo-hidden');
        stopBtn.classList.add('zenit-demo-hidden');
      }

      launchBtn.addEventListener('click', mount);
      reloadBtn.addEventListener('click', mount);
      stopBtn.addEventListener('click', unmount);
    })();
  </script>
</div>
\endhtmlonly
]=])

file(MAKE_DIRECTORY "${OUT_DIR}")

file(GLOB entries RELATIVE "${EXAMPLES_DIR}" "${EXAMPLES_DIR}/*")
list(SORT entries)

set(out "/* Auto-generated by docs/gen_examples.cmake — do not edit manually. */\n\n")
set(group_names "")

foreach(entry IN LISTS entries)
    set(dir "${EXAMPLES_DIR}/${entry}")

    if(NOT IS_DIRECTORY "${dir}" OR NOT EXISTS "${dir}/main.cpp")
        continue()
    endif()

    # Read optional metadata from the top of main.cpp:
    # // @doc   Short description of the example
    # // @group grp_widgets grp_core
    file(READ "${dir}/main.cpp" head LIMIT 1024)
    string(REPLACE "\r\n" "\n" head "${head}")

    set(desc "")
    string(REGEX MATCH "(^|\n)[ \t]*//[ \t]*@doc[ \t]+([^\n]+)" _m_desc "${head}")

    if(_m_desc)
        string(STRIP "${CMAKE_MATCH_2}" desc)
    else()
        string(REGEX MATCH "(^|\n)[ \t]*\\*[ \t]*\\\\brief[ \t]+([^\n]+)" _m_brief "${head}")
        if(_m_brief)
            string(STRIP "${CMAKE_MATCH_2}" desc)
        endif()
    endif()

    if(desc STREQUAL "")
        set(desc "Example from `examples/${entry}/`.")
    else()
        string(REGEX REPLACE "`([^`]*)`" "<tt>\\1</tt>" desc "${desc}")
        string(REPLACE "#" "\\#" desc "${desc}")
        string(REPLACE "@" "&#64;" desc "${desc}")
    endif()

    string(REGEX MATCH "(^|\n)[ \t]*//[ \t]*@group[ \t]+([^\n]+)" _m_grp "${head}")

    if(_m_grp)
        string(STRIP "${CMAKE_MATCH_2}" grp_raw)
        string(REGEX REPLACE "[ ,]+" ";" grp_list "${grp_raw}")

        foreach(g IN LISTS grp_list)
            list(APPEND group_names "${g}")
            string(APPEND group_items_${g} " * - \\ref ${entry}/main.cpp \"${entry}\" — ${desc}\n")
        endforeach()
    endif()

    # Collect sibling source/style/markup/shader files in the same folder
    file(GLOB files RELATIVE "${dir}" "${dir}/*")
    list(SORT files)

    set(extra_blocks "")

    foreach(f IN LISTS files)
        if(IS_DIRECTORY "${dir}/${f}" OR f STREQUAL "main.cpp" OR f STREQUAL "CMakeLists.txt")
            continue()
        endif()

        get_filename_component(ext "${f}" LAST_EXT)
        string(TOLOWER "${ext}" ext)

        if(ext MATCHES "^\\.(hpp|h|cpp)$")
            string(APPEND extra_blocks " *\n * ### ${f}\n * \\include ${entry}/${f}\n")
        elseif(ext MATCHES "^\\.(zstyle|zm|fs|vs|glsl|hlsl)$")
            string(APPEND extra_blocks " *\n * ### ${f}\n * \\verbinclude ${entry}/${f}\n")
        endif()
    endforeach()

    string(APPEND out "/** \\example ${entry}/main.cpp\n")
    string(APPEND out " * \\details\n")
    string(APPEND out " * ${desc}\n")

    if(EXISTS "${WEB_DEMOS_DIR}/${entry}/index.html")
        string(REPLACE "@ENTRY@" "${entry}" demo_block "${DEMO_HTML_TEMPLATE}")
        string(APPEND out "${demo_block}\n")
    endif()

    if(NOT extra_blocks STREQUAL "")
        string(APPEND out "${extra_blocks}")
        string(APPEND out " *\n * ### main.cpp\n")
    endif()

    string(APPEND out " */\n\n")
endforeach()

if(group_names)
    list(REMOVE_DUPLICATES group_names)

    foreach(g IN LISTS group_names)
        string(APPEND out "/**\n * \\addtogroup ${g}\n * \\par Live examples\n${group_items_${g}} */\n\n")
    endforeach()
endif()

file(WRITE "${OUT_FILE}" "${out}")