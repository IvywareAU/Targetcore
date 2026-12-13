Sides: {"tc_old": "204b03e", "tc_new": "b675359", "mc_old": "02f16d2", "mc_new": "423f3b8", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8057790.0 | 7600865.0..8185360.0 | 8055092.5 | 7502935.0..8108990.0 | -0.0% | within spread | 8611765.0 | 8704440.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 467.0 | 445.2..840.7 | 424.9 | 416.0..432.8 | -9.0% | new faster | 695.7 | 606.8 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 4149.9 | 3925.8..5199.2 | 3594.4 | 3455.1..3824.4 | -13.4% | new faster | 4464.3 | 4116.9 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 216.2 | 204.2..270.8 | 215.6 | 208.2..220.4 | -0.3% | within spread | 278.3 | 257.4 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 765.8 | 751.8..946.6 | 773.0 | 768.6..801.5 | +0.9% | within spread | 1010.6 | 790.4 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 35.3 | 32.9..52.2 | 23.9 | 23.6..42.5 | -32.4% | within spread | 60.1 | 56.7 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 336.5 | 316.2..353.1 | 290.6 | 251.5..306.3 | -13.6% | new faster | 361.7 | 309.9 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.8 | 54.6..69.2 | 55.1 | 54.3..70.1 | -1.1% | within spread | 84.3 | 96.2 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 504.6 | 476.8..537.2 | 480.0 | 460.4..538.8 | -4.9% | within spread | 538.7 | 525.3 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 42.9 | 41.7..57.6 | 40.3 | 40.0..57.9 | -6.0% | within spread | 84.0 | 78.3 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 441.8 | 390.5..483.7 | 526.0 | 491.6..612.5 | +19.1% | new SLOWER | 473.8 | 572.2 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 125.0 | 124.3..169.6 | 80.9 | 80.7..100.2 | -35.3% | new faster | 138.6 | 87.2 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4746.2 | 4647.4..4992.6 | 1720.4 | 1632.2..1930.0 | -63.8% | new faster | 5188.2 | 1951.0 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 301.9 | 285.6..325.2 | 133.0 | 132.2..137.1 | -55.9% | new faster | 328.0 | 156.4 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.7 | 2.1 | 2.1..2.1 | +27.3% | new SLOWER | 3.1 | 3.7 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 739156.5 | 723247.0..774906.5 | 459272.5 | 449962.0..493699.0 | -37.9% | new faster | 756068.2 | 472027.2 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2437.8 | 2347.0..2710.0 | 2189.0 | 2180.5..2196.0 | -10.2% | new faster | 2665.2 | 2386.0 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 162.5 | 162.5..168.8 | 175.0 | 162.5..375.0 | +7.7% | within spread | 400.0 | 543.8 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 224.2 | 218.0..227.6 | 197.8 | 193.6..231.2 | -11.8% | within spread | 305.0 | 270.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 287.5 | 281.2..287.5 | 306.2 | 287.5..612.5 | +6.5% | within spread | 993.8 | 900.0 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 358.8 | 351.2..396.4 | 334.6 | 325.6..351.2 | -6.7% | within spread | 448.6 | 477.4 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11666.0 | 11366.2..11712.8 | 11855.5 | 11573.0..12221.0 | +1.6% | within spread | 11962.8 | 12086.9 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2444.2 | 2389.1..2451.3 | 2520.7 | 2460.8..2538.1 | +3.1% | new SLOWER | 2465.8 | 2605.1 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 80.2 | 77.2..83.8 | 78.8 | 74.3..83.3 | -1.7% | within spread | 81.9 | 83.4 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 49.8 | 47.5..50.5 | 51.6 | 49.3..51.8 | +3.7% | within spread | 50.2 | 52.0 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 101.2 | 91.8..112.8 | 96.8 | 92.0..111.0 | -4.3% | within spread | 104.7 | 101.0 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 67.1 | 63.0..68.3 | 68.4 | 65.0..110.7 | +2.0% | within spread | 68.6 | 69.7 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4912.1 | 4798.4..4984.2 | 4832.8 | 4725.8..5313.2 | -1.6% | within spread | 5002.4 | 5055.1 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 984600.0 | 978700.0..1104050.0 | 990875.0 | 964350.0..1046825.0 | +0.6% | within spread | 1050475.0 | 1049837.5 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 130968.5 | 128810.0..137931.0 | 131325.5 | 127130.0..141642.0 | +0.3% | within spread | 140424.0 | 138896.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 18018.4 | 17386.5..18578.4 | 17964.4 | 17590.0..19174.1 | -0.3% | within spread | 18469.7 | 18577.2 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5040.9 | 4973.2..5450.2 | 4927.1 | 4822.6..5007.0 | -2.3% | within spread | 5307.9 | 5157.8 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 42590.4 | 41084.0..46297.4 | 41934.3 | 40579.8..43350.6 | -1.5% | within spread | 44929.5 | 43325.7 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12418.5 | 12153.2..13970.8 | 12179.7 | 11775.0..13957.4 | -1.9% | within spread | 13138.5 | 12606.7 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1427.6 | 1388.0..1596.0 | 1456.9 | 1440.7..1484.3 | +2.1% | within spread | 1522.5 | 1671.0 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1924650.0 | 1883666.7..1944466.7 | 1949616.7 | 1906933.3..2094033.3 | +1.3% | within spread | 2020200.0 | 2094383.3 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 133373.0 | 128456.0..135556.0 | 134036.0 | 133326.0..136766.0 | +0.5% | within spread | 136115.0 | 138403.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 316.9 | 309.8..371.7 | 316.8 | 308.8..328.7 | -0.0% | within spread | 328.6 | 327.2 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5591.0 | 5457.8..5800.2 | 5605.8 | 5436.2..5822.7 | +0.3% | within spread | 5678.0 | 5797.4 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1070.9 | 1044.5..1077.5 | 1081.2 | 1066.5..1168.2 | +1.0% | within spread | 1091.1 | 1117.8 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 463.5 | 452.5..535.8 | 471.2 | 455.6..478.1 | +1.7% | within spread | 564.7 | 479.7 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 312.0 | 302.7..382.9 | 315.6 | 302.2..323.3 | +1.1% | within spread | 373.6 | 333.5 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 312.7 | 300.6..583.5 | 316.1 | 303.4..586.6 | +1.1% | within spread | 328.6 | 343.5 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 312.0 | 304.3..314.7 | 317.0 | 309.5..324.6 | +1.6% | within spread | 321.2 | 360.4 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 311.7 | 303.4..404.3 | 315.7 | 304.8..318.0 | +1.3% | within spread | 338.2 | 319.4 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 491.8 | 477.9..502.0 | 469.5 | 455.0..476.4 | -4.5% | new faster | 522.6 | 515.3 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 491.1 | 473.8..590.5 | 468.5 | 454.4..559.5 | -4.6% | within spread | 517.4 | 509.0 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 493.4 | 480.2..564.2 | 469.6 | 458.4..492.0 | -4.8% | within spread | 509.1 | 487.8 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 493.4 | 481.9..496.6 | 470.7 | 459.9..512.4 | -4.6% | within spread | 508.1 | 535.5 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1224275.0 | 1025875.0..1382725.0 | 1210487.5 | 1089600.0..1393400.0 | -1.1% | within spread | 1527512.5 | 1566937.5 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 57806.2 | 53681.0..79644.5 | 54873.5 | 52178.0..77120.5 | -5.1% | within spread | 79286.0 | 77234.2 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 44252.8 | 43076.5..44337.5 | 44215.0 | 44065.0..45441.5 | -0.1% | within spread | 45342.2 | 44790.5 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44194.0 | 42666.0..44816.0 | 44341.0 | 43312.5..44524.0 | +0.3% | within spread | 44893.5 | 45727.2 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 44297.8 | 42933.0..45399.0 | 44330.0 | 43123.0..44777.0 | +0.1% | within spread | 48275.5 | 46287.0 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7580.1 | 7409.5..7838.9 | 7668.6 | 7501.3..7814.6 | +1.2% | within spread | 7695.5 | 7833.6 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7576.2 | 7387.9..7590.4 | 7680.3 | 7628.4..7743.3 | +1.4% | new SLOWER | 7680.2 | 7859.7 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7578.1 | 7415.6..7930.2 | 7657.9 | 7499.9..7728.9 | +1.1% | within spread | 7749.3 | 7929.8 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1092690.0 | 1063990.0..1107220.0 | 1099075.0 | 1074260.0..1118120.0 | +0.6% | within spread | 1136480.0 | 1113910.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 93786.2 | 91499.0..96390.0 | 93693.0 | 91324.5..94294.0 | -0.1% | within spread | 95627.8 | 95235.2 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 381.2 | 371.2..391.1 | 403.4 | 390.3..421.4 | +5.8% | within spread | 410.9 | 421.2 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 362.1 | 352.5..390.9 | 400.0 | 385.5..455.0 | +10.5% | within spread | 382.6 | 413.0 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 228107.5 | 222260.0..233385.0 | 235777.5 | 229065.0..243760.0 | +3.4% | within spread | 233010.0 | 248230.0 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27772.0 | 26989.0..28050.0 | 30118.5 | 29404.5..34679.0 | +8.4% | new SLOWER | 29298.8 | 32204.0 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 55.8 | 54.4..57.2 | 56.1 | 54.8..59.5 | +0.4% | within spread | 56.8 | 57.3 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 56.2 | 54.5..75.5 | 56.2 | 55.0..66.9 | +0.1% | within spread | 59.3 | 57.1 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 141.8 | 136.8..164.9 | 136.5 | 133.3..155.5 | -3.8% | within spread | 145.1 | 143.7 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5479.4 | 5366.9..5722.8 | 5489.8 | 5351.0..5660.2 | +0.2% | within spread | 5590.9 | 5697.9 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 933.8 | 917.4..940.1 | 941.3 | 929.5..945.8 | +0.8% | within spread | 974.3 | 960.4 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 334.1 | 326.9..335.0 | 337.6 | 330.4..342.3 | +1.0% | within spread | 340.5 | 343.1 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 357.6 | 346.5..368.8 | 354.2 | 347.5..413.0 | -1.0% | within spread | 369.0 | 358.2 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 347.4 | 337.4..630.5 | 347.2 | 340.2..626.8 | -0.1% | within spread | 368.6 | 355.9 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 348.6 | 340.7..420.5 | 351.0 | 340.6..355.0 | +0.7% | within spread | 465.2 | 368.8 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 504.9 | 492.1..514.2 | 503.1 | 491.6..506.0 | -0.4% | within spread | 515.1 | 517.8 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 140.0 | 138.9..163.7 | 135.7 | 131.0..158.2 | -3.1% | within spread | 152.2 | 143.5 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 138.7 | 133.0..170.9 | 136.0 | 133.1..159.2 | -1.9% | within spread | 141.8 | 153.0 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 139.0 | 135.8..152.1 | 136.0 | 133.0..136.7 | -2.2% | within spread | 140.9 | 136.9 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 138.9 | 135.0..141.3 | 136.1 | 129.2..136.6 | -2.0% | within spread | 142.4 | 138.4 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2461.1 | 2450.2..2539.2 | 2396.1 | 2335.2..2512.4 | -2.6% | within spread | 2552.5 | 2512.9 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1127.6 | 1123.0..1133.5 | 1106.6 | 1102.2..1128.5 | -1.9% | within spread | 1137.4 | 1126.7 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 439.1 | 434.6..676.4 | 436.9 | 434.1..672.1 | -0.5% | within spread | 458.4 | 472.0 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16858.8 | 11508.0..28422.0 | 17253.8 | 11339.0..28658.5 | +2.3% | within spread | 18753.0 | 19818.5 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1759.0 | 1703.5..1780.9 | 1751.0 | 1709.4..1849.0 | -0.5% | within spread | 1790.6 | 1790.5 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 579.9 | 564.2..826.0 | 581.0 | 557.1..815.4 | +0.2% | within spread | 631.7 | 623.0 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 53.5 | 32.5..128.4 | 33.6 | 31.2..164.6 | -37.2% | within spread | 77.2 | 36.3 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 604.6 | 558.5..879.2 | 640.3 | 570.9..865.9 | +5.9% | within spread | 655.4 | 721.3 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 47.5 | 45.0..128.1 | 48.8 | 45.5..144.4 | +2.7% | within spread | 48.9 | 58.5 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 34.4 | 32.2..116.3 | 34.0 | 31.8..97.5 | -1.1% | within spread | 36.2 | 34.1 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.8 | 94.2..151.8 | 93.4 | 91.2..107.2 | -3.5% | within spread | 103.2 | 100.2 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 165.7 | 160.7..211.2 | 160.0 | 156.2..162.9 | -3.4% | within spread | 181.4 | 174.5 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 99.8 | 97.4..128.1 | 97.0 | 94.7..97.4 | -2.8% | within spread | 100.9 | 103.1 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.7 | 93.5..124.3 | 92.5 | 90.3..119.3 | -3.4% | within spread | 96.9 | 93.9 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 112.5 | 108.7..119.2 | 113.2 | 105.0..118.4 | +0.6% | within spread | 120.1 | 117.7 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 52.9 | 49.5..62.0 | 51.9 | 48.8..54.6 | -2.0% | within spread | 56.4 | 54.2 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 51.1 | 49.9..68.7 | 50.0 | 48.2..68.4 | -2.1% | within spread | 53.9 | 53.0 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 988.2 | 952.2..1002.0 | 980.7 | 942.5..1004.8 | -0.8% | within spread | 1031.5 | 1013.2 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 418.8 | 402.4..452.0 | 414.0 | 401.6..441.9 | -1.1% | within spread | 453.3 | 424.4 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 409.2 | 399.2..731.2 | 402.4 | 384.4..732.1 | -1.7% | within spread | 413.1 | 444.4 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 895650.0 | 846000.0..963300.0 | 867250.0 | 767400.0..965900.0 | -3.2% | within spread | 1059050.0 | 1045600.0 | 0.0 | 1116071.4 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 110700.0 | 94100.0..119100.0 | 114300.0 | 90900.0..120200.0 | +3.3% | within spread | 130700.0 | 127750.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 110200.0 | 107300.0..120900.0 | 110350.0 | 105700.0..144300.0 | +0.1% | within spread | 138800.0 | 125400.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 64650.0 | 63700.0..65300.0 | 64450.0 | 63500.0..66300.0 | -0.3% | within spread | 70950.0 | 72150.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38279150.0 | 37771800.0..41889500.0 | 37795800.0 | 37450800.0..40517000.0 | -1.3% | within spread | 38707300.0 | 38952700.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2771400.0 | 2691400.0..2934100.0 | 2728900.0 | 2658600.0..2857500.0 | -1.5% | within spread | 2875650.0 | 2794100.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 36900600.0 | 36112400.0..41453200.0 | 36098250.0 | 35431700.0..37966000.0 | -2.2% | within spread | 37700850.0 | 36599000.0 | 37946428.6 | 36830357.1 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2562500.0 | 2511400.0..2842900.0 | 2510050.0 | 2465800.0..2738200.0 | -2.0% | within spread | 2590000.0 | 2550050.0 | 2604166.7 | 2083333.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 639.5 | 603.5..705.8 | 636.1 | 598.1..643.3 | -0.5% | within spread | 645.9 | 639.8 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5178.4 | 5134.6..5984.4 | 5124.9 | 5082.4..6119.0 | -1.0% | within spread | 5270.8 | 5369.2 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1578.9 | 1474.3..1786.4 | 1494.9 | 1451.5..1555.6 | -5.3% | within spread | 1600.2 | 1553.7 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1246.5 | 1180.5..1469.3 | 1167.2 | 1137.0..1376.1 | -6.4% | within spread | 1265.3 | 1238.9 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 604.0 | 601.0..623.0 | 600.9 | 596.0..717.7 | -0.5% | within spread | 614.7 | 604.7 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5206.8 | 5112.4..6137.3 | 5084.8 | 4948.1..5163.2 | -2.3% | within spread | 5818.3 | 5170.0 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1498.2 | 1466.5..1789.1 | 1461.5 | 1439.8..1749.5 | -2.4% | within spread | 1584.7 | 1549.8 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1191.2 | 1144.0..1468.8 | 1165.7 | 1107.0..1267.5 | -2.1% | within spread | 1275.6 | 1253.7 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1132.8 | 1107.5..1197.5 | 1102.2 | 1053.5..1113.0 | -2.7% | within spread | 1158.5 | 1117.8 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11137.5 | 10521.5..13691.5 | 11659.2 | 11045.5..12092.0 | +4.7% | within spread | 11247.0 | 11792.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3073.0 | 2973.5..3790.0 | 3218.0 | 3131.5..3877.0 | +4.7% | within spread | 3085.0 | 3304.8 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4502.5 | 4101.0..4570.5 | 4630.0 | 4229.0..5048.5 | +2.8% | within spread | 4518.8 | 4689.2 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1147.4 | 1136.0..1333.7 | 1108.3 | 1082.3..1258.6 | -3.4% | within spread | 1163.9 | 1112.9 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11112.4 | 10263.0..12886.2 | 11578.2 | 11017.2..13669.9 | +4.2% | within spread | 11271.6 | 11676.5 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3028.8 | 2975.3..3371.8 | 3224.4 | 3128.3..3731.5 | +6.5% | within spread | 3080.4 | 3275.8 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3769.1 | 3666.1..3975.8 | 3897.7 | 3785.3..4182.4 | +3.4% | within spread | 3852.4 | 4029.0 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4764150.0 | 4447200.0..5416400.0 | 4640100.0 | 4391700.0..4848000.0 | -2.6% | within spread | 5460050.0 | 5145450.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2145550.0 | 2040900.0..2245500.0 | 2102450.0 | 2027400.0..2194800.0 | -2.0% | within spread | 2643900.0 | 2610150.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4616200.0 | 4443600.0..5287500.0 | 4806100.0 | 4392800.0..5445500.0 | +4.1% | within spread | 5478600.0 | 5112400.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2112850.0 | 2020900.0..2154100.0 | 2127150.0 | 2029300.0..2268900.0 | +0.7% | within spread | 2444600.0 | 2488800.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 31851750.0 | 31350300.0..32418400.0 | 31295200.0 | 30677700.0..31628400.0 | -1.7% | within spread | 32949400.0 | 32007750.0 | 26785714.3 | 29017857.1 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4427900.0 | 4204100.0..5654900.0 | 4227600.0 | 4051700.0..4549500.0 | -4.5% | within spread | 9134400.0 | 5044450.0 | 4166666.7 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17395700.0 | 16857600.0..17976800.0 | 16951250.0 | 16669900.0..17559200.0 | -2.6% | within spread | 18611100.0 | 17980850.0 | 14508928.6 | 14508928.6 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3531300.0 | 3243800.0..3897100.0 | 3570050.0 | 3218300.0..3807000.0 | +1.1% | within spread | 4999400.0 | 4549200.0 | 2083333.3 | 2604166.7 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3714.4 | 3546.3..4418.9 | 3682.2 | 3518.0..4041.0 | -0.9% | within spread | 4253.4 | 4398.1 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 331.4 | 323.6..340.4 | 332.1 | 323.6..337.8 | +0.2% | within spread | 338.2 | 333.0 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 326.4 | 317.4..332.6 | 326.8 | 318.0..335.8 | +0.1% | within spread | 330.6 | 330.5 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3817.6 | 3549.6..4917.6 | 3781.1 | 3533.6..4283.1 | -1.0% | within spread | 4288.9 | 4302.1 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 333.3 | 324.4..379.6 | 329.8 | 314.9..331.6 | -1.1% | within spread | 336.6 | 331.8 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 325.5 | 317.2..333.7 | 326.1 | 311.1..327.8 | +0.2% | within spread | 334.3 | 327.1 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3923.6 | 3458.0..4454.3 | 3768.0 | 3334.5..4007.3 | -4.0% | within spread | 5147.6 | 5580.0 | 183.1 | 173.3 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 238.9 | 232.0..246.6 | 238.1 | 229.1..243.0 | -0.4% | within spread | 440.6 | 425.6 | 593.8 | 562.5 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 129.9 | 126.7..137.0 | 128.0 | 126.1..131.1 | -1.5% | within spread | 234.9 | 238.3 | 312.5 | 265.6 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 127.2 | 126.3..139.2 | 126.7 | 125.3..130.6 | -0.5% | within spread | 221.5 | 217.9 | 281.2 | 328.1 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22992.7 | 18483.5..24184.6 | 21992.8 | 19652.2..22967.9 | -4.3% | within spread | 22992.7 | 21992.8 | 166.4 | 173.4 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 35719.1 | 31600.4..37685.7 | 35493.0 | 33347.2..37656.1 | -0.6% | within spread | 35719.1 | 35493.0 | 91.4 | 91.4 |
