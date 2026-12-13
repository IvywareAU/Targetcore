Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=d25d95c mc=423f3b8", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8954723.2 | 7471315.2..12114162.2 | 8748087.1 | 7747296.2..16486081.5 | -2.3% | within spread | 46020408.4 | 24099446.9 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1140.5 | 1116.2..1234.8 | 1142.5 | 1105.6..1198.0 | +0.2% | within spread | 1429.6 | 1329.9 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7749.5 | 7481.0..8723.8 | 7125.4 | 6850.6..7278.9 | -8.1% | new faster | 8651.3 | 8238.6 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 408.4 | 403.9..414.2 | 409.7 | 401.9..418.7 | +0.3% | within spread | 585.7 | 539.5 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1411.6 | 1401.1..1607.9 | 1421.8 | 1407.8..1517.6 | +0.7% | within spread | 1609.3 | 1541.4 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 62.2 | 48.7..96.9 | 61.9 | 43.3..104.8 | -0.5% | within spread | 77.1 | 82.6 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 474.6 | 399.0..500.6 | 508.2 | 500.7..540.9 | +7.1% | new SLOWER | 521.1 | 580.7 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 102.3 | 92.4..116.1 | 109.9 | 100.1..131.6 | +7.4% | within spread | 123.8 | 129.4 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1104.7 | 1083.8..1118.1 | 1178.3 | 1142.8..1362.1 | +6.7% | new SLOWER | 1147.1 | 1235.0 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 72.9 | 55.9..82.7 | 72.1 | 55.0..85.4 | -1.1% | within spread | 92.6 | 92.1 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 699.5 | 612.5..737.6 | 767.7 | 748.3..899.9 | +9.8% | new SLOWER | 766.3 | 830.7 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 199.1 | 191.6..228.9 | 215.4 | 208.8..279.4 | +8.2% | within spread | 294.9 | 298.3 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9524.6 | 9277.2..10804.6 | 9681.1 | 9412.1..10324.0 | +1.6% | within spread | 10558.2 | 11193.8 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 365.3 | 361.5..392.5 | 442.9 | 437.3..452.7 | +21.2% | new SLOWER | 432.7 | 500.1 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 9.8 | 9.8..11.7 | 10.1 | 10.0..12.7 | +2.4% | within spread | 17.2 | 17.5 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1463465.2 | 1438099.3..1565046.6 | 1453116.5 | 1426039.2..1486779.1 | -0.7% | within spread | 1527604.3 | 1555433.0 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2650.6 | 2550.8..2943.0 | 2605.1 | 2508.5..2749.1 | -1.7% | within spread | 3500.5 | 3274.7 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 319.1 | 242.2..323.5 | 329.8 | 226.4..429.7 | +3.3% | within spread | 669.6 | 479.1 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 445.8 | 420.4..722.1 | 463.1 | 315.2..922.6 | +3.9% | within spread | 909.7 | 894.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 499.6 | 317.9..515.1 | 507.0 | 465.4..888.6 | +1.5% | within spread | 1792.2 | 1420.3 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 508.5 | 343.7..862.9 | 539.3 | 342.1..1238.3 | +6.1% | within spread | 828.1 | 925.8 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 30872.6 | 30374.0..32898.7 | 30529.8 | 30118.6..31211.6 | -1.1% | within spread | 31651.4 | 31650.4 | 30832.4 | 30573.2 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8255.6 | 8124.2..9481.0 | 8253.6 | 8174.3..8306.5 | -0.0% | within spread | 8477.3 | 8419.8 | 8275.6 | 8257.1 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 150.3 | 150.0..156.5 | 148.0 | 147.7..152.0 | -1.5% | within spread | 164.1 | 166.8 | 152.6 | 150.9 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 126.6 | 126.4..127.5 | 126.8 | 126.4..128.4 | +0.1% | within spread | 146.0 | 145.8 | 129.1 | 129.8 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 197.1 | 196.1..202.1 | 199.4 | 198.2..227.2 | +1.2% | within spread | 232.2 | 226.0 | 202.2 | 203.4 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 169.3 | 168.8..173.4 | 169.1 | 168.8..173.5 | -0.1% | within spread | 191.9 | 186.9 | 173.2 | 172.5 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 12804.1 | 12581.8..13387.7 | 12683.3 | 12575.1..13621.2 | -0.9% | within spread | 13194.5 | 13052.6 | 12823.1 | 12705.9 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2653104.5 | 2612907.0..2816577.0 | 2638723.0 | 2605200.8..2889036.5 | -0.5% | within spread | 2757470.2 | 2771117.8 | 2658920.5 | 2653279.0 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 368119.7 | 363294.5..383943.1 | 365070.5 | 361906.4..371898.1 | -0.8% | within spread | 381142.6 | 375416.9 | 369345.3 | 366201.7 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 49893.5 | 49017.0..50850.2 | 49701.3 | 49078.5..50652.9 | -0.4% | within spread | 53821.2 | 51733.4 | 50186.8 | 50238.0 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13572.4 | 13377.7..14676.9 | 13473.8 | 13285.3..14566.5 | -0.7% | within spread | 14552.4 | 14205.6 | 13603.1 | 13540.7 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 126411.9 | 124725.0..128693.3 | 126285.6 | 124171.0..134389.7 | -0.1% | within spread | 130678.8 | 134070.9 | 127287.9 | 126541.6 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 35982.5 | 35715.4..36395.5 | 35971.4 | 35288.9..38431.1 | -0.0% | within spread | 38008.4 | 37089.7 | 36135.7 | 36047.0 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3029.7 | 3005.0..3509.2 | 3103.8 | 3044.4..3286.7 | +2.4% | within spread | 3116.9 | 3218.7 | 3036.2 | 3104.4 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6482269.7 | 6349803.3..6583670.0 | 6470355.7 | 6345428.7..6993742.3 | -0.2% | within spread | 6602026.0 | 6695073.2 | 6482132.3 | 6481187.7 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 397040.5 | 390423.6..465537.0 | 395989.0 | 391146.8..403564.6 | -0.3% | within spread | 403342.0 | 409941.0 | 395912.3 | 396646.4 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1427.6 | 1410.9..1510.4 | 1429.3 | 1408.4..1516.7 | +0.1% | within spread | 1451.3 | 1482.7 | 1427.7 | 1430.7 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 18978.0 | 18712.6..19416.2 | 19032.7 | 18831.8..19918.9 | +0.3% | within spread | 19443.4 | 19362.8 | 19000.1 | 19030.2 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3827.2 | 3784.1..3905.1 | 3830.1 | 3771.2..3917.3 | +0.1% | within spread | 3952.5 | 3946.6 | 3835.8 | 3838.2 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1888.8 | 1870.0..1991.0 | 1886.4 | 1869.6..2022.8 | -0.1% | within spread | 1990.7 | 1935.4 | 1909.1 | 1890.1 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1072.2 | 1061.2..1220.6 | 1070.5 | 1060.7..1092.1 | -0.2% | within spread | 1112.4 | 1102.1 | 1075.3 | 1071.1 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1062.3 | 1055.3..1104.3 | 1066.9 | 1033.6..1122.9 | +0.4% | within spread | 1107.1 | 1127.7 | 1068.8 | 1070.2 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1071.5 | 1062.6..1083.5 | 1069.6 | 1060.2..1141.7 | -0.2% | within spread | 1096.8 | 1103.0 | 1072.1 | 1071.4 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1081.1 | 1061.3..1177.2 | 1069.9 | 1058.0..1085.6 | -1.0% | within spread | 1130.2 | 1092.2 | 1084.6 | 1070.6 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1275.6 | 1253.2..1452.8 | 1279.8 | 1268.1..1354.6 | +0.3% | within spread | 1305.4 | 1339.8 | 1274.1 | 1286.1 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1270.2 | 1249.2..1316.7 | 1273.6 | 1261.9..1307.1 | +0.3% | within spread | 1331.3 | 1388.8 | 1273.1 | 1285.3 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1275.5 | 1258.0..1354.8 | 1276.1 | 1264.2..1380.9 | +0.0% | within spread | 1309.2 | 1337.8 | 1276.3 | 1279.9 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1271.3 | 1265.2..1346.6 | 1279.5 | 1266.7..1312.5 | +0.6% | within spread | 1325.1 | 1307.6 | 1273.9 | 1283.1 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2550802.4 | 2456079.2..2641946.0 | 2532243.6 | 2466839.5..3727139.2 | -0.7% | within spread | 2728664.6 | 2866200.5 | 2574472.9 | 2536677.9 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 110582.6 | 107493.9..112452.4 | 108376.4 | 106840.0..114743.3 | -2.0% | within spread | 114307.4 | 112175.8 | 110627.1 | 108533.5 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 147284.6 | 144365.3..150530.0 | 147034.9 | 145325.7..151306.1 | -0.2% | within spread | 151019.5 | 150532.8 | 147791.5 | 147163.0 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 145798.3 | 143598.2..149333.1 | 146971.0 | 145071.3..178341.9 | +0.8% | within spread | 148940.0 | 150493.0 | 146041.2 | 147252.0 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 146462.8 | 143837.9..153635.6 | 147287.6 | 145342.9..151027.0 | +0.6% | within spread | 150108.1 | 153350.9 | 146864.0 | 147608.6 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 24875.9 | 24522.4..27462.9 | 24985.5 | 24636.5..25677.6 | +0.4% | within spread | 25657.8 | 25855.8 | 24933.4 | 25019.7 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24858.5 | 24514.4..26214.3 | 24887.5 | 24664.9..25645.7 | +0.1% | within spread | 26494.4 | 25231.6 | 24973.0 | 24888.6 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24935.8 | 24532.7..26544.3 | 25079.5 | 24682.9..25858.8 | +0.6% | within spread | 25226.1 | 25821.8 | 24947.4 | 25031.4 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3684426.5 | 3647213.7..4080528.5 | 3696579.0 | 3664628.4..4054063.2 | +0.3% | within spread | 3769099.5 | 3874997.4 | 3690409.6 | 3714469.0 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 272663.1 | 266635.5..275440.9 | 271750.2 | 270242.9..281845.3 | -0.3% | within spread | 277013.5 | 279876.6 | 272605.3 | 272942.2 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 886.7 | 881.4..936.3 | 876.9 | 853.5..956.9 | -1.1% | within spread | 912.0 | 928.6 | 887.2 | 877.5 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 909.1 | 897.7..953.8 | 890.3 | 877.4..922.4 | -2.1% | within spread | 960.7 | 934.6 | 916.5 | 893.2 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 530700.2 | 518955.7..566728.6 | 519083.4 | 512694.8..536744.7 | -2.2% | within spread | 545712.2 | 540655.1 | 531405.7 | 521995.6 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 67903.8 | 67146.0..72256.2 | 66688.4 | 65746.6..68381.5 | -1.8% | within spread | 70262.6 | 69163.2 | 68008.0 | 67027.1 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 143.2 | 141.6..145.7 | 143.6 | 142.4..147.3 | +0.3% | within spread | 145.9 | 148.6 | 143.3 | 143.9 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 143.7 | 142.6..146.3 | 144.1 | 141.3..148.1 | +0.3% | within spread | 147.2 | 148.3 | 144.0 | 144.5 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 491.8 | 482.9..503.0 | 493.8 | 487.2..524.5 | +0.4% | within spread | 505.4 | 513.3 | 492.6 | 495.3 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 18160.0 | 18029.8..18893.8 | 18287.5 | 18131.3..19514.7 | +0.7% | within spread | 18726.7 | 18711.6 | 18197.1 | 18295.6 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3059.1 | 3014.4..3256.6 | 3075.7 | 3038.2..3107.1 | +0.5% | within spread | 3160.7 | 3127.7 | 3056.9 | 3075.0 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1160.5 | 1150.5..1321.0 | 1162.2 | 1152.8..1228.5 | +0.1% | within spread | 1194.7 | 1203.6 | 1162.0 | 1163.2 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1516.3 | 1488.2..1564.0 | 1510.2 | 1483.8..1607.4 | -0.4% | within spread | 1566.4 | 1551.6 | 1518.0 | 1514.4 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1446.3 | 1431.2..1586.3 | 1447.9 | 1407.3..1557.0 | +0.1% | within spread | 1548.8 | 1520.1 | 1452.4 | 1455.4 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1457.9 | 1437.4..1598.7 | 1453.9 | 1441.1..1476.4 | -0.3% | within spread | 1496.0 | 1480.6 | 1463.7 | 1453.9 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1976.5 | 1952.9..2192.5 | 1971.9 | 1949.7..2252.6 | -0.2% | within spread | 2045.2 | 2015.6 | 1985.5 | 1973.0 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 488.3 | 480.4..502.7 | 486.6 | 480.9..521.2 | -0.4% | within spread | 502.7 | 509.3 | 488.8 | 486.3 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 487.3 | 483.8..544.3 | 486.1 | 474.0..511.9 | -0.3% | within spread | 532.2 | 529.8 | 490.6 | 490.0 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 490.8 | 480.3..559.3 | 486.4 | 479.4..520.0 | -0.9% | within spread | 520.5 | 501.8 | 491.6 | 486.7 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 483.8 | 480.3..566.1 | 485.7 | 481.1..491.0 | +0.4% | within spread | 506.5 | 501.0 | 483.8 | 487.2 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6149.7 | 6047.4..6920.2 | 6176.5 | 6046.2..6650.4 | +0.4% | within spread | 6460.0 | 6499.0 | 6176.4 | 6219.6 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2653.1 | 2618.7..2715.5 | 2639.5 | 2605.1..2822.4 | -0.5% | within spread | 2774.7 | 2725.3 | 2664.4 | 2642.2 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 919.9 | 898.2..946.0 | 909.0 | 902.6..941.8 | -1.2% | within spread | 993.8 | 983.5 | 924.9 | 914.5 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28617.5 | 27874.5..30358.4 | 27918.8 | 27576.3..30024.0 | -2.4% | within spread | 29537.4 | 28848.0 | 28607.2 | 27947.7 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4260.0 | 4180.4..4877.9 | 4193.1 | 4120.6..4484.8 | -1.6% | within spread | 4415.6 | 4362.2 | 4262.2 | 4201.2 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1291.5 | 1269.2..1538.0 | 1270.9 | 1258.9..1287.9 | -1.6% | within spread | 1353.9 | 1334.4 | 1296.0 | 1275.2 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 96.8 | 94.6..98.4 | 97.3 | 97.0..100.2 | +0.6% | within spread | 115.5 | 121.0 | 99.0 | 99.6 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 740.4 | 723.6..785.3 | 751.5 | 705.7..870.1 | +1.5% | within spread | 817.3 | 842.3 | 746.8 | 748.8 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 116.1 | 115.9..138.6 | 116.9 | 116.1..120.5 | +0.7% | within spread | 136.2 | 142.3 | 119.1 | 121.2 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 98.8 | 98.4..109.0 | 99.3 | 98.5..102.2 | +0.5% | within spread | 138.7 | 124.5 | 102.6 | 102.5 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 239.1 | 234.0..247.4 | 238.5 | 235.0..246.4 | -0.2% | within spread | 280.2 | 266.3 | 244.0 | 242.0 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 387.0 | 380.5..438.3 | 385.6 | 382.2..393.7 | -0.3% | within spread | 401.7 | 395.8 | 387.9 | 387.0 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 252.5 | 248.0..256.4 | 251.3 | 249.0..257.3 | -0.5% | within spread | 260.9 | 255.1 | 253.1 | 251.3 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 240.0 | 236.0..246.4 | 240.2 | 238.6..251.6 | +0.1% | within spread | 257.5 | 250.2 | 241.7 | 241.3 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 860.0 | 854.9..900.1 | 859.7 | 855.4..918.6 | -0.0% | within spread | 928.8 | 929.6 | 868.0 | 866.4 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 232.7 | 231.1..239.6 | 235.8 | 230.1..269.1 | +1.3% | within spread | 268.3 | 265.2 | 236.5 | 240.6 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 196.7 | 186.8..199.8 | 197.3 | 193.0..241.2 | +0.3% | within spread | 218.0 | 220.2 | 198.1 | 199.6 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2565.2 | 2524.8..2621.1 | 2541.9 | 2508.6..3068.5 | -0.9% | within spread | 2684.2 | 2721.5 | 2572.8 | 2552.3 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1020.2 | 1000.9..1043.0 | 1015.9 | 999.7..1244.3 | -0.4% | within spread | 1077.6 | 1080.5 | 1023.4 | 1025.2 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 982.1 | 965.3..1014.8 | 975.6 | 960.6..1195.4 | -0.7% | within spread | 1062.8 | 1031.7 | 988.2 | 981.6 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1125730.5 | 1073614.0..1368730.0 | 1124664.0 | 1077123.0..1249050.0 | -0.1% | within spread | 1199484.0 | 1315619.0 | 1133529.6 | 1155415.4 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 93019.0 | 43684.0..105590.0 | 67854.5 | 41736.0..105566.0 | -27.1% | within spread | 106944.5 | 114560.0 | 80333.0 | 78909.2 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 44951.5 | 42683.0..62025.0 | 45399.0 | 42983.0..50215.0 | +1.0% | within spread | 76677.5 | 53143.0 | 52329.2 | 46910.7 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7886.5 | 6608.0..8209.0 | 7833.0 | 6512.0..8077.0 | -0.7% | within spread | 8881.5 | 8552.0 | 8065.3 | 8063.8 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 99060984.0 | 97225186.0..103703779.0 | 98563579.5 | 96654516.0..101260428.0 | -0.5% | within spread | 100909948.5 | 100039125.0 | 99368625.4 | 98491656.6 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6799841.5 | 6685891.0..7514659.0 | 6850300.5 | 6730059.0..7158036.0 | +0.7% | within spread | 7188613.0 | 7452045.0 | 6843365.7 | 6870055.2 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 96592699.5 | 95109478.0..98037421.0 | 96319549.0 | 94534241.0..97950764.0 | -0.3% | within spread | 98166582.5 | 97116614.0 | 96736088.9 | 96263327.6 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6739399.5 | 6573464.0..7377202.0 | 6699387.0 | 6605444.0..6778425.0 | -0.6% | within spread | 7002937.5 | 7023321.0 | 6747865.7 | 6726460.6 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1178.8 | 1158.9..1257.1 | 1176.6 | 1165.9..1217.6 | -0.2% | within spread | 1236.1 | 1251.3 | 1190.8 | 1189.4 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10917.8 | 10754.0..11990.7 | 10884.9 | 10695.3..10994.4 | -0.3% | within spread | 11049.8 | 11027.8 | 10929.5 | 10875.1 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3083.6 | 3040.6..3545.1 | 3075.5 | 3043.9..3141.1 | -0.3% | within spread | 3193.0 | 3171.8 | 3088.5 | 3083.6 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2457.0 | 2417.7..2474.7 | 2457.7 | 2403.4..2517.9 | +0.0% | within spread | 2503.3 | 2516.4 | 2459.0 | 2465.6 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1172.6 | 1167.8..1220.1 | 1184.2 | 1163.9..1285.8 | +1.0% | within spread | 1218.8 | 1242.5 | 1182.9 | 1194.8 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10914.4 | 10767.2..10957.9 | 10813.9 | 10718.4..11034.9 | -0.9% | within spread | 11047.9 | 10946.7 | 10901.0 | 10821.7 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3096.7 | 3045.0..3196.5 | 3079.4 | 3056.7..3147.4 | -0.6% | within spread | 3217.1 | 3124.4 | 3101.5 | 3079.6 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2456.2 | 2433.0..2625.8 | 2470.2 | 2428.6..2543.6 | +0.6% | within spread | 2544.8 | 2599.5 | 2475.8 | 2482.8 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2044.2 | 2028.8..2361.1 | 1967.2 | 1962.0..2092.1 | -3.8% | within spread | 2348.2 | 2203.4 | 2108.5 | 2032.6 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28538.9 | 28148.8..32078.3 | 26875.7 | 26587.7..27301.0 | -5.8% | new faster | 29535.5 | 27727.5 | 28723.1 | 26914.5 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7313.4 | 7249.9..9059.5 | 7039.2 | 6935.7..7197.2 | -3.7% | new faster | 7429.1 | 7434.0 | 7316.1 | 7081.9 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12116.1 | 11815.6..12380.8 | 11937.5 | 11765.5..12295.9 | -1.5% | within spread | 12725.5 | 12478.1 | 12129.6 | 11997.7 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2094.5 | 2055.6..2270.4 | 2039.1 | 2021.4..2196.8 | -2.6% | within spread | 2155.5 | 2125.9 | 2097.6 | 2041.4 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 28604.4 | 28127.5..28794.5 | 26829.8 | 26757.8..27348.8 | -6.2% | new faster | 29376.9 | 27259.7 | 28617.7 | 26849.5 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7385.8 | 7258.4..7547.1 | 7071.7 | 6992.0..7685.0 | -4.3% | within spread | 7561.3 | 7266.7 | 7372.4 | 7098.4 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10615.4 | 10495.2..11854.0 | 10415.2 | 10235.3..10533.8 | -1.9% | within spread | 10749.9 | 10517.7 | 10611.1 | 10405.2 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1354698.5 | 1053515.0..1545209.0 | 1221564.0 | 1031690.0..1646748.0 | -9.8% | within spread | 1534740.0 | 1425199.0 | 449454.5 | 378510.2 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 473592.0 | 418936.0..621036.0 | 480834.5 | 434989.0..566555.0 | +1.5% | within spread | 672591.0 | 653421.5 | 117392.5 | 119775.9 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1299526.0 | 1032226.0..1652515.0 | 1234393.5 | 1065356.0..1627325.0 | -5.0% | within spread | 2292811.5 | 2198841.0 | 493621.5 | 456971.4 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 449493.5 | 405028.0..508397.0 | 476900.5 | 428278.0..521030.0 | +6.1% | within spread | 581737.5 | 700975.5 | 119472.4 | 132406.1 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 69483763.0 | 67626052.0..72998882.0 | 69642242.5 | 68445090.0..71962439.0 | +0.2% | within spread | 72204725.5 | 71789736.0 | 68163855.4 | 68695562.4 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 5499946.0 | 4554989.0..5633269.0 | 4770400.0 | 2900579.0..5578662.0 | -13.3% | within spread | 5955490.0 | 5872183.0 | 4619451.8 | 4172430.8 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 34843519.0 | 34206137.0..35700334.0 | 34987320.5 | 34325998.0..36331828.0 | +0.4% | within spread | 36028050.5 | 36409642.5 | 33853860.6 | 34220869.4 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3081002.0 | 2112551.0..3311299.0 | 2412188.5 | 1738151.0..2943027.0 | -21.7% | within spread | 3525830.5 | 3265264.0 | 2269500.3 | 1910813.9 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 797.8 | 771.2..809.4 | 795.3 | 788.9..822.4 | -0.3% | within spread | 849.2 | 833.0 | 801.4 | 800.2 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 798.5 | 778.4..812.5 | 797.5 | 793.2..860.6 | -0.1% | within spread | 820.2 | 835.4 | 802.4 | 806.4 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 787.5 | 780.3..806.1 | 792.9 | 787.0..914.4 | +0.7% | within spread | 808.0 | 818.0 | 787.6 | 793.7 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 811.3 | 789.4..873.1 | 801.0 | 789.4..852.9 | -1.3% | within spread | 847.0 | 834.2 | 826.3 | 801.7 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 799.6 | 785.3..906.0 | 790.8 | 781.7..805.4 | -1.1% | within spread | 859.3 | 848.7 | 807.7 | 798.9 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 794.6 | 784.7..856.5 | 793.3 | 779.8..817.0 | -0.2% | within spread | 840.0 | 850.9 | 799.4 | 803.1 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3518.6 | 3120.3..4812.1 | 3580.4 | 3180.1..4152.0 | +1.8% | within spread | 40873.3 | 41466.8 | 165.0 | 166.9 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 253.6 | 229.7..293.1 | 241.1 | 223.3..265.1 | -4.9% | within spread | 444.9 | 446.1 | 463.1 | 448.9 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 152.5 | 122.7..177.6 | 145.8 | 122.9..161.0 | -4.4% | within spread | 263.3 | 279.6 | 267.7 | 267.4 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 144.5 | 125.7..191.4 | 138.9 | 108.8..170.5 | -3.8% | within spread | 252.4 | 245.4 | 262.6 | 255.9 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 18070.2 | 16418.6..21180.2 | 19509.2 | 17600.1..21405.6 | +8.0% | within spread | 18070.2 | 19509.2 | 189.2 | 185.0 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 31922.5 | 25538.2..36495.7 | 33171.7 | 28265.2..36572.9 | +3.9% | within spread | 31922.5 | 33171.7 | 91.1 | 88.4 |
