Sides: {"tc_old": "204b03e", "tc_new": "c65697d", "mc_old": "02f16d2", "mc_new": "423f3b8", "unittests": "03afccc"}

- old mfcstd: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old msgcore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old msgstore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old perf_fanout: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new mfcstd: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new msgcore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new msgstore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new perf_fanout: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release

| bench | case | param | unit | runs | old p50 | old spread | new p50 | new spread | delta | verdict | old p99 | new p99 | old cpu | new cpu |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 7412557.5 | 7254090.0..7662755.0 | 7384580.0 | 7205860.0..7709365.0 | -0.4% | within spread | 8315815.0 | 8235612.5 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 458.2 | 438.4..570.4 | 414.9 | 393.9..491.6 | -9.4% | within spread | 706.3 | 632.0 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 3878.4 | 3730.2..4460.6 | 3501.8 | 3329.3..3928.8 | -9.7% | within spread | 4390.1 | 3839.0 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 212.2 | 204.0..260.4 | 209.5 | 203.2..259.3 | -1.3% | within spread | 250.5 | 268.6 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 761.0 | 751.5..774.5 | 768.1 | 734.7..773.7 | +0.9% | within spread | 810.3 | 817.6 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 22.4 | 22.2..28.3 | 19.0 | 18.8..19.6 | -15.0% | new faster | 35.6 | 25.4 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 23.4 | 21.9..28.1 | 18.8 | 18.8..35.9 | -20.0% | within spread | 28.1 | 23.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 22.6 | 21.1..27.6 | 18.8 | 18.8..19.3 | -16.5% | new faster | 28.1 | 20.7 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 21.9 | 21.9..28.1 | 18.8 | 18.8..40.6 | -14.3% | within spread | 66.4 | 60.2 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 42121.2 | 41063.3..43962.3 | 43252.3 | 42689.5..44779.6 | +2.7% | within spread | 43914.9 | 45504.5 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2519.5 | 2459.4..2709.4 | 2600.8 | 2487.5..3200.0 | +3.2% | within spread | 2786.7 | 2964.1 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 125.4 | 117.9..127.9 | 122.7 | 121.2..125.7 | -2.2% | within spread | 212.6 | 256.4 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 118.0 | 114.1..123.4 | 117.2 | 115.6..168.8 | -0.7% | within spread | 178.1 | 217.2 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 35.6 | 32.6..41.3 | 23.8 | 23.2..29.0 | -33.2% | new faster | 65.7 | 27.3 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 316.4 | 287.1..343.4 | 291.9 | 274.8..316.3 | -7.7% | within spread | 337.7 | 315.8 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.2 | 54.4..57.7 | 54.7 | 54.2..55.5 | -1.0% | within spread | 76.5 | 63.3 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 484.8 | 427.9..520.3 | 494.5 | 450.5..530.5 | +2.0% | within spread | 508.5 | 534.4 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2628.8 | 2575.8..2676.5 | 2648.6 | 2616.9..2753.4 | +0.8% | within spread | 2771.0 | 2763.0 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2593.1 | 2546.3..2605.1 | 2644.6 | 2597.1..2697.0 | +2.0% | within spread | 2643.6 | 2799.3 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 43.6 | 41.9..54.5 | 40.3 | 39.9..40.7 | -7.5% | new faster | 81.3 | 44.4 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 425.9 | 381.1..462.2 | 500.2 | 407.9..633.3 | +17.5% | within spread | 452.3 | 536.4 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 800.2 | 771.0..839.0 | 828.0 | 810.7..892.9 | +3.5% | within spread | 1051.2 | 979.4 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 693.0 | 679.7..707.8 | 770.3 | 742.2..826.6 | +11.2% | new SLOWER | 1012.5 | 1135.9 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.6 | 124.4..125.5 | 80.8 | 79.1..81.5 | -35.1% | new faster | 131.8 | 89.8 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4666.4 | 4539.4..4838.4 | 1678.8 | 1625.5..1781.7 | -64.0% | new faster | 4997.0 | 2020.2 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 298.3 | 284.9..301.7 | 133.8 | 128.8..137.0 | -55.1% | new faster | 314.6 | 149.0 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 1.6 | 1.6..1.6 | +0.0% | within spread | 4.9 | 5.0 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 712050.5 | 697345.0..738841.5 | 450962.0 | 447208.5..460702.0 | -36.7% | new faster | 729067.2 | 460222.2 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2522.5 | 2361.5..2566.5 | 2139.5 | 2039.0..2153.0 | -15.2% | new faster | 2632.5 | 2267.2 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 171.9 | 150.0..425.0 | 165.6 | 156.2..581.2 | -3.6% | within spread | 484.4 | 484.4 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 221.4 | 215.6..224.8 | 199.4 | 192.4..233.6 | -9.9% | within spread | 240.6 | 221.0 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 306.2 | 275.0..775.0 | 290.6 | 275.0..1050.0 | -5.1% | within spread | 1181.2 | 1087.5 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 353.6 | 344.0..364.0 | 331.6 | 319.2..398.8 | -6.2% | within spread | 438.6 | 430.2 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11489.6 | 11306.8..11745.0 | 11667.3 | 11500.6..12175.8 | +1.5% | within spread | 11872.6 | 12141.0 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2399.7 | 2365.2..2446.9 | 2470.8 | 2445.8..2534.2 | +3.0% | within spread | 2454.9 | 2538.3 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 78.8 | 75.5..82.8 | 77.6 | 75.8..93.2 | -1.6% | within spread | 80.7 | 85.0 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 48.8 | 47.5..49.9 | 50.6 | 49.4..68.3 | +3.7% | within spread | 61.8 | 51.8 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 95.5 | 92.1..107.8 | 100.0 | 91.8..230.5 | +4.8% | within spread | 112.2 | 106.6 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 66.0 | 63.8..67.3 | 67.3 | 65.3..78.9 | +2.0% | within spread | 70.6 | 69.1 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4872.1 | 4780.4..4954.5 | 4806.6 | 4684.4..4831.5 | -1.3% | within spread | 4981.0 | 4864.6 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 961775.0 | 954700.0..983200.0 | 973025.0 | 957625.0..1036550.0 | +1.2% | within spread | 997800.0 | 1025325.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 127930.0 | 126953.0..130366.0 | 129318.0 | 127218.0..131253.0 | +1.1% | within spread | 136757.5 | 135870.5 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 17570.4 | 17508.5..17945.3 | 17601.8 | 17393.7..17983.2 | +0.2% | within spread | 18282.3 | 18388.3 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 4922.6 | 4887.0..4974.2 | 4808.6 | 4745.6..4925.0 | -2.3% | within spread | 5067.7 | 4946.6 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 41373.2 | 41111.4..45078.6 | 41137.0 | 41008.4..42007.8 | -0.6% | within spread | 43102.7 | 42645.2 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12136.0 | 11987.2..14044.4 | 11945.4 | 11806.6..12188.8 | -1.6% | within spread | 12931.3 | 12532.4 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1402.2 | 1387.0..1420.3 | 1444.0 | 1414.3..1633.2 | +3.0% | within spread | 1453.8 | 1562.8 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1891150.0 | 1857700.0..1932866.7 | 1889266.7 | 1867666.7..1940633.3 | -0.1% | within spread | 2214233.3 | 2043550.0 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 130483.0 | 128910.0..133324.0 | 131807.0 | 129334.0..134634.0 | +1.0% | within spread | 138004.0 | 138492.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 310.8 | 307.0..317.9 | 310.3 | 307.1..323.1 | -0.2% | within spread | 400.1 | 437.5 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5501.3 | 5471.8..5594.0 | 5489.2 | 5470.2..5627.6 | -0.2% | within spread | 5724.6 | 5826.2 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1050.1 | 1047.4..1055.3 | 1069.7 | 1054.2..1084.4 | +1.9% | within spread | 1094.4 | 1103.1 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 455.8 | 450.6..463.5 | 461.6 | 457.3..468.8 | +1.3% | within spread | 485.7 | 508.5 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 309.1 | 304.0..314.2 | 309.9 | 302.2..315.7 | +0.2% | within spread | 343.6 | 415.3 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 310.5 | 297.2..562.7 | 309.6 | 297.4..557.4 | -0.3% | within spread | 341.3 | 320.0 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 309.2 | 302.2..313.3 | 310.6 | 304.8..316.5 | +0.5% | within spread | 482.1 | 330.8 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 306.8 | 303.6..312.2 | 308.9 | 303.1..317.2 | +0.7% | within spread | 336.1 | 351.0 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 485.5 | 482.8..493.0 | 461.5 | 452.5..471.7 | -5.0% | new faster | 543.3 | 481.7 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 488.9 | 468.2..577.2 | 463.4 | 444.0..555.0 | -5.2% | within spread | 502.1 | 473.6 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 488.3 | 481.8..501.1 | 463.3 | 455.3..474.4 | -5.1% | new faster | 520.1 | 481.7 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 485.1 | 480.6..493.2 | 462.9 | 457.3..465.3 | -4.6% | new faster | 518.5 | 553.4 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1158162.5 | 1058025.0..1349525.0 | 1138975.0 | 941275.0..1311750.0 | -1.7% | within spread | 1342787.5 | 1345287.5 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 55069.5 | 47649.0..77661.5 | 54309.5 | 45226.5..80651.5 | -1.4% | within spread | 94962.5 | 79396.0 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 43505.2 | 43143.5..44261.5 | 43341.0 | 43101.0..44181.5 | -0.4% | within spread | 47235.8 | 45395.5 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 43471.5 | 42854.0..44304.5 | 43701.0 | 43081.0..44238.0 | +0.5% | within spread | 50102.2 | 46974.0 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 43281.8 | 43157.5..44318.5 | 43388.0 | 42952.5..44223.0 | +0.2% | within spread | 44638.5 | 45331.5 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7428.3 | 7336.8..7595.8 | 7533.7 | 7477.6..7678.2 | +1.4% | within spread | 7795.3 | 7928.9 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7498.8 | 7340.1..7593.1 | 7525.2 | 7452.1..7690.0 | +0.4% | within spread | 7991.9 | 7829.4 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7504.1 | 7397.1..7600.8 | 7500.3 | 7468.1..7649.7 | -0.1% | within spread | 7858.6 | 8104.9 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1064775.0 | 1050820.0..1091560.0 | 1077410.0 | 1066350.0..1101010.0 | +1.2% | within spread | 1108375.0 | 1188270.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 91763.8 | 91085.5..94218.0 | 91806.8 | 91328.0..93755.0 | +0.0% | within spread | 96681.0 | 96327.0 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 379.1 | 369.6..433.2 | 393.9 | 387.6..414.1 | +3.9% | within spread | 412.8 | 418.4 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 358.0 | 354.2..366.6 | 389.5 | 386.8..464.3 | +8.8% | new SLOWER | 367.3 | 417.2 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 226552.5 | 221660.0..228770.0 | 229912.5 | 227945.0..237290.0 | +1.5% | within spread | 234302.5 | 238222.5 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27207.5 | 26688.0..32671.5 | 29369.2 | 28419.0..30086.0 | +7.9% | within spread | 28606.5 | 30440.2 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 55.3 | 54.4..69.3 | 55.0 | 54.5..56.3 | -0.5% | within spread | 59.7 | 57.0 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 55.2 | 54.6..56.3 | 55.2 | 54.3..68.7 | +0.0% | within spread | 56.6 | 58.4 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 139.4 | 137.8..145.2 | 133.7 | 131.3..159.5 | -4.1% | within spread | 144.5 | 139.4 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5409.8 | 5291.1..5503.2 | 5397.7 | 5347.6..5608.1 | -0.2% | within spread | 5566.7 | 5637.9 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 914.9 | 908.5..919.6 | 925.2 | 920.8..943.3 | +1.1% | new SLOWER | 952.4 | 958.2 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 328.3 | 325.6..353.8 | 333.0 | 329.9..340.4 | +1.4% | within spread | 336.4 | 343.4 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 349.0 | 343.6..357.3 | 350.5 | 344.6..358.3 | +0.4% | within spread | 358.3 | 359.3 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 620.3 | 337.9..626.0 | 343.8 | 338.7..634.4 | -44.6% | within spread | 951.7 | 370.4 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 342.9 | 339.8..348.9 | 345.5 | 337.2..356.0 | +0.7% | within spread | 391.2 | 453.5 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 495.7 | 491.8..507.7 | 494.0 | 485.2..502.7 | -0.4% | within spread | 519.0 | 526.5 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 137.4 | 136.0..141.0 | 133.2 | 129.2..158.5 | -3.1% | within spread | 141.5 | 137.2 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 138.0 | 135.3..141.6 | 133.0 | 128.7..136.4 | -3.7% | within spread | 142.9 | 137.4 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 137.4 | 132.9..139.3 | 132.0 | 130.4..136.1 | -3.9% | within spread | 139.5 | 137.3 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 136.4 | 135.6..163.9 | 133.1 | 130.5..137.8 | -2.5% | within spread | 141.3 | 139.0 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2457.2 | 2408.7..2470.1 | 2392.4 | 2372.5..2410.8 | -2.6% | within spread | 2565.9 | 2454.9 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1122.0 | 1115.9..1125.3 | 1102.9 | 1100.3..1120.3 | -1.7% | within spread | 1130.0 | 1111.1 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 426.3 | 424.0..675.1 | 428.4 | 414.1..674.7 | +0.5% | within spread | 457.5 | 501.4 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16670.2 | 11299.5..29418.0 | 16598.0 | 11355.5..29514.0 | -0.4% | within spread | 17465.0 | 21663.2 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1721.5 | 1708.2..1784.6 | 1734.4 | 1702.2..1761.0 | +0.8% | within spread | 1810.9 | 1931.9 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 575.5 | 566.2..846.5 | 796.3 | 564.5..847.8 | +38.4% | within spread | 617.8 | 1259.0 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 32.5 | 31.4..120.0 | 32.4 | 31.9..120.2 | -0.4% | within spread | 35.9 | 49.1 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 593.5 | 543.9..879.3 | 601.3 | 573.5..874.6 | +1.3% | within spread | 611.2 | 849.2 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 48.5 | 46.2..129.1 | 47.7 | 46.0..264.0 | -1.8% | within spread | 51.4 | 67.4 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 32.6 | 31.5..116.8 | 102.6 | 32.5..129.2 | +214.1% | within spread | 43.6 | 120.7 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.6 | 92.2..106.3 | 93.2 | 89.0..134.0 | -3.5% | within spread | 99.4 | 102.3 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 162.2 | 161.3..165.6 | 157.2 | 154.7..160.3 | -3.1% | new faster | 170.0 | 168.2 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 98.9 | 97.8..99.9 | 95.9 | 94.2..97.0 | -3.1% | new faster | 104.4 | 100.2 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.8 | 91.7..122.2 | 92.4 | 90.2..122.7 | -3.5% | within spread | 101.0 | 93.4 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 109.8 | 101.5..119.3 | 111.9 | 108.0..130.2 | +1.9% | within spread | 117.7 | 120.6 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 52.2 | 48.3..62.0 | 52.4 | 49.8..54.8 | +0.2% | within spread | 52.8 | 53.5 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 50.0 | 48.6..68.7 | 50.1 | 46.9..66.8 | +0.1% | within spread | 51.1 | 64.9 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 960.6 | 953.5..993.5 | 962.8 | 949.0..1130.5 | +0.2% | within spread | 997.0 | 996.3 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 409.0 | 400.2..448.7 | 413.8 | 391.6..480.6 | +1.2% | within spread | 433.4 | 431.2 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 402.2 | 391.3..731.7 | 401.0 | 387.1..709.8 | -0.3% | within spread | 417.1 | 424.8 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 915250.0 | 853800.0..1415200.0 | 877950.0 | 839900.0..1384800.0 | -4.1% | within spread | 1031850.0 | 990700.0 | 0.0 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 117400.0 | 95100.0..119500.0 | 109300.0 | 86000.0..119800.0 | -6.9% | within spread | 129600.0 | 125200.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 118250.0 | 114500.0..131100.0 | 118750.0 | 115900.0..187700.0 | +0.4% | within spread | 143450.0 | 132800.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 66050.0 | 65000.0..66800.0 | 65400.0 | 64700.0..66700.0 | -1.0% | within spread | 74200.0 | 70500.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38290600.0 | 37737500.0..42136100.0 | 37488350.0 | 36729200.0..40982200.0 | -2.1% | within spread | 38934900.0 | 38212150.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2745000.0 | 2694700.0..3094800.0 | 2711200.0 | 2660000.0..2871600.0 | -1.2% | within spread | 2836850.0 | 2844250.0 | 3125000.0 | 2604166.7 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 36527900.0 | 36058100.0..39677000.0 | 35886450.0 | 35226100.0..39037300.0 | -1.8% | within spread | 37012600.0 | 36728650.0 | 35714285.7 | 35714285.7 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2560550.0 | 2540800.0..2952700.0 | 2498950.0 | 2479600.0..2544600.0 | -2.4% | within spread | 2577900.0 | 2517700.0 | 3125000.0 | 2083333.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 621.1 | 581.5..634.2 | 641.2 | 617.7..715.6 | +3.2% | within spread | 634.5 | 656.5 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5218.8 | 5055.2..5475.1 | 5191.6 | 4994.2..5939.2 | -0.5% | within spread | 5398.6 | 5423.4 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1484.3 | 1446.5..1834.4 | 1523.6 | 1462.8..1711.0 | +2.6% | within spread | 1589.6 | 1553.4 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1200.3 | 1142.2..1553.3 | 1179.7 | 1146.2..1254.0 | -1.7% | within spread | 1241.2 | 1250.3 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 593.9 | 590.0..601.4 | 598.8 | 596.9..639.2 | +0.8% | within spread | 599.6 | 599.7 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5042.3 | 4897.4..6231.6 | 5087.8 | 4917.1..5344.6 | +0.9% | within spread | 5159.9 | 5246.0 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1531.6 | 1441.8..1802.5 | 1534.7 | 1445.3..1563.9 | +0.2% | within spread | 1567.6 | 1556.0 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1182.9 | 1111.3..1554.4 | 1162.3 | 1134.0..1267.7 | -1.7% | within spread | 1246.8 | 1217.1 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1142.8 | 1095.0..1185.5 | 1101.5 | 1090.0..1706.5 | -3.6% | within spread | 1172.2 | 1142.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11284.2 | 10903.5..11756.0 | 11783.2 | 11303.5..13740.5 | +4.4% | within spread | 11618.0 | 12308.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3131.0 | 2986.0..4058.5 | 3254.2 | 3167.0..4042.5 | +3.9% | within spread | 3265.0 | 3319.5 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4557.8 | 4307.5..5094.5 | 4579.8 | 4308.5..4807.0 | +0.5% | within spread | 4631.8 | 4757.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1110.1 | 1095.4..1139.9 | 1100.7 | 1080.2..1126.0 | -0.8% | within spread | 1123.0 | 1106.0 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11219.3 | 10613.0..11824.7 | 11621.8 | 11076.5..12280.0 | +3.6% | within spread | 11331.5 | 11860.5 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3191.0 | 3000.9..4025.2 | 3185.6 | 3147.0..3757.3 | -0.2% | within spread | 3281.9 | 3247.3 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3897.8 | 3621.2..4097.1 | 3863.7 | 3769.2..4137.6 | -0.9% | within spread | 4000.0 | 4011.9 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4604250.0 | 4323300.0..5297500.0 | 4856900.0 | 4466500.0..5582900.0 | +5.5% | within spread | 5170050.0 | 6565250.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2044100.0 | 1966200.0..2263300.0 | 2097200.0 | 2016300.0..2456800.0 | +2.6% | within spread | 2520450.0 | 2474400.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4613350.0 | 4479400.0..5627000.0 | 4723100.0 | 4457000.0..5857200.0 | +2.4% | within spread | 5735450.0 | 5201200.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2035300.0 | 1941700.0..2253200.0 | 2047400.0 | 2001100.0..2189400.0 | +0.6% | within spread | 2351350.0 | 2379200.0 | 1041666.7 | 520833.3 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 31875950.0 | 30868700.0..34117600.0 | 31657400.0 | 30981300.0..33380400.0 | -0.7% | within spread | 32611150.0 | 36320550.0 | 29017857.1 | 29017857.1 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4298150.0 | 3950400.0..4753000.0 | 4243350.0 | 4106500.0..4813600.0 | -1.3% | within spread | 6348550.0 | 5164850.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17076850.0 | 16640300.0..19578500.0 | 16707200.0 | 16441700.0..18125000.0 | -2.2% | within spread | 18933200.0 | 21523650.0 | 15625000.0 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3648650.0 | 3124900.0..4402000.0 | 3402400.0 | 3150800.0..4259200.0 | -6.7% | within spread | 6990800.0 | 6902550.0 | 1041666.7 | 2083333.3 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3616.7 | 3504.4..3720.8 | 3592.5 | 3502.4..3953.1 | -0.7% | within spread | 3673.1 | 3930.9 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 331.1 | 316.2..335.2 | 332.4 | 323.4..342.6 | +0.4% | within spread | 334.1 | 349.9 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 325.1 | 310.9..327.9 | 326.1 | 318.0..342.9 | +0.3% | within spread | 330.8 | 333.1 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3579.9 | 3519.8..10507.1 | 3572.6 | 3516.8..3848.9 | -0.2% | within spread | 3732.5 | 3623.3 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 329.6 | 316.2..343.8 | 328.1 | 321.6..334.8 | -0.5% | within spread | 332.3 | 331.1 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 324.9 | 311.5..364.3 | 326.1 | 318.6..331.7 | +0.4% | within spread | 335.1 | 330.0 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3372.2 | 3274.7..4035.6 | 3722.9 | 3348.1..4014.9 | +10.4% | within spread | 7115.5 | 5752.1 | 173.3 | 185.1 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 233.0 | 228.2..237.5 | 232.8 | 227.0..238.5 | -0.1% | within spread | 417.0 | 403.1 | 531.2 | 500.0 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 127.9 | 124.9..161.4 | 129.2 | 124.0..130.3 | +1.0% | within spread | 235.3 | 231.3 | 281.2 | 281.2 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 126.3 | 124.6..129.1 | 125.5 | 123.5..126.3 | -0.6% | within spread | 172.4 | 195.3 | 250.0 | 250.0 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 23184.1 | 22006.9..24055.8 | 22690.9 | 20808.8..23927.2 | -2.1% | within spread | 23184.1 | 22690.9 | 166.4 | 168.8 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 36724.6 | 34988.8..38777.6 | 37513.1 | 35025.2..38627.0 | +2.1% | within spread | 36724.6 | 37513.1 | 94.5 | 94.5 |
