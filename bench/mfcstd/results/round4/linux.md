Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=c65697d mc=adc8737", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8728771.2 | 7502085.5..26294161.6 | 8722198.3 | 7555744.2..12760928.8 | -0.1% | within spread | 27542658.4 | 24880482.0 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1132.4 | 1113.2..1183.8 | 1132.0 | 1100.2..1175.4 | -0.0% | within spread | 2068.6 | 1248.0 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7670.4 | 7439.5..8207.4 | 6970.1 | 6678.6..7411.3 | -9.1% | new faster | 9689.4 | 8501.9 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 405.8 | 398.2..434.9 | 403.8 | 395.8..409.1 | -0.5% | within spread | 512.7 | 447.7 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1400.8 | 1359.2..1417.5 | 1401.4 | 1384.2..1444.9 | +0.0% | within spread | 1631.2 | 1648.3 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 95.1 | 92.6..96.6 | 51.6 | 50.7..52.4 | -45.8% | new faster | 139.0 | 70.6 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 91.5 | 89.4..94.3 | 52.6 | 52.4..54.0 | -42.5% | new faster | 101.6 | 55.2 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 90.4 | 88.4..91.7 | 51.4 | 50.2..52.3 | -43.2% | new faster | 117.2 | 73.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 87.4 | 34.3..234.0 | 52.0 | 18.3..131.6 | -40.5% | within spread | 114.2 | 60.0 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 232736.4 | 228031.5..240098.5 | 233149.8 | 230262.7..240155.4 | +0.2% | within spread | 243745.7 | 249153.2 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 14636.5 | 14389.5..15086.1 | 14695.7 | 14535.5..14941.4 | +0.4% | within spread | 16054.5 | 16125.8 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 341.2 | 327.4..375.5 | 297.2 | 290.2..303.7 | -12.9% | new faster | 499.4 | 464.5 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 326.4 | 126.1..874.6 | 295.2 | 109.0..739.2 | -9.6% | within spread | 656.6 | 713.0 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 63.7 | 53.7..107.5 | 66.0 | 43.8..117.8 | +3.6% | within spread | 142.3 | 138.0 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 484.9 | 459.8..502.4 | 506.1 | 486.8..536.3 | +4.4% | within spread | 532.7 | 567.8 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 102.6 | 95.6..107.3 | 110.8 | 104.8..149.3 | +8.0% | within spread | 125.0 | 125.9 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1109.1 | 1058.8..1130.0 | 1142.6 | 1103.0..1170.9 | +3.0% | within spread | 1155.3 | 1208.1 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 82.4 | 79.1..89.4 | 36.7 | 35.9..38.1 | -55.5% | new faster | 127.0 | 58.5 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 70.1 | 67.9..187.7 | 28.0 | 27.0..49.5 | -60.0% | new faster | 283.8 | 98.3 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 69.7 | 55.1..85.0 | 71.5 | 59.9..88.4 | +2.5% | within spread | 91.0 | 90.5 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 719.5 | 691.4..745.1 | 772.5 | 749.2..793.7 | +7.4% | new SLOWER | 765.1 | 819.0 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2435.3 | 2349.2..3010.0 | 2389.7 | 2311.3..2592.0 | -1.9% | within spread | 3896.6 | 3798.2 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2309.9 | 2179.1..5853.3 | 2263.0 | 2094.5..3933.0 | -2.0% | within spread | 8523.2 | 5521.7 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 198.4 | 191.6..230.3 | 216.7 | 209.0..487.9 | +9.2% | within spread | 294.3 | 341.7 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9330.0 | 8997.0..10307.3 | 1922.2 | 1872.0..2130.1 | -79.4% | new faster | 10162.4 | 2329.1 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 363.8 | 359.6..421.1 | 263.3 | 255.4..291.8 | -27.6% | new faster | 425.3 | 310.4 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 9.8 | 9.8..11.4 | 10.5 | 10.3..22.7 | +7.2% | within spread | 14.8 | 26.9 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1428042.8 | 1397548.4..1528185.3 | 280641.0 | 271147.3..297969.4 | -80.3% | new faster | 1519752.7 | 290408.5 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2616.1 | 2528.5..3017.6 | 1546.2 | 1481.4..1809.9 | -40.9% | new faster | 3054.2 | 1995.3 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 325.8 | 316.9..414.8 | 289.6 | 281.4..758.1 | -11.1% | within spread | 449.9 | 397.5 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 445.9 | 434.5..1209.6 | 497.8 | 331.9..1811.5 | +11.6% | within spread | 1550.4 | 1937.2 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 506.2 | 490.4..789.6 | 470.7 | 463.2..1525.7 | -7.0% | within spread | 1017.6 | 1606.5 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 514.9 | 503.4..1361.0 | 586.9 | 402.8..2158.1 | +14.0% | within spread | 898.3 | 2225.2 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 30572.4 | 29834.5..36424.2 | 31258.7 | 30463.9..31654.8 | +2.2% | within spread | 32019.1 | 32481.5 | 30681.5 | 31304.2 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8222.5 | 8182.2..8818.6 | 8202.3 | 7992.8..8351.6 | -0.2% | within spread | 8486.4 | 8410.6 | 8231.5 | 8203.3 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 150.5 | 143.5..164.6 | 149.0 | 142.3..149.6 | -1.0% | within spread | 177.1 | 164.0 | 153.3 | 151.1 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 126.5 | 120.7..134.0 | 126.4 | 121.2..126.7 | -0.1% | within spread | 139.5 | 142.4 | 128.6 | 128.0 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 196.4 | 187.3..209.6 | 193.1 | 188.7..198.7 | -1.7% | within spread | 227.6 | 217.1 | 199.6 | 196.6 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 169.3 | 161.3..179.7 | 169.0 | 163.1..172.7 | -0.1% | within spread | 188.9 | 184.9 | 173.2 | 171.0 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 12623.2 | 12438.9..12761.8 | 12508.4 | 12085.5..12954.1 | -0.9% | within spread | 13076.5 | 12943.4 | 12659.1 | 12542.8 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2608036.0 | 2584245.0..2645958.2 | 2611698.4 | 2535650.5..2683953.8 | +0.1% | within spread | 2661919.0 | 2678667.5 | 2612440.2 | 2615992.1 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 361332.9 | 356091.5..364797.4 | 360398.4 | 352758.2..378283.0 | -0.3% | within spread | 372090.1 | 370526.2 | 361690.6 | 360837.2 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 49042.9 | 48120.0..49560.2 | 49099.6 | 48171.2..50577.0 | +0.1% | within spread | 50350.4 | 50229.6 | 49069.1 | 49004.9 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13308.0 | 13084.3..13606.0 | 13265.7 | 12939.8..14102.3 | -0.3% | within spread | 13895.9 | 14039.2 | 13409.7 | 13296.2 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 124160.9 | 122718.7..127547.3 | 124098.9 | 121980.1..125593.0 | -0.0% | within spread | 126456.5 | 126329.3 | 124082.6 | 124464.8 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 35588.0 | 34910.4..38734.9 | 35272.7 | 34127.7..36057.6 | -0.9% | within spread | 36919.7 | 36255.3 | 35604.5 | 35403.0 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3008.4 | 2938.4..3136.5 | 3042.6 | 2980.5..3119.0 | +1.1% | within spread | 3163.8 | 3154.9 | 3020.2 | 3052.8 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6395435.3 | 6219074.7..6983499.3 | 6387952.8 | 6286527.3..6554084.0 | -0.1% | within spread | 6554024.8 | 6553746.0 | 6405600.8 | 6382838.0 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 389345.7 | 381762.4..415267.1 | 389848.9 | 381967.2..404453.4 | +0.1% | within spread | 405326.4 | 400814.2 | 390214.6 | 389927.8 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1414.4 | 1392.0..1456.8 | 1411.9 | 1365.9..1430.2 | -0.2% | within spread | 1459.8 | 1465.3 | 1414.3 | 1415.5 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 18778.3 | 18551.4..21004.2 | 18891.7 | 18545.3..20022.9 | +0.6% | within spread | 19172.4 | 19397.7 | 18761.7 | 18928.4 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3773.0 | 3695.5..3824.9 | 3796.6 | 3726.9..3826.1 | +0.6% | within spread | 3894.4 | 3870.6 | 3783.2 | 3794.6 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1871.1 | 1835.7..1989.8 | 1868.9 | 1816.0..1895.3 | -0.1% | within spread | 1929.1 | 1915.1 | 1871.1 | 1866.2 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1066.1 | 1049.9..1110.6 | 1068.3 | 1034.4..1096.6 | +0.2% | within spread | 1136.6 | 1095.8 | 1071.2 | 1068.4 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1060.4 | 1038.4..1275.9 | 1050.6 | 1034.5..1079.4 | -0.9% | within spread | 1114.5 | 1093.2 | 1065.5 | 1057.9 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1068.1 | 1042.0..1082.1 | 1063.8 | 1034.5..1072.4 | -0.4% | within spread | 1088.9 | 1082.9 | 1067.6 | 1064.6 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1069.6 | 1041.9..1093.3 | 1068.5 | 1043.9..1118.5 | -0.1% | within spread | 1109.1 | 1121.1 | 1069.8 | 1071.8 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1265.0 | 1227.7..1327.1 | 1258.1 | 1228.7..1306.6 | -0.5% | within spread | 1324.6 | 1288.4 | 1271.1 | 1256.5 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1251.5 | 1219.1..1301.4 | 1247.8 | 1204.0..1301.5 | -0.3% | within spread | 1308.5 | 1325.4 | 1253.9 | 1251.2 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1260.0 | 1235.6..1289.5 | 1257.8 | 1225.9..1325.3 | -0.2% | within spread | 1291.3 | 1282.9 | 1260.4 | 1258.2 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1265.0 | 1230.4..1281.6 | 1260.6 | 1235.3..1322.2 | -0.3% | within spread | 1302.3 | 1317.0 | 1265.9 | 1261.5 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2489112.0 | 2431820.2..2599533.5 | 2466329.4 | 2371708.8..2561644.0 | -0.9% | within spread | 2600910.8 | 2610684.6 | 2489142.0 | 2481360.8 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 108026.2 | 105899.8..111780.9 | 107003.2 | 103686.8..115885.5 | -0.9% | within spread | 111436.2 | 113382.5 | 108207.6 | 107320.4 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 145224.9 | 143018.0..149092.0 | 145784.3 | 141528.2..150272.1 | +0.4% | within spread | 149673.9 | 150829.9 | 145280.7 | 146451.3 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 145040.5 | 141400.8..154571.1 | 145908.3 | 142179.8..152697.0 | +0.6% | within spread | 149275.5 | 151236.2 | 145280.7 | 146055.5 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 144821.1 | 142166.8..154737.7 | 145582.7 | 142075.8..154343.8 | +0.5% | within spread | 148443.3 | 149801.5 | 144781.6 | 145576.6 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 24596.3 | 24187.5..25492.8 | 24636.3 | 24212.3..25246.6 | +0.2% | within spread | 25103.4 | 25209.1 | 24609.9 | 24645.3 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24486.3 | 23931.0..26666.8 | 24694.5 | 24035.8..25440.4 | +0.9% | within spread | 25005.6 | 25129.8 | 24436.3 | 24709.4 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24816.1 | 24039.2..25729.9 | 24637.5 | 24187.8..25396.5 | -0.7% | within spread | 25467.1 | 25553.0 | 24825.5 | 24739.4 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3662799.2 | 3576527.7..3807973.6 | 3645312.2 | 3586936.2..3716492.8 | -0.5% | within spread | 3777825.5 | 3759234.3 | 3669616.6 | 3644282.1 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 269727.6 | 264296.6..275725.1 | 269130.1 | 263183.2..273037.2 | -0.2% | within spread | 274761.0 | 276939.2 | 269524.8 | 269603.5 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 881.4 | 867.0..919.2 | 866.9 | 864.5..874.6 | -1.6% | within spread | 908.2 | 890.5 | 884.9 | 870.4 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 906.5 | 886.3..982.5 | 901.8 | 885.7..914.7 | -0.5% | within spread | 942.7 | 928.8 | 911.8 | 901.5 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 525337.7 | 515822.8..703436.8 | 517592.7 | 510526.0..545845.9 | -1.5% | within spread | 541626.3 | 539710.0 | 528008.2 | 519252.3 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 67833.4 | 65849.4..70216.9 | 66893.1 | 65478.2..69021.2 | -1.4% | within spread | 71854.7 | 69001.9 | 68198.2 | 67160.9 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 143.9 | 138.7..166.5 | 142.9 | 139.0..151.3 | -0.7% | within spread | 148.4 | 145.9 | 144.2 | 142.9 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 143.9 | 139.3..148.3 | 143.7 | 139.9..146.7 | -0.1% | within spread | 149.6 | 147.9 | 144.1 | 144.2 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 485.1 | 470.6..491.4 | 486.3 | 472.8..491.3 | +0.2% | within spread | 500.7 | 502.8 | 486.2 | 487.6 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 17996.2 | 17713.5..18794.7 | 18021.4 | 17841.8..18751.3 | +0.1% | within spread | 18721.4 | 18568.1 | 17987.8 | 18018.2 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3022.2 | 2979.2..3147.2 | 3044.9 | 2976.7..3178.5 | +0.7% | within spread | 3137.6 | 3112.2 | 3040.9 | 3043.6 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1152.7 | 1127.0..1190.7 | 1155.2 | 1132.8..1181.9 | +0.2% | within spread | 1201.2 | 1192.4 | 1153.9 | 1156.1 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1484.0 | 1477.8..1527.4 | 1472.9 | 1442.0..1495.4 | -0.7% | within spread | 1544.9 | 1520.8 | 1486.0 | 1475.3 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1443.2 | 1404.6..1512.6 | 1429.8 | 1396.4..1540.1 | -0.9% | within spread | 1551.8 | 1515.6 | 1446.2 | 1440.3 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1441.9 | 1400.6..1499.9 | 1441.3 | 1400.2..1550.2 | -0.0% | within spread | 1472.1 | 1471.8 | 1442.2 | 1442.9 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1954.7 | 1914.5..2030.8 | 1951.5 | 1921.5..1987.5 | -0.2% | within spread | 2013.9 | 1992.0 | 1956.0 | 1948.2 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 483.3 | 472.1..496.8 | 481.6 | 463.9..507.2 | -0.3% | within spread | 496.0 | 496.9 | 484.1 | 484.1 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 475.7 | 460.5..491.6 | 474.6 | 462.8..486.6 | -0.2% | within spread | 507.7 | 503.5 | 480.9 | 480.6 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 481.3 | 471.3..503.4 | 479.9 | 470.5..497.9 | -0.3% | within spread | 494.7 | 496.6 | 482.2 | 481.7 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 480.8 | 470.2..499.7 | 480.4 | 470.0..527.6 | -0.1% | within spread | 496.0 | 496.6 | 481.1 | 481.7 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6087.9 | 6036.6..6181.0 | 6043.0 | 5983.0..6372.6 | -0.7% | within spread | 6397.9 | 6493.6 | 6111.4 | 6062.0 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2634.9 | 2578.9..2681.1 | 2607.6 | 2536.2..2729.5 | -1.0% | within spread | 2761.8 | 2745.9 | 2637.5 | 2618.5 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 909.5 | 888.0..942.4 | 908.2 | 874.0..954.7 | -0.1% | within spread | 976.4 | 963.2 | 918.4 | 911.5 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28313.0 | 27458.4..29185.4 | 28306.8 | 27492.4..28652.7 | -0.0% | within spread | 29244.5 | 29366.0 | 28296.5 | 28302.9 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4223.9 | 4163.4..4334.0 | 4221.3 | 4094.6..4411.8 | -0.1% | within spread | 4407.2 | 4404.2 | 4230.8 | 4230.4 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1278.1 | 1234.0..1295.8 | 1268.8 | 1217.9..1315.3 | -0.7% | within spread | 1339.7 | 1333.7 | 1291.0 | 1276.4 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 96.8 | 94.6..97.0 | 95.3 | 90.2..100.8 | -1.5% | within spread | 110.6 | 113.1 | 97.8 | 97.2 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 709.3 | 671.1..794.4 | 707.7 | 666.6..728.8 | -0.2% | within spread | 769.9 | 752.1 | 708.4 | 700.6 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 116.0 | 113.3..116.3 | 115.7 | 112.7..116.1 | -0.2% | within spread | 136.4 | 129.2 | 119.2 | 117.2 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 98.6 | 96.2..101.1 | 98.2 | 93.9..99.4 | -0.5% | within spread | 131.2 | 126.1 | 102.4 | 100.6 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 237.0 | 234.3..243.0 | 237.4 | 232.0..244.9 | +0.2% | within spread | 263.7 | 265.7 | 242.4 | 242.1 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 383.0 | 373.2..395.4 | 385.0 | 373.1..389.1 | +0.5% | within spread | 390.6 | 393.4 | 382.5 | 386.7 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 249.1 | 246.5..253.7 | 248.8 | 243.6..255.1 | -0.1% | within spread | 254.3 | 254.8 | 248.8 | 249.2 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 239.7 | 233.9..243.3 | 237.8 | 232.0..257.1 | -0.8% | within spread | 246.9 | 254.3 | 240.2 | 239.9 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 860.8 | 844.0..913.1 | 856.0 | 830.1..869.4 | -0.6% | within spread | 949.6 | 892.5 | 872.3 | 859.0 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 232.7 | 226.5..252.6 | 231.8 | 223.7..239.3 | -0.4% | within spread | 266.1 | 253.9 | 236.6 | 235.2 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 196.3 | 187.8..197.9 | 196.4 | 187.6..200.6 | +0.1% | within spread | 211.8 | 215.5 | 196.9 | 197.0 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2550.8 | 2470.5..2706.4 | 2547.5 | 2488.2..2614.4 | -0.1% | within spread | 2653.7 | 2662.8 | 2560.5 | 2558.2 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1018.3 | 985.8..1026.5 | 1009.6 | 972.7..1027.7 | -0.9% | within spread | 1074.5 | 1041.2 | 1026.6 | 1014.5 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 976.4 | 939.9..991.3 | 966.4 | 933.5..1000.1 | -1.0% | within spread | 1021.5 | 1021.1 | 979.9 | 968.9 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1090462.5 | 1037713.0..1540112.0 | 1085435.0 | 1053990.0..1232009.0 | -0.5% | within spread | 1187874.0 | 1142920.5 | 1102349.0 | 1081339.9 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 85093.0 | 40220.0..94172.0 | 44300.0 | 41692.0..92747.0 | -47.9% | within spread | 112361.0 | 85037.5 | 73622.3 | 57318.5 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 43305.0 | 42475.0..48046.0 | 44524.5 | 42586.0..47688.0 | +2.8% | within spread | 48655.5 | 45586.0 | 44044.6 | 45372.5 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7825.0 | 6392.0..8995.0 | 7213.0 | 6393.0..7900.0 | -7.8% | within spread | 8691.0 | 8335.0 | 8006.1 | 7890.0 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 96764543.0 | 94579919.0..98409797.0 | 97029641.0 | 95524237.0..98308055.0 | +0.3% | within spread | 99145477.0 | 98655470.5 | 96710972.4 | 97048390.5 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6739972.0 | 6675673.0..6798598.0 | 6822602.5 | 6639029.0..6976397.0 | +1.2% | within spread | 7154908.5 | 7290259.0 | 6794244.8 | 6862141.6 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 94791881.0 | 92395211.0..96288372.0 | 95657089.5 | 92994650.0..95996601.0 | +0.9% | within spread | 96511704.5 | 96763073.0 | 94982891.5 | 95655121.6 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6615148.5 | 6478990.0..6763720.0 | 6661091.5 | 6485520.0..6826835.0 | +0.7% | within spread | 6904814.0 | 7017201.0 | 6629368.1 | 6701505.1 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1180.7 | 1139.1..1206.4 | 1173.2 | 1134.1..1229.2 | -0.6% | within spread | 1219.0 | 1219.0 | 1189.3 | 1176.2 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10813.2 | 10570.1..10993.2 | 10749.6 | 10424.1..11043.4 | -0.6% | within spread | 11075.9 | 10984.4 | 10823.6 | 10763.7 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3073.5 | 2989.8..3218.1 | 3048.5 | 3026.9..3118.5 | -0.8% | within spread | 3115.9 | 3123.2 | 3072.7 | 3062.4 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2444.3 | 2391.5..2499.7 | 2422.3 | 2365.1..2478.9 | -0.9% | within spread | 2577.9 | 2482.1 | 2457.3 | 2442.4 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1163.9 | 1150.7..1185.5 | 1162.6 | 1131.5..1230.9 | -0.1% | within spread | 1188.3 | 1175.4 | 1168.1 | 1164.1 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10763.6 | 10516.4..10966.1 | 10754.7 | 10407.3..10995.8 | -0.1% | within spread | 10999.9 | 10883.7 | 10774.6 | 10769.8 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3059.4 | 3011.7..3240.8 | 3048.7 | 2956.3..3125.4 | -0.3% | within spread | 3179.6 | 3109.4 | 3076.6 | 3062.3 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2426.9 | 2338.4..2475.4 | 2431.2 | 2392.6..2457.8 | +0.2% | within spread | 2492.5 | 2481.6 | 2427.8 | 2437.1 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2032.0 | 1986.5..2593.5 | 1964.1 | 1916.9..2158.1 | -3.3% | within spread | 2188.1 | 2173.0 | 2070.3 | 2012.4 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28364.3 | 27622.0..28921.9 | 26626.4 | 25885.3..27437.9 | -6.1% | new faster | 29192.4 | 27374.0 | 28644.0 | 26705.3 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7289.3 | 6979.1..8043.2 | 6975.3 | 6853.0..7064.5 | -4.3% | within spread | 7595.4 | 7183.0 | 7312.7 | 6965.7 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12048.4 | 11815.6..12451.2 | 11935.9 | 11431.3..12546.7 | -0.9% | within spread | 12624.6 | 12338.2 | 12125.3 | 11950.0 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2062.2 | 2035.2..2076.8 | 1991.1 | 1932.9..2056.6 | -3.4% | within spread | 2108.0 | 2060.1 | 2074.4 | 2004.3 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 28096.8 | 27799.5..28798.9 | 26612.4 | 26194.3..27621.2 | -5.3% | new faster | 28414.1 | 27041.0 | 28108.4 | 26631.7 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7280.8 | 7193.5..7824.1 | 6981.1 | 6818.1..7149.4 | -4.1% | new faster | 7431.3 | 7116.1 | 7302.4 | 6995.6 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10434.8 | 10206.0..10630.0 | 10292.1 | 10126.6..10426.0 | -1.4% | within spread | 10706.1 | 10527.2 | 10445.0 | 10314.8 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1239236.0 | 999985.0..1444236.0 | 1248370.5 | 1041226.0..1356410.0 | +0.7% | within spread | 1618965.5 | 1463076.5 | 399835.9 | 406728.3 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 455583.5 | 414355.0..510000.0 | 479702.0 | 426842.0..544988.0 | +5.3% | within spread | 690019.5 | 684374.5 | 115981.8 | 118208.9 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1112262.0 | 990165.0..2097734.0 | 1113213.5 | 995785.0..1330382.0 | +0.1% | within spread | 1427020.0 | 1239403.5 | 387846.0 | 356679.9 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 429529.5 | 405176.0..474380.0 | 451655.5 | 392175.0..569083.0 | +5.2% | within spread | 514713.5 | 549825.5 | 115561.4 | 122479.3 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 67735447.5 | 65839163.0..70106605.0 | 68074777.5 | 67114192.0..69738614.0 | +0.5% | within spread | 69171872.0 | 70118496.5 | 66727497.2 | 66800734.4 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 4782980.0 | 2721284.0..5407199.0 | 5206110.0 | 3551760.0..5541283.0 | +8.8% | within spread | 5604776.0 | 5760460.5 | 4005428.6 | 4309693.3 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 33894105.0 | 32212014.0..34628686.0 | 34359887.5 | 33060527.0..35142844.0 | +1.4% | within spread | 35035808.0 | 35530263.5 | 32896064.5 | 33136142.7 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 2628051.5 | 1533531.0..3049229.0 | 2981810.0 | 1762304.0..3112502.0 | +13.5% | within spread | 3223387.5 | 3225739.0 | 1868393.1 | 2056070.5 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 798.0 | 765.9..900.8 | 781.0 | 762.9..799.3 | -2.1% | within spread | 836.9 | 812.4 | 804.2 | 788.4 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 800.0 | 773.4..826.5 | 785.9 | 773.1..817.4 | -1.8% | within spread | 841.2 | 828.0 | 801.6 | 792.1 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 788.2 | 765.8..838.0 | 774.4 | 754.5..806.8 | -1.7% | within spread | 801.4 | 816.1 | 789.0 | 786.4 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 790.3 | 769.0..836.0 | 791.1 | 771.7..796.6 | +0.1% | within spread | 819.6 | 815.8 | 792.2 | 791.6 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 784.7 | 758.3..793.1 | 783.0 | 766.8..794.7 | -0.2% | within spread | 804.5 | 818.5 | 783.2 | 787.7 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 785.8 | 748.8..799.7 | 782.6 | 765.6..796.4 | -0.4% | within spread | 796.5 | 795.6 | 786.7 | 782.4 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3468.5 | 3399.4..3808.8 | 3479.5 | 3281.8..3750.6 | +0.3% | within spread | 40790.4 | 41301.0 | 157.2 | 155.7 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 247.3 | 228.1..262.3 | 232.2 | 208.0..262.4 | -6.1% | within spread | 437.8 | 410.6 | 466.1 | 440.3 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 150.3 | 122.0..168.8 | 145.5 | 132.5..181.7 | -3.1% | within spread | 261.5 | 255.8 | 269.4 | 255.1 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 137.4 | 123.6..178.0 | 134.1 | 122.3..149.5 | -2.4% | within spread | 222.0 | 225.5 | 258.5 | 247.7 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 18854.9 | 17833.5..20774.0 | 19568.9 | 15727.7..20357.9 | +3.8% | within spread | 18854.9 | 19568.9 | 185.2 | 183.6 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 32397.0 | 30956.2..37640.8 | 33885.5 | 31900.6..37243.4 | +4.6% | within spread | 32397.0 | 33885.5 | 88.2 | 86.1 |
