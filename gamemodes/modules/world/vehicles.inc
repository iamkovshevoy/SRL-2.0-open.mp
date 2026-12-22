/*
	SRL - world/vehicles
	Серверный транспорт: загрузка и группы
*/
#if defined _srl_world_vehicles_included
	#endinput
#endif
#define _srl_world_vehicles_included

stock LoadVehicles() //Машины сервера
{
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~простые самолёты~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	AddStaticVehicleEx(476,326.0503,2541.1189,17.5217,180.6733,125,126,VEHICLE_RESPAWN_TIME); // самолёт
	AddStaticVehicleEx(476,290.3187,2541.0366,17.4998,180.6554,125,126,VEHICLE_RESPAWN_TIME); // самолёт2
	AddStaticVehicleEx(593,346.1679,2537.7498,17.2211,179.9473,125,123,VEHICLE_RESPAWN_TIME); // самолёт 3
	AddStaticVehicleEx(513,379.4479,2537.5698,17.0828,180.2204,123,122,VEHICLE_RESPAWN_TIME); // самолёт 4
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Медики: LS ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_MedicVehicles[0] = AddStaticVehicleEx(416,1180.0621,-1338.8246,13.9563,267.8902,1,3,VEHICLE_RESPAWN_TIME); // медикс 9
	g_MedicVehicles[1] = AddStaticVehicleEx(416,1178.1447,-1309.1133,14.0102,268.4331,1,3,VEHICLE_RESPAWN_TIME); // медикс 10
	g_MedicVehicles[2] = AddStaticVehicleEx(416,1133.2175,-1295.3917,13.7477,178.1551,1,3,VEHICLE_RESPAWN_TIME); // медики лс
	g_MedicVehicles[3] = AddStaticVehicleEx(416,1137.7722,-1295.3491,13.7060,178.8163,1,3,VEHICLE_RESPAWN_TIME); // медики лс2
	g_MedicVehicles[4] = AddStaticVehicleEx(416,1142.5118,-1295.3583,13.7448,179.2235,1,3,VEHICLE_RESPAWN_TIME); // медики лс3
	g_MedicVehicles[5] = AddStaticVehicleEx(416,1147.1471,-1295.3357,13.7915,179.2499,1,3,VEHICLE_RESPAWN_TIME); // медики лс4
	g_MedicVehicles[6] = AddStaticVehicleEx(416,1141.4908,-1336.1282,13.7820,359.9467,1,3,VEHICLE_RESPAWN_TIME); // медики лс5
	g_MedicVehicles[7] = AddStaticVehicleEx(416,1137.8073,-1336.1248,13.7930,359.9467,1,3,VEHICLE_RESPAWN_TIME); // медики лс6
	g_MedicVehicles[8] = AddStaticVehicleEx(416,1111.2303,-1296.6906,13.7138,180.5336,1,3,VEHICLE_RESPAWN_TIME); // медики лс7
	g_MedicVehicles[9] = AddStaticVehicleEx(416,1115.9689,-1296.6465,13.6847,180.5335,1,3,VEHICLE_RESPAWN_TIME); // медики лс8
	g_MedicVehicles[10] = AddStaticVehicleEx(487,1179.39941406,-1373.59960938,24.29999924,0.00000000,1,3,VEHICLE_RESPAWN_TIME); //Maverick
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ SFPD ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_SfpdVehicles[0] = AddStaticVehicleEx(601,-1638.7850,653.7558,-5.1094,271.5658,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[1] = AddStaticVehicleEx(601,-1638.8691,657.6266,-5.1104,271.5658,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[2] = AddStaticVehicleEx(427,-1638.9778,661.6664,-5.1103,271.5658,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[3] = AddStaticVehicleEx(427,-1639.0596,666.1422,-5.1103,271.5658,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[4] = AddStaticVehicleEx(427,-1639.1912,670.1107,-5.1098,271.5658,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[5] = AddStaticVehicleEx(597,-1608.5095,748.6892,-5.4740,180.7957,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[6] = AddStaticVehicleEx(597,-1604.3743,748.7833,-5.4732,180.8979,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[7] = AddStaticVehicleEx(597,-1600.1812,748.8475,-5.4732,180.6038,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[9] = AddStaticVehicleEx(597,-1579.5892,749.2114,-5.4732,180.1104,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[10] = AddStaticVehicleEx(597,-1591.9786,748.9724,-5.4733,180.5795,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[11] = AddStaticVehicleEx(597,-1583.8110,749.2034,-5.4739,179.4646,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[12] = AddStaticVehicleEx(597,-1596.0133,748.9694,-5.4740,179.9943,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[13] = AddStaticVehicleEx(597,-1587.7101,749.0371,-5.4737,180.2399,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[14] = AddStaticVehicleEx(597,-1574.1715,738.8038,-5.4727,90.8081,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[15] = AddStaticVehicleEx(597,-1574.2087,714.2832,-5.4741,90.8081,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[16] = AddStaticVehicleEx(597,-1574.2324,718.6381,-5.4733,90.8081,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[17] = AddStaticVehicleEx(597,-1573.9800,734.5951,-5.4732,90.8081,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[18] = AddStaticVehicleEx(597,-1573.7732,730.6323,-5.4739,90.8081,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[19] = AddStaticVehicleEx(497,-1680.9225,705.6724,30.7915,95.5060,79,1,VEHICLE_RESPAWN_TIME);
	g_SfpdVehicles[20] = AddStaticVehicleEx(523,-1600.0845,695.2694,-5.6826,180.5542,3,3,VEHICLE_RESPAWN_TIME); // moto1
	g_SfpdVehicles[21] = AddStaticVehicleEx(523,-1603.5732,695.4663,-5.6776,181.9410,3,3,VEHICLE_RESPAWN_TIME); // moto2
	g_SfpdVehicles[22] = AddStaticVehicleEx(523,-1608.4025,695.1898,-5.6760,180.9082,3,3,VEHICLE_RESPAWN_TIME);// moto3
	g_SfpdVehicles[23] = AddStaticVehicleEx(523,-1611.7140,695.1630,-5.6755,180.1662,3,3,VEHICLE_RESPAWN_TIME); // moto4
	g_SfpdVehicles[24] = AddStaticVehicleEx(523,-1616.7140,695.4269,-5.6779,177.3527,3,3,VEHICLE_RESPAWN_TIME); // moto5
	g_SfpdVehicles[25] = AddStaticVehicleEx(523,-1620.3436,695.4601,-5.6775,175.2483,3,3,VEHICLE_RESPAWN_TIME); // moto6
	g_SfpdVehicles[26] = AddStaticVehicleEx(599,-1639.5636,686.2184,-5.0568,271.3744,79,1,VEHICLE_RESPAWN_TIME); // jip
	g_SfpdVehicles[27] = AddStaticVehicleEx(599,-1639.5967,682.5071,-5.0549,272.2482,79,1,VEHICLE_RESPAWN_TIME); // jip
	g_SfpdVehicles[28] = AddStaticVehicleEx(599,-1639.7302,678.0066,-5.0583,268.9636,79,1,VEHICLE_RESPAWN_TIME); // jip
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Русская мафия ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_RussianMafiaVehicles[0] = AddStaticVehicleEx(579,984.1832,1720.4199,8.5910,90.3216,0,0,VEHICLE_RESPAWN_TIME); // тачкарм
	g_RussianMafiaVehicles[1] = AddStaticVehicleEx(579,984.1126,1723.8441,8.5843,91.2075,0,0,VEHICLE_RESPAWN_TIME); // тачкарм2
	g_RussianMafiaVehicles[2] = AddStaticVehicleEx(579,984.1122,1727.3198,8.5860,91.1532,0,0,VEHICLE_RESPAWN_TIME); // тачкарм3
	g_RussianMafiaVehicles[3] = AddStaticVehicleEx(579,983.9010,1734.5618,8.5911,90.6430,0,0,VEHICLE_RESPAWN_TIME); // тачкарм4
	g_RussianMafiaVehicles[4] = AddStaticVehicleEx(579,983.8235,1737.5437,8.5824,91.0029,0,0,VEHICLE_RESPAWN_TIME); // тачкарм5
	g_RussianMafiaVehicles[5] = AddStaticVehicleEx(579,983.6899,1740.7048,8.5631,92.9132,0,0,VEHICLE_RESPAWN_TIME); // тачкарм2
	g_RussianMafiaVehicles[6] = AddStaticVehicleEx(579,983.7421,1744.0139,8.5786,91.0281,0,0,VEHICLE_RESPAWN_TIME); // тачкарм3
	g_RussianMafiaVehicles[7] = AddStaticVehicleEx(580,966.0602,1706.5366,8.5400,270.8105,0,0,VEHICLE_RESPAWN_TIME); // тачкарм4
	g_RussianMafiaVehicles[8] = AddStaticVehicleEx(580,959.2162,1706.4982,8.5321,270.0911,0,0,VEHICLE_RESPAWN_TIME); // тачкарм5
	g_RussianMafiaVehicles[9] = AddStaticVehicleEx(579,983.9714,1730.7939,8.5866,90.0946,0,0,VEHICLE_RESPAWN_TIME); // тачкарм5
	g_RussianMafiaVehicles[10] = AddStaticVehicleEx(487,957.9562,1754.1691,8.4446,248.4217,0,0,VEHICLE_RESPAWN_TIME); // вертрм
	g_RussianMafiaVehicles[11] = AddStaticVehicleEx(409,949.6057,1715.6672,8.5426,181.0793,0,0,VEHICLE_RESPAWN_TIME); // лимузин рм
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ LCN ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_LcnVehicles[0] =	AddStaticVehicleEx(445,1276.9723,-2009.6505,58.7765,180.9278,0,0,VEHICLE_RESPAWN_TIME); // car1
	g_LcnVehicles[1] =	AddStaticVehicleEx(445,1271.7778,-2009.6511,58.9698,180.3673,0,0,VEHICLE_RESPAWN_TIME); // car2
	g_LcnVehicles[2] =	AddStaticVehicleEx(445,1267.5031,-2009.7770,59.0805,179.3001,0,0,VEHICLE_RESPAWN_TIME); // car3
	g_LcnVehicles[3] =	AddStaticVehicleEx(445,1262.9817,-2009.7518,59.2056,179.3846,0,0,VEHICLE_RESPAWN_TIME); // car4
	g_LcnVehicles[4] =	AddStaticVehicleEx(545,1254.0463,-2009.9642,59.4015,176.7138,0,0,VEHICLE_RESPAWN_TIME); // car5
	g_LcnVehicles[5] =	AddStaticVehicleEx(545,1247.7600,-2009.8641,59.5812,180.6222,0,0,VEHICLE_RESPAWN_TIME); // car6
	g_LcnVehicles[6] =	AddStaticVehicleEx(409,1251.4272,-2042.7922,59.4658,269.0728,0,0,VEHICLE_RESPAWN_TIME); // car7
	g_LcnVehicles[7] =	AddStaticVehicleEx(487,1116.2941,-2018.9700,74.6360,245.2013,0,0,VEHICLE_RESPAWN_TIME); // Верты
	g_LcnVehicles[8] =	AddStaticVehicleEx(487,1116.6154,-2053.7600,74.6064,306.5378,0,0,VEHICLE_RESPAWN_TIME); // Верты
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ NEWS ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_NewsVehicles[0] = AddStaticVehicleEx(582,781.7043,-1373.2667,13.6301,87.9826,1,6,VEHICLE_RESPAWN_TIME); // newscar
	g_NewsVehicles[1] = AddStaticVehicleEx(582,781.5972,-1366.5646,13.5939,88.1705,1,6,VEHICLE_RESPAWN_TIME); // newscar1
	g_NewsVehicles[2] = AddStaticVehicleEx(582,781.5937,-1360.4698,13.5906,88.2654,1,6,VEHICLE_RESPAWN_TIME); // newscar3
	g_NewsVehicles[3] = AddStaticVehicleEx(582,781.5789,-1354.2841,13.5965,87.8338,1,6,VEHICLE_RESPAWN_TIME); // newscar4
	g_NewsVehicles[4] = AddStaticVehicleEx(582,781.8179,-1347.6912,13.5979,87.8187,1,6,VEHICLE_RESPAWN_TIME); // newscar5
	g_NewsVehicles[5] = AddStaticVehicleEx(488,741.5734,-1371.7256,25.8694,179.4304,1,6,VEHICLE_RESPAWN_TIME); // verg
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Бульдозеры ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	/*	nouncar[0] = CreateVehicle(486,692.3820,882.3915,-38.9564,73.5352,1,1,100); //
	nouncar[1] = CreateVehicle(486,693.6558,887.1174,-38.6717,76.6255,1,1,100); //
	nouncar[2] = CreateVehicle(486,694.4067,892.3955,-38.7377,85.1006,1,1,100); //
	nouncar[3] = CreateVehicle(486,694.3974,897.6894,-38.8131,95.0132,1,1,100); //
	nouncar[4] = CreateVehicle(486,692.9650,903.2133,-38.9314,113.8649,1,1,100); //
	nouncar[5] = CreateVehicle(486,689.8938,907.7513,-39.3230,131.7550,1,1,100); //
	nouncar[6] = CreateVehicle(486,691.5724,878.0186,-39.3436,79.6954,1,1,100); //
	nouncar[7] = CreateVehicle(486,686.1878,911.6445,-39.7643,136.7734,1,1,100); //
	nouncar[8] = CreateVehicle(486,683.3029,915.0306,-40.0777,126.9964,1,1,100); */
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Таксисты ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_TaxiVehicles[0] = AddStaticVehicleEx(420,1062.2157,-1769.9492,13.1466,270.1523,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[1] = AddStaticVehicleEx(420,1062.2231,-1772.7433,13.1351,270.1523,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[2] = AddStaticVehicleEx(420,1062.2305,-1775.5601,13.1235,270.1523,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[3] = AddStaticVehicleEx(420,1097.8137,-1775.6417,13.1214,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[4] = AddStaticVehicleEx(420,1097.8505,-1772.9293,13.1236,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[5] = AddStaticVehicleEx(420,1097.8942,-1769.7054,13.1263,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[6] = AddStaticVehicleEx(420,1097.9329,-1766.8344,13.1286,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[7] = AddStaticVehicleEx(420,1097.9769,-1763.5988,13.1313,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[8] = AddStaticVehicleEx(420,1098.0138,-1760.8829,13.1335,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[9] = AddStaticVehicleEx(420,1098.0551,-1757.8439,13.1361,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[10] = AddStaticVehicleEx(420,1098.0914,-1755.1653,13.1383,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[11] = AddStaticVehicleEx(420,1098.1331,-1752.0925,13.1408,89.2228,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[12] = AddStaticVehicleEx(420,1080.4644,-1754.5627,13.1729,93.7221,6,6,VEHICLE_RESPAWN_TIME); // таксис
	g_TaxiVehicles[13] = AddStaticVehicleEx(438,2805.6475,1325.9688,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв
	g_TaxiVehicles[14] = AddStaticVehicleEx(438,2805.6365,1329.1567,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв2
	g_TaxiVehicles[15] = AddStaticVehicleEx(438,2805.6248,1332.6895,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв3
	g_TaxiVehicles[16] = AddStaticVehicleEx(438,2805.6140,1335.8807,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв4
	g_TaxiVehicles[17] = AddStaticVehicleEx(438,2805.6028,1339.1978,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв5
	g_TaxiVehicles[18] = AddStaticVehicleEx(438,2805.5916,1342.6688,10.7589,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв6
	g_TaxiVehicles[19] = AddStaticVehicleEx(438,2805.5808,1345.8571,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв7
	g_TaxiVehicles[20] = AddStaticVehicleEx(438,2805.5686,1349.4170,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв8
	g_TaxiVehicles[21] = AddStaticVehicleEx(438,2805.5591,1352.3472,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв9
	g_TaxiVehicles[22] = AddStaticVehicleEx(438,2805.5486,1355.3315,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв10
	g_TaxiVehicles[23] = AddStaticVehicleEx(438,2805.5378,1358.5138,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв11
	g_TaxiVehicles[24] = AddStaticVehicleEx(438,2805.5266,1361.8738,10.7588,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв12
	g_TaxiVehicles[25] = AddStaticVehicleEx(438,2805.5168,1364.7805,10.7587,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв13
	g_TaxiVehicles[26] = AddStaticVehicleEx(438,2805.5056,1368.1226,10.7587,270.1906,6,6,VEHICLE_RESPAWN_TIME); // такси лв14
	g_TaxiVehicles[27] = AddStaticVehicleEx(438,2839.3208,1374.4399,10.7664,178.7267,6,6,VEHICLE_RESPAWN_TIME); // такси лв15
	g_TaxiVehicles[28] = AddStaticVehicleEx(438,2842.7415,1374.3636,10.7837,178.7269,6,6,VEHICLE_RESPAWN_TIME); // такси лв16
	g_TaxiVehicles[29] = AddStaticVehicleEx(438,2846.3364,1374.2836,10.8018,178.7269,6,6,VEHICLE_RESPAWN_TIME); // такси лв17
	g_TaxiVehicles[30] = AddStaticVehicleEx(438,2849.2231,1374.2194,10.8163,178.7269,6,6,VEHICLE_RESPAWN_TIME); // такси лв18
	g_TaxiVehicles[31] = AddStaticVehicleEx(420,1062.0875,-1737.0289,13.2607,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[32] = AddStaticVehicleEx(420,1062.0834,-1740.4149,13.2505,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[33] = AddStaticVehicleEx(420,1062.0798,-1743.1841,13.2421,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[34] = AddStaticVehicleEx(420,1062.0763,-1746.0460,13.2335,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[35] = AddStaticVehicleEx(420,1062.0725,-1748.9650,13.2247,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[36] = AddStaticVehicleEx(420,1062.0687,-1751.9509,13.2157,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[37] = AddStaticVehicleEx(420,1062.0649,-1754.9113,13.2068,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[38] = AddStaticVehicleEx(420,1062.0614,-1757.8558,13.1979,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[39] = AddStaticVehicleEx(420,1062.0577,-1760.6541,13.1894,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[40] = AddStaticVehicleEx(420,1062.0537,-1763.7096,13.1802,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[41] = AddStaticVehicleEx(420,1062.0499,-1766.8243,13.1708,269.9283,6,6,VEHICLE_RESPAWN_TIME);
	g_TaxiVehicles[42] = AddStaticVehicleEx(420,-1972.7274,173.4079,27.4682,60.7042,6,6,VEHICLE_RESPAWN_TIME); // такси
	g_TaxiVehicles[43] = AddStaticVehicleEx(420,-1972.4478,176.5947,27.4670,61.3899,6,6,VEHICLE_RESPAWN_TIME); // такс1
	g_TaxiVehicles[44] = AddStaticVehicleEx(420,-1972.6779,181.3804,27.4626,61.3807,6,6,VEHICLE_RESPAWN_TIME); // такс2
	g_TaxiVehicles[45] = AddStaticVehicleEx(420,-1972.6672,186.1449,27.3891,61.3391,6,6,VEHICLE_RESPAWN_TIME); // такс3
	g_TaxiVehicles[46] = AddStaticVehicleEx(420,-1972.6829,189.9844,27.2864,60.0212,6,6,VEHICLE_RESPAWN_TIME); // такс4
	g_TaxiVehicles[47] = AddStaticVehicleEx(420,-1972.3468,195.2810,27.0887,60.0015,6,6,VEHICLE_RESPAWN_TIME); // такс5
	g_TaxiVehicles[48] = AddStaticVehicleEx(420,-1972.5570,200.3624,26.9444,59.9791,6,6,VEHICLE_RESPAWN_TIME); // такс6
	g_TaxiVehicles[49] = AddStaticVehicleEx(420,-1973.7979,103.8447,27.4661,108.7933,6,6,VEHICLE_RESPAWN_TIME); // такс7
	g_TaxiVehicles[50] = AddStaticVehicleEx(420,-1972.4386,99.6771,27.4655,108.7962,6,6,VEHICLE_RESPAWN_TIME); // такс8
	g_TaxiVehicles[51] = AddStaticVehicleEx(420,-1971.8289,95.6137,27.4660,110.3317,6,6,VEHICLE_RESPAWN_TIME); // такс9
	g_TaxiVehicles[52] = AddStaticVehicleEx(420,-1971.4282,91.3227,27.4659,110.3299,6,6,VEHICLE_RESPAWN_TIME); // такс10
	g_TaxiVehicles[53] = AddStaticVehicleEx(420,-1970.1172,87.7841,27.4659,110.3299,6,6,VEHICLE_RESPAWN_TIME); // такс11
	g_TaxiVehicles[54] = AddStaticVehicleEx(420,-1968.3374,82.9804,27.4659,110.3299,6,6,VEHICLE_RESPAWN_TIME); // такс12
	g_TaxiVehicles[55] = AddStaticVehicleEx(420,1803.2948,-1900.6561,13.1822,85.7681,6,6,VEHICLE_RESPAWN_TIME); // такса
	g_TaxiVehicles[56] = AddStaticVehicleEx(420,1803.1290,-1904.8264,13.1965,88.6990,6,6,VEHICLE_RESPAWN_TIME); // такса
	g_TaxiVehicles[57] = AddStaticVehicleEx(420,1803.0615,-1909.2058,13.1832,91.0029,6,6,VEHICLE_RESPAWN_TIME); // такса3
	g_TaxiVehicles[58] = AddStaticVehicleEx(420,1803.3033,-1913.8995,13.1820,90.6737,6,6,VEHICLE_RESPAWN_TIME); // такса4
	g_TaxiVehicles[59] = AddStaticVehicleEx(420,1803.1965,-1918.6818,13.1708,89.0107,6,6,VEHICLE_RESPAWN_TIME); // такса5
	g_TaxiVehicles[60] = AddStaticVehicleEx(420,1803.1626,-1923.6165,13.1785,93.4859,6,6,VEHICLE_RESPAWN_TIME); // такса6
	g_TaxiVehicles[61] = AddStaticVehicleEx(420,1803.1287,-1931.1005,13.1703,39.9747,6,6,VEHICLE_RESPAWN_TIME); // такса7
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Аренда: СФ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_RentVehiclesSfLv[0] = AddStaticVehicleEx(436,-1949.3594,256.8335,35.2384,89.8730,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[1] = AddStaticVehicleEx(426,-1949.4200,261.4739,35.2118,89.6588,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[2] = AddStaticVehicleEx(410,-1949.1764,266.4021,35.1248,88.7537,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[3] = AddStaticVehicleEx(404,-1949.6359,270.7043,35.2045,87.4843,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[4] = AddStaticVehicleEx(405,-1959.8354,303.3369,35.3463,179.3378,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[5] = AddStaticVehicleEx(401,-1955.8026,303.2055,35.2483,177.9836,-1,-1,VEHICLE_RESPAWN_TIME); // rentcar
	g_RentVehiclesSfLv[6] = AddStaticVehicleEx(436,2123.1240,1397.7885,10.5779,179.1835,-1,-1,VEHICLE_RESPAWN_TIME); // -1
	g_RentVehiclesSfLv[7] = AddStaticVehicleEx(426,2119.9131,1397.7358,10.5538,179.8459,-1,-1,VEHICLE_RESPAWN_TIME); // -2
	g_RentVehiclesSfLv[8] = AddStaticVehicleEx(410,2113.5068,1398.3173,10.4773,180.8594,-1,-1,VEHICLE_RESPAWN_TIME); // -3
	g_RentVehiclesSfLv[9] = AddStaticVehicleEx(404,2110.0986,1397.8232,10.5525,180.0842,-1,-1,VEHICLE_RESPAWN_TIME); // -4
	g_RentVehiclesSfLv[10] = AddStaticVehicleEx(405,2104.0454,1397.4812,10.6963,177.8347,-1,-1,VEHICLE_RESPAWN_TIME); // -5
	g_RentVehiclesSfLv[11] = AddStaticVehicleEx(401,2100.3936,1397.6213,10.5996,180.7272,-1,-1,VEHICLE_RESPAWN_TIME);// -6
	g_RentVehiclesSfLv[12] = AddStaticVehicleEx(466,2101.0847,1409.2327,10.5622,0.2731,-1,-1, VEHICLE_RESPAWN_TIME); // -7
	g_RentVehiclesSfLv[13] = AddStaticVehicleEx(475,2104.0112,1409.1547,10.6549,358.7485,-1,-1,VEHICLE_RESPAWN_TIME); // -8
	g_RentVehiclesSfLv[14] = AddStaticVehicleEx(492,2113.8855,1410.0776,10.6021,358.4238,-1,-1,VEHICLE_RESPAWN_TIME); // -10
	g_RentVehiclesSfLv[15] = AddStaticVehicleEx(500,2120.0991,1408.7910,10.9191,359.3556,-1,-1,VEHICLE_RESPAWN_TIME); // -11
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Аренда: ЛС ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_RentVehiclesLs[0] = AddStaticVehicleEx(401,519.7533,-1290.0048,17.0217,242.5766,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	g_RentVehiclesLs[1] = AddStaticVehicleEx(404,523.1928,-1287.7258,16.9749,238.3987,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	g_RentVehiclesLs[2] = AddStaticVehicleEx(405,526.4354,-1285.3699,17.1448,235.8959,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	g_RentVehiclesLs[3] = AddStaticVehicleEx(410,529.5605,-1283.0753,16.9009,233.4568,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	g_RentVehiclesLs[4] = AddStaticVehicleEx(426,533.1606,-1280.0093,17.0078,235.9369,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	g_RentVehiclesLs[5] = AddStaticVehicleEx(436,537.3063,-1277.2213,17.0356,234.1004,-1,-1,VEHICLE_RESPAWN_TIME); // ренткарлс
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ХотДоги ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_HotdogVehicles[0] = AddStaticVehicleEx(588,1218.0842,-876.9564,42.8023,188.2650,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[1] = AddStaticVehicleEx(588,1212.5992,-877.6133,42.8181,187.4575,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[2] = AddStaticVehicleEx(588,1206.9578,-878.3016,42.8329,189.0381,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[3] = AddStaticVehicleEx(588,1200.7397,-879.3209,42.8807,186.9856,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[4] = AddStaticVehicleEx(588,1173.0602,-884.4617,43.2054,186.6594,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[5] = AddStaticVehicleEx(588,1179.3191,-883.6177,43.1125,190.3899,34,34,VEHICLE_RESPAWN_TIME); //
	g_HotdogVehicles[6] = AddStaticVehicleEx(588,1185.1902,-882.2773,43.0419,187.9483,34,34,VEHICLE_RESPAWN_TIME); //
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ LVPD ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_LvpdVehicles[0] = AddStaticVehicleEx(523,2295.3005,2443.1311,10.3823,0.1871,79,1,VEHICLE_RESPAWN_TIME);// 1
	g_LvpdVehicles[1] = AddStaticVehicleEx(523,2290.6204,2443.1396,10.3805,354.3560,79,1,VEHICLE_RESPAWN_TIME);// 2
	g_LvpdVehicles[2] = AddStaticVehicleEx(598,2282.0784,2443.7944,10.5457,0.2009,79,1,VEHICLE_RESPAWN_TIME);// 3
	g_LvpdVehicles[3] = AddStaticVehicleEx(598,2278.0051,2443.7639,10.5755,356.2299,79,1,VEHICLE_RESPAWN_TIME);// 4
	g_LvpdVehicles[4] = AddStaticVehicleEx(598,2273.5364,2443.7346,10.5938,0.4717,79,1,VEHICLE_RESPAWN_TIME);// 5
	g_LvpdVehicles[5] = AddStaticVehicleEx(598,2268.9543,2443.7097,10.5901,359.4978,79,1,VEHICLE_RESPAWN_TIME);// 6
	g_LvpdVehicles[6] = AddStaticVehicleEx(599,2260.5620,2443.7695,11.0329,0.1015,79,1,VEHICLE_RESPAWN_TIME);// 7
	g_LvpdVehicles[7] = AddStaticVehicleEx(599,2256.3135,2443.7825,11.0339,1.6830,79,1,VEHICLE_RESPAWN_TIME);// 8
	g_LvpdVehicles[8] = AddStaticVehicleEx(599,2251.8779,2443.6311,11.0414,359.8765,79,1,VEHICLE_RESPAWN_TIME);// 9
	g_LvpdVehicles[9] = AddStaticVehicleEx(427,2251.6091,2477.5457,10.9517,179.2732,79,1,VEHICLE_RESPAWN_TIME);// 10
	g_LvpdVehicles[10] = AddStaticVehicleEx(427,2256.1707,2477.1792,10.9612,183.5297,79,1,VEHICLE_RESPAWN_TIME);// 11
	g_LvpdVehicles[11] = AddStaticVehicleEx(427,2260.5540,2477.2654,10.9591,178.4797,79,1,VEHICLE_RESPAWN_TIME);// 12
	g_LvpdVehicles[12] = AddStaticVehicleEx(598,2268.8953,2476.6296,10.5856,179.9876,79,1,VEHICLE_RESPAWN_TIME);// 13
	g_LvpdVehicles[13] = AddStaticVehicleEx(598,2273.6030,2476.5493,10.5690,180.3356,79,1,VEHICLE_RESPAWN_TIME);// 14
	g_LvpdVehicles[14] = AddStaticVehicleEx(598,2277.6665,2476.4988,10.5690,180.8091,79,1,VEHICLE_RESPAWN_TIME);// 15
	g_LvpdVehicles[15] = AddStaticVehicleEx(598,2282.5002,2476.4397,10.5849,181.3130,79,1,VEHICLE_RESPAWN_TIME);// 16
	g_LvpdVehicles[16] = AddStaticVehicleEx(523,2290.7134,2477.2952,10.3874,179.2739,79,1,VEHICLE_RESPAWN_TIME);// 17
	g_LvpdVehicles[17] = AddStaticVehicleEx(523,2295.1235,2477.0422,10.3792,168.7657,79,1,VEHICLE_RESPAWN_TIME);// 18
	g_LvpdVehicles[18] = AddStaticVehicleEx(497,2271.4719,2470.6772,38.8339,0.0032,79,1,VEHICLE_RESPAWN_TIME);// 19
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Мэрия ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_GovernmentVehicles[0] =	AddStaticVehicleEx(421,1406.5802,-1775.6899,13.3922,59.7644,1,1,VEHICLE_RESPAWN_TIME); // Merija1
	g_GovernmentVehicles[1] =	AddStaticVehicleEx(421,1406.4357,-1780.4081,13.4342,61.3437,1,1,VEHICLE_RESPAWN_TIME); // Merija2 ID421
	g_GovernmentVehicles[2] =	AddStaticVehicleEx(421,1406.4075,-1785.5879,13.3959,60.6276,1,1,VEHICLE_RESPAWN_TIME); // Merija3 ID421
	g_GovernmentVehicles[3] =	AddStaticVehicleEx(409,1405.6343,-1796.5062,13.3909,358.8810,1,1,VEHICLE_RESPAWN_TIME); // Merija4 ID421
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~Механики ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_MechanicVehicles[0] = AddStaticVehicleEx(525,1029.6364,-924.6996,42.1000,7.8373,0,3,VEHICLE_RESPAWN_TIME);
	g_MechanicVehicles[1] = AddStaticVehicleEx(525,1034.8253,-924.1581,42.2193,6.5105,0,3,VEHICLE_RESPAWN_TIME); // механик1
	g_MechanicVehicles[2] = AddStaticVehicleEx(525,1040.2760,-923.3188,42.3315,4.7275,0,3,VEHICLE_RESPAWN_TIME); // механик2
	g_MechanicVehicles[3] = AddStaticVehicleEx(525,1046.0852,-922.8905,42.4743,4.7246,0,3,VEHICLE_RESPAWN_TIME); // механик3
	g_MechanicVehicles[4] = AddStaticVehicleEx(525,1953.7953,-1777.6815,13.4219,312.6075,0,3,VEHICLE_RESPAWN_TIME); // механик4
	g_MechanicVehicles[5] = AddStaticVehicleEx(525,1952.3997,-1772.3162,13.4271,313.2848,0,3,VEHICLE_RESPAWN_TIME); // механик5
	g_MechanicVehicles[6] = AddStaticVehicleEx(525,1950.9456,-1766.9121,13.4239,310.6436,0,3,VEHICLE_RESPAWN_TIME); // механик6
	g_MechanicVehicles[7] = AddStaticVehicleEx(525,-70.9419,-1156.6366,1.6491,106.9529,0,3,VEHICLE_RESPAWN_TIME); // механик1
	g_MechanicVehicles[8] = AddStaticVehicleEx(525,-75.4985,-1153.8265,1.5561,106.9529,0,3,VEHICLE_RESPAWN_TIME); // механик2
	g_MechanicVehicles[9] = AddStaticVehicleEx(525,-79.4743,-1152.0967,2.1477,106.9529,0,3,VEHICLE_RESPAWN_TIME); // механик3
	g_MechanicVehicles[10] = AddStaticVehicleEx(525,-81.0021,-1197.2158,2.0621,13.2738,0,3,VEHICLE_RESPAWN_TIME); // механик4
	g_MechanicVehicles[11] = AddStaticVehicleEx(525,-85.3324,-1197.1295,2.1304,13.2739,0,3,VEHICLE_RESPAWN_TIME); // механик5
	g_MechanicVehicles[12] = AddStaticVehicleEx(525,-89.2924,-1196.4034,2.1066,13.2739,0,3,VEHICLE_RESPAWN_TIME); // механик6
	//------------------------------------ [ Дальнобои ] ------------------------------
	g_TruckerVehicles[0] = AddStaticVehicleEx(514,-75.6806,-1108.0018,1.6664,159.6053,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo1
	g_TruckerVehicles[1] = AddStaticVehicleEx(514,-70.1292,-1110.0802,1.6731,161.3547,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo1
	g_TruckerVehicles[2] = AddStaticVehicleEx(514,-64.7791,-1111.6685,1.6687,162.8552,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo1
	g_TruckerVehicles[3] = AddStaticVehicleEx(403,-65.4523,-1143.7559,1.6865,335.5515,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo2
	g_TruckerVehicles[4] = AddStaticVehicleEx(403,-61.2608,-1145.4590,1.6970,338.7517,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo2
	g_TruckerVehicles[5] = AddStaticVehicleEx(403,-57.6359,-1146.9121,1.6885,335.2710,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo2
	g_TruckerVehicles[6] = AddStaticVehicleEx(515,-52.8463,-1149.0205,2.1077,333.2231,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo3
	g_TruckerVehicles[7] = AddStaticVehicleEx(515,-47.9913,-1151.0756,2.1055,336.8428,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo3
	g_TruckerVehicles[8] = AddStaticVehicleEx(515,-43.1829,-1152.9569,2.0979,335.2477,34,36,VEHICLE_RESPAWN_TIME); // Dlalnobo3
	//------------------------------------ [ Автобусы ] ------------------------------
	g_BusVehicles[0] = AddStaticVehicleEx(431,1276.1727,-1796.1492,13.5098,89.6878,25,1, VEHICLE_RESPAWN_TIME); // buss1
	g_BusVehicles[1] = AddStaticVehicleEx(431,1276.0245,-1803.0636,13.4893,89.6230,25,1, VEHICLE_RESPAWN_TIME); // buss2
	g_BusVehicles[2] = AddStaticVehicleEx(431,1275.5897,-1809.7239,13.4731,90.1982,25,1, VEHICLE_RESPAWN_TIME); // buss3
	g_BusVehicles[3] = AddStaticVehicleEx(431,1275.7095,-1816.5988,13.4687,88.1690,25,1, VEHICLE_RESPAWN_TIME); // buss4
	g_BusVehicles[4] = AddStaticVehicleEx(431,1275.4332,-1822.5521,13.4713,88.3002,25,1, VEHICLE_RESPAWN_TIME); // buss5
	g_BusVehicles[5] = AddStaticVehicleEx(431,1275.4285,-1830.1012,13.4841,90.5831,25,1, VEHICLE_RESPAWN_TIME); // buss6
	g_BusVehicles[6] = AddStaticVehicleEx(431,1780.4763,-1887.6892,13.4936,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш1
	g_BusVehicles[7] = AddStaticVehicleEx(431,1780.4783,-1892.9409,13.4935,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш2
	g_BusVehicles[8] = AddStaticVehicleEx(431,1780.4797,-1896.9492,13.4934,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш3
	g_BusVehicles[9] = AddStaticVehicleEx(431,1780.4813,-1901.3469,13.4933,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш4
	g_BusVehicles[10] = AddStaticVehicleEx(431,1780.4827,-1905.0917,13.4932,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш5
	g_BusVehicles[11] = AddStaticVehicleEx(431,1780.4843,-1909.2561,13.4931,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш6
	g_BusVehicles[12] = AddStaticVehicleEx(431,1780.4862,-1914.5662,13.4930,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш7
	g_BusVehicles[13] = AddStaticVehicleEx(431,1780.4879,-1919.2410,13.4929,270.0209,25,1, VEHICLE_RESPAWN_TIME); // жд аш8
	g_BusVehicles[14] = AddStaticVehicleEx(431,1780.5341,-1924.7939,13.4949,269.6500,25,1, VEHICLE_RESPAWN_TIME); // жд аш8
	g_BusVehicles[15] = AddStaticVehicleEx(431,1780.4974,-1930.7859,13.4933,269.6501,25,1, VEHICLE_RESPAWN_TIME); // жд аш8
	g_BusVehicles[16] = AddStaticVehicleEx(431,-1982.7197,210.7345,27.8209,179.9999,6,6, VEHICLE_RESPAWN_TIME); // Автобус (внутригородской Сф)
	g_BusVehicles[17] = AddStaticVehicleEx(431,-1989.2145,210.5109,27.7941,180.0199,6,6, VEHICLE_RESPAWN_TIME); // Автобус (внутригородской Сф)
	g_BusVehicles[18] = AddStaticVehicleEx(431,-1995.0586,211.0055,27.8486,179.7657,6,6, VEHICLE_RESPAWN_TIME); // Автобус (внутригородской Сф)
	g_BusVehicles[19] = AddStaticVehicleEx(431,-1989.7977,84.3674,27.8264,1.0185,6,6, VEHICLE_RESPAWN_TIME); // 6
	g_BusVehicles[20] = AddStaticVehicleEx(431,-1996.2612,84.6856,27.8238,1.0432,6,6, VEHICLE_RESPAWN_TIME); // 5
	g_BusVehicles[21] = AddStaticVehicleEx(431,-1983.9674,84.4779,27.8052,1.3511,6,6, VEHICLE_RESPAWN_TIME); // 4
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~Личензёры ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_SchoolVehicles[0] =  AddStaticVehicleEx(426,-2093.7451,-84.7866,34.9072,180.1719,2,2,VEHICLE_RESPAWN_TIME);
	g_SchoolVehicles[1] =  AddStaticVehicleEx(426,-2085.1897,-84.5558,34.9636,180.2919,2,2,VEHICLE_RESPAWN_TIME);
	g_SchoolVehicles[2] =  AddStaticVehicleEx(426,-2081.2437,-84.3829,34.9646,180.1252,2,2,VEHICLE_RESPAWN_TIME);
	g_SchoolVehicles[3] =  AddStaticVehicleEx(426,-2076.9175,-84.3522,34.9647,180.1982,2,2,VEHICLE_RESPAWN_TIME);
	g_SchoolVehicles[4] =  AddStaticVehicleEx(426,-2089.3032,-84.5302,34.9083,181.2357,2,2,VEHICLE_RESPAWN_TIME);// лицкар
	g_SchoolVehicles[5] =  AddStaticVehicleEx(426,-2077.3838,-98.5273,34.9071,359.8672,2,2,VEHICLE_RESPAWN_TIME); // g_SchoolVehicles
	g_SchoolVehicles[6] =  AddStaticVehicleEx(426,-2081.4502,-98.5179,35.1366,359.8672,2,2,VEHICLE_RESPAWN_TIME); // licca1
	g_SchoolVehicles[7] =  AddStaticVehicleEx(426,-2084.8586,-98.5100,35.1366,359.8672,2,2,VEHICLE_RESPAWN_TIME); // licca2
	g_SchoolVehicles[8] =  AddStaticVehicleEx(426,-2088.7642,-98.5010,35.8296,359.8672,2,2,VEHICLE_RESPAWN_TIME); // licca3
	g_SchoolVehicles[9] =  AddStaticVehicleEx(426,-2093.6814,-98.4791,34.8978,359.8516,2,2,VEHICLE_RESPAWN_TIME); // licca4
	g_SchoolVehicles[10] = AddStaticVehicleEx(487,-2028.3884,-111.6844,39.4441,356.9951,2,2, VEHICLE_RESPAWN_TIME); // lic mav
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~Якудза~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_YakuzaVehicles[0] = AddStaticVehicleEx(545,657.5997,-1276.7667,13.4468,271.3135,0,0,VEHICLE_RESPAWN_TIME); // car1
	g_YakuzaVehicles[1] = AddStaticVehicleEx(545,657.4907,-1282.2623,13.4460,271.3908,0,0,VEHICLE_RESPAWN_TIME); // car2
	g_YakuzaVehicles[2] = AddStaticVehicleEx(409,670.2265,-1290.8226,13.3445,179.5162,0,0,VEHICLE_RESPAWN_TIME);// car3
	g_YakuzaVehicles[3] = AddStaticVehicleEx(550,671.3432,-1261.5244,13.4031,142.7224,0,0,VEHICLE_RESPAWN_TIME); // car4
	g_YakuzaVehicles[4] = AddStaticVehicleEx(550,670.5089,-1255.1802,13.4418,141.8109,0,0,VEHICLE_RESPAWN_TIME); // car5
	g_YakuzaVehicles[5] = AddStaticVehicleEx(550,659.0330,-1255.4954,13.4190,205.9666,0,0,VEHICLE_RESPAWN_TIME); // car6
	g_YakuzaVehicles[6] = AddStaticVehicleEx(550,658.2458,-1261.8804,13.4442,215.9250,0,0,VEHICLE_RESPAWN_TIME); // car7
	g_YakuzaVehicles[7] = AddStaticVehicleEx(487,680.8552,-1262.0970,13.8105,0.1540,0,0,VEHICLE_RESPAWN_TIME); // car8
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~LSPD~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_LspdVehicles[0] = AddStaticVehicleEx(596,1602.4960,-1683.9705,5.6106,89.9966,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[1] = AddStaticVehicleEx(596,1602.4961,-1688.1863,5.6106,89.9944,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[2] = AddStaticVehicleEx(596,1602.4960,-1692.1858,5.6106,89.9963,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[3] = AddStaticVehicleEx(596,1602.4961,-1696.4399,5.6106,89.9965,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[4] = AddStaticVehicleEx(596,1602.4961,-1700.4475,5.6105,89.9928,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[5] = AddStaticVehicleEx(596,1602.4973,-1704.7720,5.6111,89.9599,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[6] = AddStaticVehicleEx(596,1591.1188,-1710.8458,5.6106,359.9953,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[7] = AddStaticVehicleEx(596,1587.0615,-1710.8457,5.6106,359.9914,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[8] = AddStaticVehicleEx(596,1582.9340,-1710.8418,5.6106,359.9973,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[9] = AddStaticVehicleEx(596,1578.0387,-1710.8459,5.6106,359.9960,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[10] = AddStaticVehicleEx(596,1574.0431,-1710.8464,5.6115,359.9565,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[11] = AddStaticVehicleEx(596,1569.6342,-1710.8481,5.5788,359.9579,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[12] = AddStaticVehicleEx(596,1558.3914,-1710.8352,5.6231,359.9962,79,1,VEHICLE_RESPAWN_TIME); // lspd copcar
	g_LspdVehicles[13] = AddStaticVehicleEx(596,1584.5720,-1672.3798,5.6135,269.9952,79,1,VEHICLE_RESPAWN_TIME); // lspd white copcar
	g_LspdVehicles[14] = AddStaticVehicleEx(596,1584.5693,-1668.1559,5.6123,269.9404,79,1,VEHICLE_RESPAWN_TIME); // lspd white copcar
	g_LspdVehicles[15] = AddStaticVehicleEx(523,1545.6881,-1684.3760,5.4628,89.8548,79,1,VEHICLE_RESPAWN_TIME); // lspd copbike
	g_LspdVehicles[16] = AddStaticVehicleEx(523,1545.6832,-1680.3370,5.4628,90.0000,79,1,VEHICLE_RESPAWN_TIME); // lspd copbike
	g_LspdVehicles[17] = AddStaticVehicleEx(523,1545.6796,-1676.2489,5.4715,90.0000,79,1,VEHICLE_RESPAWN_TIME); // lspd copbike
	g_LspdVehicles[18] = AddStaticVehicleEx(523,1545.6934,-1672.1342,5.4719,90.0000,79,1,VEHICLE_RESPAWN_TIME); // lspd copbike
	g_LspdVehicles[19] = AddStaticVehicleEx(523,1545.7043,-1667.6414,5.4657,89.5909,79,1,VEHICLE_RESPAWN_TIME); // lspd copbike
	g_LspdVehicles[20] = AddStaticVehicleEx(599,1545.6930,-1663.1404,5.4719,90.0000,79,1,VEHICLE_RESPAWN_TIME); //
	g_LspdVehicles[21] = AddStaticVehicleEx(599,1545.4475,-1659.0334,5.6477,89.9272,79,1,VEHICLE_RESPAWN_TIME); //
	g_LspdVehicles[22] = AddStaticVehicleEx(599,1545.4456,-1655.0054,5.6652,89.9993,79,1,VEHICLE_RESPAWN_TIME); //
	g_LspdVehicles[23] = AddStaticVehicleEx(427,1538.1487,-1644.9996,6.0336,180.0003,79,1,VEHICLE_RESPAWN_TIME); // lspd enfoncer
	g_LspdVehicles[24] = AddStaticVehicleEx(427,1534.1730,-1644.9996,6.0335,180.0002,79,1,VEHICLE_RESPAWN_TIME); // lspd enfoncer
	g_LspdVehicles[25] = AddStaticVehicleEx(427,1529.9532,-1644.9991,6.0335,180.0003,79,1,VEHICLE_RESPAWN_TIME); // lspd enfoncer
	g_LspdVehicles[26] = AddStaticVehicleEx(497,1551.7830,-1609.5548,13.5595,270.2284,79,1,VEHICLE_RESPAWN_TIME); // lspd mav
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~FBI~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_FbiVehicles[0] = AddStaticVehicleEx(490,-282.78897095,1559.98547363,75.67950439,134.99987793,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[1] = AddStaticVehicleEx(490,-302.76391602,1579.74255371,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[2] = AddStaticVehicleEx(490,-297.62429810,1574.86145020,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[3] = AddStaticVehicleEx(490,-292.53128052,1570.04650879,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[4] = AddStaticVehicleEx(490,-287.66308594,1565.09375000,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[5] = AddStaticVehicleEx(490,-278.06985474,1554.78540039,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[6] = AddStaticVehicleEx(490,-273.25796509,1550.03466797,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[7] = AddStaticVehicleEx(490,-268.38122559,1544.91735840,75.67950439,134.99450684,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[8] = AddStaticVehicleEx(497,-345.86730957,1514.89086914,79.13937378,270.00000000,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[9] = AddStaticVehicleEx(497,-294.32281494,1530.49829102,75.62437439,270.00000000,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[10] = AddStaticVehicleEx(528,-336.49414062,1515.08825684,75.54437256,0.00000000,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[11] = AddStaticVehicleEx(528,-330.32855225,1515.08825684,75.54437256,0.00000000,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[12] = AddStaticVehicleEx(528,-324.20822144,1515.08825684,75.54437256,0.00000000,0,0,VEHICLE_RESPAWN_TIME);
	g_FbiVehicles[13] = AddStaticVehicleEx(528,-317.73641968,1515.08825684,75.54195404,0.00000000,0,0,VEHICLE_RESPAWN_TIME);
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ БАЙКЕРЫ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_BikerVehicles[0] = AddStaticVehicleEx(463,-288.1237,1326.4468,54.0384,82.2966,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[1] = AddStaticVehicleEx(463,-288.4410,1322.2158,53.9419,79.5772,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[2] = AddStaticVehicleEx(463,-289.2085,1317.4149,53.8319,81.5161,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[3] = AddStaticVehicleEx(463,-289.8720,1312.6338,53.7218,83.2934,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[4] = AddStaticVehicleEx(463,-290.3661,1307.9170,53.6143,82.9926,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[5] = AddStaticVehicleEx(463,-290.6939,1303.3986,53.4998,78.9316,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[6] = AddStaticVehicleEx(463,-291.4610,1298.6102,53.3586,80.6310,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[7] = AddStaticVehicleEx(463,-291.9395,1293.8522,53.2165,85.0078,0,1,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[8] = AddStaticVehicleEx(463,-78.8586,1339.4990,10.6038,7.5562,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[9] = AddStaticVehicleEx(463,-82.0786,1338.9763,10.4823,8.1109,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[10] = AddStaticVehicleEx(463,-84.9006,1338.8241,10.3658,4.7893,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[11] = AddStaticVehicleEx(463,-88.2032,1337.9528,10.2529,7.1636,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[12] = AddStaticVehicleEx(463,-91.7924,1337.9701,10.0990,5.1791,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[13] = AddStaticVehicleEx(463,-94.6867,1337.5344,9.9934,3.3484,30,0,VEHICLE_RESPAWN_TIME); // moobike
	g_BikerVehicles[14] = AddStaticVehicleEx(463,-98.0663,1337.2067,9.8803,4.1470,30,0,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[15] = AddStaticVehicleEx(463,-101.1826,1336.9733,9.7849,2.1120,30,0,VEHICLE_RESPAWN_TIME); // motobike
	g_BikerVehicles[16] = AddStaticVehicleEx(463,-104.5044,1336.7177,9.6930,3.6420,30,0,VEHICLE_RESPAWN_TIME); // motobike
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~Продуктовозы~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_ProductVehicles[0] = AddStaticVehicleEx(440,2152.9248,-2289.0989,13.5193,224.1818,1,2,VEHICLE_RESPAWN_TIME); // Loadprods1
	g_ProductVehicles[1] = AddStaticVehicleEx(440,2158.8899,-2298.5437,13.6406,314.9946,3,4,VEHICLE_RESPAWN_TIME); // Loadprods2
	g_ProductVehicles[2] = AddStaticVehicleEx(440,2162.7783,-2302.4321,13.7134,314.9946,5,6,VEHICLE_RESPAWN_TIME); // Loadprods3
	g_ProductVehicles[3] = AddStaticVehicleEx(440,2165.7649,-2305.4187,13.7693,314.9946,3,3,VEHICLE_RESPAWN_TIME); // Loadprods
	g_ProductVehicles[4] = AddStaticVehicleEx(440,2170.0503,-2309.7046,13.8495,314.9946,2,2,VEHICLE_RESPAWN_TIME); // Loadprod5
	g_ProductVehicles[5] = AddStaticVehicleEx(440,2172.9131,-2312.5674,13.9030,314.9946,1,1,VEHICLE_RESPAWN_TIME); // Loadprod6
	g_ProductVehicles[6] = AddStaticVehicleEx(440,2175.6882,-2315.3428,13.9550,314.9946,0,1,VEHICLE_RESPAWN_TIME); // Loadprod7
	g_ProductVehicles[7] = AddStaticVehicleEx(440,2166.9712,-2275.3091,13.4915,224.1823,4,3,VEHICLE_RESPAWN_TIME); // prods
	g_ProductVehicles[8] = AddStaticVehicleEx(440,2174.5007,-2267.9897,13.5249,224.1818,3,4,VEHICLE_RESPAWN_TIME); // prods2
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Бензовозы ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_FuelTruckVehicles[0] = AddStaticVehicleEx(552,-1004.8691,-686.8160,32.6148,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз
	g_FuelTruckVehicles[1] = AddStaticVehicleEx(552,-1004.9096,-681.8693,32.6147,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз1
	g_FuelTruckVehicles[2] = AddStaticVehicleEx(552,-1004.9517,-676.7342,32.6146,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз2
	g_FuelTruckVehicles[3] = AddStaticVehicleEx(552,-1004.9948,-671.4503,32.6146,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз3
	g_FuelTruckVehicles[4] = AddStaticVehicleEx(552,-1005.0370,-666.2866,32.6145,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз4
	g_FuelTruckVehicles[5] = AddStaticVehicleEx(552,-1005.0771,-661.3845,32.6145,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз5
	g_FuelTruckVehicles[6] = AddStaticVehicleEx(552,-1005.1198,-656.1423,32.6144,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз6
	g_FuelTruckVehicles[7] = AddStaticVehicleEx(552,-1005.1617,-651.0016,32.6144,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз7
	g_FuelTruckVehicles[8] = AddStaticVehicleEx(552,-1005.2026,-645.9958,32.6143,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз8
	g_FuelTruckVehicles[9] = AddStaticVehicleEx(552,-1005.2440,-640.9403,32.6143,90.4683,3,3,VEHICLE_RESPAWN_TIME); // бенз9
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Армия: Авианосец ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_ArmySfVehicles[0] = AddStaticVehicleEx(430,-1441.8682,504.9640,-0.1769,90.9145,46,26,VEHICLE_RESPAWN_TIME); //197 Predator NG
	g_ArmySfVehicles[1] = AddStaticVehicleEx(430,-1444.5718,497.6307,-0.2322,87.5099,46,26,VEHICLE_RESPAWN_TIME); //198 Predator NG
	g_ArmySfVehicles[2] = AddStaticVehicleEx(425,-1321.2970,451.5090,10.1526,359.4870,-1,-1,VEHICLE_RESPAWN_TIME); //201 Hunter NG
	g_ArmySfVehicles[3] = AddStaticVehicleEx(500,-1353.6660,456.0155,7.1822,358.8921,77,77,VEHICLE_RESPAWN_TIME); //209 Patriot NG
	g_ArmySfVehicles[4] = AddStaticVehicleEx(500,-1359.6062,456.1287,7.1794,0.0182,77,77,VEHICLE_RESPAWN_TIME); //210 Patriot NG
	g_ArmySfVehicles[5] = AddStaticVehicleEx(500,-1365.3795,456.2010,7.1801,358.6357,77,77,VEHICLE_RESPAWN_TIME); //211 Patriot NG
	g_ArmySfVehicles[6] = AddStaticVehicleEx(500,-1371.9751,455.8160,6.9083,0.0272,77,77,VEHICLE_RESPAWN_TIME); //212 Patriot NG NG
	g_ArmySfVehicles[7] = AddStaticVehicleEx(500,-1377.7911,455.9774,6.9080,357.9779,77,77,VEHICLE_RESPAWN_TIME); //213 Patriot NG NG
	g_ArmySfVehicles[8] = AddStaticVehicleEx(470,-1349.2837,477.7738,7.1829,179.4220,44,86,VEHICLE_RESPAWN_TIME); //214 Patriot NG NG
	g_ArmySfVehicles[9] = AddStaticVehicleEx(470,-1364.6016,477.6506,7.1792,179.2383,44,86,VEHICLE_RESPAWN_TIME); //216 Patriot NG
	g_ArmySfVehicles[10] = AddStaticVehicleEx(470,-1355.0463,478.0815,7.2217,178.7839,44,86,VEHICLE_RESPAWN_TIME); // хаммерс
	g_ArmySfVehicles[11] = AddStaticVehicleEx(470,-1359.6847,478.1800,7.2218,178.7839,44,86,VEHICLE_RESPAWN_TIME); // хаммерс2
	g_ArmySfVehicles[12] = AddStaticVehicleEx(470,-1369.2739,477.6253,7.2072,180.1879,44,86,VEHICLE_RESPAWN_TIME); // хаммерс3
	g_ArmySfVehicles[13] = AddStaticVehicleEx(470,-1372.6136,477.6143,7.2072,180.1879,44,86,VEHICLE_RESPAWN_TIME); // хаммерс4
	g_ArmySfVehicles[14] = AddStaticVehicleEx(470,-1376.8743,477.6003,7.2072,180.1879,44,86,VEHICLE_RESPAWN_TIME); // хаммерс5
	g_ArmySfVehicles[15] = AddStaticVehicleEx(470,-1380.5624,477.5882,7.2072,180.1879,44,86,VEHICLE_RESPAWN_TIME); // хаммерс6
	g_ArmySfVehicles[16] = AddStaticVehicleEx(500,-1384.5066,477.5753,7.2072,180.1879,77,77,VEHICLE_RESPAWN_TIME); // хаммерс7
	g_ArmySfVehicles[17] = AddStaticVehicleEx(470,-1384.4559,455.7066,7.1793,359.5523,44,86,VEHICLE_RESPAWN_TIME); // хаммерс8
	g_ArmySfVehicles[18] = AddStaticVehicleEx(563,-1450.30004883,494.89999390,19.10000038,270.00000000,1,1,VEHICLE_RESPAWN_TIME); //Raindance
	g_ArmySfVehicles[19] = AddStaticVehicleEx(563,-1450.19995117,506.79998779,19.10000038,270.00000000,1,1,VEHICLE_RESPAWN_TIME); //Raindance
	g_ArmySfVehicles[20] = AddStaticVehicleEx(497,-1435.40002441,494.50000000,18.50000000,323.00000000,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[21] = AddStaticVehicleEx(497,-1426.00000000,493.79998779,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[22] = AddStaticVehicleEx(497,-1417.00000000,493.20001221,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[23] = AddStaticVehicleEx(497,-1407.90002441,491.89999390,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[24] = AddStaticVehicleEx(497,-1300.50000000,497.29998779,18.50000000,328.00000000,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[25] = AddStaticVehicleEx(497,-1271.09997559,496.20001221,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[26] = AddStaticVehicleEx(497,-1280.40002441,497.00000000,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[27] = AddStaticVehicleEx(497,-1290.40002441,497.39999390,18.50000000,322.99804688,16,16,VEHICLE_RESPAWN_TIME); //Police Maverick
	g_ArmySfVehicles[28] = AddStaticVehicleEx(548,-1250.00000000,447.20001221,9.10000038,26.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //мясовоз 0
	g_ArmySfVehicles[29] = AddStaticVehicleEx(548,-1267.90002441,446.20001221,9.10000038,25.99914551,-1,-1,VEHICLE_RESPAWN_TIME); //Мясовоз 1
	g_ArmySfVehicles[30] = AddStaticVehicleEx(431,-1238.1909,474.0624,7.3122,89.7482,0,16,VEHICLE_RESPAWN_TIME); // bus 3
	g_ArmySfVehicles[31] = AddStaticVehicleEx(431,-1238.2205,467.2302,7.3280,89.7460,0,16,VEHICLE_RESPAWN_TIME); // bus 3
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Ацтеки ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_GangMaterialsVehicles[2] = AddStaticVehicleEx(482,1667.7356,-2114.6497,13.6716,268.7791,2,1,VEHICLE_RESPAWN_TIME); // actek 482ID2
	g_AztecasVehicles[0] = AddStaticVehicleEx(534,1693.9906,-2106.1409,13.2579,218.1163,2,1,VEHICLE_RESPAWN_TIME); // azt
	g_AztecasVehicles[1] = AddStaticVehicleEx(534,1694.0557,-2119.6599,13.2577,327.5815,2,1,VEHICLE_RESPAWN_TIME); // azt1
	g_AztecasVehicles[2] = AddStaticVehicleEx(567,1688.3932,-2119.7639,13.4361,322.7857,2,1,VEHICLE_RESPAWN_TIME); // azt2
	g_AztecasVehicles[3] = AddStaticVehicleEx(567,1682.9492,-2119.3979,13.4430,321.0048,2,1,VEHICLE_RESPAWN_TIME); // azt3
	g_AztecasVehicles[4] = AddStaticVehicleEx(567,1683.1863,-2106.7068,13.4207,216.6018,2,1,VEHICLE_RESPAWN_TIME); // azt4
	g_AztecasVehicles[5] = AddStaticVehicleEx(567,1688.2045,-2106.3333,13.4105,216.0479,2,1,VEHICLE_RESPAWN_TIME); // azt5
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Вагос ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_VagosVehicles[0] = AddStaticVehicleEx(474,2265.89990234,-1049.09997559,50.00000000,173.73999023,6,1,VEHICLE_RESPAWN_TIME); //Hermes
	g_VagosVehicles[1] = AddStaticVehicleEx(474,2269.69995117,-1052.00000000,49.13999939,173.99224854,6,1,VEHICLE_RESPAWN_TIME); //Hermes
	g_VagosVehicles[2] = AddStaticVehicleEx(467,2272.30004883,-1031.90002441,51.50000000,140.24993896,6,1,VEHICLE_RESPAWN_TIME); //Oceanic
	g_VagosVehicles[3] = AddStaticVehicleEx(467,2274.69995117,-1034.09997559,50.86999893,140.03796387,6,1,VEHICLE_RESPAWN_TIME); //Oceanic
	g_VagosVehicles[4] = AddStaticVehicleEx(467,2277.19995117,-1036.30004883,50.19999695,140.24597168,6,1,VEHICLE_RESPAWN_TIME); //Oceanic
	g_GangMaterialsVehicles[0] = AddStaticVehicleEx(482,2261.4412,-1032.1356,52.9944,211.1296,6,1,VEHICLE_RESPAWN_TIME); //Burrito
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Grove~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_GroveVehicles[0] = AddStaticVehicleEx(466,2509.4546,-1672.3202,13.1243,344.6401,86,86,VEHICLE_RESPAWN_TIME); // Grove1 ID466
	g_GroveVehicles[1] = AddStaticVehicleEx(466,2501.7976,-1655.2771,13.2447,65.5278,86,86,VEHICLE_RESPAWN_TIME); // Grove2 ID466
	g_GroveVehicles[2] = AddStaticVehicleEx(492,2501.9768,-1679.2665,13.1559,332.8157,86,86,VEHICLE_RESPAWN_TIME); // Grove3 ID492
	g_GroveVehicles[3] = AddStaticVehicleEx(492,2496.8914,-1680.3163,13.1235,336.7595,86,86,VEHICLE_RESPAWN_TIME); // Grove4 ID492
	g_GroveVehicles[4] = AddStaticVehicleEx(600,2491.6265,-1680.6606,13.0756,335.1679,86,86,VEHICLE_RESPAWN_TIME); // Grove5 ID600
	g_GroveVehicles[5] = AddStaticVehicleEx(600,2486.8145,-1680.7172,13.0733,333.5177,86,86,VEHICLE_RESPAWN_TIME); // Grove6 ID600
	g_GangMaterialsVehicles[1] = AddStaticVehicleEx(482,2505.9600,-1695.1427,13.6702,0.5613,86,86,1800); //3фура
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Rifa Gang ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_RifaVehicles[0] = AddStaticVehicleEx(518,2160.0593,-1791.0397,13.1464,221.3581,12,12,VEHICLE_RESPAWN_TIME); // Rifa1 ID 518
	g_RifaVehicles[1] = AddStaticVehicleEx(518,2166.1038,-1790.7941,13.1499,215.8245,12,12,VEHICLE_RESPAWN_TIME); // Rifa2 ID 518
	g_RifaVehicles[2] = AddStaticVehicleEx(518,2171.5347,-1790.6454,13.1561,211.0096,12,12,VEHICLE_RESPAWN_TIME); // Rifa3 ID 518
	g_RifaVehicles[3] = AddStaticVehicleEx(529,2189.7283,-1808.5448,13.0771,45.6864,12,12,VEHICLE_RESPAWN_TIME); // Rifa4 ID529
	g_RifaVehicles[4] = AddStaticVehicleEx(529,2189.7832,-1802.9811,13.0446,47.5120,12,12,VEHICLE_RESPAWN_TIME);// Rifa5 ID529
	g_RifaVehicles[5] = AddStaticVehicleEx(529,2190.1123,-1797.8611,13.0546,51.0337,12,12,VEHICLE_RESPAWN_TIME); // Rifa6 ID529
	g_GangMaterialsVehicles[3] = AddStaticVehicleEx(482,2189.2334,-1788.5298,13.5150,2.3655,12,12,1800); //3фура
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Ballas ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_BallasVehicles[0] = AddStaticVehicleEx(412,2077.8625,-1153.3015,23.6736,43.7585,85,85,VEHICLE_RESPAWN_TIME); // тачка1
	g_BallasVehicles[1] = AddStaticVehicleEx(412,2075.9939,-1157.7531,23.5809,40.0640,85,85,VEHICLE_RESPAWN_TIME); // тачка2
	g_BallasVehicles[2] = AddStaticVehicleEx(566,2060.6475,-1158.4047,23.6059,309.5142,85,85,VEHICLE_RESPAWN_TIME); // тачка 3
	g_BallasVehicles[3] = AddStaticVehicleEx(566,2060.1465,-1154.1606,23.6199,316.1794,85,85,VEHICLE_RESPAWN_TIME); // тачка4
	g_BallasVehicles[4] = AddStaticVehicleEx(516,2116.5042,-1165.4840,24.2529,179.0089,85,85,VEHICLE_RESPAWN_TIME); // тачка
	g_BallasVehicles[5] = AddStaticVehicleEx(516,2120.9307,-1165.5259,24.0996,177.3602,85,85,VEHICLE_RESPAWN_TIME); // тачка
	g_GangMaterialsVehicles[4] = AddStaticVehicleEx(482,2089.0308,-1170.7562,25.5614,89.6640,85,85,1800); // фургон
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Армия: Армия ЛВ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_ArmyLvVehicles[0] = AddStaticVehicleEx(470,298.2967,1853.6998,17.6338,302.8705,0,0,VEHICLE_RESPAWN_TIME); // хамер
	g_ArmyLvVehicles[1] = AddStaticVehicleEx(470,298.0477,1860.1593,17.6332,306.5994,0,0,VEHICLE_RESPAWN_TIME); // хамер1
	g_ArmyLvVehicles[2] = AddStaticVehicleEx(470,298.4892,1868.7920,17.6307,305.5641,0,0,VEHICLE_RESPAWN_TIME); // хамер3
	g_ArmyLvVehicles[3] = AddStaticVehicleEx(470,277.0547,1946.1132,17.6323,272.4009,0,0,VEHICLE_RESPAWN_TIME); // хамер4
	g_ArmyLvVehicles[4] = AddStaticVehicleEx(470,275.3992,1965.8142,17.6323,273.5268,0,0,VEHICLE_RESPAWN_TIME); // хамер5
	g_ArmyLvVehicles[5] = AddStaticVehicleEx(470,276.8373,1950.2847,17.6333,272.4327,0,0,VEHICLE_RESPAWN_TIME); // хамер6
	g_ArmyLvVehicles[6] = AddStaticVehicleEx(470,276.4994,1956.3099,17.6330,270.2390,0,0,VEHICLE_RESPAWN_TIME); // хамер7
	g_ArmyLvVehicles[7] = AddStaticVehicleEx(470,275.4774,1962.0948,17.6371,274.4171,0,0,VEHICLE_RESPAWN_TIME); // хамер8
	g_ArmyLvVehicles[8] = AddStaticVehicleEx(425,288.3243,1928.8093,18.2336,275.8014,37,37,VEHICLE_RESPAWN_TIME); // аппач
	g_ArmyLvVehicles[9] = AddStaticVehicleEx(432,272.5260,2051.6086,17.3544,183.8681,0,0,VEHICLE_RESPAWN_TIME); // танк
	g_ArmyLvVehicles[10] = AddStaticVehicleEx(432,281.2265,2052.1973,17.3544,183.8681,0,0,VEHICLE_RESPAWN_TIME); // танк
	g_ArmyLvVehicles[11] = AddStaticVehicleEx(520,314.8157,2052.8928,18.6702,181.2181,0,0,VEHICLE_RESPAWN_TIME); // гидраа
	g_ArmyLvVehicles[12] = AddStaticVehicleEx(520,302.6985,2052.6353,18.6702,181.2181,0,0,VEHICLE_RESPAWN_TIME); // гидраа2
	g_ArmyLvVehicles[13] = AddStaticVehicleEx(500,221.9194,1855.0072,13.0356,1.6078,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[14] = AddStaticVehicleEx(500,217.1713,1854.8744,13.0242,1.6078,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[15] = AddStaticVehicleEx(500,212.6617,1854.7483,13.0134,1.6078,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[16] = AddStaticVehicleEx(500,203.7943,1862.3488,13.2462,271.1720,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[17] = AddStaticVehicleEx(500,203.7240,1866.9736,13.2801,271.3324,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[18] = AddStaticVehicleEx(500,203.5927,1872.2008,13.2459,271.1720,77,77,VEHICLE_RESPAWN_TIME); // тачка
	g_ArmyLvVehicles[19] = AddStaticVehicleEx(497,144.9689,1950.7150,29.1754,359.9992,44,44,VEHICLE_RESPAWN_TIME); // обычный верт
	g_ArmyLvVehicles[20] = AddStaticVehicleEx(497,135.1045,1950.7152,29.1515,359.9985,44,44,VEHICLE_RESPAWN_TIME); // обычный верт2
	g_ArmyLvVehicles[21] = AddStaticVehicleEx(470,317.5983,1796.7000,17.6335,359.8372,0,0,VEHICLE_RESPAWN_TIME); // гидраа2
	g_ArmyLvVehicles[22] = AddStaticVehicleEx(470,312.3935,1796.7180,17.6630,359.8343,0,0,VEHICLE_RESPAWN_TIME);  // сюданах
	g_ArmyLvVehicles[23] = AddStaticVehicleEx(470,307.3818,1796.7289,17.6332,359.8372,0,0,VEHICLE_RESPAWN_TIME); // гидраа2
	g_ArmyLvVehicles[24] = AddStaticVehicleEx(470,301.5827,1796.7452,17.6331,359.8372,0,0,VEHICLE_RESPAWN_TIME);  // гидраа2
	g_ArmyLvVehicles[25] = AddStaticVehicleEx(500,167.30000305,1955.09997559,19.60000038,270.00000000,35,34,VEHICLE_RESPAWN_TIME); //Mesa
	g_ArmyLvVehicles[26] = AddStaticVehicleEx(500,168.30000305,1969.40002441,19.70000076,270.00000000,35,34,VEHICLE_RESPAWN_TIME); //Mesa
	g_ArmyLvVehicles[27] = AddStaticVehicleEx(500,167.80000305,1963.09997559,19.70000076,270.00000000,35,34,VEHICLE_RESPAWN_TIME); //Mesa
	g_ArmyLvVehicles[28] = AddStaticVehicleEx(500,168.80000305,1976.19995117,19.79999924,270.00000000,35,34,VEHICLE_RESPAWN_TIME); //Mesa
	g_ArmyLvVehicles[29] = AddStaticVehicleEx(500,169.00000000,1983.59997559,19.79999924,270.00000000,35,34,VEHICLE_RESPAWN_TIME); //Mesa
	g_ArmyLvVehicles[30] = AddStaticVehicleEx(470,181.89999390,1955.69995117,19.29999924,90.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //Patriot
	g_ArmyLvVehicles[31] = AddStaticVehicleEx(470,181.80000305,1962.50000000,19.29999924,90.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //Patriot
	g_ArmyLvVehicles[32] = AddStaticVehicleEx(470,181.60000610,1969.30004883,19.29999924,90.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //Patriot
	g_ArmyLvVehicles[33] = AddStaticVehicleEx(470,181.39999390,1976.69995117,19.39999962,90.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //Patriot
	g_ArmyLvVehicles[34] = AddStaticVehicleEx(470,181.39999390,1983.80004883,19.39999962,90.00000000,-1,-1,VEHICLE_RESPAWN_TIME); //Patriot
	g_ArmyLvVehicles[35] = AddStaticVehicleEx(431,345.3747,1910.3640,17.7833,88.1661,0,16,VEHICLE_RESPAWN_TIME); // bus 19
	g_ArmyLvVehicles[36] = AddStaticVehicleEx(431,345.1892,1904.5848,17.7811,88.1675,0,16,VEHICLE_RESPAWN_TIME); // bus 19
	g_ArmyMaterialsVehicles[0] = AddStaticVehicleEx(433,275.2985,1982.4747,18.0773,269.3129,34,34,VEHICLE_RESPAWN_TIME); // грузовикк
	g_ArmyMaterialsVehicles[1] = AddStaticVehicleEx(433,275.3807,1989.3337,18.0773,269.3129,34,34,VEHICLE_RESPAWN_TIME); // грузовикк1
	g_ArmyMaterialsVehicles[2] = AddStaticVehicleEx(433,275.4670,1996.5306,18.0773,269.3129,34,34,VEHICLE_RESPAWN_TIME); // грузовикк2
	//--------------------------------------------- Лодки
	AddStaticVehicle(493,172.6700,-1940.9637,-0.2146,216.3100,0,1); // катер
	AddStaticVehicle(493,720.3871,-1699.4130,-0.0808,354.4432,0,3); // катер
	AddStaticVehicle(493,719.9667,-1629.4375,-0.1812,174.6381,0,2); // катер
	AddStaticVehicle(484,298.5468,-1949.1477,0.1756,84.4214,0,0); // lodka
	AddStaticVehicle(484,253.3852,-1970.0059,0.2083,87.3890,1,1); // lodk2
	AddStaticVehicle(454,457.9967,-1986.1472,0.1566,120.4787,2,1); // kater1
	AddStaticVehicle(454,679.0525,-1993.2633,0.0850,228.0825,2,1); // kater2
	//AddStaticVehicle(538,1707.0365,-1954.1208,13.5624,82.5585,0,0); //249 poezd
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Мопеды на Аш ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	AddStaticVehicle(462,-2039.0035,-81.7812,34.9198,90.1982,1,0); // fag1
	AddStaticVehicle(462,-2039.0121,-83.0013,34.9199,94.4208,1,0); // fag2
	AddStaticVehicle(462,-2039.2716,-84.2450,34.9172,93.1257,1,0); // fag3
	AddStaticVehicle(462,-2039.2813,-85.6297,34.9202,91.5050,1,0); // fag4
	AddStaticVehicle(462,-2039.2976,-87.0714,34.9201,92.8981,1,0); // fag5
	AddStaticVehicle(462,-2039.3160,-88.2987,34.9185,95.2602,1,0); // fag6
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ мопеды на вокзале ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	AddStaticVehicle(462, 1674.0853, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1672.3853, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1669.2853, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1667.6853, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1664.5530, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1663.0530, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1659.7531, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1658.1531, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1655.1531, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1653.4531, -1610.0142, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1650.2720, -1610.0077, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1648.7720, -1610.0077, 13.0387, 0.0000, 1, 1);
	AddStaticVehicle(462, 1645.7720, -1610.0077, 13.0701, 0.0000, 1, 1);
	AddStaticVehicle(462, 1644.0972, -1610.0077, 13.0701, 0.0000, 1, 1);
	AddStaticVehicle(462, 1641.0972, -1610.0077, 13.1173, 0.0000, 1, 1);
	AddStaticVehicle(462, 1639.4972, -1610.0077, 13.1173, 0.0000, 1, 1);
	AddStaticVehicle(462, 1636.4972, -1610.0077, 13.1510, 0.0000, 1, 1);
	AddStaticVehicle(462, 1634.9572, -1610.0077, 13.1510, 0.0000, 1, 1);
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ У больницы ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	AddStaticVehicle(462,1187.6088,-1342.6759,13.1652,270.5222,1,1); // 1
	AddStaticVehicle(462,1187.3779,-1344.4041,13.1661,260.7787,1,1); // 1
	AddStaticVehicle(462,1187.4670,-1346.5083,13.1653,262.3829,1,1); // 1
	AddStaticVehicle(462,1187.4790,-1348.5396,13.1661,262.5528,1,1); // 1
	AddStaticVehicle(462,1187.4399,-1350.3691,13.1680,262.0822,1,1); // 1
	AddStaticVehicle(462,1187.4364,-1352.0081,13.1685,263.4530,1,1); // 1
	return true;
}

stock IsSuperCar(carId)
{
	switch(GetVehicleModel(carId))
	{
		case 411,541,602,429,552,402,415,477,506,451,522: {return true;}
	}
	return false;
}

stock IsPoliceCar(carId)
{
	if(carId >= g_FbiVehicles[0] && carId <= g_FbiVehicles[13]|| carId >= g_LspdVehicles[0] && carId <= g_LspdVehicles[26] || carId >= g_SfpdVehicles[0] && carId <= g_SfpdVehicles[28] || carId >= g_LvpdVehicles[0] && carId <= g_LvpdVehicles[18])
	{
		return true;
	}
	return false;
}

stock IsAmbulance(carId)
{
	if(carId >= g_MedicVehicles[0] && carId <= g_MedicVehicles[10])
	{
		return true;
	}
	return false;
}

stock IsMotorcycle(vehicleid)
{
	new result;
	new model = GetVehicleModel(vehicleid);
	switch(model)
	{
		case 509, 481, 510, 462, 448, 581, 522, 461, 521, 523, 463, 586, 468, 471: result = model;
		default: result = 0;
	}
	return result;
}

stock IsCarLicenseRequired(carId)
{
	switch (GetVehicleModel(carId))
	{
		case 400..416,418..424,426..429,431..445,449,451,455,456,458,459,461: return true;
		case 463,466..468,470,471,474,475,477..480,482,483,485,486,489..492,494..496,498..508: return true;
		case 514..518,521..531,533..537,539..547,549..552,554..562,564..568,572..576,578..583,585..589,596..605,609: return true;
	}
	return false;
}

stock IsPlane(carId)
{
	switch(GetVehicleModel(carId))
	{
		case 592,577,511,512,593,520,553,488,476,519,460,425,513,548,417,487,497,563,447,469: { return true;}
	}
	return false;
}

stock IsTruck(carId)
{
	switch(GetVehicleModel(carId))
	{
		case 403,515,514: {return true;}
	}
	return false;
}

stock IsVehicleWithoutSpeedometer(carId)
{
	switch(GetVehicleModel(carId))
	{
		case 592,577,511,512,593,520,553,488,476,519,460,425,513,493,548,417,487,481,509,510,538,462,497,563,447,469,464,465,501,594,564,441: {return true;}
	}
	return false;
}

stock IsBoat(carId){ switch(GetVehicleModel(carId)){case 472,473,493,595,484,430,452..454,446:return true;}return false;}

stock GetNearestVehicle(playerid)
{
	foreach(new i : Vehicle) // audit perf: iterates only created vehicles
	{
		new Float:x,Float:y,Float:z;
		GetVehiclePos(i,x,y,z);
		if(IsPlayerInRangeOfPoint(playerid, 5.0, x, y, z))return i;
	}
	return -1;
}

stock GetNearestCar(playerid)
{
	foreach(new i : Vehicle) // audit perf: iterates only created vehicles
	{
		if(GetVehicleModel(i) != 462 && GetVehicleModel(i) != 482 && GetVehicleModel(i) != 481 && GetVehicleModel(i) != 509 && GetVehicleModel(i) != 510) // audit bug: was || (always true)
		{
			new Float:x,Float:y,Float:z;
			GetVehiclePos(i,x,y,z);
			if(IsPlayerInRangeOfPoint(playerid, 5.0, x, y, z))return i;
		}
	}
	return -1;
}
