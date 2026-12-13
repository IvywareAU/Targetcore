Sides: {"tc_old": "28b891a", "tc_new": "76d6149", "mc_old": "31ed308", "mc_new": "31ed308", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 7278220.0 | 7031965.0..8235575.0 | 7287090.0 | 7162245.0..8173165.0 | +0.1% | within spread | 8042707.5 | 8105010.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 412.0 | 393.6..500.2 | 410.8 | 393.0..503.9 | -0.3% | within spread | 610.4 | 612.9 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 3399.2 | 3350.2..3479.0 | 3413.3 | 3366.9..3518.4 | +0.4% | within spread | 3630.4 | 3728.4 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 213.3 | 206.3..267.4 | 206.7 | 203.8..252.2 | -3.1% | within spread | 249.4 | 266.4 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 769.8 | 760.0..780.4 | 772.5 | 761.9..780.2 | +0.4% | within spread | 800.9 | 820.0 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 19.0 | 18.5..20.2 | 19.2 | 18.7..23.2 | +1.0% | within spread | 30.2 | 26.7 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 18.8 | 18.8..20.3 | 18.8 | 18.8..40.6 | +0.0% | within spread | 21.9 | 21.9 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 19.2 | 18.8..37.2 | 19.1 | 18.7..39.7 | -0.8% | within spread | 21.0 | 23.2 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 18.8 | 18.8..42.2 | 18.8 | 18.8..23.4 | +0.0% | within spread | 58.6 | 21.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 43377.0 | 42668.7..44530.9 | 41932.7 | 41481.2..44594.9 | -3.3% | within spread | 45318.5 | 45197.3 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2593.8 | 2556.2..2753.1 | 2553.1 | 2520.3..3465.6 | -1.6% | within spread | 2914.1 | 3051.6 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 124.3 | 121.0..159.5 | 114.8 | 114.0..165.2 | -7.6% | within spread | 240.0 | 204.8 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 118.0 | 114.1..167.2 | 106.2 | 106.2..112.5 | -9.9% | new faster | 213.3 | 195.3 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 23.6 | 22.7..35.7 | 23.8 | 22.9..32.1 | +0.8% | within spread | 28.0 | 31.9 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 283.0 | 255.1..317.6 | 276.5 | 251.8..308.1 | -2.3% | within spread | 299.9 | 291.0 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.3 | 54.0..56.3 | 54.5 | 53.4..57.4 | -1.5% | within spread | 59.9 | 59.7 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 505.7 | 459.2..537.7 | 497.3 | 458.2..538.9 | -1.6% | within spread | 549.0 | 522.2 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2644.8 | 2582.5..2710.6 | 2599.1 | 2552.9..2660.0 | -1.7% | within spread | 2964.2 | 2761.8 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2607.4 | 2568.4..2732.6 | 2570.1 | 2557.4..2625.2 | -1.4% | within spread | 2725.6 | 2684.3 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 40.0 | 39.3..40.6 | 40.3 | 39.9..50.4 | +0.8% | within spread | 43.6 | 62.4 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 403.1 | 370.9..465.6 | 431.9 | 383.7..480.5 | +7.2% | within spread | 442.0 | 465.0 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 828.7 | 806.4..934.3 | 794.7 | 765.4..867.7 | -4.1% | within spread | 1096.9 | 1157.7 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 795.3 | 771.9..960.9 | 711.7 | 696.9..742.2 | -10.5% | new faster | 1224.2 | 1064.8 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 79.3 | 78.5..81.3 | 80.9 | 80.7..82.1 | +2.0% | within spread | 97.8 | 85.6 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 1625.6 | 1581.5..1734.0 | 1654.4 | 1611.9..2666.8 | +1.8% | within spread | 1871.3 | 1895.6 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 142.3 | 136.3..156.3 | 129.1 | 124.6..131.8 | -9.3% | new faster | 157.8 | 152.3 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 1.6 | 1.6..1.6 | +3.1% | within spread | 4.5 | 4.5 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 272637.0 | 268042.0..286781.0 | 451008.0 | 441894.5..471473.5 | +65.4% | new SLOWER | 286902.0 | 460537.8 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 1612.8 | 1545.5..1686.5 | 2140.0 | 2091.5..2186.0 | +32.7% | new SLOWER | 1743.2 | 2267.5 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 262.5 | 162.5..537.5 | 171.9 | 162.5..437.5 | -34.5% | within spread | 612.5 | 637.5 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 189.4 | 187.2..197.2 | 189.4 | 187.6..192.8 | +0.0% | within spread | 257.4 | 252.6 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 468.8 | 281.2..968.8 | 306.2 | 287.5..781.2 | -34.7% | within spread | 1350.0 | 1493.8 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 325.4 | 314.8..340.4 | 330.6 | 322.8..338.0 | +1.6% | within spread | 411.6 | 417.4 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11414.1 | 11116.8..11779.4 | 11332.3 | 11203.6..11642.2 | -0.7% | within spread | 11745.9 | 11603.2 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2461.6 | 2397.3..2511.2 | 2446.3 | 2422.8..2487.2 | -0.6% | within spread | 2514.7 | 2517.6 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 76.8 | 72.5..81.2 | 77.3 | 74.5..78.3 | +0.7% | within spread | 78.8 | 78.8 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 47.7 | 46.6..49.5 | 48.3 | 47.6..50.0 | +1.3% | within spread | 55.0 | 50.0 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 94.3 | 90.5..97.8 | 98.5 | 93.2..123.8 | +4.5% | within spread | 97.8 | 104.3 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 65.6 | 64.4..67.7 | 66.2 | 64.2..68.1 | +0.9% | within spread | 72.9 | 68.2 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4722.7 | 4645.6..4749.7 | 4711.1 | 4576.9..4768.3 | -0.2% | within spread | 4757.0 | 4775.8 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 953062.5 | 940925.0..998750.0 | 950025.0 | 941325.0..1011125.0 | -0.3% | within spread | 1015787.5 | 1049925.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 126132.5 | 125138.0..134368.0 | 126145.0 | 124538.0..135268.0 | +0.0% | within spread | 133234.5 | 133365.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 17325.5 | 17213.4..19126.8 | 17322.8 | 17161.8..18596.0 | -0.0% | within spread | 17929.2 | 18477.1 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 4749.5 | 4635.2..5058.4 | 4726.0 | 4630.8..5062.0 | -0.5% | within spread | 4988.9 | 4854.2 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 40547.1 | 40067.8..41777.4 | 40642.0 | 40046.8..41851.4 | +0.2% | within spread | 41449.0 | 41830.1 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 11854.9 | 11751.0..12546.8 | 11801.3 | 11687.0..12133.6 | -0.5% | within spread | 12093.6 | 12587.8 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1464.8 | 1432.5..1503.7 | 1456.3 | 1415.2..1470.9 | -0.6% | within spread | 1503.6 | 2059.9 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1905850.0 | 1868700.0..1977600.0 | 1882100.0 | 1860466.7..1947866.7 | -1.2% | within spread | 2223483.3 | 2102266.7 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 132067.0 | 128902.0..135766.0 | 129881.0 | 128550.0..133968.0 | -1.7% | within spread | 136047.0 | 134239.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 313.2 | 309.4..320.3 | 317.9 | 310.3..321.9 | +1.5% | within spread | 322.8 | 411.1 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5472.5 | 5420.9..5617.1 | 5510.6 | 5434.1..5633.1 | +0.7% | within spread | 5620.4 | 5683.6 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1053.8 | 1042.2..1079.1 | 1060.9 | 1046.5..1080.0 | +0.7% | within spread | 1093.4 | 1092.8 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 459.5 | 450.5..470.9 | 462.3 | 458.6..470.1 | +0.6% | within spread | 488.8 | 477.8 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 307.3 | 303.1..317.1 | 309.5 | 302.9..320.8 | +0.7% | within spread | 469.4 | 474.7 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 309.3 | 297.4..582.2 | 440.3 | 304.1..655.2 | +42.4% | within spread | 321.7 | 599.1 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 309.5 | 303.8..378.9 | 309.4 | 303.4..315.1 | -0.0% | within spread | 362.6 | 315.2 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 307.0 | 301.0..324.8 | 308.5 | 302.3..333.9 | +0.5% | within spread | 485.6 | 315.6 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 460.1 | 457.0..471.4 | 461.7 | 453.1..479.7 | +0.3% | within spread | 468.5 | 481.3 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 462.7 | 445.4..561.0 | 509.5 | 456.9..559.8 | +10.1% | within spread | 482.1 | 565.9 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 465.0 | 453.4..540.7 | 467.1 | 456.3..472.9 | +0.4% | within spread | 481.9 | 484.3 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 464.4 | 457.2..474.6 | 461.0 | 454.5..525.7 | -0.7% | within spread | 475.6 | 479.8 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1145412.5 | 996475.0..1195725.0 | 1240437.5 | 1074275.0..1361925.0 | +8.3% | within spread | 1345625.0 | 1467200.0 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 53718.2 | 51629.5..78386.0 | 53594.0 | 51254.0..77895.0 | -0.2% | within spread | 81137.5 | 77028.0 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 43723.8 | 42818.0..45257.5 | 43224.5 | 42720.0..44282.5 | -1.1% | within spread | 47175.8 | 47809.8 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 43283.8 | 42932.5..45161.0 | 43144.2 | 42634.5..44265.0 | -0.3% | within spread | 44698.0 | 46363.0 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 43485.2 | 43070.0..59737.0 | 43254.5 | 42763.5..44257.5 | -0.5% | within spread | 59747.0 | 45803.2 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7423.6 | 7396.6..7588.7 | 7455.2 | 7374.7..7799.3 | +0.4% | within spread | 7744.1 | 7913.1 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7571.1 | 7401.6..7647.8 | 7424.4 | 7303.6..7613.1 | -1.9% | within spread | 7940.2 | 7565.1 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7422.8 | 7350.4..7932.6 | 7460.9 | 7316.2..7589.1 | +0.5% | within spread | 7735.0 | 7813.0 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1078035.0 | 1052400.0..1224100.0 | 1061490.0 | 1047500.0..1092030.0 | -1.5% | within spread | 1113495.0 | 1095390.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 91825.2 | 89865.5..96829.0 | 90545.2 | 89847.0..96324.0 | -1.4% | within spread | 93760.2 | 94037.0 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 366.5 | 354.9..373.4 | 361.9 | 355.8..374.0 | -1.2% | within spread | 398.2 | 371.6 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 357.8 | 347.1..376.9 | 360.3 | 350.0..371.6 | +0.7% | within spread | 367.7 | 374.5 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 217140.0 | 209705.0..223335.0 | 215647.5 | 210815.0..223320.0 | -0.7% | within spread | 223300.0 | 219875.0 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27040.8 | 26210.5..30495.5 | 26837.2 | 26339.5..28855.5 | -0.8% | within spread | 44857.2 | 28218.8 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 54.3 | 52.9..55.8 | 53.7 | 52.5..55.6 | -1.1% | within spread | 55.3 | 55.0 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 54.4 | 53.0..102.4 | 54.1 | 53.7..55.1 | -0.5% | within spread | 55.6 | 55.3 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 135.1 | 132.7..137.4 | 135.6 | 133.5..160.6 | +0.4% | within spread | 140.2 | 139.1 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5361.7 | 5272.8..5496.5 | 5371.2 | 5318.0..5483.8 | +0.2% | within spread | 5542.2 | 5497.9 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 918.3 | 908.3..979.1 | 918.5 | 906.1..940.4 | +0.0% | within spread | 946.5 | 935.1 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 328.0 | 327.0..342.3 | 328.3 | 325.0..341.2 | +0.1% | within spread | 339.0 | 335.6 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 348.9 | 342.8..357.5 | 353.5 | 345.6..358.3 | +1.3% | within spread | 357.1 | 363.9 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 486.6 | 339.2..634.6 | 344.4 | 332.2..629.3 | -29.2% | within spread | 655.2 | 357.4 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 348.3 | 343.3..354.7 | 345.5 | 343.2..353.9 | -0.8% | within spread | 353.8 | 401.6 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 497.9 | 494.5..514.5 | 507.4 | 495.3..514.5 | +1.9% | within spread | 632.9 | 552.8 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 134.1 | 131.6..140.6 | 134.9 | 132.2..160.7 | +0.6% | within spread | 144.6 | 140.2 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 134.1 | 129.9..135.6 | 133.3 | 131.2..137.2 | -0.6% | within spread | 143.1 | 136.2 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 133.2 | 131.7..135.5 | 134.8 | 129.2..162.4 | +1.2% | within spread | 136.0 | 136.4 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 133.7 | 131.8..139.5 | 135.5 | 130.7..139.8 | +1.4% | within spread | 140.4 | 138.3 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2358.4 | 2312.8..2374.7 | 2365.2 | 2349.2..2640.8 | +0.3% | within spread | 2439.7 | 2420.0 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1098.0 | 1094.7..1121.8 | 1097.9 | 1092.7..1235.4 | -0.0% | within spread | 1107.9 | 1107.7 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 439.4 | 422.4..689.1 | 436.6 | 418.8..685.0 | -0.6% | within spread | 738.1 | 486.4 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16120.0 | 11187.0..29297.0 | 16519.0 | 11274.0..22307.0 | +2.5% | within spread | 17770.5 | 18217.8 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1748.8 | 1706.0..1766.0 | 1739.7 | 1715.0..1846.2 | -0.5% | within spread | 1783.3 | 1780.7 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 572.8 | 559.5..866.5 | 585.9 | 568.2..819.1 | +2.3% | within spread | 654.5 | 624.8 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 61.9 | 31.0..121.8 | 34.0 | 31.1..160.7 | -45.0% | within spread | 83.9 | 46.4 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 583.4 | 558.3..901.1 | 626.5 | 555.9..857.5 | +7.4% | within spread | 601.1 | 666.3 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 50.7 | 45.5..219.9 | 47.8 | 45.0..171.7 | -5.7% | within spread | 69.1 | 50.7 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 32.5 | 31.1..120.4 | 33.8 | 31.0..135.5 | +4.1% | within spread | 39.1 | 34.8 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 92.8 | 90.6..135.3 | 93.7 | 92.2..127.8 | +0.9% | within spread | 106.2 | 100.6 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 161.4 | 157.9..163.0 | 160.7 | 157.2..203.5 | -0.4% | within spread | 165.4 | 170.2 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 95.7 | 95.1..97.6 | 97.2 | 95.3..97.6 | +1.6% | within spread | 98.0 | 98.5 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 92.1 | 89.0..126.2 | 92.1 | 90.8..125.3 | +0.0% | within spread | 97.1 | 95.6 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 113.2 | 104.2..117.8 | 115.5 | 100.5..117.4 | +2.0% | within spread | 120.9 | 118.6 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 52.2 | 47.1..92.7 | 50.0 | 46.3..55.0 | -4.2% | within spread | 72.6 | 55.8 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 64.8 | 47.7..67.3 | 49.4 | 46.8..66.2 | -23.7% | within spread | 67.8 | 58.8 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 954.6 | 945.0..1031.8 | 965.0 | 942.6..984.0 | +1.1% | within spread | 1038.4 | 997.6 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 429.5 | 388.6..464.3 | 405.8 | 387.9..436.8 | -5.5% | within spread | 480.1 | 427.3 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 698.0 | 378.9..728.2 | 395.2 | 370.8..722.3 | -43.4% | within spread | 1112.2 | 427.6 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 902800.0 | 888600.0..1018900.0 | 897700.0 | 871200.0..1025200.0 | -0.6% | within spread | 962250.0 | 966250.0 | 2232142.9 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 107600.0 | 87500.0..122700.0 | 109650.0 | 98600.0..119900.0 | +1.9% | within spread | 135550.0 | 133850.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 109700.0 | 105600.0..138200.0 | 107600.0 | 106600.0..118700.0 | -1.9% | within spread | 124850.0 | 125600.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 65550.0 | 64400.0..72000.0 | 65550.0 | 64200.0..70100.0 | +0.0% | within spread | 74200.0 | 74350.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 37738200.0 | 36511100.0..39775300.0 | 37410950.0 | 36419000.0..39305200.0 | -0.9% | within spread | 38394650.0 | 37966400.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2692950.0 | 2660400.0..2737200.0 | 2689150.0 | 2595600.0..2900000.0 | -0.1% | within spread | 2784050.0 | 2798600.0 | 3125000.0 | 2604166.7 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 35761650.0 | 34776600.0..36388900.0 | 35746900.0 | 34794400.0..36408200.0 | -0.0% | within spread | 35973000.0 | 36051000.0 | 35714285.7 | 35714285.7 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2499250.0 | 2479500.0..2738500.0 | 2500950.0 | 2481500.0..2708500.0 | +0.1% | within spread | 2538600.0 | 2533800.0 | 2083333.3 | 2083333.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 646.2 | 606.6..656.5 | 643.8 | 617.7..656.6 | -0.4% | within spread | 656.9 | 647.6 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5116.2 | 5012.6..5940.8 | 5129.7 | 4981.9..5401.9 | +0.3% | within spread | 5479.8 | 5327.7 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1523.4 | 1463.8..1874.8 | 1542.8 | 1461.0..1749.2 | +1.3% | within spread | 1544.3 | 1555.0 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1178.1 | 1151.2..1465.8 | 1162.7 | 1140.7..1565.3 | -1.3% | within spread | 1257.1 | 1246.9 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 610.8 | 598.2..779.5 | 614.2 | 602.5..719.6 | +0.6% | within spread | 615.1 | 618.2 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5084.3 | 4912.9..6033.2 | 5094.9 | 4962.1..5841.4 | +0.2% | within spread | 5238.8 | 5572.0 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1561.2 | 1449.0..1746.0 | 1541.1 | 1459.7..1770.2 | -1.3% | within spread | 1570.2 | 1575.3 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1194.5 | 1150.6..1433.8 | 1179.6 | 1127.2..1443.3 | -1.3% | within spread | 1238.5 | 1263.1 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1119.8 | 1076.0..1128.5 | 1112.8 | 1071.0..1116.5 | -0.6% | within spread | 1134.5 | 1135.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11970.2 | 11657.5..12622.0 | 11800.8 | 11088.5..12040.0 | -1.4% | within spread | 12125.0 | 11904.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3361.0 | 3127.0..4332.5 | 3218.0 | 3145.0..3566.5 | -4.3% | within spread | 3369.8 | 3231.0 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4601.5 | 4099.5..5032.5 | 4432.2 | 4142.0..4588.0 | -3.7% | within spread | 4651.5 | 4582.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1114.2 | 1091.6..1328.6 | 1106.6 | 1103.0..1299.4 | -0.7% | within spread | 1121.8 | 1112.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11862.5 | 11394.5..11981.2 | 11533.5 | 11078.9..13129.6 | -2.8% | within spread | 11922.8 | 11781.4 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3296.7 | 3183.1..4383.8 | 3240.7 | 3180.0..3522.8 | -1.7% | within spread | 3322.1 | 3266.5 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3880.4 | 3744.6..4252.0 | 3837.2 | 3723.5..4216.7 | -1.1% | within spread | 3984.1 | 3975.2 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4637200.0 | 4341500.0..5201600.0 | 4668650.0 | 4413100.0..5173700.0 | +0.7% | within spread | 5478900.0 | 5254550.0 | 2232142.9 | 1116071.4 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2115500.0 | 2017500.0..2184700.0 | 2083250.0 | 2021100.0..2601500.0 | -1.5% | within spread | 2646550.0 | 2500950.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4674500.0 | 4437800.0..5060000.0 | 4633100.0 | 4328000.0..5461000.0 | -0.9% | within spread | 4984050.0 | 5685700.0 | 0.0 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2076400.0 | 1980500.0..2150700.0 | 2070500.0 | 2050500.0..2701900.0 | -0.3% | within spread | 2356900.0 | 2308850.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 31564000.0 | 30666700.0..32252400.0 | 31185250.0 | 30706800.0..31703100.0 | -1.2% | within spread | 32421700.0 | 32853600.0 | 29017857.1 | 31250000.0 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4375550.0 | 4314700.0..6670700.0 | 4363650.0 | 4193900.0..4835400.0 | -0.3% | within spread | 9405200.0 | 8348200.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 16790450.0 | 16297600.0..17506300.0 | 17101050.0 | 16568400.0..17533600.0 | +1.8% | within spread | 18440000.0 | 18075750.0 | 14508928.6 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3559550.0 | 3293100.0..4253300.0 | 3551400.0 | 3235900.0..4344400.0 | -0.2% | within spread | 6624000.0 | 7163000.0 | 2604166.7 | 1562500.0 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3531.6 | 3476.2..3652.8 | 3626.1 | 3522.9..3679.2 | +2.7% | within spread | 3677.0 | 3715.8 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 327.5 | 317.3..332.6 | 330.1 | 315.0..346.2 | +0.8% | within spread | 333.9 | 332.9 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 321.1 | 311.6..326.9 | 324.6 | 310.4..339.9 | +1.1% | within spread | 327.7 | 327.9 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3602.3 | 3519.5..3823.5 | 3596.8 | 3513.6..6031.7 | -0.2% | within spread | 3658.2 | 3754.2 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 325.8 | 321.3..345.9 | 328.8 | 314.0..343.5 | +0.9% | within spread | 337.8 | 331.3 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 324.5 | 317.2..350.5 | 324.4 | 311.4..330.8 | -0.0% | within spread | 337.8 | 330.1 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3422.9 | 3267.8..4029.7 | 3379.6 | 3274.2..3805.3 | -1.3% | within spread | 10128.9 | 5007.6 | 175.2 | 169.3 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 231.3 | 227.8..247.0 | 234.1 | 226.5..239.4 | +1.2% | within spread | 411.4 | 434.0 | 531.2 | 515.6 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 127.4 | 123.8..129.7 | 129.4 | 127.0..130.1 | +1.6% | within spread | 232.4 | 231.5 | 281.2 | 265.6 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 125.3 | 122.9..127.0 | 125.2 | 122.8..126.0 | -0.1% | within spread | 178.6 | 176.9 | 265.6 | 250.0 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22182.2 | 17910.4..24375.4 | 21805.6 | 17317.1..25245.4 | -1.7% | within spread | 22182.2 | 21805.6 | 178.1 | 179.7 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 37827.7 | 35347.1..38897.5 | 37586.0 | 35098.5..38913.1 | -0.6% | within spread | 37827.7 | 37586.0 | 91.4 | 93.0 |
