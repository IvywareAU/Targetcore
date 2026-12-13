Sides: {"tc_old": "204b03e", "tc_new": "d25d95c", "mc_old": "02f16d2", "mc_new": "423f3b8", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8336842.5 | 7547870.0..8435225.0 | 8253477.5 | 7512655.0..8549095.0 | -1.0% | within spread | 8772922.5 | 8717837.5 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 467.6 | 445.5..687.2 | 420.0 | 411.6..539.0 | -10.2% | within spread | 758.0 | 657.2 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 3983.5 | 3786.8..4396.1 | 3773.0 | 3407.1..4292.6 | -5.3% | within spread | 4429.8 | 4156.1 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 216.1 | 212.8..238.2 | 215.0 | 212.9..234.6 | -0.5% | within spread | 262.0 | 266.9 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 771.4 | 761.5..787.6 | 773.3 | 760.6..838.5 | +0.2% | within spread | 854.0 | 907.7 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 34.2 | 31.9..44.7 | 23.8 | 23.4..35.4 | -30.6% | within spread | 64.5 | 52.2 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 318.6 | 287.4..348.4 | 278.2 | 257.3..309.3 | -12.7% | within spread | 337.2 | 296.9 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.8 | 54.7..58.4 | 54.9 | 54.2..58.2 | -1.6% | within spread | 106.8 | 99.0 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 493.0 | 447.8..540.9 | 505.6 | 446.3..542.0 | +2.6% | within spread | 519.8 | 531.1 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 42.8 | 42.0..44.6 | 40.3 | 39.9..41.1 | -5.9% | new faster | 85.0 | 81.7 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 440.9 | 387.3..485.2 | 534.7 | 412.9..609.2 | +21.3% | within spread | 456.4 | 573.4 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.9 | 124.2..145.3 | 118.4 | 117.9..120.5 | -5.2% | new faster | 148.8 | 139.2 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4830.0 | 4652.4..5057.9 | 6717.8 | 6493.0..7388.8 | +39.1% | new SLOWER | 5238.1 | 7412.5 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 302.7 | 298.8..358.9 | 346.2 | 337.7..362.2 | +14.4% | within spread | 339.9 | 385.3 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 2.1 | 2.1..2.1 | +27.3% | new SLOWER | 5.4 | 3.9 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 752391.8 | 720675.5..780950.0 | 1091109.5 | 1061321.5..1171449.0 | +45.0% | new SLOWER | 766708.0 | 1117923.5 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2468.2 | 2436.0..2785.0 | 2823.8 | 2758.5..2842.0 | +14.4% | within spread | 2866.2 | 3077.2 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 156.2 | 156.2..175.0 | 181.2 | 181.2..481.2 | +16.0% | new SLOWER | 412.5 | 443.8 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 225.2 | 220.8..232.4 | 274.0 | 246.8..284.8 | +21.7% | new SLOWER | 294.8 | 315.0 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 287.5 | 281.2..300.0 | 334.4 | 312.5..843.8 | +16.3% | new SLOWER | 909.4 | 834.4 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 359.2 | 353.2..374.4 | 417.2 | 402.8..424.0 | +16.1% | new SLOWER | 522.2 | 547.2 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11727.2 | 11364.2..13812.4 | 11926.4 | 11551.2..12279.0 | +1.7% | within spread | 12220.8 | 12333.3 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2451.6 | 2405.3..2492.4 | 2525.5 | 2473.2..2533.3 | +3.0% | within spread | 2490.4 | 2556.5 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 80.5 | 79.8..87.5 | 80.2 | 75.8..90.1 | -0.3% | within spread | 81.7 | 81.7 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 49.7 | 48.4..59.1 | 51.7 | 50.5..57.9 | +3.9% | within spread | 51.0 | 52.4 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 97.6 | 95.9..125.9 | 97.7 | 93.7..161.8 | +0.1% | within spread | 101.9 | 102.2 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 67.1 | 65.2..73.7 | 68.5 | 66.7..74.0 | +2.1% | within spread | 69.6 | 69.5 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4953.6 | 4881.4..5231.6 | 4849.0 | 4745.1..5332.5 | -2.1% | within spread | 5121.0 | 5046.4 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 986612.5 | 960175.0..1007650.0 | 995587.5 | 964250.0..1009750.0 | +0.9% | within spread | 1027675.0 | 1046550.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 132215.5 | 130132.0..135116.0 | 132524.5 | 128252.0..135500.0 | +0.2% | within spread | 135143.5 | 139745.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 18195.5 | 17991.0..19837.8 | 18174.4 | 17715.6..18275.7 | -0.1% | within spread | 18554.5 | 18604.2 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5074.6 | 4892.2..5350.2 | 4948.3 | 4789.2..5025.4 | -2.5% | within spread | 5408.1 | 5202.8 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 42835.8 | 41193.2..43531.6 | 42419.4 | 41601.4..42786.2 | -1.0% | within spread | 43781.0 | 44021.1 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12437.7 | 11907.8..12889.0 | 12217.0 | 11822.4..12389.0 | -1.8% | within spread | 12879.5 | 12861.4 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1429.5 | 1382.0..1463.3 | 1490.0 | 1433.3..1501.9 | +4.2% | within spread | 1494.0 | 1554.3 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1938633.3 | 1890266.7..1952733.3 | 1948916.7 | 1930466.7..2052100.0 | +0.5% | within spread | 2054100.0 | 2054816.7 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 134436.0 | 129768.0..136380.0 | 134675.0 | 130684.0..144676.0 | +0.2% | within spread | 139422.0 | 139674.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 320.3 | 313.1..325.0 | 317.9 | 314.8..372.6 | -0.8% | within spread | 328.2 | 334.1 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5661.6 | 5484.0..5887.6 | 5667.2 | 5577.7..5893.1 | +0.1% | within spread | 5799.3 | 5845.0 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1078.8 | 1053.3..1159.2 | 1087.9 | 1058.6..1158.4 | +0.8% | within spread | 1097.0 | 1110.5 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 467.5 | 454.7..476.0 | 472.9 | 459.0..482.0 | +1.2% | within spread | 472.6 | 495.0 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 317.9 | 311.4..367.5 | 316.6 | 305.0..386.9 | -0.4% | within spread | 334.0 | 328.1 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 319.5 | 308.9..629.0 | 317.8 | 310.8..654.1 | -0.5% | within spread | 361.1 | 363.3 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 315.8 | 309.6..321.3 | 317.1 | 306.2..382.2 | +0.4% | within spread | 327.2 | 322.3 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 315.6 | 309.4..388.5 | 316.8 | 309.1..324.9 | +0.4% | within spread | 321.7 | 324.0 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 499.3 | 478.1..559.3 | 470.6 | 456.3..481.9 | -5.7% | within spread | 511.3 | 488.0 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 494.2 | 480.4..582.5 | 474.9 | 465.9..557.9 | -3.9% | within spread | 585.3 | 526.0 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 497.7 | 491.2..508.9 | 473.2 | 455.5..544.4 | -4.9% | within spread | 504.7 | 496.1 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 497.8 | 491.5..552.0 | 471.6 | 464.8..478.7 | -5.3% | new faster | 516.8 | 482.3 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1292425.0 | 1044025.0..1411450.0 | 1206037.5 | 1029400.0..1361775.0 | -6.7% | within spread | 1664112.5 | 1510462.5 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 56303.2 | 50026.5..66731.0 | 54139.5 | 45436.0..72018.5 | -3.8% | within spread | 82526.8 | 74888.5 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 44682.8 | 43187.0..45364.5 | 44643.8 | 43283.5..45763.5 | -0.1% | within spread | 52080.5 | 45859.8 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44889.8 | 43423.5..45631.5 | 44628.2 | 44192.0..45675.0 | -0.6% | within spread | 46629.0 | 45488.0 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 44641.5 | 43190.5..44751.0 | 44706.8 | 43441.5..45674.5 | +0.1% | within spread | 45577.0 | 46908.8 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7612.1 | 7496.9..7637.8 | 7704.1 | 7576.9..7819.3 | +1.2% | within spread | 7698.9 | 7776.7 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7611.5 | 7420.1..7623.0 | 7651.3 | 7567.9..7842.4 | +0.5% | within spread | 7707.5 | 7754.7 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7614.4 | 7438.5..7725.6 | 7818.7 | 7552.0..7856.8 | +2.7% | within spread | 7801.7 | 8004.8 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1095380.0 | 1051230.0..1117930.0 | 1108785.0 | 1077820.0..1120270.0 | +1.2% | within spread | 1115575.0 | 1134425.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 94761.2 | 91298.0..96645.5 | 94548.2 | 91563.5..96279.0 | -0.2% | within spread | 96458.8 | 96359.2 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 384.3 | 373.3..394.0 | 404.3 | 393.1..414.2 | +5.2% | within spread | 410.6 | 440.0 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 364.4 | 359.5..410.3 | 400.4 | 388.2..431.0 | +9.9% | within spread | 384.5 | 415.3 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 231287.5 | 227970.0..284185.0 | 238750.0 | 233815.0..240325.0 | +3.2% | within spread | 243752.5 | 252617.5 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27957.0 | 27597.5..28778.0 | 30355.5 | 28852.0..31293.0 | +8.6% | new SLOWER | 29130.0 | 31493.2 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 56.3 | 55.4..69.2 | 56.3 | 55.7..56.9 | -0.0% | within spread | 58.4 | 58.0 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 56.3 | 55.0..69.0 | 56.4 | 55.1..56.5 | +0.3% | within spread | 57.0 | 57.0 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 142.6 | 139.3..143.4 | 136.7 | 133.8..137.8 | -4.1% | new faster | 145.9 | 139.8 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5528.0 | 5357.9..5597.9 | 5539.2 | 5375.2..5676.3 | +0.2% | within spread | 5645.5 | 5669.5 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 938.4 | 915.5..952.2 | 946.4 | 926.7..989.5 | +0.9% | within spread | 948.3 | 955.5 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 336.1 | 329.8..342.7 | 339.9 | 336.9..340.9 | +1.1% | within spread | 344.2 | 346.2 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 357.9 | 348.6..361.6 | 354.8 | 349.3..359.2 | -0.9% | within spread | 365.5 | 360.5 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 347.5 | 345.4..639.0 | 347.2 | 333.6..625.0 | -0.1% | within spread | 368.0 | 361.2 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 350.7 | 340.6..356.4 | 351.8 | 344.1..405.3 | +0.3% | within spread | 358.4 | 363.1 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 506.4 | 502.0..512.9 | 504.8 | 495.0..507.6 | -0.3% | within spread | 515.7 | 511.4 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 141.7 | 138.6..144.3 | 135.4 | 129.1..137.9 | -4.4% | new faster | 144.8 | 138.9 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 141.1 | 138.1..142.6 | 135.4 | 127.8..137.9 | -4.1% | new faster | 142.4 | 137.1 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 141.6 | 139.0..163.1 | 135.7 | 130.6..160.1 | -4.2% | within spread | 143.6 | 138.1 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 141.6 | 138.2..163.7 | 136.4 | 131.9..140.3 | -3.7% | within spread | 145.2 | 138.8 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2486.5 | 2478.9..2834.3 | 2413.3 | 2375.2..2637.1 | -2.9% | within spread | 2614.7 | 2574.9 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1127.2 | 1117.8..1136.9 | 1112.3 | 1103.8..1225.5 | -1.3% | within spread | 1166.8 | 1177.8 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 437.8 | 424.2..449.6 | 437.1 | 428.3..440.7 | -0.2% | within spread | 456.6 | 457.2 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 17204.5 | 11581.0..29690.5 | 17274.8 | 11053.5..17718.5 | +0.4% | within spread | 20391.0 | 20339.0 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1768.5 | 1757.7..1846.1 | 1755.9 | 1718.3..1809.5 | -0.7% | within spread | 1813.6 | 1828.6 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 582.7 | 579.5..814.9 | 590.9 | 578.5..827.0 | +1.4% | within spread | 607.3 | 640.7 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 33.0 | 32.5..123.5 | 33.2 | 32.4..35.0 | +0.8% | within spread | 34.3 | 33.4 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 607.5 | 600.5..650.9 | 633.3 | 582.6..867.5 | +4.2% | within spread | 655.4 | 714.5 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 47.8 | 47.2..128.4 | 48.6 | 47.1..169.2 | +1.7% | within spread | 51.9 | 51.7 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 34.3 | 32.7..119.7 | 33.2 | 32.5..118.0 | -3.0% | within spread | 35.0 | 35.8 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.8 | 92.2..106.5 | 93.3 | 91.2..102.5 | -3.6% | within spread | 98.0 | 94.4 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 166.3 | 161.7..167.4 | 161.5 | 156.9..165.0 | -2.9% | within spread | 170.5 | 167.0 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 100.0 | 97.8..122.8 | 97.3 | 95.0..121.1 | -2.8% | within spread | 101.1 | 98.9 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.8 | 92.3..123.1 | 92.5 | 90.5..119.0 | -3.5% | within spread | 98.4 | 94.3 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 113.5 | 110.8..119.3 | 113.1 | 107.6..124.0 | -0.3% | within spread | 117.3 | 115.5 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 55.1 | 49.5..63.5 | 50.3 | 50.0..53.6 | -8.7% | within spread | 56.3 | 50.6 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 51.1 | 49.6..68.6 | 50.1 | 49.4..67.2 | -1.8% | within spread | 51.4 | 51.2 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 989.2 | 967.1..1083.2 | 986.1 | 955.5..1083.0 | -0.3% | within spread | 1034.2 | 1026.7 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 418.2 | 409.2..451.3 | 411.8 | 399.4..444.0 | -1.5% | within spread | 434.1 | 441.1 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 408.3 | 398.8..725.9 | 404.8 | 393.1..726.5 | -0.8% | within spread | 427.3 | 422.0 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 974950.0 | 878200.0..1189200.0 | 901600.0 | 831100.0..1150200.0 | -7.5% | within spread | 1557800.0 | 1040800.0 | 2232142.9 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 116650.0 | 103300.0..122600.0 | 108450.0 | 92800.0..119600.0 | -7.0% | within spread | 135900.0 | 125900.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 119650.0 | 115600.0..150200.0 | 119900.0 | 115100.0..163500.0 | +0.2% | within spread | 141200.0 | 157450.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 65550.0 | 65100.0..66900.0 | 65300.0 | 64800.0..125000.0 | -0.4% | within spread | 71750.0 | 72200.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 39213450.0 | 37247300.0..42353400.0 | 38360800.0 | 36881300.0..41057500.0 | -2.2% | within spread | 40563000.0 | 39379350.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2775050.0 | 2734500.0..3000000.0 | 2730850.0 | 2672500.0..2856700.0 | -1.6% | within spread | 3003550.0 | 3001350.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 37314350.0 | 35926600.0..40701400.0 | 36648000.0 | 35277600.0..39337600.0 | -1.8% | within spread | 38041350.0 | 36901550.0 | 37946428.6 | 36830357.1 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2587400.0 | 2554100.0..2835500.0 | 2519200.0 | 2481200.0..2558200.0 | -2.6% | within spread | 2703400.0 | 2650350.0 | 2604166.7 | 2083333.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 631.3 | 599.4..655.5 | 626.0 | 596.1..718.6 | -0.8% | within spread | 635.4 | 644.7 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5098.5 | 5045.6..5418.9 | 5182.7 | 5010.2..6095.1 | +1.7% | within spread | 5183.1 | 5296.6 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1465.7 | 1449.7..1733.4 | 1504.1 | 1447.0..1775.9 | +2.6% | within spread | 1541.1 | 1568.4 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1212.2 | 1166.0..1437.0 | 1172.2 | 1121.7..1430.5 | -3.3% | within spread | 1254.0 | 1221.0 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 599.8 | 591.5..703.4 | 601.5 | 597.2..681.6 | +0.3% | within spread | 607.7 | 616.3 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5123.8 | 5059.6..6058.9 | 5208.1 | 5053.3..5888.2 | +1.6% | within spread | 5208.3 | 5336.8 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1455.1 | 1437.8..1722.3 | 1491.7 | 1447.8..1755.5 | +2.5% | within spread | 1529.4 | 1564.6 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1167.1 | 1127.8..1430.1 | 1167.8 | 1158.8..1430.6 | +0.1% | within spread | 1231.2 | 1219.6 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1142.5 | 1106.0..1236.5 | 1110.2 | 1096.5..1700.0 | -2.8% | within spread | 1169.8 | 1126.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11168.8 | 10554.0..11315.5 | 11714.0 | 11613.5..14088.5 | +4.9% | new SLOWER | 11515.8 | 12253.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3294.8 | 3049.5..3755.5 | 3752.2 | 3174.5..4264.0 | +13.9% | within spread | 3374.0 | 3783.2 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4566.5 | 4318.0..4746.5 | 4609.5 | 4448.5..4924.0 | +0.9% | within spread | 4697.5 | 4712.0 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1133.2 | 1105.3..1340.0 | 1107.1 | 1082.1..1417.5 | -2.3% | within spread | 1166.0 | 1132.3 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11144.3 | 10674.9..12085.1 | 11763.6 | 11664.1..14023.1 | +5.6% | within spread | 11344.0 | 11937.9 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3137.7 | 2968.6..3669.3 | 3450.3 | 3140.6..3926.2 | +10.0% | within spread | 3324.4 | 3534.8 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3820.4 | 3762.2..4433.4 | 3958.8 | 3855.9..4208.6 | +3.6% | within spread | 4030.3 | 4059.3 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 5094350.0 | 4866100.0..5726000.0 | 5059600.0 | 4450100.0..5685100.0 | -0.7% | within spread | 6605400.0 | 6085200.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2230350.0 | 2087900.0..2589000.0 | 2137600.0 | 2028000.0..2192100.0 | -4.2% | within spread | 3148400.0 | 3202150.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 5086850.0 | 4612000.0..5693200.0 | 5057600.0 | 4707900.0..5291900.0 | -0.6% | within spread | 5911650.0 | 6452900.0 | 1116071.4 | 3348214.3 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2141850.0 | 2084400.0..2476300.0 | 2072500.0 | 2040600.0..2219400.0 | -3.2% | within spread | 2927950.0 | 2629450.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 32773200.0 | 31444700.0..33452600.0 | 32388550.0 | 31369400.0..34785100.0 | -1.2% | within spread | 34716400.0 | 34280400.0 | 29017857.1 | 29017857.1 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4412350.0 | 4215100.0..5198900.0 | 4420000.0 | 4163300.0..4894800.0 | +0.2% | within spread | 6636600.0 | 6339100.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17748850.0 | 16386900.0..18839600.0 | 17425000.0 | 16656900.0..18249400.0 | -1.8% | within spread | 19667500.0 | 18746150.0 | 15625000.0 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3583450.0 | 3437100.0..4049900.0 | 3386100.0 | 3026200.0..3999200.0 | -5.5% | within spread | 5128900.0 | 5366950.0 | 1041666.7 | 2083333.3 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3864.6 | 3526.6..3978.8 | 3912.7 | 3482.7..4333.9 | +1.2% | within spread | 4420.6 | 4321.3 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 332.4 | 323.8..352.8 | 332.2 | 320.1..339.4 | -0.1% | within spread | 336.9 | 334.7 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 327.1 | 324.8..342.2 | 326.5 | 313.4..331.4 | -0.2% | within spread | 334.5 | 328.6 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3874.3 | 3534.3..4119.5 | 3807.2 | 3555.8..4302.3 | -1.7% | within spread | 4418.1 | 4664.9 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 332.3 | 324.3..334.9 | 330.0 | 324.7..335.1 | -0.7% | within spread | 336.3 | 331.6 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 325.2 | 319.8..334.0 | 326.5 | 320.4..330.6 | +0.4% | within spread | 327.2 | 327.4 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 4015.1 | 3889.9..4287.6 | 4073.2 | 3796.4..4493.7 | +1.4% | within spread | 5826.3 | 5759.2 | 189.0 | 181.1 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 240.9 | 231.7..247.3 | 239.9 | 234.6..250.9 | -0.4% | within spread | 466.1 | 477.6 | 562.5 | 562.5 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 129.9 | 127.5..133.6 | 129.8 | 126.9..164.5 | -0.1% | within spread | 248.0 | 262.4 | 296.9 | 328.1 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 126.9 | 125.0..148.3 | 126.7 | 125.2..161.2 | -0.2% | within spread | 239.4 | 242.2 | 312.5 | 296.9 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22554.3 | 21552.5..24183.4 | 22211.0 | 18342.6..24132.7 | -1.5% | within spread | 22554.3 | 22211.0 | 166.4 | 170.3 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 34185.8 | 33816.1..38479.3 | 35470.8 | 32919.4..37457.5 | +3.8% | within spread | 34185.8 | 35470.8 | 94.5 | 94.5 |
