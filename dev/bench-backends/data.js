window.BENCHMARK_DATA = {
  "lastUpdate": 1796740634880,
  "repoUrl": "https://github.com/zLouis043/ZenitUI",
  "entries": {
    "ZenitUI backend benchmarks (Raylib & SDL3)": [
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "fb2f2129c88edbc4dacc85a4937cb58a52cbedf6",
          "message": "fix(bench): Fixing benchmarks CI for backend performance data collections",
          "timestamp": "2026-11-25T13:01:08+01:00",
          "tree_id": "129ccaf40c9e03e865de25b0aff36b1c49742860",
          "url": "https://github.com/zLouis043/ZenitUI/commit/fb2f2129c88edbc4dacc85a4937cb58a52cbedf6"
        },
        "date": 1795608272229,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5839.73,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5845.6,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3405.42,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5679.62,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 7896.1,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5106.56,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4999.21,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3198.33,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5203.65,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 9896.91,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "826b0e8308635e2ea0dbba284eaa5842c9f380b3",
          "message": "feat(geometry): Moving rendering of primitives to a centrilized static mesh generation for every backend",
          "timestamp": "2026-11-25T13:43:24+01:00",
          "tree_id": "cd0993d8139c066abe86e043cef1bbae9596a898",
          "url": "https://github.com/zLouis043/ZenitUI/commit/826b0e8308635e2ea0dbba284eaa5842c9f380b3"
        },
        "date": 1795610856439,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 7112.24,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5881.61,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3483.19,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5701.49,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 8942.49,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5106.92,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5000.88,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3173.01,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5069.36,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 11569.1,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "3a2f62d4be7442f2783323e203d84d88f2b1a156",
          "message": "perf(sdl3): use indexed VBO/EBO ring-buffer, GL state cache and font atlas white pixel",
          "timestamp": "2026-11-25T17:47:41+01:00",
          "tree_id": "0b033277bcf0bf8e58a5516d81ba802779e2cb39",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3a2f62d4be7442f2783323e203d84d88f2b1a156"
        },
        "date": 1795625493115,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3449.67,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3456.48,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2123.84,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3579.51,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 5180.94,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4191.26,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4135.31,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2480.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4144.85,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 7715.59,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "0a1cf19e93f5d1a7d02d0958538f6d8056c8ddab",
          "message": "perf(sdl3): revert font atlas white-pixel coalescing for solid shapes",
          "timestamp": "2026-11-25T19:51:33+01:00",
          "tree_id": "71d3b3b29efade32231378277774636bda71145f",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0a1cf19e93f5d1a7d02d0958538f6d8056c8ddab"
        },
        "date": 1795632969645,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5967.35,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5867.32,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3520.01,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5816.24,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 8911.64,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5183.81,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5105.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3233.41,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5155.23,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 11619.2,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "5a4e720df44e49644e610020da1b1a028c110dbf",
          "message": "perf(render): cache static filtered layers and add renderer BlendMode\n\nCaches off-screen filtered layer outputs in Layout::drawLayer after one stable frame using subtree fingerprinting and TargetPool generation tracking. Adds IRenderer::setBlendMode (Alpha, Premultiplied, Replace) in SDL3 and Raylib backends so off-screen filter passes preserve straight alpha and Silhouette filters (drop-shadow) composite without double blending or clipping.",
          "timestamp": "2026-11-25T22:18:25+01:00",
          "tree_id": "5597bce72514ec233d2ebaefdc389864b25cd178",
          "url": "https://github.com/zLouis043/ZenitUI/commit/5a4e720df44e49644e610020da1b1a028c110dbf"
        },
        "date": 1795641726052,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3181.32,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3174.02,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 1840.36,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3184.45,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1779.63,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 2871.46,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 2850.33,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 1700.33,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 2827.36,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1752.37,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "0ef8a54aff3357dd11b4f584ce33434d22fb119b",
          "message": "perf(render): fast-path animated layer cache checks and avoid filter arg allocations\n\nAdds a scalar pre-check and upfront animation check in Layout::drawLayer to skip subtree fingerprinting on animated nodes, defers Silhouette offset parsing to cache-bake frames only, replaces std::string/std::stof length parsing with a zero-allocation parser, and guards registerBuiltinFilters() with a static flag.",
          "timestamp": "2026-11-25T22:45:56+01:00",
          "tree_id": "abb5ae168a2a9db87805e7f0682905f5bab2aa5c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0ef8a54aff3357dd11b4f584ce33434d22fb119b"
        },
        "date": 1795643508533,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5977.85,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5887.89,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3462.04,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5740.71,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3312.44,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5733.71,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4996.56,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3180.78,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5078.74,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3124.46,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "3e942dc17508e3fde79a172a0f6131ca05941d4e",
          "message": "refactor(core): replace global Metrics::viewport with UIContext::viewport\n\nRemoves the global Metrics::viewport struct from CoreTypes.hpp and stores the active logical viewport on UIContext. Value::resolve* and ruleMatches now take an explicit Vec2 viewport parameter (fixing a pre-existing vertical AST mode bug in Value::resolveV), Layout exposes viewportSize(), and SDL3/Raylib/Mock backends compute clip bounds without referencing global metrics.",
          "timestamp": "2026-11-26T12:28:21+01:00",
          "tree_id": "c0778172a694aa2a5b1fc72fe540dce3beeb1bde",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3e942dc17508e3fde79a172a0f6131ca05941d4e"
        },
        "date": 1795692771142,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5905.61,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5864.99,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3512.38,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5888.28,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3250.8,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5248.38,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5098.05,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3270.37,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5213.67,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3187.29,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "1a5072dab9404e14a78248f33be5bf8feb7f999e",
          "message": "refactor(filters): move FilterRegistry into UIContext\n\nReplaces the FilterRegistry::get() singleton and registerBuiltinFilters() free function with a value member UIContext::filters whose constructor pre-registers builtin filters. Passes UIContext* through FilterContext so FilterRegistry.cpp no longer calls UIContext::get(), resets filters in MockBackend Env teardown/reset, and updates filter tests and callers.",
          "timestamp": "2026-11-26T15:02:29+01:00",
          "tree_id": "0156b6d6c881ee07f8293f73f89d2908a0535f2e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/1a5072dab9404e14a78248f33be5bf8feb7f999e"
        },
        "date": 1795702096612,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6037.85,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6068.24,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3558.69,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5886.49,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3352.12,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5246.56,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5148.76,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3194.47,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5214.55,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3162.4,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "82f4785c9c8463a69b2326dcc3ac7dad6eacfa5b",
          "message": "refactor(style): move Theme into UIContext and remove Theme::get()\n\nReplaces the global Theme::get() singleton with a per-context UIContext::theme member. Adds Layout::theme() accessor, passes const Theme& explicitly through Anim::* helpers, removes the default Theme::get() argument from loadStyleString/loadStyleFile, and updates StyleResolver, Debug, MockBackend, tests, benchmarks, and examples.",
          "timestamp": "2026-11-26T16:01:00+01:00",
          "tree_id": "37333b82c03816833df2595e8de9ec0180bc199e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/82f4785c9c8463a69b2326dcc3ac7dad6eacfa5b"
        },
        "date": 1795705525735,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4805.29,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4635.99,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2725.27,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4482.57,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2579.94,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4019.52,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 3953.23,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2466.01,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4118.97,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2438.38,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "13566cf500ec0f46864c41c4b895c678afc6eefb",
          "message": "refactor(core): make UIContext instantiable and bind Layout trees via ctx_\n\nMakes UIContext non-copyable/non-movable with explicit mount/unmount, runFrame/renderFrame, and safe bidirectional backend teardown (attachBackend/detachBackend, IBackend::bindTo/unbind). Attaches Layout subtrees via non-owning ctx_ propagated across tree mutations, adds Layout::moveChildBefore so keyed Each reconciliation preserves focus and context state, and migrates core subsystems and components to node.context().",
          "timestamp": "2026-11-26T19:59:11+01:00",
          "tree_id": "163088e90b074fa7664a68bb277ca6ebd5e77d5a",
          "url": "https://github.com/zLouis043/ZenitUI/commit/13566cf500ec0f46864c41c4b895c678afc6eefb"
        },
        "date": 1795719823718,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4812.32,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4724.35,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2894.72,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4648.9,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2659.21,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4239.44,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4241.82,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2787.71,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4418.99,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2650.66,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "d5436b37468de8cfedd6bdfaaf378521698c8a61",
          "message": "refactor(core): remove UIContext::get() singleton and add multi-context tests\n\nRemoves UIContext::get() and temporary IBackend::bindToContext/unbindFromContext wrappers, switches Layout::context() to nullable UIContext* with safe unmounted fallbacks, owns UIContext per Test::Env fixture, migrates all tests/benchmarks/examples/docs to explicit UIContext instances, and adds tests/test_multi_context.cpp covering theme/viewport/input/filter/target-pool isolation, subtree reparenting, and teardown order independence.",
          "timestamp": "2026-11-26T22:25:58+01:00",
          "tree_id": "37877e268467877cfe8492d328306ce92c61f1f7",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d5436b37468de8cfedd6bdfaaf378521698c8a61"
        },
        "date": 1795728579677,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3547.47,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3545.07,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2212.56,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3538.56,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1866.14,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 3044.92,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 3013.69,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 1790.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3135.07,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1775.96,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "24fda5dfafa2eb652cdb6138aa0ffa984af88c46",
          "message": "fix(docs): Fixed README.md",
          "timestamp": "2026-11-26T22:30:51+01:00",
          "tree_id": "35f62dfcd7471d98684500dca3db9be90395a89d",
          "url": "https://github.com/zLouis043/ZenitUI/commit/24fda5dfafa2eb652cdb6138aa0ffa984af88c46"
        },
        "date": 1795728927005,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6224.34,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6033.51,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3543.57,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5971.25,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3420.4,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5132.9,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5064.24,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3187.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5097.73,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3184.12,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "750e7254662918e2bc5528e1567ec23ade821606",
          "message": "feat(core): track primary mounted root for UIContext::runFrame/renderFrame overloads\n\nStores primaryRoot_ on UIContext when mount() is called (auto-cleared on unmount, detach, reparenting, or destruction), adds zero-root runFrame(dt)/renderFrame()/unmount()/mountedRoot() helpers, updates examples and docs to avoid repeating the root handle in the main loop, and adds unit test coverage in test_multi_context.cpp.",
          "timestamp": "2026-11-26T23:05:23+01:00",
          "tree_id": "dd291632280dc65bc1ec08f6a54eeac46063b743",
          "url": "https://github.com/zLouis043/ZenitUI/commit/750e7254662918e2bc5528e1567ec23ade821606"
        },
        "date": 1795730999986,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4889.87,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4732.22,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2915.32,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4872.41,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2633.26,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4125.09,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 3964.17,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2447.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4003.17,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2411.18,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "fb8a92677635079663ac6ac1d2a5024eecff46be",
          "message": "build(text): integrate FreeType/HarfBuzz and add dynamic textures to IRenderer\n\nFetches minimal FreeType (2.13.3) and HarfBuzz (10.4.0, hb-ot) via FetchContent without circular build dependencies and exports them in ZenitUITargets. Adds createTexture/updateTexture/destroyTexture to IRenderer with implementations in MockRenderer, RaylibRenderer, and SDL3Renderer.",
          "timestamp": "2026-11-26T23:49:59+01:00",
          "tree_id": "b14ac667c4ec0921b60640286ecaea3bf2866132",
          "url": "https://github.com/zLouis043/ZenitUI/commit/fb8a92677635079663ac6ac1d2a5024eecff46be"
        },
        "date": 1795733719888,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4837.76,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4740.97,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2928.01,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4665.1,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2664.24,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4171.47,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4100.44,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2758.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4175.28,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2625.17,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "9b5940c4749dfafb238498d5588b38b06e7041af",
          "message": "feat(text): implement FreeType + HarfBuzz TextEngine with glyph atlas and LRU cache\n\nAdds PIMPL-based TextEngine (FontStore, HarfBuzz hb-ot shaper with per-cluster font fallback, FreeType dynamic shelf-packed glyph atlas, O(N) UTF-8 word wrapping, ellipsis, hit-testing, caret/selection geometry, batched drawGeometry rendering, headless synthetic fallback, and per-instance layout LRU cache) along with unit tests in tests/test_text_engine.cpp.",
          "timestamp": "2026-11-27T00:01:22+01:00",
          "tree_id": "89aa5642d49cab6109124fd1fd1358e4e149cf1b",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9b5940c4749dfafb238498d5588b38b06e7041af"
        },
        "date": 1795734421625,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4865.96,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4758.66,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 2956.2,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4709.97,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2697.73,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4091.24,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4017.55,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 2553.82,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4106.39,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2563.08,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "c99afdf55f78acac344a5c405fbfe9f0b2a4d2f8",
          "message": "refactor(widgets): integrate TextEngine into UIContext and migrate Text, TextInput, TextArea\n\nOwns TextEngine per UIContext with automatic DPI sync and atlas cleanup on detachBackend(), resolves fonts through UIContext::textEngine in Layout::resolveFont(), adds local-space vertical line culling to TextEngine::draw(), and migrates Text, TextInput, and TextArea to delegate shaping, wrapping, ellipsis, hit-testing, caret/selection geometry, and rendering to TextEngine.",
          "timestamp": "2026-11-27T00:17:43+01:00",
          "tree_id": "a69a0d84eb9e6af0e899efd0ebbe5b15788b40e9",
          "url": "https://github.com/zLouis043/ZenitUI/commit/c99afdf55f78acac344a5c405fbfe9f0b2a4d2f8"
        },
        "date": 1795735422584,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6085.99,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5902.74,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 3452.78,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5840.84,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3277.11,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5226.46,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5052.67,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 3166.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5135.84,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3161.68,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "742ce399e4fe436b65b1ef7eb7f2913bf3183275",
          "message": "refactor(text): switch TextEngine to 2x oversampled grayscale and sync docs\n\nReplace dual-source RGB LCD subpixel text rendering with grayscale\nFreeType rasterization (FT_LOAD_TARGET_LIGHT) and 2x horizontal\noversampling on 1x DPI displays (<= 48px), eliminating chromatic\nfringing and unifying text rendering under standard BlendMode::Alpha\nacross light/dark themes and off-screen targets.\n\n- TextEngine: remove LCD shader, FT_LCD_FILTER_H, and setSubpixelLcd API;\n  key glyph cache by hOversample and add 1px horizontal transparent\n  padding for sub-pixel positioning with GL_LINEAR filtering\n- Core & backends: drop Feature::SubpixelText and BlendMode::SubpixelLcd\n  from IRenderer, RaylibRenderer, and SDL3Renderer\n- 00_demo: fix hardcoded white text color in Light Mode stylesheet\n- Docs: sync ROADMAP.md (§4.9g, §5.2, §5.40–§5.42, §7.1, Phase 8),\n  PROPOSALS.md (Proposal 9/11/12), README.md (SDL3Backend, git clone fix),\n  and custom_backends.dox",
          "timestamp": "2026-11-27T21:19:32+01:00",
          "tree_id": "7e4bda80e1277dee84945b1f91ed59444df20d45",
          "url": "https://github.com/zLouis043/ZenitUI/commit/742ce399e4fe436b65b1ef7eb7f2913bf3183275"
        },
        "date": 1795811046243,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3102.54,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3068.38,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 1719.08,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3056.02,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1657.79,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 2933.02,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 2877.11,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 1606.82,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 2898.35,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1709.86,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "e0dae08a2dcc8d82fdd739215e8c1373a539cc0c",
          "message": "fix(core): resolve P1 bugs across Bindable, Value AST, Style, Canvas, Dropdown, Popup, and benchmarks\n\n- Bindable: clear only local subscription state in unsubscribe() instead of nulling shared ControlBlock::owner_\n- Unit: treat AST Value nodes (min/max/clamp/etc.) as non-auto and compare op/args in operator==\n- Style/StyleParser: normalize kebab/camel keys in clearStyleProp() and clear stale unresolvedProps on static overrides\n- CanvasLayout: use UIContext::pushLayerTarget/popLayerTarget for culling, avoid double opacity, check visibility, and clean up targets on detachContext via Layout::onDetachContext\n- Dropdown: guard empty options (selected == -1) on keyboard navigation and stop marking pendingTransition every frame while open\n- Popup: switch anchor_ to weak_ptr, reset above_ in openBelow(), and detach previous content in setContent()\n- Debug: align non-debug dumpTheme(const Theme&) stub signature and fix dumpStyle bracket formatting\n- MockBackend: reset createTextureCount/destroyTextureCount in MockRenderer::reset()\n- Benchmarks: fix invalid ZStyle property names and load blur/dropShadow shaders in backend_bench.cpp\n- Tests: add regression tests for Bindable, Unit AST, CustomProps overrides, Dropdown, and Canvas",
          "timestamp": "2026-11-29T15:50:51+01:00",
          "tree_id": "b9a02cf6536bfcf9b562d7f8b587a1f9a192a083",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e0dae08a2dcc8d82fdd739215e8c1373a539cc0c"
        },
        "date": 1795964183135,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5369.64,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5264.99,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 16741,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4801.23,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2680.41,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5740.27,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5612.98,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10675.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4371.25,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2562,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "e47467c1182ca06605b86c92739218faaae99eec",
          "message": "fix(widgets): unify inlineDefaults, LayerCache invalidation, and widget state sync\n\n- Layout: add onCheckedChanged() hook, invalidate style cache on setId(), and fix ActiveCssAnimation initialization in addCssAnimation()\n- Checkbox/Toggle: sync public isChecked with setChecked(), trigger :checked on click, move visual defaults to inlineDefaults, and guard null renderer\n- ProgressBar/Modal/Tooltip: move visual defaults from inlineBase to inlineDefaults, use weak_ptr in Tooltip::attach/anchor_, and guard null renderer\n- Slider/ImageContainer: clamp initial Slider value, guard null renderer, and call invalidateLayerCache() on state changes\n- Text: include fontStack in layout cache key and call invalidateLayerCache() on mutations\n- TextInput/TextArea: fire onTextChanged on undo/redo, decouple dirty flag from onTextChanged, remove unnecessary renderer check in TextInput, and invalidate layer cache on cursor/selection/blink/scroll changes\n- VirtualView: attach parent UIContext when measuring variable-height items and measure newly materialized children immediately\n- StyleAttr/Diagnostics: make parseSpacingToken() parenthesis-aware for calc() and sync getKnownStyleProperties() with applyStyleAttr()\n- 00_demo: replace invalid Layout.spacer tag with Spacer.spacer and remove duplicate min-width\n- Tests: add regression tests for Checkbox, TextInput undo/redo, and calc() spacing shorthand",
          "timestamp": "2026-11-29T16:17:38+01:00",
          "tree_id": "f283867e5ab5e45b9a4604680e981f4d16a4980c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e47467c1182ca06605b86c92739218faaae99eec"
        },
        "date": 1795965757493,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4163.3,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3962.28,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 12590.8,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3885.96,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1808.99,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4397.41,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4208.26,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 7901.68,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3748.85,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1920.62,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "9d6af1fd8b2293377cc656f10ee669e62bfa7eda",
          "message": "chore(build,ci,backends): isolate CMake deps, optimize Makefile, harden backends, and update CI\n\n- Build: detect existing targets / opt-in find_package before FetchContent across core, raylib, and sdl3; stop mutating cached ZENITUI_BACKENDS; add Makefile config marker and automatic MinGW C/C++ pairing\n- Backends: clean up unused LCD constants, apply dpiScale in RaylibRenderer::getClipRect(), restore active target in clearTarget(), and filter OS key repeats in SDL3Platform\n- Core: count stacked pseudo-classes in computeSpecificity(), reset moved-from SmallVector state, fix missing includes and Doxygen warnings, remove obsolete mkdocs.yml\n- CI: cache FetchContent sources, build 00_demo with SDL3 across all platforms, guard PR benchmark concurrency, and bump actions-gh-pages to v4\n- Tests: add regression tests for SmallVector move reuse and stacked pseudo-class specificity",
          "timestamp": "2026-11-29T17:32:30+01:00",
          "tree_id": "c0af52088b9ce6ebb342a531c77c60c6be1e0f9f",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9d6af1fd8b2293377cc656f10ee669e62bfa7eda"
        },
        "date": 1795970293967,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6543.14,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6486.83,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 16493.5,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6776.85,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3274.83,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7165.26,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7045.02,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12672.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6318.53,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3176.22,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "9966782d156ff8c932261c59371571c7512cc7b8",
          "message": "fix(cmake,ci): enable OBJC at root on macOS for Raylib+SDL3 builds and bump Actions to Node 24",
          "timestamp": "2026-11-29T17:45:07+01:00",
          "tree_id": "e85d30dccac95cf0c4c787b8ca815effb2a3fd15",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9966782d156ff8c932261c59371571c7512cc7b8"
        },
        "date": 1795971091792,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6979.98,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6869.74,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 21705.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6965.35,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3508.34,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7290.24,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7141.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13583.2,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6422.85,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3315.97,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "ed73fc34e5f6cd51bdc8c797df751a482cd44e59",
          "message": "Updated ROADMAP.md and PROPOSALS.md before working on those points.",
          "timestamp": "2026-11-29T18:17:45+01:00",
          "tree_id": "44e2516597cec7684c096c9884ef839de992b271",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ed73fc34e5f6cd51bdc8c797df751a482cd44e59"
        },
        "date": 1795973034180,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6973.57,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6845.49,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 20700.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 8354.32,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3479.42,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7129.7,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 6982.63,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12977.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6444.14,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3308.63,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "6ba0974da94744789c84c4e58ef831c96fa395a5",
          "message": "fix(cmake): call find_dependency(Threads) in ZenitUIConfig when bundling",
          "timestamp": "2026-11-29T18:26:38+01:00",
          "tree_id": "1ef8e49342d41b77b6d53371005f0c2631451adb",
          "url": "https://github.com/zLouis043/ZenitUI/commit/6ba0974da94744789c84c4e58ef831c96fa395a5"
        },
        "date": 1795973534486,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5228.4,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5200.34,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 16110.9,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5318.13,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2682.21,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5657.67,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5592.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10308.1,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5009.66,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2550.72,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "7b5340444fe6032f4d18466623993a97eab8cdea",
          "message": "perf(style): lazily allocate StyleResolver cold storage and shrink Layout footprint (§4.10)\n\n- StyleResolver: move inlineDefaults, inlineBase, inline state overrides, transition buffers, theme cache, part transitions, and inheritance snapshots behind std::unique_ptr\n- StyleResolver: skip TransitionState allocation when transition duration is 0, skip InheritedSnapshot on leaf nodes, and short-circuit null inline overlays\n- Core/Widgets: route StyleResolver accesses through ensureInlineBase/ensureInlineDefaults/initImmediate/isTransitioning/effectiveTargetStyle\n- Tests: add portable sizeof guardrails and lazy allocation assertions in tests/test_style.cpp\n- Docs: mark §4.10 / Proposal 13 shipped in ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-29T19:09:32+01:00",
          "tree_id": "f74bfa0147881a6d7a0971cab446d60cd23148cf",
          "url": "https://github.com/zLouis043/ZenitUI/commit/7b5340444fe6032f4d18466623993a97eab8cdea"
        },
        "date": 1795976137727,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6905.19,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6817.63,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14304.6,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6764.72,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3413.14,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7067.23,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7006.4,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12837.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6280.62,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3247.89,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "39f595bc3e6c9eab2f5e258840a266ca92704230",
          "message": "refactor(components,layout): split heavy widgets into src/components/*.cpp and out-of-line Layout helpers (§4.11)\n\n- CMake: add src/components/*.cpp to ZENITUI_SOURCES\n- Components: split Text, Dropdown, VirtualView, TextInput, TextArea, Modal, Popup, Tooltip, CanvasLayout, Slider, ProgressBar, and Checkbox implementations out of public headers\n- Layout: move renderChrome, class/id/tag management, child mutation, visibility, and invalidation helpers into src/layout/Layout.cpp\n- Docs: mark §4.11 done in ROADMAP.md",
          "timestamp": "2026-11-29T19:35:34+01:00",
          "tree_id": "9311b5e11339ee0582e1f24819a96b4c1e918388",
          "url": "https://github.com/zLouis043/ZenitUI/commit/39f595bc3e6c9eab2f5e258840a266ca92704230"
        },
        "date": 1795977728688,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6938.82,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6816.87,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14401.1,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6877.23,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3409.66,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7148.8,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 6993.26,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12868.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6322.38,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 4020.42,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "2187cc9a9f97954ce57a90aa04bf07f85206818b",
          "message": "chore(docs): Checked every check of the 4.10 in the ROADMAP.md after CI confirmed everything was fine",
          "timestamp": "2026-11-29T19:43:09+01:00",
          "tree_id": "a983fc16b7e263d01a74fb0978065fdd79e94956",
          "url": "https://github.com/zLouis043/ZenitUI/commit/2187cc9a9f97954ce57a90aa04bf07f85206818b"
        },
        "date": 1795978125127,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3526.09,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3483.44,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 6951.56,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3536.07,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1718.79,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 3891.49,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 3874.93,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 7060.5,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3394.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1714.09,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "bed21b28cf7e1f7daea4d1e6d3bca4e77289f9df",
          "message": "fix(components): unify Button, Checkbox/Toggle, overlay Escape/focus, and VirtualView dirty tracking (§5.45)\n\n- Button: cache and scan all children for the Text label so leading icons don't break text()/setText()\n- Checkbox/Toggle: unify on getChecked()/setChecked()/toggle() while keeping legacy isChecked in sync\n- Modal/Popup/Dropdown: handle Escape from child focus, consume Key::Escape for nested overlays, restore previous focus on close, and add Modal::isOpen()/closeOnEscape\n- VirtualView: mark subtreeDirty only when materialization changes and cache per-entry naturalWidth to avoid re-dirtying children on idle frames\n- Tests/Docs: add regression tests across test_interaction, test_zmarkup_build, and test_virtual_view; mark §5.45 done in ROADMAP.md",
          "timestamp": "2026-11-29T20:52:21+01:00",
          "tree_id": "53a66d3e6d0e0f87eb081f90ab9532207fc04bc3",
          "url": "https://github.com/zLouis043/ZenitUI/commit/bed21b28cf7e1f7daea4d1e6d3bca4e77289f9df"
        },
        "date": 1795982306686,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5493.55,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5538.89,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 11607.5,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5565.69,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2904.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5748.48,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5661.79,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10884,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5007.55,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2626.83,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "578412871f7c07ab7c5c7e4eb992dae61affe8e7",
          "message": "feat(zmarkup): add per-context ZMarkup::Registry with isolated prefabs and Each bindings (§5.43)\n\n- UIContext: add lazy markupRegistry() and non-allocating markupRegistryPtr()\n- ZMarkup: inherit enable_shared_from_this on Registry, add withBuiltins/hasTag/unregisterPrefab/clearPrefabs/build/loadMarkupFile, and pin BuildContext to its originating registry\n- ZMarkup: route syncEach/syncEachKeyed/bindEach and fallbacks through BuildContext::resolveRegistry() with safe no-op on expired UIContext\n- ZMarkup: add UIContext& and const Registry& overloads while keeping global free functions backwards-compatible\n- Tests/Docs: add 5 multi-context isolation/lifetime tests in test_multi_context.cpp and mark §5.43 / Proposal 14 shipped",
          "timestamp": "2026-11-29T21:20:25+01:00",
          "tree_id": "1dd4040a8f8e1d8039cf8be31ea5938dbd6228af",
          "url": "https://github.com/zLouis043/ZenitUI/commit/578412871f7c07ab7c5c7e4eb992dae61affe8e7"
        },
        "date": 1795983981765,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6937.92,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6853.62,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14697.2,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6792.02,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3521.46,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7104.87,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7047.64,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13232.4,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6265.65,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3280.16,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "e76b6af4b2760e120afa9333145bc3c02e9e8353",
          "message": "feat(platform,style): add system cursors via IPlatform::setCursor and ZStyle cursor: (§5.44)\n\n- Core/Style: add CursorShape enum and inherited cursor property across Style, StyleAttr, StyleParser, StyleResolver, and Debug\n- Platform/Context: add IPlatform::setCursor(CursorShape) and deduplicating UIContext::applyCursor(), resolved per frame in Layout::updateTree()\n- Widgets: set overridable inlineDefaults.cursor on Button, Toggle, Checkbox, Slider (Pointer) and TextInput, TextArea (Text)\n- Backends: implement setCursor in MockPlatform, RaylibPlatform, and SDL3Platform (lazily cached system cursors with teardown cleanup)\n- Input: scope hovered and onRightClick to hitTest paths so clipped VirtualView overscan rows do not receive hover or right-click events\n- Tests/Docs: add cursor and clipped-overscan tests; mark §5.44 / Proposal 15 shipped in ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-29T23:40:50+01:00",
          "tree_id": "153d71b8b592044f00b319d4134b2730431b3296",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e76b6af4b2760e120afa9333145bc3c02e9e8353"
        },
        "date": 1795992429069,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5251.21,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5247.82,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10497.8,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5292.38,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2920.64,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5740.71,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5633.29,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10510.1,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4994.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2581.53,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "e07e24ff934706671a385cbdf5983289a3586195",
          "message": "feat(style): support >, +, ~, *, and :not() selectors in ZStyle (§5.46)\n\n- Style/Theme: add SelectorCombinator, Kind::Any, CSS4 :not() negation lists, updated computeSpecificity(), and Theme::hasSiblingCombinators fast-path flag\n- StyleParser: parse >, +, ~, *, and :not(...) with parenthesis-aware comma splitting and diagnostics for malformed combinators or :not() arguments\n- Layout/StyleResolver: implement recursive backtracking ruleMatches(), EachAnchor-skipping previousStyleSibling(), guarded sibling cache keys/invalidation, and :not()/Any reverse-dependency tracking\n- Tests/Docs: add 8 selector tests in tests/test_selectors.cpp; mark §5.46 / Proposal 16 shipped in ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-30T11:58:49+01:00",
          "tree_id": "6c2408eeef5f4f0ac61bebaba986325223e069e5",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e07e24ff934706671a385cbdf5983289a3586195"
        },
        "date": 1796036724517,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6870.69,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6830.76,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14236.5,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6755.81,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3425.97,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7041.94,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 6967.79,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12731.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6190.55,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3242.42,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "b73f0f07c543e93c06be71753f485e6db500744c",
          "message": "feat(components): add VirtualList with FIFO prefab node recycling (§5.23)\n\n- Layout: add resetInteractionState() and snapStyleImmediate() to cleanly reset hover/focus/capture and style transitions when recycling rows\n- VirtualList: add fixed-height virtualized scrolling list with in-place FIFO recycling, parked freePool_, double-precision row math, per-context ZMarkup::Registry resolution, and Layout*/UINode binding callbacks\n- ZMarkup: register VirtualList tag with prefab, items, and row-height attributes\n- Tests/Docs: add 12 tests in tests/test_virtual_list.cpp; mark §5.23 / Proposal 6 shipped in ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-30T12:16:43+01:00",
          "tree_id": "2a0786be029e495c13d2941202eea6adf2acb5bc",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b73f0f07c543e93c06be71753f485e6db500744c"
        },
        "date": 1796037738360,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5316,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5245.44,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10597.7,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5308.39,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3116.43,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5869.23,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5622.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10485.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4952.5,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2614.5,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "ac98e796d144c7ec0141fb1ac0a5ca8966bbc294",
          "message": "feat(input): add drag-and-drop state machine, flags, and source lifecycle (§5.22a)\n\n- UIContext: add DragPayload, ActiveDrag, dragThreshold, dragGhostFactory, and drag state helpers\n- Layout: add draggable/droppable NodeConfig flags, setters/getters, and onDragStart/onDragEnd/onDragCancel callbacks\n- Layout/Input: implement threshold-gated drag activation, pointer capture, Escape/source-loss cancellation, Grabbing cursor feedback, and click suppression during active drag\n- ZMarkup/StyleAttr: support draggable and droppable markup attributes\n- Tests: add 8 drag state tests in tests/test_drag.cpp",
          "timestamp": "2026-11-30T12:43:31+01:00",
          "tree_id": "9ed402d8e1e584950ccd28f7686d745d83a46a22",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ac98e796d144c7ec0141fb1ac0a5ca8966bbc294"
        },
        "date": 1796039365561,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3783.8,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3794.81,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 7801.05,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3791.84,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1857.58,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4014.67,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4037.39,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 7609.97,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3617.47,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1928.79,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "8cfb39e01648c61f1cca8781db94b9d8cd0ff3bc",
          "message": "feat(input): add droppable hit-testing and lazy DragHandlers storage (§5.22b)\n\n- Layout: move drag callbacks into lazily allocated DragHandlers (unique_ptr) to preserve §4.10 Layout footprint on MSVC\n- Layout/Measure: add hitTestDroppable() in reverse paint order skipping source/ghost, non-droppables, and rejected targets\n- Layout: dispatch onDragEnter, onDragLeave, and onDrop in updateTree() and silence MSVC C4458 shadowing in UIContext::runFrame\n- Tests: update §5.22a tests for drag() accessor and add 8 drop-target tests in tests/test_drag.cpp",
          "timestamp": "2026-11-30T13:01:34+01:00",
          "tree_id": "98408f70d844611a46b9e692dff1519643382f21",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8cfb39e01648c61f1cca8781db94b9d8cd0ff3bc"
        },
        "date": 1796040401577,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4243.37,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 4080.04,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 8940.96,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4302.35,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2024.92,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4551.41,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4467.17,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 8979.94,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3963.66,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2007.09,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "d9cbab3eea37e4da9f479aae76f8b46f7590d210",
          "message": "feat(render,input): add unclipped drag ghost overlay and close Drag & Drop (§5.22c)\n\n- UIContext: own active drag ghost in dragGhost_ with dragGhost() accessor and teardown cleanup in clearDragState()/detachAllRoots()\n- Layout: instantiate ghost from per-source onGhostFactory or UIContext::dragGhostFactory, track pointer with grabOffset, and update/arrange outside ancestor clips\n- Render: draw active drag ghost at root after framePortals without ancestor clipping\n- Tests/Docs: add 5 ghost overlay tests in tests/test_drag.cpp; mark §5.22 / Proposal 7 shipped in ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-30T13:55:04+01:00",
          "tree_id": "2ad38f99e37812e22016e2698390fb94096903cb",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d9cbab3eea37e4da9f479aae76f8b46f7590d210"
        },
        "date": 1796043644674,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6764.96,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 7042.75,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 12679.1,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6764.13,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3323.94,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7332.69,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7225.03,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13381.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6427.69,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3245.32,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "aec82f140ce59a27f5f0d0723686628116ffc4fc",
          "message": "feat(input,text): add IME composition and candidate-rect support (§6.3)\n\n- CoreTypes/InputAccumulator: add IME pre-edit fields to InputEvents and pushComposition/cancelComposition/commit tracking\n- Platform/Context: add IPlatform::setTextInputRect() and deduplicating UIContext::setTextInputRect() with automatic blur clear in Layout::updateTree()\n- Widgets: render underlined pre-edit text and active clauses in TextInput and TextArea, suppress Enter/Escape/navigation keys during composition, and report caret rects\n- Backends: wire SDL_EVENT_TEXT_EDITING and SDL_SetTextInputArea in SDL3Platform and add IME helpers/probes in MockPlatform\n- Tests/Docs: add 8 IME tests in tests/test_ime.cpp and mark §6.3 shipped in ROADMAP.md",
          "timestamp": "2026-11-30T14:20:44+01:00",
          "tree_id": "dec5b30a2ef9c396b76394c00da22a46c1d57566",
          "url": "https://github.com/zLouis043/ZenitUI/commit/aec82f140ce59a27f5f0d0723686628116ffc4fc"
        },
        "date": 1796045236071,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6869.43,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6772.77,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14631.2,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6739.09,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3328.25,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7073.56,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7029.88,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12877.1,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6217.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3276.02,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "3b3246e1d06c9c4e545ea2673feb89c2cc2aab9a",
          "message": "feat(text): integrate SheenBidi (UAX #9) and RTL/Bidi shaping in TextEngine (§6.2a)\n\n- Build: fetch/link SheenBidi v2.7 in CMakeLists.txt alongside FreeType and HarfBuzz\n- Core: add TextDirection enum (Auto, LTR, RTL) in UIEnums.hpp\n- TextEngine: analyze paragraphs with SheenBidi, reorder wrapped lines visually, shape RTL runs with HB_DIRECTION_RTL, and make caretXOnLine, hitTestLine, selectionRects, and Align::Start/End Bidi-aware\n- Tests: add 4 Bidi/RTL text tests in tests/test_bidi.cpp",
          "timestamp": "2026-11-30T14:41:31+01:00",
          "tree_id": "9ec4747910d196725c0cec234831bde8ac70bba4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3b3246e1d06c9c4e545ea2673feb89c2cc2aab9a"
        },
        "date": 1796046450082,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5272.56,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5220.09,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10560.6,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5313.23,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2655.98,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5748,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5668.21,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10663,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4955.07,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2504.1,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "401f129aec164b2814ae22c141c7027ec9282381",
          "message": "feat(layout,style): add inherited dir property, RTL layout mirroring, and widget Bidi integration (§6.2b)\n\n- Style/StyleResolver: add inherited dir property (\u0007uto | ltr | rtl) across Style, StyleAttr, InheritedSnapshot, and Debug formatting\n- Layout/Measure: mirror HStack and wrapped HStack flow, margins, and justify in RTL; honor logical Start/End alignment in VStack and Stack\n- Widgets: propagate style.dir to Text, TextInput, and TextArea with RTL-aware hit-testing, caret/IME offsets, and split Bidi selection rects\n- Build/CI: add SheenBidi support to ZenitUIConfig.cmake.in, offline FETCHCONTENT_SOURCE_DIR fallback, and CI cache paths\n- Tests/Docs: add 6 layout/widget RTL tests in tests/test_bidi.cpp and mark §6.2 done in ROADMAP.md",
          "timestamp": "2026-11-30T15:09:06+01:00",
          "tree_id": "3f685897efbf9cdba6ce22301641b317a8743a39",
          "url": "https://github.com/zLouis043/ZenitUI/commit/401f129aec164b2814ae22c141c7027ec9282381"
        },
        "date": 1796048092562,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3538.2,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3541.82,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 7182.63,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3652.38,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1755.68,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4199.6,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4071.99,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 7544.05,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3633.07,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1737.37,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "26905beeff432b580dac200a008ef07af7db0abf",
          "message": "refactor(backends,core): unify asset API on UIContext and split backends into 4 strict modules\n\n- Core (UIContext/IRenderer/IAssetProvider): add createEffect/destroyEffect on IRenderer, loadTextureFromMemory/loadEffectFromMemory on IAssetProvider, and unified load*/unload*/get* asset facade on UIContext for fonts, textures, and shaders\n- Raylib/SDL3/Mock backends: split each backend into 4 .hpp/.cpp pairs (*Platform, *Renderer, *AssetProvider, *Backend), remove non-standard public APIs and header leakage, and update backend CMakeLists.txt targets",
          "timestamp": "2026-11-30T18:44:39+01:00",
          "tree_id": "45e5a122fe00159ba7a6abb4b8122488c5e0b217",
          "url": "https://github.com/zLouis043/ZenitUI/commit/26905beeff432b580dac200a008ef07af7db0abf"
        },
        "date": 1796061141265,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 7241.18,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 7326.45,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 15467.7,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 7322.72,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3631.76,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7571.89,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7305.24,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13818.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6423.22,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3360.54,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "3e8a21f8da8d015884af8e4db14e9379997140a4",
          "message": "chore(style,build)!: remove deprecated items-h/items-v aliases, fix offline SheenBidi CI, and bump version to 1.0.0\n\n- Style/StyleAttr/Diagnostics: remove deprecated items-h and items-v aliases (use align-items)\n- StyleResolver: simplify ThemeCache and replace deriveAlignAliases with applyStackAlignDefault\n- Build: bump project version to 1.0.0 and allow FETCHCONTENT_SOURCE_DIR_SHEENBIDI when ZENITUI_ALLOW_FETCH=OFF\n- Tests/Examples: migrate remaining items-h/items-v usages to align-items",
          "timestamp": "2026-11-30T19:04:16+01:00",
          "tree_id": "4dce23b0d513bfc28e7a169e4fc80f84938bb703",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3e8a21f8da8d015884af8e4db14e9379997140a4"
        },
        "date": 1796062304792,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 7065.78,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6988.92,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14650,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 7026.42,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3596.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7462.96,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7210.93,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13531.4,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6594.52,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3302.51,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "ef68348c1a7de206e6afd69b70b2e1c43ff54e7d",
          "message": "feat(examples,layout): add backend auto-registration, fix wrap/scroll/toggle defaults, and rewrite examples 01-04\n\n- Layout/Scroll/Widgets: clamp flex-basis against min/max-width during wrap line breaking in Measure.cpp, include border/padding consistently in ScrollController, default ScrollView overflow to Auto, and provide overridable visual inlineDefaults on Toggle\n- Build/Makefile: add zenitui_register_backend() auto-discovery for backend-agnostic examples and forward BACKEND to ZENITUI_EXAMPLES_BACKEND in Makefile\n- Assets: trim assets/fonts to Inter, NotoSansArabic, and NotoSansHebrew (Regular/Bold + OFL)\n- Examples: add shared ExampleHost.hpp and rewrite examples 01_hello_markup through 04_widget_forms with responsive CSS and full Doxygen documentation",
          "timestamp": "2026-11-30T20:14:17+01:00",
          "tree_id": "d76d9fbb12e32c5a7b67293df14d21d79c52325d",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ef68348c1a7de206e6afd69b70b2e1c43ff54e7d"
        },
        "date": 1796066406579,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3595.4,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3539.58,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 7289.08,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3680.59,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1777.74,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4140.12,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 4253.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 8060.74,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3717.03,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1783.58,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "9842ae0659fcfff5dc93c8f950abc3429d5bd4f4",
          "message": "feat(examples,core): complete backend-agnostic examples 05-13 and fix VirtualList, Checkbox, and filter pipeline\n\n- Examples: add 05_data_binding, 06_prefabs_slots, 07_dynamic_lists, 08_virtual_list, 09_drag_drop, 10_overlays_cursors, 11_animations, 12_effects_canvas, and 13_i18n_rtl with full Doxygen headers and responsive layouts; extend ExampleHost.hpp with per-script system CJK font loading (JP/SC/KR)\n- ZMarkup: accept both UI::Toggle and UI::Checkbox in UINode::onToggle() and UINode::onToggleRef()\n- Layout/VirtualList: restrict ScrollController and Measure overflow expansion to scrollable axes (Scroll/Auto) instead of Hidden; delegate nested scroll sync through arrange() so VirtualList recycles rows continuously during inertial scrolling\n- Rendering/Filters: fix premultiplied-alpha compositing in Render.cpp and FilterRegistry.cpp, clamp premultiplied sepia output in sepia.fs, fix blur.fs sampling step, propagate targetDpiScale to TextEngine, add Separable filter margins, and enable MSAA off-screen FBOs where supported",
          "timestamp": "2026-12-01T12:06:57+01:00",
          "tree_id": "4d02aba9001e2ba7d6f6398e33ef090078b093d6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9842ae0659fcfff5dc93c8f950abc3429d5bd4f4"
        },
        "date": 1796123543768,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5302.89,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5258.62,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10841.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5326.69,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2983.18,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5718.3,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5664.63,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10689.1,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5005,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2691.71,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "ce9cfc3b77ed5e6a2705d5d1acc0136a9675d486",
          "message": "docs: align README and Doxygen guides for ZenitUI 1.0.0 release\n\n- README.md: update release status to 1.0.0, replace legacy single-backend Quick Start with backend-agnostic IBackend + UIContext wiring, refresh feature highlights (SheenBidi RTL/Bidi, Drag & Drop, system cursors, IME, VirtualList, LayerCache, per-context ZMarkup registry), and align the examples table (01_hello_markup through 13_i18n_rtl + 00_demo)\n- docs/Guides.dox: update \\mainpage, \\include snippet, module tables, and suggested reading order to reference the new 01-13 examples and 1.0.0 APIs\n- docs/custom_backends.dox: document IBackend lifecycle, Geometry2D defaults, BlendMode invariants, dynamic atlas flushing, optional cursor/IME hooks, and zenitui_register_backend() CMake auto-registration",
          "timestamp": "2026-12-01T12:07:53+01:00",
          "tree_id": "f331d9712a6513b0bbe5b5c31c922451e7537c88",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ce9cfc3b77ed5e6a2705d5d1acc0136a9675d486"
        },
        "date": 1796123843485,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5352.6,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5305.15,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10972.3,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5327.82,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2969.37,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5699.49,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5623.02,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10605.5,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4964.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2701.52,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "a788094dd82d23c2a0d0a68094b6fb1c7aa2c9a7",
          "message": "fix(layout,widgets): resolve flex sizing, border clipping, nested portals, and add auto ellipsis tooltips\n\n- Measure: re-resolve explicit width/height constraints in arrangeVerticalFlow, arrangeHorizontalFlow, and arrangeStackFlow when containers resize after measure (fixes width: 100% children inside grown cards and Dropdown items); re-measure grown items in Horizontal wrap lines so wrapped text computes accurate height- Render: inset overflow clipping rect by borderWidth (padding-box) in drawInline() so scrolled content no longer draws over container borders; iterate framePortals by index in draw() to support nested portals (e.g. Tooltip inside Dropdown)- Tooltip: add setText()/getText(), sensible default styling, viewport margin clamping, idempotent show(), and automatic hide when anchor is hidden or disabled- Text: track ellipsized state via isEllipsized() and lazily show a hover Tooltip with the full text when truncated by text-overflow: ellipsis (configurable via setAutoEllipsisTooltip)",
          "timestamp": "2026-12-01T14:51:15+01:00",
          "tree_id": "b3f9c70aafd4cb0f0dd9e545ab334ba94a687f50",
          "url": "https://github.com/zLouis043/ZenitUI/commit/a788094dd82d23c2a0d0a68094b6fb1c7aa2c9a7"
        },
        "date": 1796133540419,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5551.94,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5437.21,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10141.2,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5498.07,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3062.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 6027.29,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5804.34,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10468.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5128.62,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2836.37,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "4720a9ea91fdf1ca574a14fcd2c8aa78e9267c79",
          "message": "Merge branch 'docs-autogen': executable metadata and automated ZStyle/ZMarkup reference docs",
          "timestamp": "2026-12-02T22:50:45+01:00",
          "tree_id": "146acb1c15267e26ef266a236b1c7e12bfc1db4f",
          "url": "https://github.com/zLouis043/ZenitUI/commit/4720a9ea91fdf1ca574a14fcd2c8aa78e9267c79"
        },
        "date": 1796248638437,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6693.93,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6665.44,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 13065.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6805.57,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3608.21,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7245.5,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7197.93,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13497.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6394.78,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3328.2,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "51cb162ebb0a1b8c62df69671662ec42e3dc914f",
          "message": "feat(parser,lint): decouple StyleParser registry, add ZMarkup block comments/syntax errors, and implement lintStyleSheet\n\n- StyleParser: accept optional const Registry* in StyleParser/loadStyleString/loadStyleFile (fallback to global registry) so ::part validation works with per-context custom widgets; preserve newlines in stripComments() block comments\n- StyleParser: implement lintStyleSheet() emitting UnresolvedVariable, UnusedVariable, UnknownSelectorTag, and SelectorMatchesNothing against an optional ZMarkup AST\n- ZMarkup: support /* ... */ block comments and record UnterminatedString, UnbalancedBrace, and unterminated comment diagnostics with accurate SourceSpans forwarded by Registry::validate()\n- Tests: add coverage for custom registry ::part checks, full stylesheet linting, and ZMarkup block comments/syntax errors",
          "timestamp": "2026-12-03T21:45:44+01:00",
          "tree_id": "3a42aecfb8d31d69f31d50e1b7ac11b583664b6f",
          "url": "https://github.com/zLouis043/ZenitUI/commit/51cb162ebb0a1b8c62df69671662ec42e3dc914f"
        },
        "date": 1796331146340,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5563.16,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5498.41,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10737.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5542.12,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3047.05,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5957.05,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5872.37,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10936,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5163.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2790.89,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "1de36a29734aa79ff131ece5abba70a755d15047",
          "message": "feat(widgets): add sourceRect cropping and ObjectFit modes to ImageContainer\n\n- ImageContainer: add ObjectFit (Fill, Contain, Cover, None, ScaleDown), sourceRect sub-rectangle cropping, and pure computeFitRects() math\n- ZMarkup: expose 'fit' attribute on ImageContainer via TagBuilder\n- Tests: verify all ObjectFit modes, sourceRect API, and ZMarkup fit parsing",
          "timestamp": "2026-12-03T21:57:49+01:00",
          "tree_id": "0693a5e38b337ec0299944e212a8900d52229eb1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/1de36a29734aa79ff131ece5abba70a755d15047"
        },
        "date": 1796332510265,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5304.28,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5215,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10609.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5283.44,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2956.23,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5748.3,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5709.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 11123.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5118.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2749.27,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "da841b43d2172c05fdc9995f752c8c89c4305f0a",
          "message": "feat(widgets): add SplitPane resizable two-pane container\n\n- SplitPane: add horizontal/vertical two-pane layout with draggable divider, pointer capture, keyboard adjustment, min-pane-size clamping, resize cursor on hover, and PART_SPLITTER (::splitter) styling\n- ZMarkup: register SplitPane with orientation, ratio, splitter-size, and min-pane-size attributes via TagBuilder\n- Tests: add SplitPane math, arrange, keyboard, ZMarkup, and ::splitter diagnostic tests",
          "timestamp": "2026-12-03T22:06:57+01:00",
          "tree_id": "924501b5553574284905377d6783be4af95376e6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/da841b43d2172c05fdc9995f752c8c89c4305f0a"
        },
        "date": 1796332854542,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6202.8,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6013.03,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 12540.5,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6166.89,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3251.58,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 6369.24,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 6319.95,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 12260.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5509.13,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2889.63,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "7adf1291759ea9d8f599e25bab9062df11c8a5a3",
          "message": "feat(widgets): add TreeView, TreeItem lazy-expand, and header-only FlatTreeModel\n\n- TreeView/TreeItem: add scrollable hierarchical tree widget with per-depth indentation, :checked row selection, keyboard navigation, ZMarkup tags, and setForceExpandable() for lazy-loaded branches (Each/async)\n- FlatTreeModel: add header-only non-owning tree-to-flat-row projection supporting value and pointer children, O(1) collapsed branches, persistent expanded/selected state, and keyboard navigation for virtualized trees\n- Tests: add TreeView hierarchy/keyboard/ZMarkup/Each lazy-load tests and FlatTreeModel projection tests",
          "timestamp": "2026-12-04T12:52:59+01:00",
          "tree_id": "a8defdfc4daea0d82a78b6c3d227285bb192ef47",
          "url": "https://github.com/zLouis043/ZenitUI/commit/7adf1291759ea9d8f599e25bab9062df11c8a5a3"
        },
        "date": 1796385573824,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5308.13,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5238.53,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10823.1,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5346.17,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2989.98,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5708.48,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5701.69,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10764.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5012.39,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2650.94,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "665785e5253ebd2b375ee1b16295727c32750db1",
          "message": "feat(widgets): add MenuBar, Menu, MenuItem, MenuSeparator, and structured ContextMenu\n\n- MenuBar/Menu/MenuItem/MenuSeparator: add application menu bar with click-toggle, hover-switching, right-aligned shortcuts, checkable items, dividers, nested submenus, per-frame keyboard consumption guard, and structured ContextMenu(std::vector<MenuEntry>)\n- ZMarkup: register MenuBar, Menu, MenuItem, and MenuSeparator via TagBuilder (33 built-in tags)\n- Tests: add menu lifecycle, submenu/menubar keyboard navigation, standalone ContextMenu, and ZMarkup declaration tests",
          "timestamp": "2026-12-04T13:12:28+01:00",
          "tree_id": "2d3087d7dcfb6be01acfbad05ce22cbef7a3550b",
          "url": "https://github.com/zLouis043/ZenitUI/commit/665785e5253ebd2b375ee1b16295727c32750db1"
        },
        "date": 1796386746672,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5387.25,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5361.94,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10047.2,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5475.75,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3029.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 6016.95,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5856.66,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10495.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5072.43,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2827.86,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "96c458aaf7363deeb43918def0c6dc62e88e5ba1",
          "message": "fix(SplitPane): invalidate style cache when toggling splitter resize cursor\n\n- SplitPane: call style_.invalidateCache() and sync currentStyle.cursor in updateSplitterCursor() so ew-resize/ns-resize applies immediately on hover and resets cleanly on exit even while SplitPane retains focus\n- Tests: add regression test SplitPane.cursor_updates_on_hover_and_resets_while_focused",
          "timestamp": "2026-12-04T13:38:49+01:00",
          "tree_id": "c551ae2f223db96b59ba89978f5cc6f7b8863491",
          "url": "https://github.com/zLouis043/ZenitUI/commit/96c458aaf7363deeb43918def0c6dc62e88e5ba1"
        },
        "date": 1796388437008,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5404.68,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5358.79,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 10079.4,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5407.89,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3101.61,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5908.9,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5818.58,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 10960.2,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5312.47,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2822.14,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "f2875e0b0265a1b66781d7323b99db41f9ebc3bf",
          "message": "feat(layout): add native 2D CSS-style Grid layout engine and ZStyle properties\n\n- Core/Layout: add LayoutType::Grid, GridTrack (px/%/fr/auto/repeat), GridPlacement (line/span/auto), and 2D placement/track-sizing solver in Measure.cpp with RTL mirroring and ScrollView support\n- ZStyle: add column-gap, row-gap, grid-template-columns, grid-template-rows, grid-column, and grid-row to BUBBLE_STYLE_PROPS, StyleSpecs, and Debug::toString\n- ZMarkup: register Grid container tag (34 built-in tags)\n- Tests: add Grid track sizing, spans/auto-flow, @media responsiveness, RTL mirroring, and invalid ZStyle diagnostic tests",
          "timestamp": "2026-12-04T14:16:01+01:00",
          "tree_id": "37edcda6ce1b28161bb0364d76aa5f088519d271",
          "url": "https://github.com/zLouis043/ZenitUI/commit/f2875e0b0265a1b66781d7323b99db41f9ebc3bf"
        },
        "date": 1796390729179,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5595.57,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5520.54,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 11660.6,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5719.58,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3154.65,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5982.92,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5893.59,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 11739.5,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5399.18,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2768.88,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "0e515c8b4f768eac7da02116899479955e9f601c",
          "message": "feat(widgets): add virtualized Table widget and fix VirtualView horizontal scroll bounds\n\n- Table/TableColumn: add virtualized data table with sticky horizontally-synced header, draggable column resizing with min-width clamping, clickable column sorting, custom cell factory + zero-copy text provider, row selection, and keyboard navigation\n- VirtualView: re-measure contentSize after arrange() materializes rows so maxScrollX reflects natural row width on the first frame\n- ZMarkup: register Table and TableColumn built-in tags (36 built-in tags)\n- Tests: add sorting, drag-resize clamping, 10k-row virtualization/keyboard, custom cell factory, and sticky header sync tests",
          "timestamp": "2026-12-04T15:07:59+01:00",
          "tree_id": "f43a0408cc8face91eb2ec9b3793b8f1551a22a5",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0e515c8b4f768eac7da02116899479955e9f601c"
        },
        "date": 1796393811892,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 7452.05,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 7318.71,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14758,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 7714.77,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 4199.78,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7610.91,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7373.83,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 14789.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6677.87,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3453.78,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "130116a7c6b25e2e4e5f1a82c51f5f3d181a91e1",
          "message": "fix(VirtualView): size horizontally-scrollable rows to content width and prevent idle dirty loops\n\n- VirtualView: size materialized rows to max(viewport, naturalWidth) when overflow-x is auto/scroll so rows are not culled or unclickable past one viewport width\n- VirtualView: cache appliedWidth per Entry so computeIntrinsicSize() avoids dirtying idle rows via non-const getInlineBase()\n- Layout: invalidate lastMeasureW_/lastMeasureH_ in snapStyleImmediate() so subsequent measure() observes snapped inline values\n- Tests: add Table.horizontal_scroll_past_viewport_width_keeps_rows_visible_and_clickable",
          "timestamp": "2026-12-04T19:00:36+01:00",
          "tree_id": "8a966baf66ed70e4e40714d577f2579df25277a5",
          "url": "https://github.com/zLouis043/ZenitUI/commit/130116a7c6b25e2e4e5f1a82c51f5f3d181a91e1"
        },
        "date": 1796407652985,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 6978.35,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 6822.52,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14644.8,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 6883.65,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3797.38,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7424.85,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7081.89,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 13238.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6277.99,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3339.96,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "52c3fa14edf8cc3c5a0c752b109a28d89fe2250e",
          "message": "feat(examples): add 16_data_table showcasing virtualized Table with 10,000 rows\n\n- Add examples/16_data_table/main.cpp with 9 declarative TableColumn descriptors, 10,000-row dataset, zero-copy CellTextProvider, custom CellFactory pills and CPU bars, live search/status filters, multi-column sorting, drag resize, and sticky horizontal header sync",
          "timestamp": "2026-12-04T19:00:55+01:00",
          "tree_id": "c821dbbb4656d93bcb7534cc396f2ea2ba0fe42c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/52c3fa14edf8cc3c5a0c752b109a28d89fe2250e"
        },
        "date": 1796408073452,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 7230.99,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 7176.65,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 15397,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 7139.86,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 4025.81,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 7713.55,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 7503.26,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 14382.7,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 6949.3,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 3600.34,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "87ac6ee5674533f3535874ae2555768534ec915e",
          "message": "fix(bench): migrate Value benchmarks from terms to termAt()\n\n- Update benchmarks/benches.cpp to read coefficients via Value::termAt(0) after compacting Value to 8 bytes",
          "timestamp": "2026-12-04T21:30:20+01:00",
          "tree_id": "9809e3e854f9013deede064ac28324aac7f73d8d",
          "url": "https://github.com/zLouis043/ZenitUI/commit/87ac6ee5674533f3535874ae2555768534ec915e"
        },
        "date": 1796416565305,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 3926.67,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 3686.67,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 11773.5,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 3506.49,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 1996.78,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 4121.98,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 3965.8,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 8110.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 3550.99,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 1806.31,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "4a7c0f7dacdc1bcc5056a69a68f801cb6decc435",
          "message": "fix(tests): make Layout sizeof budget portable across STL ABIs and update docs\n\n- tests/test_memory_footprint.cpp: express sizeof(Layout) budget relative to sizeof(std::function) and STL container sizes so MSVC passes alongside GCC/Clang\n- README.md & docs/Guides.dox: fix broken links, document Grid/Table/desktop widgets, link examples 14-16, and note post-1.0 screen-reader A11y status\n- ROADMAP.md & zenitui_technical_backlog.md: mark completed parser diagnostics, memory footprint, Grid/Table, and desktop widget items",
          "timestamp": "2026-12-04T23:29:15+01:00",
          "tree_id": "1fcd9f52fe5cddbcf5f1271345e5367917015773",
          "url": "https://github.com/zLouis043/ZenitUI/commit/4a7c0f7dacdc1bcc5056a69a68f801cb6decc435"
        },
        "date": 1796423934103,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5404.98,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5379.3,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 14372.8,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5452.78,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 3022.57,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 6087.1,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5869.33,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 11567.6,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 5056.24,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2798.53,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "38806a62a03fe097e97b35f9b7418ab004e4616d",
          "message": "feat(inspector): complete T1D Perf/Diag tabs, UX polish, example 17, and full docs\n\n- Inspector: add 120-sample FrameTimeGraph, InspectorPerfStats, live DiagnosticSink tab, element.style per-property undo/reset, class chips, tooltips, and Push/Overlay app viewport shrinking\n- Inspector: fix VirtualView horizontal measurement explosion (overflow-x: hidden) and render Tooltip portals via inspectorCtx.renderFrame()\n- Examples & Tests: add responsive 17_inspector showcase and Inspector_T1D tests (14 Inspector tests total)\n- Docs: add dedicated docs/inspector.dox guide, grp_inspector Doxygen module, and README integration docs",
          "timestamp": "2026-12-06T18:40:44+01:00",
          "tree_id": "6777115c996248b55516ac82a5cd326215e88d8e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/38806a62a03fe097e97b35f9b7418ab004e4616d"
        },
        "date": 1796579242837,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 5396.46,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5324,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 16932.7,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 5293.11,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2971.04,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5702.3,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5750.82,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 11302.9,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4870.08,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2658.58,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "committer": {
            "email": "louis.003.lt@gmail.com",
            "name": "zLouis043",
            "username": "zLouis043"
          },
          "distinct": true,
          "id": "8bf9b44314f71383231bc408ba14c9dfda512c74",
          "message": "feat(text): add ZENITUI_TEXT_BACKEND=lite (stb_truetype) profile and zero-deps dist (T2)\n\n- TextEngine: split shaping, Bidi, and glyph rasterization behind internal detail::TextBackend (TextBackendFull.cpp vs TextBackendLite.cpp) while keeping atlas, LRU cache, layout, and batched draw shared\n- Third-party & CMake: vendor stb_truetype.h (STBTT_STATIC), gate FreeType/HarfBuzz/SheenBidi behind ZENITUI_TEXT_BACKEND=full, propagate profile in ZenitUIConfig.cmake, and emit dist/full + dist/lite packages\n- Tooling & CI: wire TEXT_BACKEND selection into Makefile and VS Code tasks, add offline zero-deps test-lite and package-smoke jobs in ci.yml, and update tests for both profiles\n- Docs & Repo: add THIRD_PARTY_NOTICES.md, update README.md, and tidy repository directory layout",
          "timestamp": "2026-12-08T15:26:02+01:00",
          "tree_id": "06378f798b5a45f48dc6094098b4dd9eecdbd50c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8bf9b44314f71383231bc408ba14c9dfda512c74"
        },
        "date": 1796740632720,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "raylib.frame.static_dashboard",
            "value": 4993.99,
            "unit": "us"
          },
          {
            "name": "raylib.render.static_dashboard",
            "value": 5006.48,
            "unit": "us"
          },
          {
            "name": "raylib.frame.rounded_cards_200",
            "value": 16831.6,
            "unit": "us"
          },
          {
            "name": "raylib.frame.virtual_scroll_10k",
            "value": 4913.93,
            "unit": "us"
          },
          {
            "name": "raylib.frame.filters_10",
            "value": 2934.42,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.static_dashboard",
            "value": 5198.4,
            "unit": "us"
          },
          {
            "name": "sdl3.render.static_dashboard",
            "value": 5188.71,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.rounded_cards_200",
            "value": 11699.2,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.virtual_scroll_10k",
            "value": 4861.48,
            "unit": "us"
          },
          {
            "name": "sdl3.frame.filters_10",
            "value": 2502.69,
            "unit": "us"
          }
        ]
      }
    ]
  }
}