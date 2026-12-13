Sides: {"tc_old": "204b03e", "tc_new": "cb24916", "mc_old": "02f16d2", "mc_new": "31ed308", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8095630.0 | 7959445.0..8222105.0 | 8098452.5 | 7863915.0..8169425.0 | +0.0% | within spread | 8683540.0 | 8564050.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 458.6 | 444.4..488.3 | 414.5 | 411.4..467.4 | -9.6% | within spread | 718.2 | 600.0 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 3905.6 | 3771.7..4134.1 | 3826.9 | 3429.3..4407.7 | -2.0% | within spread | 4250.1 | 4102.3 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 214.6 | 209.1..217.8 | 214.5 | 210.1..237.0 | -0.1% | within spread | 235.8 | 228.1 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 769.2 | 762.7..778.1 | 771.9 | 769.0..784.4 | +0.3% | within spread | 809.5 | 808.1 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 23.5 | 23.1..25.3 | 19.6 | 19.5..19.7 | -16.4% | new faster | 55.2 | 33.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 23.4 | 21.9..23.4 | 18.8 | 18.8..20.3 | -20.0% | new faster | 28.1 | 22.7 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 22.6 | 22.5..36.8 | 19.3 | 19.2..46.1 | -14.3% | within spread | 25.0 | 21.7 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 21.9 | 21.9..43.8 | 18.8 | 18.8..20.3 | -14.3% | new faster | 62.5 | 60.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 43520.7 | 41999.4..45214.6 | 45068.1 | 43750.9..47227.7 | +3.6% | within spread | 50256.7 | 51158.6 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2524.2 | 2512.5..2539.1 | 2810.9 | 2617.2..2954.7 | +11.4% | new SLOWER | 2770.3 | 2861.7 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 125.3 | 123.5..167.1 | 124.7 | 123.8..408.8 | -0.5% | within spread | 269.7 | 280.0 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 117.2 | 117.2..167.2 | 118.8 | 117.2..118.8 | +1.3% | within spread | 171.9 | 223.4 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 33.2 | 32.2..36.3 | 24.0 | 23.4..34.6 | -27.8% | within spread | 63.0 | 52.9 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 309.9 | 287.5..328.6 | 298.8 | 249.9..311.3 | -3.6% | within spread | 342.4 | 316.2 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.3 | 54.5..56.2 | 55.4 | 54.8..57.3 | +0.2% | within spread | 102.1 | 101.5 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 472.8 | 437.5..542.8 | 505.8 | 451.0..528.5 | +7.0% | within spread | 507.1 | 533.3 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2671.4 | 2659.5..2816.1 | 2718.2 | 2696.9..2738.9 | +1.8% | within spread | 3034.6 | 2977.8 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2618.6 | 2601.2..2680.6 | 2640.0 | 2626.7..2678.1 | +0.8% | within spread | 2836.0 | 2822.5 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 42.8 | 42.3..44.7 | 40.5 | 40.0..51.1 | -5.5% | within spread | 83.2 | 76.8 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 445.7 | 378.9..484.5 | 513.1 | 472.4..621.2 | +15.1% | within spread | 475.2 | 583.5 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 859.0 | 822.3..915.8 | 917.5 | 877.5..932.6 | +6.8% | within spread | 1165.0 | 1150.0 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 704.7 | 701.6..800.0 | 820.3 | 737.5..912.5 | +16.4% | within spread | 992.2 | 1107.0 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.8 | 124.5..125.2 | 80.8 | 80.6..81.9 | -35.2% | new faster | 145.1 | 84.9 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4776.7 | 4663.1..5291.9 | 1745.6 | 1688.5..1824.1 | -63.5% | new faster | 4986.4 | 1945.4 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 300.4 | 297.2..305.1 | 132.9 | 132.4..138.2 | -55.7% | new faster | 320.0 | 155.2 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 1.6 | 1.6..1.6 | +0.0% | within spread | 4.7 | 4.8 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 727535.5 | 704119.5..798233.5 | 456582.0 | 454397.5..458841.5 | -37.2% | new faster | 746658.8 | 463836.8 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2461.0 | 2363.0..2570.0 | 2147.8 | 2140.5..2229.5 | -12.7% | new faster | 2633.0 | 2404.8 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 159.4 | 156.2..175.0 | 175.0 | 162.5..181.2 | +9.8% | within spread | 384.4 | 406.2 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 225.6 | 220.0..228.0 | 196.8 | 196.0..200.4 | -12.8% | new faster | 291.6 | 224.0 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 293.8 | 287.5..325.0 | 315.6 | 287.5..343.8 | +7.4% | within spread | 884.4 | 815.6 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 358.0 | 351.2..365.2 | 332.0 | 318.8..353.2 | -7.3% | within spread | 457.4 | 459.6 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11648.4 | 11633.4..11793.6 | 11573.4 | 11517.2..11699.4 | -0.6% | within spread | 11758.9 | 11758.7 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2448.4 | 2444.5..2456.6 | 2488.1 | 2484.1..2497.2 | +1.6% | new SLOWER | 2480.7 | 2511.0 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 80.5 | 79.9..81.4 | 77.5 | 75.7..78.8 | -3.7% | new faster | 81.5 | 78.8 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 50.0 | 49.6..56.4 | 49.0 | 48.7..49.5 | -2.0% | new faster | 50.7 | 50.0 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 99.3 | 96.3..109.0 | 97.0 | 94.0..107.0 | -2.3% | within spread | 100.6 | 99.1 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 67.2 | 66.5..67.4 | 67.4 | 67.0..67.8 | +0.2% | within spread | 68.3 | 68.4 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4932.5 | 4901.7..4976.4 | 4757.5 | 4725.8..4787.4 | -3.5% | new faster | 4982.9 | 4814.2 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 983987.5 | 977225.0..989575.0 | 973800.0 | 967425.0..987525.0 | -1.0% | within spread | 990287.5 | 997537.5 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 131065.0 | 130338.0..132723.0 | 129404.0 | 128617.0..130982.0 | -1.3% | within spread | 134998.0 | 132403.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 18055.8 | 18001.4..18107.9 | 17747.3 | 17625.1..17856.9 | -1.7% | new faster | 18413.3 | 18092.9 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5051.1 | 5034.4..5759.8 | 4841.8 | 4823.4..4874.0 | -4.1% | new faster | 5134.3 | 4934.4 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 42228.0 | 42042.2..42792.2 | 41683.3 | 41555.4..41998.6 | -1.3% | new faster | 43042.9 | 42550.5 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12399.9 | 12309.2..14071.0 | 12091.2 | 12035.4..12188.6 | -2.5% | new faster | 12929.6 | 12439.2 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1420.3 | 1404.7..1659.7 | 1469.3 | 1461.0..1499.0 | +3.4% | within spread | 1450.4 | 1523.6 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1932700.0 | 1925533.3..1965400.0 | 1929750.0 | 1924300.0..1945933.3 | -0.2% | within spread | 1993483.3 | 1978516.7 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 133866.0 | 133192.0..135536.0 | 133160.0 | 132774.0..133962.0 | -0.5% | within spread | 137639.0 | 135128.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 318.6 | 316.7..331.0 | 320.4 | 318.8..324.6 | +0.6% | within spread | 327.7 | 326.9 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5612.4 | 5601.8..5698.1 | 5638.6 | 5600.7..5866.9 | +0.5% | within spread | 5687.7 | 5879.4 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1076.2 | 1070.3..1114.9 | 1082.7 | 1077.4..1092.5 | +0.6% | within spread | 1111.6 | 1090.5 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 467.1 | 463.5..480.4 | 470.3 | 468.3..480.9 | +0.7% | within spread | 481.9 | 474.7 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 312.7 | 312.2..315.6 | 314.1 | 311.6..322.9 | +0.4% | within spread | 321.2 | 325.5 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 313.9 | 311.3..598.3 | 315.4 | 310.9..646.6 | +0.5% | within spread | 329.5 | 326.0 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 314.9 | 311.9..320.8 | 315.7 | 311.5..318.1 | +0.3% | within spread | 323.9 | 323.7 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 314.3 | 311.6..319.0 | 314.4 | 311.4..316.6 | +0.1% | within spread | 329.3 | 318.1 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 493.9 | 490.4..500.0 | 472.0 | 468.7..482.8 | -4.4% | new faster | 556.1 | 480.1 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 492.2 | 489.2..585.8 | 470.9 | 466.6..563.3 | -4.3% | within spread | 501.4 | 480.4 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 495.0 | 490.4..496.2 | 473.7 | 467.9..479.1 | -4.3% | new faster | 534.8 | 491.9 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 496.6 | 490.8..503.5 | 472.4 | 468.0..479.1 | -4.9% | new faster | 513.9 | 488.0 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1212362.5 | 1074750.0..1368625.0 | 1129912.5 | 930450.0..1319325.0 | -6.8% | within spread | 1537662.5 | 1310025.0 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 55390.2 | 54465.0..94190.5 | 54070.0 | 46762.5..58214.5 | -2.4% | within spread | 92375.5 | 80959.0 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 44269.5 | 44159.5..45850.0 | 44229.8 | 44141.0..45150.5 | -0.1% | within spread | 44753.5 | 44902.0 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44316.8 | 44215.5..44635.5 | 44266.8 | 44130.0..44751.5 | -0.1% | within spread | 45634.0 | 45140.2 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 44425.2 | 44216.5..45390.5 | 44232.5 | 44037.5..44427.0 | -0.4% | within spread | 45755.0 | 44790.8 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7605.0 | 7577.4..7675.0 | 7597.6 | 7585.6..7702.6 | -0.1% | within spread | 7797.1 | 7706.3 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7585.2 | 7578.2..7696.6 | 7595.2 | 7583.1..7713.1 | +0.1% | within spread | 7651.0 | 7717.4 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7617.3 | 7574.4..7679.5 | 7591.2 | 7582.3..7773.5 | -0.3% | within spread | 7751.6 | 7967.9 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1092600.0 | 1087990.0..1119350.0 | 1089170.0 | 1087550.0..1120350.0 | -0.3% | within spread | 1107505.0 | 1121945.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 94187.8 | 93782.0..94582.0 | 93005.0 | 92758.5..94415.5 | -1.3% | within spread | 95641.2 | 94203.0 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 382.0 | 379.4..398.1 | 368.9 | 358.8..372.7 | -3.4% | new faster | 398.9 | 375.4 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 365.2 | 360.3..382.0 | 364.9 | 363.3..369.6 | -0.1% | within spread | 369.8 | 375.2 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 227780.0 | 225465.0..231360.0 | 219207.5 | 216100.0..221405.0 | -3.8% | new faster | 231787.5 | 223957.5 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27595.8 | 27439.0..28175.5 | 27593.5 | 27106.0..28303.0 | -0.0% | within spread | 28131.2 | 28903.0 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 55.9 | 55.8..56.3 | 54.7 | 54.4..54.8 | -2.2% | new faster | 56.3 | 56.1 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 56.2 | 56.1..56.3 | 55.1 | 54.9..55.6 | -2.1% | new faster | 56.9 | 55.6 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 142.1 | 140.9..142.7 | 137.7 | 136.9..138.2 | -3.1% | new faster | 145.3 | 140.6 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5488.4 | 5475.1..5662.1 | 5482.6 | 5467.1..5568.2 | -0.1% | within spread | 5565.6 | 5545.5 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 935.7 | 932.9..947.8 | 939.9 | 936.8..941.5 | +0.4% | within spread | 947.4 | 945.1 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 335.2 | 334.1..339.5 | 336.0 | 335.1..337.1 | +0.2% | within spread | 339.9 | 339.2 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 357.6 | 355.7..364.0 | 356.5 | 354.2..360.5 | -0.3% | within spread | 372.9 | 359.7 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 348.0 | 345.5..623.2 | 352.4 | 347.9..636.5 | +1.3% | within spread | 354.4 | 362.8 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 350.6 | 348.6..354.5 | 354.3 | 352.1..358.8 | +1.0% | within spread | 354.4 | 367.8 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 505.4 | 502.9..521.8 | 510.1 | 507.3..514.3 | +0.9% | within spread | 511.2 | 538.2 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 140.7 | 139.2..158.7 | 136.9 | 135.2..137.8 | -2.7% | new faster | 142.4 | 138.2 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 139.8 | 138.7..169.4 | 137.2 | 135.1..137.7 | -1.9% | new faster | 142.1 | 138.6 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 139.2 | 138.9..143.5 | 137.4 | 135.3..137.8 | -1.3% | new faster | 141.1 | 138.4 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 140.6 | 139.0..142.2 | 136.6 | 135.2..142.8 | -2.9% | within spread | 145.2 | 138.5 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2471.7 | 2464.1..2512.8 | 2369.7 | 2343.4..2396.9 | -4.1% | new faster | 2542.1 | 2446.2 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1125.3 | 1121.4..1156.5 | 1099.1 | 1094.3..1107.2 | -2.3% | new faster | 1141.5 | 1118.4 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 438.3 | 436.4..491.6 | 439.4 | 437.6..576.1 | +0.3% | within spread | 442.0 | 453.0 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16198.8 | 11512.0..28764.0 | 17223.8 | 14933.5..28556.0 | +6.3% | within spread | 17847.8 | 19576.2 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1769.5 | 1754.8..1781.5 | 1758.6 | 1749.8..1770.5 | -0.6% | within spread | 1788.0 | 1783.2 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 581.4 | 579.1..589.3 | 583.4 | 578.6..810.6 | +0.3% | within spread | 590.8 | 600.5 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 33.2 | 32.5..119.7 | 34.5 | 32.4..90.7 | +4.1% | within spread | 33.2 | 36.2 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 637.0 | 585.5..806.8 | 606.0 | 588.5..837.1 | -4.9% | within spread | 692.0 | 650.5 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 48.0 | 47.1..133.7 | 47.8 | 47.1..78.3 | -0.6% | within spread | 49.4 | 49.6 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 33.4 | 32.6..34.2 | 36.8 | 32.8..104.8 | +10.1% | within spread | 34.0 | 41.0 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.9 | 96.6..149.6 | 94.5 | 94.0..95.3 | -2.4% | new faster | 97.8 | 95.7 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 165.9 | 165.6..209.4 | 163.2 | 162.6..164.9 | -1.6% | new faster | 175.1 | 168.0 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 99.8 | 99.7..100.3 | 97.6 | 97.5..97.8 | -2.2% | new faster | 105.7 | 99.3 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.9 | 95.6..134.0 | 93.1 | 92.9..93.5 | -2.9% | new faster | 97.5 | 93.8 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 113.4 | 107.3..119.5 | 112.6 | 104.8..117.4 | -0.8% | within spread | 120.5 | 115.8 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 55.0 | 50.4..55.9 | 49.6 | 48.2..54.4 | -9.9% | within spread | 56.4 | 51.0 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 50.8 | 50.6..68.2 | 48.9 | 47.9..67.5 | -3.8% | within spread | 51.1 | 50.4 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 985.1 | 981.0..992.0 | 982.5 | 972.4..999.1 | -0.3% | within spread | 1024.7 | 1029.2 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 418.7 | 415.3..443.2 | 408.7 | 398.9..426.1 | -2.4% | within spread | 422.7 | 416.8 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 408.4 | 404.2..741.1 | 396.1 | 388.0..699.4 | -3.0% | within spread | 416.1 | 406.7 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 929300.0 | 853700.0..1024000.0 | 918050.0 | 873900.0..1179600.0 | -1.2% | within spread | 1086450.0 | 1083550.0 | 0.0 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 119000.0 | 115900.0..122700.0 | 96350.0 | 94500.0..122600.0 | -19.0% | within spread | 135550.0 | 130950.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 109100.0 | 107100.0..116700.0 | 112750.0 | 107100.0..137300.0 | +3.3% | within spread | 135500.0 | 148900.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 64400.0 | 63600.0..65500.0 | 64900.0 | 63700.0..91200.0 | +0.8% | within spread | 70750.0 | 74600.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38261350.0 | 37932100.0..42606900.0 | 37640550.0 | 37063200.0..42117700.0 | -1.6% | within spread | 38905550.0 | 37986500.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2762450.0 | 2725000.0..3017900.0 | 2699550.0 | 2646100.0..3544200.0 | -2.3% | within spread | 2866300.0 | 2780250.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 37040850.0 | 36671000.0..40643800.0 | 36417050.0 | 35959300.0..39650600.0 | -1.7% | within spread | 37691850.0 | 37013400.0 | 37946428.6 | 35714285.7 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2571250.0 | 2547200.0..2587900.0 | 2515450.0 | 2499500.0..3300800.0 | -2.2% | within spread | 2613400.0 | 2589000.0 | 2604166.7 | 3125000.0 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 603.4 | 594.4..722.7 | 643.3 | 605.2..802.2 | +6.6% | within spread | 638.1 | 686.8 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5055.9 | 5005.7..5131.9 | 5138.9 | 5088.6..6224.9 | +1.6% | within spread | 5103.9 | 5296.5 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1457.1 | 1445.8..1817.7 | 1474.2 | 1456.9..1858.5 | +1.2% | within spread | 1488.8 | 1565.6 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1157.4 | 1151.1..1203.0 | 1203.3 | 1167.8..1524.3 | +4.0% | within spread | 1207.4 | 1256.4 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 595.6 | 591.6..600.5 | 602.0 | 598.9..804.0 | +1.1% | within spread | 603.4 | 607.5 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5068.8 | 4999.4..6021.4 | 5113.0 | 5050.9..5193.1 | +0.9% | within spread | 5164.1 | 5243.6 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1451.1 | 1434.9..1552.5 | 1462.9 | 1454.6..1803.2 | +0.8% | within spread | 1519.1 | 1554.9 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1162.0 | 1154.0..1259.5 | 1171.4 | 1165.7..1268.5 | +0.8% | within spread | 1253.8 | 1264.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1151.0 | 1117.0..1462.5 | 1118.0 | 1109.0..1438.0 | -2.9% | within spread | 1165.2 | 1222.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11222.2 | 10857.0..13498.0 | 11934.8 | 11209.0..15143.0 | +6.3% | within spread | 11296.5 | 12148.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3059.8 | 2971.0..3806.0 | 3494.0 | 3155.5..4404.0 | +14.2% | within spread | 3085.5 | 3540.0 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4513.8 | 4211.5..4740.5 | 4574.2 | 4358.0..4967.0 | +1.3% | within spread | 4563.8 | 4750.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1127.5 | 1101.6..1154.8 | 1110.1 | 1089.2..1387.9 | -1.5% | within spread | 1159.1 | 1116.7 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11219.2 | 10828.1..13947.9 | 11786.2 | 11166.1..14825.2 | +5.1% | within spread | 11406.4 | 11908.9 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3023.5 | 2974.8..3565.9 | 3384.2 | 3141.4..4109.4 | +11.9% | within spread | 3090.9 | 3402.3 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3775.7 | 3758.8..3944.5 | 3896.5 | 3831.8..4160.1 | +3.2% | within spread | 3857.3 | 4039.4 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4788150.0 | 4485700.0..5006500.0 | 4761700.0 | 4448500.0..5334200.0 | -0.6% | within spread | 5473700.0 | 5407800.0 | 2232142.9 | 0.0 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2132550.0 | 2073900.0..2839600.0 | 2140150.0 | 2021100.0..2661800.0 | +0.4% | within spread | 2562250.0 | 2607000.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4690000.0 | 4448900.0..6114500.0 | 4715600.0 | 4437800.0..6073900.0 | +0.5% | within spread | 5390950.0 | 5371550.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2084850.0 | 2043900.0..2191000.0 | 2122850.0 | 2030300.0..2395500.0 | +1.8% | within spread | 2385100.0 | 2490200.0 | 1041666.7 | 520833.3 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 31957800.0 | 31520100.0..33025600.0 | 31295450.0 | 31028000.0..33145600.0 | -2.1% | within spread | 33477900.0 | 32051050.0 | 30133928.6 | 26785714.3 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4377150.0 | 4233600.0..5420700.0 | 4281950.0 | 4189000.0..4667100.0 | -2.2% | within spread | 9248750.0 | 6450450.0 | 3645833.3 | 2083333.3 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17270300.0 | 17055000.0..17824200.0 | 16876700.0 | 16747500.0..17440400.0 | -2.3% | within spread | 18357650.0 | 18311100.0 | 15625000.0 | 14508928.6 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3393200.0 | 3216600.0..3777000.0 | 3322800.0 | 3162800.0..3526200.0 | -2.1% | within spread | 4773000.0 | 4692300.0 | 3125000.0 | 2083333.3 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 4055.2 | 3833.6..4396.1 | 3865.8 | 3724.4..4140.5 | -4.7% | within spread | 4680.0 | 4431.4 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 332.9 | 330.9..338.4 | 333.2 | 330.1..348.9 | +0.1% | within spread | 336.0 | 333.8 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 325.4 | 324.9..327.1 | 326.9 | 324.6..337.2 | +0.5% | within spread | 326.7 | 332.9 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3831.8 | 3734.8..4445.4 | 3941.4 | 3729.8..4357.6 | +2.9% | within spread | 4555.3 | 4639.6 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 331.9 | 330.7..337.6 | 331.2 | 328.3..338.4 | -0.2% | within spread | 333.6 | 331.6 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 325.4 | 324.9..327.5 | 326.0 | 324.3..334.0 | +0.2% | within spread | 327.5 | 327.4 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3870.8 | 3560.6..4154.3 | 3743.4 | 3512.2..4058.9 | -3.3% | within spread | 5112.9 | 4791.1 | 181.1 | 167.4 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 237.9 | 236.9..240.6 | 238.9 | 234.8..259.4 | +0.4% | within spread | 446.6 | 430.5 | 562.5 | 531.2 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 130.2 | 126.2..131.6 | 129.1 | 125.3..132.7 | -0.9% | within spread | 237.4 | 238.8 | 312.5 | 312.5 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 126.4 | 124.9..128.1 | 125.4 | 124.8..127.9 | -0.8% | within spread | 215.8 | 215.4 | 281.2 | 281.2 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22535.0 | 18340.9..23676.8 | 22671.8 | 21459.8..24237.3 | +0.6% | within spread | 22535.0 | 22671.8 | 171.9 | 169.5 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 36256.5 | 33380.0..37339.1 | 34582.5 | 33693.7..36823.6 | -4.6% | within spread | 36256.5 | 34582.5 | 92.2 | 93.8 |
