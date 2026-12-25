#if defined _srl_world_labels_included
	#endinput
#endif
#define _srl_world_labels_included

#include <YSI_Coding\y_hooks>

forward MiniMapTimer();

new label_update_tick = 0;
new atm_labels[23];



hook OnSecond(hour, minute, second)
{
	Update3DTexts();

	return 1;
}


public MiniMapTimer()
{
	if(Iter_Count(Player) == 0)
		return 1;


	static
		Float:last_x[22],
		Float:last_y[22];

	for(new i = 0; i < 22; i++)
	{
		new
			Float:vehicle_x,
			Float:vehicle_y,
			Float:vehicle_z,
			Float:map_x,
			Float:map_y,
			Float:map_z;

		GetVehiclePos(bus_vehicles[i], vehicle_x, vehicle_y, vehicle_z);

		if(vehicle_x == last_x[i])
		{
			if(vehicle_y == last_y[i])
				continue;
		}


		last_x[i] = vehicle_x;
		last_y[i] = vehicle_y;


		GetMiniMapCoords(vehicle_x, vehicle_y, map_x, map_y, map_z);
		MoveDynamicObject(minimap_objects[i], map_x, map_y, map_z, 0.1, 90.0, 0.0, 0.0);
	}


	return 1;
}



stock LoadMapIcons()
{
	CreateDynamicMapIcon(2087.3442, -1166.4790, 25.4412, 59, 0);
	CreateDynamicMapIcon(2259.4377, -1019.0958, 59.2973, 60, 0);
	CreateDynamicMapIcon(2495.3684, -1688.0365, 13.5553, 62, 0);
	CreateDynamicMapIcon(1667.7356, -2114.6497, 13.6716, 58, 0);
	CreateDynamicMapIcon(2185.9600, -1811.9399, 13.5469, 61, 0);
	CreateDynamicMapIcon(523.9570, -1812.8896, 6.5781, 19, 0);
	CreateDynamicMapIcon(1168.7190, 1363.8005, 13.3900, 56, 0);
	CreateDynamicMapIcon(2187.6892, -2276.5757, 13.5469, 51, 0);
	CreateDynamicMapIcon(1172.2089, -1325.3439, 15.4074, 22, 0);
	CreateDynamicMapIcon(472.4380, -1515.5332, 40.5726, 45, 0);
	CreateDynamicMapIcon(2244.9319, -1664.2234, 15.4766, 45, 0);
	CreateDynamicMapIcon(542.1437, -1272.3624, 51.3059, 55, 0);
	CreateDynamicMapIcon(-1948.4501, 278.1562, 68.9698, 55, 0);
	CreateDynamicMapIcon(-1638.6560, 1206.3889, 68.9698, 55, 0);
	CreateDynamicMapIcon(2023.1849, 1008.1114, 10.8203, 43, 0);
	CreateDynamicMapIcon(1481.2144, -1756.5200, 17.5313, 56, 0);
	CreateDynamicMapIcon(1552.8314, -1675.9022, 16.1953, 30, 0);
	CreateDynamicMapIcon(-2243.8826, -87.9706, 35.3203, 49, 0);
	CreateDynamicMapIcon(-89.6173, 1378.2776, 10.4698, 49, 0);
	CreateDynamicMapIcon(2312.4189, -1641.4185, 22.3378, 49, 0);
	CreateDynamicMapIcon(1414.0972, -1701.0652, 13.5395, 52, 0);
	CreateDynamicMapIcon(-2172.0627, 252.1688, 35.3385, 52, 0);
	CreateDynamicMapIcon(2421.2842, -1221.6509, 25.4070, 49, 0);
	CreateDynamicMapIcon(1834.7672, -1682.3358, 13.4178, 49, 0);
	CreateDynamicMapIcon(-2623.7166, 1410.6890, 7.0938, 49, 0);
	CreateDynamicMapIcon(1365.6863, -1279.8872, 13.5469, 18, 0);
	CreateDynamicMapIcon(-2026.9664, -100.3766, 35.1641, 36, 0);
	CreateDynamicMapIcon(1365.6863, -1279.8872, 13.5469, 18, 0);
	CreateDynamicMapIcon(-2626.6384, 210.3960, 4.5971, 18, 0);
	CreateDynamicMapIcon(2159.5449, 943.2165, 10.8203, 18, 0);
	CreateDynamicMapIcon(2228.5789, -1721.7820, 13.5654, 54, 0);
	CreateDynamicMapIcon(-2270.6406, -155.9734, 35.3203, 54, 0);
	CreateDynamicMapIcon(1961.8124, -2189.2671, 13.5469, 33, 0);
	CreateDynamicMapIcon(2472.409912, 2034.109863, 11.062500, 10, 0);
	CreateDynamicMapIcon(-1211.6858, 1832.1453, 41.9297, 29, 0);
	CreateDynamicMapIcon(2393.384033, 2042.064453, 10.820300, 29, 0);
	CreateDynamicMapIcon(2083.351806, 2224.701171, 11.023400, 29, 0);
	CreateDynamicMapIcon(1872.255371, 2071.793701, 11.062500, 10, 0);
	CreateDynamicMapIcon(693.691894, 1966.980712, 5.539100, 49, 0);
	CreateDynamicMapIcon(2826.223632, 2407.423339, 11.062500, 29, 0);
	CreateDynamicMapIcon(2169.413574, 2795.699218, 10.820300, 10, 0);
	CreateDynamicMapIcon(-2489.5676, 2361.8823, 10.2709, 49, 0);
	CreateDynamicMapIcon(-1816.5311, 618.6709, 35.1719, 29, 0);
	CreateDynamicMapIcon(-1911.7004, 828.8093, 35.1719, 10, 0);
	CreateDynamicMapIcon(-2336.1675, -168.1730, 35.3203, 10, 0);
	CreateDynamicMapIcon(-2671.7808, 257.9283, 4.6328, 29, 0);
	CreateDynamicMapIcon(2102.0913, -1808.8442, 38.0027, 29, 0);
	CreateDynamicMapIcon(2397.4641, -1903.6409, 38.0027, 29, 0);
	CreateDynamicMapIcon(800.9893, -1619.9106, 38.0027, 10, 0);
	CreateDynamicMapIcon(932.5351, -1381.1470, 32.0997, 29, 0);
	CreateDynamicMapIcon(183.6340, 1175.7919, 22.6676, 29, 0);
	CreateDynamicMapIcon(2420.4573, -1508.2711, 24.0000, 14, 0);
	CreateDynamicMapIcon(1204.3881, -915.2735, 66.4264, 10, 0);
	CreateDynamicMapIcon(-2358.0632, 1006.7062, 50.8984, 10, 0);
	CreateDynamicMapIcon(2391.6345, 2041.7228, 40.0850, 14, 0);
	CreateDynamicMapIcon(1163.3766, 2079.7026, 40.0850, 10, 0);
	printf("- Иконки загружены");

	return 1;
}


stock Load3DTexts()
{
	misc_labels[0] = Create3DText(
		"{FF9100}Автосалон 'GROTTI'\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		562.4449,
		-1291.9125,
		17.2482 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[1] = Create3DText(
		"{FF9100}Автосалон 'WANG CARS'\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно'",
		0x008080FF,
		-1952.2794,
		297.8026,
		35.4688 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[2] = Create3DText(
		"{FF9100}Автосалон 'Otto's Autos'\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		-1656.6951,
		1210.4526,
		7.2500 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[3] = Create3DText(
		"{8ACF30}Место для тренироков\nпо стилю: {FFFFFF}Бокс",
		CYELLOW,
		768.2248,
		-3.3440,
		1000.7206,
		10.0,
		0,
		true
	);
	misc_labels[4] = Create3DText(
		"{8ACF30}Место для тренироков\nпо стилю: {FFFFFF}Конг Фу",
		CYELLOW,
		769.8961,
		14.3448,
		1000.6979,
		10.0,
		0,
		true
	);
	misc_labels[5] = Create3DText(
		"{8ACF30}Место для тренироков\nпо стилю: {FFFFFF}Кик Бокс",
		CYELLOW,
		761.5714,
		11.4354,
		1001.1639,
		10.0,
		0,
		true
	);
	misc_labels[6] = Create3DText(
		"{FF9100}Оружейный магазин\nЛас Вентурас\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		2159.5449,
		943.2165,
		10.8203 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[7] = Create3DText(
		"{FF9100}Оружейный магазин\nЛос Сантос\n{3CF536}Часы работы:\n{CAF00C}С 9:00 до 23:00",
		0x008080FF,
		1368.9360,
		-1279.7216,
		13.5469 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[8] = Create3DText(
		"{FF9100}Оружейный магазин\nСан Фиерро\n{3CF536}Часы работы:\n{CAF00C}С 8:00 до 23:00",
		0x008080FF,
		-2625.8296,
		208.2379,
		4.8125 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[11] = Create3DText(
		"Полиция \nЛос Сантос",
		0x39CDF2AA,
		1555.1332,
		-1675.7180,
		16.1953 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[12] = Create3DText("МЭРИЯ", 0x39CDF2AA, 1481.1272, -1771.6830, 18.7958 + 0.8, 10.0, 0, true);
	misc_labels[13] = Create3DText("________", 0x39CDF2AA, 1481.1272, -1771.6830, 18.7958 + 0.8, 10.0, 0, true);
	misc_labels[15] = Create3DText(
		"{FF9100}АВТОШКОЛА\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		-2026.5902,
		-101.8477,
		35.1641 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[16] = Create3DText(
		"{FF9100}Магазин одежды:\nVICTIM\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		461.7025,
		-1500.7941,
		31.0454 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[17] = Create3DText(
		"{FF9100}Магазин одежды:\nBINCO\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		2244.4001,
		-1665.5652,
		15.4766 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[18] = Create3DText(
		"ГОСУДАРСТВЕННЫЙ\nБАНК LS\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x39CDF2AA,
		1411.5004,
		-1699.6112,
		13.5395 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[19] = Create3DText(
		"ГОСУДАРСТВЕННЫЙ\nБАНК SF\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x39CDF2AA,
		-2172.0627,
		252.1688,
		35.3385 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[20] = Create3DText(
		"{38F5DF}Регистрация\n{FFFFFF}на гонки",
		0x39CDF2AA,
		1956.7323,
		-2183.6260,
		13.5469 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[21] = Create3DText(
		"{38F5DF}Регистрация\n{FFFFFF}на пеинтбол",
		0x39CDF2AA,
		523.9570,
		-1812.8896,
		6.5781 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[23] = Create3DText(
		"{FFFFFF}< Автосдача на\nводительские права >",
		0x008080FF,
		-2026.6854,
		-114.3436,
		1035.1719 + 0.8,
		10.0,
		1,
		true
	);
	misc_labels[24] = Create3DText(
		"{3BDB46}=== {D6FC14}[ {3BDB46}ТРУДОУСТРОЙСТВО {D6FC14}] {3BDB46}===",
		CYELLOW,
		361.8299,
		173.7298,
		1008.3828 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[25] = Create3DText(
		"{8ACF30}Купить наркотики\n{FFFFFF}/buydrugs [кол-во]",
		CYELLOW,
		330.6324,
		1122.9980,
		1083.8828 + 0.4,
		10.0,
		0,
		true
	);
	misc_labels[27] = Create3DText(
		"{07E375}Место разгрузки материалов\nна склад Русской мафии",
		0x008080FF,
		966.9163,
		1683.7914,
		8.8516,
		20.0,
		0,
		true
	);
	misc_labels[28] = Create3DText(
		"{07E375}Место разгрузки материалов\nна склад Якудза",
		0x008080FF,
		685.7549,
		-1291.4976,
		13.5860,
		20.0,
		0,
		true
	);
	misc_labels[29] = Create3DText(
		"{07E375}Место разгрузки материалов\nна склад LCN",
		0x008080FF,
		1127.7521,
		-2053.7283,
		69.0078,
		20.0,
		0,
		true
	);
	misc_labels[22] = Create3DText(
		"{F58B11}Нажмите: Сигнал 'H'\n{FFFFFF}Чтобы поднять шлагбаум",
		0x008080FF,
		342.5271,
		1795.8821,
		18.274,
		6.0,
		0,
		false
	);
	misc_labels[30] = Create3DText(
		"{F58B11}Нажмите: Сигнал 'H'\n{FFFFFF}Чтобы поднять шлагбаум",
		0x008080FF,
		-2074.7024,
		-87.9924,
		35.1641,
		6.0,
		0,
		false
	);
	misc_labels[31] = Create3DText(
		"{F58B11}Нажмите: Сигнал 'H'\n{FFFFFF}Чтобы поднять шлагбаум",
		0x008080FF,
		2198.9863,
		-2247.4531,
		13.5469,
		6.0,
		0,
		false
	);
	misc_labels[32] = Create3DText(
		"{F58B11}Нажмите: Сигнал 'H'\n{FFFFFF}Чтобы поднять шлагбаум\n{98A399}(Представители закона)",
		0x008080FF,
		1544.0903,
		-1630.8495,
		13.3828,
		6.0,
		0,
		false
	);
	misc_labels[33] = Create3DText(
		"Склад Ballas Gang\n{D2F25E}нажмите: 'F'",
		CPURPLE,
		-71.5424,
		1366.1405,
		1080.2185,
		7.0,
		0,
		false
	);
	misc_labels[34] = Create3DText(
		"Склад Vagos Gang\n{D2F25E}нажмите: 'F'",
		CYELLOW,
		300.4796,
		305.7785,
		1003.5391,
		7.0,
		0,
		false
	);
	misc_labels[35] = Create3DText(
		"Склад Grove Gang\n{D2F25E}нажмите: 'F'",
		CLIGHTGREEN,
		2492.0986,
		-1710.9407,
		1014.7422,
		7.0,
		1,
		false
	);
	misc_labels[36] = Create3DText(
		"Склад Aztecas Gang\n{D2F25E}нажмите: 'F'",
		CBLUEE,
		-45.9193,
		1401.2159,
		1084.4370,
		7.0,
		0,
		false
	);
	misc_labels[37] = Create3DText(
		"Склад Rifa Gang\n{D2F25E}нажмите: 'F'",
		CBLUEE,
		2818.5454,
		-1173.1067,
		1025.5703,
		7.0,
		0,
		false
	);
	misc_labels[38] = Create3DText(
		"{FF9100}Меню студии\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		1004.0712,
		1002.5718,
		2000.7999,
		5.0,
		1,
		false
	);
	misc_labels[39] = Create3DText(
		"{8ACF30}Управление мэрией\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		362.5350,
		171.4528,
		1025.7891,
		5.0,
		0,
		false
	);
	misc_labels[40] = Create3DText(
		"{8ACF30}Банковские услуги\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		2308.8201,
		-13.2660,
		26.7422,
		5.0,
		3,
		false
	);
	misc_labels[41] = Create3DText(
		"{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		295.8657,
		-38.5147,
		1001.5156,
		20.0,
		0,
		false
	);
	misc_labels[42] = Create3DText(
		"{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		308.2420,
		-141.4641,
		999.6016,
		20.0,
		0,
		false
	);
	misc_labels[43] = Create3DText(
		"{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		295.2202,
		-80.8106,
		1001.5156,
		20.0,
		0,
		false
	);
	misc_labels[44] = Create3DText(
		"{8ACF30}Пополнение банка бизнеса\nдля оплаты элекричества\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		2308.8757,
		-2.2228,
		26.7422,
		5.0,
		3,
		false
	);
	misc_labels[45] = Create3DText(
		"{8ACF30}Забрать деньги за дом\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		2309.1899,
		-8.5410,
		26.7422,
		5.0,
		3,
		false
	);
	misc_labels[46] = Create3DText(
		"{8ACF30}Введите: {FFFFFF}\"/EXIT\"",
		CYELLOW,
		390.1618,
		173.8988,
		1008.3828 + 0.8,
		9.0,
		0,
		true
	);
	misc_labels[47] = Create3DText(
		"{8ACF30}Введите: {FFFFFF}\"/EXIT\"",
		CYELLOW,
		368.4153,
		194.0033,
		1008.3828 + 0.8,
		9.0,
		0,
		true
	);
	misc_labels[50] = Create3DText(
		"{FF9100}Магазин аксессуаров\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		2070.6267,
		-1793.8732,
		13.5469 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[10] = Create3DText(
		"{FF9100}Магазин игрушек\n{3CF536}Часы работы:\n{CAF00C}Круглосуточно",
		0x008080FF,
		1094.9073,
		-1270.7286,
		13.5469 + 0.8,
		6.0,
		0,
		true
	);
	misc_labels[52] = Create3DText(
		"Притон\n{FF730F}Крышует:",
		0x39CDF2AA,
		2166.0068,
		-1671.3362,
		15.0734 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[55] = Create3DText(
		"{3CF536}Часы работы:\n{FFFFFF}Круглосуточно",
		0x008080FF,
		-2270.6479,
		-155.9485,
		35.3203 + 0.8,
		10.0,
		0,
		true
	);
	misc_labels[56] = Create3DText(
		"{FF9100}Взять оружие со склада мафии\n{FFFFFF}Введите: '/getgun'",
		0xFF8040AA,
		1257.1469,
		-792.7399,
		1084.2344,
		6.0,
		0,
		true
	);
	misc_labels[57] = Create3DText(
		"{FF9100}Взять оружие со склада мафии\n{FFFFFF}Введите: '/getgun'",
		0xFF8040AA,
		1257.1469,
		-792.7399,
		1084.2344,
		6.0,
		1,
		true
	);
	misc_labels[58] = Create3DText(
		"{FF9100}Взять оружие со склада мафии\n{FFFFFF}Введите: '/getgun'",
		0xFF8040AA,
		968.8635,
		-46.3682,
		1001.1172,
		6.0,
		0,
		true
	);
	misc_labels[48] = Create3DText(
		"Киоск для покупки\n{FFFFFF}Хот-Догов",
		0x00FF40AA,
		1731.17,
		-1613.27,
		13.67,
		4.0,
		0,
		true
	);
	misc_labels[49] = Create3DText(
		"Киоск для покупки\n{FFFFFF}Хот-Догов",
		0x00FF40AA,
		1713.11,
		-1613.27,
		13.67,
		4.0,
		0,
		true
	);
	misc_labels[59] = Create3DText(
		"Киоск для покупки\n{FFFFFF}Хот-Догов",
		0x00FF40AA,
		1470.9900,
		-1674.8824,
		14.0469,
		4.0,
		0,
		true
	);
	misc_labels[60] = Create3DText(
		"Киоск для покупки\n{FFFFFF}Хот-Догов",
		0x00FF40AA,
		1477.1445,
		-1674.9852,
		14.0469,
		4.0,
		0,
		true
	);
	misc_labels[61] = Create3DText(
		"Киоск для покупки\n{FFFFFF}Хот-Догов",
		0x00FF40AA,
		2182.2515,
		-2268.8777,
		14.0469,
		4.0,
		0,
		true
	);
	misc_labels[62] = Create3DText(
		"{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",
		CYELLOW,
		-2236.9150,
		130.1768,
		1035.4141,
		20.0,
		0,
		false
	);

	new label_text[100];

	format(label_text, sizeof label_text, "{5AF25F}Продуктов на складе:{EBF25A}\n%i кг.", raw_materials[1]);


	misc_labels[63] = Create3DText(label_text, 0x00D900C8, 2173.5688, -2256.4946, 13.3049, 4.0, 0, true);


	format(label_text, sizeof label_text, "{5AF25F}Металлолома на складе:{EBF25A}\n%i кг.", raw_materials[0]);


	misc_labels[64] = Create3DText(label_text, 0x00D900C8, -1867.5873, -1619.0695, 21.8362, 10.0, 0, true);
	misc_labels[54] = Create3DText("Бой не проводится", CWHITE, 2316.7400, -1644.3267, -96.0261 + 0.8, 10.0, 0, true);
	misc_labels[65] = Create3DText("Боеприпасы", 0x00D900C8, -1293.7319, 502.9119, 11.9376 + 0.8, 10.0, 0, true);
	misc_labels[71] = Create3DText("Боеприпасы", 0x00D900C8, -1341.7183, 491.6123, 11.1953 + 0.8, 10.0, 0, true);
	misc_labels[72] = Create3DText("Боеприпасы", 0x00D900C8, 245.6338, 1859.2839, 14.0840 + 0.8, 10.0, 0, true);
	misc_labels[73] = Create3DText("Боеприпасы", 0x00D900C8, 311.9774, -165.2273, 999.6010 + 0.8, 10.0, 7, true);
	misc_labels[74] = Create3DText("Боеприпасы", 0x00D900C8, 311.9774, -165.2273, 999.6010 + 0.8, 10.0, 5, true);
	misc_labels[76] = Create3DText("Боеприпасы", 0x00D900C8, 311.9774, -165.2273, 999.6010 + 0.8, 10.0, 1, true);
	misc_labels[77] = Create3DText("Боеприпасы", 0x00D900C8, 313.9778, -138.5429, 1004.0625 + 0.8, 10.0, 15, true);
	misc_labels[75] = Create3DText("Боеприпасы", 0x00D900C8, 319.0558, -166.8460, 1000.4624, 10.0, 0, true);
	misc_labels[53] = Create3DText("Боеприпасы", 0x00D900C8, -311.2926, 1303.4932, 53.6643 + 0.8, 10.0, 0, true);
	misc_labels[86] = Create3DText("Боеприпасы", 0x00D900C8, -93.9469, 1364.4576, 10.2734 + 0.8, 10.0, 0, true);
	misc_labels[80] = Create3DText(" ", 0x00D900C8, 822.3992, 2.7049, 1004.1797 + 0.8, 7.0, 0, true);
	misc_labels[78] = Create3DText(" ", 0x00D900C8, 313.9781, -139.3102, 1004.0625 + 0.8, 7.0, 1, true);
	misc_labels[79] = Create3DText(" ", 0x00D900C8, 2578.0078, 2825.7300, 24.7405, 50.0, 0, false);
	misc_labels[81] = Create3DText(" ", 0x00D900C8, -1082.2876, 1059.7310, 1380.9790, 150.0, 0, false);
	misc_labels[82] = Create3DText(
		"Столик: {FFFFFF}#1\n{D6FF33}Ставка: Не установлена\n{FA1616}Не работает",
		0x00FF40AA,
		1959.1985,
		1011.8245,
		993.5139,
		10.0,
		0,
		false
	);
	misc_labels[83] = Create3DText(
		"Столик: {FFFFFF}#2",
		0x00FF40AA,
		1123.5282,
		-8.6407,
		1002.8655 + 0.3,
		10.0,
		0,
		false
	);
	misc_labels[9] = Create3DText(
		"Столик: {FFFFFF}#3",
		0x00FF40AA,
		1120.3185,
		-8.5406,
		1002.8655 + 0.3,
		10.0,
		0,
		false
	);


	format(label_text, sizeof label_text, "Нажмите: \"ENTER\"");


	atm_labels[0] = Create3DText(
		label_text,
		0x00D900C8,
		1734.78576660,
		-1625.39062500,
		13.19901943 + 1.0,
		4.0,
		0,
		false
	);
	atm_labels[1] = Create3DText(
		label_text,
		0x00D900C8,
		1711.06469727,
		-1888.05468750,
		13.46966457 + 1.0,
		4.0,
		0,
		false
	);
	atm_labels[2] = Create3DText(
		label_text,
		0x00D900C8,
		1919.78381348,
		-1766.21813965,
		13.44901943 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[3] = Create3DText(
		label_text,
		0x00D900C8,
		1367.56359863,
		-1290.13696289,
		13.44901943 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[4] = Create3DText(
		label_text,
		0x00D900C8,
		1142.44287109,
		-1763.92932129,
		13.59816360 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[5] = Create3DText(label_text, 0x00D900C8, 557.32824707, -1294.28137207, 17.24994087 + 1.0, 4.0, 0, true);
	atm_labels[6] = Create3DText(label_text, 0x00D900C8, 847.58093262, -1799.19348145, 13.71945286 + 1.0, 4.0, 0, true);
	atm_labels[7] = Create3DText(label_text, 0x00D900C8, -78.74282837, -1171.64892578, 1.95329499 + 1.0, 4.0, 0, true);
	atm_labels[8] = Create3DText(
		label_text,
		0x00D900C8,
		-1551.53637695,
		-2737.33691406,
		48.64560318 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[9] = Create3DText(label_text, 0x00D900C8, 661.71307373, -576.21777344, 16.25428581 + 1.0, 4.0, 0, true);
	atm_labels[10] = Create3DText(
		label_text,
		0x00D900C8,
		-2035.70605469,
		-102.35491180,
		35.07402039 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[11] = Create3DText(
		label_text,
		0x00D900C8,
		-2033.32604980,
		159.50723267,
		28.94120598 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[12] = Create3DText(label_text, 0x00D900C8, -1676.34570312, 434.01806641, 7.08183193 + 1.0, 4.0, 0, true);
	atm_labels[13] = Create3DText(
		label_text,
		0x00D900C8,
		-2421.45410156,
		958.35540771,
		45.18632126 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[14] = Create3DText(
		label_text,
		0x00D900C8,
		-2621.31445312,
		1415.23510742,
		6.88521862 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[15] = Create3DText(
		label_text,
		0x00D900C8,
		-2452.32275391,
		2252.62988281,
		4.87058449 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[16] = Create3DText(
		label_text,
		0x00D900C8,
		-1282.38098145,
		2715.18652344,
		50.16842651 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[17] = Create3DText(label_text, 0x00D900C8, 91.92106628, 1180.56555176, 18.56620598 + 1.0, 4.0, 0, true);
	atm_labels[18] = Create3DText(
		label_text,
		0x00D900C8,
		-818.55200195,
		1567.63708496,
		27.01933098 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[19] = Create3DText(
		label_text,
		0x00D900C8,
		2174.20336914,
		1402.93469238,
		10.96464443 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[20] = Create3DText(
		label_text,
		0x00D900C8,
		1587.30920410,
		2218.34838867,
		10.96464443 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[21] = Create3DText(
		label_text,
		0x00D900C8,
		2187.36035156,
		2478.89160156,
		11.14433193 + 1.0,
		4.0,
		0,
		true
	);
	atm_labels[22] = Create3DText(
		label_text,
		0x00D900C8,
		2843.30444336,
		1286.17187500,
		11.29276943 + 1.0,
		4.0,
		0,
		true
	);
	factory_prices[1] = 600;
	factory_prices[0] = 700;
	factory_prices[2] = 400;
	factory_prices[3] = 800;
	factory_prices[9] = 300;
	factory_prices[4] = 900;
	factory_prices[5] = 300;
	factory_prices[6] = 400;
	factory_prices[7] = 400;
	factory_prices[10] = 600;
	factory_prices[11] = 700;

	new list_text[100];

	format(list_text, sizeof list_text, "Нефтезавод №2\nЦена груза: %i", factory_prices[1]);


	cargo_labels[0] = Create3DText(list_text, CYELLOW, -1046.8665, -670.7180, 32.3516, 7.0, 0, true);


	format(list_text, sizeof list_text, "Нефтезавод №1\nЦена груза: %i", factory_prices[0]);


	cargo_labels[1] = Create3DText(list_text, CYELLOW, 256.3357, 1414.8756, 10.7075, 7.0, 0, true);


	format(list_text, sizeof list_text, "Склад угля №1\nЦена груза: %i", factory_prices[2]);


	cargo_labels[2] = Create3DText(list_text, CYELLOW, 608.5959, 847.8583, -43.1546, 7.0, 0, true);


	format(list_text, sizeof list_text, "Склад угля №2\nЦена груза: %i", factory_prices[3]);


	cargo_labels[3] = Create3DText(list_text, CYELLOW, -1873.5098, -1720.3622, 21.7500, 7.0, 0, true);


	format(list_text, sizeof list_text, "Лесопилка №1\nЦена груза: %i", factory_prices[4]);


	cargo_labels[4] = Create3DText(list_text, CYELLOW, -449.1434, -65.1681, 59.4134, 7.0, 0, true);


	format(list_text, sizeof list_text, "Лесопилка №2\nЦена груза: %i", factory_prices[5]);


	cargo_labels[5] = Create3DText(list_text, CYELLOW, -1979.3334, -2435.7168, 30.6250, 7.0, 0, true);


	format(
		list_text,
		sizeof list_text,
		"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",
		factory_prices[6],
		factory_prices[7],
		factory_prices[8]
	);


	cargo_labels[6] = Create3DText(list_text, CYELLOW, 2768.8652, -2456.3130, 13.6432, 7.0, 0, true);


	format(
		list_text,
		sizeof list_text,
		"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",
		factory_prices[9],
		factory_prices[10],
		factory_prices[11]
	);


	cargo_labels[7] = Create3DText(list_text, CYELLOW, -1731.2516, 118.7760, 3.5547, 7.0, 0, true);


	printf("- 3D Тексты созданы");


	return 1;
}


stock LoadMenus()
{
	skin_select_menu[0] = CreateMenu("Skin", 1, 10.0, 130.0, 100.0, 80.0);

	AddMenuItem(skin_select_menu[0], 0, "Choose Skin");
	AddMenuItem(skin_select_menu[0], 0, ">> Next");
	AddMenuItem(skin_select_menu[0], 0, "<< Back");
	AddMenuItem(skin_select_menu[0], 0, "OK");
	DisableMenuRow(skin_select_menu[0], 0);


	skin_select_menu[1] = CreateMenu("Skin", 1, 10.0, 130.0, 100.0, 80.0);

	AddMenuItem(skin_select_menu[1], 0, "Choose Skin");
	AddMenuItem(skin_select_menu[1], 0, "<< Back");
	AddMenuItem(skin_select_menu[1], 0, ">> Next");
	AddMenuItem(skin_select_menu[1], 0, "OK");
	DisableMenuRow(skin_select_menu[1], 0);


	car_shop_menu = CreateMenu("BuyCar", 1, 10.0, 130.0, 100.0, 80.0);

	AddMenuItem(car_shop_menu, 0, "Choose Car");
	AddMenuItem(car_shop_menu, 0, ">> Next");
	AddMenuItem(car_shop_menu, 0, "Color One");
	AddMenuItem(car_shop_menu, 0, "Color Two");
	AddMenuItem(car_shop_menu, 0, "Buy");
	AddMenuItem(car_shop_menu, 0, "Exit");
	DisableMenuRow(car_shop_menu, 0);


	wardrobe_menu = CreateMenu("Wardrobe", 1, 25.0, 160.0, 100.0);

	AddMenuItem(wardrobe_menu, 0, "Choose Skin");
	AddMenuItem(wardrobe_menu, 0, "<> Shelf #1");
	AddMenuItem(wardrobe_menu, 0, "<> Shelf #2");
	AddMenuItem(wardrobe_menu, 0, "Wear");
	DisableMenuRow(wardrobe_menu, 0);


	clothes_shop_menu[0] = CreateMenu("Menu", 1, 0.0, 170.0, 130.0);

	AddMenuItem(clothes_shop_menu[0], 0, "Glasses \t100$");
	AddMenuItem(clothes_shop_menu[0], 0, "Hat \t100$");
	AddMenuItem(clothes_shop_menu[0], 0, "Bandana \t500$");
	AddMenuItem(clothes_shop_menu[0], 0, "Police Cap \t200$");
	AddMenuItem(clothes_shop_menu[0], 0, "EXIT");


	clothes_shop_menu[1] = CreateMenu("Glasses", 1, 0.0, 130.0, 130.0);

	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t1");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t2");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t3");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t4");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t5");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t6");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t7");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t8");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t9");
	AddMenuItem(clothes_shop_menu[1], 0, "Glasses \t10");
	AddMenuItem(clothes_shop_menu[1], 0, "<< Back");


	clothes_shop_menu[2] = CreateMenu("Bandana", 1, 0.0, 130.0, 130.0);

	AddMenuItem(clothes_shop_menu[2], 0, "Bandana \t1");
	AddMenuItem(clothes_shop_menu[2], 0, "Bandana \t2");
	AddMenuItem(clothes_shop_menu[2], 0, "Bandana \t3");
	AddMenuItem(clothes_shop_menu[2], 0, "Bandana \t4");
	AddMenuItem(clothes_shop_menu[2], 0, "Bandana \t5");
	AddMenuItem(clothes_shop_menu[2], 0, "<< Back");


	spectate_menu = CreateMenu(" ", 1, 0.0, 130.0, 60.0);

	AddMenuItem(spectate_menu, 0, "Switch");
	AddMenuItem(spectate_menu, 0, "Mute");
	AddMenuItem(spectate_menu, 0, "GmTest");
	AddMenuItem(spectate_menu, 0, "Stats");
	AddMenuItem(spectate_menu, 0, "Slap");
	AddMenuItem(spectate_menu, 0, "GetIP");
	AddMenuItem(spectate_menu, 0, "GetGun");
	AddMenuItem(spectate_menu, 0, "Kick");
	AddMenuItem(spectate_menu, 0, "Warn");
	AddMenuItem(spectate_menu, 0, "OFF");


	buy_clothes_menu = CreateMenu("BuySkin", 1, 10.0, 130.0, 100.0, 80.0);

	AddMenuItem(buy_clothes_menu, 0, "Choose Skin");
	AddMenuItem(buy_clothes_menu, 0, ">> Next");
	AddMenuItem(buy_clothes_menu, 0, "Buy");
	AddMenuItem(buy_clothes_menu, 0, "Exit");
	DisableMenuRow(buy_clothes_menu, 0);
	printf("- Меню создано");


	return 1;
}


stock LoadTextDraws()
{
	logo_text_draw = TextDrawCreate(510.000000, 2.000000, "ROLE PLAY");

	TextDrawFont(logo_text_draw, TEXT_DRAW_FONT:1);
	TextDrawColour(logo_text_draw, CBLUE);
	TextDrawLetterSize(logo_text_draw, 0.440000, 2.199999);
	TextDrawSetOutline(logo_text_draw, 1);

	return 0;
}


stock Update3DTexts()
{
	label_update_tick++;

	if(label_update_tick < 10)
		return 1;


	new
		string[150],
		text[30];

	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[0]);
	UpdateLabelCached(misc_labels[65], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 80000", materials_storage[13]);
	UpdateLabelCached(misc_labels[72], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[0]);
	UpdateLabelCached(misc_labels[71], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[4]);
	UpdateLabelCached(misc_labels[73], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[1]);
	UpdateLabelCached(misc_labels[74], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[2]);
	UpdateLabelCached(misc_labels[76], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[3]);
	UpdateLabelCached(misc_labels[77], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 80000", materials_storage[13]);
	UpdateLabelCached(misc_labels[75], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Общее количество\nдобытого сырья:{D3F222}\n%i кг.", raw_materials[0]);
	UpdateLabelCached(misc_labels[64], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Продуктов на складе:{D3F222}\n%i кг.", raw_materials[1]);
	UpdateLabelCached(misc_labels[63], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[14]);
	UpdateLabelCached(misc_labels[53], 0x008080FF, string);
	format(string, sizeof string, "{F56E14}Материалов на складе:{D3F222}\n%i из 50000", materials_storage[14]);
	UpdateLabelCached(misc_labels[86], 0x008080FF, string);


	switch(gang_zone_info[33][gd_owner])
	{
		case 12:
			text = "{FF0DEB}The Ballas Gang";

		case 13:
			text = "{CCFF00}The Vagos Gang";

		case 15:
			text = "{32FA0A}Grove St.";

		case 17:
			text = "{27F2D0}The Aztecas Gang";

		case 18:
			text = "{4775F5}The Rifa Gang";
	}


	format(
		string,
		sizeof string,
		"{F58B11}В банке мафии: {FFFFFF}$%i\n{F58B11}Материалов на складе: {FFFFFF}%i ш.\n{FFFFFF}Взять оружие: {27E82B}/getgun",
		mafia_bank[2],
		materials_storage[6]
	);
	UpdateLabelCached(misc_labels[57], 0x008080FF, string);
	format(
		string,
		sizeof string,
		"{F58B11}В банке мафии: {FFFFFF}$%i\n{F58B11}Материалов на складе: {FFFFFF}%i ш.\n{FFFFFF}Взять оружие: {27E82B}/getgun",
		mafia_bank[1],
		materials_storage[5]
	);
	UpdateLabelCached(misc_labels[56], 0x008080FF, string);
	format(
		string,
		sizeof string,
		"{F58B11}В банке мафии: {FFFFFF}$%i\n{F58B11}Материалов на складе: {FFFFFF}%i ш.\n{FFFFFF}Взять оружие: {27E82B}/getgun",
		mafia_bank[0],
		materials_storage[7]
	);
	UpdateLabelCached(misc_labels[58], 0x008080FF, string);
	format(string, sizeof string, "Притон\n{FF730F}Крышует: %s", text);
	UpdateLabelCached(misc_labels[52], 0x008080FF, string);
	format(
		string,
		sizeof string,
		"{F0A51A}Цена за грамм: $%i\n{DEF01A}Чтобы купить наркотики\n{FFFFFF}Введите: /buydrugs [кол-во]",
		drugs_price
	);
	UpdateLabelCached(misc_labels[25], 0x008080FF, string);
	format(
		string,
		sizeof string,
		"{F516B2}Склад\nBallas Gang\n{FFFFFF}В банке банды: {F58B11}$%i\n{FFFFFF}На складе: {F58B11}%i м.\n{CAFA0A}нажмите: 'F'",
		faction_bank[3],
		materials_storage[9]
	);
	UpdateLabelCached(misc_labels[33], 0xFF8000AA, string);
	format(
		string,
		sizeof string,
		"{CCFF00}Склад\nVagos Gang\n{FFFFFF}В банке банды: {F58B11}$%i\n{FFFFFF}На складе: {F58B11}%i м.\n{CAFA0A}нажмите: 'F'",
		faction_bank[4],
		materials_storage[11]
	);
	UpdateLabelCached(misc_labels[34], 0xFF8000AA, string);
	format(
		string,
		sizeof string,
		"{17FF17}Склад\nGrove St.\n{FFFFFF}В банке банды: {F58B11}$%i\n{FFFFFF}На складе: {F58B11}%i м.\n{CAFA0A}нажмите: 'F'",
		faction_bank[5],
		materials_storage[10]
	);
	UpdateLabelCached(misc_labels[35], 0xFF8000AA, string);
	format(
		string,
		sizeof string,
		"{17F0FF}Склад\nAztec Gang.\n{FFFFFF}В банке банды: {F58B11}$%i\n{FFFFFF}На складе: {F58B11}%i м.\n{CAFA0A}нажмите: 'F'",
		faction_bank[6],
		materials_storage[12]
	);
	UpdateLabelCached(misc_labels[36], 0xFF8000AA, string);
	format(
		string,
		sizeof string,
		"{385DF2}Склад\nRifa Gang.\n{FFFFFF}В банке банды: {F58B11}$%i\n{FFFFFF}На складе: {F58B11}%i м.\n{CAFA0A}нажмите: 'F'",
		faction_bank[7],
		materials_storage[8]
	);
	UpdateLabelCached(misc_labels[37], 0xFF8000AA, string);


	for(new h = 0; h < sizeof atm_labels; h++)
		UpdateLabelCached(atm_labels[h], CYELLOW, "{1BA5E0}БАНКОМАТ{FFFF1C}\nВВЕДИТЕ: \"/ATM\"");


	if(label_update_tick >= 20)
		label_update_tick = 0;


	if(label_update_tick < 10)
	{
		for(new h = 0; h < sizeof atm_labels; h++)
			UpdateLabelCached(atm_labels[h], 0x39CDF2AA, "{1BA5E0}БАНКОМАТ{2EF22E}\nНАЖМИТЕ: \"ENTER\"");
	}


	return 1;
}
