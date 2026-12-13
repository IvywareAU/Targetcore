Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=c65697d mc=31ed308", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

- old mfcstd: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- old msgcore_bench: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- old msgstore_bench: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- old perf_fanout: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- new mfcstd: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- new msgcore_bench: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- new msgstore_bench: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release
- new perf_fanout: host=Ubuntu2604 os=Linux 7.0.0-48-generic cores=4 compiler=gcc 15.2.0 config=Release

| bench | case | param | unit | runs | old p50 | old spread | new p50 | new spread | delta | verdict | old p99 | new p99 | old cpu | new cpu |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 9034613.9 | 7934780.2..10668767.9 | 8365512.5 | 7937873.8..11546005.9 | -7.4% | within spread | 31976716.3 | 28448131.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1124.1 | 1099.0..1162.1 | 1130.1 | 1113.4..1183.5 | +0.5% | within spread | 1255.4 | 1737.4 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7505.5 | 7328.3..7669.9 | 6797.7 | 6601.4..7209.3 | -9.4% | new faster | 7822.8 | 7575.8 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 406.5 | 396.6..415.9 | 404.4 | 395.8..411.3 | -0.5% | within spread | 475.7 | 640.4 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1403.0 | 1390.1..1416.4 | 1406.2 | 1403.0..1419.9 | +0.2% | within spread | 1492.6 | 1521.4 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 95.3 | 95.1..95.8 | 52.2 | 52.1..52.6 | -45.2% | new faster | 116.5 | 75.1 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 91.5 | 90.7..93.9 | 53.7 | 52.1..55.1 | -41.3% | new faster | 95.9 | 59.7 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 90.5 | 90.0..91.4 | 51.4 | 50.2..55.4 | -43.2% | new faster | 116.5 | 72.1 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 87.3 | 87.1..110.8 | 52.0 | 17.9..186.5 | -40.5% | within spread | 108.0 | 60.3 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 234503.2 | 233316.1..237688.0 | 234769.1 | 233173.1..239876.6 | +0.1% | within spread | 246652.2 | 244390.8 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 14568.9 | 14521.0..14840.7 | 14905.0 | 14133.5..14991.8 | +2.3% | within spread | 15544.4 | 15817.8 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 337.4 | 330.3..375.5 | 303.6 | 288.0..330.2 | -10.0% | new faster | 478.4 | 468.9 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 327.1 | 325.9..415.7 | 291.2 | 105.9..1045.3 | -11.0% | within spread | 487.8 | 645.5 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 61.5 | 56.1..72.1 | 66.6 | 62.7..105.7 | +8.3% | within spread | 89.6 | 125.5 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 476.7 | 458.9..504.6 | 506.8 | 489.6..518.4 | +6.3% | within spread | 509.0 | 543.5 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 103.7 | 89.8..117.4 | 110.1 | 103.2..119.8 | +6.2% | within spread | 126.0 | 127.3 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1092.0 | 1055.8..1116.9 | 1125.1 | 1096.2..1141.3 | +3.0% | within spread | 1126.6 | 1184.1 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 83.2 | 81.3..84.5 | 36.5 | 35.7..38.1 | -56.1% | new faster | 116.6 | 56.4 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 69.6 | 67.9..106.1 | 27.9 | 26.9..42.8 | -60.0% | new faster | 166.9 | 58.5 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 72.8 | 53.8..81.6 | 71.9 | 60.8..85.9 | -1.3% | within spread | 92.9 | 90.8 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 715.1 | 687.7..865.2 | 783.9 | 760.2..813.8 | +9.6% | within spread | 760.1 | 818.3 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2492.6 | 2428.5..2633.5 | 2452.9 | 2426.3..2491.4 | -1.6% | within spread | 3831.5 | 3751.7 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2242.7 | 2174.2..3335.9 | 2236.0 | 2110.1..3348.4 | -0.3% | within spread | 4681.7 | 3806.2 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 205.5 | 195.9..310.0 | 223.5 | 213.8..395.0 | +8.7% | within spread | 343.2 | 312.5 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9307.3 | 9231.2..10003.7 | 1968.1 | 1942.2..2141.2 | -78.9% | new faster | 10494.6 | 2137.8 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 366.4 | 362.8..376.7 | 262.4 | 255.0..274.1 | -28.4% | new faster | 402.6 | 313.4 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 10.2 | 9.8..15.0 | 10.7 | 10.5..18.8 | +5.3% | within spread | 17.4 | 24.5 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1430565.8 | 1423955.4..1468471.8 | 285093.9 | 279966.9..290019.9 | -80.1% | new faster | 1506742.5 | 293680.6 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2660.0 | 2567.9..2824.9 | 1527.6 | 1451.2..1764.3 | -42.6% | new faster | 3508.1 | 2058.4 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 322.2 | 315.1..489.8 | 297.0 | 285.7..814.2 | -7.8% | within spread | 892.3 | 408.7 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 459.7 | 425.6..975.6 | 346.7 | 303.3..764.3 | -24.6% | within spread | 760.1 | 524.3 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 508.8 | 496.6..958.1 | 482.2 | 461.6..1452.8 | -5.2% | within spread | 1301.5 | 1499.6 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 529.3 | 501.3..1037.0 | 419.6 | 222.6..923.2 | -20.7% | within spread | 1300.2 | 693.8 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 30949.2 | 30419.3..34631.2 | 29752.0 | 29497.5..31041.0 | -3.9% | within spread | 32550.9 | 30586.2 | 30995.0 | 29736.6 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8247.3 | 8211.5..8725.7 | 8271.0 | 8233.2..8352.1 | +0.3% | within spread | 8410.7 | 8474.6 | 8257.9 | 8281.7 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 150.3 | 150.0..163.6 | 149.3 | 147.2..160.5 | -0.6% | within spread | 163.7 | 163.1 | 152.6 | 152.6 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 126.4 | 126.2..126.7 | 126.4 | 123.5..126.8 | -0.0% | within spread | 143.5 | 141.0 | 130.1 | 128.1 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 196.4 | 196.1..198.8 | 197.3 | 192.5..203.5 | +0.5% | within spread | 214.4 | 215.4 | 199.6 | 200.5 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 169.3 | 168.8..174.4 | 169.2 | 165.1..170.7 | -0.1% | within spread | 188.1 | 188.5 | 172.4 | 172.9 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 12850.2 | 12592.6..13725.8 | 12580.0 | 12501.1..12940.2 | -2.1% | within spread | 13282.1 | 12883.2 | 12897.5 | 12614.5 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2631351.0 | 2606583.0..2718574.2 | 2619747.1 | 2600792.8..2726492.5 | -0.4% | within spread | 2687581.4 | 2702337.5 | 2630224.2 | 2630198.9 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 363276.7 | 361240.0..376745.6 | 361949.6 | 360015.7..370717.5 | -0.4% | within spread | 371894.1 | 370896.4 | 364409.3 | 362129.5 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 49463.2 | 49089.9..50854.2 | 49168.2 | 49028.5..49686.1 | -0.6% | within spread | 50688.4 | 50152.7 | 49607.7 | 49254.0 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13439.0 | 13347.4..13738.4 | 13392.7 | 13295.8..14303.9 | -0.3% | within spread | 13842.7 | 13725.8 | 13467.1 | 13404.7 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 125225.0 | 124329.2..131065.2 | 125089.7 | 123522.5..128571.3 | -0.1% | within spread | 127039.1 | 126909.9 | 125608.8 | 125144.2 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 35726.0 | 35508.1..38325.6 | 35730.6 | 35539.6..38219.3 | +0.0% | within spread | 37102.3 | 36571.2 | 35838.6 | 35732.0 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3018.9 | 3001.3..3209.1 | 3056.0 | 3028.4..3099.9 | +1.2% | within spread | 3101.4 | 3124.4 | 3022.4 | 3060.4 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6426682.5 | 6374341.7..7314573.0 | 6422991.0 | 6355259.3..6666958.3 | -0.1% | within spread | 6573860.7 | 6592522.5 | 6432864.2 | 6421521.3 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 391665.5 | 388674.4..435023.2 | 392246.2 | 388594.3..399583.6 | +0.1% | within spread | 401866.1 | 408535.5 | 391971.3 | 393456.8 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1422.5 | 1415.7..1591.1 | 1423.8 | 1413.5..1475.9 | +0.1% | within spread | 1462.9 | 1457.8 | 1424.1 | 1427.5 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 18827.8 | 18768.0..22204.1 | 18973.2 | 18749.0..19156.8 | +0.8% | within spread | 19358.8 | 19466.9 | 18885.5 | 19001.1 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3817.6 | 3769.7..3879.8 | 3802.5 | 3757.3..3872.3 | -0.4% | within spread | 3860.9 | 3911.9 | 3815.1 | 3808.3 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1873.7 | 1866.7..2179.8 | 1883.9 | 1872.3..1976.8 | +0.5% | within spread | 1921.6 | 1920.4 | 1877.5 | 1885.9 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1063.8 | 1060.8..1231.1 | 1089.8 | 1061.3..1112.6 | +2.4% | within spread | 1092.9 | 1117.1 | 1065.6 | 1086.3 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1063.4 | 1055.3..1115.3 | 1065.0 | 1057.6..1080.8 | +0.2% | within spread | 1133.8 | 1113.2 | 1071.2 | 1069.7 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1066.2 | 1060.2..1073.6 | 1071.7 | 1061.4..1109.0 | +0.5% | within spread | 1090.1 | 1103.8 | 1069.1 | 1074.2 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1066.8 | 1059.9..1439.4 | 1073.7 | 1062.3..1082.4 | +0.6% | within spread | 1091.3 | 1105.5 | 1066.2 | 1074.8 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1270.8 | 1251.5..1597.4 | 1278.8 | 1259.5..1362.5 | +0.6% | within spread | 1293.6 | 1344.0 | 1269.4 | 1287.9 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1271.3 | 1235.7..1305.8 | 1273.5 | 1256.8..1317.4 | +0.2% | within spread | 1331.4 | 1320.0 | 1274.7 | 1275.6 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1268.0 | 1257.1..1281.8 | 1269.6 | 1258.7..1314.9 | +0.1% | within spread | 1295.7 | 1295.9 | 1270.4 | 1269.7 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1263.6 | 1259.4..1316.9 | 1271.9 | 1258.3..1317.5 | +0.7% | within spread | 1306.2 | 1300.5 | 1269.8 | 1271.5 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2521762.5 | 2413714.8..3284627.8 | 2491591.4 | 2447742.0..2525939.2 | -1.2% | within spread | 2788260.4 | 2599480.8 | 2540977.1 | 2504706.1 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 108269.2 | 106958.4..113620.6 | 108608.8 | 106353.3..111115.2 | +0.3% | within spread | 112534.3 | 112133.5 | 108403.7 | 108581.4 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 145862.2 | 144661.3..168604.0 | 145093.4 | 144189.5..149540.6 | -0.5% | within spread | 151053.5 | 148375.0 | 146440.9 | 145223.3 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 147098.7 | 144309.4..175273.2 | 144965.3 | 144108.4..147574.9 | -1.5% | within spread | 152375.5 | 150244.9 | 147625.9 | 145065.8 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 148019.8 | 144607.8..165559.3 | 144832.7 | 144010.9..148277.9 | -2.2% | within spread | 151234.5 | 148786.3 | 147981.8 | 145423.9 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 24755.3 | 24377.3..25455.4 | 24754.7 | 24600.4..26199.9 | -0.0% | within spread | 25283.2 | 25017.7 | 24790.1 | 24728.9 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24653.6 | 24302.5..31524.5 | 24599.4 | 24436.2..24944.6 | -0.2% | within spread | 25181.0 | 24961.3 | 24686.5 | 24604.5 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24580.3 | 24271.6..28803.7 | 24531.9 | 24473.8..24865.4 | -0.2% | within spread | 24930.1 | 24928.0 | 24574.9 | 24585.6 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3656276.7 | 3643881.2..3822123.8 | 3665841.3 | 3649992.5..3762041.1 | +0.3% | within spread | 3731657.6 | 3726605.5 | 3660505.9 | 3666112.2 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 270382.2 | 269375.0..294661.6 | 270902.9 | 269437.4..277918.8 | +0.2% | within spread | 274206.3 | 275458.8 | 270373.8 | 271075.4 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 884.5 | 876.4..999.3 | 788.5 | 773.4..808.0 | -10.9% | new faster | 932.3 | 823.6 | 893.3 | 789.1 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 908.2 | 903.3..1014.3 | 786.5 | 779.1..805.1 | -13.4% | new faster | 935.7 | 813.1 | 910.0 | 789.2 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 526501.9 | 523730.0..588857.4 | 475942.3 | 470587.5..484581.3 | -9.6% | new faster | 545900.9 | 489032.5 | 527838.7 | 477232.0 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 67691.4 | 66469.0..70267.8 | 59738.2 | 59271.2..61438.8 | -11.7% | new faster | 69302.7 | 61071.9 | 67756.9 | 59840.9 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 143.2 | 142.3..163.7 | 143.0 | 142.3..144.3 | -0.1% | within spread | 146.0 | 146.7 | 143.2 | 143.1 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 143.4 | 142.7..150.4 | 143.8 | 142.5..146.5 | +0.3% | within spread | 146.7 | 147.3 | 143.7 | 143.9 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 488.0 | 483.1..503.0 | 486.5 | 482.8..508.4 | -0.3% | within spread | 504.5 | 499.2 | 488.9 | 490.1 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 18067.5 | 18025.2..18381.3 | 18082.6 | 17959.5..18264.1 | +0.1% | within spread | 18537.6 | 18411.6 | 18123.4 | 18071.4 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3047.0 | 3011.8..3300.8 | 3027.7 | 3006.4..3035.8 | -0.6% | within spread | 3092.1 | 3068.8 | 3048.5 | 3025.2 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1158.9 | 1145.2..1661.0 | 1157.1 | 1147.3..1188.0 | -0.2% | within spread | 1182.3 | 1178.6 | 1159.2 | 1156.0 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1494.0 | 1483.5..1602.5 | 1509.3 | 1488.6..1530.5 | +1.0% | within spread | 1524.5 | 1563.0 | 1494.2 | 1507.3 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1438.7 | 1431.7..1528.7 | 1450.5 | 1422.9..1459.5 | +0.8% | within spread | 1514.2 | 1514.3 | 1443.3 | 1457.6 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1447.9 | 1437.3..1495.6 | 1458.9 | 1446.3..1470.6 | +0.8% | within spread | 1494.6 | 1481.0 | 1452.1 | 1455.9 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1960.9 | 1956.1..2594.2 | 1975.5 | 1956.1..2018.8 | +0.7% | within spread | 2012.8 | 2000.9 | 1964.1 | 1974.8 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 484.0 | 480.5..508.2 | 486.2 | 480.5..497.6 | +0.4% | within spread | 508.1 | 507.5 | 486.3 | 487.9 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 485.1 | 475.0..521.7 | 485.7 | 474.6..488.6 | +0.1% | within spread | 512.9 | 506.3 | 485.2 | 484.2 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 484.1 | 480.2..496.5 | 485.3 | 480.4..495.7 | +0.2% | within spread | 496.3 | 499.3 | 485.1 | 486.3 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 481.8 | 479.8..513.3 | 484.2 | 480.6..508.5 | +0.5% | within spread | 495.7 | 499.4 | 483.6 | 485.4 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6162.0 | 6065.5..6418.3 | 6059.8 | 6010.9..6181.9 | -1.7% | within spread | 6531.0 | 6384.3 | 6184.2 | 6087.3 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2665.0 | 2621.1..2796.0 | 2623.3 | 2604.9..2689.7 | -1.6% | within spread | 2861.2 | 2713.0 | 2677.1 | 2633.7 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 912.9 | 906.8..944.4 | 917.4 | 903.9..923.8 | +0.5% | within spread | 944.5 | 949.7 | 917.1 | 918.0 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28428.3 | 27873.3..30216.7 | 28014.5 | 27815.9..28501.5 | -1.5% | within spread | 29436.9 | 28648.5 | 28473.8 | 28057.1 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4254.5 | 4216.5..4353.3 | 4212.5 | 4146.0..4286.1 | -1.0% | within spread | 4367.4 | 4380.5 | 4251.4 | 4221.7 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1282.5 | 1261.6..1316.6 | 1281.6 | 1269.2..1358.0 | -0.1% | within spread | 1326.6 | 1332.8 | 1285.2 | 1286.7 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 97.1 | 96.8..99.8 | 95.9 | 95.6..99.1 | -1.2% | within spread | 113.5 | 109.8 | 99.8 | 97.9 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 732.0 | 671.4..756.4 | 725.9 | 705.1..740.5 | -0.8% | within spread | 789.9 | 778.3 | 732.4 | 721.9 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 116.1 | 116.0..118.5 | 115.6 | 114.9..122.1 | -0.4% | within spread | 135.4 | 136.3 | 119.6 | 118.3 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 98.7 | 98.4..99.2 | 97.6 | 97.2..103.9 | -1.1% | within spread | 126.4 | 122.9 | 102.1 | 100.2 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 241.4 | 234.1..280.8 | 240.5 | 234.2..246.1 | -0.4% | within spread | 283.3 | 279.1 | 245.2 | 244.5 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 385.3 | 381.7..408.8 | 384.8 | 382.3..403.6 | -0.1% | within spread | 392.9 | 395.6 | 385.8 | 385.2 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 250.5 | 248.2..268.8 | 249.6 | 247.9..253.1 | -0.4% | within spread | 255.0 | 256.4 | 250.8 | 250.1 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 240.6 | 237.6..257.1 | 237.8 | 237.4..244.6 | -1.2% | within spread | 249.5 | 248.1 | 241.0 | 239.0 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 859.2 | 857.3..995.7 | 860.4 | 853.6..876.6 | +0.1% | within spread | 918.8 | 900.7 | 866.5 | 865.3 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 235.0 | 231.7..343.8 | 234.1 | 229.5..245.6 | -0.4% | within spread | 261.5 | 250.8 | 238.7 | 237.3 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 196.5 | 184.5..199.7 | 196.8 | 184.7..205.3 | +0.1% | within spread | 217.4 | 220.4 | 198.5 | 199.8 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2548.8 | 2530.5..2883.5 | 2527.8 | 2497.4..2597.6 | -0.8% | within spread | 2663.0 | 2633.6 | 2569.6 | 2538.8 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1016.4 | 1010.9..1290.3 | 1017.8 | 1009.7..1034.3 | +0.1% | within spread | 1078.2 | 1065.9 | 1021.8 | 1023.7 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 974.4 | 969.8..1115.9 | 974.1 | 970.7..1018.4 | -0.0% | within spread | 1020.9 | 1032.9 | 981.5 | 986.8 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1092990.5 | 1053927.0..1300923.0 | 1107246.0 | 1084827.0..1204618.0 | +1.3% | within spread | 1179125.5 | 1151148.5 | 1094999.0 | 1102485.5 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 44527.0 | 41706.0..93377.0 | 68430.5 | 43107.0..97594.0 | +53.7% | within spread | 104853.5 | 128792.5 | 57278.1 | 81016.8 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 44491.0 | 42495.0..47577.0 | 44687.5 | 43142.0..46123.0 | +0.4% | within spread | 46777.5 | 51041.0 | 45413.8 | 45777.7 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7895.0 | 6460.0..8348.0 | 7770.0 | 6516.0..7984.0 | -1.6% | within spread | 8450.0 | 9038.0 | 8065.4 | 8232.7 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 97762920.0 | 97095139.0..103575111.0 | 97611201.5 | 96691926.0..98755001.0 | -0.2% | within spread | 99724651.5 | 99416807.0 | 97950268.9 | 98029744.8 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6804579.0 | 6703256.0..6985690.0 | 6764296.5 | 6657293.0..7014077.0 | -0.6% | within spread | 7161801.5 | 7265859.5 | 6842203.2 | 6829365.4 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 95518783.0 | 95062043.0..97946227.0 | 95738437.5 | 94910998.0..97296499.0 | +0.2% | within spread | 96850248.5 | 97178456.0 | 95512651.6 | 95980230.6 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6622137.0 | 6554471.0..6878558.0 | 6652378.5 | 6586590.0..6845683.0 | +0.5% | within spread | 6983653.5 | 6985261.5 | 6673466.5 | 6674205.6 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1172.7 | 1161.4..1196.1 | 1187.8 | 1161.8..1224.0 | +1.3% | within spread | 1211.9 | 1205.0 | 1182.0 | 1192.9 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10821.7 | 10760.9..10926.9 | 10842.3 | 10695.6..10974.0 | +0.2% | within spread | 11002.3 | 10930.5 | 10829.0 | 10857.2 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3076.6 | 3052.9..3387.0 | 3088.5 | 3036.3..3110.2 | +0.4% | within spread | 3121.4 | 3149.6 | 3076.4 | 3086.9 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2445.2 | 2426.2..2513.1 | 2450.3 | 2373.8..2468.2 | +0.2% | within spread | 2508.8 | 2499.4 | 2449.1 | 2452.0 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1175.1 | 1161.1..1198.2 | 1180.0 | 1160.8..1233.1 | +0.4% | within spread | 1229.2 | 1195.8 | 1181.6 | 1183.1 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10807.6 | 10757.5..10960.8 | 10838.8 | 10726.2..11498.5 | +0.3% | within spread | 11091.1 | 11026.1 | 10846.8 | 10818.3 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3067.8 | 3031.1..3133.8 | 3100.0 | 3038.7..3234.1 | +1.1% | within spread | 3156.8 | 3189.4 | 3075.2 | 3106.7 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2441.9 | 2421.9..2503.0 | 2456.5 | 2432.1..2809.4 | +0.6% | within spread | 2500.3 | 2549.7 | 2449.7 | 2473.2 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2092.8 | 2025.5..2201.2 | 2024.8 | 1974.5..2272.3 | -3.2% | within spread | 2248.7 | 2248.6 | 2105.5 | 2072.1 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28405.9 | 28165.6..29039.8 | 26870.8 | 26655.6..27192.5 | -5.4% | new faster | 29023.9 | 27113.6 | 28517.5 | 26862.1 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7327.0 | 7275.8..7434.5 | 7058.9 | 6997.9..7137.7 | -3.7% | new faster | 7487.1 | 7218.6 | 7323.7 | 7051.1 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12079.1 | 11930.6..12387.5 | 11854.7 | 11513.0..12040.0 | -1.9% | within spread | 12476.6 | 12115.3 | 12161.1 | 11908.4 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2068.0 | 2014.2..2188.2 | 2039.0 | 1985.5..2140.4 | -1.4% | within spread | 2150.6 | 2104.3 | 2083.5 | 2036.4 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 28294.9 | 28115.7..28686.2 | 26859.6 | 26641.5..29261.2 | -5.1% | within spread | 28776.9 | 27174.2 | 28336.3 | 26841.1 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7353.3 | 7257.8..7582.0 | 7104.2 | 6973.3..7397.6 | -3.4% | within spread | 7432.5 | 7146.6 | 7349.2 | 7103.4 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10544.4 | 10395.0..10770.7 | 10356.4 | 10302.0..10534.4 | -1.8% | within spread | 10854.9 | 10556.9 | 10555.9 | 10382.0 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1207708.0 | 1095507.0..1453022.0 | 1295915.0 | 1009515.0..1790358.0 | +7.3% | within spread | 1435276.5 | 1697705.0 | 377983.9 | 424111.4 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 468112.0 | 438716.0..537298.0 | 460837.5 | 432245.0..574752.0 | -1.6% | within spread | 665740.5 | 686284.5 | 116199.9 | 116322.5 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1298896.5 | 1032276.0..1573575.0 | 1122396.0 | 1076783.0..1245260.0 | -13.6% | within spread | 1519726.5 | 1478600.0 | 437081.8 | 383581.0 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 451703.0 | 415467.0..478792.0 | 441802.5 | 422658.0..516859.0 | -2.2% | within spread | 548267.5 | 565583.0 | 119544.0 | 115939.8 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 67807547.5 | 65848177.0..69937586.0 | 68173015.5 | 66882815.0..70403296.0 | +0.5% | within spread | 69344423.5 | 70005736.0 | 66782003.6 | 67099764.9 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4745338.0 | 2883409.0..5406661.0 | 4666324.0 | 3549982.0..5683906.0 | -1.7% | within spread | 5765053.0 | 5776272.0 | 3875186.1 | 3906616.9 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 34239332.5 | 32352435.0..35096579.0 | 34509868.5 | 33089265.0..34960483.0 | +0.8% | within spread | 35122080.0 | 35642847.0 | 33461948.3 | 33684151.7 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 2289829.0 | 1633113.0..3043776.0 | 1853703.5 | 1596533.0..3066755.0 | -19.0% | within spread | 3171896.5 | 3164133.0 | 1884624.7 | 1652276.8 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 795.8 | 773.5..807.0 | 792.2 | 778.0..802.7 | -0.5% | within spread | 812.6 | 828.8 | 798.1 | 795.7 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 796.9 | 775.3..829.7 | 792.7 | 776.9..832.5 | -0.5% | within spread | 830.1 | 812.7 | 799.9 | 792.4 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 787.2 | 773.6..842.3 | 784.5 | 764.2..809.9 | -0.3% | within spread | 811.3 | 799.9 | 790.9 | 786.2 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 791.9 | 788.1..818.7 | 793.5 | 789.3..844.4 | +0.2% | within spread | 833.5 | 806.4 | 799.2 | 796.5 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 789.9 | 782.3..841.1 | 787.5 | 785.7..837.6 | -0.3% | within spread | 848.4 | 812.2 | 796.3 | 789.5 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 784.8 | 780.8..839.2 | 785.2 | 782.7..867.5 | +0.0% | within spread | 808.4 | 803.5 | 787.5 | 786.9 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3500.1 | 3225.9..3669.0 | 3432.7 | 3116.3..4223.1 | -1.9% | within spread | 41387.1 | 40940.3 | 161.3 | 160.0 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 245.9 | 230.2..263.2 | 241.2 | 224.1..255.1 | -1.9% | within spread | 422.7 | 421.3 | 459.0 | 452.6 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 146.4 | 124.9..178.3 | 156.9 | 136.0..186.2 | +7.2% | within spread | 257.9 | 268.8 | 265.6 | 280.7 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 139.3 | 127.0..154.1 | 141.0 | 106.3..186.9 | +1.2% | within spread | 238.5 | 244.0 | 262.5 | 265.3 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 18833.4 | 18069.1..21011.0 | 19016.0 | 17549.8..20275.7 | +1.0% | within spread | 18833.4 | 19016.0 | 187.5 | 186.4 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 35029.6 | 31435.5..36914.4 | 33019.2 | 29024.7..37276.6 | -5.7% | within spread | 35029.6 | 33019.2 | 87.0 | 88.9 |
