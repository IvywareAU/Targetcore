Sides: {"old": "old tc=204b03e mc=02f16d2", "new": "new tc=0dbdf3d mc=31ed308", "unittests": "03afccc", "cxx": "g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0"}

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
| mfcstd | con_churn | cycles=20 | ns | 10/10 | 8341519.8 | 7945582.8..9662978.5 | 8531668.7 | 7540408.5..10764201.4 | +2.3% | within spread | 19396680.5 | 31284598.7 |  |  |
| mfcstd | con_enum | K=16 | ns | 10/10 | 1129.0 | 1113.5..1221.6 | 1127.2 | 1112.1..1275.6 | -0.2% | within spread | 1280.0 | 1536.2 |  |  |
| mfcstd | con_enum | K=64 | ns | 10/10 | 7701.0 | 7462.1..8309.0 | 6223.7 | 6109.3..6282.1 | -19.2% | new faster | 10070.9 | 6795.2 |  |  |
| mfcstd | con_retain | K=16 | ns | 10/10 | 406.8 | 400.7..416.2 | 409.6 | 403.7..450.1 | +0.7% | within spread | 441.9 | 610.2 |  |  |
| mfcstd | con_retain | K=64 | ns | 10/10 | 1410.9 | 1394.0..1452.2 | 1407.6 | 1400.9..1427.2 | -0.2% | within spread | 1546.0 | 1620.6 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=1024 | ns | 10/10 | 95.7 | 95.2..99.9 | 52.3 | 52.0..52.8 | -45.3% | new faster | 126.1 | 68.5 |  |  |
| mfcstd | con_sendq_get | mix=mixed,N=64 | ns | 10/10 | 91.6 | 91.1..97.3 | 53.5 | 52.3..61.0 | -41.6% | new faster | 107.4 | 61.4 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=1024 | ns | 10/10 | 91.3 | 90.2..110.1 | 51.5 | 51.2..52.5 | -43.6% | new faster | 126.2 | 73.8 |  |  |
| mfcstd | con_sendq_get | mix=normal,N=64 | ns | 10/10 | 87.4 | 34.3..95.7 | 52.0 | 18.3..55.8 | -40.5% | within spread | 108.4 | 68.7 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=1024 | ns | 10/10 | 238008.3 | 232699.7..244595.2 | 236180.1 | 233559.8..243131.2 | -0.8% | within spread | 250290.7 | 257685.1 |  |  |
| mfcstd | con_sendq_post | mix=mixed,N=64 | ns | 10/10 | 14681.2 | 14539.5..16917.4 | 14798.5 | 13814.1..15668.3 | +0.8% | within spread | 16112.2 | 15746.9 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=1024 | ns | 10/10 | 344.2 | 330.1..425.8 | 303.2 | 296.8..356.7 | -11.9% | within spread | 476.3 | 453.4 |  |  |
| mfcstd | con_sendq_post | mix=normal,N=64 | ns | 10/10 | 334.1 | 125.6..352.8 | 292.5 | 109.1..314.6 | -12.5% | within spread | 628.0 | 525.8 |  |  |
| mfcstd | hub_exists | H=32,T=1 | ns | 10/10 | 64.6 | 52.6..86.0 | 61.8 | 51.9..68.1 | -4.4% | within spread | 86.6 | 75.1 |  |  |
| mfcstd | hub_exists | H=32,T=4 | ns | 10/10 | 473.9 | 454.5..522.7 | 496.2 | 468.8..534.9 | +4.7% | within spread | 547.1 | 550.4 |  |  |
| mfcstd | hub_in_process | H=32,T=1 | ns | 10/10 | 103.2 | 94.5..112.5 | 115.4 | 100.5..128.1 | +11.8% | within spread | 130.8 | 131.9 |  |  |
| mfcstd | hub_in_process | H=32,T=4 | ns | 10/10 | 1061.0 | 1030.6..1101.2 | 1116.2 | 1097.1..1171.3 | +5.2% | within spread | 1126.9 | 1197.0 |  |  |
| mfcstd | pump_cycle | N=1024 | ns | 10/10 | 82.8 | 80.3..86.6 | 36.2 | 35.5..37.2 | -56.3% | new faster | 107.3 | 48.1 |  |  |
| mfcstd | pump_cycle | N=64 | ns | 10/10 | 69.1 | 18.0..71.7 | 28.1 | 27.9..30.1 | -59.3% | within spread | 218.5 | 54.1 |  |  |
| mfcstd | pump_exists | H=32,T=1 | ns | 10/10 | 69.5 | 54.6..85.5 | 74.5 | 58.6..92.7 | +7.1% | within spread | 92.5 | 97.2 |  |  |
| mfcstd | pump_exists | H=32,T=4 | ns | 10/10 | 707.1 | 679.6..732.3 | 761.2 | 722.6..916.5 | +7.7% | within spread | 762.7 | 789.2 |  |  |
| mfcstd | pump_post | N=1024 | ns | 10/10 | 2590.4 | 2428.7..2725.0 | 2469.4 | 2412.1..2627.4 | -4.7% | within spread | 3532.3 | 3213.5 |  |  |
| mfcstd | pump_post | N=64 | ns | 10/10 | 2247.2 | 1052.9..4134.0 | 2270.9 | 2245.0..2438.5 | +1.1% | within spread | 6049.7 | 4286.5 |  |  |
| mfcstd | sink_churn | N=0 | ns | 10/10 | 200.9 | 191.5..434.3 | 217.3 | 213.1..463.5 | +8.2% | within spread | 297.4 | 257.9 |  |  |
| mfcstd | sink_churn | N=1024 | ns | 10/10 | 9424.3 | 9303.4..10516.9 | 2003.0 | 1961.4..2702.9 | -78.7% | new faster | 11330.5 | 2355.9 |  |  |
| mfcstd | sink_churn | N=64 | ns | 10/10 | 367.0 | 365.0..380.0 | 265.0 | 256.7..298.7 | -27.8% | new faster | 526.6 | 338.6 |  |  |
| mfcstd | sink_enum | N=0 | ns | 10/10 | 9.8 | 9.8..18.6 | 10.5 | 10.5..19.7 | +7.2% | within spread | 31.6 | 22.6 |  |  |
| mfcstd | sink_enum | N=1024 | ns | 10/10 | 1454726.5 | 1431501.7..1548127.8 | 287418.3 | 284336.6..377270.0 | -80.2% | new faster | 1563062.7 | 298059.4 |  |  |
| mfcstd | sink_enum | N=64 | ns | 10/10 | 2735.0 | 2582.2..2821.4 | 1553.3 | 1467.4..1714.0 | -43.2% | new faster | 3191.5 | 1976.2 |  |  |
| mfcstd | timer_kill | D=16 | ns | 10/10 | 322.7 | 315.6..421.4 | 287.7 | 221.0..399.2 | -10.8% | within spread | 501.3 | 376.7 |  |  |
| mfcstd | timer_kill | D=250 | ns | 10/10 | 441.9 | 433.8..849.2 | 335.1 | 330.5..753.5 | -24.2% | within spread | 738.9 | 573.5 |  |  |
| mfcstd | timer_set | D=16 | ns | 10/10 | 509.5 | 496.0..805.1 | 465.1 | 461.6..779.1 | -8.7% | within spread | 1477.6 | 1118.3 |  |  |
| mfcstd | timer_set | D=250 | ns | 10/10 | 514.4 | 501.7..970.8 | 402.9 | 315.9..907.2 | -21.7% | within spread | 849.0 | 679.1 |  |  |
| msgcore_bench | attr_declare | 8 | ns/8attrs | 10/10 | 30998.2 | 30457.6..31780.8 | 29786.0 | 29432.7..30009.0 | -3.9% | new faster | 31903.6 | 30228.4 | 31045.8 | 29729.8 |
| msgcore_bench | attr_read | 8 | ns/8reads | 10/10 | 8253.6 | 8220.0..8489.7 | 8297.7 | 8211.5..8779.2 | +0.5% | within spread | 8545.9 | 8583.2 | 8293.1 | 8295.9 |
| msgcore_bench | blob_get | 4096B | ns/op | 10/10 | 150.5 | 150.1..150.8 | 152.7 | 147.4..171.1 | +1.5% | within spread | 170.1 | 175.0 | 152.7 | 156.7 |
| msgcore_bench | blob_get | 64B | ns/op | 10/10 | 126.5 | 126.1..130.3 | 126.6 | 123.5..128.1 | +0.1% | within spread | 144.6 | 141.1 | 129.1 | 129.3 |
| msgcore_bench | blob_set | 4096B | ns/op | 10/10 | 196.8 | 196.0..201.3 | 197.2 | 190.9..256.6 | +0.2% | within spread | 215.1 | 222.8 | 200.6 | 203.5 |
| msgcore_bench | blob_set | 64B | ns/op | 10/10 | 168.9 | 168.8..173.0 | 169.0 | 165.2..171.2 | +0.1% | within spread | 189.2 | 188.4 | 172.2 | 172.0 |
| msgcore_bench | build_flat | 1 | ns/msg | 10/10 | 12890.2 | 12612.6..13310.4 | 12803.3 | 12556.2..13319.1 | -0.7% | within spread | 13250.4 | 13279.5 | 12927.0 | 12871.0 |
| msgcore_bench | build_flat | 512 | ns/msg | 10/10 | 2635373.8 | 2599978.8..2696522.5 | 2628741.2 | 2606103.0..2772921.0 | -0.3% | within spread | 2710982.9 | 2786743.0 | 2640598.5 | 2680193.5 |
| msgcore_bench | build_flat | 64 | ns/msg | 10/10 | 367003.1 | 361602.7..375147.3 | 367845.7 | 360932.7..379986.3 | +0.2% | within spread | 382415.5 | 379273.2 | 367591.3 | 369214.2 |
| msgcore_bench | build_flat | 8 | ns/msg | 10/10 | 50569.7 | 49340.4..51566.2 | 49834.0 | 49078.1..51901.8 | -1.5% | within spread | 53565.4 | 52557.4 | 50721.2 | 50461.8 |
| msgcore_bench | build_nested | D1 | ns/msg | 10/10 | 13528.6 | 13425.7..13931.6 | 13754.8 | 13369.9..14199.9 | +1.7% | within spread | 14134.6 | 14582.7 | 13585.2 | 13785.4 |
| msgcore_bench | build_nested | D16 | ns/msg | 10/10 | 125199.7 | 124551.2..129446.4 | 126187.2 | 124238.5..142494.9 | +0.8% | within spread | 130524.8 | 132268.1 | 125450.6 | 126765.4 |
| msgcore_bench | build_nested | D4 | ns/msg | 10/10 | 35882.6 | 35591.2..37204.4 | 36764.0 | 35735.2..37751.0 | +2.5% | within spread | 37027.3 | 38272.8 | 35902.2 | 36911.2 |
| msgcore_bench | capi_mgr | create+destroy | ns/op | 10/10 | 3033.3 | 3002.5..3103.1 | 3064.1 | 3018.7..5353.8 | +1.0% | within spread | 3154.0 | 3175.4 | 3048.4 | 3074.6 |
| msgcore_bench | drop_rebuild | 512 | ns/churn | 10/10 | 6487514.7 | 6385656.3..6754675.0 | 6426367.8 | 6330624.7..7835517.0 | -0.9% | within spread | 6662140.0 | 6633412.3 | 6493523.4 | 6477070.4 |
| msgcore_bench | drop_rebuild | 64 | ns/churn | 10/10 | 396820.0 | 389119.3..423995.8 | 398449.6 | 392942.2..436444.9 | +0.4% | within spread | 407608.0 | 413797.0 | 397437.4 | 400272.4 |
| msgcore_bench | exists_hit_alt | 1 | ns/op | 10/10 | 1421.8 | 1415.8..1541.0 | 1444.0 | 1418.2..1472.4 | +1.6% | within spread | 1485.4 | 1499.2 | 1425.0 | 1446.6 |
| msgcore_bench | exists_hit_alt | 512 | ns/op | 10/10 | 19015.6 | 18810.0..19866.0 | 18886.1 | 18766.1..19647.8 | -0.7% | within spread | 19828.5 | 19437.0 | 19125.5 | 18918.8 |
| msgcore_bench | exists_hit_alt | 64 | ns/op | 10/10 | 3831.0 | 3770.2..3964.2 | 3830.7 | 3754.1..4057.5 | -0.0% | within spread | 4082.9 | 3946.1 | 3837.9 | 3833.3 |
| msgcore_bench | exists_hit_alt | 8 | ns/op | 10/10 | 1882.4 | 1867.8..1907.8 | 1918.1 | 1874.7..2149.5 | +1.9% | within spread | 1929.2 | 1956.2 | 1884.0 | 1913.1 |
| msgcore_bench | fieldref_read | 1 | ns/op | 10/10 | 1076.6 | 1062.7..1127.2 | 1090.8 | 1063.4..1117.8 | +1.3% | within spread | 1102.0 | 1109.6 | 1077.0 | 1090.1 |
| msgcore_bench | fieldref_read | 512 | ns/op | 10/10 | 1072.4 | 1054.5..1210.1 | 1070.3 | 1057.7..1093.5 | -0.2% | within spread | 1149.4 | 1152.2 | 1080.9 | 1078.0 |
| msgcore_bench | fieldref_read | 64 | ns/op | 10/10 | 1072.4 | 1060.4..1140.0 | 1080.8 | 1066.1..1185.3 | +0.8% | within spread | 1109.9 | 1124.2 | 1072.9 | 1082.1 |
| msgcore_bench | fieldref_read | 8 | ns/op | 10/10 | 1078.1 | 1062.6..1116.9 | 1070.1 | 1063.1..1223.0 | -0.7% | within spread | 1106.3 | 1104.8 | 1081.2 | 1073.2 |
| msgcore_bench | fieldref_write | 1 | ns/op | 10/10 | 1276.1 | 1258.9..1323.5 | 1287.5 | 1263.7..1306.9 | +0.9% | within spread | 1300.1 | 1335.7 | 1277.8 | 1296.5 |
| msgcore_bench | fieldref_write | 512 | ns/op | 10/10 | 1277.5 | 1253.2..1516.4 | 1263.2 | 1253.8..1299.4 | -1.1% | within spread | 1380.8 | 1340.6 | 1287.1 | 1271.5 |
| msgcore_bench | fieldref_write | 64 | ns/op | 10/10 | 1271.2 | 1261.9..1288.1 | 1280.4 | 1261.8..1330.4 | +0.7% | within spread | 1313.6 | 1313.6 | 1273.1 | 1279.5 |
| msgcore_bench | fieldref_write | 8 | ns/op | 10/10 | 1274.8 | 1262.4..1404.8 | 1267.0 | 1259.5..1435.3 | -0.6% | within spread | 1319.6 | 1293.9 | 1277.3 | 1269.4 |
| msgcore_bench | growth | 1MB | ns/msg | 10/10 | 2576152.6 | 2491902.0..3034022.5 | 2520358.2 | 2469952.2..3014482.2 | -2.2% | within spread | 2840797.0 | 2783842.8 | 2589169.6 | 2538347.2 |
| msgcore_bench | growth | 64KB | ns/msg | 10/10 | 110285.2 | 107466.9..119765.1 | 108207.9 | 106986.1..128797.9 | -1.9% | within spread | 116003.0 | 112909.9 | 111013.6 | 108374.7 |
| msgcore_bench | handler_read | 512/fwd | ns/8reads | 10/10 | 147047.0 | 144949.1..156139.1 | 147556.5 | 145132.9..162079.1 | +0.3% | within spread | 152364.9 | 154218.6 | 147186.5 | 148013.1 |
| msgcore_bench | handler_read | 512/random | ns/8reads | 10/10 | 146306.0 | 144548.1..148970.2 | 147769.2 | 145121.3..150348.9 | +1.0% | within spread | 151184.0 | 154613.5 | 146573.2 | 149128.6 |
| msgcore_bench | handler_read | 512/rev | ns/8reads | 10/10 | 146830.9 | 144574.3..155188.5 | 147293.9 | 144440.5..153265.4 | +0.3% | within spread | 149748.1 | 157783.7 | 146910.5 | 148875.8 |
| msgcore_bench | handler_read | 64/fwd | ns/8reads | 10/10 | 24883.4 | 24604.2..25339.8 | 24836.7 | 24448.8..25517.2 | -0.2% | within spread | 25667.1 | 25534.8 | 24946.8 | 24910.7 |
| msgcore_bench | handler_read | 64/random | ns/8reads | 10/10 | 24836.1 | 24548.9..25986.0 | 24790.8 | 24438.2..26350.4 | -0.2% | within spread | 25283.0 | 25556.5 | 24809.5 | 24866.0 |
| msgcore_bench | handler_read | 64/rev | ns/8reads | 10/10 | 24783.5 | 24525.4..25523.7 | 24829.0 | 24411.1..27694.0 | +0.2% | within spread | 26078.6 | 25820.4 | 25019.3 | 24845.4 |
| msgcore_bench | heap_copy | 512 | ns/copy | 10/10 | 3688100.6 | 3635855.5..3861247.6 | 3716664.0 | 3678758.1..4127153.2 | +0.8% | within spread | 3783939.7 | 3827510.8 | 3692960.8 | 3733018.2 |
| msgcore_bench | heap_copy | 64 | ns/copy | 10/10 | 273480.4 | 270166.9..279097.4 | 273423.5 | 270147.3..301762.9 | -0.0% | within spread | 282437.2 | 282143.6 | 274323.5 | 273285.2 |
| msgcore_bench | list_append | 512 | ns/elem | 10/10 | 892.8 | 881.6..918.7 | 786.8 | 777.3..844.1 | -11.9% | new faster | 940.7 | 829.6 | 894.5 | 790.1 |
| msgcore_bench | list_append | 64 | ns/elem | 10/10 | 909.4 | 902.4..944.0 | 782.6 | 777.5..809.6 | -13.9% | new faster | 942.3 | 808.8 | 911.3 | 783.7 |
| msgcore_bench | list_fill_drophead | 512 | ns/list | 10/10 | 534125.2 | 527396.4..556246.5 | 474582.5 | 472456.0..480210.9 | -11.1% | new faster | 549967.9 | 495224.8 | 536628.4 | 475476.2 |
| msgcore_bench | list_fill_drophead | 64 | ns/list | 10/10 | 68016.8 | 67030.2..79983.7 | 60270.6 | 59053.2..61437.3 | -11.4% | new faster | 70168.8 | 63572.9 | 68196.8 | 60676.0 |
| msgcore_bench | list_walk | 512 | ns/elem | 10/10 | 143.6 | 142.4..144.9 | 144.3 | 142.9..146.7 | +0.5% | within spread | 146.5 | 149.7 | 143.7 | 144.8 |
| msgcore_bench | list_walk | 64 | ns/elem | 10/10 | 144.0 | 142.7..150.2 | 144.2 | 143.2..148.1 | +0.1% | within spread | 153.0 | 150.0 | 144.3 | 144.6 |
| msgcore_bench | lookup_alt | 1 | ns/op | 10/10 | 487.9 | 484.5..498.6 | 487.3 | 483.4..506.2 | -0.1% | within spread | 498.4 | 499.0 | 488.7 | 488.2 |
| msgcore_bench | lookup_alt | 512 | ns/op | 10/10 | 18145.0 | 18019.4..19092.3 | 18405.9 | 17978.0..19434.8 | +1.4% | within spread | 18573.7 | 19942.0 | 18175.7 | 18619.7 |
| msgcore_bench | lookup_alt | 64 | ns/op | 10/10 | 3064.6 | 3029.8..3272.2 | 3048.2 | 3008.1..3150.3 | -0.5% | within spread | 3273.0 | 3121.2 | 3087.6 | 3066.9 |
| msgcore_bench | lookup_alt | 8 | ns/op | 10/10 | 1157.9 | 1149.7..1179.2 | 1180.8 | 1151.6..1327.7 | +2.0% | within spread | 1179.2 | 1208.5 | 1158.0 | 1181.7 |
| msgcore_bench | lookup_miss | 1 | ns/op | 10/10 | 1493.8 | 1486.8..1541.8 | 1502.2 | 1490.0..1564.1 | +0.6% | within spread | 1515.3 | 1538.3 | 1495.5 | 1509.0 |
| msgcore_bench | lookup_miss | 512 | ns/op | 10/10 | 1456.5 | 1430.1..1530.7 | 1457.8 | 1440.1..1612.9 | +0.1% | within spread | 1522.1 | 1547.3 | 1462.6 | 1465.9 |
| msgcore_bench | lookup_miss | 64 | ns/op | 10/10 | 1458.3 | 1441.1..1497.8 | 1463.1 | 1455.0..1507.2 | +0.3% | within spread | 1511.9 | 1534.7 | 1465.5 | 1472.6 |
| msgcore_bench | lookup_miss | 8 | ns/op | 10/10 | 1973.7 | 1964.5..2050.5 | 1998.1 | 1965.6..2242.2 | +1.2% | within spread | 2049.0 | 2051.3 | 1975.7 | 2003.2 |
| msgcore_bench | lookup_repeat | 1 | ns/op | 10/10 | 485.0 | 479.5..493.3 | 484.0 | 481.1..506.4 | -0.2% | within spread | 503.4 | 504.1 | 486.1 | 484.6 |
| msgcore_bench | lookup_repeat | 512 | ns/op | 10/10 | 484.6 | 475.9..509.3 | 488.1 | 476.1..595.5 | +0.7% | within spread | 533.2 | 511.9 | 487.5 | 490.3 |
| msgcore_bench | lookup_repeat | 64 | ns/op | 10/10 | 483.4 | 481.4..504.9 | 486.3 | 483.2..535.3 | +0.6% | within spread | 498.4 | 502.5 | 484.7 | 487.9 |
| msgcore_bench | lookup_repeat | 8 | ns/op | 10/10 | 484.2 | 481.0..491.5 | 487.1 | 481.3..496.6 | +0.6% | within spread | 503.5 | 503.6 | 486.5 | 488.6 |
| msgcore_bench | msg_new | empty | ns/msg | 10/10 | 6149.9 | 6054.5..6288.0 | 6211.4 | 6003.6..6448.6 | +1.0% | within spread | 6418.8 | 6534.9 | 6176.0 | 6220.6 |
| msgcore_bench | msg_new | heap_only | ns/msg | 10/10 | 2656.4 | 2633.9..2774.1 | 2651.5 | 2618.4..2727.9 | -0.2% | within spread | 2781.0 | 2834.8 | 2670.2 | 2668.4 |
| msgcore_bench | recv_adopt | 1 | ns/msg | 10/10 | 918.0 | 909.5..937.4 | 910.4 | 903.3..938.6 | -0.8% | within spread | 969.9 | 1007.0 | 921.7 | 915.7 |
| msgcore_bench | recv_adopt | 512 | ns/msg | 10/10 | 28754.7 | 28177.7..28945.7 | 28663.6 | 27840.6..29468.7 | -0.3% | within spread | 29858.1 | 31095.3 | 28864.9 | 28890.5 |
| msgcore_bench | recv_adopt | 64 | ns/msg | 10/10 | 4237.7 | 4216.4..4863.9 | 4231.8 | 4205.4..4397.2 | -0.1% | within spread | 4369.5 | 4399.4 | 4250.4 | 4235.2 |
| msgcore_bench | recv_adopt | 8 | ns/msg | 10/10 | 1285.8 | 1266.4..1338.2 | 1281.1 | 1262.2..1332.6 | -0.4% | within spread | 1368.2 | 1361.2 | 1299.5 | 1291.5 |
| msgcore_bench | serialize | 1 | ns/msg | 10/10 | 96.8 | 96.7..99.3 | 96.0 | 95.6..96.3 | -0.8% | new faster | 112.0 | 111.1 | 98.8 | 97.9 |
| msgcore_bench | serialize | 512 | ns/msg | 10/10 | 743.2 | 729.8..824.4 | 728.9 | 700.9..761.3 | -1.9% | within spread | 871.7 | 818.6 | 742.2 | 726.7 |
| msgcore_bench | serialize | 64 | ns/msg | 10/10 | 116.2 | 115.9..141.7 | 115.5 | 114.8..119.9 | -0.6% | within spread | 141.6 | 135.1 | 119.9 | 118.3 |
| msgcore_bench | serialize | 8 | ns/msg | 10/10 | 98.6 | 98.4..105.7 | 98.0 | 97.2..111.4 | -0.7% | within spread | 123.7 | 119.2 | 100.9 | 101.2 |
| msgcore_bench | vect_walk | 1 | ns/elem | 10/10 | 240.6 | 237.3..252.3 | 239.4 | 234.2..268.2 | -0.5% | within spread | 299.3 | 287.8 | 247.8 | 245.6 |
| msgcore_bench | vect_walk | 512 | ns/elem | 10/10 | 386.8 | 382.0..408.7 | 384.3 | 382.5..429.9 | -0.7% | within spread | 392.1 | 393.2 | 387.2 | 384.4 |
| msgcore_bench | vect_walk | 64 | ns/elem | 10/10 | 251.8 | 248.2..286.4 | 250.5 | 248.4..274.8 | -0.5% | within spread | 256.4 | 257.8 | 251.8 | 250.4 |
| msgcore_bench | vect_walk | 8 | ns/elem | 10/10 | 240.3 | 237.5..254.3 | 240.5 | 238.0..271.0 | +0.1% | within spread | 257.2 | 253.5 | 242.7 | 241.9 |
| msgcore_bench | wstr_get | 1024 | ns/op | 10/10 | 863.4 | 855.4..892.9 | 860.4 | 849.9..1183.6 | -0.3% | within spread | 926.8 | 921.3 | 866.5 | 870.5 |
| msgcore_bench | wstr_get | 64 | ns/op | 10/10 | 233.6 | 231.3..236.0 | 233.9 | 230.0..267.5 | +0.1% | within spread | 263.7 | 260.0 | 237.3 | 238.4 |
| msgcore_bench | wstr_get | 8 | ns/op | 10/10 | 196.4 | 193.4..199.5 | 196.8 | 187.6..226.2 | +0.2% | within spread | 211.9 | 222.9 | 198.6 | 198.4 |
| msgcore_bench | wstr_set | 1024 | ns/op | 10/10 | 2553.6 | 2527.0..2602.6 | 2532.3 | 2499.9..3495.8 | -0.8% | within spread | 2654.8 | 2661.6 | 2562.4 | 2543.6 |
| msgcore_bench | wstr_set | 64 | ns/op | 10/10 | 1023.3 | 1008.8..1033.3 | 1019.5 | 1010.0..1374.3 | -0.4% | within spread | 1088.9 | 1122.7 | 1031.3 | 1030.8 |
| msgcore_bench | wstr_set | 8 | ns/op | 10/10 | 976.8 | 964.5..1007.7 | 975.1 | 972.2..1258.5 | -0.2% | within spread | 1031.6 | 1029.0 | 982.9 | 983.0 |
| msgstore_bench | load | 1MB | ns/load | 10/10 | 1102283.0 | 1070225.0..1700431.0 | 1111220.5 | 1055638.0..1305032.0 | +0.8% | within spread | 1151923.0 | 1193371.5 | 1102244.4 | 1117270.3 |
| msgstore_bench | load | 64KB | ns/load | 10/10 | 43724.5 | 42239.0..93873.0 | 44194.5 | 42017.0..95908.0 | +1.1% | within spread | 81508.0 | 58359.5 | 47182.7 | 44544.7 |
| msgstore_bench | load_read | 1MB | ns/load | 10/10 | 45406.5 | 43019.0..47535.0 | 44935.0 | 42925.0..285186.0 | -1.0% | within spread | 57700.5 | 50667.0 | 48314.7 | 47285.1 |
| msgstore_bench | load_read | 64KB | ns/load | 10/10 | 7423.5 | 6596.0..8029.0 | 6726.0 | 6434.0..8546.0 | -9.4% | within spread | 8438.5 | 8142.0 | 7719.3 | 7106.3 |
| msgstore_bench | populate | 1MB | ns/store | 10/10 | 100359526.5 | 97353211.0..118968011.0 | 98404268.0 | 96390368.0..101772105.0 | -1.9% | within spread | 105498898.0 | 100111030.0 | 100980680.0 | 98225238.1 |
| msgstore_bench | populate | 64KB | ns/store | 10/10 | 6833266.5 | 6702816.0..10476902.0 | 6800439.0 | 6691066.0..7085366.0 | -0.5% | within spread | 7346325.5 | 7360586.0 | 6897788.5 | 6850902.1 |
| msgstore_bench | populate_presized | 1MB | ns/store | 10/10 | 96001703.5 | 95080622.0..115175934.0 | 96436538.0 | 95331935.0..101199984.0 | +0.5% | within spread | 100873078.5 | 98798566.0 | 97358771.7 | 96422728.1 |
| msgstore_bench | populate_presized | 64KB | ns/store | 10/10 | 6652039.5 | 6611664.0..11392839.0 | 6656726.5 | 6601420.0..6938640.0 | +0.1% | within spread | 6909165.5 | 6926060.0 | 6683708.1 | 6703469.2 |
| msgstore_bench | pos2path | 1MB/depth1 | ns/op | 10/10 | 1178.6 | 1162.9..1198.7 | 1173.3 | 1159.6..1235.3 | -0.4% | within spread | 1213.5 | 1199.6 | 1181.5 | 1177.8 |
| msgstore_bench | pos2path | 1MB/depth16 | ns/op | 10/10 | 10852.0 | 10751.9..11001.3 | 10909.0 | 10800.0..11712.7 | +0.5% | within spread | 10992.3 | 11044.7 | 10862.1 | 10924.1 |
| msgstore_bench | pos2path | 1MB/depth4 | ns/op | 10/10 | 3083.4 | 3053.3..3138.2 | 3058.9 | 3043.2..3193.6 | -0.8% | within spread | 3160.8 | 3121.2 | 3089.5 | 3066.2 |
| msgstore_bench | pos2path | 1MB/lastrec | ns/op | 10/10 | 2452.4 | 2425.0..2464.5 | 2460.8 | 2428.4..2504.6 | +0.3% | within spread | 2520.4 | 2536.9 | 2459.4 | 2475.5 |
| msgstore_bench | pos2path | 64KB/depth1 | ns/op | 10/10 | 1169.2 | 1154.5..1323.8 | 1173.8 | 1163.4..1187.0 | +0.4% | within spread | 1194.5 | 1205.1 | 1174.5 | 1176.9 |
| msgstore_bench | pos2path | 64KB/depth16 | ns/op | 10/10 | 10870.7 | 10775.1..11451.8 | 10890.0 | 10742.3..11153.8 | +0.2% | within spread | 10994.4 | 11109.1 | 10869.9 | 10903.6 |
| msgstore_bench | pos2path | 64KB/depth4 | ns/op | 10/10 | 3077.4 | 3048.3..3845.3 | 3076.3 | 3047.0..3150.2 | -0.0% | within spread | 3167.3 | 3168.5 | 3092.4 | 3080.1 |
| msgstore_bench | pos2path | 64KB/lastrec | ns/op | 10/10 | 2457.9 | 2427.3..2507.3 | 2458.2 | 2414.5..2612.3 | +0.0% | within spread | 2568.2 | 2512.2 | 2469.1 | 2461.6 |
| msgstore_bench | rootpath | 1MB/depth1 | ns/op | 10/10 | 2034.9 | 2026.1..2110.8 | 1985.4 | 1967.6..2030.0 | -2.4% | within spread | 2270.2 | 2249.6 | 2092.6 | 2039.9 |
| msgstore_bench | rootpath | 1MB/depth16 | ns/op | 10/10 | 28827.6 | 28326.9..29757.8 | 27075.2 | 26636.8..28285.3 | -6.1% | new faster | 30526.0 | 28050.9 | 28880.4 | 27278.5 |
| msgstore_bench | rootpath | 1MB/depth4 | ns/op | 10/10 | 7318.1 | 7264.8..7439.9 | 7031.6 | 6972.8..7404.9 | -3.9% | within spread | 7514.5 | 7491.2 | 7406.5 | 7097.0 |
| msgstore_bench | rootpath | 1MB/lastrec | ns/op | 10/10 | 12021.8 | 11888.0..12359.7 | 12039.3 | 11797.4..12688.5 | +0.1% | within spread | 12565.6 | 12501.7 | 12118.4 | 12045.1 |
| msgstore_bench | rootpath | 64KB/depth1 | ns/op | 10/10 | 2078.3 | 2059.0..2511.5 | 2016.3 | 1994.8..2053.1 | -3.0% | new faster | 2159.7 | 2062.2 | 2089.4 | 2023.0 |
| msgstore_bench | rootpath | 64KB/depth16 | ns/op | 10/10 | 28515.0 | 28244.7..29338.1 | 27139.3 | 26867.9..27824.1 | -4.8% | new faster | 29316.5 | 27830.0 | 28624.8 | 27284.7 |
| msgstore_bench | rootpath | 64KB/depth4 | ns/op | 10/10 | 7362.8 | 7287.5..7736.8 | 7052.1 | 7005.0..7149.0 | -4.2% | new faster | 7469.0 | 7171.7 | 7358.2 | 7065.3 |
| msgstore_bench | rootpath | 64KB/lastrec | ns/op | 10/10 | 10608.3 | 10465.3..10967.0 | 10358.0 | 10318.2..10864.7 | -2.4% | within spread | 10809.4 | 10621.5 | 10587.3 | 10397.2 |
| msgstore_bench | save | 1MB | ns/save | 10/10 | 1214273.5 | 1092984.0..1412984.0 | 1218972.0 | 1005298.0..2280229.0 | +0.4% | within spread | 1702668.5 | 1500535.0 | 426384.9 | 348681.7 |
| msgstore_bench | save | 64KB | ns/save | 10/10 | 459253.0 | 405660.0..1210233.0 | 480487.5 | 394587.0..554508.0 | +4.6% | within spread | 659038.5 | 684172.0 | 121354.2 | 120636.9 |
| msgstore_bench | save_1change | 1MB | ns/save | 10/10 | 1304801.0 | 1009940.0..1588030.0 | 1243139.5 | 1121737.0..2138151.0 | -4.7% | within spread | 1672484.5 | 1761283.0 | 493636.0 | 433884.8 |
| msgstore_bench | save_1change | 64KB | ns/save | 10/10 | 437645.0 | 394465.0..769739.0 | 461801.0 | 421991.0..501650.0 | +5.5% | within spread | 571482.0 | 580666.5 | 120006.4 | 124343.8 |
| msgstore_bench | save_defrag | 1MB | ns/save | 10/10 | 69494070.5 | 67439167.0..73792511.0 | 69484230.0 | 67814849.0..74201854.0 | -0.0% | within spread | 71612530.0 | 72584602.0 | 68360638.2 | 68462167.1 |
| msgstore_bench | save_defrag | 64KB | ns/save | 10/10 | 5387502.0 | 3255505.0..5755011.0 | 5185144.5 | 3143036.0..6019323.0 | -3.8% | within spread | 6103882.5 | 6146555.5 | 4476697.6 | 4087786.4 |
| msgstore_bench | save_defrag_holes | 1MB | ns/save | 10/10 | 34798857.5 | 33086419.0..36850913.0 | 35181591.5 | 34089430.0..36088743.0 | +1.1% | within spread | 35889337.0 | 36837425.5 | 33792286.9 | 34452873.1 |
| msgstore_bench | save_defrag_holes | 64KB | ns/save | 10/10 | 3052726.5 | 2367812.0..3507119.0 | 2347531.5 | 1814132.0..3134262.0 | -23.1% | within spread | 3546796.5 | 3630892.5 | 2256307.6 | 1957364.8 |
| msgstore_bench | write_trig | 1MB/1on | ns/op | 10/10 | 798.8 | 791.7..808.2 | 800.5 | 790.1..815.3 | +0.2% | within spread | 821.1 | 828.9 | 803.1 | 801.6 |
| msgstore_bench | write_trig | 1MB/64else | ns/op | 10/10 | 798.7 | 794.2..813.8 | 797.1 | 789.9..807.7 | -0.2% | within spread | 845.9 | 824.3 | 804.2 | 802.1 |
| msgstore_bench | write_trig | 1MB/none | ns/op | 10/10 | 791.9 | 780.4..817.1 | 790.2 | 781.4..906.5 | -0.2% | within spread | 810.1 | 816.0 | 793.5 | 797.0 |
| msgstore_bench | write_trig | 64KB/1on | ns/op | 10/10 | 796.2 | 788.8..826.8 | 793.2 | 790.4..825.4 | -0.4% | within spread | 830.2 | 837.1 | 802.1 | 801.0 |
| msgstore_bench | write_trig | 64KB/64else | ns/op | 10/10 | 788.3 | 781.8..815.6 | 794.8 | 787.2..819.4 | +0.8% | within spread | 822.6 | 845.4 | 793.7 | 802.5 |
| msgstore_bench | write_trig | 64KB/none | ns/op | 10/10 | 786.3 | 782.1..807.6 | 790.1 | 782.9..848.5 | +0.5% | within spread | 821.5 | 812.2 | 792.5 | 792.0 |
| perf_fanout | all_round | C=64/A/wsa | us | 10/10 | 3664.6 | 3428.6..4184.2 | 3579.4 | 3333.6..3931.0 | -2.3% | within spread | 40804.2 | 41256.6 | 169.5 | 165.6 |
| perf_fanout | frame_bytes | 64B/A/wsa | B/msg | 20/20 | 626.0 | 623.0..629.0 | 626.0 | 623.0..629.0 | +0.0% | within spread | 626.0 | 626.0 |  |  |
| perf_fanout | lat | H=4/A/wsa | us | 10/10 | 250.8 | 223.2..261.2 | 248.8 | 224.9..265.5 | -0.8% | within spread | 445.2 | 432.0 | 466.0 | 464.7 |
| perf_fanout | lat_first | C=64/A/wsa | us | 10/10 | 148.7 | 137.8..209.1 | 152.8 | 125.9..216.2 | +2.7% | within spread | 264.5 | 268.3 | 269.9 | 271.5 |
| perf_fanout | lat_last | C=64/A/wsa | us | 10/10 | 150.0 | 129.3..183.2 | 144.1 | 128.0..152.7 | -3.9% | within spread | 242.2 | 245.4 | 260.6 | 258.2 |
| perf_fanout | thr | H=4/A/wsa | msgs/s | 10/10 | 18690.5 | 14281.0..21037.4 | 19032.9 | 16748.5..19372.4 | +1.8% | within spread | 18690.5 | 19032.9 | 185.0 | 187.2 |
| perf_fanout | thr_last | C=64/A/wsa | msgs/s | 10/10 | 33472.4 | 28638.4..36368.8 | 31781.5 | 28811.0..36403.4 | -5.1% | within spread | 33472.4 | 31781.5 | 89.1 | 91.2 |
