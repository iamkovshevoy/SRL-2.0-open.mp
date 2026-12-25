#if defined _srl_faction_mafia_included
	#endinput
#endif
#define _srl_faction_mafia_included

#include <YSI_Coding\y_hooks>

forward BusinessWarTimer();

new mafia_war_place;
new bool:mafia_war_active = false;
new mafia_war_zone;

new mafia_war_player_count[2];



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == lcn_pickup[0])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1126.6689, -2036.9735, 69.8836);
		SetPlayerFacingAngle(playerid, 270.6410);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == lcn_pickup[1])
	{
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 964.5812, -53.1814, 1001.1172);
		SetPlayerFacingAngle(playerid, 91.5276);

		return 1;
	}

	else if(pickupid == russian_mafia_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 1298.6915, -794.2542, 1084.0078);
		SetPlayerFacingAngle(playerid, 349.0933);
		SetPlayerVirtualWorld(playerid, 1);
	}

	else if(pickupid == russian_mafia_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 941.0668, 1733.1764, 8.8516);
		SetPlayerFacingAngle(playerid, 269.4792);
		SetPlayerVirtualWorld(playerid, 0);
	}

	else if(pickupid == yakuza_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 1298.6915, -794.2542, 1084.0078);
		SetPlayerFacingAngle(playerid, 349.0933);
	}

	else if(pickupid == yakuza_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 687.7207, -1275.8671, 13.5579);
		SetPlayerFacingAngle(playerid, 90.5875);

		return 1;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= russian_mafia_vehicles[0])
	{
		if(entered_vehicle <= russian_mafia_vehicles[11])
		{
			if(player_info[playerid][pd_faction] == F_RUSSIAN_MAFIA)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в Русской мафии, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= lcn_vehicles[0])
	{
		if(entered_vehicle <= lcn_vehicles[8])
		{
			if(player_info[playerid][pd_faction] == F_LCN)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в La Cosa Nostra, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= yakuza_vehicles[0])
	{
		if(entered_vehicle <= yakuza_vehicles[7])
		{
			if(player_info[playerid][pd_faction] == F_YAKUZA)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в Yakuza, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}


hook OnSpawnPlace(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_LCN:
			SpawnPlayerAt(playerid, 960.1848, -59.3394, 1001.1172, 358.4666, 3);

		case F_YAKUZA:
			SpawnPlayerAt(playerid, 1265.6555, -793.3563, 1084.0078, 1.5767, 5, 0);

		case F_RUSSIAN_MAFIA:
			SpawnPlayerAt(playerid, 1265.6555, -793.3563, 1084.0078, 1.5767, 5, 1);

		default:
			return 1;
	}

	return Y_HOOKS_BREAK_RETURN_0;
}


public BusinessWarTimer()
{
	new string[300];

	if(business_war_time > 0)
	{
		business_war_time--;

		if(business_war_time == 600)
		{
			mafia_war_player_count[0] = 0;
			mafia_war_player_count[1] = 0;


			format(
				string,
				sizeof string,
				" Осталось 10 минут до окончания войны. Место встречи - ID: %i",
				mafia_war_place
			);
			SendFactionMessage(business_war_attacker, CBLUEE, string);


			if(business_info[captured_business][bd_under_attack] == 1)
				SendFactionMessage(business_info[captured_business][bd_mafia], 0x156391AA, string);
		}


		if(business_war_time == 300)
		{
			mafia_war_player_count[0] = 0;
			mafia_war_player_count[1] = 0;


			format(
				string,
				sizeof string,
				" Осталось 5 минут до окончания войны. Место встречи - ID: %i",
				mafia_war_place
			);
			SendFactionMessage(business_war_attacker, CBLUEE, string);
			SendFactionMessage(business_info[captured_business][bd_mafia], 0x156391AA, string);
		}


		foreach(new i : Player)
		{
			{
				switch(mafia_war_place)
				{
					case 0:
					{
						if(player_info[i][pd_faction] == business_war_attacker)
						{
							if(IsPlayerInSquare(i, 328.755706, 2412.644531, 448.755706, 2564.644531))
								mafia_war_player_count[0] += 1;
						}


						if(business_info[captured_business][bd_under_attack] == 1)
						{
							if(player_info[i][pd_faction] == business_info[captured_business][bd_mafia])
							{
								if(IsPlayerInSquare(i, 328.755706, 2412.644531, 448.755706, 2564.644531))
									mafia_war_player_count[1] += 1;
							}
						}
					}

					case 1:
					{
						if(player_info[i][pd_faction] == business_war_attacker)
						{
							if(IsPlayerInSquare(i, 275.881378, 797.211608, 443.881378, 973.211608))
								mafia_war_player_count[0] += 1;
						}


						if(business_info[captured_business][bd_under_attack] == 1)
						{
							if(player_info[i][pd_faction] == business_info[captured_business][bd_mafia])
							{
								if(IsPlayerInSquare(i, 275.881378, 797.211608, 443.881378, 973.211608))
									mafia_war_player_count[1] += 1;
							}
						}
					}

					case 2:
					{
						if(player_info[i][pd_faction] == business_war_attacker)
						{
							if(IsPlayerInSquare(i, -1959.302978, -1763.315307, -1799.302978, -1595.315307))
								mafia_war_player_count[0] += 1;
						}


						if(business_info[captured_business][bd_under_attack] == 1)
						{
							if(player_info[i][pd_faction] == business_info[captured_business][bd_mafia])
							{
								if(IsPlayerInSquare(i, -1959.302978, -1763.315307, -1799.302978, -1595.315307))
									mafia_war_player_count[1] += 1;
							}
						}
					}
				}
			}
		}
	}


	if(business_war_time == 0)
	{
		if(mafia_war_active)
		{
			if(mafia_war_player_count[1] == mafia_war_player_count[0])
			{
				format(
					string,
					sizeof string,
					"Внимание! Война за бизнес %s продлена еще на 4 минуты.",
					business_info[captured_business][bd_name]
				);
				SendFactionMessage(business_info[captured_business][bd_mafia], CBLUEE, string);


				business_war_time = 240;


				format(
					string,
					sizeof string,
					"Внимание! Война за бизнес %s продлена еще на 4 минуты.",
					business_info[captured_business][bd_name]
				);
				SendFactionMessage(business_war_attacker, CBLUEE, string);


				return 1;
			}

			else if(mafia_war_player_count[1] > mafia_war_player_count[0])
			{
				business_info[captured_business][bd_mafia] = business_info[captured_business][bd_mafia];

				format(
					string,
					sizeof string,
					"Вам удалось отстоять свой бизнес: %s!",
					business_info[captured_business][bd_name]
				);
				SendFactionMessage(business_info[captured_business][bd_mafia], CGREEN, string);


				business_info[captured_business][bd_under_attack] = 0;


				SendFactionMessage(business_war_attacker, CREDD, "Вам не удалось взять под контроль новый бизнес.");


				mafia_war_active = false;


				GangZoneStopFlashForAll(mafia_war_zone);
				GangZoneHideForAll(mafia_war_zone);
				GangZoneShowForAll(mafia_war_zone, CBOX);
				GangZoneDestroy(mafia_war_zone);


				mafia_war_player_count[0] = 0;
				mafia_war_player_count[1] = 0;


				return KillTimer(business_war_timer);
			}

			else
			{
				SendFactionMessage(
					business_info[captured_business][bd_mafia],
					CREDD,
					"Вы потеряли контроль над одним из своих бизнесов."
				);


				business_info[captured_business][bd_mafia] = business_war_attacker;

				format(
					string,
					sizeof string,
					"Вы завоевали новый бизнес: %s",
					business_info[captured_business][bd_name]
				);
				SendFactionMessage(business_war_attacker, CGREEN, string);


				mafia_war_active = false;


				GangZoneStopFlashForAll(mafia_war_zone);
				GangZoneHideForAll(mafia_war_zone);
				GangZoneShowForAll(mafia_war_zone, CBOX);
				GangZoneDestroy(mafia_war_zone);


				mafia_war_player_count[0] = 0;
				mafia_war_player_count[1] = 0;


				return KillTimer(business_war_timer);
			}
		}
	}


	return 1;
}



stock IsPlayerInMafia(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_LCN, F_YAKUZA, F_RUSSIAN_MAFIA:
			return 1;
	}

	return 0;
}


stock GetMafiaName(faction)
{
	new string[30];

	switch(faction)
	{
		case 6:
			format(string, sizeof string, "Yakuza");

		case 14:
			format(string, sizeof string, "Русская мафия");

		case 5:
			format(string, sizeof string, "La Cosa Nostra");
	}

	return string;
}



DialogCreate:MafiaTakeMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MafiaTakeMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Взять деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:MafiaTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::mafmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 500000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 500000");


	switch(player_info[playerid][pd_faction])
	{
		case F_LCN:
		{
			if(mafia_bank_withdrawn[0] == 1)
				return SendClientMessage(playerid, CGRADD, "Снимать деньги с банка мафии, можно 1 раз в 24 часа");


			if(mafia_bank[0] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке мафии нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей мафии: $%i", amount);


			mafia_bank[0] -= amount;


			GivePlayerMoneyAC(playerid, amount);


			mafia_bank_withdrawn[0] = 1;


			return 1;
		}

		case F_YAKUZA:
		{
			if(mafia_bank_withdrawn[1] == 1)
				return SendClientMessage(playerid, CGRADD, "Снимать деньги с банка мафии, можно 1 раз в 24 часа");


			if(mafia_bank[1] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке мафии нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей мафии: $%i", amount);


			mafia_bank[1] -= amount;


			GivePlayerMoneyAC(playerid, amount);


			mafia_bank_withdrawn[1] = 1;


			return 1;
		}

		case F_RUSSIAN_MAFIA:
		{
			if(mafia_bank_withdrawn[2] == 1)
				return SendClientMessage(playerid, CGRADD, "Снимать деньги с банка мафии, можно 1 раз в 24 часа");


			if(mafia_bank[2] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке мафии нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей мафии: $%i", amount);


			mafia_bank[2] -= amount;


			GivePlayerMoneyAC(playerid, amount);


			mafia_bank_withdrawn[2] = 1;


			return 1;
		}
	}


	return 1;
}


DialogCreate:MafiaPutMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MafiaPutMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Положить деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:MafiaPutMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::mafmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	switch(player_info[playerid][pd_faction])
	{
		case F_LCN:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей мафии: $%i", amount);


			mafia_bank[0] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_YAKUZA:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей мафии: $%i", amount);


			mafia_bank[1] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_RUSSIAN_MAFIA:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей мафии: $%i", amount);


			mafia_bank[2] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}
	}


	return 1;
}


DialogCreate:MafiaMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MafiaMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Меню мафии:",
		"{1C93E8}[ 1 ] {FFFFFF}Проверить банк мафии\n{1C93E8}[ 2 ] {FFFFFF}Пополнить банк мафии\n{1C93E8}[ 3 ] {FFFFFF}Снять деньги с банка мафии\n{1C93E8}[ 4 ] {FFFFFF}Проверить склад мафии\n{1C93E8}[ 5 ] {FFFFFF}Дипломатия\n{1C93E8}[ 6 ] {FFFFFF}Крыша",
		BUTTON_NEXT,
		BUTTON_HIDE
	);
}

DialogResponse:MafiaMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_rank] < 5)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			switch(player_info[playerid][pd_faction])
			{
				case F_YAKUZA:
					format(string, sizeof string, "В банке вашей мафии: $%i.", mafia_bank[1]);

				case F_RUSSIAN_MAFIA:
					format(string, sizeof string, "В банке вашей мафии: $%i.", mafia_bank[2]);

				case F_LCN:
					format(string, sizeof string, "В банке вашей мафии: $%i.", mafia_bank[0]);
			}


			SendClientMessage(playerid, CBLUEE, string);
		}

		case 1:
			Dialog_Show(playerid, Dialog:MafiaPutMoney);

		case 2:
		{
			if(player_info[playerid][pd_leader] <= 0)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);


			Dialog_Show(playerid, Dialog:MafiaTakeMoney);


			return 1;
		}

		case 3:
			callcmd::warehouse(playerid, "");

		case 4:
			callcmd::diplomat(playerid, "");

		case 5:
			callcmd::bizlist(playerid, "");
	}


	return 1;
}


DialogResponse:Diplomacy(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::mafmenu(playerid, "");


	if(player_info[playerid][pd_leader] == 0)
		return SendClientMessage(playerid, CGRADD, "Вы не лидер мафии.");


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_leader] == F_LCN || player_info[playerid][pd_leader] == F_RUSSIAN_MAFIA)
			{
				switch(mafia_diplomacy[0])
				{
					case 0:
						mafia_diplomacy[0] = 1;

					case 1:
						mafia_diplomacy[0] = 0;
				}


				callcmd::diplomat(playerid, "");
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не лидер LCN/RM.");
		}

		case 1:
		{
			if(player_info[playerid][pd_leader] == F_YAKUZA || player_info[playerid][pd_leader] == F_RUSSIAN_MAFIA)
			{
				switch(mafia_diplomacy[1])
				{
					case 0:
						mafia_diplomacy[1] = 1;

					case 1:
						mafia_diplomacy[1] = 0;
				}


				callcmd::diplomat(playerid, "");
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не лидер Yakuza/RM.");
		}

		case 2:
		{
			if(player_info[playerid][pd_leader] == F_YAKUZA || player_info[playerid][pd_leader] == F_LCN)
			{
				switch(mafia_diplomacy[2])
				{
					case 0:
						mafia_diplomacy[2] = 1;

					case 1:
						mafia_diplomacy[2] = 0;
				}


				callcmd::diplomat(playerid, "");
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не лидер Yakuza/LCN.");
		}
	}


	return 1;
}


DialogCreate:TransmitBiz(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TransmitBiz,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Передача бизнеса:",
		"{FFFFFF}Введите название мафии, которой хотите передать бизнес.\n\nДоступные названия:\n- Русская мафия\n- Якудза\n- LCN",
		"Передать",
		BUTTON_CANCEL
	);
}

DialogResponse:TransmitBiz(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TransmitBiz);


	if(strcmp(inputtext, "Русская мафия", true) == 0)
	{
		for(new h = 0; h < sizeof business_info; h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
			{
				if(business_info[h][bd_mafia] == 14)
					return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит Русской мафии");


				Dialog_Message(
					playerid,
					"{30C3F0}Передача бизнеса:",
					"{FFFFFF}Бизнес был успешно передан Русской мафии",
					BUTTON_OK
				);


				business_info[h][bd_mafia] = 14;


				return 1;
			}
		}
	}

	else if(strcmp(inputtext, "Якудза", true) == 0)
	{
		for(new h = 0; h < sizeof business_info; h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
			{
				if(business_info[h][bd_mafia] == 6)
					return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит Якудза");


				Dialog_Message(
					playerid,
					"{30C3F0}Передача бизнеса:",
					"{FFFFFF}Бизнес был успешно передан Якудза",
					BUTTON_OK
				);


				business_info[h][bd_mafia] = 6;


				return 1;
			}
		}
	}

	else if(strcmp(inputtext, "LCN", true) == 0)
	{
		for(new h = 0; h < sizeof business_info; h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
			{
				if(business_info[h][bd_mafia] == 5)
					return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит LCN");


				Dialog_Message(
					playerid,
					"{30C3F0}Передача бизнеса:",
					"{FFFFFF}Бизнес был успешно передан LCN",
					BUTTON_OK
				);


				business_info[h][bd_mafia] = 5;


				return 1;
			}
		}
	}

	else
		return SendClientMessage(playerid, CGRADD, "Ошибка! Неверное название мафии");


	return 1;
}



CMD:mafiawar(playerid, const params[])
{
	new string[160];

	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(player_info[playerid][pd_rank] < 8)
		return SendClientMessage(playerid, CGRADD, "Захват возможен с 8 ранга");


	if(mafia_war_active)
		return SendClientMessage(playerid, CGRADD, "Война уже начата.");


	if(mafia_war_blocked)
		return SendClientMessage(playerid, CGRADD, "Война невозможна в этом часу.");


	if(sscanf(params, "i", mafia_war_place))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mafiawar [ID места, 0,1,2]");


	if(mafia_war_place < 0 || mafia_war_place > 2)
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mafiawar [ID места, 0,1,2]");


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
			continue;


		if(business_info[h][bd_mafia] == player_info[playerid][pd_faction])
			continue;


		if(business_info[h][bd_owned] == 0)
			return SendClientMessage(playerid, CGRADD, "Данный бизнес на продаже");


		if(captured_business == h)
			return SendClientMessage(playerid, CGRADD, "За этот бизнес уже была война в этом часу");


		if(business_info[h][bd_mafia] == player_info[playerid][pd_faction])
			return SendClientMessage(playerid, CGRADD, "Бизнес принадлежит членам вашей мафии.");


		if(business_info[h][bd_mafia] == 0)
		{
			business_info[h][bd_mafia] = player_info[playerid][pd_faction];

			format(
				string,
				sizeof string,
				"%s взял(a) под контроль бизнес: %s",
				PlayerName(playerid),
				business_info[h][bd_name]
			);
			SendFactionMessage(player_info[playerid][pd_faction], 0x156391AA, string);

			return 1;
		}


		if(business_info[h][bd_mafia] != 0)
		{
			format(
				string,
				sizeof string,
				"Вы набили стрелу %s за бизнес %s. Место проведения стрелы: ID %i. Встреча через 20 минут.",
				GetMafiaName(business_info[h][bd_mafia]),
				business_info[h][bd_name],
				mafia_war_place
			);
			SendFactionMessage(player_info[playerid][pd_faction], CBLUEE, string);
			format(
				string,
				sizeof string,
				"Внимание! %s набила вам стрелу за бизнес %s. Место проведения стрелы: ID %i. Встреча через 20 минут.",
				GetMafiaName(player_info[playerid][pd_faction]),
				business_info[h][bd_name],
				mafia_war_place
			);
			SendFactionMessage(business_info[h][bd_mafia], CBLUEE, string);


			business_info[h][bd_under_attack] = 1;
			captured_business = h;
			business_war_time = 1200;
			business_war_attacker = player_info[playerid][pd_faction];
			mafia_war_player_count[0] = 0;
			mafia_war_player_count[1] = 0;
			business_war_timer = SetTimer("BusinessWarTimer", 1000, true);
			mafia_war_active = true;
			mafia_war_blocked = true;


			switch(mafia_war_place)
			{
				case 0:
					mafia_war_zone = GangZoneCreate(328.755706, 2412.644531, 448.755706, 2564.644531);

				case 1:
					mafia_war_zone = GangZoneCreate(275.881378, 797.211608, 443.881378, 973.211608);

				case 2:
					mafia_war_zone = GangZoneCreate(-1959.302978, -1763.315307, -1799.302978, -1595.315307);
			}


			GangZoneShowForAll(mafia_war_zone, CBOX);
			GangZoneFlashForAll(mafia_war_zone, CREDD);
		}
	}


	return 1;
}


CMD:bizlist(playerid, const params[])
{
	new string[160];

	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new business_count;

	SendClientMessage(playerid, CYELLOW, "Завоёванные бизнесы:");


	for(new h = 0; h < sizeof business_info; h++)
	{
		switch(player_info[playerid][pd_faction])
		{
			case 6:
			{
				format(string, sizeof string, "");


				if(business_info[h][bd_mafia] == 6)
				{
					business_count++;

					format(string, sizeof string, "%i. %s", business_count, business_info[h][bd_name]);
				}


				if(strlen(string) > 1)
					SendClientMessage(playerid, -1, string);
			}

			case 5:
			{
				format(string, sizeof string, "");


				if(business_info[h][bd_mafia] == 5)
				{
					business_count++;

					format(string, sizeof string, "%i. %s", business_count, business_info[h][bd_name]);
				}


				if(strlen(string) > 1)
					SendClientMessage(playerid, -1, string);
			}

			case 14:
			{
				format(string, sizeof string, "");


				if(business_info[h][bd_mafia] == 14)
				{
					business_count++;

					format(string, sizeof string, "%i. %s", business_count, business_info[h][bd_name]);
				}


				if(strlen(string) > 1)
					SendClientMessage(playerid, -1, string);
			}
		}
	}


	return 1;
}


CMD:mafmenu(playerid, const params[])
{
	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии.");


	Dialog_Show(playerid, Dialog:MafiaMenu);


	return 1;
}


CMD:transmit(playerid, const params[])
{
	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");


	if(player_info[playerid][pd_rank] < 9)
		return SendClientMessage(playerid, CGRADD, "Вы не лидер / заместитель в мафии");


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
		{
			if(business_info[h][bd_owned] == 0)
				return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);


			if(business_info[h][bd_mafia] != player_info[playerid][pd_faction])
				return SendClientMessage(playerid, CGRADD, "Данный бизнес не принадлежит вашей мафии");


			Dialog_Show(playerid, Dialog:TransmitBiz);


			return 1;
		}
	}


	return 1;
}


CMD:diplomat(playerid, const params[])
{
	new string[400];

	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");


	new
		text[30],
		text1[30],
		text2[30];

	switch(mafia_diplomacy[0])
	{
		case 0:
			text = "{F70A0A}война";

		case 1:
			text = "{12F70A}cоюз";
	}


	switch(mafia_diplomacy[1])
	{
		case 0:
			text1 = "{F70A0A}война";

		case 1:
			text1 = "{12F70A}cоюз";
	}


	switch(mafia_diplomacy[2])
	{
		case 0:
			text2 = "{F70A0A}война";

		case 1:
			text2 = "{12F70A}cоюз";
	}


	format(
		string,
		sizeof string,
		"Русская мафия и LCN:\t\t%s\nРусская мафия и Якудза:\t%s\nLCN и Якудза:\t\t\t%s",
		text,
		text1,
		text2
	);
	Dialog_Open(playerid, Dialog:Diplomacy, DIALOG_STYLE_LIST, "{30C3F0}Дипломатия:", string, BUTTON_OK, BUTTON_BACK);


	return 1;
}


CMD:tie(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 ранга");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /tie [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(tied_state[target_id] > 0)
		return SendClientMessage(playerid, CGRADD, "Человек уже связан.");


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	new car = GetPlayerVehicleID(playerid);

	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, "Нельзя связать самого себя.");


	if(player_info[target_id][pd_faction] == player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Нельзя связать члена вашей мафии");


	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsPlayerInVehicle(target_id, car))
	{
		SendClientMessage(target_id, CBLUEE, "%s связал вас", PlayerName(playerid));
		format(string, sizeof string, "%s связал %s", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		TogglePlayerControllable(target_id, false);


		tied_state[target_id] = 1;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Человек не в машине.");
}


CMD:ungag(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] == F_LCN || player_info[playerid][pd_faction] == F_YAKUZA || player_info[playerid][pd_faction] == F_RUSSIAN_MAFIA || player_info[playerid][pd_faction] == F_FBI)
	{
		if(player_info[playerid][pd_rank] < 3)
			return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 ранга");


		if(sscanf(params, "u", target_id))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ungag [ID]");


		if(!IsPlayerConnected(target_id))
			return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


		if(!gagged[target_id])
			return SendClientMessage(playerid, CGRADD, "У него/неё нет кляпа");


		if(!IsPlayerNearPlayer(8.0, playerid, target_id))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		SendClientMessage(target_id, CBLUEE, "%s вытащил у вас кляп", PlayerName(playerid));


		gagged[target_id] = false;


		format(string, sizeof string, "%s вытащил кляп у %s", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}


CMD:gag(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInMafia(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 ранга");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gag [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(gagged[target_id])
		return SendClientMessage(playerid, CGRADD, "У него/неё уже вставлен кляп");


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!IsPlayerInAnyVehicle(target_id))
		return SendClientMessage(playerid, CGRADD, "Человек должен быть в машине.");


	if(player_info[target_id][pd_faction] == player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Нельзя вставить кляп члену вашей мафии");


	SendClientMessage(target_id, CBLUEE, "%s вставил вам кляп в рот", PlayerName(playerid));


	gagged[target_id] = true;


	format(string, sizeof string, "%s вставил кляп в рот %s'у", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:untie(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] == F_FBI || player_info[playerid][pd_faction] == F_YAKUZA || player_info[playerid][pd_faction] == F_LCN || player_info[playerid][pd_faction] == F_RUSSIAN_MAFIA)
	{
		if(player_info[playerid][pd_rank] < 3)
			return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 ранга");


		if(sscanf(params, "u", target_id))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /untie [ID]");


		if(!IsPlayerConnected(target_id))
			return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


		if(!IsPlayerNearPlayer(8.0, playerid, target_id))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(target_id == playerid)
			return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


		if(tied_state[target_id])
		{
			SendClientMessage(target_id, CBLUEE, "Вы были развязаны %s.", PlayerName(playerid));
			format(string, sizeof string, "%s развязал %s", PlayerName(playerid), PlayerName(target_id));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
			TogglePlayerControllable(target_id, true);


			tied_state[target_id] = 0;


			return 1;
		}
		else
			return SendClientMessage(playerid, CGRADD, "Этот человек не связан.");
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}
