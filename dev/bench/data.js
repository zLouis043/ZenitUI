window.BENCHMARK_DATA = {
  "lastUpdate": 1796740417071,
  "repoUrl": "https://github.com/zLouis043/ZenitUI",
  "entries": {
    "ZenitUI benchmarks": [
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
          "id": "03ae0f98ad127650ec4132cabbe9e3a298c8825d",
          "message": "Completed 4.2 of the ROADMAP.md. Now we skip ComputedStyle copy when no css animation in active",
          "timestamp": "2026-10-11T22:42:43+02:00",
          "tree_id": "45f3e393450d29d899482a477b2a3c81f6e79452",
          "url": "https://github.com/zLouis043/ZenitUI/commit/03ae0f98ad127650ec4132cabbe9e3a298c8825d"
        },
        "date": 1791751421364,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "Value x1 term (Px)",
            "value": 0.0099,
            "unit": "us"
          },
          {
            "name": "Value x2 terms (calc)",
            "value": 0.0435,
            "unit": "us"
          },
          {
            "name": "ComputedStyle default + assign",
            "value": 0.3693,
            "unit": "us"
          },
          {
            "name": "ComputedStyle copy",
            "value": 0.1349,
            "unit": "us"
          },
          {
            "name": "frame loop 100 nodes",
            "value": 8.3771,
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
          "id": "2f00a3884d2f5bc9cd1a0d4cb540f829c8a0de89",
          "message": "Fixed docs.yml that was previously forcing itself onto the benchmarks workflow deleting its history",
          "timestamp": "2026-10-11T22:52:50+02:00",
          "tree_id": "e5a2ea74b6fdc05327f107363c385ec30e165bd1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/2f00a3884d2f5bc9cd1a0d4cb540f829c8a0de89"
        },
        "date": 1791752022618,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "Value x1 term (Px)",
            "value": 0.0084,
            "unit": "us"
          },
          {
            "name": "Value x2 terms (calc)",
            "value": 0.0425,
            "unit": "us"
          },
          {
            "name": "ComputedStyle default + assign",
            "value": 0.2896,
            "unit": "us"
          },
          {
            "name": "ComputedStyle copy",
            "value": 0.1101,
            "unit": "us"
          },
          {
            "name": "frame loop 100 nodes",
            "value": 6.9473,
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
          "id": "cf13e87f3e1b3e945e05f655a89d1331ed763de5",
          "message": "Still trying to make benchmarks and docs live together",
          "timestamp": "2026-10-11T22:57:15+02:00",
          "tree_id": "1a448c193f1076ba9a2ba8ae9a003c2a87d9b3ff",
          "url": "https://github.com/zLouis043/ZenitUI/commit/cf13e87f3e1b3e945e05f655a89d1331ed763de5"
        },
        "date": 1791752314894,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "Value x1 term (Px)",
            "value": 0.0084,
            "unit": "us"
          },
          {
            "name": "Value x2 terms (calc)",
            "value": 0.0425,
            "unit": "us"
          },
          {
            "name": "ComputedStyle default + assign",
            "value": 0.2878,
            "unit": "us"
          },
          {
            "name": "ComputedStyle copy",
            "value": 0.1097,
            "unit": "us"
          },
          {
            "name": "frame loop 100 nodes",
            "value": 6.9391,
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
          "id": "b637452435441915f15a39ec972bfc427373b332",
          "message": "Completed 4.3 of the ROADMPA.md: index Theme rules by tag; rebuild benchmark suite",
          "timestamp": "2026-10-12T11:52:45+02:00",
          "tree_id": "14aaab1c0e50c60706ea5f3573d3261f92248b58",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b637452435441915f15a39ec972bfc427373b332"
        },
        "date": 1791798843963,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 348.526,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.76357,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124511,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.051901,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0383898,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.790141,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.971209,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.390528,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 11.3055,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 267.945,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.2087,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.4323,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934119,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 233.635,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 2015.79,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 236.368,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 338.218,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 485.744,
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
          "id": "b3248fcdde8dac777eaf778d807b1fd0225d990a",
          "message": "Added mor e benchmarks to cover more realistic cases",
          "timestamp": "2026-10-12T12:23:17+02:00",
          "tree_id": "99e13ed9d1715fb74e47a3ceb97eff326c24742b",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b3248fcdde8dac777eaf778d807b1fd0225d990a"
        },
        "date": 1791800649610,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 170.481,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.65132,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00812138,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0345372,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0295534,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.437039,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.511106,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.192563,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 6.53281,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 142.711,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.89382,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 5.58496,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00456752,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 114.261,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 1123.55,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 119.64,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 176.61,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 241.566,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 127.614,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 334.299,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 1141.21,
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
          "id": "cf17e3dc76235aa3fc5f926a754cfc2b21c55feb",
          "message": "Completed 4.4 of the ROADMAP.md, added another benchmark and test and updated docs",
          "timestamp": "2026-10-12T14:10:03+02:00",
          "tree_id": "2d32198fe35041bd46563edd9ac95ed2149700ee",
          "url": "https://github.com/zLouis043/ZenitUI/commit/cf17e3dc76235aa3fc5f926a754cfc2b21c55feb"
        },
        "date": 1791807071321,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.145,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.81264,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124782,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0519025,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438496,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.80556,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.972605,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.404388,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 14.832,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 64.1141,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 276.74,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.5043,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.15888,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00935161,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 236.856,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 2099.31,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 241.107,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 342.967,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 487.688,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 263.494,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 680.933,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 2368.25,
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
          "id": "c0a7823f8a7c34157e6abe2cb27f96701341d7df",
          "message": "Build defaults to -O2, so that the benchmarks now measure an optimized build of the framework.",
          "timestamp": "2026-10-12T14:51:34+02:00",
          "tree_id": "99f6e2befd40dec6c4a1a32903c334001b195375",
          "url": "https://github.com/zLouis043/ZenitUI/commit/c0a7823f8a7c34157e6abe2cb27f96701341d7df"
        },
        "date": 1791809604909,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 333.082,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.6593,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0117084,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0506721,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0399619,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.737261,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.905633,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.340483,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.12332,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.6401,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.2112,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.3804,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.94686,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0066705,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.9149,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 314.641,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 42.542,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 103.848,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 84.1184,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 46.0615,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 113.259,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 448.603,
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
          "id": "88bb8910d15e031994b02c7c2e3a14e126c8ab25",
          "message": "Completed 4.5 of the ROADMAP.md. Now isInheritedProp is optimized. Added a new benchmark and test, updated docs",
          "timestamp": "2026-10-12T15:07:23+02:00",
          "tree_id": "d6691a58960e18fc59cc1fc77306b6e4c0c2ae88",
          "url": "https://github.com/zLouis043/ZenitUI/commit/88bb8910d15e031994b02c7c2e3a14e126c8ab25"
        },
        "date": 1791810507974,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 170.138,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.69636,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00861414,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0347796,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0291457,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.438325,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.522408,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.482189,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.193877,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.836219,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 19.8367,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.7958,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.84,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.02533,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00459678,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 19.2313,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 184.559,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 20.3135,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 55.4819,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 44.6985,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 23.6915,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.1349,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 220.507,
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
          "id": "6deb44535f6d19c8044302e9b2d06241ded24f1c",
          "message": "added benchmark for 4.6, completed phase 4 of the ROADMAP.md, updated docs.",
          "timestamp": "2026-10-12T15:15:59+02:00",
          "tree_id": "faae354d5715d2d78ed1d2153b5a8d61c345d02b",
          "url": "https://github.com/zLouis043/ZenitUI/commit/6deb44535f6d19c8044302e9b2d06241ded24f1c"
        },
        "date": 1791811075388,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 378.007,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.81669,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0140604,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0622875,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0637385,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.833154,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.995668,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.898367,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.341619,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.949878,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 36.691,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 48.4058,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.6021,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.61436,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 32.145,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0105445,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.6092,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 330.104,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 42.5712,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 107.227,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 84.3031,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 45.3951,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 117.66,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 446.544,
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
          "id": "d8f84330580b08f289ea858de6b1c36583a5e101",
          "message": "Fixed the 5.4a of the ROADMAP.md. Now chained filters are enabled. Updated src, test, example and docs",
          "timestamp": "2026-10-12T20:15:17+02:00",
          "tree_id": "a62c5231e6ce4877667eb20c9da058ba078c399c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d8f84330580b08f289ea858de6b1c36583a5e101"
        },
        "date": 1791828990132,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 217.301,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.10957,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00875175,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0388793,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0297356,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.533453,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.650913,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.557391,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.25284,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.942001,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 24.0668,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 29.6938,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.0313,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.80681,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 20.5234,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00480347,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 26.9254,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 192.031,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 28.0243,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 67.3068,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 54.6843,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 30.2762,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 72.2322,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 328.629,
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
          "id": "dc046a6c7e1d259851df2525a9a6874d7e1e2a66",
          "message": "Closed the 5.4b closing the 5.4 in the ROADMAP.md, it is just a change in docs, left a single check just as a reminder for the future",
          "timestamp": "2026-10-12T21:27:20+02:00",
          "tree_id": "3e76eeb3f0c5b7004fc17d62fd3aa4adf67dcd02",
          "url": "https://github.com/zLouis043/ZenitUI/commit/dc046a6c7e1d259851df2525a9a6874d7e1e2a66"
        },
        "date": 1791833307562,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 344.55,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.78222,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124494,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0520682,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438854,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.805805,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.950117,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.88705,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.372852,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.03337,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.1459,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.2027,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.6602,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.76853,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.9959,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00933987,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 43.6117,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 325.537,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.2497,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 115.158,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 93.8194,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 49.8461,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 124.546,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 480.204,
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
          "id": "0b8af1762040f45ac9181c7cf3905448c08b1d98",
          "message": "Done 5.8 of the ROADMAP.md",
          "timestamp": "2026-10-12T22:57:02+02:00",
          "tree_id": "e384f1a5031cda5493e9bb9d953efbf950287200",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0b8af1762040f45ac9181c7cf3905448c08b1d98"
        },
        "date": 1791838720472,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 347.106,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.81692,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124576,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0519954,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0441622,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.807823,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.966329,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.885056,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.369944,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.02569,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.3971,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.2742,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.7576,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.55492,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.4826,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00936587,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 44.2648,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 327.763,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 48.498,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 113.796,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 94.6653,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 49.8912,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 123.851,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 485.335,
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
          "id": "df352916be9285a4e5305757a3ca25e495ca8426",
          "message": "Closed 5.7 of the ROADMAP.md, modified Popup, Dropdown, Modal widgets, updated docs added tests",
          "timestamp": "2026-10-12T23:07:22+02:00",
          "tree_id": "869445f4a72f1ed304b61c57c2e2d2f43e8df071",
          "url": "https://github.com/zLouis043/ZenitUI/commit/df352916be9285a4e5305757a3ca25e495ca8426"
        },
        "date": 1791839308877,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 345.574,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.77028,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.014092,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0622013,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0642304,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.838427,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.00378,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.894193,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.348035,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.935778,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 36.0293,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.2857,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.9817,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.72198,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.5106,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0105488,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 43.0194,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 322.915,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.1155,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 107.195,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 89.3756,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.0993,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 120.328,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 451.754,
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
          "id": "2ef3be258cb75f033d4dc0c2cb0bd9adfe6f97ad",
          "message": "Completed 5.6 of ROADMAP.md, added tests and updated docs",
          "timestamp": "2026-10-13T12:13:05+02:00",
          "tree_id": "cc38dc5ef9b3a05229fa430466139cd42fea7da1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/2ef3be258cb75f033d4dc0c2cb0bd9adfe6f97ad"
        },
        "date": 1791886450190,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 298.114,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.1666,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0102351,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0451157,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0357597,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.656391,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.79582,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.747543,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.325968,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.1137,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 32.7702,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 39.7121,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 13.6488,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.38713,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 23.4213,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00611659,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.1972,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 257.145,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 38.1373,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 92.3922,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 74.5702,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 40.6084,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 96.9741,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 405.988,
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
          "id": "1434272fa97a545b8ff8bc4158c248e1a1dfaf92",
          "message": "Closed new points in 5th chapther of the ROADMAP, the 5.12a-d. Fixed some missing documentations. Added tests",
          "timestamp": "2026-10-13T13:12:25+02:00",
          "tree_id": "1789ce0b92d70ec1dbf4caade9bcd9daf0f9ab48",
          "url": "https://github.com/zLouis043/ZenitUI/commit/1434272fa97a545b8ff8bc4158c248e1a1dfaf92"
        },
        "date": 1791890031363,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 345.92,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.82063,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124833,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0526155,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.04378,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.803095,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.950051,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.894548,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.366581,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04235,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.7648,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.5968,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.7422,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.66418,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.9727,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934298,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.7406,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 324.114,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.6893,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 113.412,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 92.5774,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.0847,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 120.43,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 459.848,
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
          "id": "ad5c7443c39a1acbec5e0e8566358bf4f4504dc9",
          "message": "Completed 5.13 of the ROADMAP.md, added tests, updated docs",
          "timestamp": "2026-10-13T14:41:22+02:00",
          "tree_id": "52ad240329ad371f11e2807ca79b0bf55f3f586e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ad5c7443c39a1acbec5e0e8566358bf4f4504dc9"
        },
        "date": 1791895381674,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 349.653,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.87381,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.012564,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0521838,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0476705,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.797261,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.94233,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.90738,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.392968,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04043,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.2475,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.1355,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.4802,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.23301,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 34.0334,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00933935,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.1647,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 329.491,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 44.2238,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 110.963,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 89.0236,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 46.7751,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 119.795,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 450.693,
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
          "id": "fb6bc9d3d6fde5e9825b1bd834ee7bc8745af017",
          "message": "Added and completed 5.14 of the ROADMAP.md",
          "timestamp": "2026-10-13T15:12:52+02:00",
          "tree_id": "e0c9c8ef03f59d6b6ca355bcbff8140920edbaf4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/fb6bc9d3d6fde5e9825b1bd834ee7bc8745af017"
        },
        "date": 1791897276200,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 343.278,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.79405,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0125858,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.052381,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438326,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.796685,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.972733,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.875115,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.365117,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.02837,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 40.9045,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 51.1586,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.2021,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.71862,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 34.2076,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934055,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.807,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 331.218,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.7088,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 117.029,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 92.8258,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.2581,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 122.17,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 477.296,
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
          "id": "3b2b48f0e66b573e8dc2c76a31a5c1fb2e03f48b",
          "message": "Closed 5.10 and 5.10a, updated docs",
          "timestamp": "2026-10-13T16:15:42+02:00",
          "tree_id": "14df85c9a72eadc2f2f41952ee1944a1ecefc32e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3b2b48f0e66b573e8dc2c76a31a5c1fb2e03f48b"
        },
        "date": 1791901018962,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 163.945,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.58591,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00787438,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0348956,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0292525,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.425073,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.518159,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.464483,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.187615,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.832106,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 19.891,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.0046,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.86667,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 4.12778,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.4034,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00443663,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 19.3663,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 183.261,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 20.2173,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 51.2933,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 39.8692,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 21.8122,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 57.7113,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 220.392,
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
          "id": "c0743f9b16357c4a8c55ad45260cef4e264de5aa",
          "message": "Replaced shiftHeld with ModifierState struct",
          "timestamp": "2026-10-13T21:49:03+02:00",
          "tree_id": "afd904eafa53909d97962243d517782d5c544261",
          "url": "https://github.com/zLouis043/ZenitUI/commit/c0743f9b16357c4a8c55ad45260cef4e264de5aa"
        },
        "date": 1791921033246,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 350.77,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.87276,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0121423,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0530597,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0421977,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.757238,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.925205,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.842581,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.362839,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.17072,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.7481,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 46.4371,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.5841,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.95994,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 28.3607,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00714202,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.3004,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 298.825,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 44.1145,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.745,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 86.509,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 47.6821,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 114.993,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 454.916,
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
          "id": "8436bdd49c4a16f02e4133612e354bf8cb27bedf",
          "message": "Replaced 19 bool fields with three bitfield structs",
          "timestamp": "2026-10-16T16:52:51+02:00",
          "tree_id": "313d7dc6a0d248b3fc4814bb701535bc265a60ff",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8436bdd49c4a16f02e4133612e354bf8cb27bedf"
        },
        "date": 1792162435204,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 343.487,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.80506,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0127985,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0523072,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438061,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.790574,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.954905,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.871809,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.361619,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.02874,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.7005,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.8848,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.4127,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 6.49704,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.5177,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00933331,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.8688,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 317.476,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.2496,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 110.856,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 87.9991,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 47.2203,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 119.578,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 455.092,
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
          "id": "83a5a4ecb585724136e879dfeaa65e8f325fd84a",
          "message": "Updated docs, now they follow the bitfield flags structure",
          "timestamp": "2026-10-16T21:47:06+02:00",
          "tree_id": "6779497342bf12b6f0a3636b685e71972a9c1404",
          "url": "https://github.com/zLouis043/ZenitUI/commit/83a5a4ecb585724136e879dfeaa65e8f325fd84a"
        },
        "date": 1792180107556,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 347.672,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.84361,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.012486,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0520703,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438353,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.83729,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.971673,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.909932,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.373799,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.01824,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.4625,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.5174,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.9956,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.17631,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.7778,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00933855,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.5906,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 324.898,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.1024,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 111.869,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 89.8413,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 46.6296,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 118.94,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 448.679,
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
          "id": "db5060a0a7b9eb188dcdcdb9ec6b19b55cd92d8a",
          "message": "Working on input, expanding PointerState and UIContext to per-button arrays",
          "timestamp": "2026-10-16T23:34:11+02:00",
          "tree_id": "f12b6363c11c2771e16ef0c1bfef74740daea2ef",
          "url": "https://github.com/zLouis043/ZenitUI/commit/db5060a0a7b9eb188dcdcdb9ec6b19b55cd92d8a"
        },
        "date": 1792186526102,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 256.812,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.77734,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0109036,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0483567,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0497028,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.640147,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.775993,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.68042,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.272053,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.14608,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.8844,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 37.5373,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.4591,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 5.44367,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.1061,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00817512,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 30.6253,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 254.444,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 32.1986,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 78.834,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 64.0025,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 34.7896,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 88.1871,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 337.997,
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
          "id": "b3bf5f4ba2d11c00a5ced120d3cfb85a37368883",
          "message": "Updated README.md and ROADMAP.md, preparing for the docs and example commit of the 5.15 of the ROADMAP.md",
          "timestamp": "2026-10-18T11:34:08+02:00",
          "tree_id": "907a2784007e22408c3e4218eba52c56b20300f6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b3bf5f4ba2d11c00a5ced120d3cfb85a37368883"
        },
        "date": 1792316116672,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.344,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.80874,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124434,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0518614,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0438156,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.792821,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.947892,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.883033,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.372789,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.0425,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.4395,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.5939,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.4709,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 6.04155,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.5042,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0093574,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.769,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 326.739,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 46.57,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 115.118,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 90.9709,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.3513,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 121.195,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 465.54,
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
          "id": "756c9c0600e74b4479c3ac1fc87a9d5212f73971",
          "message": "Added examples to CI so we can catch api drift",
          "timestamp": "2026-10-18T11:39:24+02:00",
          "tree_id": "0e64ce3cdbf851a2346481944cc0d29c81c64551",
          "url": "https://github.com/zLouis043/ZenitUI/commit/756c9c0600e74b4479c3ac1fc87a9d5212f73971"
        },
        "date": 1792316445339,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 333.471,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.6913,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0120525,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0513308,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0399103,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.724418,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.916112,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.808263,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.34901,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.14119,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.1993,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.2418,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.3372,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.95224,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.5616,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00691119,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 43.5264,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 295.73,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 44.7386,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 105.152,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 88.4632,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.3325,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 115.237,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 452.349,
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
          "id": "e0f13bde54c1e9d46a6ac7237ecc7df7810f0c2d",
          "message": "Addeded docs/architecture/PROPOSALS.md, so we can keep track not only with what we need to do on the ROADMAP.md but also future ideas",
          "timestamp": "2026-10-18T12:48:02+02:00",
          "tree_id": "b9f263948a07b1b2c5f0e5b0411efce700407f70",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e0f13bde54c1e9d46a6ac7237ecc7df7810f0c2d"
        },
        "date": 1792320533072,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 179.993,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.7357,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00830013,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0361791,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.029919,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.451885,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.517755,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.466176,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.193015,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.845743,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 19.9429,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.3896,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.78641,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.9459,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.0548,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0044456,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 19.7552,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 182.843,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 20.9268,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 55.5244,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 41.8337,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 23.0729,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.7192,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 224.686,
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
          "id": "b274f7d5ee6a518ca5fe8f725eef25cacf2255e9",
          "message": "Added ref logic adding and completing the 5.16 from the ROADMAP.md, come from the PROPOSALS.md. Updated docs and tests",
          "timestamp": "2026-10-18T18:06:15+02:00",
          "tree_id": "ffa8ae6becf9856038d3c54f4e82c3bfede695ec",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b274f7d5ee6a518ca5fe8f725eef25cacf2255e9"
        },
        "date": 1792339634267,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 345.47,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.90695,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124509,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0519404,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0436315,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.795947,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.943285,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.907517,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.367043,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04208,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.681,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 54.1773,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.8769,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.63279,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.5279,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934844,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 45.5618,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 336.236,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 48.2368,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 113.118,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 94.739,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 50.6325,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 125.768,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 491.851,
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
          "id": "73462f42adb368595764f36d7fffe8ccfc31fb85",
          "message": "Fix ROADMAP.md 1.10, clear context pointers in ~Layout",
          "timestamp": "2026-10-19T12:22:29+02:00",
          "tree_id": "349119ac2da62fcb8b97a458d4154c46e987ec06",
          "url": "https://github.com/zLouis043/ZenitUI/commit/73462f42adb368595764f36d7fffe8ccfc31fb85"
        },
        "date": 1792405432141,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.023,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.93477,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124914,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0521664,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0439273,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.800988,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.94914,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.889734,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.383512,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04147,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.6681,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.2141,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.4736,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.16786,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.625,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00933061,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 45.0968,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 330.278,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.1688,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 116.559,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 96.2374,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 51.1748,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 126.39,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 487.027,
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
          "id": "add8f5aceec47d97510e38ffdd2183877b8042a9",
          "message": "Fixed test_interaction.cpp fail, pushing to check the CI",
          "timestamp": "2026-10-19T12:38:50+02:00",
          "tree_id": "2d4a3eadb6245ae1fdb932fdd5b157b1c03b33fd",
          "url": "https://github.com/zLouis043/ZenitUI/commit/add8f5aceec47d97510e38ffdd2183877b8042a9"
        },
        "date": 1792406417507,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 343.542,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.07582,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0120692,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0521302,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0410275,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.758863,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.957828,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.828029,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.360333,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.18536,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.5903,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.2928,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.6702,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.5828,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.4975,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0067679,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 44.4414,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 299.533,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 46.4526,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 108.359,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 91.252,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 49.5557,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 117.243,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 465.851,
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
          "id": "5a8ace81d0e35b476196e008f23a992fe827ed65",
          "message": "Added second proposal Bindable<T> for lightweight data binding, added tests",
          "timestamp": "2026-10-19T12:44:10+02:00",
          "tree_id": "342f1b1e93603cb29a288f348abb5a4ff036a870",
          "url": "https://github.com/zLouis043/ZenitUI/commit/5a8ace81d0e35b476196e008f23a992fe827ed65"
        },
        "date": 1792406730997,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 339.055,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.9012,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0125801,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0524534,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0437422,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.795528,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.973729,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.883972,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.380286,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04133,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.9518,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.6766,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.5448,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.7108,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.5459,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934578,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 45.4418,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 331.956,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 48.0949,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 116.985,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 94.5422,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 51.6097,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 125.842,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 486.96,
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
          "id": "858116b819b2eeaf379a796c0a8f47282d400ade",
          "message": "Added and updated docs to introduce the new Bindable<T> feature",
          "timestamp": "2026-10-19T12:55:33+02:00",
          "tree_id": "c85994eab265c8f81f0867e850f30b259fbd8869",
          "url": "https://github.com/zLouis043/ZenitUI/commit/858116b819b2eeaf379a796c0a8f47282d400ade"
        },
        "date": 1792407410726,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 327.879,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.81686,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0115565,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0479812,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0395939,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.757148,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.907725,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.832263,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.35759,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.07872,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.7207,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.8887,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.5562,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.8459,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 28.563,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0067963,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.4154,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 316.81,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 43.853,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.941,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 83.7187,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 45.9771,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 112.548,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 503.56,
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
          "id": "bae9faff87777eb80a3861afb4cfb41e638b2a5a",
          "message": "Fix, shrink containers after child removal ROADMAP.md 1.11",
          "timestamp": "2026-10-19T13:25:34+02:00",
          "tree_id": "d7ef53c8650a023724fcb501bf84744803f442b6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/bae9faff87777eb80a3861afb4cfb41e638b2a5a"
        },
        "date": 1792409192459,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.173,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.81624,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0109026,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0482762,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0492499,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.62961,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.741875,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.661427,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.271281,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.13836,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 28.194,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 37.5231,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8588,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 8.77004,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.6695,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00818125,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 31.3196,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 244.534,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 33.474,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 82.319,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 65.271,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 35.649,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 89.5561,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 341.236,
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
          "id": "3b40ae0ab27ff9fcad7d258880dfcb1f26314e27",
          "message": "Fix Bindable snippets in docs",
          "timestamp": "2026-10-19T13:26:14+02:00",
          "tree_id": "6e71544ca8d8468ee74daf8eac4448f122b1c334",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3b40ae0ab27ff9fcad7d258880dfcb1f26314e27"
        },
        "date": 1792409248803,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.561,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.89457,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0124537,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0524664,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0439049,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.810128,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.962841,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.885788,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.380877,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.03195,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.8831,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 51.397,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.8367,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.41508,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.0647,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00935512,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 43.5769,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 317.792,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.9577,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 115.484,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 90.69,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 49.1154,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 121.274,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 471.475,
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
          "id": "251e7dd28a87ad69eb084bcc73d91a5f750103e5",
          "message": "Added new example 12 for Bindable<T>",
          "timestamp": "2026-10-19T13:26:51+02:00",
          "tree_id": "54a6712b00e94441460276e5c18421c21bd22e57",
          "url": "https://github.com/zLouis043/ZenitUI/commit/251e7dd28a87ad69eb084bcc73d91a5f750103e5"
        },
        "date": 1792409320388,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 329.79,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.80518,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0112306,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0477583,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0418372,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.756799,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.917531,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.833418,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.355175,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.11141,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.3743,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.2394,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.2415,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.5674,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 28.4333,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00664249,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.8086,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 301.949,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 43.4476,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 105.684,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 82.9949,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 45.232,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 110.227,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 494.276,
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
          "id": "4f4d2654c6c3fe6efa965d34dec785d5c251fedd",
          "message": "Completed 5.3 of the ROADMAP.md, added tests and updated docs",
          "timestamp": "2026-10-27T16:46:57+01:00",
          "tree_id": "a9ffe4c7f926f7041827f595c5636aa6f7d5c033",
          "url": "https://github.com/zLouis043/ZenitUI/commit/4f4d2654c6c3fe6efa965d34dec785d5c251fedd"
        },
        "date": 1793116121705,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 194.371,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.29863,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00854733,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0406945,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0324052,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.665261,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.675378,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.68018,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.242016,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.8682,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.6301,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 31.0016,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.36287,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.9191,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.9331,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00455675,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.1657,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 211.57,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 26.1781,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 65.7904,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 51.6202,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 28.5958,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 72.9399,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 279.161,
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
          "id": "029b8c0fa55224c6103c7c96acf987a8c790394f",
          "message": "Started 5.1 of the roadmap.md. Bug fixes for interaction between clip and effects. Update test and docs",
          "timestamp": "2026-10-27T22:28:44+01:00",
          "tree_id": "d01d9151f904954d6b21c00792aa4357454b40e6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/029b8c0fa55224c6103c7c96acf987a8c790394f"
        },
        "date": 1793136598778,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 290.106,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.9077,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0114919,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0572083,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0503782,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.780326,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.949627,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.818269,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.361396,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.12507,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.8704,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 46.5923,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.1177,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.7658,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 25.6545,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00822271,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.5731,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 305.872,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.3751,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 99.5207,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.206,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 43.2684,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 110.474,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 418.283,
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
          "id": "558ba3a0bdbbd6abbded256a829d9f34eca31321",
          "message": "Completed 5.5 of the ROADMAP.md, added tests and updated docs.",
          "timestamp": "2026-10-28T12:25:00+01:00",
          "tree_id": "0a4b01aabe0feeab3f8078b4959627fdf968e43c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/558ba3a0bdbbd6abbded256a829d9f34eca31321"
        },
        "date": 1793186804113,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 175.869,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.09932,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00801071,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0390123,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.030472,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.50132,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.601029,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.531466,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.239061,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.805845,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 24.0555,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 29.2543,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.12476,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.1453,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 19.7395,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00465665,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 22.9811,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 200.309,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 24.5563,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 61.3564,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 48.4395,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 25.8989,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 66.6496,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 251.715,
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
          "id": "3413b657cd3f32bdff179ee190a51e52d032501c",
          "message": "Completed 5.1 of the ROADMAP.md, added tests and updated docs",
          "timestamp": "2026-10-28T12:39:57+01:00",
          "tree_id": "4c259d272531f225cf7ce08e75da7f2d35d94302",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3413b657cd3f32bdff179ee190a51e52d032501c"
        },
        "date": 1793187687683,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 175.64,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.11694,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00797543,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0368222,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0299933,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.494255,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.602429,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.528203,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.240829,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.810139,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.2562,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 28.941,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.77345,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 6.479,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 14.57,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00423747,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 22.8299,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 203.724,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 23.5613,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 60.6185,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 48.286,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 26.8581,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 69.041,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 254.622,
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
          "id": "a504b7d92b22b0a489ba159613e75d02f7b6925b",
          "message": "Fixed bug in Tooltip.hpp that made the tooltip go always on top of the relative widget, even if the widget was a y=0. Now it should work fine and flip.",
          "timestamp": "2026-10-28T12:47:51+01:00",
          "tree_id": "346ad1bd3135663953080073a814ae586b803b47",
          "url": "https://github.com/zLouis043/ZenitUI/commit/a504b7d92b22b0a489ba159613e75d02f7b6925b"
        },
        "date": 1793188160365,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 385.562,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.2551,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0127746,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0601339,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0465955,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.979755,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.2045,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.09587,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.49149,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.03401,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 51.3655,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 60.6089,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.3106,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.1065,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 37.4424,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00935832,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 50.8452,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 392.767,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.3293,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 134.793,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 105.595,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.4183,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 143.08,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 552.689,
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
          "id": "53359e679ec218e8e12c0834d99980b9c4d28eb3",
          "message": "Fixed drowdown navigation, text selection and disabled focus. Added separated styling options for selection box in the Textinput and for dropdown items.",
          "timestamp": "2026-10-28T13:25:31+01:00",
          "tree_id": "eabfb900550b0da4f95a2a50d5261b15240dc25e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/53359e679ec218e8e12c0834d99980b9c4d28eb3"
        },
        "date": 1793190406992,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 390.467,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.27948,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0129263,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0598219,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0463681,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.991597,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.21185,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.09777,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.501376,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.03133,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 52.3349,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 59.9866,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.9553,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.0636,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 37.9745,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00941415,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 50.8252,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 385.051,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 55.3598,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 141.276,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 106.25,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.3664,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 144.265,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 542.225,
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
          "id": "864f5896d1cee838854acf531d9a3d503f7ed5c1",
          "message": "Completed proposals 3, added and updated to ROADMAP.md as 5.18,5.19. Added tests and examples, updated docs.",
          "timestamp": "2026-10-30T16:20:05+01:00",
          "tree_id": "fddabe998f54953773cba5944320c67b0b38732d",
          "url": "https://github.com/zLouis043/ZenitUI/commit/864f5896d1cee838854acf531d9a3d503f7ed5c1"
        },
        "date": 1793373723796,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 364.462,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.38818,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0146376,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0751586,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.065387,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 1.01833,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.25569,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.07317,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.475959,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.947638,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.505,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 59.7901,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.3487,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.1731,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 34.172,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0106238,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 48.2557,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 385.616,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.162,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 127.584,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 100.301,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 55.4461,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 141.075,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 540.076,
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
          "id": "2b0fd8741a537440e0d9eaa871d89b3627511e31",
          "message": "Completed proposal 4 and 5.20 of the ROADMAP, now we have proper diagnostics system and warnings",
          "timestamp": "2026-11-01T15:53:35+01:00",
          "tree_id": "3d0dc942c6f918c00c4bbaccc5f6d8d0a78031f1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/2b0fd8741a537440e0d9eaa871d89b3627511e31"
        },
        "date": 1793544890531,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 370.792,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.9125,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0118561,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0532439,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0417039,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.87508,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.06566,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.970427,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.433577,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.08291,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 44.9425,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.1914,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.0398,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.7491,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.1383,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00664781,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 45.0632,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 352.979,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.2464,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 116.943,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 90.2799,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 50.3722,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 126.667,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 596.212,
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
          "id": "7fbae45e8f3f17b074007c3a70fd3395c8db5cae",
          "message": "Added wrap to the layout. COmpleted 5.21 of the roadmap, updated examples: 02_layout, added tests ,updated docs",
          "timestamp": "2026-11-01T18:56:38+01:00",
          "tree_id": "0efad31c906c6c2300e061a918fcebe306cb1ca5",
          "url": "https://github.com/zLouis043/ZenitUI/commit/7fbae45e8f3f17b074007c3a70fd3395c8db5cae"
        },
        "date": 1793555905099,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 401.753,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.00659,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0131302,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0580744,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0464799,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.939911,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.13798,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.07087,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.482438,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04225,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 51.147,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.2785,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.9299,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.318,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.9811,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00935814,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.3919,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 380.009,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.9841,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 136.708,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 106.95,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.9604,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 147.029,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 560.108,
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
          "id": "04d592e507d683548937035f9a18d232a7fe3279",
          "message": "Cleaned files",
          "timestamp": "2026-11-01T19:36:13+01:00",
          "tree_id": "55b57624b8d52e4e46200be83233a67f981d009b",
          "url": "https://github.com/zLouis043/ZenitUI/commit/04d592e507d683548937035f9a18d232a7fe3279"
        },
        "date": 1793558238017,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 293.215,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.68716,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0113711,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0568207,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0505415,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.748331,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.897116,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.798493,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.352087,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.12989,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.7699,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 44.9807,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.5381,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.51199,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.829,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00820169,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.5543,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 318.803,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.0542,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 97.5089,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.8008,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 42.4828,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 112.428,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 417.346,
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
          "id": "9e8b084cedb53371a32b12502f97c2d02cdac7cd",
          "message": "Updated error messages",
          "timestamp": "2026-11-01T19:46:29+01:00",
          "tree_id": "6f1d6ca16c27410ac771e77590eb353153bd0851",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9e8b084cedb53371a32b12502f97c2d02cdac7cd"
        },
        "date": 1793558862212,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 387.511,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.98445,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0131105,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0727218,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0606487,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.945936,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.15056,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.07975,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.475826,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.04475,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.8309,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 62.1413,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.0061,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.439,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 34.3894,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934262,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.8859,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 378.206,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.1727,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 134.454,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 108.551,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.0382,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 147.857,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 567.801,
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
          "id": "0694bf548f7f252a1a74ed704078b5706c8a6acc",
          "message": "Moved from pure Makefiles to CMake (i know i fell for this trap too). Removed vendored raylib, improved and added msvc to the matrix for the tests and examples.",
          "timestamp": "2026-11-01T21:24:49+01:00",
          "tree_id": "7901d1f3c088cbaa1dd0ae4848850e9141b0dbbf",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0694bf548f7f252a1a74ed704078b5706c8a6acc"
        },
        "date": 1793564756279,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 395.928,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.28483,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0128214,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0577416,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0463059,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.937536,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.12509,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.04419,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.467784,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21463,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.5456,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.981,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.9777,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.7299,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.9399,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0093385,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.9376,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 381.459,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.1553,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 137.675,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 108.955,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.2995,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 147.935,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 567.235,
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
          "id": "f6cdae4ef0e4f39d19243919a016aef10a71e9cf",
          "message": "Fix linux x11 problem for the examples build",
          "timestamp": "2026-11-01T21:31:47+01:00",
          "tree_id": "8e7e815f098f127bea979d88019d8179d37dfd99",
          "url": "https://github.com/zLouis043/ZenitUI/commit/f6cdae4ef0e4f39d19243919a016aef10a71e9cf"
        },
        "date": 1793565205878,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 397.939,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.03676,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.012788,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0576703,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0463184,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.938291,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.11614,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.03688,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.465876,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21247,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.8759,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.4608,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.7701,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 16.7225,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 37.241,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934644,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.57,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 379.704,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 55.3595,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 138.026,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 109.535,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.4849,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 147.289,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 565.517,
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
          "id": "0f878fafb4ec8896b844cce00dec8eb7bc3a0c08",
          "message": "Yeah I cleaned some autogenerated s**t from the new Cmake files. I did not want to put my hands directly onto that things",
          "timestamp": "2026-11-01T21:39:15+01:00",
          "tree_id": "0dc0db494c21c51ea8c22cb62dd87af57dc9d6f7",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0f878fafb4ec8896b844cce00dec8eb7bc3a0c08"
        },
        "date": 1793565626890,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 395.649,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.89177,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0127692,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0577935,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0463071,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.948794,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.12584,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.06777,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.473414,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.2129,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.2023,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.6664,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.1468,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.06,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.4225,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934249,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 53.1173,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 376.49,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.7705,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 134.423,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 111.04,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.1029,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 146.194,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 552.045,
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
          "id": "97f6efa2022c3695a638b257615a0a731c2b4f82",
          "message": "Updated docs",
          "timestamp": "2026-11-01T21:44:03+01:00",
          "tree_id": "5c534a938eed7a5a35434aac1acf34d68acf42f1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/97f6efa2022c3695a638b257615a0a731c2b4f82"
        },
        "date": 1793565909637,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 394.804,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.10337,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0131039,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0591793,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0464064,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.951583,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.14209,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.05133,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.470444,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21374,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.2165,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.4607,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.8513,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.2343,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.6138,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00935667,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.7572,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 376.308,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.3,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 137.096,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 109.441,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.9725,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 144.72,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 555.628,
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
          "id": "68e8a734d82357bc3021d2aa0f508d3b7710e55c",
          "message": "Updated examples/README.md. Now it is coherent with the new cmake usage",
          "timestamp": "2026-11-01T21:57:34+01:00",
          "tree_id": "75420a9381edfef5a8ab8fa60d620155032606d1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/68e8a734d82357bc3021d2aa0f508d3b7710e55c"
        },
        "date": 1793566719784,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 395.459,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.92814,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0127661,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.05755,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0461449,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.938194,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.12814,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.04138,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.478395,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21268,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.9849,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 61.7779,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.9117,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.5758,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.0173,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00936001,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.5138,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 378.263,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.2175,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 136.496,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 109.183,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.1649,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 145.485,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 555.21,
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
          "id": "8f8ac74b5ab46b4f34577a7919a078488c6a6d3e",
          "message": "Fix benchmarks fail problem",
          "timestamp": "2026-11-01T22:20:58+01:00",
          "tree_id": "cdb6815c022a3a8ab3775874ba4b78ba6cfb94b1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8f8ac74b5ab46b4f34577a7919a078488c6a6d3e"
        },
        "date": 1793568145113,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 192.796,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.27463,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00847152,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0367909,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0309372,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.49682,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.603984,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.545279,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.23142,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.878241,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 24.6269,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.4525,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.40605,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.7026,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 16.7262,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00447471,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.9988,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 207.755,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 25.348,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 65.8939,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 50.0569,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 27.1315,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 69.7882,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 266.471,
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
          "id": "02281f9b58eb73e6af3470f51721994fbdcfc4c8",
          "message": "Updated root README.md",
          "timestamp": "2026-11-01T22:23:47+01:00",
          "tree_id": "1c725bebbb6be031944716db9c0ab9b819f4ed8a",
          "url": "https://github.com/zLouis043/ZenitUI/commit/02281f9b58eb73e6af3470f51721994fbdcfc4c8"
        },
        "date": 1793568291413,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 370.07,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.91164,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0148237,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0713648,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0659046,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.95717,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.21102,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.03077,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.440323,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.15151,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.3545,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 58.7983,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.5927,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.2289,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.776,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.010573,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 47.488,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 377.969,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.0455,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 128.11,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 101.101,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 55.3948,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 138.219,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 525.519,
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
          "id": "8527bdc89c9b8e259917646b2c8e062e9c599b16",
          "message": "Added cache resolveFor theme, dirty mask for style transitions, invalidated descendant style cache on class/tag change. Added test",
          "timestamp": "2026-11-02T19:21:21+01:00",
          "tree_id": "300533816db070bb627f5556341f3f42ccc066f6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8527bdc89c9b8e259917646b2c8e062e9c599b16"
        },
        "date": 1793643796134,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 341.989,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.8615,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0131002,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.058727,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0460594,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.972317,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.1782,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.0846,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.491479,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.25276,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.5181,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.5459,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.8519,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.5199,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.8481,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00936933,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 51.3625,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 179.852,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.679,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 136.829,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 103.612,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 54.9899,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 124.147,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 550.679,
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
          "id": "26f5b02b3dc9c7619517b8bac27a7c98556870a9",
          "message": "perf(style): cache resolveFor + transition dirty mask + reverse dependency for class/tag invalidation",
          "timestamp": "2026-11-03T13:09:21+01:00",
          "tree_id": "36ebd797e0ba5193ee75fa850b177be5d69420a8",
          "url": "https://github.com/zLouis043/ZenitUI/commit/26f5b02b3dc9c7619517b8bac27a7c98556870a9"
        },
        "date": 1793707873067,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 368.249,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.89214,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0130697,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0600351,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0460432,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.969172,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.19329,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.07065,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.479997,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.3106,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.1626,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.0536,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.0361,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.9655,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.6253,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934068,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 50.2448,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 177.867,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 53.779,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 136.866,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 104.149,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 55.471,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 122.677,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 535.615,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 561.44,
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
          "id": "68473ca0792889464a91188857b06d97910f0344",
          "message": "Updated docs",
          "timestamp": "2026-11-06T10:48:12+01:00",
          "tree_id": "b080b935b55811c375d748a9d07ad12b8d166ef3",
          "url": "https://github.com/zLouis043/ZenitUI/commit/68473ca0792889464a91188857b06d97910f0344"
        },
        "date": 1793958611621,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 341.664,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 7.04787,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0146602,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0747509,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.065177,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 1.03173,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.20482,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.08915,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.477387,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21613,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.3558,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.9538,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.8845,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.4089,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.4038,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0105767,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 48.1436,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 173.24,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.8195,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 125.873,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 100.557,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 51.4042,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 118.884,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 535.729,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 562.681,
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
          "id": "9d09bd765c17f4300f9ffda63f5959b007bd6b94",
          "message": "Done 5.2a of the ROADMAP.md, font fallback chain. Added tests, updated docs and mock backend.",
          "timestamp": "2026-11-06T12:42:06+01:00",
          "tree_id": "f58df144651043660c7fe58244da16531745634e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9d09bd765c17f4300f9ffda63f5959b007bd6b94"
        },
        "date": 1793965829007,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 187.54,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.88247,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00839228,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0402478,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0317201,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.547573,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.657839,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.575439,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.266528,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.93249,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 26.6106,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.2084,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.33411,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 17.8977,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.7516,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00445534,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 24.575,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 97.4244,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 25.9697,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 64.8107,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 49.6453,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 25.7682,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 57.7978,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 266.34,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 267.634,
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
          "id": "b6f815631685dd18039c46d90c8d96855cf5f711",
          "message": "Completed 5.2 of the ROADMAP.md. Added tests and updated docs",
          "timestamp": "2026-11-06T16:16:52+01:00",
          "tree_id": "70ef7a036db8c68adcc17bfca0d24e2a6fe86e39",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b6f815631685dd18039c46d90c8d96855cf5f711"
        },
        "date": 1793978310791,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 370.615,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 7.15874,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0127784,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0600202,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0461206,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.998487,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.24943,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.0893,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.516064,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.3645,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 51.6182,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.3031,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.052,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 22.1758,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.9135,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00937273,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 53.0064,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 186.457,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 55.8228,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 142.745,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 106.512,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.0311,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 126.087,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 567.902,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 573.344,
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
          "id": "14a87238dd45ba9999745c29ae8641964120f465",
          "message": "Docs updated",
          "timestamp": "2026-11-06T16:23:35+01:00",
          "tree_id": "8f02af1ad3ce4ddd88159f64d984437f7839a035",
          "url": "https://github.com/zLouis043/ZenitUI/commit/14a87238dd45ba9999745c29ae8641964120f465"
        },
        "date": 1793978698045,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 368.942,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 7.11273,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0128258,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0600004,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0464018,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 1.00022,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.26109,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.07811,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.49842,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.33849,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 52.0241,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 51.7636,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.7441,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 19.6462,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.7706,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00934263,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 51.9651,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 187.296,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.3029,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 139.415,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 104.876,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.4777,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 121.61,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 546.251,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 561.865,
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
          "id": "5cdfa2ee4c31312e04ea1c1f320eca3e2f2cfa58",
          "message": "Docs updated",
          "timestamp": "2026-11-06T16:27:40+01:00",
          "tree_id": "38af5c41ee13d0267d9dabb03d0b678faf05ae06",
          "url": "https://github.com/zLouis043/ZenitUI/commit/5cdfa2ee4c31312e04ea1c1f320eca3e2f2cfa58"
        },
        "date": 1793979003523,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 367.639,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 7.17617,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0131748,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0591247,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0465563,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 1.00504,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.28311,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.10246,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.500143,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.3642,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 51.4934,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 51.6205,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.6048,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 17.8294,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 35.8393,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0093366,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.6547,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 185.445,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.8147,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 139.226,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 104.031,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.348,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 121.178,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 560.612,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 560.625,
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
          "id": "257a9962a4d036d670dee4297e483c4d1cea0ef4",
          "message": "Updated PROPOSALS.md",
          "timestamp": "2026-11-06T16:38:17+01:00",
          "tree_id": "76edf04a300aeab3ab6f48816aa364de9d193446",
          "url": "https://github.com/zLouis043/ZenitUI/commit/257a9962a4d036d670dee4297e483c4d1cea0ef4"
        },
        "date": 1793979607724,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 189.776,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.98851,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0085422,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0404531,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0324228,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.551111,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.664929,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.577457,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.265199,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.922209,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.875,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.6825,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.67151,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 18.6931,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.5483,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00453393,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.7606,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 111.743,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 25.0964,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 66.9445,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 49.325,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 26.2575,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.3342,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 269.794,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 278.488,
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
          "id": "d0eddd1624816377b0e4034a8217496d4ba3d42d",
          "message": "Reworking testing infrastructure",
          "timestamp": "2026-11-06T20:19:59+01:00",
          "tree_id": "3ed132e5cdf0986360b19e2e2fdb00a1ab0f8f37",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d0eddd1624816377b0e4034a8217496d4ba3d42d"
        },
        "date": 1793992864328,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 179.392,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.70874,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00799089,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0380573,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0297828,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.528089,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.639783,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.557647,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.270911,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.894528,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.2611,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 24.2789,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.84623,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 19.0979,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.7058,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00455096,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.4743,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 91.0642,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 24.377,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 65.7885,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 47.9424,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 25.7975,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.3151,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 264.414,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 275.597,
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
          "id": "ba94ad0b2780ee5733a01f126677b64c7430cf6b",
          "message": "Cleaned build files",
          "timestamp": "2026-11-06T21:15:19+01:00",
          "tree_id": "829f4f80581eeb0c540e275f6d08f2f31824f0fd",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ba94ad0b2780ee5733a01f126677b64c7430cf6b"
        },
        "date": 1793996216260,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 176.635,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.67094,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00799682,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0376889,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0305298,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.518347,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.625598,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.567269,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.26061,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.917604,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.176,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.779,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.94915,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.6075,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.0514,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00451891,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 22.8293,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 86.6862,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 23.6225,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 63.5566,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 47.579,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 25.0279,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.019,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 261.774,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 267.802,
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
          "id": "4f8eb0591380733e1c36051b1f1a9b972e185b07",
          "message": "Added virtual view",
          "timestamp": "2026-11-06T21:49:30+01:00",
          "tree_id": "7f0dc0c14bafdd693b4dfdaac916f634b2f087eb",
          "url": "https://github.com/zLouis043/ZenitUI/commit/4f8eb0591380733e1c36051b1f1a9b972e185b07"
        },
        "date": 1793998255389,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 377.954,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 7.47791,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0130997,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0593934,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0460447,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 1.04759,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.27555,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.13737,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.531844,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.37373,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 54.0558,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.6487,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.8029,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 19.3109,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.5406,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00920809,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 53.4599,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 194.904,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 57.9399,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 147.27,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 108.649,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.3334,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 126.969,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 563.475,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 581.152,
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
          "id": "212b9ecca268c621a15c976b5583c30981f51627",
          "message": "Updated docs for 5.24 of the ROADMAP.md",
          "timestamp": "2026-11-06T22:23:47+01:00",
          "tree_id": "8a6609259ed9e557888e179bcd2d10a9cfd88398",
          "url": "https://github.com/zLouis043/ZenitUI/commit/212b9ecca268c621a15c976b5583c30981f51627"
        },
        "date": 1794000641422,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 275.182,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.79488,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0113227,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0578962,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0501856,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.832735,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.01658,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.872005,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.39563,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.21458,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 41.0352,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 39.5411,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.3998,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 18.3467,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.9813,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00819454,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.033,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 143.906,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.5448,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 106.118,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.3166,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 41.4853,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.9111,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 426.873,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 443.184,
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
          "id": "aa8d29c584ec60573c766e88a10449e7efafbf1f",
          "message": "Fix: renderChrome before pushCLip in the overflow nodes. The border of th nodes with overflow:auto/hidden/scroll was clipped away by pushClip, called in drawInline before renderChrome, making visible only a portion of the rounded angles.",
          "timestamp": "2026-11-08T13:07:41+01:00",
          "tree_id": "3a822bd861878942618ee1669fccba1993544bca",
          "url": "https://github.com/zLouis043/ZenitUI/commit/aa8d29c584ec60573c766e88a10449e7efafbf1f"
        },
        "date": 1794139779888,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.747,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.89349,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435958,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0369476,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0260943,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.69723,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.885784,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.813713,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.421068,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769528,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 41.8366,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.0402,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.4494,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.7976,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 36.5382,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373235,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 49.6507,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 156.966,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 51.6471,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 127.528,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 102.212,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 52.6159,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 114.112,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 529.319,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 549.904,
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
          "id": "65752c71e441f199dbd580f2d34945e3614271b6",
          "message": "Fix: subtract border-width from the content box in arrange and measure.",
          "timestamp": "2026-11-08T13:14:33+01:00",
          "tree_id": "1f03a67f2466925d335ae1cf27390013c570f057",
          "url": "https://github.com/zLouis043/ZenitUI/commit/65752c71e441f199dbd580f2d34945e3614271b6"
        },
        "date": 1794140192699,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 351.274,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.89703,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435916,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0369695,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.02615,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.700101,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.872359,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.820323,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.423174,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769193,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 40.9399,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 48.5655,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.5907,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.7097,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 37.3183,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373093,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 48.6704,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 153.879,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 53.0261,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 127.7,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 99.1552,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 52.8021,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 119.28,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 539.272,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 546.713,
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
          "id": "d9c4398f145d2e4fd2826f496114d4c5682f61de",
          "message": "Add todo for css semantics migration",
          "timestamp": "2026-11-08T14:38:28+01:00",
          "tree_id": "c410d564a9948b96c90605f9075716ffa659124a",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d9c4398f145d2e4fd2826f496114d4c5682f61de"
        },
        "date": 1794145217591,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 256,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.67015,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00354404,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0355228,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0262984,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.526092,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.691566,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.592862,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.301851,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.996896,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 29.5664,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 32.3867,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8921,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.8208,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 25.7805,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326865,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 31.7226,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 108.244,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 34.1543,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 84.5458,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 69.0005,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 34.5803,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 80.4476,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 364.879,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 392.122,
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
          "id": "be41e3d9dbebcb22e47acb3a6cfc3191988e8db8",
          "message": "Ported todos to ROADMAP",
          "timestamp": "2026-11-08T15:32:11+01:00",
          "tree_id": "e4b8eb8f362cc59d2779f851f3b0cb690f62e21e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/be41e3d9dbebcb22e47acb3a6cfc3191988e8db8"
        },
        "date": 1794148409670,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 166.598,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.69656,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00278476,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0162048,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.013898,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.369741,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.454007,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.42983,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.216362,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.736948,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 22.228,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 19.9733,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.89452,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.2334,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.2439,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00285871,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 21.2802,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 74.2033,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.6655,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 57.1562,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 43.0123,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 23.3908,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 51.3033,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 241.786,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 261.505,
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
          "id": "83e5f9d5767473f6f365883a66d10fd7448ef252",
          "message": "Completed 5.31 of the ROADMAP.md. Added tests ,updated docs",
          "timestamp": "2026-11-08T19:49:32+01:00",
          "tree_id": "a0a51cc2e2045089157746199cab8c324b10c5e6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/83e5f9d5767473f6f365883a66d10fd7448ef252"
        },
        "date": 1794164239130,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 171.283,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.71094,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00278604,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0170016,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0140254,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.372781,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.500455,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.448747,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.221205,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.740698,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 22.3816,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.6185,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.79311,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 18.0903,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 16.1937,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00279981,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.8407,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 75.5693,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 25.8721,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 63.2267,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 47.4652,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 26.0168,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 55.7897,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 257.116,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 268,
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
          "id": "0a1d4fea8b8d378bba2b466736a2dbff622568bb",
          "message": "Rename items-h/items-v to align-items, add vertical-align. Added tests updated docs",
          "timestamp": "2026-11-08T21:09:14+01:00",
          "tree_id": "a452ed4fa6be56341ee3a5cd02cac8ad564997ec",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0a1d4fea8b8d378bba2b466736a2dbff622568bb"
        },
        "date": 1794168625068,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 180.893,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.83372,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00290484,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0179858,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0198362,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.391095,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.485774,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.46268,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.231129,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.757911,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.2018,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 21.6022,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.98412,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 20.0782,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.8727,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00292026,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 21.5916,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 77.0974,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.2185,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 57.887,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 43.4832,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 23.2325,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 53.0975,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 253.662,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 269.242,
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
          "id": "d0c5bb774c2856d665b39ae7b730c5648b6caa56",
          "message": "Completed 5.25 and 5.26 of the ROADMAP.md: align-items migration completed",
          "timestamp": "2026-11-08T21:51:41+01:00",
          "tree_id": "2ad0bc24a669ce3341711f8c71a65c99fc68ef63",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d0c5bb774c2856d665b39ae7b730c5648b6caa56"
        },
        "date": 1794171190832,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 178.764,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.77852,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00288146,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0175093,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0143763,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.371122,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.465773,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.533714,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.217665,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.757838,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.7534,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 20.5416,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.72851,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.8831,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 15.4959,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0028674,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 21.0168,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 77.012,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.6433,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 60.1519,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 43.586,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 22.9581,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 53.7683,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 243.862,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 253.948,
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
          "id": "67acb598c776e5bc845988fb03c6fa20842bf166",
          "message": "Completed 5.27 of the ROADMAP.md",
          "timestamp": "2026-11-08T22:32:30+01:00",
          "tree_id": "8a3b1696e713bb0592c1823b86a5211ba8db71eb",
          "url": "https://github.com/zLouis043/ZenitUI/commit/67acb598c776e5bc845988fb03c6fa20842bf166"
        },
        "date": 1794173641485,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 362.634,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.47948,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00467959,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0370395,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261589,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.783361,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.95933,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.907226,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.452236,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769908,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.1508,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.7785,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.5219,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 20.1398,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 40.5362,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00372905,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 53.7786,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 167.247,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.97,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 142.973,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 109.929,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.3496,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 125.723,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 595.494,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 612.967,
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
          "id": "b2c1046f798bd8097b0000991ccfe36e65cab235",
          "message": "Fixed bugs noticed from the examples 00 and 02 in which meauser would work in negative space",
          "timestamp": "2026-11-10T16:39:53+01:00",
          "tree_id": "b1ae62b409bdc4a22592cda8e9dd2464d9c2b5c2",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b2c1046f798bd8097b0000991ccfe36e65cab235"
        },
        "date": 1794325313834,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 174.485,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.85941,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00265715,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0159187,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0136287,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.392061,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.488573,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.465502,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.224866,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.711873,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.1127,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 19.7716,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.65819,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.2292,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 17.8618,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00265672,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 21.4734,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 75.3511,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.1753,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 60.8063,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 45.4797,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 23.5339,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 52.2324,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 259.566,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 281.281,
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
          "id": "c1e1fa02d5ef3c777794d1736aafd8728139288f",
          "message": "Updated docs",
          "timestamp": "2026-11-10T19:46:39+01:00",
          "tree_id": "70d549e965a67339a2b13115d62a4e32a1d65146",
          "url": "https://github.com/zLouis043/ZenitUI/commit/c1e1fa02d5ef3c777794d1736aafd8728139288f"
        },
        "date": 1794336481341,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 366.905,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.3803,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00471121,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0416547,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.026143,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.787517,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.981243,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.89859,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.456801,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769106,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.99,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 51.9948,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.5845,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 20.2531,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 41.9783,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373176,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 55.6491,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 166.921,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 58.1987,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 143.06,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 115.409,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.804,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 130.067,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 592.725,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 638.298,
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
          "id": "a8961505f629dd30c3c393a6d5421f79af0acbc5",
          "message": "Completed 5.30a on the ROADMAP.md",
          "timestamp": "2026-11-10T19:54:53+01:00",
          "tree_id": "4dffd554735166be1092fcd0329bf57532777875",
          "url": "https://github.com/zLouis043/ZenitUI/commit/a8961505f629dd30c3c393a6d5421f79af0acbc5"
        },
        "date": 1794336958027,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 183.918,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.10101,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0028977,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0171458,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0134,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.406771,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.514526,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.478588,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.223484,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.712049,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.4329,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 20.2772,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.50171,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 17.4391,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.5751,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00282805,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 21.7048,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 77.7659,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.6234,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 62.9435,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 46.6119,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 24.0021,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 54.2226,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 251.032,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 259.199,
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
          "id": "3dbcafdcf317e02c41291dc8ef0c2674f5c8830e",
          "message": "Completed 5.28 of the ROADMAP.md",
          "timestamp": "2026-11-10T21:57:12+01:00",
          "tree_id": "207149515503354221c9482a8e35225e7922c021",
          "url": "https://github.com/zLouis043/ZenitUI/commit/3dbcafdcf317e02c41291dc8ef0c2674f5c8830e"
        },
        "date": 1794344315920,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 368.253,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.42498,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466674,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0367975,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0262707,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.794399,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.993408,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.946293,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.473872,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769253,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.2909,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 55.4017,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.4286,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 16.5122,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 43.3169,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373117,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 57.5261,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 178.109,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 61.4933,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 147.468,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 115.695,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.2533,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 135.961,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 601.026,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 643.464,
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
          "id": "4baf9aecb2c1b2f808baea8ab85bbf19c92126d9",
          "message": "Completed 5.29 of the ROADMAP.md",
          "timestamp": "2026-11-10T22:09:58+01:00",
          "tree_id": "2e2364312de9d107c376acbf64cbfd8d7a85dcba",
          "url": "https://github.com/zLouis043/ZenitUI/commit/4baf9aecb2c1b2f808baea8ab85bbf19c92126d9"
        },
        "date": 1794345141296,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 366.269,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.05997,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00408059,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0283159,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0253686,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.736428,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.932619,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.879916,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.437505,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.994912,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 45.4493,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.2444,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.3709,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.1888,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.9955,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0026155,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 52.1158,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 153.604,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 53.5003,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 125.875,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 103.099,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.095,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 121.754,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 727.516,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 739.259,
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
          "id": "975f14b3c9f352bd429cafa37586fd5cdefa187a",
          "message": "Commented headers",
          "timestamp": "2026-11-11T00:18:24+01:00",
          "tree_id": "f82943d052c886265d06bf5363a2724ad9d53fee",
          "url": "https://github.com/zLouis043/ZenitUI/commit/975f14b3c9f352bd429cafa37586fd5cdefa187a"
        },
        "date": 1794352782195,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 261.307,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.07445,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00381863,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0353103,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261865,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.636923,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.765133,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.683515,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.335443,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.00103,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.7944,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 36.1114,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8286,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.0125,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.429,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327126,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.5596,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 124.334,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.9437,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 102.358,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.4613,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 40.8826,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 92.6299,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 429.69,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 451.352,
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
          "id": "07be15b6d7b3c3943095d4ed6502fd15d0039375",
          "message": "Brought some bug fixes and new features from an internal project that uses zenitui that made me discover them, i will add this changes into a changelog or into the roadmap, for now i just commit them to keep everything synchronized.",
          "timestamp": "2026-11-21T17:22:39+01:00",
          "tree_id": "0a954ec74129ae15c3e9c241b2005f9c63bd7598",
          "url": "https://github.com/zLouis043/ZenitUI/commit/07be15b6d7b3c3943095d4ed6502fd15d0039375"
        },
        "date": 1795278250590,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 262.7,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.11396,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00436498,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0342019,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0248846,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.59437,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.763085,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.673517,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.343644,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.996068,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.7312,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.4049,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8513,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.7398,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.5768,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00337401,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.0212,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 134.015,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.5778,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 100.674,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 80.724,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.6388,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.9909,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 450.014,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 452.059,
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
          "id": "8ac04e559eaf009cde2360d69ceaaed00aba1530",
          "message": "Modified ROADMAP.md and PROPOSALS.md",
          "timestamp": "2026-11-21T17:49:44+01:00",
          "tree_id": "1fc603c6cefb98b1a4d9b14526d466acd2afe9eb",
          "url": "https://github.com/zLouis043/ZenitUI/commit/8ac04e559eaf009cde2360d69ceaaed00aba1530"
        },
        "date": 1795279881880,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 266.916,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.07951,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0035697,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0340605,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0249665,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.58712,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.766198,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.679057,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.336962,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.993955,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.3803,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.2997,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.0052,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.5022,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.6215,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327192,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.7871,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 131.777,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.3738,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 103.99,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 77.7116,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.4186,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 93.1084,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 435.211,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 446.315,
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
          "id": "e745a98b1fd2c1b1e200050703db3100d9a17798",
          "message": "Added point 5.35 in the ROADMAP.md and proposal 10 in PROPOSALS.md",
          "timestamp": "2026-11-21T18:09:20+01:00",
          "tree_id": "cf0d956d3bd9f47fba13595ce4e01058ca42a570",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e745a98b1fd2c1b1e200050703db3100d9a17798"
        },
        "date": 1795281077259,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 359.004,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.51377,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435566,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0370803,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0258951,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.797714,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.998391,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.940618,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.465418,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770573,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.4047,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 54.6661,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.2472,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.7172,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.1462,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00374039,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 60.1402,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.473,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.1286,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.915,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 118.243,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.3257,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 144.268,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 640.767,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 645.613,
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
          "id": "09de1c5373719aea9c3e3871db921608878bb7d9",
          "message": "Completed 4.9 of the ROADMAP.md",
          "timestamp": "2026-11-21T21:44:09+01:00",
          "tree_id": "9cc18894a238d9db23465873fd839eb00a311ac4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/09de1c5373719aea9c3e3871db921608878bb7d9"
        },
        "date": 1795293956613,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 302.869,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.20733,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.003352,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.020767,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0204136,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.60908,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.815598,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.749768,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.373315,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.854514,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.6851,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 37.6329,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 13.0476,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 9.65728,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 28.2266,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00224261,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 45.2919,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 143.499,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 46.6684,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 108.391,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 88.3176,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 70.6009,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 106.971,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 629.028,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 638.251,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 48.0483,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 108.772,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 86.5537,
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
          "id": "9e3c54f15a89bd85b36a707df8da65e8ab31c734",
          "message": "Completed 5.35 of the ROADMAP.md",
          "timestamp": "2026-11-21T22:16:14+01:00",
          "tree_id": "476027aff254307646fcc4aadf512691c8ca7ba4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9e3c54f15a89bd85b36a707df8da65e8ab31c734"
        },
        "date": 1795295883060,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 255.635,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.08329,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0038241,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0341615,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0281202,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.585254,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.755873,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.688145,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.341919,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.99764,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.4783,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.5842,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.9961,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.956,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.163,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327417,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.2937,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 135.802,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 38.7533,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 97.8675,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 75.8547,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 57.3909,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 93.7705,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 429.096,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 438.135,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 44.0326,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 106.697,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 86.052,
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
          "id": "b274c3934711f8b9542e0bf3f4dcda612abb1006",
          "message": "Removed if(!isPrefabRoot) that blocked prefab expansion when is the root of another prefab, put there to prevent recursion, but now with a check with ctx.slotStack we always prevent recusion but we can compose prefabs onto other prefabs. Added tests",
          "timestamp": "2026-11-21T23:32:45+01:00",
          "tree_id": "5533b83af91df97b01a413491359988017503715",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b274c3934711f8b9542e0bf3f4dcda612abb1006"
        },
        "date": 1795300492295,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 359.16,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.25819,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00415386,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0287013,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0245302,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.763752,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.973689,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.922699,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.44165,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.0278,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 45.2791,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.634,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.0719,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 17.348,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 34.196,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00269291,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 54.8878,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 171.83,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 56.5844,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 128.11,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 106.63,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 85.4575,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 128.909,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 719.052,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 724.63,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 57.8151,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 130.533,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 104.141,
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
          "id": "afc88c592d33b427c87ab42f39d9f954e3d6b1db",
          "message": "Added new proposals and a new 5.36 point in the ROADMAP.md",
          "timestamp": "2026-11-22T11:16:01+01:00",
          "tree_id": "0782982fdc7fa4af814649b2a97fcc79766692a2",
          "url": "https://github.com/zLouis043/ZenitUI/commit/afc88c592d33b427c87ab42f39d9f954e3d6b1db"
        },
        "date": 1795342692419,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 348.79,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.43709,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00467377,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0374723,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0257288,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.799004,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.00336,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.931034,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.476594,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770592,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.7108,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 54.5877,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 16.5603,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.6108,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 40.2664,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373265,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 62.2081,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 189.011,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 64.5344,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.321,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 119.802,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.4019,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 141.742,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 642.902,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 658.029,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 64.3044,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 145.006,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 119.922,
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
          "id": "6307566989a6a7bf0a10616a110623d1270eac35",
          "message": "Completed 5.36 of the ROADMAP.md",
          "timestamp": "2026-11-22T11:30:46+01:00",
          "tree_id": "b4415e296076d8bd106d9c72019858c60051bfd4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/6307566989a6a7bf0a10616a110623d1270eac35"
        },
        "date": 1795343542083,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 362.122,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.42427,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466841,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0372271,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.025741,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.784968,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.990687,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.939506,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.459137,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770888,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.3311,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 54.2961,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.3713,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.4331,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 40.29,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373318,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 61.9169,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 186.169,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.7246,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 145.918,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 122.987,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 90.2194,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 142.692,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 621.997,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 654.524,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 64.4907,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 145.328,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 117.785,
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
          "id": "bd0b60a8df7dd4677b4255a0444fcc8880310580",
          "message": "Completed 5.37 of the ROADMAP.md",
          "timestamp": "2026-11-22T14:52:41+01:00",
          "tree_id": "20d6a9d8e9cab7253ae5ee75b47d9d398eae6902",
          "url": "https://github.com/zLouis043/ZenitUI/commit/bd0b60a8df7dd4677b4255a0444fcc8880310580"
        },
        "date": 1795355660237,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 163.069,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.91699,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00266256,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0137158,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0111897,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.390701,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.48292,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.456048,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.223112,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.70572,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 22.9189,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 20.2622,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 6.6238,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 10.9721,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 17.6928,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00266135,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 22.6984,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 85.1601,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 23.1984,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 66.0635,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 46.3702,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 35.0502,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 56.0232,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 267.154,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 273.808,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 26.0354,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 67.4566,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 55.7663,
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
          "id": "efe254571733fc7f0bc0a06d6428f1661ab7eef2",
          "message": "Added 5.38 - 5.39 to the roadmap.md",
          "timestamp": "2026-11-22T15:23:58+01:00",
          "tree_id": "e6fe06fff1576c9ee25bec1a1a98dd8f7c05a6fa",
          "url": "https://github.com/zLouis043/ZenitUI/commit/efe254571733fc7f0bc0a06d6428f1661ab7eef2"
        },
        "date": 1795357543924,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 350.512,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.42345,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435697,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0361272,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.025023,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.774965,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.980726,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.926005,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.465289,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770625,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.2929,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.7141,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 13.816,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.7848,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.9801,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373037,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.5818,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 187.233,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 61.7843,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 150.331,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 120.22,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 89.3103,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 141.541,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 615.123,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 646.029,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 68.1555,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 151.848,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 123.668,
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
          "id": "12385916312dc61bcf1fc9122c82b3821a9a8b61",
          "message": "Completed 5.38 and 5.39 of the ROADMAP.md",
          "timestamp": "2026-11-22T15:50:19+01:00",
          "tree_id": "4b231fae2913c9301ef7f4797a2b979f03bffb26",
          "url": "https://github.com/zLouis043/ZenitUI/commit/12385916312dc61bcf1fc9122c82b3821a9a8b61"
        },
        "date": 1795359150594,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 263.901,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.09096,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00329938,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0341861,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0259167,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.588186,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.750574,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.662711,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.335482,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.009,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.0507,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.1599,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.1565,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.8489,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.3231,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326947,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.3867,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 134.976,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 37.9299,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 98.6887,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 74.5663,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.7505,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 90.9071,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 415.016,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 432.195,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 42.2348,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 106.552,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 87.2843,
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
          "id": "5a36d5670f07a0246f9b9fa1c8bf0e5336c348e7",
          "message": "updated docs",
          "timestamp": "2026-11-22T16:10:45+01:00",
          "tree_id": "6273a4c311090a84d85e1425f7db7f0c6f769e50",
          "url": "https://github.com/zLouis043/ZenitUI/commit/5a36d5670f07a0246f9b9fa1c8bf0e5336c348e7"
        },
        "date": 1795360342393,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 367.024,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.61505,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00410467,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0531447,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0382556,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.796898,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.01422,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.931228,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.473857,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.769432,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.9604,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 54.9652,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.8475,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.7232,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.4521,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373176,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 57.9931,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.216,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 61.9839,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 152.642,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 116.228,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 89.5536,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 137.119,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 625.752,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 630.12,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 71.1449,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 153.589,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 126.952,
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
          "id": "b408c8f976f9cb2b5c89cce8694f690fe210eeeb",
          "message": "Split StyleParser.hpp in StyleParser.hpp and StyleParser.cpp",
          "timestamp": "2026-11-22T16:20:36+01:00",
          "tree_id": "b8528066bf50e56a7836fe0198a7d480d7b19d54",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b408c8f976f9cb2b5c89cce8694f690fe210eeeb"
        },
        "date": 1795360955568,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 226.277,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.82235,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00312295,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0193617,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0165896,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.49954,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.646138,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.606113,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.300309,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.790236,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 32.8037,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.1768,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.5897,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.7153,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.6615,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00211106,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.6019,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 117.861,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 37.7947,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 86.2266,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 72.8,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.171,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 93.9293,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 609.931,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 615.32,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.9828,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 87.1854,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 70.2714,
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
          "id": "cac95ce3994d4da23e7218f18522ac3fa32bfa59",
          "message": "Completed 6.1 of the ROADMAP.md",
          "timestamp": "2026-11-22T17:21:39+01:00",
          "tree_id": "aab25c8972d19c4b834ac133314c09a41b660244",
          "url": "https://github.com/zLouis043/ZenitUI/commit/cac95ce3994d4da23e7218f18522ac3fa32bfa59"
        },
        "date": 1795364644360,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 231.578,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.77148,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00311082,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0192053,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0167114,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.492362,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.632617,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.594916,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.299469,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.787533,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.1039,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.5873,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.4712,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.8514,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.0185,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00207409,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.352,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 116.351,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 38.3667,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 86.5068,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 75.2288,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 55.7358,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 92.8484,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 622.97,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 625.418,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.7767,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 87.0002,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 70.1919,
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
          "id": "200c629be3f2ae5945cd34a0083dcfcb75ffb9c6",
          "message": "Added test test_textarea.cpp",
          "timestamp": "2026-11-22T17:37:10+01:00",
          "tree_id": "ff7116a835e3b89be46b79606244e622f2ccf9a6",
          "url": "https://github.com/zLouis043/ZenitUI/commit/200c629be3f2ae5945cd34a0083dcfcb75ffb9c6"
        },
        "date": 1795365562666,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.334,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.01002,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00382242,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0333622,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0293428,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.603981,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.765,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.685845,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.32226,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.00565,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.8175,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.1057,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.2911,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.5938,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.9943,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327388,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.7903,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 130.265,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.083,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 97.8758,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.9673,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.1063,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 96.0448,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 433.267,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 437.872,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 42.777,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 104.148,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 83.9631,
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
          "id": "34bf9d32bd6c4460b0517607b3513f188d4c6d99",
          "message": "Moved docs to doxygen",
          "timestamp": "2026-11-23T19:02:43+01:00",
          "tree_id": "754c7594daac4a83a8398891a1dd0d85cc1aa176",
          "url": "https://github.com/zLouis043/ZenitUI/commit/34bf9d32bd6c4460b0517607b3513f188d4c6d99"
        },
        "date": 1795457284598,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 348.067,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.45068,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466925,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0359497,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0253737,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.789673,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.991529,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.933503,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.447873,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770389,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 45.8605,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.0776,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.4062,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.0739,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 40.9123,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373134,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 58.5144,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 188.398,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.5829,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 143.592,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 115.267,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 87.1649,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 137.023,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 598.856,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 629.291,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 62.7504,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 144.194,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 118.396,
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
          "id": "e7f15f2cd9f5fb61a90a45839808db448b90543d",
          "message": "Missing build directory now is created before doxygen",
          "timestamp": "2026-11-23T19:08:46+01:00",
          "tree_id": "6b1957f758b4a6829fed56ca064cd3798f5c28d4",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e7f15f2cd9f5fb61a90a45839808db448b90543d"
        },
        "date": 1795457468878,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 345.95,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.45648,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0046682,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0363066,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0257241,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.781338,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.994436,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.938218,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.448474,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.77407,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.0614,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.9064,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.9135,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 16.5325,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 41.3006,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00372908,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.2802,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 189.534,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.4351,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 148.403,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 122.474,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 89.8855,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 138.051,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 629.745,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 655.019,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 63.8768,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 148.732,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 121.609,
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
          "id": "681cd0fce5aea237d848a3d5616ab1a1940a0fcf",
          "message": "Updated docs for most of the src files and examples. Now in the documentation you can also find every existing example",
          "timestamp": "2026-11-23T22:20:34+01:00",
          "tree_id": "cdc565b8ebcd7c01056c1e1fe07744753c71dacf",
          "url": "https://github.com/zLouis043/ZenitUI/commit/681cd0fce5aea237d848a3d5616ab1a1940a0fcf"
        },
        "date": 1795468942609,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 338.838,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.44563,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466209,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0363842,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0258952,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.770717,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.990175,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.921758,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.460318,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.771082,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 45.8117,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.3288,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.3511,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.2761,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 43.5529,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373834,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.3519,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 183.588,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 62.1137,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.074,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 119.146,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.2813,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 142.176,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 617.364,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 636.666,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 62.8151,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 144.332,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 120.225,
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
          "id": "b2eb816477b58a90c46daf80455ccffca42d9cbc",
          "message": "fix(layout, style): propagate CSS variables, iterative flex shrink, and VirtualView horizontal scroll",
          "timestamp": "2026-11-24T12:21:52+01:00",
          "tree_id": "e349be59460a1890a1b9e4e6ea31f4cc9e5f80bf",
          "url": "https://github.com/zLouis043/ZenitUI/commit/b2eb816477b58a90c46daf80455ccffca42d9cbc"
        },
        "date": 1795519475678,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 225.659,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.78987,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00311685,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0175615,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0161881,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.499177,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.631928,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.595537,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.299651,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.792685,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.0305,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.5598,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.0768,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.432,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 25.4723,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208634,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.4172,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 121.839,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 38.6469,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 86.6865,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 74.656,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.9107,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.4009,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 719.518,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 719.171,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.5748,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 87.4876,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 70.3125,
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
          "id": "9a4173cc07ea28c7fbd5ba39b1c9e42761f6ece5",
          "message": "fix(raylib): render rounded borders flush inside rect bounds",
          "timestamp": "2026-11-24T12:27:00+01:00",
          "tree_id": "129fd646dd67a71e79552ce27f10e8989db30c74",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9a4173cc07ea28c7fbd5ba39b1c9e42761f6ece5"
        },
        "date": 1795519772022,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 226.686,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.82208,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00311964,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0177317,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0161991,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.504835,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.648425,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.600012,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.302503,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.796464,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.0451,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.7037,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.9876,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.8293,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 25.3346,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00212697,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 37.8208,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 119.281,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 38.8245,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 88.2144,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 73.5903,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.0314,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.2227,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 644.268,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 645.748,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.9368,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 88.1179,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 71.5708,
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
          "id": "ad28a6dda390a3ac0409d61ffb308f88a8701f6c",
          "message": "feat(examples): rebuild 00_demo as multi-view ShowcaseApp",
          "timestamp": "2026-11-24T12:31:12+01:00",
          "tree_id": "e0bf05ecdbea5b9c7e8cb4f8ae144e99b47d6c48",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ad28a6dda390a3ac0409d61ffb308f88a8701f6c"
        },
        "date": 1795520062441,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 344.556,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.42908,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00563132,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0360778,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0253772,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.784731,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.985397,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.932779,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.458449,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770218,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.2925,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.6974,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.2618,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.3382,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 40.776,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373075,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.7304,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 188.326,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 62.2642,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.354,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 120.561,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 90.4844,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 145.532,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 631.93,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 655.8,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 62.5445,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 146.146,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 121.465,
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
          "id": "bfb152a744131b5aa261c702e8f9f6673e42f932",
          "message": "feat(examples): rebuild 00_demo as multi-view ShowcaseApp",
          "timestamp": "2026-11-24T12:31:12+01:00",
          "tree_id": "e0bf05ecdbea5b9c7e8cb4f8ae144e99b47d6c48",
          "url": "https://github.com/zLouis043/ZenitUI/commit/bfb152a744131b5aa261c702e8f9f6673e42f932"
        },
        "date": 1795520903688,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 250.232,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.06928,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00381924,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0333198,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0230436,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.605186,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.752403,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.673478,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.326404,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.00556,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.6486,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.306,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.1281,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.9318,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.0164,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327115,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.3808,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 136.472,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 41.5814,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 99.3,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.1878,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 57.1981,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.6155,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 438.532,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 441.802,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 41.982,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 105.103,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 85.8341,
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
          "id": "61e07138d4d98ab7d00e32591332050213f53b63",
          "message": "chore(test): cleaned up comments in test files",
          "timestamp": "2026-11-24T12:56:05+01:00",
          "tree_id": "8c0c809c182b3613b7e0f939a504fe2b7023247c",
          "url": "https://github.com/zLouis043/ZenitUI/commit/61e07138d4d98ab7d00e32591332050213f53b63"
        },
        "date": 1795521494360,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 329.496,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.02745,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00390126,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0241341,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0237537,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.699683,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.932745,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.840903,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.416554,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.998472,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.4123,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 43.7299,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.6666,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.7194,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 33.0062,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00260629,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 53.321,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 167.574,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 54.4843,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 124.147,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 105.343,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 82.4492,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 127.679,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 761.183,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 762.049,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.9166,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 123.334,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 100.416,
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
          "id": "ac9e3ce6ae812e3fc27870dc38020acb4396cf6e",
          "message": "chore(docs): removed old docs files, from now on, every bit of documentation will derive from doxygen comments in the source files, so that the code will be the only source of truth",
          "timestamp": "2026-11-24T12:59:26+01:00",
          "tree_id": "f138c7045fa484a04fd9e44f92cdd634dbfdbb3e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/ac9e3ce6ae812e3fc27870dc38020acb4396cf6e"
        },
        "date": 1795521675813,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 349.859,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.47462,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0046674,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0362878,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0254695,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.794195,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.995462,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.936517,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.459025,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770351,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.6124,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.4351,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.2254,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.5108,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 42.3022,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373056,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 61.0165,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.24,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 64.677,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 148.396,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 124.749,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.4395,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 143.095,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 633.053,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 646.222,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 61.8985,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 146.598,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 121.349,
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
          "id": "edba8755d24dcc534378953756e2776c7aafe4f3",
          "message": "chore(docs): rewritted backends and reargonized them, added them to auto generated documentation",
          "timestamp": "2026-11-24T13:44:00+01:00",
          "tree_id": "90185c18d3c4441902ec67de0c27c7871587b640",
          "url": "https://github.com/zLouis043/ZenitUI/commit/edba8755d24dcc534378953756e2776c7aafe4f3"
        },
        "date": 1795524390704,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.727,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.05553,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00382046,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0332404,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0230125,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.582862,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.739668,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.669248,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.325774,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.00531,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.3648,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.6635,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.7481,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.912,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.3161,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326598,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.9779,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 134.856,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.2026,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 99.395,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.4956,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.8875,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.4536,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 447.226,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 446.794,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 42.1471,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 106.758,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 85.292,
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
          "id": "9052c8c67c2df87635c5f79e2dfc1ddc51cb3e7f",
          "message": "chore(docs): Updated README.md and CONTRIBUTING.md",
          "timestamp": "2026-11-24T14:23:30+01:00",
          "tree_id": "02aa48e2b660b05380f19c392ea0ac9c218fc8be",
          "url": "https://github.com/zLouis043/ZenitUI/commit/9052c8c67c2df87635c5f79e2dfc1ddc51cb3e7f"
        },
        "date": 1795526724188,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 255.265,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.04863,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.004662,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0333805,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0231208,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.590979,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.74069,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.681677,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.325411,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.00288,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.7848,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.2605,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.1011,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.3016,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.8493,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327168,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.3539,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 137.505,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.816,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 102.664,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 81.4956,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.699,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.4917,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 451.082,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 463.842,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 42.0867,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 105.985,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 86.5939,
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
          "id": "32fbba9f6d0aef88f9b38b0fad635a013b1a5cbc",
          "message": "docs: auto-generate backend catalog and update README and CONTRIBUTING",
          "timestamp": "2026-11-24T15:20:45+01:00",
          "tree_id": "5cb0d5a58957668c0eefa4081b1bc06acaacd001",
          "url": "https://github.com/zLouis043/ZenitUI/commit/32fbba9f6d0aef88f9b38b0fad635a013b1a5cbc"
        },
        "date": 1795530189017,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 344.347,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.43786,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466778,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.036484,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0251099,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.77872,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.978313,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.917918,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.454198,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.770801,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.2515,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.3029,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 13.7299,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.255,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 41.3914,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373367,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 60.5008,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.305,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.2911,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.903,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 121.721,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 91.2065,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 142.567,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 641.94,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 629.079,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 67.5796,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 150.62,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 127.596,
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
          "id": "a8b89cd712bc1d8f6c5178787fde21c14b26d237",
          "message": "fix(docs, examples): Tried fixing a bug that was not showing correctly the link to the available Backends. Fixed wrapping in the 00_demo workload alert",
          "timestamp": "2026-11-24T16:02:15+01:00",
          "tree_id": "7870106fa993a9796ed5c540afb74d4339755aca",
          "url": "https://github.com/zLouis043/ZenitUI/commit/a8b89cd712bc1d8f6c5178787fde21c14b26d237"
        },
        "date": 1795532679257,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 327.705,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.21217,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00492461,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0428405,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.029655,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.79655,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.984041,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.897332,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.416106,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.703295,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 43.5213,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 44.5199,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.2767,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.3331,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 39.3145,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00421661,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 50.5637,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 174.642,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 52.8539,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 128.922,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 101.889,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 76.1958,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 125.51,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 570.171,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 574.811,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.8154,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 135.227,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 110.902,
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
          "id": "148f0e1f0785d09c1b909d962764edf8a29d28ac",
          "message": "fix(docs): Fixed docs runner",
          "timestamp": "2026-11-24T16:08:43+01:00",
          "tree_id": "3c29759080c7cd59363b92230a673509348b3c6e",
          "url": "https://github.com/zLouis043/ZenitUI/commit/148f0e1f0785d09c1b909d962764edf8a29d28ac"
        },
        "date": 1795533030036,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 171.185,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.97269,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00284246,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0151526,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0137947,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.425278,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.516095,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.482704,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.248428,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.738645,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.1394,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 23.0925,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.06052,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.5494,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.6242,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00279478,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.1879,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 91.3463,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 26.2147,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 67.8981,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 50.7844,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 39.4224,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 63.4838,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 301.078,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 304.667,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 27.1607,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 73.4883,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 60.0751,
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
          "id": "f366964b5c98d08dc48a6c208f26069db934b759",
          "message": "refactor(backends): adopt shared core helpers and complete MockBackend parity",
          "timestamp": "2026-11-24T19:59:53+01:00",
          "tree_id": "476857fe20da660f74ca8398c7a9eaa7f9f96b19",
          "url": "https://github.com/zLouis043/ZenitUI/commit/f366964b5c98d08dc48a6c208f26069db934b759"
        },
        "date": 1795546896793,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 257.466,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.19488,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00354654,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0342637,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0228604,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.595234,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.763847,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.671922,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.333493,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.989938,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 34.1461,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.6914,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.0949,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.5145,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.9293,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327332,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.4126,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 140.249,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.9972,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 99.7063,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.8034,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.8549,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.6917,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 439.509,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 456.954,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 43.5889,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 106.519,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 86.5894,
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
          "id": "f5d09ceee6087ee3c58460e60aa66c9b67b8f96e",
          "message": "feat(bench,ci): add real-backend benchmarks for Raylib and SDL3",
          "timestamp": "2026-11-25T12:48:05+01:00",
          "tree_id": "47fc50681ee0c6d8b37f112966589ba5d1981933",
          "url": "https://github.com/zLouis043/ZenitUI/commit/f5d09ceee6087ee3c58460e60aa66c9b67b8f96e"
        },
        "date": 1795607350320,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 348.569,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.51919,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435044,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0360773,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0249993,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.832054,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.00068,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.06278,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.463151,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.808526,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.5917,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 57.3242,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.2891,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.467,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 42.5692,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373513,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 63.8398,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.997,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 65.8831,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 154.677,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 125.283,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 95.9638,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 150.059,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 657.39,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 673.903,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 70.6486,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 151.831,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 128.187,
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
          "id": "fb2f2129c88edbc4dacc85a4937cb58a52cbedf6",
          "message": "fix(bench): Fixing benchmarks CI for backend performance data collections",
          "timestamp": "2026-11-25T13:01:08+01:00",
          "tree_id": "129ccaf40c9e03e865de25b0aff36b1c49742860",
          "url": "https://github.com/zLouis043/ZenitUI/commit/fb2f2129c88edbc4dacc85a4937cb58a52cbedf6"
        },
        "date": 1795608123879,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 164.081,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.91435,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00278169,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0143944,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0114889,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.40314,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.503684,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.464217,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.231829,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.762852,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 24.6002,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.0732,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.47755,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.0434,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 19.0716,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00281888,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.7316,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 93.6319,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 26.5603,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 70.1901,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 50.6645,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 38.9172,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 62.8832,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 299.4,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 295.575,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 29.4135,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 73.219,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 56.7394,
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
        "date": 1795610688269,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 166.093,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.91967,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0028502,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0149513,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0134554,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.418246,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.607739,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.483296,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.238314,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.741892,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.1067,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 21.7378,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.23625,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.9406,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.9886,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00279393,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 24.9229,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 92.7437,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 27.0861,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 70.4149,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 50.5528,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 38.257,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 61.0445,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 290.551,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 304.275,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 28.5635,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 72.4162,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 60.1105,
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
        "date": 1795625378695,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 160.457,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.8883,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00266894,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0146207,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0126808,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.399282,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.495085,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.456263,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.223068,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.705862,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.3969,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.2584,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.5807,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.936,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 17.4492,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00266753,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 24.4287,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 88.3287,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 26.732,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 66.6363,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 48.9233,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 37.7003,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 58.4674,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 277.774,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 282.054,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 28.0617,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 69.0245,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 57.5118,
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
        "date": 1795632778462,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 178.597,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.12365,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00312594,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0150671,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0124596,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.437275,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.566911,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.514408,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.254367,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.785413,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.8038,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 23.0776,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.66494,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.9305,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 20.8362,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00300845,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 26.673,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 99.1825,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 29.0303,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 75.2134,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 53.9996,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 41.2006,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 64.0059,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 311.235,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 307.554,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 29.4799,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 76.0529,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 63.7306,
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
        "date": 1795641614196,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 247.723,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.05468,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00382397,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0338624,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0230991,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.58395,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.736108,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.66721,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.333708,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.999288,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.3533,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.6788,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.899,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.6985,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.5806,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00328655,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.9212,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 137.791,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 41.0792,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 101.857,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.7957,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.4535,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 98.2393,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 434.856,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 445.539,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 42.3765,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 130.472,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 102.967,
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
        "date": 1795643324618,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 250.95,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.03979,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00463509,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.033387,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0239902,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.579948,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.73151,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.656841,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.321993,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.990941,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 32.9906,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 36.2044,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.7669,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.1745,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.5726,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327291,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.6582,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 137.515,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 43.6967,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.312,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 82.8236,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 64.6009,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 100.609,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 472.529,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 465.647,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.8061,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 101.664,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 87.9559,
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
        "date": 1795692608640,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 342.418,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.36135,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00369624,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0234237,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0208452,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.720223,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.948298,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.88542,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.440404,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.0278,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 45.5732,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.8722,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.8829,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 17.1699,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 41.0401,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0027018,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 57.3246,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 176.775,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 58.9875,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 132.197,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 112.234,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 89.688,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 137.143,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 781.194,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 790.738,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 50.6276,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 123.328,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 105.888,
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
        "date": 1795701918630,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 224.855,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.6716,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0028483,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0191623,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0163686,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.483717,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.623512,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.584378,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.282936,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.795448,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.2555,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.3782,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.6299,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 7.85752,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.7093,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208202,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.6031,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 117.858,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 40.3025,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 87.1575,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.538,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 58.112,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 93.9483,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 685.477,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 696.089,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 36.1432,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 83.5819,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 70.767,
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
        "date": 1795705391687,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 256.105,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.03334,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00410717,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0336625,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0239046,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.600571,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.753818,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.677201,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.321187,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.986381,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.5699,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.1753,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.8656,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 16.2185,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 32.2721,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327104,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.5338,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 140.132,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 41.784,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 100.33,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.1125,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.7727,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.8395,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 446.277,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 457.129,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.2271,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 101.512,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 88.0834,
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
        "date": 1795719676904,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 339.374,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.38057,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00410059,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0365803,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0250092,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.783736,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.980778,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.952008,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.465836,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.674044,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 47.292,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.9194,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.2779,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 20.9838,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 45.7327,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373026,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 60.3137,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 190.87,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 63.8194,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.947,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 121.345,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 91.7044,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 142.647,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 628.981,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 634.282,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.5723,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 141.623,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 123.704,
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
        "date": 1795728460638,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 269.829,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 4.26046,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00402262,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.033879,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0238625,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.596411,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.734551,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.677665,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.335812,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.988348,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.9257,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.3827,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.5387,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.2161,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.8743,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0032737,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.4197,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 139.609,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.6377,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 100.255,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 80.8017,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.764,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 100.149,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 465.906,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 469.899,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.0755,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 100.558,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 87.0751,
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
        "date": 1795728750573,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 179.091,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.16129,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00297561,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.015619,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0124903,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.437894,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.515843,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.49392,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.235955,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.729795,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 24.3498,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.7715,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.1971,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.7733,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 19.2311,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00292205,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 26.3217,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 96.7048,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 32.0271,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 72.3608,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 52.3732,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 40.0474,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 63.8002,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 320.964,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 296.282,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 28.842,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 69.4417,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 61.1204,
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
        "date": 1795730851410,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 340.358,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.33582,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466607,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0363699,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0251257,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.784049,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.970926,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.909597,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.447246,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.672801,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 44.9302,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 53.0877,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 17.2097,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.2507,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 45.0094,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373031,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 61.6335,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 196.759,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 76.2393,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 151.425,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 125.657,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.5598,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 147.446,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 655.6,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 668.162,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 54.266,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 144.212,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 124.079,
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
        "date": 1795733550784,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 253.537,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.94819,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466104,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0335517,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0255418,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.586661,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.733378,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.657481,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.319069,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.987916,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 32.9925,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.1172,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.4366,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.5768,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.4693,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327454,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.2979,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 139.652,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.0079,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 101.245,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 77.6568,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.2558,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.9376,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 440.374,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 450.159,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.9343,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 101.415,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 88.1597,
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
        "date": 1795734234086,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.125,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.94888,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00382473,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0335996,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0237511,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.58858,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.753763,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.660797,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.318837,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.988506,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.9992,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 34.6033,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.3653,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.4845,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.1433,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326879,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.0817,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 138.804,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.8997,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 101.23,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.2301,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.95,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 95.7256,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 439.93,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 452.561,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.5672,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 101.501,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 88.2047,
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
        "date": 1795735219533,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 346.214,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.30941,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0046703,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0364148,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0251329,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.794937,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.979979,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.93197,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.460643,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.671707,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.2279,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 52.8605,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.4409,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 14.1415,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.2228,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373046,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 61.67,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 195.933,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 74.9611,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 146.609,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 122.106,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 94.1539,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 146.644,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 630.175,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 665.695,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.879,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 146.116,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 127.127,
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
        "date": 1795810915286,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 165.731,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 2.93108,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00282668,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0145503,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.011597,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.40965,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.513692,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.456253,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.225794,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.699253,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 23.8399,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.0891,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.76228,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 12.4533,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.7334,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00267146,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.8677,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 87.7358,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 32.1707,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 69.4558,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 52.9679,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 40.3981,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 61.3794,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 308.02,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 290.45,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 29.1287,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 64.8354,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 55.2013,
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
        "date": 1795964013427,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 349.537,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 5.40097,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00435017,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0364493,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0269512,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.797531,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.986749,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.861563,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.47124,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.802374,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 49.3233,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 56.4077,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 14.4503,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.9935,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 43.8111,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00374544,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 64.1209,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 211.451,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 78.7557,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 156.438,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 126.201,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 97.9082,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 151.451,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 670.981,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 678.402,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 55.3986,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 155.068,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 134.746,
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
        "date": 1795965619074,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 232.507,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.80993,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00285339,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0175532,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0163951,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.512082,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.63907,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.560629,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.31174,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.820283,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.3638,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.3151,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.2797,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.1686,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 26.3546,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00207949,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.766,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 131.463,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 46.985,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 91.0681,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.9472,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.1783,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 104.119,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 702.917,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 707.107,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 37.449,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 89.5013,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 77.2873,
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
        "date": 1795970106545,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 343.398,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 6.1121,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00425607,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0245651,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0219195,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.715799,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.927085,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.815125,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.428042,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.03374,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 46.7745,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.0951,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 15.0967,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 15.3443,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 38.6627,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00269345,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 60.5304,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 197.939,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 70.5947,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 133.941,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 117.543,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 91.1737,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 144.347,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 804.731,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 812.165,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 51.7431,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 132.765,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 115.07,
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
        "date": 1795970884848,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 254.451,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.97979,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00354411,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0340331,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0215607,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.557327,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.699357,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.614996,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.34363,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.988525,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.3615,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.8741,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.3825,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 11.3026,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.8374,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327512,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.076,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 150.953,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 51.1682,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.352,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 83.6888,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.538,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 101.166,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 464.107,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 480.598,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.4508,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 107.465,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 93.7376,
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
        "date": 1795972819269,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 228.609,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.69772,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0028705,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0175214,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0164411,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.490915,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.625732,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.54172,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.308526,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.8165,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 31.7328,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 32.965,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.9529,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.922,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.2832,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208517,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.7037,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 133.498,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.2638,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 90.9175,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.8698,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.6848,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 100.485,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 647.326,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 648.484,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 37.4859,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 90.5475,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 78.0266,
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
        "date": 1795973366885,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 255.144,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 3.98976,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00361516,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0339068,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.021479,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.578,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.698905,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.637734,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.351862,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.995551,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.3878,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.3197,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.6349,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 13.4849,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.1447,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327531,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.7765,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 149.658,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.8019,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.281,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 82.0389,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 61.6075,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 100.175,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 465.978,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 464.544,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.427,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 106.91,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 93.731,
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
        "date": 1795975931839,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 256.531,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.07322,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00330202,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0333269,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.022844,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.583386,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.711149,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.638208,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.338642,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.984647,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.9446,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 29.5524,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.88728,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.964005,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.551,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327076,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.9571,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 94.1768,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 48.1326,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 103.071,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 80.3882,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.5213,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 92.0284,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 434.235,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 439.52,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.2025,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 70.3355,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 61.017,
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
        "date": 1795977499274,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 355.369,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.51687,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00529039,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0374154,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0256095,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.788374,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.01797,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.892886,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.49511,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.810229,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 50.9729,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.8051,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8673,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.20865,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.3152,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373302,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 58.457,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 134.02,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 72.2013,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 151.452,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 119.24,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 92.0995,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 134.782,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 614.869,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 617.734,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.7974,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 105.177,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 90.2134,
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
        "date": 1795977974768,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 356.55,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.49442,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00625195,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0375464,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0259398,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.792582,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.993552,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.894261,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.499902,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.809797,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 50.1312,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 46.7896,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.692,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.23833,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 44.0401,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0037322,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.8216,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 139.03,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 72.5801,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 151.629,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 120.435,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 90.7536,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 137.422,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 613.319,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 637.244,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 52.8458,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 110.397,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 92.3465,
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
        "date": 1795982096942,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 235.336,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.970265,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00315262,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0192191,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0184252,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.531425,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.682801,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.583505,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.326061,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.812699,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.9212,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.0148,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.37226,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.989525,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.1397,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208186,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.4062,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 89.2776,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 46.1271,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 92.8467,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 76.1956,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 60.5178,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 87.5646,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 478.001,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 485.231,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 37.3314,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 66.5077,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 56.6052,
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
        "date": 1795983764613,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 257.916,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.08919,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00437757,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0351237,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0256653,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.586958,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.751963,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.65441,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.370668,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.99143,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 36.5262,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 31.6378,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.43863,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.977715,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.6431,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.0032728,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.5896,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 99.5157,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.3188,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 103.048,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 82.9799,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 65.0951,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 94.6579,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 444.61,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 446.59,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.8225,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 71.7273,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 64.305,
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
        "date": 1795992223188,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 361.999,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.54124,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00594258,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0371871,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0272685,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.84054,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.0283,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.972292,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.511838,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.809356,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 52.8921,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 47.4605,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.9237,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.55896,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 43.3221,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373511,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 59.3381,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 140.1,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 72.2946,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 152.731,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 119.29,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 91.6166,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 134.663,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 626.574,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 639.448,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 52.9261,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 107.424,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 90.877,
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
        "date": 1796036502144,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 267.673,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.13448,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0051787,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0346308,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0258202,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.587046,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.741411,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.655348,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.358332,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.98348,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.1193,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 31.9656,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.0663,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.9429,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.3236,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327095,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 39.4746,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 97.3843,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 48.4724,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 101.641,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 80.777,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 62.1239,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 92.5404,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 439.199,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 451.729,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.8831,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 70.437,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 60.6663,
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
        "date": 1796037551309,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 167.896,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.80916,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0030054,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0169965,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0139892,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.416638,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.525267,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.484117,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.251006,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.684503,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.4275,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 20.0478,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 6.73037,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.84546,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.317,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00265321,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 26.0542,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 58.9977,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 30.8569,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 66.3355,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 53.1112,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 39.7694,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 60.1207,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 288.044,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 294.426,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 27.587,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 44.4288,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 38.2089,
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
        "date": 1796039183571,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 243.242,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.964815,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0033828,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0198523,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.020219,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.530045,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.683887,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.606854,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.325489,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.811372,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 33.5818,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 28.9826,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.76136,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.972925,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 25.7373,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208927,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 38.6373,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 89.2976,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 45.4571,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 91.9161,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 75.0368,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 59.3773,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 85.4451,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 500.308,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 509,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 36.8146,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 66.7079,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 56.9276,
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
        "date": 1796040238953,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 267.811,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.09547,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00463734,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0343125,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0256516,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.598522,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.762615,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.668397,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.352015,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.98543,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 36.1281,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.8777,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.1937,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.970385,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.4216,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327272,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.6319,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 99.5674,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.9825,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 103.925,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 85.3352,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 65.7853,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.9075,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 462.414,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 474.815,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.7812,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 72.991,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 63.1855,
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
        "date": 1796043436482,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 227.45,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.857995,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00333851,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0195405,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0181746,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.500821,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.639848,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.578689,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.306201,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.752665,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 32.3069,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 27.4683,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.64605,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.14338,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.2751,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00192911,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.4437,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 83.535,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 42.7984,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 87.2079,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 70.3511,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 56.2245,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 80.0947,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 520.852,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 540.535,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 34.2958,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 61.8588,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 52.8498,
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
        "date": 1796045004320,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 266.348,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.06088,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00470049,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0346953,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261772,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.591647,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.762507,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.684708,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.362433,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.985695,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 36.6165,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 32.7129,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.082,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.00565,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.1306,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326908,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.0181,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 99.5536,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.9149,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 106.347,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 84.9672,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 66.1616,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 96.2851,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 451.395,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 461.758,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.2818,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 91.89,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 63.3448,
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
        "date": 1796046272437,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 363.12,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.29739,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00437066,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0303442,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0273884,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.780103,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.04783,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.905483,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.491608,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 1.0573,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 48.4267,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.0726,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.8094,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.29131,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 38.3216,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00269338,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 61.0097,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 140.111,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 71.116,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 141.335,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 119.109,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 96.6163,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 135.192,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 639.817,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 643.292,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 53.0892,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 101.617,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 87.1908,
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
        "date": 1796047940159,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 358.363,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.49089,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00561466,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0373403,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261328,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.797033,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.00525,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.927421,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.494146,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.808849,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 50.2726,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 45.6866,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.484,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.20369,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 43.9265,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373045,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 58.2196,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 134.96,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 70.881,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 145.902,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 121.818,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 91.9509,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 134.397,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 620.732,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 634.993,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 51.8985,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 109.439,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 91.3298,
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
        "date": 1796060898256,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 265.824,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.09538,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00469639,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.036026,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0260406,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.607728,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.761764,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.71105,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.368352,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.986901,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.938,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.6437,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.0207,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.99999,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 30.5187,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00328693,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.9115,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 102.004,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.74,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 107.134,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 84.8212,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 65.6303,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 97.0622,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 458.077,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 474.078,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.5233,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 73.3012,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 63.4749,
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
        "date": 1796062051699,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 250.719,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.984135,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00364666,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0198163,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0196574,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.543071,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.7164,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.627682,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.337634,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.823811,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.8187,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.3697,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.12305,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.991695,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 28.1047,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00209831,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.2888,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 93.2195,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.0628,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 96.8193,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 77.3762,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 63.367,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 87.5977,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 507.187,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 513.582,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.0058,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 68.0112,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 59.0853,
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
        "date": 1796066231271,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 270.166,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.1142,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00466028,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0348095,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261948,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.582869,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.73332,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.679794,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.364097,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.986737,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.3585,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.823,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.418,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.98936,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.6434,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327417,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.0222,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 100.731,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 51.1022,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 106.906,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 86.8686,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 67.8021,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 98.2668,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 463.745,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 474.091,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.3102,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 71.2317,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 61.4262,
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
        "date": 1796123353590,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 190.824,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.891895,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00317132,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0170382,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0144444,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.437479,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.566089,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.522692,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.263893,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.746306,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.172,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.0983,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.34273,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.918285,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 20.5497,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00287228,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 28.0444,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 65.6042,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 35.1644,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 70.0987,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 56.4578,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 43.9757,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 64.6308,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 314.077,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 318.768,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 30.0193,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 49.8242,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 40.368,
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
        "date": 1796123653752,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 277.101,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.09891,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00497404,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0354185,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.022946,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.614576,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.792415,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.697379,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.397665,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.99568,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 41.4995,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 35.865,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.3247,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.56085,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.382,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00329449,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.2493,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 107.769,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 51.7228,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 109.983,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 87.8305,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 68.9994,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 99.6283,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 463.616,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 474.388,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.8831,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 76.259,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 64.6691,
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
        "date": 1796133299381,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 188.232,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.86806,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0036124,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0173991,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0151572,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.446959,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.561146,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.514202,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.274796,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.747879,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.8624,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 21.7187,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 7.45149,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.930355,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 19.8339,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00287685,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 28.3363,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 64.9254,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 34.1042,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 71.5331,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 58.1925,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 44.2631,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 64.3735,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 315.818,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 331.322,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 31.0343,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 50.5093,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 43.6246,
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
        "date": 1796248418899,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 247.936,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.98312,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0036288,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0197213,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0193615,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.544999,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.707455,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.623441,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.341723,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.811181,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.8142,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 29.8639,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.18328,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.03642,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.7922,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00207721,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.87,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 91.956,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.6984,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 96.962,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 79.9521,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 63.3187,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 89.1944,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 526.318,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 539.773,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.3834,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 69.1924,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 59.6862,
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
        "date": 1796330938834,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.706,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.02144,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0036555,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0206795,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0196488,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.552021,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.713621,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.636252,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.340864,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.819047,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 35.8981,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 30.1858,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.94609,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.941315,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 29.1232,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00211122,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 40.6274,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 91.9697,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 47.2962,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 97.0419,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 78.8519,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 62.2651,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 88.6392,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 504.998,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 517.031,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 39.3616,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 69.0222,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 58.9345,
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
        "date": 1796331626953,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 277.508,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.15951,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00463732,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0347964,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0261081,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.586541,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.762502,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.667352,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.364217,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.986812,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.2663,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.8656,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.1031,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.09871,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.7213,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326966,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 42.1549,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 100.836,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.7551,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 106.282,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 87.9639,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 65.1186,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 96.4966,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 455.752,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 471.033,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 41.3637,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 80.5236,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 66.9478,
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
        "date": 1796332638051,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 274.748,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.19751,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00546165,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0344457,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0255516,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.586269,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.749218,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.664655,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.372697,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.981719,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.1882,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.0247,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.3234,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.99655,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.9383,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00326668,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.5174,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 102.375,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 49.7358,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 105.561,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 85.2579,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 65.1229,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 98.3327,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 453.975,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 475.812,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.9262,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 76.9065,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 64.2166,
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
        "date": 1796385368365,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 377.22,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.61136,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00590837,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0376474,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0270193,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.841487,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.05705,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.997252,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.526645,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.809634,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 54.1084,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 46.1566,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.0062,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.28725,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 45.0603,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373271,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 60.3974,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 139.014,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 74.0331,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 151.955,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 126.121,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 94.1962,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 137.426,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 632.08,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 648.535,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 56.2347,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 103.803,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 87.7243,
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
        "date": 1796386513784,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 188.062,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.92903,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00300562,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0162904,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0143983,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.407813,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.519058,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.481859,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.251905,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.692272,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 25.3468,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 20.7735,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 6.85778,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.90525,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 19.1893,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00274395,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 28.0765,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 63.5214,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 33.4025,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 67.0009,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 58.6958,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 41.5696,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 61.0222,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 296.95,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 306.885,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 28.8036,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 45.7632,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 39.1222,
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
        "date": 1796388198520,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 277.441,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.15926,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00463746,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0350544,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0259943,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.583353,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.766086,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.674258,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.363672,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.994022,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 37.3759,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 33.1156,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.0763,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.02086,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 31.4564,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00328315,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 41.6508,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 100.083,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 50.7299,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 104.276,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 85.9223,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 64.8296,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 96.4953,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 462.108,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 469.481,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 41.5334,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 74.3972,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 64.224,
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
        "date": 1796390515648,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 387.711,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.6913,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00590835,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0372356,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0267007,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.913069,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.15304,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.0295,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.567096,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.802006,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 58.2991,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 50.7717,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.5096,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.36931,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 45.9807,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373485,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 76.8958,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 165.001,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 90.8335,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 174.973,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 153.648,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 134.08,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 174.256,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 818.537,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 810.39,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 61.9211,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 116.988,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 103.002,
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
        "date": 1796393565351,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 257.499,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.06941,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00366095,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0203867,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0202043,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.594633,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.785521,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.684744,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.364595,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.827546,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 38.7995,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 32.0569,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.28971,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.03726,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.4428,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00211234,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 50.3518,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 106.21,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 57.4934,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 111.631,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 96.6196,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 87.876,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 108.859,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 667.477,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 675.931,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 43.4913,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 75.0177,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 65.0962,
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
        "date": 1796407379750,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 187.074,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.97352,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00306496,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0170153,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0148496,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.459895,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.59746,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.552901,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.269746,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.696721,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 27.4144,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 21.9945,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 6.74443,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.937665,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 18.6301,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00267862,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 28.5259,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 65.3808,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 35.4912,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 74.5978,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 59.0958,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 46.7191,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 69.7468,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 336.416,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 349.92,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 31.4706,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 51.0882,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 44.1826,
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
        "date": 1796407803275,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 387.781,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.70382,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00590903,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0379142,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0272409,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.892209,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 1.12705,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 1.09247,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.56339,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.801321,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 58.1276,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 49.676,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 12.0904,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 1.43086,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 46.9595,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373238,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 66.148,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 150.143,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 80.2575,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 165.926,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 132.06,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 103.835,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 153.126,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 677.744,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 712.767,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 58.5036,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 112.694,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 98.2434,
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
        "date": 1796416392077,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 176.667,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.618865,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00247818,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0263449,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0173572,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.238634,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.292373,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.309385,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.133614,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.831318,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 14.4323,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 15.6233,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.54787,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.429405,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 22.7531,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00213883,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.4144,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 47.6266,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 29.2382,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 45.2668,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 49.3417,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 33.3542,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 54.3075,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 234.571,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 237.002,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 26.6364,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 37.1349,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 31.079,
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
        "date": 1796423686712,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 275.741,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.06454,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00404297,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0356255,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0212867,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.336571,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.423443,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.511684,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.200559,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.808954,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 20.4876,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.1224,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.3027,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.646965,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 37.6319,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373138,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 35.9073,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 71.4103,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 42.5019,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 71.185,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 72.2042,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 50.8846,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 81.8228,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 376.206,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 388.579,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 37.5645,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 56.9809,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 50.091,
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
        "date": 1796579042942,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 277.538,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 1.06569,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00404319,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0351129,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0212291,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.331447,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.429293,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.486016,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.200313,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.671457,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 20.9158,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 21.8207,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 11.1242,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.64461,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 39.3711,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00373096,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 36.5511,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 71.5492,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 42.9406,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 70.8522,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 74.8044,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 51.03,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 82.7404,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 391.216,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 388.422,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 38.0334,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 57.5542,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 48.9097,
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
        "date": 1796740415066,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 178.243,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.634455,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0026381,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0254088,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0166824,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.23254,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.298192,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.315531,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.130887,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.80773,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 15.031,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 14.3072,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.30463,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.392085,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 21.0265,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00207667,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.6685,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 45.9483,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 27.3046,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 46.3707,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 47.4285,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 33.5421,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 51.7832,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 231.56,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 238.035,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 27.0289,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 36.8741,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 31.6281,
            "unit": "us"
          }
        ]
      }
    ]
  }
}