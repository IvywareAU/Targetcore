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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8573645.0 | 7455354.9..11220648.7 | 7637329.0 | 7351449.5..11910348.9 | -10.9% | within spread | 24793476.6 | 15600871.7 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1113.5 | 1092.9..1121.1 | 1119.0 | 1090.9..1249.7 | +0.5% | within spread | 2627.5 | 1308.5 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7565.9 | 7079.5..8208.7 | 6867.9 | 6684.4..7605.4 | -9.2% | within spread | 9203.4 | 7936.6 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 399.6 | 390.1..407.7 | 405.8 | 391.7..442.7 | +1.5% | within spread | 641.2 | 465.2 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1387.5 | 1365.8..1406.7 | 1399.1 | 1381.7..1527.7 | +0.8% | within spread | 1561.3 | 1554.1 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 93.1 | 91.7..95.2 | 50.8 | 49.8..52.3 | -45.4% | new faster | 125.1 | 83.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 91.2 | 88.8..92.6 | 52.0 | 50.0..54.4 | -43.0% | new faster | 95.5 | 55.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 89.8 | 86.2..91.8 | 50.4 | 49.2..51.6 | -43.9% | new faster | 144.3 | 80.6 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 86.3 | 34.3..134.0 | 51.2 | 17.9..104.1 | -40.7% | within spread | 223.6 | 167.5 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 231184.2 | 228745.7..233677.5 | 230276.1 | 229694.1..237461.2 | -0.4% | within spread | 248200.5 | 248613.9 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 14797.4 | 13519.9..15272.3 | 14601.3 | 14285.8..14999.9 | -1.3% | within spread | 15834.7 | 16359.6 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 335.1 | 316.7..350.8 | 296.7 | 287.1..312.3 | -11.5% | new faster | 496.2 | 414.0 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 322.5 | 125.2..501.4 | 288.2 | 107.5..595.9 | -10.6% | within spread | 619.3 | 713.5 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 59.8 | 50.2..144.2 | 64.8 | 49.7..113.0 | +8.4% | within spread | 216.6 | 143.1 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 478.2 | 469.7..484.1 | 509.7 | 487.3..551.2 | +6.6% | new SLOWER | 573.5 | 580.1 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 106.4 | 92.1..118.2 | 103.9 | 101.6..124.1 | -2.3% | within spread | 124.0 | 126.8 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1102.3 | 1074.3..1135.3 | 1136.1 | 1107.7..1163.8 | +3.1% | within spread | 1163.3 | 1188.2 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 80.5 | 79.5..82.7 | 36.7 | 35.9..37.7 | -54.4% | new faster | 122.9 | 56.6 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 68.2 | 66.0..84.7 | 27.5 | 26.6..42.6 | -59.6% | new faster | 348.3 | 91.8 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 67.8 | 55.2..76.2 | 71.2 | 63.2..89.8 | +5.0% | within spread | 90.5 | 90.8 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 705.9 | 683.5..729.9 | 785.4 | 762.4..826.4 | +11.3% | new SLOWER | 745.1 | 825.6 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2410.9 | 2345.6..2549.9 | 2348.1 | 2308.1..2416.6 | -2.6% | within spread | 3665.5 | 3980.3 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2298.5 | 2153.6..2810.6 | 2201.6 | 2101.7..3313.3 | -4.2% | within spread | 13142.7 | 4973.5 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 198.9 | 191.6..412.7 | 273.9 | 208.4..409.3 | +37.7% | within spread | 346.5 | 455.9 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9662.5 | 9029.5..10416.1 | 1938.4 | 1892.0..2077.3 | -79.9% | new faster | 10642.9 | 2207.6 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 365.0 | 355.9..386.6 | 265.6 | 260.1..296.6 | -27.2% | new faster | 422.8 | 355.2 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 9.8 | 9.6..21.1 | 13.3 | 10.5..22.0 | +35.9% | within spread | 21.2 | 37.9 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1432476.2 | 1395825.6..1586242.3 | 280431.0 | 271962.1..294042.5 | -80.4% | new faster | 1548495.9 | 304712.4 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2631.0 | 2531.2..2806.7 | 1545.7 | 1475.8..1839.3 | -41.2% | new faster | 3076.4 | 1984.5 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 327.2 | 305.5..1119.1 | 286.5 | 270.4..614.4 | -12.5% | within spread | 895.8 | 874.4 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 507.9 | 426.1..1019.1 | 588.7 | 332.2..1197.4 | +15.9% | within spread | 863.3 | 1300.4 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 743.7 | 482.1..1609.3 | 469.5 | 447.3..1341.1 | -36.9% | within spread | 2230.2 | 1966.8 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 583.1 | 479.2..1260.4 | 715.1 | 402.9..1364.7 | +22.6% | within spread | 1092.5 | 1100.5 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 30160.5 | 29208.0..33230.8 | 29570.5 | 29470.3..30541.2 | -2.0% | within spread | 31463.2 | 31359.6 | 30266.3 | 29749.7 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8123.7 | 8030.4..8298.6 | 8066.0 | 8012.5..8814.5 | -0.7% | within spread | 8681.6 | 8442.7 | 8202.5 | 8102.1 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 147.2 | 143.4..151.8 | 144.5 | 141.1..151.8 | -1.8% | within spread | 170.7 | 163.4 | 152.6 | 148.1 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 125.1 | 120.7..132.9 | 124.8 | 121.0..128.5 | -0.2% | within spread | 156.2 | 142.1 | 130.5 | 128.6 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 196.4 | 187.7..215.5 | 197.1 | 189.5..205.0 | +0.4% | within spread | 221.3 | 219.0 | 198.4 | 202.6 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 165.7 | 161.3..177.9 | 165.8 | 161.3..175.9 | +0.1% | within spread | 186.2 | 186.7 | 170.5 | 169.7 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 12420.8 | 12256.3..13193.7 | 12273.3 | 12125.7..13918.1 | -1.2% | within spread | 13131.3 | 12702.6 | 12507.4 | 12288.6 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2558335.8 | 2516708.5..2913632.5 | 2554820.8 | 2527127.0..2887536.8 | -0.1% | within spread | 2715150.0 | 2688121.8 | 2580942.8 | 2565083.6 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 356723.8 | 351350.1..362826.3 | 358720.1 | 353405.5..363092.7 | +0.6% | within spread | 369500.9 | 369951.4 | 356847.1 | 358302.8 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 48711.7 | 48371.4..52181.4 | 48436.3 | 47950.3..49111.5 | -0.6% | within spread | 50104.1 | 49711.8 | 48685.2 | 48627.2 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13196.5 | 12911.6..14474.2 | 13053.5 | 12904.0..14658.6 | -1.1% | within spread | 14186.3 | 14395.8 | 13458.7 | 13266.8 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 123299.5 | 122622.7..133625.9 | 122452.1 | 121507.4..124925.7 | -0.7% | within spread | 126753.6 | 125862.5 | 123911.6 | 122379.1 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 35026.3 | 34815.7..39423.6 | 35112.2 | 34650.2..39412.4 | +0.2% | within spread | 36874.9 | 36376.8 | 35285.7 | 35190.5 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 2975.2 | 2908.5..3006.2 | 2993.5 | 2960.5..3170.6 | +0.6% | within spread | 3105.9 | 3246.9 | 2976.9 | 3009.5 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6364656.5 | 6177606.3..6549876.3 | 6312422.3 | 6253972.7..6575631.3 | -0.8% | within spread | 6557571.8 | 6562183.0 | 6370630.4 | 6316369.7 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 387823.4 | 375286.6..391815.1 | 384696.3 | 383261.5..398913.7 | -0.8% | within spread | 407329.0 | 403973.9 | 388542.3 | 386450.0 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1391.7 | 1369.7..1461.1 | 1387.2 | 1369.7..1492.4 | -0.3% | within spread | 1460.0 | 1456.5 | 1396.9 | 1389.4 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 18476.3 | 18214.4..18995.6 | 18654.9 | 18497.6..19191.5 | +1.0% | within spread | 19281.7 | 19168.0 | 18467.3 | 18645.6 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3735.0 | 3702.6..3821.6 | 3733.3 | 3687.0..3786.5 | -0.0% | within spread | 3836.8 | 3873.8 | 3741.0 | 3743.4 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1847.5 | 1824.4..1879.9 | 1841.1 | 1826.6..1906.9 | -0.3% | within spread | 1948.3 | 1923.8 | 1850.6 | 1847.9 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1053.0 | 1033.2..1128.6 | 1037.0 | 1027.9..1149.4 | -1.5% | within spread | 1102.3 | 1085.8 | 1057.1 | 1040.7 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1053.3 | 1013.3..1067.2 | 1031.0 | 1017.4..1058.9 | -2.1% | within spread | 1122.2 | 1090.6 | 1057.7 | 1039.0 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1052.6 | 1030.3..1080.1 | 1041.8 | 1031.9..1262.7 | -1.0% | within spread | 1103.7 | 1099.6 | 1055.2 | 1047.0 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1055.4 | 1036.7..1073.6 | 1042.8 | 1030.6..1055.5 | -1.2% | within spread | 1096.1 | 1087.9 | 1057.0 | 1046.0 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1249.3 | 1233.1..1278.9 | 1250.8 | 1231.6..1271.7 | +0.1% | within spread | 1299.3 | 1304.5 | 1248.1 | 1254.3 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1252.6 | 1215.9..1280.9 | 1240.4 | 1228.0..1281.1 | -1.0% | within spread | 1315.8 | 1294.2 | 1259.3 | 1244.7 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1258.6 | 1229.7..1364.0 | 1244.6 | 1234.2..1425.3 | -1.1% | within spread | 1293.4 | 1289.7 | 1254.9 | 1250.6 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1255.0 | 1233.4..1343.7 | 1257.1 | 1241.6..1294.0 | +0.2% | within spread | 1293.2 | 1301.6 | 1255.2 | 1256.5 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2454758.5 | 2425026.5..2535308.2 | 2461870.4 | 2358216.8..2550698.5 | +0.3% | within spread | 2685401.2 | 2657839.2 | 2469292.1 | 2473476.6 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 107661.8 | 104384.8..117034.1 | 106161.5 | 104618.2..108126.1 | -1.4% | within spread | 112355.2 | 113215.1 | 107619.6 | 106898.2 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 143609.0 | 139750.6..154877.5 | 143361.4 | 142158.2..147431.6 | -0.2% | within spread | 150730.3 | 148664.7 | 144875.4 | 143757.3 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 144169.9 | 141054.3..152168.4 | 145750.7 | 142303.2..148568.9 | +1.1% | within spread | 149165.6 | 153176.5 | 144067.9 | 145845.3 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 144379.3 | 140441.6..150253.0 | 145734.6 | 141683.8..150401.7 | +0.9% | within spread | 150218.7 | 149668.3 | 144669.7 | 145974.0 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 24507.2 | 23984.8..25873.9 | 24270.5 | 24026.0..25195.5 | -1.0% | within spread | 25531.1 | 25084.4 | 24510.6 | 24293.5 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24336.2 | 24020.3..24950.0 | 24500.1 | 24024.8..25232.5 | +0.7% | within spread | 25110.0 | 25285.3 | 24501.5 | 24466.1 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24360.2 | 24012.3..24888.4 | 24535.2 | 24006.2..25499.6 | +0.7% | within spread | 25243.1 | 25596.8 | 24412.2 | 24632.3 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3592094.5 | 3564667.2..3766954.3 | 3601977.3 | 3577114.9..4101312.2 | +0.3% | within spread | 3710878.0 | 3724161.1 | 3600456.6 | 3613227.0 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 265841.1 | 261193.7..269759.7 | 266369.0 | 263530.0..268901.3 | +0.2% | within spread | 273118.1 | 275530.1 | 265874.3 | 266624.6 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 871.4 | 851.8..888.4 | 847.8 | 841.7..868.1 | -2.7% | within spread | 892.9 | 872.4 | 878.5 | 854.1 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 898.2 | 876.1..921.1 | 868.0 | 857.4..934.6 | -3.4% | within spread | 941.1 | 908.1 | 900.6 | 870.7 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 522404.8 | 511177.8..567199.4 | 506917.3 | 502551.0..545717.7 | -3.0% | within spread | 540597.5 | 526979.1 | 522514.8 | 506936.8 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 66607.7 | 65183.2..68072.3 | 64862.4 | 63537.4..66105.2 | -2.6% | within spread | 69180.3 | 67157.4 | 66869.1 | 65306.1 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 140.7 | 138.4..149.1 | 141.9 | 139.6..148.4 | +0.9% | within spread | 148.5 | 151.0 | 141.3 | 142.0 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 141.1 | 138.4..147.3 | 143.2 | 139.1..147.3 | +1.5% | within spread | 148.6 | 149.0 | 141.3 | 143.3 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 480.5 | 472.8..534.4 | 476.6 | 471.6..485.0 | -0.8% | within spread | 500.0 | 497.3 | 481.8 | 479.4 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 17784.9 | 17405.3..18051.8 | 17853.3 | 17634.5..18446.6 | +0.4% | within spread | 18538.5 | 18537.5 | 17915.5 | 17871.9 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3000.6 | 2956.7..3066.4 | 3003.2 | 2968.9..3083.1 | +0.1% | within spread | 3085.8 | 3060.0 | 3003.4 | 2991.8 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1134.4 | 1129.5..1157.9 | 1134.2 | 1127.5..1171.7 | -0.0% | within spread | 1176.5 | 1218.1 | 1137.8 | 1141.9 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1481.6 | 1444.5..1576.8 | 1457.3 | 1439.5..1478.8 | -1.6% | within spread | 1554.2 | 1528.9 | 1480.2 | 1458.6 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1403.7 | 1374.2..1441.8 | 1416.2 | 1398.2..1455.0 | +0.9% | within spread | 1480.8 | 1484.7 | 1412.7 | 1428.8 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1430.3 | 1403.9..1542.8 | 1422.4 | 1407.3..1467.7 | -0.6% | within spread | 1487.5 | 1519.7 | 1429.7 | 1431.7 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1937.1 | 1905.6..1959.2 | 1930.0 | 1907.3..1948.8 | -0.4% | within spread | 1989.2 | 1989.0 | 1938.1 | 1933.3 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 482.5 | 468.7..529.1 | 473.1 | 470.5..475.9 | -2.0% | within spread | 504.8 | 512.0 | 483.4 | 476.0 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 480.5 | 463.3..526.9 | 477.3 | 463.4..489.2 | -0.7% | within spread | 525.7 | 520.6 | 483.0 | 479.7 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 479.3 | 472.0..487.3 | 474.5 | 464.0..482.3 | -1.0% | within spread | 515.5 | 503.2 | 481.6 | 477.0 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 476.2 | 467.3..506.5 | 472.9 | 467.3..485.3 | -0.7% | within spread | 502.8 | 500.2 | 478.2 | 476.8 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6083.9 | 6014.6..6235.7 | 6065.6 | 5936.5..6192.1 | -0.3% | within spread | 6431.0 | 6444.4 | 6119.2 | 6081.8 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2599.7 | 2543.2..2663.4 | 2563.0 | 2515.7..2838.6 | -1.4% | within spread | 2700.2 | 2677.6 | 2614.0 | 2577.5 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 901.8 | 884.9..987.6 | 880.9 | 865.9..901.7 | -2.3% | within spread | 959.8 | 916.9 | 907.2 | 885.7 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28419.3 | 27503.3..31088.5 | 27034.1 | 26684.2..28669.3 | -4.9% | within spread | 30742.8 | 29156.1 | 28559.4 | 27448.4 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4208.2 | 4047.8..4359.8 | 4055.1 | 3981.0..4184.5 | -3.6% | within spread | 4426.6 | 4223.5 | 4204.1 | 4070.6 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1264.7 | 1230.8..1391.6 | 1244.7 | 1214.1..1285.8 | -1.6% | within spread | 1352.5 | 1305.6 | 1274.6 | 1245.1 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 94.8 | 92.4..103.6 | 94.7 | 93.3..97.2 | -0.1% | within spread | 108.7 | 114.3 | 97.8 | 97.1 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 695.9 | 663.4..733.5 | 702.5 | 655.9..888.0 | +0.9% | within spread | 782.3 | 764.5 | 695.8 | 705.1 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 113.5 | 111.1..116.7 | 112.1 | 110.3..116.9 | -1.2% | within spread | 130.5 | 127.5 | 116.4 | 115.9 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 97.6 | 94.1..108.6 | 97.0 | 94.7..98.9 | -0.6% | within spread | 127.2 | 114.6 | 100.4 | 100.4 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 237.8 | 228.5..248.1 | 236.8 | 228.3..248.2 | -0.4% | within spread | 277.5 | 263.2 | 243.6 | 240.1 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 378.8 | 373.1..392.4 | 377.9 | 372.6..390.1 | -0.3% | within spread | 397.5 | 398.8 | 379.4 | 378.8 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 246.5 | 242.0..251.0 | 245.2 | 243.7..258.6 | -0.5% | within spread | 255.2 | 256.5 | 246.9 | 245.7 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 235.3 | 229.0..259.6 | 235.6 | 230.8..243.6 | +0.1% | within spread | 243.1 | 245.1 | 235.8 | 236.6 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 848.0 | 818.4..874.8 | 842.2 | 834.4..877.2 | -0.7% | within spread | 909.4 | 908.2 | 858.4 | 848.1 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 230.9 | 223.0..247.5 | 234.9 | 223.3..243.8 | +1.7% | within spread | 258.1 | 256.8 | 235.5 | 235.6 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 195.7 | 183.7..203.5 | 192.9 | 184.8..197.3 | -1.4% | within spread | 213.0 | 211.0 | 198.5 | 197.0 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2522.1 | 2428.3..2622.7 | 2496.9 | 2465.1..2612.0 | -1.0% | within spread | 2665.8 | 2605.1 | 2538.2 | 2499.7 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1018.5 | 973.7..1054.7 | 1011.0 | 984.4..1049.7 | -0.7% | within spread | 1071.3 | 1062.7 | 1024.4 | 1017.5 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 967.0 | 934.8..992.4 | 964.2 | 931.6..996.9 | -0.3% | within spread | 1013.6 | 1012.8 | 976.3 | 962.7 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1088587.5 | 1061810.0..1731961.0 | 1071128.5 | 1020385.0..1096100.0 | -1.6% | within spread | 1144042.5 | 1126439.5 | 1087856.8 | 1047846.7 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 43398.5 | 41394.0..105811.0 | 44341.0 | 41273.0..95447.0 | +2.2% | within spread | 84969.0 | 59245.0 | 46264.3 | 44730.6 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 44035.5 | 42149.0..58479.0 | 44127.0 | 42085.0..45212.0 | +0.2% | within spread | 47732.0 | 46056.5 | 45398.6 | 45271.1 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7254.5 | 6573.0..8094.0 | 6739.0 | 6423.0..8010.0 | -7.1% | within spread | 9019.0 | 8113.0 | 8183.5 | 7114.8 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 96726474.5 | 95285939.0..103857895.0 | 96301788.0 | 94635761.0..101696394.0 | -0.4% | within spread | 98771170.5 | 99341575.5 | 96690373.4 | 96837218.7 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6795679.0 | 6699735.0..7499535.0 | 6700259.0 | 6606231.0..6969347.0 | -1.4% | within spread | 7535538.0 | 7171777.0 | 6901183.8 | 6754221.0 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 94438270.5 | 93626779.0..95755797.0 | 94254887.5 | 93316973.0..103636653.0 | -0.2% | within spread | 96434475.0 | 96812217.5 | 94843940.1 | 94445005.1 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6610171.0 | 6491500.0..7290112.0 | 6586388.5 | 6504924.0..6768003.0 | -0.4% | within spread | 7098716.0 | 6961192.5 | 6642624.1 | 6618012.2 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1167.7 | 1116.6..1186.5 | 1172.7 | 1151.2..1200.2 | +0.4% | within spread | 1214.8 | 1217.8 | 1177.7 | 1175.2 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10779.8 | 10595.9..10868.7 | 10707.4 | 10486.6..10841.0 | -0.7% | within spread | 10993.3 | 11073.2 | 10778.9 | 10736.5 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3048.1 | 3000.0..3061.9 | 3051.0 | 2986.7..3102.4 | +0.1% | within spread | 3128.5 | 3098.9 | 3062.5 | 3054.7 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2426.8 | 2349.0..2465.0 | 2395.6 | 2382.4..2456.2 | -1.3% | within spread | 2481.2 | 2501.1 | 2429.8 | 2411.6 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1164.0 | 1137.7..1186.1 | 1171.6 | 1142.9..1208.1 | +0.6% | within spread | 1201.3 | 1198.9 | 1174.3 | 1177.3 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10709.9 | 10561.6..11131.0 | 10807.3 | 10475.1..11012.4 | +0.9% | within spread | 10997.5 | 11213.0 | 10730.1 | 10787.3 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3077.4 | 2970.6..3126.4 | 3061.5 | 2955.8..3140.7 | -0.5% | within spread | 3153.3 | 3194.9 | 3079.1 | 3079.7 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2396.8 | 2348.9..2463.8 | 2432.4 | 2351.3..2742.1 | +1.5% | within spread | 2456.0 | 2515.5 | 2406.2 | 2445.7 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2089.7 | 1981.0..2550.3 | 1962.9 | 1914.3..2074.0 | -6.1% | within spread | 2300.1 | 2307.3 | 2112.4 | 2025.5 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28320.8 | 27655.7..28446.1 | 26553.6 | 25875.8..26638.8 | -6.2% | new faster | 29006.9 | 27054.8 | 28383.9 | 26588.9 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7270.6 | 7104.2..7386.9 | 6984.3 | 6827.0..7063.9 | -3.9% | new faster | 7557.4 | 7247.9 | 7307.5 | 7003.7 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 11912.1 | 11568.8..12079.9 | 11714.8 | 11513.4..12094.8 | -1.7% | within spread | 12282.7 | 11963.3 | 11924.9 | 11781.7 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2072.1 | 2028.7..2088.4 | 2008.6 | 1965.1..2028.9 | -3.1% | within spread | 2134.1 | 2060.3 | 2077.9 | 2021.4 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 27935.5 | 27528.8..28427.7 | 26431.0 | 26016.4..27356.2 | -5.4% | new faster | 28338.6 | 26927.8 | 27963.6 | 26564.4 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7244.8 | 7117.8..7354.9 | 7047.0 | 6914.4..7365.0 | -2.7% | within spread | 7352.6 | 7106.8 | 7254.5 | 7030.9 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10255.2 | 10175.3..10969.8 | 10253.7 | 10067.1..11706.3 | -0.0% | within spread | 10582.6 | 10602.0 | 10267.4 | 10282.5 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1145963.0 | 1005434.0..6357015.0 | 1118724.5 | 1057880.0..1332486.0 | -2.4% | within spread | 1388415.0 | 1363398.0 | 345992.9 | 344950.4 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 434763.0 | 390598.0..494243.0 | 460193.0 | 421027.0..577118.0 | +5.8% | within spread | 701644.0 | 685199.0 | 111252.6 | 117511.5 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1010901.0 | 935749.0..3128123.0 | 1037805.0 | 965723.0..1281254.0 | +2.7% | within spread | 1196882.5 | 1182858.5 | 349671.4 | 357989.6 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 441677.5 | 398596.0..476396.0 | 455831.5 | 406216.0..566170.0 | +3.2% | within spread | 527740.0 | 561890.0 | 115605.2 | 118784.2 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 67202611.0 | 64841971.0..67936094.0 | 67441058.0 | 65502921.0..69308486.0 | +0.4% | within spread | 68380371.5 | 69687671.0 | 65940437.9 | 66341055.5 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4647731.0 | 2874244.0..5409863.0 | 4559310.0 | 2760394.0..6198734.0 | -1.9% | within spread | 5570087.5 | 5698514.0 | 3565858.8 | 3876506.6 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 33627502.5 | 31732163.0..34841044.0 | 33313552.0 | 32715218.0..36729760.0 | -0.9% | within spread | 34889106.0 | 35387475.0 | 32597182.1 | 32851316.5 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 1919950.0 | 1595276.0..3044459.0 | 2497016.0 | 1628347.0..3134967.0 | +30.1% | within spread | 3300898.0 | 3182184.0 | 1683792.8 | 1819397.5 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 783.9 | 779.3..815.0 | 781.5 | 771.8..824.5 | -0.3% | within spread | 807.6 | 799.9 | 788.9 | 787.2 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 782.0 | 761.1..865.3 | 783.5 | 774.7..960.1 | +0.2% | within spread | 821.8 | 805.4 | 791.3 | 786.3 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 770.0 | 759.8..784.2 | 772.7 | 765.5..808.2 | +0.4% | within spread | 811.8 | 783.9 | 775.1 | 771.1 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 772.5 | 761.5..810.8 | 788.0 | 766.0..875.9 | +2.0% | within spread | 840.6 | 804.2 | 793.2 | 788.2 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 768.2 | 751.8..867.5 | 783.8 | 750.2..846.5 | +2.0% | within spread | 796.5 | 795.5 | 771.8 | 778.5 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 766.4 | 754.4..786.9 | 780.9 | 743.6..870.1 | +1.9% | within spread | 820.3 | 819.7 | 771.8 | 785.2 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3397.5 | 3194.2..3627.0 | 3440.4 | 3232.6..4080.5 | +1.3% | within spread | 41088.5 | 41499.5 | 153.4 | 157.0 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 245.1 | 224.6..316.0 | 243.2 | 211.8..253.3 | -0.8% | within spread | 455.4 | 450.5 | 454.5 | 459.6 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 136.6 | 121.6..147.4 | 144.0 | 121.1..186.7 | +5.4% | within spread | 255.0 | 274.5 | 255.3 | 267.3 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 134.9 | 121.1..139.3 | 132.1 | 120.7..180.0 | -2.1% | within spread | 219.1 | 221.6 | 252.3 | 251.8 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 19182.5 | 17718.5..21096.3 | 18930.0 | 17725.0..20100.4 | -1.3% | within spread | 19182.5 | 18930.0 | 183.5 | 186.5 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 35536.3 | 32007.4..37264.6 | 33653.6 | 30746.6..37467.9 | -5.3% | within spread | 35536.3 | 33653.6 | 85.3 | 87.4 |
