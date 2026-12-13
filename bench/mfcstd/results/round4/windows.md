Sides: {"tc_old": "204b03e", "tc_new": "cb24916", "mc_old": "02f16d2", "mc_new": "adc8737", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 7537790.0 | 7371210.0..7851070.0 | 7486637.5 | 7333030.0..7608735.0 | -0.7% | within spread | 8207792.5 | 8264025.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 466.0 | 444.2..651.0 | 411.1 | 399.2..588.7 | -11.8% | within spread | 871.5 | 598.1 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 3892.8 | 3643.2..4516.1 | 3502.4 | 3359.4..4845.9 | -10.0% | within spread | 4593.6 | 3992.3 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 217.2 | 207.0..255.9 | 209.2 | 205.3..248.7 | -3.7% | within spread | 270.9 | 271.7 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 763.5 | 749.4..770.2 | 770.0 | 750.8..778.0 | +0.9% | within spread | 867.1 | 853.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 22.9 | 22.6..23.0 | 19.1 | 18.9..24.0 | -16.4% | within spread | 40.4 | 37.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 23.4 | 21.9..23.4 | 18.8 | 18.8..23.4 | -20.0% | within spread | 28.1 | 21.9 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 22.6 | 22.5..22.8 | 19.3 | 18.8..40.3 | -14.3% | within spread | 25.1 | 21.3 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 21.9 | 21.9..54.7 | 18.8 | 18.8..23.4 | -14.3% | within spread | 63.3 | 58.6 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 42209.6 | 41347.8..43894.8 | 42916.2 | 42322.3..44052.5 | +1.7% | within spread | 44069.4 | 44989.6 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2518.8 | 2479.7..2531.2 | 2504.7 | 2498.4..2560.9 | -0.6% | within spread | 2605.5 | 2857.0 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 125.7 | 123.9..126.7 | 123.5 | 120.3..157.3 | -1.7% | within spread | 217.1 | 239.0 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 117.2 | 114.1..251.6 | 117.2 | 114.1..118.8 | +0.0% | within spread | 168.8 | 214.1 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 34.8 | 31.2..43.6 | 23.7 | 23.0..44.0 | -31.9% | within spread | 48.7 | 27.1 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 325.5 | 308.5..352.1 | 283.2 | 243.9..296.7 | -13.0% | new faster | 347.0 | 299.3 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.2 | 54.8..59.6 | 54.8 | 54.4..56.8 | -0.7% | within spread | 63.5 | 60.9 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 511.0 | 450.5..521.7 | 482.7 | 453.1..514.2 | -5.6% | within spread | 534.9 | 513.5 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2638.0 | 2583.8..2707.4 | 2622.9 | 2585.1..2745.2 | -0.6% | within spread | 3025.9 | 2757.4 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2601.9 | 2557.7..2717.5 | 2611.8 | 2555.2..2619.6 | +0.4% | within spread | 2738.0 | 2705.0 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 43.9 | 41.2..53.3 | 40.3 | 39.9..41.2 | -8.2% | new faster | 69.8 | 42.6 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 436.5 | 380.6..488.1 | 515.8 | 451.6..621.6 | +18.2% | within spread | 457.3 | 556.7 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 800.2 | 772.6..886.1 | 879.4 | 841.2..990.8 | +9.9% | within spread | 1346.9 | 1132.3 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 702.3 | 676.6..806.2 | 839.1 | 767.2..862.5 | +19.5% | within spread | 1125.0 | 1371.9 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.5 | 121.7..167.9 | 80.9 | 79.2..81.0 | -35.0% | new faster | 135.2 | 83.3 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4670.2 | 4537.6..4805.6 | 1660.0 | 1637.0..1722.6 | -64.5% | new faster | 5141.1 | 1904.2 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 300.2 | 290.6..336.5 | 133.0 | 132.1..149.8 | -55.7% | new faster | 316.1 | 138.1 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..7.8 | 1.6 | 1.6..1.6 | +0.0% | within spread | 4.6 | 4.2 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 710251.5 | 691050.5..729512.5 | 449028.2 | 440872.5..453842.5 | -36.8% | new faster | 748235.8 | 457108.5 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2436.2 | 2354.5..2707.5 | 2178.5 | 2125.0..2197.0 | -10.6% | new faster | 2539.5 | 2236.0 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 156.2 | 156.2..512.5 | 218.8 | 156.2..937.5 | +40.0% | within spread | 953.1 | 571.9 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 221.2 | 217.2..224.8 | 192.8 | 191.2..199.2 | -12.8% | new faster | 264.4 | 246.0 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 287.5 | 281.2..925.0 | 387.5 | 275.0..1637.5 | +34.8% | within spread | 2025.0 | 1118.8 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 355.8 | 342.0..366.8 | 322.2 | 310.0..338.8 | -9.4% | new faster | 420.0 | 408.8 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11601.3 | 11335.6..11918.0 | 12761.1 | 12461.0..14901.6 | +10.0% | new SLOWER | 12377.2 | 13571.9 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2439.3 | 2386.0..2483.6 | 2687.9 | 2639.4..3244.4 | +10.2% | new SLOWER | 2489.7 | 2951.5 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 79.1 | 77.0..81.3 | 78.7 | 73.0..128.7 | -0.5% | within spread | 80.7 | 86.4 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 49.0 | 47.5..50.5 | 48.6 | 48.4..49.6 | -0.8% | within spread | 50.0 | 49.8 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 98.7 | 94.1..110.7 | 91.8 | 89.1..109.5 | -6.9% | within spread | 108.5 | 95.1 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 66.4 | 64.0..72.3 | 62.8 | 62.4..64.1 | -5.5% | within spread | 74.7 | 65.0 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4892.3 | 4760.4..4964.0 | 4991.6 | 4895.3..5086.6 | +2.0% | within spread | 4961.1 | 5316.9 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 973912.5 | 950300.0..999675.0 | 1058375.0 | 1030025.0..1101700.0 | +8.7% | new SLOWER | 1045850.0 | 1106300.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 128892.0 | 126298.0..140841.0 | 138696.5 | 136678.0..140581.0 | +7.6% | within spread | 135356.5 | 146956.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 17682.2 | 17500.9..18210.6 | 19030.9 | 18702.5..19403.5 | +7.6% | new SLOWER | 18573.1 | 19794.2 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 4956.7 | 4852.4..5039.2 | 5071.1 | 4929.8..5111.8 | +2.3% | within spread | 5144.5 | 5136.1 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 41622.3 | 41081.8..42149.2 | 43770.9 | 43279.6..44465.2 | +5.2% | new SLOWER | 43117.6 | 45373.4 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12117.6 | 12048.0..12422.4 | 12549.8 | 12408.2..13343.4 | +3.6% | within spread | 12603.7 | 13373.0 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1405.2 | 1373.2..1479.9 | 1451.7 | 1411.8..1523.6 | +3.3% | within spread | 1534.4 | 1523.7 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1925933.3 | 1880566.7..2133033.3 | 1965566.7 | 1925533.3..2072933.3 | +2.1% | within spread | 2106600.0 | 3061833.3 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 133438.0 | 130288.0..139708.0 | 139183.0 | 135008.0..143822.0 | +4.3% | within spread | 137674.0 | 151444.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 316.8 | 310.2..319.9 | 337.7 | 329.6..359.4 | +6.6% | new SLOWER | 355.8 | 366.0 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5539.4 | 5473.1..5610.2 | 5527.9 | 5499.4..5641.9 | -0.2% | within spread | 5704.8 | 5668.4 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1054.4 | 1050.9..1079.8 | 1093.0 | 1077.5..1124.0 | +3.7% | within spread | 1094.9 | 1128.6 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 459.6 | 454.1..485.1 | 482.3 | 475.1..502.1 | +4.9% | within spread | 607.0 | 583.6 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 309.7 | 304.2..314.2 | 362.8 | 353.2..374.1 | +17.2% | new SLOWER | 342.7 | 395.7 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 313.1 | 297.2..650.4 | 362.3 | 345.7..684.0 | +15.7% | within spread | 370.2 | 390.5 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 310.9 | 302.2..314.2 | 362.0 | 354.2..452.1 | +16.4% | new SLOWER | 326.1 | 497.7 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 309.7 | 303.4..379.6 | 360.0 | 352.0..381.7 | +16.2% | within spread | 388.3 | 389.5 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 484.6 | 480.7..493.1 | 486.6 | 478.2..507.2 | +0.4% | within spread | 514.9 | 506.6 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 489.8 | 481.8..585.8 | 495.8 | 472.9..571.4 | +1.2% | within spread | 541.5 | 514.5 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 484.5 | 480.7..492.7 | 485.9 | 481.3..499.2 | +0.3% | within spread | 523.7 | 504.4 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 488.5 | 475.6..573.8 | 489.9 | 485.9..521.5 | +0.3% | within spread | 507.2 | 515.6 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1208550.0 | 1102625.0..1391500.0 | 1190975.0 | 961425.0..1343350.0 | -1.5% | within spread | 1385500.0 | 1581625.0 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 55505.0 | 53367.5..100785.0 | 58503.0 | 50702.5..95138.0 | +5.4% | within spread | 91141.5 | 92878.2 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 43263.0 | 43132.5..45044.5 | 44185.5 | 42939.0..44583.5 | +2.1% | within spread | 57615.8 | 53014.2 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44087.2 | 43172.5..44556.5 | 44013.8 | 42901.5..45360.5 | -0.2% | within spread | 45805.5 | 59431.0 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 43467.2 | 43261.5..44298.0 | 44230.5 | 43248.0..45307.5 | +1.8% | within spread | 46456.5 | 59409.5 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7492.0 | 7410.4..7623.4 | 7673.6 | 7647.9..8062.4 | +2.4% | new SLOWER | 7840.9 | 7862.2 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7453.5 | 7407.9..7592.9 | 7761.8 | 7609.6..7813.7 | +4.1% | new SLOWER | 7829.5 | 7882.9 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7429.1 | 7353.4..7584.9 | 7650.7 | 7565.6..7840.0 | +3.0% | within spread | 7949.6 | 8071.9 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1088690.0 | 1062750.0..1159700.0 | 1117155.0 | 1098130.0..1149720.0 | +2.6% | within spread | 1136770.0 | 1190595.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 93976.0 | 90566.5..101451.0 | 97803.2 | 95009.5..100510.0 | +4.1% | within spread | 98191.2 | 101148.2 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 380.9 | 369.5..440.5 | 398.0 | 376.9..420.4 | +4.5% | within spread | 490.8 | 420.8 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 359.1 | 350.8..368.7 | 376.8 | 372.8..388.4 | +4.9% | new SLOWER | 366.9 | 391.8 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 227365.0 | 217910.0..233855.0 | 226772.5 | 221490.0..267210.0 | -0.3% | within spread | 233505.0 | 238057.5 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27390.2 | 26934.0..32893.0 | 28341.8 | 27619.5..29571.0 | +3.5% | within spread | 34455.0 | 31016.5 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 55.7 | 54.4..57.2 | 55.3 | 54.8..57.5 | -0.7% | within spread | 57.5 | 57.1 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 55.7 | 54.3..70.0 | 56.7 | 55.4..57.2 | +1.8% | within spread | 61.6 | 59.3 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 139.8 | 137.5..149.0 | 165.0 | 158.3..196.5 | +18.1% | new SLOWER | 144.2 | 168.6 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5416.6 | 5329.1..5593.6 | 5489.0 | 5418.1..5533.7 | +1.3% | within spread | 5746.0 | 5689.1 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 916.7 | 910.5..948.4 | 958.8 | 947.2..976.6 | +4.6% | within spread | 953.6 | 998.4 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 329.0 | 326.9..334.8 | 369.2 | 360.4..373.8 | +12.2% | new SLOWER | 342.7 | 377.2 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 351.6 | 348.0..364.7 | 366.7 | 362.3..379.1 | +4.3% | within spread | 361.8 | 388.7 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 349.2 | 338.9..621.2 | 549.4 | 363.7..665.2 | +57.3% | within spread | 413.6 | 994.3 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 346.7 | 339.8..358.7 | 367.8 | 361.0..374.4 | +6.1% | new SLOWER | 426.5 | 385.6 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 503.6 | 493.6..510.2 | 525.3 | 520.2..537.9 | +4.3% | new SLOWER | 540.5 | 544.1 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 139.1 | 135.3..144.4 | 160.0 | 156.8..182.6 | +15.0% | new SLOWER | 142.5 | 171.1 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 135.8 | 134.9..161.6 | 168.5 | 155.8..179.8 | +24.1% | within spread | 150.2 | 182.4 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 138.1 | 134.0..158.3 | 157.1 | 156.0..170.8 | +13.8% | within spread | 144.1 | 169.7 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 138.4 | 135.7..140.0 | 162.5 | 156.1..180.3 | +17.5% | new SLOWER | 142.5 | 175.1 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2459.9 | 2414.1..2472.8 | 2478.5 | 2449.0..2504.2 | +0.8% | within spread | 2487.9 | 2552.8 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1123.6 | 1118.0..1132.5 | 1196.9 | 1191.6..1203.1 | +6.5% | new SLOWER | 1134.2 | 1205.6 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 427.1 | 419.9..672.5 | 437.7 | 415.6..670.2 | +2.5% | within spread | 455.7 | 442.3 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16809.8 | 11201.5..28294.0 | 15857.8 | 10842.5..26333.5 | -5.7% | within spread | 18335.5 | 17547.0 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1762.1 | 1692.8..1857.8 | 1711.7 | 1689.8..1731.2 | -2.9% | within spread | 2097.9 | 2896.1 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 584.3 | 564.2..854.5 | 694.8 | 548.9..849.1 | +18.9% | within spread | 679.9 | 973.3 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 33.5 | 33.0..118.5 | 33.0 | 31.6..118.1 | -1.3% | within spread | 37.1 | 44.2 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 589.1 | 546.6..873.4 | 598.6 | 535.7..851.8 | +1.6% | within spread | 669.9 | 700.7 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 88.4 | 45.0..153.4 | 127.5 | 47.0..183.9 | +44.2% | within spread | 119.2 | 154.6 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 35.1 | 31.1..119.8 | 96.8 | 32.1..136.1 | +175.7% | within spread | 55.4 | 122.2 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 94.6 | 92.5..142.7 | 94.5 | 90.3..139.6 | -0.1% | within spread | 105.2 | 98.4 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 162.6 | 160.8..165.8 | 161.5 | 160.0..166.7 | -0.7% | within spread | 177.0 | 219.6 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 98.1 | 97.4..127.2 | 96.0 | 95.1..119.8 | -2.1% | within spread | 104.0 | 99.2 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 93.9 | 91.4..122.2 | 93.1 | 90.6..127.1 | -0.8% | within spread | 96.7 | 95.4 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 114.5 | 106.2..119.3 | 109.9 | 102.1..114.3 | -4.0% | within spread | 118.3 | 114.4 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 53.3 | 49.4..55.2 | 51.4 | 46.0..54.6 | -3.7% | within spread | 55.5 | 54.0 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 50.9 | 49.6..68.2 | 48.2 | 47.0..65.8 | -5.3% | within spread | 51.4 | 52.2 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 975.5 | 957.6..1014.8 | 960.3 | 954.2..994.1 | -1.6% | within spread | 1016.2 | 1008.3 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 413.8 | 400.9..448.6 | 406.0 | 385.4..441.4 | -1.9% | within spread | 427.8 | 421.4 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 402.3 | 386.8..738.5 | 397.4 | 379.9..697.8 | -1.2% | within spread | 427.4 | 435.1 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 894750.0 | 863900.0..977900.0 | 868550.0 | 842000.0..1024400.0 | -2.9% | within spread | 970150.0 | 959600.0 | 0.0 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 116750.0 | 92600.0..123300.0 | 113450.0 | 91900.0..164600.0 | -2.8% | within spread | 128950.0 | 128350.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 108350.0 | 106500.0..117000.0 | 108800.0 | 105600.0..146200.0 | +0.4% | within spread | 125150.0 | 144200.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 64350.0 | 62800.0..64800.0 | 64450.0 | 63500.0..66100.0 | +0.2% | within spread | 68200.0 | 69400.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38200200.0 | 37802500.0..38471300.0 | 39537200.0 | 38657400.0..40234900.0 | +3.5% | new SLOWER | 38571650.0 | 40316550.0 | 37946428.6 | 40178571.4 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2764500.0 | 2721300.0..2819900.0 | 2886900.0 | 2765500.0..3001300.0 | +4.4% | within spread | 2930000.0 | 2961050.0 | 2083333.3 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 36244000.0 | 35643900.0..37390100.0 | 37458950.0 | 37313500.0..40039700.0 | +3.4% | within spread | 37403350.0 | 38689350.0 | 35714285.7 | 37946428.6 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2557850.0 | 2546300.0..2621400.0 | 2660800.0 | 2639500.0..2693500.0 | +4.0% | new SLOWER | 2679100.0 | 2708200.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 636.3 | 593.0..644.0 | 704.7 | 643.0..991.6 | +10.8% | within spread | 639.9 | 820.2 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5044.7 | 4945.1..5323.1 | 5771.4 | 5588.4..6773.8 | +14.4% | new SLOWER | 5257.4 | 5910.3 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1542.3 | 1444.8..1566.5 | 1741.0 | 1581.3..1994.5 | +12.9% | new SLOWER | 1552.3 | 1754.8 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1157.9 | 1134.5..1250.3 | 1357.8 | 1231.5..1635.0 | +17.3% | within spread | 1238.1 | 1422.8 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 595.9 | 589.5..608.6 | 664.5 | 643.1..913.7 | +11.5% | new SLOWER | 603.5 | 684.9 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 4986.9 | 4884.6..5115.6 | 5630.9 | 5435.1..6827.8 | +12.9% | new SLOWER | 5181.9 | 6723.1 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1472.5 | 1426.4..1556.1 | 1678.0 | 1583.8..2018.2 | +14.0% | new SLOWER | 1555.0 | 1697.8 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1149.2 | 1114.8..1251.1 | 1336.3 | 1247.7..1584.7 | +16.3% | within spread | 1236.7 | 1367.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1125.2 | 1107.0..1174.0 | 1340.5 | 1099.5..1804.0 | +19.1% | within spread | 1145.2 | 1367.8 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11223.0 | 11096.0..11742.5 | 12198.2 | 11727.0..14403.0 | +8.7% | within spread | 11329.2 | 12345.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3064.2 | 3002.0..3674.0 | 3645.2 | 3478.0..4230.0 | +19.0% | within spread | 3093.8 | 3725.8 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4511.0 | 4194.0..4633.0 | 4873.5 | 4362.0..9563.5 | +8.0% | within spread | 4565.0 | 5034.2 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1136.5 | 1096.2..1160.8 | 1236.2 | 1126.2..1667.0 | +8.8% | within spread | 1152.0 | 1258.7 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11054.1 | 10807.0..11184.4 | 11904.6 | 11494.1..12916.6 | +7.7% | new SLOWER | 11279.2 | 12125.9 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3030.7 | 2968.6..3656.6 | 3617.1 | 3473.8..3879.6 | +19.3% | within spread | 3074.4 | 3649.7 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3756.1 | 3679.5..4041.3 | 4165.8 | 3874.4..4607.4 | +10.9% | within spread | 3866.8 | 4231.6 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4506700.0 | 4344600.0..4925400.0 | 4581900.0 | 4430700.0..5565100.0 | +1.7% | within spread | 4993950.0 | 5370900.0 | 2232142.9 | 0.0 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2149700.0 | 2033400.0..2356300.0 | 2123050.0 | 1994500.0..2258900.0 | -1.2% | within spread | 2928650.0 | 2787850.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4436300.0 | 4321300.0..5155800.0 | 4579350.0 | 4391900.0..5046500.0 | +3.2% | within spread | 4981900.0 | 5011600.0 | 2232142.9 | 0.0 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2084150.0 | 2020800.0..2181800.0 | 2035600.0 | 2006800.0..2280400.0 | -2.3% | within spread | 2456650.0 | 2300900.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 31628650.0 | 31444200.0..32411600.0 | 31781900.0 | 31316200.0..33532800.0 | +0.5% | within spread | 32584150.0 | 32799750.0 | 31250000.0 | 31250000.0 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4643750.0 | 4253200.0..5635800.0 | 4551750.0 | 4244700.0..5233400.0 | -2.0% | within spread | 9532750.0 | 9454600.0 | 3125000.0 | 3645833.3 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 16954000.0 | 16569800.0..17204900.0 | 17101350.0 | 16747500.0..17534000.0 | +0.9% | within spread | 17721200.0 | 17723800.0 | 15625000.0 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3384450.0 | 3346700.0..3724000.0 | 3406100.0 | 3248500.0..4134100.0 | +0.6% | within spread | 7063650.0 | 5393500.0 | 2604166.7 | 3125000.0 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3560.1 | 3487.4..10107.3 | 3569.7 | 3490.3..5054.2 | +0.3% | within spread | 3713.7 | 3710.5 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 328.5 | 316.1..333.5 | 322.8 | 321.5..332.4 | -1.7% | within spread | 339.9 | 327.1 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 324.9 | 311.3..326.3 | 317.7 | 316.9..328.0 | -2.2% | within spread | 326.4 | 329.1 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3603.6 | 3520.2..8591.4 | 3585.7 | 3476.1..3762.4 | -0.5% | within spread | 3789.4 | 3818.5 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 324.7 | 316.4..334.6 | 323.8 | 314.9..331.9 | -0.3% | within spread | 332.9 | 334.1 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 318.3 | 311.2..326.9 | 321.0 | 316.4..325.1 | +0.9% | within spread | 328.8 | 322.1 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3648.9 | 3256.9..4011.9 | 3801.0 | 3286.9..4061.3 | +4.2% | within spread | 7338.1 | 4734.1 | 173.3 | 173.3 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 234.6 | 232.3..240.3 | 235.6 | 230.6..239.6 | +0.4% | within spread | 403.2 | 408.8 | 500.0 | 500.0 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 129.7 | 128.3..130.1 | 130.3 | 126.3..136.7 | +0.5% | within spread | 232.4 | 235.8 | 312.5 | 281.2 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 126.0 | 123.6..127.2 | 127.5 | 125.4..131.0 | +1.2% | within spread | 192.1 | 212.7 | 281.2 | 312.5 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22582.8 | 17303.9..24134.8 | 21724.3 | 17927.7..24407.7 | -3.8% | within spread | 22582.8 | 21724.3 | 171.1 | 176.6 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 37500.8 | 34803.7..38349.6 | 37360.1 | 35168.5..37970.1 | -0.4% | within spread | 37500.8 | 37360.1 | 96.1 | 93.8 |
