window.BENCHMARK_DATA = {
  "lastUpdate": 1797858187091,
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
            "name": "Luigi Inquieto",
            "username": "zLouis043"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "e94072a94352c611c6585ef09baaec540c1bfed4",
          "message": "Merge pull request #15 from zLouis043/development\n\nRelease v1.0.0",
          "timestamp": "2026-12-16T12:12:58+01:00",
          "tree_id": "a57eefef7cb737d7bd96413093acb2fca242ddf3",
          "url": "https://github.com/zLouis043/ZenitUI/commit/e94072a94352c611c6585ef09baaec540c1bfed4"
        },
        "date": 1797419710434,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 252.447,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.922705,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.0027322,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0353732,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0218655,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.352556,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.444633,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.472021,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.188303,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.99621,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 21.1899,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 22.6587,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 10.4611,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.641405,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.5942,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00260445,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 35.1358,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 66.8457,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 39.7525,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 44.7121,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 71.0431,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 48.5753,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 74.2562,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 322.053,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 357.129,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 40.199,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 77.4383,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 60.8175,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "Luigi Inquieto",
            "username": "zLouis043"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "db7ad48b2df62707e4c2053b31b6582b2d79cc5a",
          "message": "Merge pull request #17 from zLouis043/development\n\nRelease v1.0.1",
          "timestamp": "2026-12-16T13:28:21+01:00",
          "tree_id": "d60df7316976e3b1657685c11c8248e8429f27f1",
          "url": "https://github.com/zLouis043/ZenitUI/commit/db7ad48b2df62707e4c2053b31b6582b2d79cc5a"
        },
        "date": 1797424215079,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 206.044,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.827195,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00326832,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0270977,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0161621,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.245996,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.309279,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.361312,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.151014,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.987525,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 16.1177,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 16.7162,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 9.11135,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.51928,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 27.13,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00327743,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 25.9408,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 50.3464,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 31.7824,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 33.8819,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 55.1155,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 38.0003,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 56.6771,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 250.949,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 294.75,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 32.4652,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 63.8466,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 49.2845,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "Luigi Inquieto",
            "username": "zLouis043"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "0e022eac8864c9c05610c104ae016e3696f3a5d1",
          "message": "Merge pull request #19 from zLouis043/development\n\nRelease v1.0.2",
          "timestamp": "2026-12-16T22:26:38+01:00",
          "tree_id": "7ba978df082d975f10cbc76d8b6088f715835313",
          "url": "https://github.com/zLouis043/ZenitUI/commit/0e022eac8864c9c05610c104ae016e3696f3a5d1"
        },
        "date": 1797456536791,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 184.675,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.67993,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00207538,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.026502,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0142865,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.230172,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.299237,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.312681,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.130519,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.807841,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 14.8039,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 14.2859,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 8.25216,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.39529,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.0868,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00208318,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 23.6037,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 46.1617,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 26.9519,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 30.5948,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 48.2493,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 32.5247,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 49.2397,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 208.914,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 242.542,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 29.553,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 56.2907,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 43.9877,
            "unit": "us"
          }
        ]
      },
      {
        "commit": {
          "author": {
            "email": "louis.003.lt@gmail.com",
            "name": "Luigi Inquieto",
            "username": "zLouis043"
          },
          "committer": {
            "email": "noreply@github.com",
            "name": "GitHub",
            "username": "web-flow"
          },
          "distinct": true,
          "id": "d7a9bc63e7816c00fa78d434143be327c68bf446",
          "message": "Merge pull request #32 from zLouis043/development\n\nRelease v1.1.0",
          "timestamp": "2026-12-21T13:53:50+01:00",
          "tree_id": "257eabda6b043526e0ddec721a3631b0c6f0b155",
          "url": "https://github.com/zLouis043/ZenitUI/commit/d7a9bc63e7816c00fa78d434143be327c68bf446"
        },
        "date": 1797858184472,
        "tool": "customSmallerIsBetter",
        "benches": [
          {
            "name": "parse.zstyle.200rules",
            "value": 146.774,
            "unit": "us"
          },
          {
            "name": "parse.zmarkup.100elements",
            "value": 0.678575,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_1term",
            "value": 0.00287804,
            "unit": "us"
          },
          {
            "name": "micro.Value.construct_2term",
            "value": 0.0200199,
            "unit": "us"
          },
          {
            "name": "micro.Value.lerp",
            "value": 0.0126281,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from",
            "value": 0.234871,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.copy",
            "value": 0.295542,
            "unit": "us"
          },
          {
            "name": "micro.ComputedStyle.from_with_parent",
            "value": 0.309459,
            "unit": "us"
          },
          {
            "name": "micro.evaluateKeyframes",
            "value": 0.117139,
            "unit": "us"
          },
          {
            "name": "micro.tickCss.100",
            "value": 0.729923,
            "unit": "us"
          },
          {
            "name": "micro.tickCssAndOverlay.100",
            "value": 12.2416,
            "unit": "us"
          },
          {
            "name": "micro.tickImperative.100",
            "value": 12.2778,
            "unit": "us"
          },
          {
            "name": "micro.tree.addChild.1000",
            "value": 6.97784,
            "unit": "us"
          },
          {
            "name": "micro.tree.removeAllChildren.1000",
            "value": 0.452285,
            "unit": "us"
          },
          {
            "name": "micro.tree.drawChildren.500",
            "value": 24.7674,
            "unit": "us"
          },
          {
            "name": "micro.SmallVector.push_back_inline",
            "value": 0.00287476,
            "unit": "us"
          },
          {
            "name": "system.frame.static100",
            "value": 20.5205,
            "unit": "us"
          },
          {
            "name": "system.frame.200rules",
            "value": 38.5781,
            "unit": "us"
          },
          {
            "name": "system.frame.transitions100",
            "value": 22.9404,
            "unit": "us"
          },
          {
            "name": "system.frame.animated100",
            "value": 37.4769,
            "unit": "us"
          },
          {
            "name": "system.frame.wide200",
            "value": 40.8524,
            "unit": "us"
          },
          {
            "name": "system.frame.layout_stress",
            "value": 26.8904,
            "unit": "us"
          },
          {
            "name": "system.frame.mixed200",
            "value": 41.8398,
            "unit": "us"
          },
          {
            "name": "system.frame.large1000",
            "value": 187.95,
            "unit": "us"
          },
          {
            "name": "system.frame.classChange.1000",
            "value": 220.78,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.static",
            "value": 26.6575,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.scaleAnim",
            "value": 48.7026,
            "unit": "us"
          },
          {
            "name": "system.frame.filtered50.rotAnim",
            "value": 37.7503,
            "unit": "us"
          }
        ]
      }
    ]
  }
}