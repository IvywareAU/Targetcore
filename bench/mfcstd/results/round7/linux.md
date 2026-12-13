Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=c65697d mc=423f3b8", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 7906576.5 | 6515246.2..9516463.3 | 7930637.9 | 6751290.3..8628860.8 | +0.3% | within spread | 15209468.1 | 12983790.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1141.1 | 1111.9..1416.3 | 1171.6 | 1139.0..1386.2 | +2.7% | within spread | 1357.6 | 1441.6 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7792.8 | 7529.9..10150.6 | 7083.0 | 6740.6..8832.1 | -9.1% | within spread | 8997.8 | 8947.1 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 410.1 | 399.2..509.9 | 415.0 | 402.9..519.1 | +1.2% | within spread | 491.6 | 552.7 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1419.8 | 1395.2..1786.9 | 1449.3 | 1404.0..1829.6 | +2.1% | within spread | 1555.4 | 1671.0 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 95.9 | 95.2..108.3 | 52.4 | 51.5..57.5 | -45.4% | new faster | 118.9 | 74.6 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 92.9 | 91.4..95.4 | 53.9 | 52.8..56.4 | -41.9% | new faster | 109.6 | 63.6 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 90.8 | 90.3..94.3 | 51.5 | 51.4..52.6 | -43.3% | new faster | 118.4 | 77.6 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 87.1 | 34.9..90.1 | 52.0 | 18.3..54.6 | -40.3% | within spread | 287.4 | 64.1 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 238581.4 | 232988.6..287622.4 | 239143.3 | 233676.7..265042.9 | +0.2% | within spread | 279919.3 | 262100.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 14869.4 | 14552.2..15269.0 | 14989.8 | 14405.2..15514.4 | +0.8% | within spread | 17005.3 | 16511.7 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 348.6 | 333.7..362.0 | 309.8 | 298.7..354.8 | -11.1% | within spread | 483.4 | 483.4 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 326.3 | 128.0..333.3 | 294.9 | 109.3..305.7 | -9.6% | within spread | 597.8 | 669.2 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 64.2 | 56.5..139.9 | 63.5 | 54.6..132.9 | -1.1% | within spread | 107.1 | 75.6 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 465.5 | 227.1..535.1 | 507.1 | 136.4..691.3 | +8.9% | within spread | 532.7 | 578.1 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 108.5 | 99.1..135.3 | 117.7 | 102.4..132.9 | +8.5% | within spread | 126.5 | 134.4 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1080.0 | 468.4..1107.8 | 1127.2 | 445.8..1271.0 | +4.4% | within spread | 1148.9 | 1169.3 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 82.0 | 81.5..84.3 | 37.0 | 36.0..40.6 | -54.9% | new faster | 94.0 | 48.8 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 69.3 | 67.5..126.8 | 27.8 | 27.4..34.8 | -59.8% | new faster | 112.3 | 55.4 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 77.1 | 67.2..100.1 | 72.9 | 57.9..96.1 | -5.4% | within spread | 94.3 | 101.2 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 688.6 | 338.3..757.1 | 786.6 | 237.1..904.3 | +14.2% | within spread | 759.8 | 826.8 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2483.4 | 2442.3..2558.8 | 2492.3 | 2357.8..2608.2 | +0.4% | within spread | 2946.5 | 3329.8 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2216.8 | 2135.9..3935.7 | 2241.7 | 2181.2..2729.2 | +1.1% | within spread | 3755.5 | 6314.6 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 197.1 | 195.3..350.7 | 237.5 | 213.8..398.0 | +20.5% | within spread | 250.6 | 348.3 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9546.0 | 9268.1..10705.0 | 2022.2 | 1983.3..2741.1 | -78.8% | new faster | 12289.6 | 2298.8 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 370.4 | 365.7..407.2 | 267.3 | 263.4..305.5 | -27.8% | new faster | 414.0 | 345.3 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 9.8 | 9.6..16.2 | 11.2 | 10.5..18.9 | +14.3% | within spread | 16.5 | 16.7 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1461127.9 | 1422303.4..1623635.7 | 290207.4 | 281855.7..358376.6 | -80.1% | new faster | 1620244.7 | 300695.7 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2681.2 | 2591.3..2847.3 | 1577.6 | 1475.0..1997.7 | -41.2% | new faster | 3093.1 | 2339.9 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 320.1 | 158.5..630.3 | 287.6 | 283.1..718.0 | -10.2% | within spread | 424.2 | 427.5 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 442.5 | 418.1..886.2 | 339.1 | 330.0..602.0 | -23.4% | within spread | 635.7 | 775.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 507.1 | 300.1..986.6 | 475.8 | 459.8..1464.2 | -6.2% | within spread | 930.3 | 1559.3 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 517.5 | 312.6..1015.8 | 411.7 | 402.4..727.6 | -20.4% | within spread | 842.7 | 866.3 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 31187.2 | 29942.0..36160.6 | 30542.6 | 29895.9..32388.6 | -2.1% | within spread | 32095.0 | 31786.8 | 31233.8 | 30809.4 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8322.6 | 8017.9..8823.0 | 8283.7 | 8061.1..8760.0 | -0.5% | within spread | 8839.2 | 8448.8 | 8366.2 | 8286.7 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 150.8 | 147.3..177.4 | 147.8 | 141.1..152.1 | -2.0% | within spread | 173.5 | 172.1 | 153.5 | 153.1 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 126.6 | 123.3..137.0 | 126.7 | 123.7..130.9 | +0.1% | within spread | 151.9 | 141.7 | 130.7 | 129.8 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 198.3 | 191.7..210.1 | 201.3 | 191.4..207.8 | +1.5% | within spread | 222.2 | 233.8 | 203.2 | 205.3 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 169.4 | 164.9..197.7 | 169.8 | 164.8..177.2 | +0.2% | within spread | 187.1 | 188.1 | 171.9 | 174.6 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 13007.8 | 12579.0..13552.3 | 12908.1 | 12411.9..13077.3 | -0.8% | within spread | 13689.8 | 13670.9 | 13086.0 | 12948.9 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2673572.9 | 2617744.5..2844314.5 | 2678122.8 | 2598081.2..2796090.0 | +0.2% | within spread | 2798325.2 | 2753304.5 | 2679538.8 | 2671086.7 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 367224.0 | 359488.6..406478.8 | 369533.2 | 355564.9..380040.7 | +0.6% | within spread | 377427.1 | 381769.9 | 367697.2 | 371432.9 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 50100.6 | 48955.7..52971.6 | 49881.1 | 48036.2..50974.0 | -0.4% | within spread | 53412.7 | 51683.0 | 50526.8 | 49856.6 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13673.5 | 13390.6..14687.2 | 13648.4 | 13289.0..14863.6 | -0.2% | within spread | 14174.0 | 14496.7 | 13789.4 | 13712.7 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 128615.0 | 124686.6..137188.4 | 125074.3 | 122965.8..130968.7 | -2.8% | within spread | 133727.8 | 134139.2 | 129031.2 | 126556.4 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 36614.6 | 35748.1..39242.7 | 36145.8 | 34687.0..39708.2 | -1.3% | within spread | 38149.2 | 36613.1 | 36668.4 | 36066.7 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3051.2 | 2930.9..3150.9 | 3087.9 | 2932.8..3319.3 | +1.2% | within spread | 3219.1 | 3244.1 | 3066.7 | 3100.2 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6470899.5 | 6206951.3..6734989.7 | 6538917.7 | 6312658.0..6858986.7 | +1.1% | within spread | 6727014.0 | 6781962.8 | 6491847.2 | 6550548.6 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 401692.9 | 383986.1..420754.1 | 401825.9 | 386091.7..412532.8 | +0.0% | within spread | 413853.0 | 414758.6 | 400709.5 | 403980.6 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1445.7 | 1387.5..1460.0 | 1429.3 | 1388.4..1626.4 | -1.1% | within spread | 1467.1 | 1494.1 | 1447.0 | 1443.1 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 19090.0 | 18416.4..19954.3 | 18912.3 | 18732.1..21942.4 | -0.9% | within spread | 19565.7 | 19830.7 | 19132.8 | 18945.0 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3877.7 | 3710.9..4050.5 | 3816.9 | 3708.9..3955.9 | -1.6% | within spread | 4046.5 | 3883.5 | 3888.1 | 3820.1 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1902.7 | 1855.4..1963.2 | 1892.8 | 1843.4..2064.2 | -0.5% | within spread | 1941.4 | 1959.0 | 1897.8 | 1894.1 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1078.9 | 1048.4..1105.0 | 1081.7 | 1044.1..1400.1 | +0.3% | within spread | 1117.4 | 1120.0 | 1086.3 | 1080.6 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1083.5 | 1031.8..1271.3 | 1063.1 | 1015.3..1159.8 | -1.9% | within spread | 1145.4 | 1111.6 | 1084.2 | 1061.5 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1084.0 | 1040.1..1144.3 | 1067.3 | 1030.2..1094.4 | -1.5% | within spread | 1135.3 | 1102.1 | 1090.7 | 1070.8 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1074.8 | 1043.0..1113.9 | 1089.3 | 1053.9..1192.6 | +1.3% | within spread | 1119.4 | 1176.6 | 1081.8 | 1096.9 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1281.6 | 1249.7..1306.5 | 1277.5 | 1238.9..1422.6 | -0.3% | within spread | 1318.9 | 1307.3 | 1280.1 | 1278.6 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1283.6 | 1232.7..1478.1 | 1273.8 | 1257.7..1365.7 | -0.8% | within spread | 1370.9 | 1320.4 | 1295.7 | 1273.7 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1288.4 | 1231.2..1358.2 | 1278.6 | 1235.1..1316.9 | -0.8% | within spread | 1329.3 | 1324.7 | 1287.4 | 1280.7 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1280.5 | 1237.2..1337.3 | 1301.5 | 1256.2..1525.8 | +1.6% | within spread | 1321.8 | 1352.0 | 1280.8 | 1306.9 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2547408.9 | 2472362.0..4152852.5 | 2514931.8 | 2419784.0..3452424.8 | -1.3% | within spread | 2659360.5 | 2689407.5 | 2550422.1 | 2528627.2 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 111292.0 | 104733.5..138873.9 | 108196.3 | 106749.9..127858.3 | -2.8% | within spread | 114390.3 | 114639.7 | 111546.1 | 109109.8 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 148110.4 | 143058.3..154521.8 | 147773.4 | 142474.6..156021.2 | -0.2% | within spread | 153736.0 | 151951.6 | 148890.4 | 147880.7 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 147306.1 | 141768.7..152084.1 | 147079.0 | 141685.6..170217.0 | -0.2% | within spread | 150554.9 | 150948.0 | 147721.8 | 147411.4 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 147411.9 | 140242.0..164143.5 | 147342.9 | 140453.5..154044.0 | -0.0% | within spread | 151454.3 | 151408.6 | 147468.0 | 147975.3 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 25145.7 | 23901.9..26379.1 | 25075.4 | 24224.8..25537.8 | -0.3% | within spread | 26315.8 | 25769.4 | 25315.6 | 25140.1 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24983.1 | 23947.7..28133.8 | 25106.2 | 24428.5..25586.1 | +0.5% | within spread | 26566.1 | 25760.3 | 25169.9 | 25088.8 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24985.7 | 24099.3..29984.9 | 25084.2 | 24723.2..25738.2 | +0.4% | within spread | 26182.7 | 25675.9 | 25140.5 | 25321.6 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3710203.8 | 3558836.6..3900838.2 | 3680653.0 | 3588675.3..3845826.2 | -0.8% | within spread | 3865671.9 | 3759037.5 | 3742892.4 | 3681457.8 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 277787.3 | 262956.1..297306.4 | 276807.6 | 267226.6..295541.7 | -0.4% | within spread | 284238.1 | 286490.9 | 276789.0 | 280834.2 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 899.6 | 866.0..934.2 | 865.1 | 849.5..910.2 | -3.8% | within spread | 923.1 | 906.9 | 903.6 | 868.3 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 920.7 | 885.3..1089.1 | 888.9 | 860.7..930.2 | -3.5% | within spread | 937.6 | 910.7 | 921.8 | 887.4 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 530454.4 | 512919.2..547066.2 | 521178.1 | 504337.8..540477.8 | -1.7% | within spread | 542470.9 | 539538.9 | 528950.4 | 521475.9 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 68535.5 | 65721.1..70387.4 | 66115.9 | 63622.8..70432.1 | -3.5% | within spread | 70886.4 | 68459.0 | 68556.1 | 66209.8 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 143.5 | 141.3..148.2 | 143.8 | 141.7..147.8 | +0.2% | within spread | 148.8 | 148.7 | 143.8 | 143.8 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 143.4 | 140.3..168.0 | 143.5 | 138.1..151.7 | +0.1% | within spread | 147.7 | 146.8 | 143.5 | 143.8 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 497.7 | 473.1..511.5 | 491.7 | 479.4..534.8 | -1.2% | within spread | 523.6 | 506.9 | 498.2 | 492.5 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 18627.2 | 17586.3..19129.0 | 18157.6 | 17727.7..18745.9 | -2.5% | within spread | 19160.8 | 18303.3 | 18705.9 | 18152.6 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3048.5 | 2967.3..3273.1 | 3061.0 | 2999.2..3297.6 | +0.4% | within spread | 3134.6 | 3309.2 | 3051.2 | 3076.8 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1165.9 | 1126.6..1221.8 | 1166.4 | 1129.3..1222.0 | +0.0% | within spread | 1208.9 | 1187.7 | 1175.4 | 1166.6 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1517.0 | 1445.3..1563.4 | 1512.9 | 1478.4..1615.9 | -0.3% | within spread | 1564.6 | 1644.6 | 1515.9 | 1538.9 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1462.0 | 1407.7..1530.0 | 1434.6 | 1406.2..1624.5 | -1.9% | within spread | 1564.9 | 1504.2 | 1469.1 | 1438.0 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1459.9 | 1404.3..1507.5 | 1457.4 | 1410.0..1657.3 | -0.2% | within spread | 1529.1 | 1532.9 | 1471.1 | 1467.2 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1970.9 | 1930.5..2055.4 | 1970.2 | 1920.2..2118.8 | -0.0% | within spread | 2030.5 | 2028.2 | 1993.6 | 1969.2 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 495.1 | 478.5..504.1 | 488.2 | 479.4..529.9 | -1.4% | within spread | 515.3 | 505.9 | 495.6 | 492.0 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 485.5 | 475.1..515.5 | 483.0 | 460.6..496.9 | -0.5% | within spread | 516.3 | 530.0 | 489.9 | 485.3 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 489.7 | 471.5..510.6 | 490.4 | 480.4..536.5 | +0.2% | within spread | 507.9 | 520.7 | 491.2 | 495.0 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 486.0 | 472.9..506.5 | 485.5 | 470.9..508.2 | -0.1% | within spread | 497.2 | 502.5 | 488.2 | 485.0 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6317.0 | 6056.6..6947.7 | 6228.1 | 6103.2..6329.4 | -1.4% | within spread | 6733.6 | 6496.9 | 6378.4 | 6250.7 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2686.1 | 2583.4..2915.6 | 2670.1 | 2574.6..2737.1 | -0.6% | within spread | 2780.4 | 2840.3 | 2700.6 | 2687.6 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 936.8 | 908.0..959.3 | 923.0 | 901.6..1003.5 | -1.5% | within spread | 1026.0 | 993.7 | 940.5 | 931.0 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28796.6 | 27866.2..30514.0 | 27942.7 | 26784.0..29331.4 | -3.0% | within spread | 30706.2 | 28911.9 | 29006.1 | 27934.6 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4310.4 | 4119.5..4400.6 | 4183.5 | 4127.8..4574.7 | -2.9% | within spread | 4487.6 | 4313.0 | 4318.7 | 4187.9 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1301.6 | 1251.6..1338.1 | 1270.8 | 1244.5..1366.1 | -2.4% | within spread | 1347.3 | 1365.5 | 1303.6 | 1276.9 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 98.3 | 96.8..101.7 | 97.7 | 95.0..109.2 | -0.6% | within spread | 134.2 | 115.6 | 102.9 | 101.0 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 737.4 | 691.2..882.1 | 713.7 | 677.7..800.5 | -3.2% | within spread | 790.0 | 776.2 | 730.5 | 714.6 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 116.1 | 113.3..119.5 | 116.9 | 113.6..129.3 | +0.7% | within spread | 131.1 | 137.6 | 118.3 | 119.1 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 98.5 | 96.2..103.3 | 98.0 | 96.5..107.6 | -0.5% | within spread | 125.1 | 117.0 | 102.1 | 102.2 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 241.9 | 233.9..248.9 | 245.6 | 230.2..264.7 | +1.5% | within spread | 272.4 | 278.3 | 245.1 | 248.7 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 389.1 | 374.1..413.8 | 386.1 | 378.0..396.4 | -0.8% | within spread | 407.4 | 402.9 | 391.5 | 388.7 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 251.4 | 243.7..257.6 | 252.0 | 248.2..261.3 | +0.3% | within spread | 256.0 | 262.3 | 251.3 | 253.4 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 242.3 | 233.9..251.1 | 245.4 | 236.4..260.1 | +1.3% | within spread | 250.6 | 257.7 | 244.6 | 245.6 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 864.6 | 839.1..1047.3 | 872.7 | 840.6..913.5 | +0.9% | within spread | 936.6 | 925.0 | 875.3 | 874.7 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 233.6 | 227.2..248.0 | 241.0 | 225.3..275.3 | +3.2% | within spread | 262.7 | 272.5 | 239.3 | 241.7 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 196.3 | 184.4..206.1 | 198.4 | 188.2..228.7 | +1.1% | within spread | 221.9 | 219.1 | 199.2 | 201.8 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2595.6 | 2466.3..2714.8 | 2565.0 | 2472.7..2853.8 | -1.2% | within spread | 2673.8 | 2667.8 | 2594.9 | 2567.8 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1020.4 | 990.7..1090.2 | 1031.2 | 993.0..1147.6 | +1.1% | within spread | 1073.2 | 1090.5 | 1029.2 | 1034.0 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 972.0 | 952.7..1049.2 | 992.8 | 949.0..1105.1 | +2.1% | within spread | 1029.0 | 1045.9 | 983.8 | 994.2 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1103991.5 | 1086561.0..1136965.0 | 1079554.0 | 1016403.0..1413066.0 | -2.2% | within spread | 1146929.0 | 1179663.0 | 1108549.8 | 1096598.4 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 92955.0 | 42665.0..96886.0 | 89492.5 | 41793.0..94466.0 | -3.7% | within spread | 117706.5 | 114123.0 | 81118.3 | 72205.6 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 44067.5 | 42437.0..54999.0 | 43883.5 | 42138.0..49891.0 | -0.4% | within spread | 45140.5 | 55432.5 | 44827.9 | 45662.8 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7878.5 | 6575.0..7994.0 | 7737.0 | 6655.0..10820.0 | -1.8% | within spread | 23169.5 | 8318.5 | 9252.0 | 7905.5 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 98411442.5 | 95158066.0..101474817.0 | 97348856.5 | 94570377.0..104011861.0 | -1.1% | within spread | 101448382.0 | 98531902.5 | 98598928.1 | 97448432.1 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6856370.0 | 6653354.0..7371699.0 | 6781086.5 | 6668481.0..9314961.0 | -1.1% | within spread | 7359237.0 | 7485472.0 | 6923645.9 | 6853315.1 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 97378869.0 | 92489535.0..99094131.0 | 97227325.0 | 93691772.0..100864969.0 | -0.2% | within spread | 99529951.5 | 98574145.0 | 96961342.7 | 97068450.0 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6744037.0 | 6553686.0..7027247.0 | 6675706.5 | 6509957.0..7321839.0 | -1.0% | within spread | 7100422.0 | 6879522.5 | 6774487.3 | 6695295.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1197.9 | 1166.4..1245.2 | 1208.4 | 1142.0..1281.5 | +0.9% | within spread | 1226.3 | 1265.4 | 1200.6 | 1229.7 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10939.0 | 10538.6..11241.0 | 10977.2 | 10387.2..11351.0 | +0.3% | within spread | 11126.2 | 11214.7 | 10948.6 | 10996.1 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3132.8 | 3046.1..3205.7 | 3102.7 | 3003.7..3320.7 | -1.0% | within spread | 3185.0 | 3263.8 | 3134.4 | 3139.7 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2459.2 | 2406.0..2582.8 | 2459.9 | 2347.6..2597.8 | +0.0% | within spread | 2543.3 | 2552.1 | 2470.7 | 2457.0 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1184.3 | 1162.0..1276.4 | 1191.1 | 1144.7..1250.1 | +0.6% | within spread | 1231.3 | 1233.9 | 1193.7 | 1192.8 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10925.4 | 10479.5..11640.5 | 10824.4 | 10507.8..11152.2 | -0.9% | within spread | 11068.9 | 11022.5 | 10918.6 | 10898.7 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3080.9 | 2981.7..3229.0 | 3094.5 | 2982.8..3520.5 | +0.4% | within spread | 3143.8 | 3126.5 | 3076.0 | 3088.5 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2441.0 | 2347.9..2514.9 | 2457.7 | 2339.1..2602.7 | +0.7% | within spread | 2497.2 | 2506.2 | 2444.6 | 2456.4 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2035.5 | 2023.7..2170.1 | 2004.4 | 1912.7..2145.1 | -1.5% | within spread | 2282.2 | 2295.8 | 2120.4 | 2066.2 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28763.1 | 28084.7..30194.0 | 27110.4 | 26023.1..28732.1 | -5.7% | within spread | 29902.7 | 27688.5 | 28916.9 | 27081.2 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7453.9 | 7271.4..7560.9 | 7084.8 | 6958.5..7697.0 | -5.0% | within spread | 7714.6 | 7400.7 | 7473.9 | 7091.4 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12044.3 | 11615.7..12445.4 | 11953.4 | 11641.0..12622.6 | -0.8% | within spread | 12433.3 | 12259.8 | 12105.7 | 11961.1 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2089.2 | 2042.4..2317.1 | 2048.4 | 1976.9..2230.0 | -2.0% | within spread | 2169.8 | 2139.7 | 2100.8 | 2034.4 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 28760.1 | 27533.0..31093.3 | 26923.1 | 25895.0..31748.0 | -6.4% | within spread | 29059.2 | 27498.6 | 28765.9 | 26975.2 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7415.7 | 7143.7..7573.3 | 7057.3 | 6846.2..7689.3 | -4.8% | within spread | 7491.1 | 7182.9 | 7412.0 | 7068.1 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10463.0 | 10223.0..10783.9 | 10406.5 | 10011.3..10975.7 | -0.5% | within spread | 10629.4 | 10599.9 | 10478.5 | 10395.7 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1309474.0 | 1101812.0..1596185.0 | 1223048.0 | 1046155.0..1672243.0 | -6.6% | within spread | 1502309.0 | 1506088.0 | 407408.1 | 386879.6 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 478062.5 | 416352.0..563492.0 | 461569.0 | 383661.0..728700.0 | -3.5% | within spread | 646944.5 | 710039.0 | 114380.3 | 112546.9 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1166392.0 | 939669.0..1564198.0 | 1177598.5 | 936260.0..1749973.0 | +1.0% | within spread | 1320843.5 | 1315908.0 | 388394.4 | 372167.1 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 448735.0 | 401089.0..537995.0 | 451158.0 | 363824.0..789792.0 | +0.5% | within spread | 559796.0 | 564816.0 | 118784.2 | 124297.5 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 69464701.5 | 65810030.0..90309127.0 | 69255976.0 | 66328334.0..76106177.0 | -0.3% | within spread | 74289179.5 | 70967423.0 | 68340941.4 | 68358943.0 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4936219.5 | 4151271.0..5446229.0 | 5246193.0 | 3044929.0..5767019.0 | +6.3% | within spread | 5687652.5 | 5694010.5 | 4320033.5 | 4388268.9 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 34677371.0 | 32375500.0..36157921.0 | 35450902.0 | 32524429.0..36417548.0 | +2.2% | within spread | 36072601.5 | 37312906.5 | 33757875.6 | 34770820.1 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 2872968.0 | 1678187.0..3081805.0 | 2906839.5 | 1641581.0..3026968.0 | +1.2% | within spread | 3262432.0 | 3189060.5 | 2161576.0 | 2118147.4 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 806.6 | 789.5..841.2 | 810.8 | 759.9..834.7 | +0.5% | within spread | 854.4 | 822.1 | 808.8 | 811.6 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 795.6 | 782.2..845.3 | 814.2 | 768.1..842.0 | +2.3% | within spread | 828.8 | 839.1 | 798.6 | 815.4 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 790.2 | 753.8..881.4 | 794.8 | 761.0..835.6 | +0.6% | within spread | 816.1 | 814.7 | 795.1 | 796.9 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 802.0 | 755.2..819.9 | 804.7 | 768.8..853.5 | +0.3% | within spread | 842.2 | 851.5 | 809.5 | 808.2 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 788.1 | 769.3..814.5 | 796.3 | 766.5..853.1 | +1.0% | within spread | 824.9 | 816.7 | 794.7 | 797.7 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 785.4 | 749.7..814.9 | 788.2 | 749.1..843.2 | +0.4% | within spread | 812.7 | 817.5 | 785.8 | 791.7 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3674.1 | 3342.5..6762.7 | 3742.6 | 3371.0..8324.0 | +1.9% | within spread | 41095.3 | 41339.0 | 166.8 | 166.5 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 267.4 | 223.4..296.3 | 253.1 | 182.9..336.0 | -5.4% | within spread | 521.8 | 449.2 | 505.9 | 470.4 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 159.5 | 123.7..185.3 | 148.5 | 135.8..248.0 | -6.9% | within spread | 258.2 | 282.2 | 288.8 | 275.1 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 145.8 | 122.4..157.4 | 141.4 | 129.1..165.3 | -3.0% | within spread | 246.4 | 247.6 | 269.0 | 260.1 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 18561.5 | 10467.6..20419.0 | 16830.8 | 8737.6..19879.7 | -9.3% | within spread | 18561.5 | 16830.8 | 189.6 | 195.8 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 32131.1 | 16309.4..36087.2 | 28318.4 | 17255.1..37165.4 | -11.9% | within spread | 32131.1 | 28318.4 | 97.6 | 96.4 |
