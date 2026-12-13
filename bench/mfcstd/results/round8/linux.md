Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=76d6149 mc=423f3b8", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8222771.8 | 7837638.2..8642290.6 | 8192640.5 | 7921935.0..9037681.8 | -0.4% | within spread | 8968852.5 | 9132577.2 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 2663.8 | 1174.3..3140.8 | 2406.7 | 1173.3..2793.3 | -9.7% | within spread | 6175.3 | 5966.9 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7702.5 | 7252.4..8559.1 | 6372.5 | 6218.7..7169.3 | -17.3% | new faster | 34040.5 | 27128.5 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 421.0 | 407.1..445.6 | 422.6 | 410.8..503.9 | +0.4% | within spread | 3630.4 | 5068.9 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1437.0 | 1411.0..1466.5 | 1450.8 | 1414.0..1548.4 | +1.0% | within spread | 5159.3 | 6449.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 96.9 | 94.4..98.0 | 53.0 | 51.9..54.9 | -45.3% | new faster | 128.1 | 69.2 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 94.4 | 92.3..96.8 | 53.8 | 52.7..55.5 | -43.0% | new faster | 103.0 | 55.9 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 92.4 | 90.4..94.8 | 52.8 | 51.9..54.5 | -42.8% | new faster | 117.8 | 68.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 89.0 | 42.0..89.3 | 53.3 | 51.9..55.2 | -40.1% | within spread | 97.7 | 56.6 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 243520.7 | 227431.2..249062.0 | 245229.0 | 241427.5..251650.9 | +0.7% | within spread | 250958.3 | 258429.4 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 15146.1 | 14842.3..15782.5 | 15271.4 | 14780.7..15691.8 | +0.8% | within spread | 40213.6 | 17001.2 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 357.8 | 341.9..387.4 | 317.8 | 308.1..333.5 | -11.2% | new faster | 3034.9 | 493.6 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 333.3 | 154.3..362.1 | 299.4 | 291.4..306.2 | -10.2% | within spread | 630.6 | 613.3 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 64.0 | 62.7..105.1 | 65.2 | 63.8..66.9 | +1.8% | within spread | 159.5 | 119.8 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 477.7 | 461.4..527.8 | 486.4 | 164.9..539.0 | +1.8% | within spread | 603.8 | 635.3 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 120.3 | 102.6..141.2 | 121.6 | 119.1..125.2 | +1.1% | within spread | 220.8 | 221.6 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 849.9 | 793.5..1111.3 | 885.5 | 464.2..904.8 | +4.2% | within spread | 1094.9 | 1082.2 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 84.0 | 79.9..84.8 | 38.3 | 37.6..39.6 | -54.4% | new faster | 207.0 | 119.2 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 69.9 | 67.9..71.3 | 29.5 | 28.4..30.0 | -57.8% | new faster | 115.2 | 55.0 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 87.1 | 84.5..89.6 | 87.3 | 85.3..89.0 | +0.3% | within spread | 92.7 | 116.6 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 642.7 | 606.1..730.0 | 636.4 | 587.2..677.3 | -1.0% | within spread | 817.1 | 789.7 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2524.1 | 2331.0..2620.6 | 2568.1 | 2377.2..2594.0 | +1.7% | within spread | 5615.1 | 5575.9 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2227.5 | 2149.3..2294.9 | 2249.4 | 2106.5..2329.3 | +1.0% | within spread | 2943.8 | 3133.7 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 202.6 | 196.7..442.9 | 220.2 | 212.9..249.5 | +8.7% | within spread | 1537.1 | 1763.0 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9541.5 | 9059.3..10359.1 | 2073.2 | 1896.7..2102.4 | -78.3% | new faster | 11682.4 | 3275.2 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 375.9 | 365.6..383.0 | 268.1 | 261.7..276.3 | -28.7% | new faster | 1929.2 | 1789.2 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 10.0 | 9.8..21.1 | 10.8 | 10.5..12.4 | +7.1% | within spread | 42.4 | 12.9 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1463029.4 | 1398237.8..1541979.9 | 293300.9 | 274186.3..297831.8 | -80.0% | new faster | 1512392.7 | 390017.6 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2790.8 | 2621.4..2940.5 | 1529.1 | 1502.5..1604.8 | -45.2% | new faster | 18010.7 | 16603.8 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 335.4 | 318.9..436.1 | 300.9 | 284.6..365.1 | -10.3% | within spread | 381.3 | 345.0 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 464.6 | 448.7..1681.1 | 348.8 | 336.8..427.5 | -24.9% | new faster | 733.4 | 503.3 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 528.7 | 498.5..810.2 | 495.8 | 469.0..594.4 | -6.2% | within spread | 948.2 | 922.9 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 533.7 | 519.2..1369.4 | 424.9 | 409.9..516.8 | -20.4% | new faster | 785.6 | 642.4 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 31594.5 | 30445.9..35915.7 | 31513.8 | 31179.6..31949.0 | -0.3% | within spread | 32507.0 | 32415.8 | 31583.9 | 31551.0 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8460.0 | 8257.8..8682.6 | 8527.5 | 8397.8..8701.0 | +0.8% | within spread | 8706.1 | 8745.4 | 8480.8 | 8527.5 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 155.0 | 152.2..162.4 | 153.0 | 151.4..160.6 | -1.2% | within spread | 176.1 | 170.1 | 158.8 | 156.9 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 130.4 | 126.4..135.2 | 130.0 | 127.1..137.4 | -0.3% | within spread | 147.3 | 148.4 | 133.3 | 134.3 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 205.5 | 201.1..213.1 | 210.2 | 203.8..218.4 | +2.3% | within spread | 223.6 | 225.9 | 206.8 | 211.0 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 173.3 | 168.8..181.5 | 176.1 | 172.9..184.6 | +1.6% | within spread | 193.6 | 195.0 | 177.7 | 178.7 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 13391.7 | 12977.2..13489.4 | 13201.8 | 12837.5..16505.6 | -1.4% | within spread | 13734.9 | 13492.9 | 13290.9 | 13226.8 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2722559.1 | 2677550.0..2980297.5 | 2717627.8 | 2633328.5..2861220.5 | -0.2% | within spread | 2785359.6 | 2798855.0 | 2725734.2 | 2732211.6 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 374474.4 | 370803.2..386565.7 | 378591.5 | 365391.2..386134.1 | +1.1% | within spread | 388312.7 | 386128.8 | 375308.8 | 377739.0 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 51509.3 | 50324.1..52774.7 | 51197.1 | 50163.8..53968.4 | -0.6% | within spread | 52460.9 | 52110.4 | 51389.8 | 51214.0 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 14100.7 | 13659.4..17307.0 | 14018.7 | 13464.4..15174.6 | -0.6% | within spread | 14654.3 | 14417.8 | 14036.5 | 14045.8 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 131064.7 | 127677.5..134889.8 | 129414.7 | 125749.8..131469.4 | -1.3% | within spread | 132625.4 | 133188.2 | 130836.4 | 129590.7 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 37423.7 | 36212.0..41343.8 | 37112.0 | 36327.0..39898.8 | -0.8% | within spread | 38615.3 | 37871.3 | 37451.8 | 37001.6 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3167.2 | 3047.0..3993.2 | 3165.6 | 3123.6..3261.4 | -0.1% | within spread | 3268.9 | 3234.1 | 3173.6 | 3173.5 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6636972.8 | 6467802.7..6804794.0 | 6692382.8 | 6622835.0..6781570.7 | +0.8% | within spread | 6823614.8 | 6825827.7 | 6637901.3 | 6687662.9 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 404168.7 | 395686.0..414978.3 | 409970.0 | 404498.2..414512.8 | +1.4% | within spread | 410663.9 | 421812.8 | 405214.0 | 410278.8 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1458.0 | 1428.8..1503.7 | 1473.5 | 1421.2..1604.7 | +1.1% | within spread | 1501.6 | 1516.5 | 1458.6 | 1474.4 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 19469.2 | 19226.6..20126.9 | 19746.2 | 19367.7..19991.2 | +1.4% | within spread | 19969.8 | 20149.5 | 19486.0 | 19769.0 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3923.3 | 3894.5..4288.0 | 3941.2 | 3876.3..4148.1 | +0.5% | within spread | 4018.3 | 4025.2 | 3948.6 | 3936.2 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1924.9 | 1883.0..2021.4 | 1942.1 | 1891.6..1968.4 | +0.9% | within spread | 1987.6 | 1988.6 | 1922.3 | 1942.4 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1102.2 | 1068.4..1129.6 | 1108.1 | 1069.7..1220.6 | +0.5% | within spread | 1133.9 | 1132.9 | 1104.1 | 1109.8 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1101.9 | 1077.6..1145.6 | 1105.3 | 1064.3..1129.0 | +0.3% | within spread | 1156.6 | 1152.0 | 1105.2 | 1110.5 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1109.7 | 1093.3..1181.7 | 1106.1 | 1079.1..1120.0 | -0.3% | within spread | 1149.1 | 1126.5 | 1120.3 | 1106.5 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1094.6 | 1069.2..1127.0 | 1099.4 | 1092.8..1116.8 | +0.4% | within spread | 1126.8 | 1120.5 | 1094.8 | 1100.1 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1303.6 | 1272.1..1337.6 | 1325.9 | 1272.0..1456.9 | +1.7% | within spread | 1355.2 | 1353.0 | 1307.0 | 1323.7 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1305.2 | 1282.3..1347.9 | 1316.5 | 1273.4..1343.1 | +0.9% | within spread | 1352.5 | 1373.1 | 1308.5 | 1322.6 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1314.0 | 1296.9..1337.9 | 1320.2 | 1275.4..1337.8 | +0.5% | within spread | 1338.2 | 1361.7 | 1317.1 | 1325.9 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1301.9 | 1273.9..1323.6 | 1327.5 | 1285.1..1420.3 | +2.0% | within spread | 1359.4 | 1348.9 | 1310.0 | 1327.0 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2586507.6 | 2509545.0..2711497.8 | 2605321.2 | 2491888.2..4250937.2 | +0.7% | within spread | 2657011.1 | 2728637.2 | 2588035.0 | 2617938.4 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 112602.3 | 110466.5..122776.6 | 113590.5 | 109341.1..123775.6 | +0.9% | within spread | 117100.4 | 115546.3 | 113253.5 | 113454.7 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 149061.9 | 147073.4..164948.0 | 153715.2 | 151119.8..162254.7 | +3.1% | within spread | 151863.2 | 158810.7 | 148845.8 | 153473.7 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 150281.9 | 146778.8..154908.1 | 152452.0 | 149999.2..172605.7 | +1.4% | within spread | 154926.6 | 156111.6 | 150493.7 | 153008.7 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 149158.5 | 148305.8..153196.2 | 153574.3 | 150169.8..191025.6 | +3.0% | within spread | 153555.0 | 157313.4 | 149012.7 | 153520.8 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 25547.1 | 24992.9..26264.3 | 25728.5 | 24829.0..26280.4 | +0.7% | within spread | 26171.0 | 26261.6 | 25567.3 | 25735.4 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 25407.2 | 25041.3..26109.7 | 25761.4 | 25309.8..26555.3 | +1.4% | within spread | 26152.1 | 26446.6 | 25356.3 | 25821.6 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 25270.9 | 25034.5..25798.5 | 25794.2 | 25339.2..27379.2 | +2.1% | within spread | 25800.0 | 26251.1 | 25290.4 | 25749.3 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3786632.3 | 3695118.8..4013150.6 | 3796076.0 | 3709334.1..3850139.7 | +0.2% | within spread | 3910031.5 | 3858880.5 | 3802931.5 | 3786583.0 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 279325.6 | 273823.0..285452.0 | 281483.9 | 277674.7..285297.3 | +0.8% | within spread | 286611.7 | 289345.5 | 280026.6 | 280873.5 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 911.6 | 904.7..1043.3 | 906.3 | 893.1..913.7 | -0.6% | within spread | 948.6 | 931.0 | 913.2 | 911.4 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 933.9 | 922.3..954.6 | 928.1 | 914.0..936.2 | -0.6% | within spread | 958.3 | 963.0 | 936.2 | 931.6 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 542423.5 | 522509.0..624118.0 | 537180.4 | 529809.3..553513.6 | -1.0% | within spread | 563137.8 | 552838.9 | 543969.4 | 536658.1 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 69398.7 | 68282.1..79196.6 | 68738.4 | 67583.4..69390.5 | -1.0% | within spread | 71314.5 | 70123.4 | 69489.0 | 68706.6 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 149.5 | 145.4..162.0 | 147.4 | 145.6..151.5 | -1.4% | within spread | 153.0 | 151.4 | 149.7 | 147.9 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 148.5 | 144.7..156.9 | 148.1 | 146.1..150.3 | -0.3% | within spread | 152.2 | 152.7 | 148.9 | 148.6 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 502.8 | 493.7..513.6 | 504.1 | 487.4..515.4 | +0.3% | within spread | 519.7 | 519.2 | 504.0 | 506.6 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 18642.4 | 18007.9..19028.7 | 18951.1 | 18228.1..19077.4 | +1.7% | within spread | 19118.2 | 19437.9 | 18680.0 | 18969.5 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3130.9 | 3054.6..3283.4 | 3173.3 | 3084.7..3324.9 | +1.4% | within spread | 3181.5 | 3236.3 | 3131.0 | 3174.3 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1191.1 | 1157.1..1224.8 | 1189.9 | 1162.6..1215.6 | -0.1% | within spread | 1218.2 | 1222.3 | 1194.9 | 1193.4 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1536.3 | 1522.0..1575.1 | 1539.5 | 1499.2..1557.9 | +0.2% | within spread | 1583.4 | 1572.0 | 1540.4 | 1544.3 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1485.4 | 1402.0..1521.5 | 1495.9 | 1449.8..1532.1 | +0.7% | within spread | 1536.8 | 1554.3 | 1490.5 | 1508.1 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1494.7 | 1459.9..1512.9 | 1494.1 | 1466.0..1537.8 | -0.0% | within spread | 1516.6 | 1529.8 | 1492.2 | 1496.0 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 2027.2 | 1972.7..2097.6 | 2028.2 | 1966.4..2050.0 | +0.1% | within spread | 2060.4 | 2073.8 | 2029.2 | 2034.6 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 497.0 | 489.9..508.4 | 497.9 | 484.1..506.0 | +0.2% | within spread | 515.2 | 505.3 | 498.3 | 498.5 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 497.2 | 488.4..511.7 | 497.4 | 485.6..510.8 | +0.0% | within spread | 511.5 | 525.9 | 498.7 | 498.9 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 497.3 | 483.8..514.4 | 500.8 | 487.1..564.1 | +0.7% | within spread | 510.3 | 518.1 | 497.7 | 501.8 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 497.3 | 483.6..512.6 | 497.2 | 484.1..513.5 | -0.0% | within spread | 514.7 | 510.6 | 498.3 | 500.4 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6328.3 | 6230.7..6441.9 | 6403.1 | 6184.6..8335.2 | +1.2% | within spread | 9497.8 | 9954.2 | 6247.0 | 6361.8 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2729.3 | 2648.8..2801.1 | 2735.6 | 2670.4..3201.9 | +0.2% | within spread | 2794.1 | 2810.1 | 2731.6 | 2739.7 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 948.3 | 921.0..978.0 | 936.2 | 913.0..963.5 | -1.3% | within spread | 1011.1 | 971.2 | 951.4 | 938.9 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 29412.7 | 28704.9..30260.8 | 29006.0 | 28020.2..29807.7 | -1.4% | within spread | 30057.1 | 29641.1 | 29441.1 | 29071.5 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4365.5 | 4243.0..4531.5 | 4347.1 | 4199.3..5006.6 | -0.4% | within spread | 4509.5 | 4519.4 | 4370.9 | 4361.5 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1318.9 | 1272.2..1361.5 | 1307.6 | 1275.3..1343.8 | -0.9% | within spread | 1389.8 | 1342.4 | 1319.5 | 1308.6 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 99.1 | 96.8..104.4 | 100.0 | 97.2..102.7 | +0.9% | within spread | 112.7 | 112.6 | 101.5 | 102.7 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 753.1 | 712.8..777.1 | 756.7 | 717.9..778.7 | +0.5% | within spread | 782.6 | 784.1 | 754.4 | 758.2 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 118.8 | 116.1..127.0 | 122.0 | 116.3..135.5 | +2.7% | within spread | 130.7 | 139.7 | 121.3 | 124.3 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 99.8 | 96.2..106.6 | 101.7 | 99.1..106.6 | +2.0% | within spread | 116.8 | 116.4 | 102.9 | 105.5 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 248.0 | 242.2..263.5 | 249.0 | 241.1..261.8 | +0.4% | within spread | 271.8 | 261.7 | 252.9 | 248.7 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 393.7 | 386.6..407.6 | 398.8 | 385.1..406.8 | +1.3% | within spread | 402.0 | 405.0 | 393.5 | 399.0 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 256.5 | 252.3..267.7 | 258.6 | 250.5..284.1 | +0.8% | within spread | 262.6 | 265.8 | 258.3 | 258.6 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 246.0 | 240.0..261.4 | 248.7 | 241.0..269.2 | +1.1% | within spread | 254.5 | 257.2 | 245.3 | 249.1 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 891.8 | 873.5..919.2 | 895.1 | 872.4..926.7 | +0.4% | within spread | 928.3 | 935.6 | 894.2 | 897.8 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 241.4 | 232.2..250.0 | 246.1 | 238.6..258.2 | +1.9% | within spread | 274.0 | 268.8 | 244.2 | 246.7 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 203.5 | 196.3..210.7 | 203.9 | 201.9..206.9 | +0.2% | within spread | 242.3 | 219.6 | 205.5 | 206.7 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2651.3 | 2587.5..2671.6 | 2659.5 | 2592.2..2723.9 | +0.3% | within spread | 2703.7 | 2767.2 | 2656.1 | 2670.2 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1048.4 | 1029.0..1075.7 | 1055.7 | 1040.5..1099.9 | +0.7% | within spread | 1085.7 | 1099.8 | 1052.0 | 1061.4 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 1001.9 | 993.7..1027.6 | 1020.1 | 1002.5..1043.6 | +1.8% | within spread | 1074.4 | 1061.1 | 1009.7 | 1022.8 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1193199.5 | 1056598.0..1251671.0 | 1172442.5 | 1065295.0..2721114.0 | -1.7% | within spread | 3205486.5 | 3660627.5 | 1191711.4 | 1173159.1 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 93477.5 | 42571.0..95506.0 | 94675.5 | 42124.0..96584.0 | +1.3% | within spread | 118549.0 | 127740.5 | 98211.1 | 99551.0 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 46107.5 | 42624.0..49502.0 | 45067.0 | 43617.0..47461.0 | -2.3% | within spread | 53219.5 | 69070.5 | 48220.6 | 49053.4 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7942.5 | 6772.0..8116.0 | 8035.0 | 7903.0..8205.0 | +1.2% | within spread | 9131.5 | 8733.0 | 8418.5 | 8321.3 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 101605711.5 | 97807271.0..118462264.0 | 101943904.5 | 99330847.0..109393086.0 | +0.3% | within spread | 103552068.5 | 103894442.0 | 101873137.4 | 101878893.1 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 7039306.5 | 6755458.0..9865161.0 | 7047035.0 | 6796847.0..9417740.0 | +0.1% | within spread | 7226292.5 | 8815545.5 | 7002560.7 | 7042739.4 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 100391446.5 | 93554863.0..115428048.0 | 99221832.5 | 96733383.0..101243639.0 | -1.2% | within spread | 102627289.0 | 101381714.5 | 100461889.5 | 99275953.4 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6871357.0 | 6737044.0..6992011.0 | 6941388.5 | 6714939.0..7120713.0 | +1.0% | within spread | 7146462.0 | 7207231.5 | 6879810.2 | 6945740.3 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1235.8 | 1162.6..1281.6 | 1235.1 | 1176.9..1275.0 | -0.1% | within spread | 1295.7 | 1988.4 | 1242.5 | 1236.0 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 11158.5 | 10540.4..11526.3 | 11084.5 | 10833.6..11438.1 | -0.7% | within spread | 11313.6 | 11267.2 | 11171.6 | 11093.6 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3218.1 | 3060.6..4545.3 | 3177.3 | 3052.6..3365.6 | -1.3% | within spread | 3286.6 | 3264.4 | 3232.0 | 3187.7 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2527.8 | 2385.4..2604.9 | 2503.5 | 2456.0..2629.3 | -1.0% | within spread | 2560.3 | 2532.4 | 2533.8 | 2515.9 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1213.6 | 1175.8..1260.3 | 1219.3 | 1173.7..1268.7 | +0.5% | within spread | 1237.3 | 1259.2 | 1211.4 | 1222.6 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 11140.3 | 10788.7..11404.4 | 11198.3 | 11082.0..11340.4 | +0.5% | within spread | 11358.0 | 11372.9 | 11172.9 | 11186.9 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3166.8 | 3082.8..3237.9 | 3174.4 | 3079.6..3240.4 | +0.2% | within spread | 3178.2 | 3271.1 | 3166.8 | 3214.5 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2509.9 | 2433.4..2582.7 | 2518.2 | 2444.9..2574.8 | +0.3% | within spread | 2569.2 | 2559.4 | 2513.6 | 2529.5 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2132.5 | 2005.9..2285.1 | 2070.9 | 1991.9..2189.2 | -2.9% | within spread | 2717.3 | 2204.5 | 2189.4 | 2117.9 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 29257.3 | 27731.2..30111.1 | 27619.9 | 26556.7..29238.9 | -5.6% | within spread | 29666.3 | 28117.5 | 29281.1 | 27605.3 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7699.8 | 7229.0..7939.1 | 7385.9 | 7018.8..7524.5 | -4.1% | within spread | 7970.9 | 7614.2 | 7714.0 | 7399.0 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12393.4 | 11475.2..12624.6 | 12305.8 | 11992.1..12615.8 | -0.7% | within spread | 12640.3 | 12439.1 | 12423.9 | 12315.1 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2136.3 | 2079.7..2200.8 | 2101.6 | 2030.8..3072.6 | -1.6% | within spread | 2191.3 | 2164.7 | 2145.4 | 2099.8 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 29120.2 | 28788.6..29724.9 | 27742.7 | 27213.6..28158.7 | -4.7% | new faster | 29678.7 | 28072.3 | 29160.9 | 27671.0 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7517.9 | 7346.8..7835.4 | 7267.2 | 7108.6..7370.8 | -3.3% | within spread | 7657.8 | 7374.3 | 7547.9 | 7274.5 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10759.2 | 10314.2..11195.6 | 10738.6 | 10489.0..10955.3 | -0.2% | within spread | 10976.5 | 10814.8 | 10764.2 | 10697.0 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 2569225.5 | 1118373.0..3334085.0 | 2453199.0 | 1166872.0..3038347.0 | -4.5% | within spread | 3674438.5 | 3667073.5 | 512297.4 | 521172.2 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 442991.5 | 403288.0..469464.0 | 450153.0 | 392106.0..1612521.0 | +1.6% | within spread | 763247.0 | 1120054.0 | 111917.1 | 117280.8 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 2965390.5 | 1143207.0..3046934.0 | 2993657.0 | 947402.0..3316656.0 | +1.0% | within spread | 5771769.0 | 4019926.0 | 547500.3 | 544451.6 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 423047.0 | 389747.0..737045.0 | 488880.5 | 403792.0..2984961.0 | +15.6% | within spread | 519793.5 | 3287981.0 | 115783.5 | 130564.0 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 71742361.0 | 66386541.0..73258673.0 | 72194412.5 | 69386065.0..72998603.0 | +0.6% | within spread | 75245047.5 | 73372638.5 | 70165177.4 | 69441789.4 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 5026782.0 | 4598956.0..9014044.0 | 5609044.5 | 4596204.0..8025607.0 | +11.6% | within spread | 5694330.5 | 11599750.5 | 4459712.5 | 4878216.4 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 35316328.5 | 33833535.0..37777195.0 | 35816583.5 | 34710912.0..36228336.0 | +1.4% | within spread | 36480830.5 | 36653766.5 | 34645288.1 | 34347160.7 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3502642.0 | 2717205.0..5996217.0 | 3239241.5 | 2368836.0..5994296.0 | -7.5% | within spread | 6507292.0 | 6536733.5 | 2288132.0 | 2417632.5 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 827.7 | 771.9..844.1 | 816.3 | 801.7..840.3 | -1.4% | within spread | 837.9 | 823.0 | 831.7 | 817.5 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 827.7 | 759.4..837.8 | 820.5 | 798.5..841.2 | -0.9% | within spread | 839.4 | 833.8 | 833.1 | 820.7 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 818.5 | 789.1..839.4 | 812.3 | 794.1..841.4 | -0.8% | within spread | 829.8 | 862.2 | 818.1 | 818.1 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 820.9 | 793.0..835.9 | 825.9 | 809.9..832.8 | +0.6% | within spread | 840.3 | 840.7 | 825.5 | 825.8 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 813.4 | 791.7..831.8 | 817.1 | 801.5..830.2 | +0.5% | within spread | 838.7 | 839.6 | 821.2 | 821.6 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 812.2 | 771.8..823.8 | 816.1 | 792.2..828.3 | +0.5% | within spread | 823.4 | 839.9 | 811.4 | 820.6 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 7244.2 | 5351.4..8475.1 | 7461.0 | 5572.1..8479.6 | +3.0% | within spread | 41207.4 | 40863.5 | 191.7 | 195.2 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 340.1 | 262.6..360.3 | 341.0 | 321.5..358.9 | +0.3% | within spread | 3225.0 | 3177.3 | 665.6 | 657.8 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 193.6 | 165.0..212.0 | 191.5 | 182.6..207.7 | -1.1% | within spread | 3170.3 | 3220.5 | 382.6 | 371.4 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 199.4 | 168.7..214.6 | 195.9 | 175.8..208.2 | -1.8% | within spread | 357.4 | 2212.3 | 362.2 | 357.6 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 10151.4 | 9166.9..11078.3 | 10579.8 | 10180.5..11857.6 | +4.2% | within spread | 10151.4 | 10579.8 | 190.0 | 183.4 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 17473.9 | 16158.3..18470.7 | 16879.2 | 15122.7..17990.9 | -3.4% | within spread | 17473.9 | 16879.2 | 111.1 | 110.1 |
