#if defined _srl_property_business_included
	#endinput
#endif
#define _srl_property_business_included

#include <YSI_Coding\y_hooks>



hook OnPlayerDisconnect(playerid, reason)
{
	new property = player_info[playerid][pd_business];

	if(property != NO_BUSINESS)
	{
		if(property < 100)
			business_info[property][bd_owner_online] = 0;


		if(property >= 100)
			fuel_station_info[property - 100][fsd_owner_online] = 0;
	}

	return 1;
}



stock ProcessBusinessBills()
{
	for(new h = 0; h < sizeof business_info; h++)
	{
		if(business_info[h][bd_owned] != 1)
			continue;


		if(business_info[h][bd_owner_online] != 0)
			continue;


		business_info[h][bd_balance] += business_info[h][bd_income];
		business_info[h][bd_income] = 0;
		business_info[h][bd_clients] = 0;

		new donate_balance = business_info[h][bd_balance] * 20 / 100;

		if(business_info[h][bd_mafia] != 0)
		{
			if(business_info[h][bd_balance] >= donate_balance)
			{
				switch(business_info[h][bd_mafia])
				{
					case 6:
						mafia_bank[1] += donate_balance;

					case 14:
						mafia_bank[2] += donate_balance;

					case 5:
						mafia_bank[0] += donate_balance;
				}


				business_info[h][bd_balance] -= donate_balance;
			}
		}


		new electricity_bill = business_info[h][bd_price] / 1000;

		if(business_info[h][bd_electricity] >= electricity_bill)
			business_info[h][bd_electricity] -= electricity_bill;
		else
			business_info[h][bd_locked] = 1;


		if(business_info[h][bd_products] <= 0)
			business_info[h][bd_locked] = 1;


		if(business_info[h][bd_locked] == 1)
			business_info[h][bd_closed_hours] += 1;


		if(business_info[h][bd_closed_hours] >= 15)
		{
			if(Account_Exists(business_info[h][bd_owner]))
			{
				new account = Account_Open(business_info[h][bd_owner]);

				Account_SetInt(account, "business", NO_BUSINESS);
				Account_SetInt(account, "login_notice", 2);
				Account_Close(account);
			}


			ResetBusiness(h);
		}
	}


	for(new fuel_station = 0; fuel_station < sizeof fuel_station_info; fuel_station++)
	{
		if(fuel_station_info[fuel_station][fsd_owned] != 1)
			continue;


		if(fuel_station_info[fuel_station][fsd_owner_online] != 0)
			continue;


		fuel_station_info[fuel_station][fsd_balance] += fuel_station_info[fuel_station][fsd_income];
		fuel_station_info[fuel_station][fsd_income] = 0;

		new electricity_bill = fuel_station_info[fuel_station][fsd_price] / 1000;

		if(fuel_station_info[fuel_station][fsd_electricity] >= electricity_bill)
			fuel_station_info[fuel_station][fsd_electricity] -= electricity_bill;
		else
			fuel_station_info[fuel_station][fsd_locked] = 1;


		if(fuel_station_info[fuel_station][fsd_stock] <= 0)
			fuel_station_info[fuel_station][fsd_locked] = 1;


		if(fuel_station_info[fuel_station][fsd_locked] == 1)
			fuel_station_info[fuel_station][fsd_closed_hours] += 1;


		if(fuel_station_info[fuel_station][fsd_closed_hours] >= 15)
		{
			if(Account_Exists(fuel_station_info[fuel_station][fsd_owner]))
			{
				new account = Account_Open(fuel_station_info[fuel_station][fsd_owner]);

				Account_SetInt(account, "business", NO_BUSINESS);
				Account_SetInt(account, "login_notice", 2);
				Account_Close(account);
			}


			ResetFuelStation(fuel_station);
		}
	}


	return 1;
}


stock LoadBusinesses()
{
	new
		rows,
		tmp[256],
		Cache:cached_rows = mysql_query(sql_handle, "SELECT * FROM `businesses` ORDER BY `idx`");

	cache_get_row_count(rows);

	for(new index = 0; index < rows && index < sizeof business_info; index++)
	{
		cache_get_value_name_int(index, "owned", business_info[index][bd_owned]);
		cache_get_value_name(index, "owner", tmp, sizeof tmp);
		strmid(business_info[index][bd_owner], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof tmp);
		strmid(business_info[index][bd_name], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "extortion", tmp, sizeof tmp);
		strmid(business_info[index][bd_extortion], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", business_info[index][bd_entrance_x]);
		cache_get_value_name_float(index, "entrance_y", business_info[index][bd_entrance_y]);
		cache_get_value_name_float(index, "entrance_z", business_info[index][bd_entrance_z]);
		cache_get_value_name_float(index, "exit_x", business_info[index][bd_exit_x]);
		cache_get_value_name_float(index, "exit_y", business_info[index][bd_exit_y]);
		cache_get_value_name_float(index, "exit_z", business_info[index][bd_exit_z]);
		cache_get_value_name_int(index, "price", business_info[index][bd_price]);
		cache_get_value_name_int(index, "entrance_cost", business_info[index][bd_entrance_cost]);
		cache_get_value_name_int(index, "balance", business_info[index][bd_balance]);
		cache_get_value_name_int(index, "locked", business_info[index][bd_locked]);
		cache_get_value_name_int(index, "interior", business_info[index][bd_interior]);
		cache_get_value_name_int(index, "products", business_info[index][bd_products]);
		cache_get_value_name_int(index, "clients", business_info[index][bd_clients]);
		cache_get_value_name_int(index, "product_price", business_info[index][bd_product_price]);
		cache_get_value_name_int(index, "income", business_info[index][bd_income]);
		cache_get_value_name_int(index, "goods_price", business_info[index][bd_goods_price]);
		cache_get_value_name_float(index, "bar_x", business_info[index][bd_bar_x]);
		cache_get_value_name_float(index, "bar_y", business_info[index][bd_bar_y]);
		cache_get_value_name_float(index, "bar_z", business_info[index][bd_bar_z]);
		cache_get_value_name_int(index, "mafia", business_info[index][bd_mafia]);
		cache_get_value_name_int(index, "world", business_info[index][bd_world]);
		cache_get_value_name_int(index, "closed_hours", business_info[index][bd_closed_hours]);
		cache_get_value_name_int(index, "electricity", business_info[index][bd_electricity]);
		cache_get_value_name_int(index, "license", business_info[index][bd_license]);
		cache_get_value_name_int(index, "order_cost", business_info[index][bd_order_cost]);
		cache_get_value_name_int(index, "order_paid", business_info[index][bd_order_paid]);
		cache_get_value_name_float(index, "angle", business_info[index][bd_angle]);
		cache_get_value_name_int(index, "owner_online", business_info[index][bd_owner_online]);
	}


	cache_delete(cached_rows);
	printf("- businesses loaded: %i", rows);

	new string2[200];

	for(new h = 0; h < sizeof business_info; h++)
	{
		business_info[h][bd_owner_online] = 0;

		if(business_info[h][bd_products] > 20000)
			business_info[h][bd_products] = 20000;


		Create3DText(
			"{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",
			CYELLOW,
			business_info[h][bd_bar_x],
			business_info[h][bd_bar_y],
			business_info[h][bd_bar_z],
			10.0,
			business_info[h][bd_world],
			true
		);

		if(business_info[h][bd_owned] == 0)
		{
			switch(h)
			{
				case 0, 1, 2, 3, 4, 5, 34, 35, 28, 36:
				{
					CreateDynamicPickup(
						19132,
						23,
						business_info[h][bd_entrance_x],
						business_info[h][bd_entrance_y],
						business_info[h][bd_entrance_z]
					);
				}

				default:
				{
					CreateDynamicPickup(
						1318,
						23,
						business_info[h][bd_entrance_x],
						business_info[h][bd_entrance_y],
						business_info[h][bd_entrance_z]
					);
				}
			}


			switch(h)
			{
				case 0, 36, 28, 1, 2, 3, 4, 5, 6, 23:
					business_info[h][bd_price] = 500000;

				case 7, 8, 9, 10, 11, 16, 17, 18, 19, 20, 21, 22, 24, 25, 26, 27, 29, 30, 31, 32, 33:
					business_info[h][bd_price] = 200000;

				default:
					business_info[h][bd_price] = 300000;
			}


			format(
				string2,
				sizeof string2,
				"{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",
				business_info[h][bd_name],
				business_info[h][bd_price]
			);


			business_info[h][bd_label] = Create3DText(
				string2,
				CYELLOW,
				business_info[h][bd_entrance_x],
				business_info[h][bd_entrance_y],
				business_info[h][bd_entrance_z] + 1.2,
				10.0,
				0,
				true
			);
			business_info[h][bd_locked] = 1;
			business_info[h][bd_entrance_cost] = 100;
			business_info[h][bd_balance] = 0;
			business_info[h][bd_products] = 0;
			business_info[h][bd_income] = 0;
			business_info[h][bd_goods_price] = 100;
			business_info[h][bd_under_attack] = 0;
			business_info[h][bd_electricity] = 100;
			business_info[h][bd_license] = 0;
			business_info[h][bd_order_cost] = 0;
			business_info[h][bd_order_paid] = 0;
			business_info[h][bd_mafia] = 0;
		}

		else if(business_info[h][bd_owned] == 1)
		{
			switch(h)
			{
				case 0, 1, 2, 3, 4, 5, 34, 35:
				{
					CreateDynamicPickup(
						19132,
						23,
						business_info[h][bd_entrance_x],
						business_info[h][bd_entrance_y],
						business_info[h][bd_entrance_z]
					);
				}

				default:
				{
					CreateDynamicPickup(
						1318,
						23,
						business_info[h][bd_entrance_x],
						business_info[h][bd_entrance_y],
						business_info[h][bd_entrance_z]
					);
				}
			}


			switch(h)
			{
				case 0, 1, 2, 3, 4, 5, 34, 35, 28:
				{
					format(
						string2,
						sizeof string2,
						"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i",
						business_info[h][bd_name],
						business_info[h][bd_owner],
						business_info[h][bd_entrance_cost]
					);
				}

				default:
				{
					format(
						string2,
						sizeof string2,
						"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный",
						business_info[h][bd_name],
						business_info[h][bd_owner]
					);
				}
			}


			business_info[h][bd_label] = Create3DText(
				string2,
				0x008080FF,
				business_info[h][bd_entrance_x],
				business_info[h][bd_entrance_y],
				business_info[h][bd_entrance_z] + 1.2,
				10.0,
				0,
				true
			);
		}
	}


	return 1;
}


stock LoadFuelStations()
{
	new
		rows,
		tmp[256],
		Cache:cached_rows = mysql_query(sql_handle, "SELECT * FROM `fillings` ORDER BY `idx`");

	cache_get_row_count(rows);

	for(new index = 0; index < rows && index < sizeof fuel_station_info; index++)
	{
		cache_get_value_name_int(index, "owned", fuel_station_info[index][fsd_owned]);
		cache_get_value_name(index, "owner", tmp, sizeof tmp);
		strmid(fuel_station_info[index][fsd_owner], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof tmp);
		strmid(fuel_station_info[index][fsd_name], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", fuel_station_info[index][fsd_entrance_x]);
		cache_get_value_name_float(index, "entrance_y", fuel_station_info[index][fsd_entrance_y]);
		cache_get_value_name_float(index, "entrance_z", fuel_station_info[index][fsd_entrance_z]);
		cache_get_value_name_int(index, "level_needed", fuel_station_info[index][fsd_level_needed]);
		cache_get_value_name_int(index, "price", fuel_station_info[index][fsd_price]);
		cache_get_value_name_int(index, "entrance_cost", fuel_station_info[index][fsd_entrance_cost]);
		cache_get_value_name_int(index, "balance", fuel_station_info[index][fsd_balance]);
		cache_get_value_name_int(index, "locked", fuel_station_info[index][fsd_locked]);
		cache_get_value_name_int(index, "map_icon", fuel_station_info[index][fsd_map_icon]);
		cache_get_value_name_int(index, "stock", fuel_station_info[index][fsd_stock]);
		cache_get_value_name_int(index, "liter_price", fuel_station_info[index][fsd_liter_price]);
		cache_get_value_name_int(index, "income", fuel_station_info[index][fsd_income]);
		cache_get_value_name_int(index, "mafia", fuel_station_info[index][fsd_mafia]);
		cache_get_value_name_int(index, "closed_hours", fuel_station_info[index][fsd_closed_hours]);
		cache_get_value_name_int(index, "electricity", fuel_station_info[index][fsd_electricity]);
		cache_get_value_name_int(index, "order_cost", fuel_station_info[index][fsd_order_cost]);
		cache_get_value_name_int(index, "order_paid", fuel_station_info[index][fsd_order_paid]);
		cache_get_value_name_int(index, "license", fuel_station_info[index][fsd_license]);
		cache_get_value_name_int(index, "owner_online", fuel_station_info[index][fsd_owner_online]);
	}


	cache_delete(cached_rows);
	printf("- fillings loaded: %i", rows);

	new string2[200];

	for(new h = 0; h < sizeof fuel_station_info; h++)
	{
		if(fuel_station_info[h][fsd_stock] > 20000)
			fuel_station_info[h][fsd_stock] = 20000;


		fuel_station_info[h][fsd_owner_online] = 0;
		fuel_station_info[h][fsd_map_icon] = CreateDynamicMapIcon(
			fuel_station_info[h][fsd_entrance_x],
			fuel_station_info[h][fsd_entrance_y],
			fuel_station_info[h][fsd_entrance_z],
			56,
			0
		);

		if(fuel_station_info[h][fsd_owned] == 0)
		{
			fuel_station_info[h][fsd_price] = 200000;
			fuel_station_info[h][fsd_locked] = 1;
			fuel_station_info[h][fsd_balance] = 0;
			fuel_station_info[h][fsd_income] = 0;
			fuel_station_info[h][fsd_stock] = 0;
			fuel_station_info[h][fsd_license] = 0;
			fuel_station_info[h][fsd_electricity] = 100;
			fuel_station_info[h][fsd_liter_price] = 100;

			format(
				string2,
				sizeof string2,
				"{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",
				fuel_station_info[h][fsd_name],
				fuel_station_info[h][fsd_price]
			);


			fuel_station_info[h][fsd_label] = Create3DText(
				string2,
				CYELLOW,
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				10.0,
				0,
				true
			);
		}

		else if(fuel_station_info[h][fsd_owned] == 1)
		{
			format(
				string2,
				sizeof string2,
				"{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i",
				fuel_station_info[h][fsd_name],
				fuel_station_info[h][fsd_owner],
				fuel_station_info[h][fsd_liter_price]
			);


			fuel_station_info[h][fsd_label] = Create3DText(
				string2,
				0x008080FF,
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				5.0,
				0,
				true
			);
		}
	}


	return 1;
}


stock ShowFuelStationStats(playerid, targetid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new
		electricity_bill = fuel_station_info[targetid][fsd_price] / 1000,
		menu_text[700],
		text1[20],
		text2[20];

	for(new h = 0; h < sizeof fuel_station_info; h++)
	{
		if(fuel_station_info[targetid][fsd_locked])
			text1 = "Закрыт";
		else
			text1 = "Открыт";


		if(fuel_station_info[targetid][fsd_license])
			text2 = "Есть";
		else
			text2 = "Отсутствует";


		format(
			menu_text,
			sizeof menu_text,
			"{FFFFFF}№ {2BE809}%i\n{FFFFFF}Автозаправка: {2BE809}%s\n\n{FFFFFF}Всего заработано: {2BE809}$%i\t{FFFFFF}В этот час: {2BE809}$%i\n{FFFFFF}Цена за 1л топлива: {2BE809}%i\n\n{FFFFFF}Плата за электричество: {2BE809}$%i\n{FFFFFF}Лицензия: {2BE809}%s\n\n{FFFFFF}Состояние: {2BE809}%s\n{FFFFFF}Баланс банка для оплаты электорэнергии: {2BE809}%i\n{FFFFFF}Топливо: {2BE809}%i / 20000 {FFFFFF}литров\n{FFFFFF}Автозаправка закрыта: {2BE809}%i из 15 {FFFFFF}часов",
			targetid,
			fuel_station_info[targetid][fsd_name],
			fuel_station_info[targetid][fsd_balance],
			fuel_station_info[targetid][fsd_income],
			fuel_station_info[targetid][fsd_liter_price],
			electricity_bill,
			text2,
			text1,
			fuel_station_info[targetid][fsd_electricity],
			fuel_station_info[targetid][fsd_stock],
			fuel_station_info[targetid][fsd_closed_hours]
		);
		Dialog_Message(playerid, "{30C3F0}Статистика автозаправки:", menu_text, BUTTON_HIDE);
	}


	return 1;
}


stock ShowBusinessStats(playerid, targetid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new
		electricity_bill = business_info[targetid][bd_price] / 1000,
		text1[20],
		text2[20],
		text3[20];

	if(business_info[targetid][bd_locked])
		text1 = "Закрыт";
	else
		text1 = "Открыт";


	if(business_info[targetid][bd_license])
		text2 = "Есть";
	else
		text2 = "Отсутствует";


	new menu_text[700];

	for(new h = 0; h < sizeof business_info; h++)
	{
		switch(business_info[targetid][bd_mafia])
		{
			case 6:
				text3 = "Yakuza";

			case 14:
				text3 = "Русская мафия";

			case 5:
				text3 = "LCN";

			default:
				text3 = "Нет";
		}


		format(
			menu_text,
			sizeof menu_text,
			"{FFFFFF}№ {2BE809}%i\n{FFFFFF}Название: {2BE809}%s\n\n{FFFFFF}Всего заработано: {2BE809}$%i\t{FFFFFF}В этот час: {2BE809}$%i\nКлиентов в час: {2BE809}%i\n\n{FFFFFF}Плата за электричество: {2BE809}$%i\n{FFFFFF}Лицензия: {2BE809}%s\n{FFFFFF}Цена товара: {2BE809}%i\n{FFFFFF}Под контролем: {2BE809}%s \n\n{FFFFFF}Состояние: {2BE809}%s\n{FFFFFF}Баланс банка для оплаты электроэнергии: {2BE809}%i\n{FFFFFF}Продукты: {2BE809}%i / 20000\n{FFFFFF}Бизнес закрыт: {2BE809}%i из 15 ч.",
			targetid,
			business_info[targetid][bd_name],
			business_info[targetid][bd_balance],
			business_info[targetid][bd_income],
			business_info[targetid][bd_clients],
			electricity_bill,
			text2,
			business_info[targetid][bd_goods_price],
			text3,
			text1,
			business_info[targetid][bd_electricity],
			business_info[targetid][bd_products],
			business_info[targetid][bd_closed_hours]
		);
		Dialog_Message(playerid, "{30C3F0}Статистика бизнеса", menu_text, BUTTON_HIDE);
	}


	return 1;
}


stock UpdateFuelStations()
{
	new string2[150];

	for(new h = 0; h < sizeof fuel_station_info; h++)
	{
		if(fuel_station_info[h][fsd_owned] == 0)
		{
			DestroyDynamicMapIcon(fuel_station_info[h][fsd_map_icon]);
			Delete3DText(fuel_station_info[h][fsd_label]);


			fuel_station_info[h][fsd_map_icon] = CreateDynamicMapIcon(
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				48,
				0
			);

			format(
				string2,
				sizeof string2,
				"{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",
				fuel_station_info[h][fsd_name],
				fuel_station_info[h][fsd_price]
			);


			fuel_station_info[h][fsd_label] = Create3DText(
				string2,
				CYELLOW,
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				10.0,
				0,
				true
			);
		}


		if(fuel_station_info[h][fsd_owned] == 1)
		{
			DestroyDynamicMapIcon(fuel_station_info[h][fsd_map_icon]);
			Delete3DText(fuel_station_info[h][fsd_label]);


			fuel_station_info[h][fsd_map_icon] = CreateDynamicMapIcon(
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				48,
				0
			);

			format(
				string2,
				sizeof string2,
				"{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i",
				fuel_station_info[h][fsd_name],
				fuel_station_info[h][fsd_owner],
				fuel_station_info[h][fsd_liter_price]
			);


			fuel_station_info[h][fsd_label] = Create3DText(
				string2,
				0x008080FF,
				fuel_station_info[h][fsd_entrance_x],
				fuel_station_info[h][fsd_entrance_y],
				fuel_station_info[h][fsd_entrance_z],
				5.0,
				0,
				true
			);
		}
	}

	return 1;
}


stock CanFactionOwnBusiness(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_BIKER, 9, 8, F_NONE:
			return 1;
	}

	return 0;
}


stock ResetBusiness(business)
{
	new string[150];

	strmid(business_info[business][bd_owner], "The State", 0, strlen("The State"), 255);
	strmid(business_info[business][bd_extortion], "No-one", 0, strlen("No-one"), 255);


	business_info[business][bd_locked] = 1;
	business_info[business][bd_owner_online] = 0;
	business_info[business][bd_owned] = 0;
	business_info[business][bd_products] = 0;
	business_info[business][bd_closed_hours] = 0;
	business_info[business][bd_electricity] = 0;
	business_info[business][bd_balance] = 0;
	business_info[business][bd_license] = 0;
	business_info[business][bd_income] = 0;
	business_info[business][bd_mafia] = 0;
	business_info[business][bd_electricity] = 0;
	business_info[business][bd_license] = 0;
	business_info[business][bd_order_cost] = 0;
	business_info[business][bd_order_paid] = 0;
	business_info[business][bd_under_attack] = 0;
	business_info[business][bd_entrance_cost] = 10;

	format(
		string,
		sizeof string,
		"{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",
		business_info[business][bd_name],
		business_info[business][bd_price]
	);
	Update3DText(business_info[business][bd_label], CYELLOW, string);


	return 1;
}


stock ResetFuelStation(business)
{
	new string[140];

	fuel_station_info[business][fsd_locked] = 1;
	fuel_station_info[business][fsd_owned] = 0;
	fuel_station_info[business][fsd_owner_online] = 0;
	fuel_station_info[business][fsd_closed_hours] = 0;
	fuel_station_info[business][fsd_electricity] = 0;
	fuel_station_info[business][fsd_stock] = 0;
	fuel_station_info[business][fsd_balance] = 0;
	fuel_station_info[business][fsd_income] = 0;
	fuel_station_info[business][fsd_order_cost] = 0;
	fuel_station_info[business][fsd_order_paid] = 0;

	strmid(fuel_station_info[business][fsd_owner], "The State", 0, strlen("The State"), 255);
	format(
		string,
		sizeof string,
		"{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",
		fuel_station_info[business][fsd_name],
		fuel_station_info[business][fsd_price]
	);
	Update3DText(fuel_station_info[business][fsd_label], CYELLOW, string);

	return 1;
}



DialogResponse:FuelPanelSetPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] < 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	new string[256];

	if(!response)
		return callcmd::bpanel(playerid, "");


	new property = player_info[playerid][pd_business];

	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:FuelPanelSetPrice,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Установить цену:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 10 || amount > 100)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 10 - 100");


	fuel_station_info[property - 100][fsd_liter_price] = amount;

	format(
		string,
		sizeof string,
		"{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i",
		fuel_station_info[property - 100][fsd_name],
		fuel_station_info[property - 100][fsd_owner],
		fuel_station_info[property - 100][fsd_liter_price]
	);
	Update3DText(fuel_station_info[property - 100][fsd_label], 0x008080FF, string);
	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы установили $%i за 1 литр бензина",
		fuel_station_info[property - 100][fsd_liter_price]
	);


	return 1;
}


DialogResponse:FuelPanelTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] < 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	if(!response)
		return callcmd::bpanel(playerid, "");


	new property = player_info[playerid][pd_business];

	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:FuelPanelTakeMoney,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Cнять деньги с бизнеса:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	if(fuel_station_info[property - 100][fsd_balance] < amount)
		return SendClientMessage(playerid, CGRADD, "На счету бизнеса нет столько денег");


	GivePlayerMoneyAC(playerid, amount);


	fuel_station_info[property - 100][fsd_balance] -= amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы сняли $%i со счёта вашего бизнеса. Остаток: $%i ",
		amount,
		fuel_station_info[property - 100][fsd_balance]
	);


	return 1;
}


DialogResponse:BizSetProductPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] == NO_BUSINESS || player_info[playerid][pd_business] >= 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	if(!response)
		return callcmd::bpanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:BizSetProductPrice,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Установить цену за товар:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 50 || amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 50 - 1000");


	business_info[player_info[playerid][pd_business]][bd_goods_price] = amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Цена за товар установлена: $%i",
		business_info[player_info[playerid][pd_business]][bd_goods_price]
	);


	return 1;
}


DialogResponse:BizTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] == NO_BUSINESS || player_info[playerid][pd_business] >= 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	if(!response)
		return callcmd::bpanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:BizTakeMoney,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Cнять деньги с бизнеса:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	if(business_info[player_info[playerid][pd_business]][bd_balance] < amount)
		return SendClientMessage(playerid, CGRADD, "На счету бизнеса нет столько денег");


	GivePlayerMoneyAC(playerid, amount);


	business_info[player_info[playerid][pd_business]][bd_balance] -= amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы сняли $%i со счёта вашего бизнеса. Остаток: $%i ",
		amount,
		business_info[player_info[playerid][pd_business]][bd_balance]
	);


	return 1;
}


DialogResponse:BizEntryPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] == NO_BUSINESS || player_info[playerid][pd_business] >= 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	new string[160];

	if(!response)
		return callcmd::bpanel(playerid, "");


	new property = player_info[playerid][pd_business];

	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:BizEntryPrice,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Цена за вход:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 10000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 10000");


	business_info[property][bd_entrance_cost] = amount;

	SendClientMessage(playerid, CBLUEE, "Цена за вход установлена: $%i", business_info[property][bd_entrance_cost]);
	format(
		string,
		sizeof string,
		"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i",
		business_info[property][bd_name],
		business_info[property][bd_owner],
		business_info[property][bd_entrance_cost]
	);
	Update3DText(business_info[property][bd_label], 0x008080FF, string);


	return 1;
}


DialogCreate:IdleHours(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:IdleHours,
		DIALOG_STYLE_INPUT,
		"Часы простоя:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:IdleHours(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_closed_hours] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Часы простоя: %i", value);


	return 1;
}


DialogCreate:EnergyBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:EnergyBalance,
		DIALOG_STYLE_INPUT,
		"Баланс энергии:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:EnergyBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_electricity] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Баланс электроэнергии: %i", value);


	return 1;
}


DialogResponse:PayElectricity(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new property = player_info[playerid][pd_business];

	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PayElectricity,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Перевод денег на счёт электроэнергии",
			"Введите сумму, которую вы хотите положить на счёт электроэнергии",
			"Ok",
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1000 || amount > 1000000)
	{
		SendClientMessage(playerid, CGRADD, "Минимальная сумма 1000, максимальная - $1000000.");
		Dialog_Open(
			playerid,
			Dialog:PayElectricity,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Перевод денег на счёт электроэнергии",
			"Введите сумму, которую вы хотите положить на счёт электроэнергии",
			"Ok",
			BUTTON_CANCEL
		);

		return 1;
	}


	if(player_info[playerid][pd_bank] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(property >= 100)
	{
		player_info[playerid][pd_bank] -= amount;
		fuel_station_info[property - 100][fsd_electricity] += amount;
		fuel_station_info[property - 100][fsd_closed_hours] = 0;


		SendClientMessage(playerid, CBLUEE, "Вы внесли на счёт электроэнергии бизнеса $%i", amount);
		SetPlayerChatBubble(playerid, "кладёт на счёт бизнеса", CPURPLE, 10.0, 10000);
	}
	else
	{
		player_info[playerid][pd_bank] -= amount;
		business_info[property][bd_electricity] += amount;


		SendClientMessage(playerid, CBLUEE, "Вы внесли на счёт банка для оплаты электроэнергии $%i", amount);


		business_info[property][bd_closed_hours] = 0;


		SetPlayerChatBubble(playerid, "кладёт на счёт бизнеса", CPURPLE, 10.0, 10000);
	}


	return 1;
}


DialogCreate:ElectricityMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ElectricityMenu,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Электроэнергия",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:ElectricityMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_electricity] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Баланс электроэнергии: %i", value);


	return 1;
}


DialogResponse:OrderProducts(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::bpanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:OrderProducts,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Заказать продукты:",
			MSG_ENTER_AMOUNT,
			"Заказать",
			BUTTON_BACK
		);
	}


	new found;

	foreach(new i : Player)
	{
		switch(player_info[i][pd_job])
		{
			case 5:
				found++;
		}
	}


	if(found == 0)
		return SendClientMessage(playerid, CGRADD, "Нет развозчиков продуктов поблизости.");


	new order_amount;

	order_amount = strval(inputtext);

	if(player_info[playerid][pd_cash] < order_amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(order_amount > 3000 || order_amount < 1)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 3000");


	new property = player_info[playerid][pd_business];

	if(property >= 100)
	{
		if(fuel_station_info[property - 100][fsd_stock] + order_amount > 20000)
			return SendClientMessage(playerid, CGRADD, "Нельзя заполнить бизнес более 20000 литрами");


		if(fuel_station_info[property - 100][fsd_order_paid] != 0)
			return SendClientMessage(playerid, CGRADD, "Ваш предыдущий заказ еще не был выполнен.");


		fuel_station_info[property - 100][fsd_order_cost] = order_amount;


		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы заказали %i литров топлива, езжайте в банк, чтобы их оплатить!",
			order_amount
		);
	}
	else
	{
		if(business_info[property][bd_products] + order_amount > 20000)
			return SendClientMessage(playerid, CGRADD, "Нельзя заполнить бизнес более 20000 продуктов");


		if(business_info[property][bd_order_paid] != 0)
			return SendClientMessage(playerid, CGRADD, "Ваш предыдущий заказ еще не был выполнен.");


		business_info[property][bd_order_cost] = order_amount;


		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы заказали %i кг. продуктов, езжайте в банк, чтобы их оплатить!",
			order_amount
		);
	}


	return 1;
}


DialogCreate:FuelPanel(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelPanel,
		DIALOG_STYLE_LIST,
		"{30C3F0}Панель управления заправкой:",
		"0. Заказать топливо\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n4. Изменить цену за бензин\n5. Снять деньги с бизнеса\n6. Статистика бизнеса",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelPanel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] < 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	new string[400];

	if(!response)
		return 1;


	new property = player_info[playerid][pd_business] - 100;

	switch(listitem)
	{
		case 2:
			callcmd::sellbiznes(playerid, "");

		case 1:
			callcmd::bizneslock(playerid, "");

		case 0:
		{
			new text[20];

			switch(fuel_station_info[property][fsd_order_paid])
			{
				case 1:
					text = "{11F53B}Да";

				case 0:
					text = "{F51120}Нет";
			}


			format(
				string,
				sizeof string,
				"Статистика:{FFFFFF}\n- Заказано: {5196F0}%i{FFFFFF}\n- Оплачено: %s{FFFFFF}\n\nВведите кол-во, в строчку ниже:",
				fuel_station_info[property][fsd_order_cost],
				text
			);
			Dialog_Open(
				playerid,
				Dialog:OrderProducts,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Заказать продукты:",
				string,
				"Заказать",
				BUTTON_BACK
			);
		}

		case 3:
		{
			Dialog_Open(
				playerid,
				Dialog:FuelPanelSetPrice,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Установить цену:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 4:
		{
			Dialog_Open(
				playerid,
				Dialog:FuelPanelTakeMoney,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Cнять деньги с бизнеса:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 5:
			callcmd::stats(playerid, "");
	}


	return 1;
}


DialogResponse:BizPanel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_business] == NO_BUSINESS || player_info[playerid][pd_business] >= 100)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	new string[400];

	if(!response)
		return 1;


	new property = player_info[playerid][pd_business];

	switch(listitem)
	{
		case 2:
			callcmd::sellbiznes(playerid, "");

		case 1:
			callcmd::bizneslock(playerid, "");

		case 0:
		{
			new text[20];

			switch(business_info[property][bd_order_paid])
			{
				case 1:
					text = "{11F53B}Да";

				case 0:
					text = "{F51120}Нет";
			}


			format(
				string,
				sizeof string,
				"Статистика:{FFFFFF}\n- Заказано: {5196F0}%i{FFFFFF}\n- Оплачено: %s{FFFFFF}\n\nВведите кол-во, в строчку ниже:",
				business_info[property][bd_order_cost],
				text
			);
			Dialog_Open(
				playerid,
				Dialog:OrderProducts,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Заказать продукты:",
				string,
				"Заказать",
				BUTTON_BACK
			);
		}

		case 3:
		{
			Dialog_Open(
				playerid,
				Dialog:BizSetProductPrice,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Установить цену за товар:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 4:
		{
			Dialog_Open(
				playerid,
				Dialog:BizTakeMoney,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Cнять деньги с бизнеса:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 5:
		{
			Dialog_Open(
				playerid,
				Dialog:BizEntryPrice,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Цена за вход:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 6:
			callcmd::stats(playerid, "");
	}


	return 1;
}



CMD:sellbiznes(playerid, const params[])
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(player_info[playerid][pd_business] == NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


	if(player_info[playerid][pd_business] >= 100)
	{
		new property = player_info[playerid][pd_business] - 100;

		if(!IsPlayerInRangeOfPoint(playerid, 3.0, fuel_station_info[property][fsd_entrance_x], fuel_station_info[property][fsd_entrance_y], fuel_station_info[property][fsd_entrance_z]))
			return SendClientMessage(playerid, CGRADD, "Вы не у своего бизнеса.");


		new sale_price = fuel_station_info[property][fsd_balance] + fuel_station_info[property][fsd_income] + fuel_station_info[property][fsd_electricity];

		player_info[playerid][pd_bank] += sale_price / 2;


		SendClientMessage(playerid, CYELLOW, "Вы продали свой бизнес за $%i, деньги переведены в банк", sale_price / 2);


		player_info[playerid][pd_business] = NO_BUSINESS;


		ResetFuelStation(property);
	}
	else
	{
		new property = player_info[playerid][pd_business];

		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[property][bd_entrance_x], business_info[property][bd_entrance_y], business_info[property][bd_entrance_z]))
			return SendClientMessage(playerid, CGRADD, "Вы не у своего бизнеса.");


		new sale_price = business_info[property][bd_balance] + business_info[property][bd_income] + business_info[property][bd_electricity];

		player_info[playerid][pd_bank] += sale_price / 2;


		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, CYELLOW, "Вы продали свой бизнес за $%i, деньги переведены в банк", sale_price / 2);


		player_info[playerid][pd_business] = NO_BUSINESS;


		ResetBusiness(property);
	}


	return 1;
}


CMD:bpanel(playerid, const params[])
{
	new property = player_info[playerid][pd_business];

	if(property == NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы не владеете бизнесом");


	if(property >= 100)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[property - 100][fsd_entrance_x], fuel_station_info[property - 100][fsd_entrance_y], fuel_station_info[property - 100][fsd_entrance_z]))
			return SendClientMessage(playerid, CGRADD, "Вы не рядом с вашим бизнесом.");


		Dialog_Show(playerid, Dialog:FuelPanel);
	}
	else
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, business_info[property][bd_entrance_x], business_info[property][bd_entrance_y], business_info[property][bd_entrance_z]))
			return SendClientMessage(playerid, CGRADD, "Вы не рядом с вашим бизнесом.");


		switch(property)
		{
			case 0, 1, 2, 3, 4, 5, 34, 35, 28:
			{
				Dialog_Open(
					playerid,
					Dialog:BizPanel,
					DIALOG_STYLE_LIST,
					"{30C3F0}Панель управления бизнесом:",
					"0. Заказать продукты\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n3. Изменить цену за товар\n4. Снять деньги с бизнеса\n5. Изменить цену за вход\n6. Статистика бизнеса",
					BUTTON_NEXT,
					BUTTON_CANCEL
				);

				return 1;
			}
		}


		Dialog_Open(
			playerid,
			Dialog:BizPanel,
			DIALOG_STYLE_LIST,
			"{30C3F0}Панель управления бизнесом:",
			"0. Заказать продукты\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n3. Изменить цену за товар\n4. Снять деньги с бизнеса",
			BUTTON_NEXT,
			BUTTON_CANCEL
		);
	}


	return 1;
}


CMD:bizstats(playerid, const params[])
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new property = player_info[playerid][pd_business];

	if(property == NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы не владеете бизнесом");


	if(property >= 100)
		return ShowFuelStationStats(playerid, property - 100);
	else
		return ShowBusinessStats(playerid, property);
}


CMD:bizlock(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_faction] != F_FBI)
		return SendClientMessage(target_id, CGRADD, "Вы не агент ФБР.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 5)
		return SendClientMessage(target_id, CGRADD, MSG_BAD_RANK);


	for(new i = 0; i < sizeof business_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_entrance_x], business_info[i][bd_entrance_y], business_info[i][bd_entrance_z]) || IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_exit_x], business_info[i][bd_exit_y], business_info[i][bd_exit_z]))
		{
			if(business_info[i][bd_license] == 1)
				return SendClientMessage(target_id, CGRADD, "Бизнес имеет лицензию.");


			if(business_info[i][bd_locked] == 1)
			{
				business_info[i][bd_locked] = 0;


				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}


			if(business_info[i][bd_locked] == 0)
			{
				business_info[i][bd_locked] = 1;


				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}
		}
	}


	for(new i = 0; i < sizeof fuel_station_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, fuel_station_info[i][fsd_entrance_x], fuel_station_info[i][fsd_entrance_y], fuel_station_info[i][fsd_entrance_z]))
		{
			if(fuel_station_info[i][fsd_license] == 1)
				return SendClientMessage(target_id, CGRADD, "Бизнес имеет лицензию.");


			if(fuel_station_info[i][fsd_locked] == 1)
			{
				fuel_station_info[i][fsd_locked] = 0;


				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}


			if(fuel_station_info[i][fsd_locked] == 0)
			{
				fuel_station_info[i][fsd_locked] = 1;


				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}
		}
	}


	return 1;
}


CMD:bizneslock(playerid, const params[])
{
	for(new i = 0; i < sizeof business_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_entrance_x], business_info[i][bd_entrance_y], business_info[i][bd_entrance_z]) || IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_exit_x], business_info[i][bd_exit_y], business_info[i][bd_exit_z]))
		{
			if(player_info[playerid][pd_business] == i || player_info[playerid][pd_faction] == F_FBI && player_info[playerid][pd_rank] >= 5)
			{
				if(business_info[i][bd_locked] == 1)
				{
					if(business_info[i][bd_electricity] <= 0)
					{
						return SendClientMessage(
							playerid,
							CGRADD,
							"Чтобы открыть бизнес, оплатите счет электроэнергии в банке"
						);
					}


					business_info[i][bd_locked] = 0;
					business_info[i][bd_closed_hours] = 0;


					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


					return 1;
				}


				if(business_info[i][bd_locked] == 0)
				{
					business_info[i][bd_locked] = 1;


					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


					return 1;
				}
			}
			else
				return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}


	for(new i = 0; i < sizeof fuel_station_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, fuel_station_info[i][fsd_entrance_x], fuel_station_info[i][fsd_entrance_y], fuel_station_info[i][fsd_entrance_z]))
		{
			if(player_info[playerid][pd_business] == i + 100)
			{
				if(fuel_station_info[i][fsd_electricity] <= 0)
				{
					return SendClientMessage(
						playerid,
						CGRADD,
						"Чтобы открыть бизнес, оплатите счет электроэнергии в банке"
					);
				}


				if(fuel_station_info[i][fsd_locked] == 1)
				{
					fuel_station_info[i][fsd_locked] = 0;


					callcmd::bpanel(playerid, "");


					fuel_station_info[i][fsd_closed_hours] = 0;


					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


					return 1;
				}


				if(fuel_station_info[i][fsd_locked] == 0)
				{
					fuel_station_info[i][fsd_locked] = 1;


					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


					return 1;
				}
			}
			else
				return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}


	return 1;
}


CMD:buybiz(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");


	if(player_info[playerid][pd_warns] >= 1)
	{
		SendClientMessage(playerid, CORANGE, "На ваш аккаунт наложены ограничения.");
		SendClientMessage(
			playerid,
			CORANGE,
			"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт"
		);

		return 1;
	}


	if(player_info[playerid][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "У вас уже есть бизнес.");


	if(player_info[playerid][pd_workshop] != 255)
		return SendClientMessage(playerid, CGRADD, "У вас уже есть автомастерская.");


	if(!CanFactionOwnBusiness(playerid))
	{
		return SendClientMessage(
			playerid,
			CGRADD,
			"Бизнес могут покупать только граждане / репортёры / байкеры / крупье"
		);
	}


	new
		Float:old_x,
		Float:old_y,
		Float:old_z;

	GetPlayerPos(playerid, old_x, old_y, old_z);

	new string2[250];

	for(new b = 0; b < sizeof business_info; b++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 2.0, business_info[b][bd_entrance_x], business_info[b][bd_entrance_y], business_info[b][bd_entrance_z]))
			continue;


		if(business_info[b][bd_owned] != 0)
			continue;


		if(b == 4)
		{
			if(player_info[playerid][pd_leader] != F_CASINO)
				return SendClientMessage(playerid, CGRADD, "Казино может купить только лидер крупье!");
		}


		if(player_info[playerid][pd_cash] < business_info[b][bd_price])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, -1, "Поздравляем с успешной покупкой.");
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Каждый час, даже когда вас нет в игре, с вашего бизнеса будет взыматься плата за электричество."
		);
		SendClientMessage(playerid, 0x00D900C8, "Пополнить баланс банка за электричество, вы можете в местном банке.");
		SendClientMessage(playerid, 0x00D900C8, "Если бизнес простоит 15 часов закрытым, он будет продан государству");
		SendClientMessage(playerid, -1, "Настройки и помощь по бизнесу: /bpanel");


		player_info[playerid][pd_job] = JOB_NONE;
		player_info[playerid][pd_business] = b;
		business_info[b][bd_owned] = 1;
		business_info[b][bd_owner_online] = 1;
		business_info[b][bd_locked] = 0;
		business_info[b][bd_goods_price] = 100;
		business_info[b][bd_balance] = 0;
		business_info[b][bd_income] = 0;
		business_info[b][bd_products] = 0;
		business_info[b][bd_mafia] = 0;
		business_info[b][bd_clients] = 0;
		business_info[b][bd_order_cost] = 0;
		business_info[b][bd_order_paid] = 0;
		business_info[b][bd_electricity] = business_info[b][bd_price];
		business_info[b][bd_license] = player_info[playerid][pd_business_license];
		business_info[b][bd_entrance_cost] = 100;

		strmid(business_info[b][bd_owner], PlayerName(playerid), 0, strlen(PlayerName(playerid)), 255);


		player_info[playerid][pd_cash] -= business_info[b][bd_price];


		SetPlayerInterior(playerid, business_info[b][bd_interior]);
		SetPlayerPosAC(playerid, business_info[b][bd_exit_x], business_info[b][bd_exit_y], business_info[b][bd_exit_z]);
		SetPlayerVirtualWorld(playerid, business_info[b][bd_world]);
		SetPlayerFacingAngle(playerid, business_info[b][bd_angle]);

		switch(b)
		{
			case 0, 1, 2, 3, 4, 5, 34, 35, 28:
			{
				format(
					string,
					sizeof string,
					"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i",
					business_info[b][bd_name],
					business_info[b][bd_owner],
					business_info[b][bd_entrance_cost]
				);
			}

			default:
			{
				format(
					string,
					sizeof string,
					"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный",
					business_info[b][bd_name],
					business_info[b][bd_owner]
				);
			}
		}


		Update3DText(business_info[b][bd_label], 0x008080FF, string);


		return 1;
	}


	for(new s = 0; s < sizeof fuel_station_info; s++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 5.0, fuel_station_info[s][fsd_entrance_x], fuel_station_info[s][fsd_entrance_y], fuel_station_info[s][fsd_entrance_z]))
			continue;


		if(fuel_station_info[s][fsd_owned] != 0)
			continue;


		if(player_info[playerid][pd_cash] < fuel_station_info[s][fsd_price])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		SendClientMessage(playerid, -1, "Поздравляем с успешной покупкой.");
		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Каждый час, даже когда вас нет в игре, с вашего бизнеса будет взыматься плата за электричество."
		);
		SendClientMessage(playerid, 0x00D900C8, "Пополнить баланс банка за электричество, вы можете в местном банке.");
		SendClientMessage(playerid, 0x00D900C8, "Если бизнес простоит 15 часов закрытым, он будет продан государству");
		SendClientMessage(playerid, -1, "Настройки и помощь по бизнесу: /bpanel");


		player_info[playerid][pd_business] = s + 100;
		fuel_station_info[s][fsd_owned] = 1;
		fuel_station_info[s][fsd_owner_online] = 1;
		fuel_station_info[s][fsd_closed_hours] = 0;
		player_info[playerid][pd_job] = JOB_NONE;
		fuel_station_info[s][fsd_locked] = 0;
		fuel_station_info[s][fsd_liter_price] = 100;
		fuel_station_info[s][fsd_stock] = 0;
		fuel_station_info[s][fsd_balance] = 0;
		fuel_station_info[s][fsd_income] = 0;
		fuel_station_info[s][fsd_electricity] = fuel_station_info[s][fsd_price];
		fuel_station_info[s][fsd_license] = player_info[playerid][pd_business_license];

		strmid(fuel_station_info[s][fsd_owner], PlayerName(playerid), 0, strlen(PlayerName(playerid)), 255);


		player_info[playerid][pd_cash] -= fuel_station_info[s][fsd_price];


		format(
			string2,
			sizeof string2,
			"{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i",
			fuel_station_info[s][fsd_name],
			fuel_station_info[s][fsd_owner],
			fuel_station_info[s][fsd_liter_price]
		);
		Update3DText(fuel_station_info[s][fsd_label], 0x008080FF, string2);


		return 1;
	}


	return 1;
}
