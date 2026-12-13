Sides: {"tc_old": "204b03e", "tc_new": "c30e4f9", "mc_old": "02f16d2", "mc_new": "31ed308", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8132917.5 | 8037625.0..8370935.0 | 8110840.0 | 7988930.0..8384540.0 | -0.3% | within spread | 9002975.0 | 8717017.5 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 463.9 | 444.2..565.8 | 418.6 | 411.4..436.4 | -9.8% | new faster | 731.7 | 625.9 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 4043.9 | 3704.4..4497.5 | 3512.2 | 3446.8..4141.9 | -13.1% | within spread | 4469.9 | 4272.7 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 217.8 | 214.8..261.1 | 216.1 | 211.8..218.2 | -0.8% | within spread | 255.0 | 243.1 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 771.6 | 765.2..777.0 | 775.3 | 772.2..855.0 | +0.5% | within spread | 872.7 | 874.9 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 23.6 | 23.2..24.4 | 19.6 | 19.5..22.2 | -16.9% | new faster | 28.5 | 24.9 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 23.4 | 21.9..23.4 | 20.3 | 18.8..40.6 | -13.3% | within spread | 28.1 | 23.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 22.6 | 22.6..22.9 | 19.3 | 19.2..21.8 | -14.5% | new faster | 32.2 | 21.7 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 21.9 | 21.9..23.4 | 18.8 | 18.8..25.0 | -14.3% | within spread | 64.8 | 59.4 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 42661.2 | 42024.6..44121.5 | 44885.6 | 43824.3..50699.3 | +5.2% | within spread | 44327.9 | 48063.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2522.7 | 2517.2..2531.2 | 2814.1 | 2621.9..3775.0 | +11.6% | new SLOWER | 2760.2 | 3146.1 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 125.0 | 124.0..131.7 | 125.3 | 123.9..134.4 | +0.2% | within spread | 256.9 | 274.5 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 117.2 | 115.6..120.3 | 118.0 | 117.2..245.3 | +0.7% | within spread | 181.2 | 232.8 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 34.0 | 30.4..40.1 | 23.8 | 23.3..24.2 | -30.1% | new faster | 58.5 | 51.9 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 318.6 | 283.6..339.1 | 297.7 | 259.4..317.5 | -6.6% | within spread | 337.8 | 305.9 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 55.6 | 55.0..58.3 | 55.9 | 54.3..58.4 | +0.6% | within spread | 101.9 | 103.6 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 492.3 | 463.2..528.3 | 511.1 | 485.9..544.3 | +3.8% | within spread | 524.6 | 550.3 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 2684.4 | 2654.9..2934.6 | 2727.5 | 2697.2..2982.2 | +1.6% | within spread | 3016.3 | 3065.5 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2630.9 | 2605.9..2753.9 | 2644.0 | 2625.5..2705.2 | +0.5% | within spread | 2937.8 | 2807.8 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 43.4 | 41.7..71.7 | 40.7 | 39.9..59.0 | -6.2% | within spread | 87.1 | 84.9 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 435.9 | 389.9..489.2 | 402.6 | 377.7..459.5 | -7.6% | within spread | 455.2 | 430.9 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 870.5 | 855.2..953.9 | 900.7 | 876.7..987.6 | +3.5% | within spread | 1393.1 | 1305.0 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 732.8 | 665.6..873.4 | 800.0 | 756.2..875.0 | +9.2% | within spread | 1305.5 | 1101.6 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 124.9 | 124.2..135.1 | 80.5 | 80.2..81.2 | -35.5% | new faster | 140.7 | 89.0 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 4863.4 | 4667.4..5040.4 | 1763.2 | 1680.8..1916.0 | -63.7% | new faster | 5631.3 | 2091.4 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 303.2 | 297.5..311.7 | 139.1 | 138.7..178.8 | -54.1% | new faster | 325.8 | 211.3 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.6 | 1.6..1.6 | 1.6 | 1.6..1.6 | +0.0% | within spread | 5.3 | 5.9 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 737666.5 | 708911.5..754788.0 | 290231.5 | 278826.0..305911.5 | -60.7% | new faster | 773215.5 | 336614.0 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2435.0 | 2393.5..2469.0 | 1652.0 | 1643.0..1796.0 | -32.2% | new faster | 2697.8 | 1919.8 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 162.5 | 156.2..293.8 | 162.5 | 162.5..181.2 | +0.0% | within spread | 381.2 | 293.8 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 225.2 | 222.0..229.2 | 193.2 | 192.4..195.6 | -14.2% | new faster | 351.0 | 323.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 293.8 | 287.5..525.0 | 287.5 | 281.2..325.0 | -2.1% | within spread | 959.4 | 859.4 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 359.2 | 342.8..398.8 | 334.8 | 328.0..388.4 | -6.8% | within spread | 597.4 | 500.2 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 11752.6 | 11618.8..12033.2 | 11677.6 | 11559.0..13265.4 | -0.6% | within spread | 12275.7 | 12866.8 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2455.0 | 2445.2..2481.9 | 2496.0 | 2487.7..2528.6 | +1.7% | new SLOWER | 2529.5 | 2533.9 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 80.8 | 79.8..98.6 | 79.4 | 75.8..95.2 | -1.8% | within spread | 83.3 | 81.3 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 49.7 | 49.5..68.5 | 49.1 | 48.5..52.0 | -1.3% | within spread | 50.3 | 50.0 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 100.0 | 96.3..120.6 | 96.7 | 93.0..111.0 | -3.3% | within spread | 101.7 | 101.5 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 67.3 | 66.7..76.0 | 67.4 | 66.9..67.8 | +0.2% | within spread | 68.8 | 69.8 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 4942.4 | 4905.3..4984.3 | 4779.8 | 4744.3..5107.7 | -3.3% | within spread | 5072.9 | 5061.8 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 985900.0 | 977425.0..1397900.0 | 984312.5 | 972450.0..1032400.0 | -0.2% | within spread | 1008012.5 | 1044975.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 132460.0 | 130058.0..133644.0 | 130943.0 | 129133.0..135817.0 | -1.1% | within spread | 142411.0 | 151385.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 18168.1 | 17990.3..18303.9 | 17917.9 | 17639.4..19366.2 | -1.4% | within spread | 18546.4 | 18709.7 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5065.8 | 5030.6..5186.6 | 4909.9 | 4834.4..5835.0 | -3.1% | within spread | 5185.9 | 5129.9 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 42423.9 | 42058.2..43536.4 | 41823.4 | 41347.4..43566.6 | -1.4% | within spread | 44384.1 | 42950.6 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 12447.5 | 12324.4..12726.6 | 12275.3 | 12019.8..13491.0 | -1.4% | within spread | 12767.4 | 12845.6 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1434.3 | 1416.7..1505.7 | 1484.2 | 1466.6..1504.0 | +3.5% | within spread | 1546.0 | 1550.4 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 1945116.7 | 1932133.3..2000666.7 | 1948883.3 | 1920166.7..2086233.3 | +0.2% | within spread | 2029316.7 | 2027483.3 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 134208.0 | 133702.0..138910.0 | 134120.0 | 132732.0..146922.0 | -0.1% | within spread | 146217.0 | 135949.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 320.6 | 316.8..327.3 | 323.6 | 318.7..339.0 | +1.0% | within spread | 348.9 | 343.2 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 5632.9 | 5610.1..5782.6 | 5671.0 | 5609.8..5706.1 | +0.7% | within spread | 5747.6 | 5807.2 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1082.1 | 1070.6..1103.3 | 1091.1 | 1079.5..1186.8 | +0.8% | within spread | 1114.5 | 1121.1 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 468.2 | 464.4..539.2 | 476.2 | 468.8..479.4 | +1.7% | within spread | 487.2 | 501.2 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 315.3 | 312.8..326.5 | 314.3 | 311.4..351.2 | -0.3% | within spread | 325.2 | 322.3 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 314.7 | 311.7..567.0 | 315.5 | 311.0..568.0 | +0.3% | within spread | 345.4 | 352.9 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 315.3 | 311.9..316.9 | 316.5 | 311.7..333.1 | +0.4% | within spread | 318.5 | 355.5 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 315.4 | 312.2..322.7 | 315.6 | 311.4..322.0 | +0.1% | within spread | 332.1 | 318.2 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 496.3 | 486.4..598.9 | 471.8 | 468.1..494.5 | -4.9% | within spread | 506.5 | 512.7 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 496.2 | 489.2..583.5 | 472.7 | 467.6..558.3 | -4.7% | within spread | 518.4 | 487.0 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 497.0 | 491.5..507.1 | 473.8 | 467.9..483.3 | -4.7% | new faster | 522.2 | 504.3 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 502.0 | 490.2..524.2 | 471.8 | 468.7..520.4 | -6.0% | within spread | 573.9 | 496.6 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1148850.0 | 1093400.0..1482100.0 | 1144837.5 | 1014625.0..1356475.0 | -0.3% | within spread | 1416012.5 | 1605037.5 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 56771.8 | 54570.0..90478.0 | 55006.2 | 46301.5..82275.5 | -3.1% | within spread | 88737.2 | 78662.0 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 44433.2 | 44196.0..46307.0 | 44330.2 | 44133.5..46032.0 | -0.2% | within spread | 45638.5 | 45352.8 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 44650.0 | 44323.5..45719.0 | 44427.5 | 44119.0..46088.0 | -0.5% | within spread | 45941.0 | 45235.0 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 44492.2 | 44293.0..44804.0 | 44284.0 | 44186.0..45960.0 | -0.5% | within spread | 46894.5 | 44996.2 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 7591.6 | 7581.2..8064.9 | 7596.8 | 7587.6..8503.0 | +0.1% | within spread | 7653.7 | 8126.6 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 7588.9 | 7575.1..7875.1 | 7615.6 | 7582.9..7811.8 | +0.4% | within spread | 8061.4 | 8176.6 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 7600.2 | 7582.3..7807.8 | 7602.3 | 7584.6..7881.8 | +0.0% | within spread | 7789.4 | 7869.2 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1092370.0 | 1087490.0..1113430.0 | 1094735.0 | 1087230.0..1106960.0 | +0.2% | within spread | 1116680.0 | 1116985.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 94698.8 | 93946.5..95162.5 | 93405.5 | 92966.5..95185.5 | -1.4% | within spread | 96132.0 | 98231.2 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 386.1 | 380.8..403.8 | 368.4 | 361.1..391.4 | -4.6% | within spread | 399.6 | 377.7 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 365.2 | 362.6..439.9 | 367.0 | 362.5..376.9 | +0.5% | within spread | 373.1 | 391.1 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 230065.0 | 226465.0..238750.0 | 219235.0 | 216590.0..236605.0 | -4.7% | within spread | 235742.5 | 224847.5 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 27839.0 | 27652.0..29981.0 | 27660.0 | 27226.0..29277.5 | -0.6% | within spread | 29255.2 | 28058.0 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 56.1 | 55.9..60.2 | 54.9 | 54.3..57.0 | -2.1% | within spread | 57.4 | 57.6 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 56.4 | 56.2..73.8 | 55.1 | 55.0..56.6 | -2.2% | within spread | 57.6 | 56.9 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 142.6 | 141.4..147.0 | 137.7 | 136.9..144.8 | -3.4% | within spread | 146.4 | 142.0 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 5500.5 | 5482.1..5694.4 | 5495.0 | 5470.1..5633.0 | -0.1% | within spread | 5624.5 | 5599.0 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 937.6 | 935.2..963.6 | 942.4 | 937.6..1049.3 | +0.5% | within spread | 948.1 | 968.3 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 335.8 | 334.3..352.5 | 336.3 | 335.4..378.5 | +0.1% | within spread | 355.4 | 345.2 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 356.7 | 355.1..365.0 | 357.4 | 354.8..375.0 | +0.2% | within spread | 380.5 | 374.0 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 348.0 | 345.0..356.1 | 350.6 | 348.5..639.0 | +0.8% | within spread | 376.1 | 359.2 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 351.2 | 347.8..355.8 | 354.2 | 351.5..399.9 | +0.8% | within spread | 362.5 | 374.5 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 505.5 | 503.5..607.0 | 511.5 | 506.9..574.8 | +1.2% | within spread | 521.2 | 521.2 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 141.7 | 139.3..158.7 | 138.1 | 135.3..141.7 | -2.5% | within spread | 147.8 | 143.7 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 141.3 | 138.4..142.2 | 136.7 | 135.1..205.1 | -3.3% | within spread | 142.9 | 142.8 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 141.6 | 139.0..153.3 | 137.7 | 135.3..163.7 | -2.7% | within spread | 144.7 | 146.1 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 141.6 | 138.9..145.6 | 136.5 | 135.2..139.6 | -3.6% | within spread | 148.6 | 138.4 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2486.3 | 2468.9..2509.3 | 2379.4 | 2361.1..2587.4 | -4.3% | within spread | 2571.8 | 2545.4 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1132.4 | 1121.1..1141.9 | 1108.7 | 1093.7..3320.7 | -2.1% | within spread | 1158.0 | 1189.0 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 437.4 | 435.3..742.9 | 442.4 | 436.9..670.9 | +1.1% | within spread | 483.1 | 451.6 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 16377.2 | 11590.5..25130.5 | 17199.2 | 11729.5..29807.5 | +5.0% | within spread | 18108.8 | 18485.0 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1777.3 | 1760.7..1816.5 | 1776.2 | 1753.8..2204.3 | -0.1% | within spread | 1806.2 | 1828.0 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 582.7 | 578.0..805.7 | 583.4 | 580.5..782.0 | +0.1% | within spread | 595.8 | 610.0 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 35.8 | 32.5..120.2 | 33.7 | 32.5..138.2 | -5.8% | within spread | 37.2 | 34.7 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 601.2 | 592.8..875.0 | 622.2 | 592.2..806.8 | +3.5% | within spread | 626.9 | 660.7 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 48.0 | 47.3..127.1 | 50.5 | 47.0..144.4 | +5.0% | within spread | 50.7 | 57.9 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 33.3 | 32.5..89.7 | 33.6 | 32.4..95.3 | +0.8% | within spread | 33.5 | 34.3 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 96.7 | 96.4..106.5 | 94.6 | 94.2..94.8 | -2.2% | new faster | 97.8 | 96.0 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 167.2 | 165.5..241.2 | 163.6 | 162.7..165.9 | -2.1% | within spread | 180.2 | 166.3 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 100.3 | 99.8..148.7 | 97.7 | 97.6..100.0 | -2.6% | within spread | 103.5 | 103.8 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 95.8 | 95.4..128.4 | 93.4 | 93.0..93.7 | -2.6% | new faster | 98.0 | 97.1 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 116.3 | 113.5..119.6 | 115.0 | 106.2..192.3 | -1.1% | within spread | 120.3 | 115.7 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 52.9 | 50.5..69.7 | 51.3 | 48.4..54.1 | -3.0% | within spread | 56.6 | 53.8 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 50.9 | 50.7..51.4 | 48.9 | 48.0..50.2 | -4.0% | new faster | 51.4 | 50.0 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 989.8 | 982.0..1227.0 | 980.3 | 971.1..1009.8 | -1.0% | within spread | 1027.2 | 1025.0 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 418.7 | 411.9..785.0 | 406.5 | 399.4..412.2 | -2.9% | within spread | 422.1 | 414.0 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 409.4 | 403.9..414.8 | 396.6 | 390.6..404.1 | -3.1% | within spread | 449.8 | 416.7 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 910900.0 | 845900.0..1426500.0 | 936600.0 | 876200.0..1279700.0 | +2.8% | within spread | 1060650.0 | 1153950.0 | 0.0 | 2232142.9 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 119450.0 | 95200.0..137300.0 | 110200.0 | 95700.0..120000.0 | -7.7% | within spread | 137150.0 | 133850.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 109700.0 | 106300.0..212700.0 | 112900.0 | 107600.0..185100.0 | +2.9% | within spread | 137000.0 | 152000.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 65600.0 | 64100.0..68300.0 | 65150.0 | 63900.0..66400.0 | -0.7% | within spread | 73750.0 | 71300.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 38634600.0 | 37973200.0..39880600.0 | 37601750.0 | 37186900.0..44977100.0 | -2.7% | within spread | 39022500.0 | 38713150.0 | 37946428.6 | 37946428.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 2816850.0 | 2743700.0..2879800.0 | 2741850.0 | 2667800.0..3705400.0 | -2.7% | within spread | 2930950.0 | 2858600.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 37115600.0 | 36764200.0..42663600.0 | 36537900.0 | 35829700.0..43488200.0 | -1.6% | within spread | 37553100.0 | 37220100.0 | 37946428.6 | 36830357.1 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2600600.0 | 2549300.0..2618300.0 | 2520700.0 | 2487400.0..2696200.0 | -3.1% | within spread | 2758850.0 | 2584550.0 | 2604166.7 | 3125000.0 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 636.0 | 603.0..1580.0 | 608.1 | 604.2..643.6 | -4.4% | within spread | 640.5 | 643.2 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5065.3 | 5026.0..5415.1 | 5146.1 | 5099.1..5390.2 | +1.6% | within spread | 5237.0 | 5222.7 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1460.0 | 1443.0..1771.4 | 1481.7 | 1465.1..1549.8 | +1.5% | within spread | 1530.8 | 1563.6 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1161.8 | 1146.5..1184.8 | 1181.2 | 1164.5..1614.8 | +1.7% | within spread | 1191.3 | 1247.4 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 598.1 | 592.1..605.9 | 604.3 | 599.3..613.5 | +1.0% | within spread | 605.6 | 612.3 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5074.8 | 5031.9..5962.1 | 5156.7 | 5081.6..6185.3 | +1.6% | within spread | 5269.7 | 5370.4 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1453.2 | 1435.2..1512.9 | 1463.6 | 1452.5..1494.1 | +0.7% | within spread | 1526.7 | 1542.4 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1167.8 | 1156.3..1263.5 | 1185.9 | 1167.3..1259.8 | +1.6% | within spread | 1204.5 | 1263.7 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1118.2 | 1112.0..3367.5 | 1131.8 | 1111.0..1139.5 | +1.2% | within spread | 1138.8 | 1163.0 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 11358.0 | 10883.5..11759.5 | 11978.5 | 11257.5..13317.5 | +5.5% | within spread | 11535.0 | 12319.5 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3060.2 | 2980.0..8650.0 | 3359.8 | 3178.0..3942.5 | +9.8% | within spread | 3208.5 | 3579.2 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4401.2 | 4196.5..7537.5 | 4657.0 | 4350.0..6106.5 | +5.8% | within spread | 4543.5 | 4840.2 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1133.4 | 1098.5..1160.0 | 1109.6 | 1095.5..1157.8 | -2.1% | within spread | 1167.8 | 1123.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 11221.6 | 10908.1..11700.8 | 11958.3 | 11225.5..12471.2 | +6.6% | within spread | 11353.4 | 12143.1 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3207.5 | 2976.2..3691.8 | 3312.8 | 3176.9..4154.1 | +3.3% | within spread | 3436.2 | 3647.2 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 3818.1 | 3787.7..3975.3 | 3991.2 | 3861.1..4262.0 | +4.5% | within spread | 3936.2 | 4062.7 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 4846550.0 | 4500300.0..5710200.0 | 5063700.0 | 4351600.0..5829800.0 | +4.5% | within spread | 5251750.0 | 5916200.0 | 0.0 | 2232142.9 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2198750.0 | 2081900.0..2365000.0 | 2182850.0 | 2053300.0..2602100.0 | -0.7% | within spread | 2892900.0 | 2754850.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 4797900.0 | 4458500.0..5578400.0 | 4968500.0 | 4498600.0..5615200.0 | +3.6% | within spread | 5461350.0 | 5402200.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2141000.0 | 2037900.0..2346700.0 | 2140250.0 | 2044200.0..2590500.0 | -0.0% | within spread | 2511050.0 | 2636400.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 32210150.0 | 31626800.0..33719500.0 | 31757550.0 | 31019300.0..35038000.0 | -1.4% | within spread | 36660700.0 | 35177750.0 | 27901785.7 | 29017857.1 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4260650.0 | 4088700.0..5773600.0 | 4313850.0 | 4174200.0..4716700.0 | +1.2% | within spread | 5464150.0 | 5547250.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 17213700.0 | 17033100.0..17619900.0 | 17014950.0 | 16673300.0..18035200.0 | -1.2% | within spread | 19439850.0 | 17949350.0 | 15625000.0 | 13392857.1 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3513500.0 | 3264100.0..3767400.0 | 3363700.0 | 3273700.0..3669800.0 | -4.3% | within spread | 4608800.0 | 4765650.0 | 2083333.3 | 2083333.3 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 3804.9 | 3758.9..4273.8 | 3973.6 | 3728.2..4244.6 | +4.4% | within spread | 4597.9 | 4602.6 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 333.2 | 331.1..341.8 | 332.1 | 330.4..347.1 | -0.3% | within spread | 336.2 | 336.3 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 326.8 | 324.7..330.7 | 325.8 | 324.9..622.0 | -0.3% | within spread | 330.5 | 329.1 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 3871.9 | 3737.2..4060.9 | 3928.7 | 3697.2..4878.4 | +1.5% | within spread | 4363.6 | 4420.6 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 333.9 | 331.4..340.4 | 329.7 | 328.6..334.1 | -1.3% | within spread | 339.2 | 331.0 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 325.9 | 324.8..330.7 | 325.1 | 324.3..326.1 | -0.3% | within spread | 327.9 | 326.0 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 4093.9 | 3844.6..4481.1 | 3914.4 | 3602.1..4377.2 | -4.4% | within spread | 5189.0 | 5003.6 | 181.1 | 173.3 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 240.9 | 238.1..350.2 | 242.1 | 233.6..285.5 | +0.5% | within spread | 451.5 | 450.0 | 531.2 | 546.9 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 130.3 | 127.5..137.8 | 129.7 | 126.1..130.8 | -0.5% | within spread | 243.8 | 240.9 | 296.9 | 312.5 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 128.0 | 126.8..172.6 | 126.1 | 125.5..139.4 | -1.5% | within spread | 223.6 | 214.3 | 312.5 | 296.9 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 21787.7 | 18384.1..24451.0 | 22093.9 | 18201.7..24230.7 | +1.4% | within spread | 21787.7 | 22093.9 | 174.2 | 174.2 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 34766.4 | 33031.6..37269.6 | 34348.5 | 33653.3..36487.1 | -1.2% | within spread | 34766.4 | 34348.5 | 89.8 | 96.1 |
