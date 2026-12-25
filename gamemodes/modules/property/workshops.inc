#if defined _srl_property_workshops_included
	#endinput
#endif
#define _srl_property_workshops_included

#include <YSI_Coding\y_hooks>



hook OnPlayerDisconnect(playerid, reason)
{
	if(player_info[playerid][pd_workshop] != 255)
		workshop_info[player_info[playerid][pd_workshop]][wd_owner_online] = 0;

	return 1;
}



stock ProcessWorkshopBills()
{
	new string[128];

	for(new h = 0; h < sizeof workshop_info; h++)
	{
		if(workshop_info[h][wd_owned] == 1)
		{
			if(workshop_info[h][wd_owner_online] == 0)
				workshop_info[h][wd_rent] -= 500;
		}


		if(workshop_info[h][wd_rent] > 0)
			continue;


		if(workshop_info[h][wd_owned] != 1)
			continue;


		if(Account_Exists(workshop_info[h][wd_owner]))
		{
			new account = Account_Open(workshop_info[h][wd_owner]);

			Account_SetInt(account, "workshop", 255);
			Account_Close(account);
		}


		workshop_info[h][wd_locked] = 1;
		workshop_info[h][wd_owned] = 0;
		workshop_info[h][wd_balance] = 0;
		workshop_info[h][wd_rent] = 0;

		strmid(workshop_info[h][wd_owner], "The State", 0, strlen("The State"), 255);
		format(
			string,
			sizeof string,
			"{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",
			workshop_info[h][wd_name],
			workshop_info[h][wd_price]
		);
		Update3DText(workshop_info[h][wd_label], CYELLOW, string);


		workshop_info[h][wd_rent] = 0;
	}

	return 1;
}


stock LoadWorkshops()
{
	new
		rows,
		tmp[256],
		Cache:cached_rows = mysql_query(sql_handle, "SELECT * FROM `garages` ORDER BY `idx`");

	cache_get_row_count(rows);

	for(new index = 0; index < rows && index < sizeof workshop_info; index++)
	{
		cache_get_value_name_int(index, "owned", workshop_info[index][wd_owned]);
		cache_get_value_name(index, "owner", tmp, sizeof tmp);
		strmid(workshop_info[index][wd_owner], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof tmp);
		strmid(workshop_info[index][wd_name], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", workshop_info[index][wd_entrance_x]);
		cache_get_value_name_float(index, "entrance_y", workshop_info[index][wd_entrance_y]);
		cache_get_value_name_float(index, "entrance_z", workshop_info[index][wd_entrance_z]);
		cache_get_value_name_float(index, "exit_x", workshop_info[index][wd_exit_x]);
		cache_get_value_name_float(index, "exit_y", workshop_info[index][wd_exit_y]);
		cache_get_value_name_float(index, "exit_z", workshop_info[index][wd_exit_z]);
		cache_get_value_name_int(index, "price", workshop_info[index][wd_price]);
		cache_get_value_name_int(index, "world", workshop_info[index][wd_world]);
		cache_get_value_name_int(index, "locked", workshop_info[index][wd_locked]);
		cache_get_value_name_int(index, "clients", workshop_info[index][wd_clients]);
		cache_get_value_name_int(index, "tuning_price", workshop_info[index][wd_tuning_price]);
		cache_get_value_name_int(index, "rent", workshop_info[index][wd_rent]);
		cache_get_value_name_int(index, "balance", workshop_info[index][wd_balance]);
		cache_get_value_name_int(index, "owner_online", workshop_info[index][wd_owner_online]);
		cache_get_value_name_int(index, "mafia", workshop_info[index][wd_mafia]);
	}


	cache_delete(cached_rows);
	printf("- garages loaded: %i", rows);

	new string2[200];

	for(new h = 0; h < sizeof workshop_info; h++)
	{
		workshop_info[h][wd_owner_online] = 0;
		workshop_info[h][wd_price] = 2000000;

		if(workshop_info[h][wd_owned] == 0)
		{
			workshop_info[h][wd_tuning_price] = 100000;

			CreateDynamicPickup(
				1239,
				23,
				workshop_info[h][wd_entrance_x],
				workshop_info[h][wd_entrance_y],
				workshop_info[h][wd_entrance_z]
			);
			format(
				string2,
				sizeof string2,
				"{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",
				workshop_info[h][wd_name],
				workshop_info[h][wd_price]
			);


			workshop_info[h][wd_locked] = 1;
			workshop_info[h][wd_label] = Create3DText(
				string2,
				CYELLOW,
				workshop_info[h][wd_entrance_x],
				workshop_info[h][wd_entrance_y],
				workshop_info[h][wd_entrance_z] + 1.2,
				10.0,
				0,
				true
			);
		}

		else if(workshop_info[h][wd_owned] == 1)
		{
			CreateDynamicPickup(
				1239,
				23,
				workshop_info[h][wd_entrance_x],
				workshop_info[h][wd_entrance_y],
				workshop_info[h][wd_entrance_z]
			);
			format(
				string2,
				sizeof string2,
				"{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s",
				workshop_info[h][wd_name],
				workshop_info[h][wd_owner]
			);


			workshop_info[h][wd_label] = Create3DText(
				string2,
				0x008080FF,
				workshop_info[h][wd_entrance_x],
				workshop_info[h][wd_entrance_y],
				workshop_info[h][wd_entrance_z] + 1.2,
				10.0,
				0,
				true
			);
		}


		CreateDynamicMapIcon(
			workshop_info[h][wd_entrance_x],
			workshop_info[h][wd_entrance_y],
			workshop_info[h][wd_entrance_z],
			27,
			0
		);
	}


	return 1;
}


stock ShowWorkshopStats(playerid, targetid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new
		text1[20],
		menu_text[512];

	if(workshop_info[targetid][wd_locked])
		text1 = "Закрыта";
	else
		text1 = "Открыта";


	format(
		menu_text,
		sizeof menu_text,
		"{FFFFFF}№ {65F734}%i\n{FFFFFF}Название: {65F734}%s\n{FFFFFF}Владелец: {65F734}%s\n{FFFFFF}Клиентов обслужено: {65F734}%i ч.\n{FFFFFF}Стоимость тюнинга: {65F734}$%i\n\n{FFFFFF}На счету: {65F734}$%i\n{FFFFFF}Баланс для оплаты аренды: {65F734}$%i\n\n{FFFFFF}Состояние открытия: {65F734}%s",
		targetid,
		workshop_info[targetid][wd_name],
		workshop_info[targetid][wd_owner],
		workshop_info[targetid][wd_clients],
		workshop_info[targetid][wd_tuning_price],
		workshop_info[targetid][wd_balance],
		workshop_info[targetid][wd_rent],
		text1
	);
	Dialog_Message(playerid, "{30C3F0}Статистика мастерской:", menu_text, BUTTON_HIDE);


	return 1;
}



DialogResponse:TuneSave(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		SendClientMessage(playerid, -1, "Вы отменили сохранение тюнинга.");
		TogglePlayerControllable(playerid, true);

		return 1;
	}


	switch(tuning_shop[playerid])
	{
		case 1:
		{
			if(player_info[playerid][pd_cash] < workshop_info[0][wd_tuning_price])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			player_info[playerid][pd_cash] -= workshop_info[0][wd_tuning_price];


			ShowMoneyChange(playerid, -workshop_info[0][wd_tuning_price]);


			workshop_info[0][wd_balance] += workshop_info[0][wd_tuning_price];
			workshop_info[0][wd_clients] += 1;
		}

		case 3:
		{
			if(player_info[playerid][pd_cash] < workshop_info[1][wd_tuning_price])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			player_info[playerid][pd_cash] -= workshop_info[1][wd_tuning_price];


			ShowMoneyChange(playerid, -workshop_info[1][wd_tuning_price]);


			workshop_info[1][wd_balance] += workshop_info[1][wd_tuning_price];
			workshop_info[1][wd_clients] += 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_cash] < workshop_info[2][wd_tuning_price])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			player_info[playerid][pd_cash] -= workshop_info[2][wd_tuning_price];


			ShowMoneyChange(playerid, -workshop_info[2][wd_tuning_price]);


			workshop_info[2][wd_balance] += workshop_info[2][wd_tuning_price];
			workshop_info[2][wd_clients] += 1;
		}
	}


	new component[13];

	component[0] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_SPOILER);
	component[1] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_NITRO);
	component[2] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_WHEELS);
	component[3] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_HYDRAULICS);
	component[4] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_FRONT_BUMPER);
	component[5] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_REAR_BUMPER);
	component[6] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_HOOD);
	component[7] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_ROOF);
	component[8] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_SIDESKIRT);
	component[9] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_LAMPS);
	component[10] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_EXHAUST);
	component[11] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_VENT_RIGHT);
	component[12] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_VENT_LEFT);
	player_info[playerid][pd_car_tuning][2] = component[0];
	player_info[playerid][pd_car_tuning][6] = component[1];
	player_info[playerid][pd_car_tuning][0] = component[2];
	player_info[playerid][pd_car_tuning][7] = component[3];
	player_info[playerid][pd_car_tuning][3] = component[4];
	player_info[playerid][pd_car_tuning][4] = component[5];
	player_info[playerid][pd_car_tuning][1] = component[6];
	player_info[playerid][pd_car_tuning][5] = component[7];
	player_info[playerid][pd_car_tuning][8] = component[8];
	player_info[playerid][pd_car_tuning][9] = component[9];
	player_info[playerid][pd_car_tuning][10] = component[10];
	player_info[playerid][pd_car_tuning][11] = component[11];
	player_info[playerid][pd_car_tuning][12] = component[12];


	TogglePlayerControllable(playerid, true);
	SendClientMessage(playerid, CYELLOW, "Тюнинг успешно сохранён");


	return 1;
}


DialogCreate:TuneRemove(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TuneRemove,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Удаление тюнинга:",
		"{FFFFFF}Хотите удалить весь тюнинг со своего ТС?",
		BUTTON_NO,
		BUTTON_YES
	);
}

DialogResponse:TuneRemove(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][0]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][1]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][2]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][3]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][4]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][5]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][6]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][7]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][8]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][9]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][10]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][11]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), player_info[playerid][pd_car_tuning][12]);
		ResetPlayerCarTuning(playerid);
		SendClientMessage(playerid, CBLUEE, "Вы удалили весь тюнинг с ТС");

		return 1;
	}
	else
		return 1;
}


DialogResponse:TuneRentTransfer(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской.");


	if(!response)
		return callcmd::tpanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:TuneRentTransfer,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Перевод на счёт аренды:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new
		property = player_info[playerid][pd_workshop],
		amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 100000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 100000");


	if(player_info[playerid][pd_bank] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


	player_info[playerid][pd_bank] -= amount;
	workshop_info[property][wd_rent] += amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы внесли на счёт оплаты помещения $%i. На счету: $%i",
		amount,
		workshop_info[property][wd_rent]
	);


	return 1;
}


DialogResponse:TuneTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской.");


	if(!response)
		return callcmd::tpanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:TuneTakeMoney,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Снять деньги:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	new property = player_info[playerid][pd_workshop];

	if(workshop_info[property][wd_balance] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerMoneyAC(playerid, amount);


	workshop_info[property][wd_balance] -= amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы сняли со счёта автомастерской $%i. На счету осталось: $%i",
		amount,
		workshop_info[property][wd_balance]
	);


	return 1;
}


DialogCreate:TuneSetPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TuneSetPrice,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Цена тюнинга:",
		MSG_ENTER_SUM,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:TuneSetPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской.");


	if(!response)
		return callcmd::tpanel(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TuneSetPrice);


	new
		property = player_info[playerid][pd_workshop],
		amount;

	amount = strval(inputtext);

	if(amount < 1000 || amount > 500000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1000 - 500000");


	workshop_info[property][wd_tuning_price] = amount;


	SendClientMessage(playerid, CBLUEE, "Вы установили цену за тюнинг в размере $%i", amount);


	return 1;
}


DialogResponse:TunePanel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской.");


	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			Dialog_Open(
				playerid,
				Dialog:TuneRentTransfer,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Перевод на счёт аренды:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 2:
		{
			Dialog_Open(
				playerid,
				Dialog:TuneTakeMoney,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Снять деньги:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 1:
		{
			new property = player_info[playerid][pd_workshop];

			if(workshop_info[property][wd_locked] == 1)
			{
				if(workshop_info[property][wd_rent] <= 0)
				{
					return SendClientMessage(
						playerid,
						CGRADD,
						"Чтобы открыть мастерскую, пополните счёт аренды помещения"
					);
				}


				workshop_info[property][wd_locked] = 0;


				callcmd::tpanel(playerid, "");
				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}


			if(workshop_info[property][wd_locked] == 0)
			{
				workshop_info[property][wd_locked] = 1;


				callcmd::tpanel(playerid, "");
				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}
		}

		case 3:
			Dialog_Show(playerid, Dialog:WorkshopSell);

		case 4:
			Dialog_Show(playerid, Dialog:TuneSetPrice);

		case 5:
			callcmd::stats(playerid, "");
	}


	return 1;
}


DialogCreate:WorkshopForSale(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopForSale,
		DIALOG_STYLE_MSGBOX,
		"{32F20C}Автомастерская продаётся:",
		"Стоимость автомастерской: 2000 000$\nЖелаете купить автомастерскую?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:WorkshopForSale(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return 1;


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


	if(player_info[playerid][pd_level] < 5)
		return SendClientMessage(playerid, CGRADD, "Вам необходим 5 уровень");


	if(player_info[playerid][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы бизнесмен.");


	if(player_info[playerid][pd_faction] != F_NONE)
		return SendClientMessage(playerid, CGRADD, "Автомастерские могут покупать только граждане");


	if(player_info[playerid][pd_workshop] != 255)
		return SendClientMessage(playerid, CGRADD, "У вас уже есть автомастерская.");


	new
		Float:old_x,
		Float:old_y,
		Float:old_z;

	GetPlayerPos(playerid, old_x, old_y, old_z);


	for(new b = 0; b < sizeof workshop_info; b++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 2.0, workshop_info[b][wd_entrance_x], workshop_info[b][wd_entrance_y], workshop_info[b][wd_entrance_z]))
			continue;


		if(workshop_info[b][wd_owned] != 0)
			continue;


		if(player_info[playerid][pd_cash] > workshop_info[b][wd_price])
		{
			player_info[playerid][pd_workshop] = b;
			player_info[playerid][pd_job] = JOB_NONE;
			workshop_info[b][wd_owned] = 1;
			workshop_info[b][wd_locked] = 1;
			workshop_info[b][wd_owner_online] = 1;
			workshop_info[b][wd_rent] = 0;
			workshop_info[b][wd_balance] = 0;
			workshop_info[b][wd_clients] = 0;

			strmid(workshop_info[b][wd_owner], PlayerName(playerid), 0, strlen(PlayerName(playerid)), 255);
			GivePlayerMoneyAC(playerid, -workshop_info[b][wd_price]);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			SendClientMessage(playerid, -1, "Поздравляем вас с покупкой автомастерской %s.", workshop_info[b][wd_name]);
			SendClientMessage(
				playerid,
				0x00D900C8,
				"Каждый час, даже когда вас нет в игре, с вашей мастерской будет взыматься плата за аренду в размере 500$"
			);
			SendClientMessage(playerid, 0x00D900C8, "Помощь: /menu - Команды сервера - Автомастерские  ");
			SendClientMessage(playerid, -1, "Панель управления автомастерской /tpanel");
			format(
				string,
				sizeof string,
				"{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s",
				workshop_info[b][wd_name],
				workshop_info[b][wd_owner]
			);
			Update3DText(workshop_info[b][wd_label], 0x008080FF, string);

			return 1;
		}
		else
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	}


	return 1;
}


DialogCreate:WorkshopSell(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopSell,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Продажа автомастерской",
		"{FF6347}Вы уверены что хотите продать автомастерскую?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:WorkshopSell(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской.");


	new string[256];

	if(!response)
		return callcmd::tpanel(playerid, "");


	if(strcmp(PlayerName(playerid), workshop_info[player_info[playerid][pd_workshop]][wd_owner], true) == 0)
	{
		new property = player_info[playerid][pd_workshop];

		if(!IsPlayerInRangeOfPoint(playerid, 3.0, workshop_info[property][wd_entrance_x], workshop_info[property][wd_entrance_y], workshop_info[property][wd_entrance_z]))
			return SendClientMessage(playerid, CGRADD, "Вы не у своей автомастерской.");


		workshop_info[property][wd_owned] = 0;
		workshop_info[property][wd_owner_online] = 0;

		strmid(workshop_info[property][wd_owner], "The State", 0, strlen("The State"), 255);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(
			playerid,
			CYELLOW,
			"Вы продали автомастерскую за $%i, деньги переведены в банк",
			workshop_info[property][wd_rent] + workshop_info[property][wd_balance] + workshop_info[property][wd_price]
		);


		player_info[playerid][pd_bank] += workshop_info[property][wd_rent] + workshop_info[property][wd_balance] + workshop_info[property][wd_price];


		format(
			string,
			sizeof string,
			"{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",
			workshop_info[property][wd_name],
			workshop_info[property][wd_price]
		);
		Update3DText(workshop_info[property][wd_label], CYELLOW, string);


		player_info[playerid][pd_workshop] = 255;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);
}



CMD:tinfo(playerid, const params[])
{
	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);


	ShowWorkshopStats(playerid, player_info[playerid][pd_workshop]);


	return 1;
}


CMD:tpanel(playerid, const params[])
{
	if(player_info[playerid][pd_workshop] == 255)
		return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);


	new property = player_info[playerid][pd_workshop];

	if(!IsPlayerInRangeOfPoint(playerid, 15.0, workshop_info[property][wd_entrance_x], workshop_info[property][wd_entrance_y], workshop_info[property][wd_entrance_z]))
		return SendClientMessage(playerid, CGRADD, "Вы не рядом с мастерской.");


	if(property == 255)
		return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);


	Dialog_Open(
		playerid,
		Dialog:TunePanel,
		DIALOG_STYLE_LIST,
		"{30C3F0}Панель управления:",
		"1. Внести деньги за аренду помещения\n2. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} мастерскую\n3. Снять деньги с банка мастерской\n4. Продать мастерскую\n5. Установить цену за тюнинг\n6. Статистика мастерской",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);


	return 1;
}
