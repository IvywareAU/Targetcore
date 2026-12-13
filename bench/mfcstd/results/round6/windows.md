Sides: {"tc_old": "204b03e", "tc_new": "0dbdf3d", "mc_old": "02f16d2", "mc_new": "31ed308", "unittests": "03afccc"}

- old mfcstd: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old msgcore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old msgstore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- old perf_fanout: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new mfcstd: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new msgcore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new msgstore_bench: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release
- new perf_fanout: host=DESKTOP-S2QLPSJ os=Windows 10.0.26300 cores=12 compiler=MSVC 195237029 config=Release

**Runs that reported a failure (their numbers are not results):** old -, new ['mfcstd_09.log']

| bench | case | param | unit | runs | old p50 | old spread | new p50 | new spread | delta | verdict | old p99 | new p99 | old cpu | new cpu |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 7985410.0 | 7859860.0..8316205.0 | 8037725.0 | 7948120.0..8337720.0 | +0.7% | within spread | 8585362.5 | 8619597.5 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/9 | 466.4 | 447.9..871.6 | 412.8 | 402.9..441.6 | -11.5% | new faster | 752.8 | 663.9 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/9 | 3963.8 | 3695.6..4300.1 | 3433.6 | 3402.2..3499.3 | -13.4% | new faster | 4161.1 | 3872.2 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/9 | 215.6 | 212.0..284.9 | 216.1 | 211.2..220.2 | +0.3% | within spread | 257.6 | 252.8 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/9 | 766.3 | 759.0..777.8 | 772.2 | 769.8..789.8 | +0.8% | within spread | 793.2 | 932.2 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 23.4 | 22.9..24.3 | 19.6 | 19.4..21.3 | -16.5% | new faster | 30.6 | 25.1 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 23.4 | 21.9..45.3 | 18.8 | 18.8..42.2 | -20.0% | within spread | 29.7 | 24.2 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 22.6 | 22.5..36.0 | 19.3 | 19.2..23.3 | -14.3% | within spread | 24.9 | 23.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 21.9 | 21.9..43.8 | 18.8 | 18.8..40.6 | -14.3% | within spread | 68.0 | 60.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 42617.9 | 41833.8..43960.0 | 44522.0 | 43657.6..49548.3 | +4.5% | within spread | 43558.6 | 46909.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2518.8 | 2515.6..3640.6 | 2765.6 | 2612.5..3859.4 | +9.8% | within spread | 2825.8 | 2958.6 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 125.2 | 123.6..167.4 | 124.6 | 124.2..176.9 | -0.5% | within spread | 245.3 | 272.5 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 118.8 | 115.6..170.3 | 118.8 | 115.6..168.8 | +0.0% | within spread | 178.1 | 232.0 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 34.1 | 32.4..37.3 | 23.5 | 23.3..48.4 | -30.9% | within spread | 65.2 | 52.9 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 332.4 | 307.3..342.7 | 276.0 | 251.3..298.0 | -17.0% | new faster | 354.6 | 298.4 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 56.1 | 55.0..71.6 | 55.5 | 55.2..57.7 | -1.0% | within spread | 101.6 | 102.2 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 494.3 | 453.2..522.2 | 499.3 | 454.1..545.5 | +1.0% | within spread | 523.6 | 536.5 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2649.5 | 2628.5..3261.8 | 2683.4 | 2672.3..2965.1 | +1.3% | within spread | 2805.6 | 2851.5 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2615.7 | 2605.1..2643.8 | 2633.4 | 2626.2..2728.9 | +0.7% | within spread | 2713.5 | 2774.6 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 43.7 | 42.2..45.9 | 40.3 | 39.9..56.7 | -7.9% | within spread | 78.4 | 74.6 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 430.9 | 380.3..482.8 | 426.9 | 381.8..476.6 | -0.9% | within spread | 455.1 | 464.2 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 830.3 | 804.1..1049.8 | 879.5 | 857.1..958.4 | +5.9% | within spread | 987.6 | 1154.1 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 704.7 | 700.0..793.8 | 825.0 | 753.1..923.4 | +17.1% | within spread | 1128.1 | 1424.2 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.5 | 124.3..135.8 | 80.5 | 80.2..187.0 | -35.4% | within spread | 132.0 | 86.8 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4734.4 | 4607.1..5152.3 | 1741.2 | 1712.4..1823.5 | -63.2% | new faster | 6202.3 | 1908.9 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 300.0 | 298.6..312.1 | 151.7 | 149.8..193.9 | -49.4% | new faster | 316.5 | 174.8 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 1.6 | 1.6..9.1 | +0.0% | within spread | 4.7 | 4.8 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 722300.2 | 709270.0..755949.0 | 287417.8 | 279651.5..294995.5 | -60.2% | new faster | 744382.5 | 300849.5 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2441.2 | 2368.0..2563.0 | 1663.8 | 1654.5..1902.0 | -31.8% | new faster | 2577.5 | 1930.8 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 162.5 | 156.2..175.0 | 162.5 | 162.5..200.0 | +0.0% | within spread | 403.1 | 287.5 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 221.8 | 219.2..348.0 | 192.4 | 190.4..220.4 | -13.3% | within spread | 241.2 | 265.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 290.6 | 281.2..343.8 | 293.8 | 281.2..356.2 | +1.1% | within spread | 968.8 | 756.2 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 358.0 | 345.2..769.2 | 331.8 | 325.2..342.4 | -7.3% | new faster | 461.6 | 516.6 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11620.0 | 11582.6..12210.0 | 11545.3 | 11515.6..11693.8 | -0.6% | within spread | 11762.2 | 11757.4 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2445.6 | 2443.5..3159.8 | 2486.9 | 2482.6..2585.4 | +1.7% | within spread | 2468.8 | 2535.7 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 82.2 | 77.9..96.0 | 76.3 | 75.2..94.0 | -7.1% | within spread | 83.5 | 78.4 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 49.8 | 49.5..59.6 | 49.0 | 48.5..66.0 | -1.5% | within spread | 50.2 | 50.3 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 99.5 | 96.0..106.1 | 99.3 | 95.0..100.7 | -0.1% | within spread | 100.6 | 101.2 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 67.0 | 65.8..84.2 | 67.3 | 66.4..67.5 | +0.4% | within spread | 68.9 | 68.6 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4916.8 | 4902.8..4954.8 | 4751.2 | 4719.2..4789.7 | -3.4% | new faster | 4981.9 | 4857.6 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 983162.5 | 971675.0..1000725.0 | 972650.0 | 965025.0..977625.0 | -1.1% | within spread | 1021062.5 | 1090262.5 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 130992.0 | 130002.0..133849.0 | 129271.0 | 128661.0..130839.0 | -1.3% | within spread | 132579.5 | 131066.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 18022.6 | 17934.8..18232.9 | 17710.5 | 17645.3..19389.1 | -1.7% | within spread | 18290.2 | 18157.8 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5043.4 | 5010.0..5149.6 | 4862.2 | 4841.0..5560.8 | -3.6% | within spread | 5159.1 | 4955.8 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 42306.0 | 42056.6..42662.4 | 41575.0 | 41316.6..42044.6 | -1.7% | new faster | 43499.8 | 42090.3 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12369.7 | 12322.0..12578.4 | 12043.5 | 12012.8..13610.0 | -2.6% | within spread | 12788.5 | 12327.9 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1428.5 | 1409.7..1450.5 | 1477.9 | 1469.4..1693.8 | +3.5% | new SLOWER | 1489.1 | 1515.7 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1928683.3 | 1920866.7..2061166.7 | 1923416.7 | 1918766.7..1972366.7 | -0.3% | within spread | 1985300.0 | 1954916.7 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 133417.0 | 133176.0..134538.0 | 133271.0 | 132424.0..142074.0 | -0.1% | within spread | 136800.0 | 136384.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 318.9 | 315.8..394.7 | 320.2 | 318.7..324.2 | +0.4% | within spread | 330.9 | 323.1 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5605.7 | 5591.2..5881.6 | 5606.2 | 5596.4..5788.4 | +0.0% | within spread | 5690.7 | 5662.5 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1074.6 | 1071.5..1085.5 | 1080.6 | 1074.5..1102.1 | +0.6% | within spread | 1096.2 | 1093.6 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 466.0 | 464.1..472.7 | 470.0 | 467.3..472.9 | +0.9% | within spread | 477.8 | 475.1 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 314.8 | 313.2..318.4 | 315.6 | 311.3..321.7 | +0.3% | within spread | 330.2 | 321.0 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 315.4 | 313.4..454.9 | 315.1 | 311.9..604.3 | -0.1% | within spread | 325.4 | 333.4 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 314.9 | 314.3..316.5 | 315.2 | 311.5..316.9 | +0.1% | within spread | 318.2 | 317.9 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 314.9 | 311.8..319.2 | 315.5 | 310.9..321.5 | +0.2% | within spread | 321.8 | 326.7 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 495.8 | 490.9..503.2 | 471.0 | 467.5..478.9 | -5.0% | new faster | 516.5 | 486.9 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 492.5 | 489.4..607.3 | 470.1 | 468.4..557.9 | -4.6% | within spread | 498.9 | 488.8 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 495.2 | 492.7..499.5 | 471.6 | 467.6..485.3 | -4.8% | new faster | 508.4 | 500.2 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 498.1 | 490.2..503.3 | 471.1 | 467.3..477.9 | -5.4% | new faster | 517.1 | 487.1 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1089037.5 | 1040400.0..1323075.0 | 1100025.0 | 970825.0..1153950.0 | +1.0% | within spread | 1375612.5 | 1285275.0 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 54816.2 | 46737.0..64204.0 | 53871.8 | 48163.0..54812.0 | -1.7% | within spread | 78152.0 | 74903.2 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 44200.0 | 44139.0..45813.0 | 44128.2 | 44113.0..44290.0 | -0.2% | within spread | 44674.5 | 45215.5 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44293.0 | 44200.0..44962.0 | 44187.8 | 44086.5..44418.0 | -0.2% | within spread | 44814.8 | 44578.2 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 44270.8 | 44156.5..45865.0 | 44156.2 | 43948.5..44393.5 | -0.3% | within spread | 45279.0 | 45181.2 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7583.6 | 7577.8..8014.4 | 7582.7 | 7577.4..7621.0 | -0.0% | within spread | 7726.5 | 7635.7 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7582.3 | 7570.9..8122.5 | 7592.5 | 7578.6..7995.8 | +0.1% | within spread | 7666.4 | 7719.2 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7588.0 | 7575.1..7931.8 | 7594.0 | 7579.3..8055.4 | +0.1% | within spread | 7706.2 | 7748.1 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1089825.0 | 1087220.0..1130620.0 | 1087885.0 | 1086150.0..1126550.0 | -0.2% | within spread | 1110105.0 | 1130255.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 94097.5 | 93643.0..97784.0 | 92807.5 | 92701.0..92918.5 | -1.4% | new faster | 95348.5 | 93808.8 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 381.5 | 379.2..389.4 | 368.3 | 359.9..404.5 | -3.5% | within spread | 394.0 | 376.9 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 363.1 | 359.9..434.4 | 365.2 | 361.6..369.3 | +0.6% | within spread | 366.8 | 371.8 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 228497.5 | 226270.0..277695.0 | 218565.0 | 216285.0..223975.0 | -4.3% | new faster | 233590.0 | 222000.0 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27619.2 | 27489.0..28318.0 | 27405.5 | 27236.5..32772.5 | -0.8% | within spread | 28346.2 | 33880.5 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 56.0 | 55.8..75.2 | 54.6 | 54.5..75.7 | -2.4% | within spread | 56.8 | 55.2 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 56.3 | 56.1..75.3 | 55.1 | 55.0..74.2 | -2.1% | within spread | 56.7 | 58.8 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 142.4 | 141.3..172.9 | 137.8 | 136.7..165.6 | -3.3% | within spread | 146.1 | 140.8 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5479.6 | 5472.4..5561.4 | 5470.8 | 5459.1..5506.4 | -0.2% | within spread | 5555.9 | 5513.5 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 936.5 | 934.6..942.6 | 938.2 | 937.3..991.1 | +0.2% | within spread | 946.8 | 949.9 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 335.3 | 334.6..336.8 | 336.1 | 335.0..337.1 | +0.2% | within spread | 340.0 | 340.1 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 356.9 | 355.1..363.4 | 355.9 | 354.5..420.0 | -0.3% | within spread | 362.0 | 362.0 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 347.1 | 345.4..675.2 | 350.7 | 348.2..629.5 | +1.0% | within spread | 362.0 | 365.7 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 348.3 | 347.3..429.1 | 354.9 | 351.7..435.4 | +1.9% | within spread | 369.0 | 366.1 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 503.6 | 502.6..514.8 | 509.1 | 507.5..515.7 | +1.1% | within spread | 522.6 | 521.7 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 141.9 | 139.3..167.8 | 137.4 | 135.3..165.9 | -3.1% | within spread | 143.6 | 141.3 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 141.4 | 138.0..141.7 | 137.2 | 135.0..139.7 | -2.9% | within spread | 142.9 | 138.4 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 141.4 | 139.1..141.8 | 137.4 | 135.2..140.4 | -2.8% | within spread | 142.3 | 138.1 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 141.4 | 139.1..141.6 | 137.3 | 135.3..139.7 | -2.9% | within spread | 142.8 | 139.1 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2471.3 | 2459.6..2496.6 | 2374.6 | 2335.8..2665.2 | -3.9% | within spread | 2528.8 | 2466.4 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1126.3 | 1116.5..1134.8 | 1102.3 | 1096.2..1253.8 | -2.1% | within spread | 1138.9 | 1112.6 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 437.6 | 434.3..500.6 | 440.0 | 436.8..509.4 | +0.6% | within spread | 442.2 | 450.0 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16768.0 | 11467.0..17389.0 | 17040.8 | 15713.5..28515.0 | +1.6% | within spread | 18331.8 | 18464.5 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1763.0 | 1751.7..1791.0 | 1768.2 | 1753.7..1775.2 | +0.3% | within spread | 1789.7 | 1788.9 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 583.3 | 577.1..816.7 | 583.2 | 578.9..844.1 | -0.0% | within spread | 592.5 | 590.8 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 33.6 | 32.6..87.5 | 33.6 | 31.9..118.3 | +0.1% | within spread | 37.2 | 34.7 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 605.2 | 588.6..854.4 | 656.5 | 575.6..867.9 | +8.5% | within spread | 641.4 | 673.7 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 47.9 | 47.3..156.5 | 49.3 | 47.0..170.7 | +2.9% | within spread | 49.0 | 52.7 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 33.1 | 32.5..118.0 | 33.7 | 32.9..118.6 | +1.7% | within spread | 33.5 | 35.5 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.7 | 94.7..153.4 | 94.6 | 92.6..95.1 | -2.2% | within spread | 101.3 | 96.5 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 165.5 | 165.2..166.0 | 163.0 | 162.5..164.7 | -1.5% | new faster | 168.4 | 166.3 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 99.8 | 99.7..99.9 | 97.5 | 97.5..98.2 | -2.2% | new faster | 100.3 | 99.0 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.8 | 93.9..140.7 | 93.2 | 92.8..93.3 | -2.7% | new faster | 96.6 | 94.2 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 116.0 | 108.3..119.5 | 115.0 | 111.4..118.8 | -0.8% | within spread | 121.4 | 118.3 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 54.6 | 50.5..66.3 | 50.8 | 48.3..54.2 | -7.1% | within spread | 56.1 | 55.8 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 50.9 | 50.7..67.9 | 48.8 | 48.0..51.3 | -4.2% | within spread | 51.1 | 50.2 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 984.9 | 977.3..1120.5 | 982.5 | 970.0..1010.8 | -0.2% | within spread | 1026.4 | 1024.0 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 416.3 | 411.8..457.8 | 407.5 | 394.6..410.4 | -2.1% | new faster | 418.6 | 413.5 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 411.5 | 404.8..740.5 | 395.5 | 389.6..401.5 | -3.9% | new faster | 459.9 | 402.2 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 930550.0 | 829000.0..1310900.0 | 889250.0 | 838400.0..1031000.0 | -4.4% | within spread | 1141300.0 | 1046700.0 | 1116071.4 | 0.0 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 113150.0 | 90200.0..125900.0 | 111900.0 | 85000.0..123400.0 | -1.1% | within spread | 130800.0 | 130450.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 109700.0 | 106900.0..189700.0 | 108200.0 | 107400.0..141400.0 | -1.4% | within spread | 148050.0 | 146200.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 65550.0 | 63700.0..67400.0 | 65350.0 | 63300.0..67100.0 | -0.3% | within spread | 76000.0 | 71150.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38113600.0 | 37814000.0..42306100.0 | 37415750.0 | 37198300.0..41345800.0 | -1.8% | within spread | 39249850.0 | 38270250.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2787000.0 | 2727500.0..2885200.0 | 2717400.0 | 2642900.0..2911400.0 | -2.5% | within spread | 2923250.0 | 2774450.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 36941500.0 | 36653200.0..37253600.0 | 35939150.0 | 35841700.0..40279700.0 | -2.7% | within spread | 37529000.0 | 36540200.0 | 35714285.7 | 35714285.7 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2571100.0 | 2547800.0..2654600.0 | 2503700.0 | 2489800.0..2806900.0 | -2.6% | within spread | 2700450.0 | 2538650.0 | 2604166.7 | 3125000.0 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 621.5 | 592.1..750.0 | 643.9 | 601.2..752.9 | +3.6% | within spread | 635.0 | 652.1 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5095.7 | 5038.9..6813.3 | 5127.4 | 5077.5..5436.9 | +0.6% | within spread | 5145.4 | 5354.2 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1461.9 | 1443.8..1780.6 | 1507.5 | 1468.0..1775.4 | +3.1% | within spread | 1528.8 | 1543.7 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1170.3 | 1154.3..1436.3 | 1209.2 | 1159.8..1433.4 | +3.3% | within spread | 1227.3 | 1258.7 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 597.6 | 589.0..607.0 | 602.7 | 599.3..948.2 | +0.9% | within spread | 603.0 | 606.8 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5070.1 | 5029.2..6435.8 | 5112.1 | 5073.6..5459.7 | +0.8% | within spread | 5197.9 | 5228.5 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1448.9 | 1437.0..1737.3 | 1506.8 | 1451.1..2056.1 | +4.0% | within spread | 1569.1 | 1563.3 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1182.8 | 1164.5..1430.8 | 1175.7 | 1165.5..1429.1 | -0.6% | within spread | 1256.0 | 1283.3 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1129.5 | 1106.0..1501.5 | 1120.8 | 1099.5..1708.5 | -0.8% | within spread | 1161.5 | 1141.8 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11352.5 | 10867.0..12705.5 | 11898.0 | 11622.5..14987.0 | +4.8% | within spread | 11791.2 | 11993.8 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3122.0 | 3044.0..3741.0 | 3269.0 | 3174.5..4376.5 | +4.7% | within spread | 3197.8 | 3407.8 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4412.2 | 4245.5..4719.0 | 4508.2 | 4283.0..5290.5 | +2.2% | within spread | 4539.0 | 4631.2 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1123.1 | 1104.8..2179.2 | 1109.9 | 1093.4..1979.3 | -1.2% | within spread | 1138.8 | 1125.5 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11331.5 | 10950.7..11587.4 | 11801.1 | 11581.8..14534.0 | +4.1% | within spread | 11399.8 | 12064.4 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3101.5 | 2963.3..3600.2 | 3218.6 | 3158.3..4573.1 | +3.8% | within spread | 3147.5 | 3274.0 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3814.4 | 3750.0..3989.2 | 3905.2 | 3828.0..4455.1 | +2.4% | within spread | 4068.2 | 3982.1 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4615700.0 | 4384100.0..4914700.0 | 4580850.0 | 4399000.0..6293000.0 | -0.8% | within spread | 5445100.0 | 4984050.0 | 2232142.9 | 0.0 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2172900.0 | 2128200.0..2930100.0 | 2132250.0 | 2036700.0..2249100.0 | -1.9% | within spread | 2659850.0 | 2490800.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4670850.0 | 4333000.0..5296600.0 | 4436350.0 | 4382000.0..5226900.0 | -5.0% | within spread | 5276250.0 | 4908550.0 | 3348214.3 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2112000.0 | 2029900.0..2929700.0 | 2071750.0 | 2031600.0..2305400.0 | -1.9% | within spread | 2429550.0 | 2421000.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 32052400.0 | 31369900.0..35353500.0 | 31504350.0 | 31035800.0..33609100.0 | -1.7% | within spread | 34110850.0 | 32458950.0 | 31250000.0 | 31250000.0 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4394450.0 | 4152400.0..4799000.0 | 4262500.0 | 4126800.0..4666800.0 | -3.0% | within spread | 5832150.0 | 5013050.0 | 3125000.0 | 3645833.3 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17104800.0 | 16848100.0..19447600.0 | 16977000.0 | 16550000.0..19578500.0 | -0.7% | within spread | 18562200.0 | 17737150.0 | 13392857.1 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3551300.0 | 3189300.0..3943800.0 | 3400050.0 | 3089800.0..4005900.0 | -4.3% | within spread | 6862350.0 | 4953900.0 | 3125000.0 | 2083333.3 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3879.2 | 3691.3..4344.8 | 3820.3 | 3663.9..4463.8 | -1.5% | within spread | 4408.8 | 4557.2 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 331.6 | 330.8..335.6 | 330.2 | 329.6..332.8 | -0.4% | within spread | 332.4 | 336.2 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 325.4 | 324.8..330.9 | 325.2 | 324.3..327.4 | -0.1% | within spread | 327.3 | 326.2 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3961.4 | 3792.9..4471.6 | 3788.7 | 3694.4..4651.1 | -4.4% | within spread | 4878.2 | 4346.0 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 332.0 | 331.0..333.8 | 328.9 | 328.4..331.8 | -0.9% | within spread | 333.3 | 330.7 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 325.5 | 324.6..330.6 | 325.1 | 324.4..327.6 | -0.1% | within spread | 326.5 | 327.8 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3925.8 | 3526.8..4204.9 | 3902.6 | 3567.6..4359.2 | -0.6% | within spread | 4979.6 | 5064.6 | 173.3 | 173.3 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 237.9 | 236.4..252.5 | 236.3 | 232.3..242.9 | -0.7% | within spread | 439.8 | 444.1 | 562.5 | 562.5 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 130.2 | 127.8..136.5 | 129.2 | 123.4..144.2 | -0.7% | within spread | 241.7 | 233.1 | 296.9 | 312.5 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 127.0 | 126.4..131.2 | 125.8 | 125.4..129.6 | -0.9% | within spread | 216.9 | 216.8 | 312.5 | 265.6 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 22353.4 | 21641.7..25394.7 | 22126.5 | 17933.9..23324.0 | -1.0% | within spread | 22353.4 | 22126.5 | 172.7 | 175.8 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 36172.2 | 33667.3..37850.2 | 35821.1 | 33762.1..37262.0 | -1.0% | within spread | 36172.2 | 35821.1 | 90.6 | 93.8 |
