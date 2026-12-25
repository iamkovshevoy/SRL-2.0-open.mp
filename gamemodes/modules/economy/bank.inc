#if defined _srl_economy_bank_included
	#endinput
#endif
#define _srl_economy_bank_included

#include <YSI_Coding\y_hooks>

static bool:mobile_bank_open[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	mobile_bank_open[playerid] = false;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == misc_pickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 3);
		SetPlayerPosAC(playerid, 2307.6462, -15.7474, 26.7496);
		SetPlayerFacingAngle(playerid, 281.2246);

		return 1;
	}

	else if(pickupid == misc_pickup[4])
	{
		SetPlayerVirtualWorld(playerid, 0);


		if(mobile_bank_open[playerid])
		{
			SetCameraBehindPlayer(playerid);
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid, -2169.2756, 251.8620, 35.3314);
			SetPlayerFacingAngle(playerid, 267.6245);


			mobile_bank_open[playerid] = false;


			return 1;
		}


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1414.14, -1702.78, 13.5395);
		SetPlayerFacingAngle(playerid, 209.7472);
	}

	else if(pickupid == misc_pickup[1])
	{
		SetPlayerVirtualWorld(playerid, 3);
		SetCameraBehindPlayer(playerid);


		mobile_bank_open[playerid] = true;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2307.6462, -15.7474, 26.7496);
		SetPlayerFacingAngle(playerid, 281.2246);


		return 1;
	}

	return 1;
}



stock IsPlayerNearAtm(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 1.75, -1676.34570312, 434.01806641, 7.08183193) || IsPlayerInRangeOfPoint(playerid, 1.75, -818.55200195, 1567.63708496, 27.01933098) || IsPlayerInRangeOfPoint(playerid, 1.75, -2421.45410156, 958.35540771, 45.18632126) || IsPlayerInRangeOfPoint(playerid, 1.75, 2174.20336914, 1402.93469238, 10.96464443) || IsPlayerInRangeOfPoint(playerid, 1.75, -2621.31445312, 1415.23510742, 6.88521862) || IsPlayerInRangeOfPoint(playerid, 1.75, 1587.30920410, 2218.34838867, 10.96464443) || IsPlayerInRangeOfPoint(playerid, 1.75, -2452.32275391, 2252.62988281, 4.87058449) || IsPlayerInRangeOfPoint(playerid, 1.75, 2187.36035156, 2478.89160156, 11.14433193) || IsPlayerInRangeOfPoint(playerid, 1.75, -1282.38098145, 2715.18652344, 50.16842651) || IsPlayerInRangeOfPoint(playerid, 1.75, -2033.32604980, 159.50723267, 28.94120598) || IsPlayerInRangeOfPoint(playerid, 1.75, 91.92106628, 1180.56555176, 18.56620598) || IsPlayerInRangeOfPoint(playerid, 1.75, 847.58093262, -1799.19348145, 13.71945286) || IsPlayerInRangeOfPoint(playerid, 1.75, 1367.56359863, -1290.13696289, 13.44901943) || IsPlayerInRangeOfPoint(playerid, 1.75, -78.74282837, -1171.64892578, 1.95329499) || IsPlayerInRangeOfPoint(playerid, 1.75, 1142.44287109, -1763.92932129, 13.59816360) || IsPlayerInRangeOfPoint(playerid, 1.75, -1551.53637695, -2737.33691406, 48.64560318) || IsPlayerInRangeOfPoint(playerid, 1.75, 661.71307373, -576.21777344, 16.25428581) || IsPlayerInRangeOfPoint(playerid, 1.75, 557.32824707, -1294.28137207, 17.24994087) || IsPlayerInRangeOfPoint(playerid, 1.75, -2035.70605469, -102.35491180, 35.07402039) || IsPlayerInRangeOfPoint(playerid, 1.75, 2395.1553, -1595.2886, 858.9099) || IsPlayerInRangeOfPoint(playerid, 1.75, 1711.06469727, -1888.05468750, 13.46966457) || IsPlayerInRangeOfPoint(playerid, 1.75, 2843.30444336, 1286.17187500, 11.29276943) || IsPlayerInRangeOfPoint(playerid, 1.75, 1734.8171, -1624.5912, 13.5469) || IsPlayerInRangeOfPoint(playerid, 1.75, 833.5958, 3.2319, 1004.1797) || IsPlayerInRangeOfPoint(playerid, 1.75, 830.6956, -0.2802, 1004.1797) || IsPlayerInRangeOfPoint(playerid, 1.75, 1919.78381348, -1766.21813965, 13.44901943))
		return 1;

	return 0;
}



DialogCreate:CheckBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:CheckBalance,
		DIALOG_STYLE_LIST,
		"{30C3F0}Проверить баланс:",
		"- Банк Якудза\n- Банк LCN\n- Банк RM\n- Казна\n- Банк новостей\n- Vagos Gang\n- Grove Gang\n- Ballas Gang\n- Aztecas Gang\n- Rifa Gang",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:CheckBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::apanel(playerid, "");


	switch(listitem)
	{
		case 0:
			SendClientMessage(playerid, CBLUEE, "В банке мафии Якудза: $%i", mafia_bank[1]);

		case 2:
			SendClientMessage(playerid, CBLUEE, "В банке Русской мафии: $%i", mafia_bank[2]);

		case 1:
			SendClientMessage(playerid, CBLUEE, "В банке LCN: $%i", mafia_bank[0]);

		case 3:
			SendClientMessage(playerid, CBLUEE, "В казне: $%i", faction_bank[8]);

		case 4:
			SendClientMessage(playerid, CBLUEE, "В банке новостей: $%i", faction_bank[1]);

		case 5:
			SendClientMessage(playerid, CBLUEE, "В банке Vagos: $%i", faction_bank[4]);

		case 6:
			SendClientMessage(playerid, CBLUEE, "В банке Grove: $%i", faction_bank[5]);

		case 7:
			SendClientMessage(playerid, CBLUEE, "В банке Ballas: $%i", faction_bank[3]);

		case 8:
			SendClientMessage(playerid, CBLUEE, "В банке AZTEC: $%i", faction_bank[6]);

		case 9:
			SendClientMessage(playerid, CBLUEE, "В банке Rifa: $%i", faction_bank[7]);
	}


	return 1;
}


DialogCreate:BankServices(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BankServices,
		DIALOG_STYLE_LIST,
		"{30C3F0}Банковские услуги:",
		"{11F721}[ 1 ] {FFFFFF}Снять со счёта\n{11F721}[ 2 ] {FFFFFF}Положить на счёт\n{11F721}[ 3 ] {FFFFFF}Проверить баланс\n{11F721}[ 4 ] {FFFFFF}Оплатить продукты\n{11F721}[ 5 ] {FFFFFF}Положить на счёт дома",
		BUTTON_NEXT,
		BUTTON_HIDE
	);
}

DialogResponse:BankServices(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:BankWithdraw);

		case 1:
			Dialog_Show(playerid, Dialog:BankDeposit);

		case 2:
			SendClientMessage(playerid, CBLUEE, "На вашем счету в банке: {FFFFFF}$%i", player_info[playerid][pd_bank]);

		case 3:
		{
			if(player_info[playerid][pd_business] == NO_BUSINESS)
				return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


			new property = player_info[playerid][pd_business];

			if(property >= 100)
			{
				if(fuel_station_info[property - 100][fsd_order_paid] != 0)
					return SendClientMessage(playerid, CGRADD, "Вы не заказывали продукты, либо уже оплатили.");


				if(player_info[playerid][pd_cash] < fuel_station_info[property - 100][fsd_order_cost])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(fuel_station_info[property - 100][fsd_order_cost] <= 0)
					return SendClientMessage(playerid, CGRADD, "Вы не заказывали продуктов.");


				player_info[playerid][pd_cash] -= fuel_station_info[property - 100][fsd_order_cost];


				SendClientMessage(
					playerid,
					0xFF4242AA,
					"Банк: Вы заплатили за %i литров топлива $%i",
					fuel_station_info[property - 100][fsd_order_cost],
					fuel_station_info[property - 100][fsd_order_cost]
				);


				fuel_station_info[property - 100][fsd_order_paid] = 1;

				format(
					string,
					sizeof string,
					"- Диспетчер: %s заказал(а) и оплатил(а) %i л. топлива. Бизнес %s ждёт срочно доставки!",
					PlayerName(playerid),
					fuel_station_info[property - 100][fsd_order_cost],
					fuel_station_info[property - 100][fsd_name]
				);
				SendJobMessage(5, 0xB30000AA, string);
				SendClientMessage(
					playerid,
					CYELLOW,
					"« SMS: Прошу превести топливо к указанному бизнесу, топливо оплачено!. Получатель: Доставка SA"
				);
				SendClientMessage(playerid, -1, "Ваше сообщение было отправлено развозчикам продуктов.");
			}
			else
			{
				if(business_info[property][bd_order_paid] != 0)
					return SendClientMessage(playerid, CGRADD, "Вы не заказывали продукты, либо уже оплатили.");


				if(player_info[playerid][pd_cash] < business_info[property][bd_order_cost])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(business_info[property][bd_order_cost] <= 0)
					return SendClientMessage(playerid, CGRADD, "Вы не заказывали продуктов.");


				player_info[playerid][pd_cash] -= business_info[property][bd_order_cost];


				SendClientMessage(
					playerid,
					0xFF4242AA,
					"Банк: Вы заплатили за %i кг.продуктов $%i",
					business_info[property][bd_order_cost],
					business_info[property][bd_order_cost]
				);


				business_info[property][bd_order_paid] = 1;

				format(
					string,
					sizeof string,
					"- Диспетчер: %s заказал(а) и оплатил(а) %i кг. продуктов. Бизнес %s ждёт срочно доставки!",
					PlayerName(playerid),
					business_info[property][bd_order_cost],
					business_info[property][bd_name]
				);
				SendJobMessage(5, 0xB30000AA, string);
				SendClientMessage(
					playerid,
					CYELLOW,
					"« SMS: Прошу превести продукты к указанному бизнесу, продукты оплачены!. Получатель: Доставка SA"
				);
				SendClientMessage(playerid, -1, "Ваше сообщение было отправлено развозчикам продуктов.");


				return 1;
			}
		}

		case 4:
		{
			if(player_info[playerid][pd_house] == NO_HOUSE)
				return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


			Dialog_Open(
				playerid,
				Dialog:HomeAccountDeposit,
				DIALOG_STYLE_LIST,
				"{30C3F0}Положить на счёт дома:",
				"Другая сумма\n- На час\n- На 5 часов\n- На сутки\n- На 3 суток\n- На неделю\n- На месяц",
				"Перевести",
				BUTTON_CANCEL
			);


			return 1;
		}
	}


	return 1;
}


DialogCreate:BankWithdraw(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BankWithdraw,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Снятие со счёта:",
		"{FFFFFF}Введите сумму, которую вы хотите снять со счёта",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:BankWithdraw(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::atmbank(playerid, "");


	new sum;

	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BankWithdraw);


	sum = strval(inputtext);

	if(player_info[playerid][pd_bank] < sum)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(sum < 1 || sum > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	GivePlayerMoneyAC(playerid, sum);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ОТ БАНКА SA ] ~~~~~~~~~~");
	SendClientMessage(playerid, CBLUE, "Снято со счёта: {FFFFFF}$%i", sum);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Старый баланс: {FFFFFF}$%i", player_info[playerid][pd_bank]);


	player_info[playerid][pd_bank] -= sum;

	SendClientMessage(playerid, CGRADD, "Новый баланс: {FFFFFF}$%i", player_info[playerid][pd_bank]);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");


	return 1;
}


DialogCreate:BankDeposit(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BankDeposit,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Положить на счёт:",
		"{FFFFFF}Введите сумму, которую вы хотите положить на счёт в банк",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:BankDeposit(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::atmbank(playerid, "");


	new sum;

	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BankDeposit);


	sum = strval(inputtext);

	if(player_info[playerid][pd_cash] < sum)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(sum < 1 || sum > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	GivePlayerMoneyAC(playerid, -sum);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ОТ БАНКА SA ] ~~~~~~~~~~");
	SendClientMessage(playerid, CBLUE, "Внесено на счёт: {FFFFFF}$%i", sum);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Старый баланс: {FFFFFF}$%i", player_info[playerid][pd_bank]);


	player_info[playerid][pd_bank] += sum;

	SendClientMessage(playerid, CGRADD, "Новый баланс: {FFFFFF}$%i", player_info[playerid][pd_bank]);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");


	return 1;
}


DialogCreate:AtmMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AtmMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Банкомат:",
		"{11F721}[ 1 ] {FFFFFF}Выдача наличных\n{11F721}[ 2 ] {FFFFFF}Проверить баланс\n{11F721}[ 3 ] {FFFFFF}Оплата сотовой связи\n{11F721}[ 4 ] {FFFFFF}Оплатить коммунальные услуги",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:AtmMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:AtmCashOut);

		case 1:
		{
			new operation_number = 100 + random(899);

			SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ] ~~~~~~~~~~");
			SendClientMessage(playerid, CGRADD, "Номер операции: #%i", operation_number);
			SendClientMessage(playerid, CGRADD, "");
			SendClientMessage(playerid, CGRADD, "Заблокированные средства: 0$");
			SendClientMessage(playerid, CBLUE, "Доступный остаток: {FFFFFF}$%i", player_info[playerid][pd_bank]);
			SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");

			return 1;
		}

		case 3:
		{
			if(player_info[playerid][pd_house] == NO_HOUSE)
				return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


			Dialog_Open(
				playerid,
				Dialog:HomeAccountDeposit,
				DIALOG_STYLE_LIST,
				"{30C3F0}Оплатить коммунальные услуги:",
				"Другая сумма\n- На час\n- На 5 часов\n- На сутки\n- На 3 суток\n- На неделю\n- На месяц",
				"Перевести",
				BUTTON_CANCEL
			);


			return 1;
		}

		case 2:
		{
			Dialog_Open(
				playerid,
				Dialog:AcceptPayments,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Приём платежей:",
				"Введите сумму, которую вы хотите положить на телефон:",
				BUTTON_NEXT,
				BUTTON_BACK
			);
		}
	}


	return 1;
}


DialogCreate:AtmCashOut(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AtmCashOut,
		DIALOG_STYLE_LIST,
		"{30C3F0}Выдача наличных:",
		" - 500$\n - $1000\n - 5000$\n - 10000$\n - 20000$\n - 50000$\n - 100000$",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:AtmCashOut(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new amount;

	if(!response)
		return callcmd::atm(playerid, "");


	switch(listitem)
	{
		case 0:
			amount = 500;

		case 1:
			amount = 1000;

		case 2:
			amount = 5000;

		case 3:
			amount = 10000;

		case 4:
			amount = 20000;

		case 5:
			amount = 50000;

		case 6:
			amount = 100000;
	}


	if(amount > player_info[playerid][pd_bank])
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerMoneyAC(playerid, amount);


	player_info[playerid][pd_bank] = player_info[playerid][pd_bank] - amount;

	new operation_number = 100 + random(899);

	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ] ~~~~~~~~~~");
	SendClientMessage(playerid, CGRADD, "Номер операции: #%i", operation_number);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Cнятие: $%i", amount);
	SendClientMessage(playerid, CBLUE, "Доступный остаток: {FFFFFF}$%i", player_info[playerid][pd_bank]);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");


	return 1;
}


DialogResponse:AcceptPayments(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::atm(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:AcceptPayments,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Приём платежей",
			"Введите сумму, которую вы хотите положить на телефон:",
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 15000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 15000");


	if(player_info[playerid][pd_cash] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(player_info[playerid][pd_phone_balance] >= 5000)
		return SendClientMessage(playerid, CGRADD, "Ваш баланс более 5000$, платёж невозможен.");


	GivePlayerMoneyAC(playerid, -amount);


	player_info[playerid][pd_phone_balance] += amount;


	SendClientMessage(playerid, CYELLOW, "Ваш баланc пополнен на сумму $%i", amount);


	return 1;
}



CMD:transfer(playerid, const params[])
{
	new
		target_id,
		amount,
		hour,
		minute,
		second;

	gettime(hour, minute, second);


	if(GetPlayerVirtualWorld(playerid) != 3)
		return 1;


	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 уровня");


	if(!IsPlayerInRangeOfPoint(playerid, 6.0, 2308.6704, -13.2691, 26.7422))
		return SendClientMessage(playerid, CGRADD, "Вы не в банке.");


	if(sscanf(params, "ui", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /transfer [ID] [Сумма]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(amount > 100000 || amount < 1)
	{
		SendClientMessage(playerid, CGRADD, "Неправильное количество денег");

		return 1;
	}


	if(amount > player_info[playerid][pd_bank])
		return SendClientMessage(playerid, CGRADD, "Недостаточно денег на банковском счету.");


	command_flood_delay[playerid] = gettime() + 3;
	player_info[playerid][pd_bank] -= amount;
	player_info[target_id][pd_bank] += amount;


	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(
		playerid,
		CYELLOW,
		"Вы перевели $%i на счет %s. [Время: %i:%i:%i]",
		amount,
		PlayerName(target_id),
		hour,
		minute,
		second
	);
	SendClientMessage(
		target_id,
		CYELLOW,
		"%s перевел на ваш банковский счёт $%i. [Время: %i:%i:%i]",
		PlayerName(playerid),
		amount,
		hour,
		minute,
		second
	);
	PlayerPlaySound(target_id, 1052, 0.0, 0.0, 0.0);


	return 1;
}


CMD:pay(playerid, const params[])
{
	new
		string[160],
		target_id,
		amount;

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	if(sscanf(params, "ui", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pay [ID] [Сумма]");


	if(amount > 100)
	{
		if(player_info[playerid][pd_level] < 3)
			return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 уровня, чтобы передать 100000$");
	}


	if(amount < 1 || amount > 100000)
		return SendClientMessage(playerid, CGRADD, "Нельзя передать меньше 1$ и больше 100000$");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!IsPlayerNearPlayer(5.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	}


	if(amount > 0 && player_info[playerid][pd_cash] >= amount)
	{
		command_flood_delay[playerid] = gettime() + 3;


		GivePlayerMoneyAC(playerid, -amount);
		GivePlayerMoneyAC(target_id, amount);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		PlayerPlaySound(target_id, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, CGRADD, "Вы передали %s[%i], $%i", PlayerName(target_id), target_id, amount);
		SendClientMessage(target_id, CGREEN, "Вы получили $%i от %s[%i].", amount, PlayerName(playerid), playerid);
		format(string, sizeof string, "достал(a) деньги и передал(a) их %s", PlayerName(target_id));
		SetPlayerChatBubble(playerid, string, CPURPLE, 20.0, 10000);
		ApplyAnimation(playerid, "INT_SHOP", "shop_pay", 4.1, false, false, false, false, 0, SYNC_ALL);


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
}


CMD:atmbank(playerid, const params[])
{
	return Dialog_Show(playerid, Dialog:BankServices);
}


CMD:atm(playerid, const params[])
{
	if(IsPlayerNearAtm(playerid))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
			ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0);


		Dialog_Show(playerid, Dialog:AtmMenu);


		return 1;
	}

	return 1;
}
