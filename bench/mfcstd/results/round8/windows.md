Sides: {"tc_old": "204b03e", "tc_new": "76d6149", "mc_old": "02f16d2", "mc_new": "31ed308", "unittests": "03afccc"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8784102.5 | 7372230.0..9112945.0 | 8956475.0 | 7313940.0..9185795.0 | +2.0% | within spread | 9294825.0 | 9290337.5 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 495.6 | 445.9..1331.8 | 439.4 | 413.2..491.7 | -11.3% | within spread | 691.2 | 619.2 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 4250.6 | 3835.7..4469.8 | 3761.5 | 3422.6..3889.8 | -11.5% | within spread | 4671.9 | 3997.1 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 228.4 | 217.8..285.3 | 228.3 | 214.2..243.8 | -0.1% | within spread | 268.9 | 247.4 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 832.9 | 761.0..850.9 | 855.8 | 775.9..883.5 | +2.7% | within spread | 882.0 | 884.2 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 26.4 | 22.7..27.0 | 21.7 | 19.6..22.0 | -17.7% | new faster | 33.9 | 29.4 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 25.0 | 21.9..39.1 | 21.9 | 18.8..21.9 | -12.5% | within spread | 31.2 | 25.0 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 24.9 | 22.5..25.2 | 21.1 | 19.4..21.6 | -15.1% | new faster | 27.9 | 23.0 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 25.0 | 21.9..25.0 | 21.9 | 18.8..21.9 | -12.5% | within spread | 70.3 | 25.0 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 47457.1 | 41857.1..49402.0 | 48177.4 | 43013.6..49345.7 | +1.5% | within spread | 50048.8 | 51179.0 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 2787.5 | 2517.2..3481.2 | 2890.6 | 2585.9..2917.2 | +3.7% | within spread | 2903.9 | 3196.9 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 138.9 | 124.1..148.5 | 130.5 | 117.6..132.6 | -6.1% | within spread | 312.8 | 311.0 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 128.9 | 117.2..131.2 | 120.3 | 110.9..125.0 | -6.7% | within spread | 207.8 | 258.6 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 35.7 | 32.3..38.3 | 25.9 | 24.2..67.8 | -27.5% | within spread | 77.9 | 49.1 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 362.1 | 310.5..384.9 | 315.6 | 274.9..358.4 | -12.8% | within spread | 382.9 | 339.3 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 61.1 | 54.8..63.7 | 61.2 | 55.0..88.3 | +0.1% | within spread | 84.1 | 81.2 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 553.6 | 471.0..596.2 | 566.3 | 492.3..624.1 | +2.3% | within spread | 575.2 | 606.6 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 3203.4 | 2628.4..3433.1 | 3181.4 | 2632.4..3283.3 | -0.7% | within spread | 3336.6 | 3302.6 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 2911.4 | 2629.1..2992.3 | 2933.8 | 2611.5..2997.4 | +0.8% | within spread | 3044.4 | 3089.6 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 48.0 | 42.6..82.0 | 44.4 | 40.6..46.1 | -7.3% | within spread | 90.6 | 72.6 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 519.6 | 433.2..553.6 | 465.8 | 391.1..556.1 | -10.4% | within spread | 547.6 | 495.4 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 1049.6 | 799.9..1256.4 | 1044.7 | 812.2..1129.8 | -0.5% | within spread | 1371.2 | 1267.8 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 857.8 | 714.1..1014.1 | 886.7 | 728.1..953.1 | +3.4% | within spread | 1206.2 | 1435.9 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 137.3 | 124.5..138.8 | 89.3 | 81.0..90.5 | -34.9% | new faster | 141.8 | 92.9 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 5298.4 | 4807.4..6316.4 | 2007.4 | 1809.7..2065.8 | -62.1% | new faster | 5638.9 | 2117.7 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 329.5 | 298.6..355.8 | 154.3 | 141.3..158.4 | -53.2% | new faster | 347.8 | 171.0 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 1.8 | 1.6..1.9 | 1.8 | 1.6..1.9 | +0.0% | within spread | 6.0 | 5.7 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 804313.2 | 730093.0..964624.0 | 500209.8 | 471209.5..507285.5 | -37.8% | new faster | 832306.8 | 511479.5 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2587.2 | 2355.0..2618.0 | 2360.5 | 2175.5..2396.0 | -8.8% | within spread | 2730.8 | 2485.5 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 162.5 | 156.2..168.8 | 168.8 | 162.5..187.5 | +3.8% | within spread | 425.0 | 328.1 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 240.4 | 220.4..242.4 | 206.2 | 191.2..211.2 | -14.2% | new faster | 257.2 | 252.6 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 300.0 | 281.2..318.8 | 300.0 | 287.5..343.8 | +0.0% | within spread | 1081.2 | 843.8 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 397.2 | 354.4..425.2 | 364.0 | 332.8..376.0 | -8.4% | within spread | 433.6 | 434.8 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 13071.0 | 11349.2..13432.0 | 13063.8 | 11548.8..13205.2 | -0.1% | within spread | 13256.3 | 13252.8 |  |  |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 2714.1 | 2360.4..2747.6 | 2755.6 | 2484.1..2793.9 | +1.5% | within spread | 2774.9 | 2810.2 |  |  |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 88.5 | 79.2..91.8 | 84.2 | 78.2..88.0 | -4.9% | within spread | 90.2 | 85.8 |  |  |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 55.0 | 49.0..56.5 | 54.0 | 49.2..56.1 | -1.8% | within spread | 57.8 | 55.8 |  |  |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 106.8 | 93.8..116.8 | 107.9 | 99.4..134.6 | +1.0% | within spread | 112.3 | 118.0 |  |  |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 73.5 | 65.0..76.1 | 74.8 | 67.4..77.0 | +1.8% | within spread | 76.7 | 77.7 |  |  |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 5538.4 | 4923.9..6429.7 | 5331.0 | 4743.6..5531.7 | -3.7% | within spread | 5670.8 | 5428.4 |  |  |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 1102450.0 | 970575.0..1127725.0 | 1088475.0 | 977300.0..1108750.0 | -1.3% | within spread | 1131275.0 | 1113025.0 |  |  |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 147909.5 | 127196.0..169013.0 | 145571.5 | 128763.0..149127.0 | -1.6% | within spread | 151570.5 | 150243.0 |  |  |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 20292.9 | 17875.9..23512.8 | 19955.5 | 17709.9..20317.2 | -1.7% | within spread | 20915.7 | 20409.5 |  |  |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 5685.1 | 4902.4..5834.6 | 5492.4 | 4844.8..5719.6 | -3.4% | within spread | 5837.5 | 5615.0 |  |  |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 47514.4 | 41120.2..49056.6 | 46912.6 | 41676.4..51017.8 | -1.3% | within spread | 48631.5 | 47879.5 |  |  |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 13968.9 | 12121.2..14279.6 | 13695.0 | 12006.2..14063.6 | -2.0% | within spread | 14402.2 | 13962.5 |  |  |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 1593.5 | 1380.6..1627.9 | 1644.3 | 1465.9..2031.3 | +3.2% | within spread | 1635.4 | 1675.4 |  |  |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 2171566.7 | 1916600.0..2219300.0 | 2178533.3 | 1916866.7..2219466.7 | +0.3% | within spread | 2192150.0 | 2207433.3 |  |  |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 150770.0 | 128592.0..155072.0 | 150795.0 | 132938.0..152762.0 | +0.0% | within spread | 154977.0 | 152404.0 |  |  |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 353.8 | 311.4..359.1 | 355.3 | 320.7..362.6 | +0.4% | within spread | 360.3 | 363.1 |  |  |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 6282.4 | 5558.3..6410.8 | 6270.3 | 5601.2..6382.4 | -0.2% | within spread | 6421.6 | 6416.5 |  |  |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 1197.5 | 1045.7..1221.2 | 1204.2 | 1079.2..1213.3 | +0.6% | within spread | 1226.0 | 1215.0 |  |  |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 516.1 | 454.1..583.3 | 521.2 | 473.3..536.8 | +1.0% | within spread | 531.4 | 534.3 |  |  |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 347.3 | 303.4..355.4 | 348.3 | 315.4..352.4 | +0.3% | within spread | 357.0 | 353.8 |  |  |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 348.8 | 305.8..358.8 | 348.2 | 315.6..352.1 | -0.2% | within spread | 357.2 | 350.9 |  |  |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 348.3 | 308.1..355.8 | 350.2 | 316.1..359.1 | +0.6% | within spread | 353.9 | 359.1 |  |  |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 347.3 | 305.5..371.0 | 350.6 | 316.7..415.1 | +1.0% | within spread | 358.4 | 358.4 |  |  |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 551.7 | 481.7..559.0 | 522.8 | 470.9..532.8 | -5.2% | within spread | 564.4 | 541.6 |  |  |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 548.9 | 478.9..556.4 | 522.6 | 474.6..527.8 | -4.8% | within spread | 555.1 | 528.3 |  |  |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 550.6 | 485.3..556.6 | 523.5 | 471.8..532.0 | -4.9% | within spread | 563.5 | 539.2 |  |  |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 548.6 | 484.9..589.0 | 523.7 | 474.6..610.5 | -4.5% | within spread | 564.3 | 529.1 |  |  |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 1317962.5 | 1149475.0..1652325.0 | 1388100.0 | 1009400.0..1522875.0 | +5.3% | within spread | 1557300.0 | 1651775.0 |  |  |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 61525.5 | 53284.0..65284.5 | 60214.5 | 52223.5..88071.0 | -2.1% | within spread | 86785.8 | 85054.2 |  |  |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 49388.5 | 43200.0..50453.0 | 49339.0 | 44103.0..54827.0 | -0.1% | within spread | 50203.2 | 50109.2 |  |  |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 49331.0 | 43207.5..50222.0 | 49487.2 | 44042.5..56525.5 | +0.3% | within spread | 50579.8 | 50024.2 |  |  |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 49385.2 | 42759.0..50330.0 | 49553.8 | 44228.0..55902.5 | +0.3% | within spread | 49875.0 | 50697.8 |  |  |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 8417.4 | 7450.6..8532.4 | 8457.5 | 7583.8..8800.8 | +0.5% | within spread | 8549.5 | 8648.3 |  |  |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 8420.8 | 7444.2..8687.3 | 8433.7 | 7583.6..8836.1 | +0.2% | within spread | 8586.0 | 8659.5 |  |  |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 8442.7 | 7411.8..8636.5 | 8456.0 | 7583.5..9220.1 | +0.2% | within spread | 8642.7 | 8575.8 |  |  |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 1223405.0 | 1062200.0..1268260.0 | 1226930.0 | 1087210.0..1321890.0 | +0.3% | within spread | 1261100.0 | 1239290.0 |  |  |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 105729.2 | 93359.0..108037.5 | 104697.8 | 92806.0..105989.5 | -1.0% | within spread | 106551.5 | 106544.2 |  |  |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 431.7 | 390.6..443.5 | 409.5 | 368.6..417.8 | -5.1% | within spread | 441.3 | 421.3 |  |  |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 407.2 | 356.6..415.5 | 410.5 | 364.8..416.1 | +0.8% | within spread | 414.4 | 422.3 |  |  |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 258965.0 | 219695.0..261310.0 | 245127.5 | 218500.0..252795.0 | -5.3% | within spread | 262517.5 | 251825.0 |  |  |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 30829.2 | 27460.0..31347.0 | 30844.0 | 27056.0..31058.0 | +0.0% | within spread | 31163.8 | 31753.5 |  |  |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 62.3 | 54.9..62.9 | 60.8 | 54.8..61.5 | -2.4% | within spread | 63.3 | 62.4 |  |  |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 62.1 | 56.3..62.6 | 60.9 | 55.0..62.5 | -1.8% | within spread | 63.4 | 62.1 |  |  |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 156.8 | 139.0..158.1 | 153.1 | 137.9..156.2 | -2.3% | within spread | 158.4 | 155.0 |  |  |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 6141.9 | 5400.0..6364.6 | 6129.6 | 5468.0..6278.2 | -0.2% | within spread | 6235.7 | 6265.1 |  |  |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 1041.4 | 917.7..1055.7 | 1043.9 | 939.4..1067.3 | +0.2% | within spread | 1058.3 | 1069.7 |  |  |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 371.8 | 327.0..405.9 | 373.5 | 339.4..378.9 | +0.5% | within spread | 376.9 | 381.6 |  |  |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 400.1 | 348.8..405.4 | 398.5 | 354.8..410.7 | -0.4% | within spread | 409.3 | 406.9 |  |  |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 383.7 | 349.3..393.6 | 388.2 | 347.6..395.1 | +1.2% | within spread | 388.7 | 398.2 |  |  |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 388.7 | 341.1..398.4 | 392.6 | 351.8..402.6 | +1.0% | within spread | 400.6 | 399.4 |  |  |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 562.5 | 495.3..641.4 | 568.9 | 509.8..582.0 | +1.1% | within spread | 573.2 | 573.9 |  |  |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 154.8 | 136.4..161.7 | 151.7 | 137.8..156.6 | -2.0% | within spread | 156.7 | 154.1 |  |  |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 154.3 | 135.9..159.6 | 151.0 | 137.4..156.1 | -2.1% | within spread | 160.7 | 153.2 |  |  |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 156.6 | 135.2..171.0 | 152.3 | 138.0..154.5 | -2.7% | within spread | 159.1 | 154.1 |  |  |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 156.0 | 135.8..165.1 | 151.8 | 138.9..153.2 | -2.7% | within spread | 157.3 | 153.6 |  |  |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 2855.9 | 2460.1..3117.2 | 2666.8 | 2370.1..2733.7 | -6.6% | within spread | 2957.1 | 2779.7 |  |  |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 1271.1 | 1118.8..1406.9 | 1230.9 | 1098.3..1265.3 | -3.2% | within spread | 1293.0 | 1269.1 |  |  |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 484.0 | 424.6..495.8 | 488.0 | 436.1..502.4 | +0.8% | within spread | 494.2 | 500.4 |  |  |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 19184.5 | 11231.5..20387.5 | 19151.2 | 12576.0..32922.0 | -0.2% | within spread | 21061.5 | 20219.8 |  |  |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 1957.8 | 1714.5..2063.1 | 1959.5 | 1765.9..2014.5 | +0.1% | within spread | 2017.8 | 1999.7 |  |  |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 642.9 | 605.6..678.9 | 645.3 | 585.5..668.9 | +0.4% | within spread | 656.6 | 651.5 |  |  |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 36.4 | 32.8..59.5 | 36.9 | 33.0..41.7 | +1.5% | within spread | 36.9 | 37.0 |  |  |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 684.0 | 585.5..806.9 | 680.1 | 601.0..934.9 | -0.6% | within spread | 699.3 | 698.3 |  |  |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 52.7 | 46.3..79.7 | 54.6 | 48.9..63.9 | +3.6% | within spread | 54.4 | 56.1 |  |  |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 36.5 | 31.9..40.4 | 36.9 | 33.0..56.0 | +1.2% | within spread | 36.7 | 37.8 |  |  |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 106.6 | 94.6..106.8 | 104.3 | 94.3..104.7 | -2.1% | within spread | 107.8 | 105.5 |  |  |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 183.6 | 160.4..187.4 | 182.0 | 162.9..184.0 | -0.9% | within spread | 187.3 | 186.8 |  |  |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 110.4 | 97.6..111.1 | 108.4 | 97.5..109.5 | -1.8% | within spread | 115.0 | 111.6 |  |  |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 105.7 | 93.8..105.9 | 102.8 | 93.2..103.3 | -2.8% | within spread | 106.6 | 105.5 |  |  |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 119.8 | 103.2..130.1 | 120.4 | 112.0..123.7 | +0.5% | within spread | 127.5 | 127.3 |  |  |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 59.1 | 49.2..62.5 | 58.0 | 52.9..59.6 | -1.9% | within spread | 62.6 | 59.0 |  |  |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 56.0 | 50.1..57.8 | 54.2 | 49.5..55.5 | -3.3% | within spread | 57.7 | 56.3 |  |  |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 1099.9 | 967.0..1115.0 | 1093.8 | 967.5..1127.8 | -0.6% | within spread | 1129.7 | 1105.3 |  |  |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 463.6 | 408.6..473.6 | 452.1 | 399.1..458.4 | -2.5% | within spread | 468.6 | 457.5 |  |  |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 448.3 | 399.0..461.6 | 443.4 | 396.3..447.7 | -1.1% | within spread | 456.9 | 449.9 |  |  |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1135450.0 | 933900.0..1641400.0 | 1141350.0 | 956000.0..1304800.0 | +0.5% | within spread | 1273100.0 | 1290000.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 122900.0 | 95300.0..140400.0 | 124650.0 | 100200.0..135600.0 | +1.4% | within spread | 145450.0 | 145050.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 133400.0 | 111900.0..153200.0 | 131550.0 | 116100.0..145600.0 | -1.4% | within spread | 207550.0 | 201950.0 | 0.0 | 0.0 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 72750.0 | 65500.0..73800.0 | 72450.0 | 64800.0..75600.0 | -0.4% | within spread | 78050.0 | 79050.0 | 0.0 | 0.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 43691150.0 | 39728900.0..46043800.0 | 42566150.0 | 41079900.0..44381600.0 | -2.6% | within spread | 44554000.0 | 43221650.0 | 44642857.1 | 42410714.3 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 3170000.0 | 2793000.0..3549800.0 | 3035950.0 | 2705200.0..3204800.0 | -4.2% | within spread | 3291200.0 | 3173700.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 41725950.0 | 38098400.0..43825600.0 | 40659250.0 | 39779900.0..42033300.0 | -2.6% | within spread | 42629450.0 | 41324650.0 | 41294642.9 | 40178571.4 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 2961400.0 | 2629600.0..3127900.0 | 2819450.0 | 2572900.0..2927800.0 | -4.8% | within spread | 3109050.0 | 2919500.0 | 3125000.0 | 3125000.0 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 662.2 | 600.0..736.7 | 671.6 | 607.5..924.2 | +1.4% | within spread | 676.2 | 682.5 |  |  |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 5667.4 | 5122.4..6249.8 | 5808.8 | 5176.1..6168.1 | +2.5% | within spread | 5777.3 | 6120.0 |  |  |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 1623.1 | 1466.5..1864.0 | 1674.4 | 1472.7..1959.7 | +3.2% | within spread | 1638.5 | 1699.1 |  |  |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 1289.6 | 1169.6..1598.3 | 1372.0 | 1164.7..1634.8 | +6.4% | within spread | 1330.4 | 1402.4 |  |  |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 664.4 | 596.7..721.3 | 674.5 | 603.8..902.6 | +1.5% | within spread | 676.1 | 692.2 |  |  |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 5665.2 | 5051.1..6781.3 | 6123.3 | 5008.8..7129.1 | +8.1% | within spread | 5837.9 | 6199.1 |  |  |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 1611.1 | 1452.0..1974.5 | 1678.6 | 1551.8..1979.7 | +4.2% | within spread | 1646.2 | 1695.3 |  |  |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 1289.7 | 1156.1..1640.8 | 1332.1 | 1208.7..1631.2 | +3.3% | within spread | 1313.6 | 1388.9 |  |  |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 1248.0 | 1117.5..1277.0 | 1225.0 | 1193.5..1480.5 | -1.8% | within spread | 1280.5 | 1254.2 |  |  |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 12418.0 | 11272.5..13374.5 | 13084.2 | 11145.0..13215.0 | +5.4% | within spread | 12580.5 | 13305.8 |  |  |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 3321.2 | 3125.0..5785.5 | 3557.2 | 3447.0..3857.0 | +7.1% | within spread | 3398.2 | 3617.8 |  |  |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 4743.2 | 4319.0..5168.5 | 4905.2 | 4567.0..5081.5 | +3.4% | within spread | 4962.5 | 4967.5 |  |  |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 1243.6 | 1110.2..1302.5 | 1234.0 | 1105.0..1440.7 | -0.8% | within spread | 1280.6 | 1238.8 |  |  |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 12487.5 | 11546.1..13235.4 | 13110.8 | 10903.4..13419.5 | +5.0% | within spread | 12771.3 | 13357.4 |  |  |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 3367.9 | 3150.8..4173.3 | 3554.9 | 3190.7..3923.4 | +5.6% | within spread | 3474.8 | 3575.3 |  |  |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 4202.2 | 3885.2..4657.6 | 4330.4 | 3862.6..4596.9 | +3.0% | within spread | 4261.6 | 4357.6 |  |  |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 5253800.0 | 4819200.0..6615200.0 | 5334000.0 | 4953600.0..7958000.0 | +1.5% | within spread | 5941250.0 | 5977700.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 2395000.0 | 2240900.0..3256900.0 | 2394750.0 | 2057000.0..2623100.0 | -0.0% | within spread | 2830600.0 | 2763250.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 5219150.0 | 5014000.0..6165800.0 | 5300650.0 | 4822100.0..7560000.0 | +1.6% | within spread | 5861200.0 | 6071300.0 | 2232142.9 | 2232142.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 2431300.0 | 2229100.0..2740400.0 | 2448000.0 | 2141300.0..2647200.0 | +0.7% | within spread | 2948700.0 | 2701800.0 | 1041666.7 | 1041666.7 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 35420750.0 | 33088700.0..40072100.0 | 35095350.0 | 31246900.0..36140900.0 | -0.9% | within spread | 38084800.0 | 36418600.0 | 31250000.0 | 31250000.0 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4676650.0 | 4260000.0..5083400.0 | 4697050.0 | 4132800.0..5023800.0 | +0.4% | within spread | 5242850.0 | 5146350.0 | 3645833.3 | 3125000.0 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 18805350.0 | 17353300.0..19764900.0 | 18692300.0 | 16874000.0..20041800.0 | -0.6% | within spread | 19556950.0 | 19330550.0 | 17857142.9 | 15625000.0 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3506500.0 | 3368100.0..3974100.0 | 3660000.0 | 3190800.0..3882000.0 | +4.4% | within spread | 4472700.0 | 5351300.0 | 3645833.3 | 3125000.0 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 4038.2 | 3691.2..4412.6 | 4033.1 | 3629.8..4134.6 | -0.1% | within spread | 4118.4 | 4086.9 |  |  |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 368.4 | 334.5..393.1 | 365.6 | 330.8..378.4 | -0.8% | within spread | 371.1 | 367.3 |  |  |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 361.2 | 328.4..383.6 | 360.1 | 324.4..372.4 | -0.3% | within spread | 369.8 | 363.4 |  |  |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 4081.5 | 3661.8..4167.8 | 4055.3 | 3859.3..4364.9 | -0.6% | within spread | 4182.2 | 4144.2 |  |  |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 369.1 | 334.0..377.8 | 365.4 | 329.9..373.6 | -1.0% | within spread | 372.6 | 368.2 |  |  |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 362.1 | 326.6..371.6 | 361.4 | 325.1..374.8 | -0.2% | within spread | 367.0 | 363.6 |  |  |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 4469.6 | 3650.4..5096.5 | 4515.5 | 3447.7..5165.8 | +1.0% | within spread | 5835.9 | 5826.9 | 206.7 | 210.7 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 265.2 | 233.8..293.6 | 263.8 | 235.9..268.1 | -0.5% | within spread | 421.3 | 421.9 | 578.1 | 562.5 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 141.6 | 126.8..143.6 | 141.9 | 126.3..144.4 | +0.2% | within spread | 234.7 | 246.7 | 296.9 | 312.5 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 143.1 | 126.0..144.3 | 142.2 | 125.7..145.8 | -0.6% | within spread | 220.4 | 208.3 | 312.5 | 265.6 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 19665.0 | 14836.8..24232.2 | 19460.9 | 17007.3..23665.1 | -1.0% | within spread | 19665.0 | 19460.9 | 195.3 | 197.7 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 31477.8 | 30475.1..38477.7 | 31351.0 | 30432.1..37826.0 | -0.4% | within spread | 31477.8 | 31351.0 | 110.9 | 111.7 |
