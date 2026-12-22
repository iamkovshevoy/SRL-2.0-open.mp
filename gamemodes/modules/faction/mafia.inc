/*
	SRL - faction/mafia
	Мафии: бизнес-войны, дипломатия, вымогательство
*/
#if defined _srl_faction_mafia_included
	#endinput
#endif
#define _srl_faction_mafia_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_MafiaWarPlace;
new bool: g_MafiaWarActive = false;
new g_MafiaWarZone;
//==============================================================================
new g_MafiaWarPlayerCount[2];

//Public 20
forward BusinessWarTimer();

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_LcnPickup[0]) //Пикап внутри LCN
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1126.6689,-2036.9735,69.8836);
		SetPlayerFacingAngle(playerid, 270.6410);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_LcnPickup[1]) //Пикап снаружи LCN
	{
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid,964.5812,-53.1814,1001.1172);
		SetPlayerFacingAngle(playerid, 91.5276);
		return true;
	}
	else if(pickupid == g_RussianMafiaPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid,1298.6915,-794.2542,1084.0078);
		SetPlayerFacingAngle(playerid, 349.0933);
		SetPlayerVirtualWorld(playerid, 1);
	}
	else if(pickupid == g_RussianMafiaPickup[0]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,941.0668,1733.1764,8.8516);
		SetPlayerFacingAngle(playerid, 269.4792);
		SetPlayerVirtualWorld(playerid,0);
	}
	else if(pickupid == g_YakuzaPickup[0]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid,1298.6915,-794.2542,1084.0078);
		SetPlayerFacingAngle(playerid, 349.0933);
	}
	else if(pickupid == g_YakuzaPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,687.7207,-1275.8671,13.5579);
		SetPlayerFacingAngle(playerid, 90.5875);
		return true;
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------------[RM Cars]--------------------------------------
	if(enteredVehicle >= g_RussianMafiaVehicles[0] && enteredVehicle <= g_RussianMafiaVehicles[11])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_RUSSIAN_MAFIA) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Русской мафии, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//---------------------------------------[La Cosa Nostra Cars]----------------------------------------
	if(enteredVehicle >= g_LcnVehicles[0] && enteredVehicle <= g_LcnVehicles[8])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LCN) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в La Cosa Nostra, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//------------------------------------[Yakuza Cars]--------------------------------
	if(enteredVehicle >= g_YakuzaVehicles[0] && enteredVehicle <= g_YakuzaVehicles[7])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_YAKUZA) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Yakuza, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnSpawnPlace(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_LCN: SpawnPlayerAt(playerid, 960.1848,-59.3394,1001.1172, 358.4666, 3);
		case F_YAKUZA: SpawnPlayerAt(playerid, 1265.6555,-793.3563,1084.0078, 1.5767, 5, 0);
		case F_RUSSIAN_MAFIA: SpawnPlayerAt(playerid, 1265.6555,-793.3563,1084.0078, 1.5767, 5, 1);
		default: return 1;
	}
	return Y_HOOKS_BREAK_RETURN_0;
}

DialogCreate:MafiaTakeMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:MafiaTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Взять деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:MafiaTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::mafmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 500000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 500000");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_LCN:
			{
				if(g_MafiaBankWithdrawn[0] == 1) return SendClientMessage(playerid,CGRADD,"Снимать деньги с банка мафии, можно 1 раз в 24 часа");
				if(g_MafiaBank[0] < amount) return SendClientMessage(playerid,CGRADD,"В банке мафии нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей мафии: $%i",amount);
				g_MafiaBank[0] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				g_MafiaBankWithdrawn[0] = 1;//лкн
				return true;
			}
		case F_YAKUZA:
			{
				if(g_MafiaBankWithdrawn[1] == 1) return SendClientMessage(playerid,CGRADD,"Снимать деньги с банка мафии, можно 1 раз в 24 часа");
				if(g_MafiaBank[1] < amount) return SendClientMessage(playerid,CGRADD,"В банке мафии нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей мафии: $%i",amount);
				g_MafiaBank[1] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				g_MafiaBankWithdrawn[1] = 1;//ян
				return true;
			}
		case F_RUSSIAN_MAFIA:
			{
				if(g_MafiaBankWithdrawn[2] == 1) return SendClientMessage(playerid,CGRADD,"Снимать деньги с банка мафии, можно 1 раз в 24 часа");
				if(g_MafiaBank[2] < amount) return SendClientMessage(playerid,CGRADD,"В банке мафии нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей мафии: $%i",amount);
				g_MafiaBank[2] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				g_MafiaBankWithdrawn[2] = 1;//рм
				return true;
			}
	}
	return true;
}

DialogCreate:MafiaPutMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:MafiaPutMoney, DIALOG_STYLE_INPUT, "{30C3F0}Положить деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:MafiaPutMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::mafmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_LCN:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей мафии: $%i",amount);
				g_MafiaBank[0] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_YAKUZA:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей мафии: $%i",amount);
				g_MafiaBank[1] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_RUSSIAN_MAFIA:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей мафии: $%i",amount);
				g_MafiaBank[2] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
	}
	return true;
}

DialogCreate:MafiaMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:MafiaMenu, DIALOG_STYLE_LIST, "{30C3F0}Меню мафии:",
		"{1C93E8}[ 1 ] {FFFFFF}Проверить банк мафии\n{1C93E8}[ 2 ] {FFFFFF}Пополнить банк мафии\n{1C93E8}[ 3 ] {FFFFFF}Снять деньги с банка мафии\n{1C93E8}[ 4 ] {FFFFFF}Проверить склад мафии\n{1C93E8}[ 5 ] {FFFFFF}Дипломатия\n{1C93E8}[ 6 ] {FFFFFF}Крыша",
		BUTTON_NEXT, BUTTON_HIDE);
}

DialogResponse:MafiaMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
				{
					case F_YAKUZA: format(string, sizeof(string), "В банке вашей мафии: $%i.", g_MafiaBank[1]);//Якудза
					case F_RUSSIAN_MAFIA: format(string, sizeof(string), "В банке вашей мафии: $%i.", g_MafiaBank[2]);//rm
					case F_LCN: format(string, sizeof(string), "В банке вашей мафии: $%i.", g_MafiaBank[0]);//La Cosa Nostra
				}
				SendClientMessage(playerid, CBLUEE, string);
			}
		case 1: Dialog_Show(playerid, Dialog:MafiaPutMoney);
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] <= 0) return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);
				Dialog_Show(playerid, Dialog:MafiaTakeMoney);
				return true;
			}
		case 3: callcmd::warehouse(playerid, "");
		case 4: callcmd::diplomat(playerid, "");
		case 5: callcmd::bizlist(playerid, "");
	}
	return true;
}

DialogResponse:Diplomacy(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::mafmenu(playerid, "");
	if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == 0) return SendClientMessage(playerid,CGRADD, "Вы не лидер мафии.");
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_LCN || g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_RUSSIAN_MAFIA)
				{
					switch(g_MafiaDiplomacy[0])
					{
						case 0: g_MafiaDiplomacy[0] = 1;
						case 1: g_MafiaDiplomacy[0] = 0;
					}
					callcmd::diplomat(playerid, "");
				}
				else return SendClientMessage(playerid, CGRADD, "Вы не лидер LCN/RM.");
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_YAKUZA || g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_RUSSIAN_MAFIA)
				{
					switch(g_MafiaDiplomacy[1])
					{
						case 0: g_MafiaDiplomacy[1] = 1;
						case 1: g_MafiaDiplomacy[1] = 0;
					}
					callcmd::diplomat(playerid, "");
				}
				else return SendClientMessage(playerid, CGRADD, "Вы не лидер Yakuza/RM.");
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_YAKUZA || g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_LCN)
				{
					switch(g_MafiaDiplomacy[2])
					{
						case 0: g_MafiaDiplomacy[2] = 1;
						case 1: g_MafiaDiplomacy[2] = 0;
					}
					callcmd::diplomat(playerid, "");
				}
				else return SendClientMessage(playerid, CGRADD, "Вы не лидер Yakuza/LCN.");
			}
	}
	return true;
}

DialogCreate:TransmitBiz(playerid)
{
	return Dialog_Open(playerid, Dialog:TransmitBiz, DIALOG_STYLE_INPUT, "{30C3F0}Передача бизнеса:",
		"{FFFFFF}Введите название мафии, которой хотите передать бизнес.\n\nДоступные названия:\n- Русская мафия\n- Якудза\n- LCN",
		"Передать", BUTTON_CANCEL);
}

DialogResponse:TransmitBiz(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TransmitBiz);
	if(strcmp(inputtext, "Русская мафия", true) == 0)
	{
		for(new h = 0; h < sizeof(g_BusinessInfo); h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]))
			{
				if(g_BusinessInfo[h][E_BUSINESS_MAFIA] == 14) return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит Русской мафии");
				Dialog_Message(playerid, "{30C3F0}Передача бизнеса:", "{FFFFFF}Бизнес был успешно передан Русской мафии", BUTTON_OK);
				g_BusinessInfo[h][E_BUSINESS_MAFIA] = 14;
				return true;
			}
		}
	}
	else if(strcmp(inputtext, "Якудза", true) == 0)
	{
		for(new h = 0; h < sizeof(g_BusinessInfo); h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]))
			{
				if(g_BusinessInfo[h][E_BUSINESS_MAFIA] == 6) return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит Якудза");
				Dialog_Message(playerid, "{30C3F0}Передача бизнеса:", "{FFFFFF}Бизнес был успешно передан Якудза", BUTTON_OK);
				g_BusinessInfo[h][E_BUSINESS_MAFIA] = 6;
				return true;
			}
		}
	}
	else if(strcmp(inputtext, "LCN", true) == 0)
	{
		for(new h = 0; h < sizeof(g_BusinessInfo); h++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 20.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]))
			{
				if(g_BusinessInfo[h][E_BUSINESS_MAFIA] == 5) return SendClientMessage(playerid, CGRADD, "Данный бизнес уже принадлежит LCN");
				Dialog_Message(playerid, "{30C3F0}Передача бизнеса:", "{FFFFFF}Бизнес был успешно передан LCN", BUTTON_OK);
				g_BusinessInfo[h][E_BUSINESS_MAFIA] = 5;
				return true;
			}
		}
	}
	else return SendClientMessage(playerid, CGRADD, "Ошибка! Неверное название мафии");
	return true;
}

public BusinessWarTimer()
{
	new string[300];
	if(g_BusinessWarTime > 0)
	{
		g_BusinessWarTime --;
		if(g_BusinessWarTime == 600)
		{
			g_MafiaWarPlayerCount[0] = 0;
			g_MafiaWarPlayerCount[1] = 0;
			format(string,sizeof(string)," Осталось 10 минут до окончания войны. Место встречи - ID: %i",g_MafiaWarPlace);
			SendFactionMessage(g_BusinessWarAttacker,CBLUEE,string);
			if(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_UNDER_ATTACK] == 1)
			{
				SendFactionMessage(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA],0x156391AA,string);
			}
		}
		if(g_BusinessWarTime == 300)
		{
			g_MafiaWarPlayerCount[0] = 0;
			g_MafiaWarPlayerCount[1] = 0;
			format(string,sizeof(string)," Осталось 5 минут до окончания войны. Место встречи - ID: %i",g_MafiaWarPlace);
			SendFactionMessage(g_BusinessWarAttacker,CBLUEE,string);
			SendFactionMessage(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA],0x156391AA,string);
		}
		foreach (new i : Player)
		{
			//if(gPlayerAccount[i] == true)
			{
				switch(g_MafiaWarPlace)
				{
					case 0:
						{
							if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessWarAttacker)
							{
								if(IsPlayerInSquare(i,328.755706, 2412.644531, 448.755706, 2564.644531)) {  g_MafiaWarPlayerCount[0] +=1;  }
							}
							if(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_UNDER_ATTACK] == 1)
							{
								if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA])
								{
									if(IsPlayerInSquare(i,328.755706, 2412.644531, 448.755706, 2564.644531)) { g_MafiaWarPlayerCount[1] +=1; }
								}
							}
						}
					case 1:
						{
							if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessWarAttacker)
							{
								if(IsPlayerInSquare(i,275.881378, 797.211608, 443.881378, 973.211608)) { g_MafiaWarPlayerCount[0] +=1;  }
							}
							if(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_UNDER_ATTACK] == 1)
							{
								if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA])
								{
									if(IsPlayerInSquare(i,275.881378, 797.211608, 443.881378, 973.211608)) { g_MafiaWarPlayerCount[1] +=1; }
								}
							}
						}
					case 2:
						{
							if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessWarAttacker)
							{
								if(IsPlayerInSquare(i,-1959.302978, -1763.315307, -1799.302978, -1595.315307)) { g_MafiaWarPlayerCount[0] +=1;   }
							}
							if(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_UNDER_ATTACK] == 1)
							{
								if(g_PlayerInfo[i][E_PLAYER_FACTION] == g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA])
								{
									if(IsPlayerInSquare(i,-1959.302978, -1763.315307, -1799.302978, -1595.315307)) { g_MafiaWarPlayerCount[1] +=1; }
								}
							}
						}
				}
			}
		}
	}
	if(g_BusinessWarTime == 0 && g_MafiaWarActive == true)
	{
		if(g_MafiaWarPlayerCount[1] == g_MafiaWarPlayerCount[0])
		{
			format(string,sizeof(string),"Внимание! Война за бизнес %s продлена еще на 4 минуты.",g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_NAME]);
			SendFactionMessage(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA],CBLUEE,string);
			g_BusinessWarTime = 240;
			format(string,sizeof(string),"Внимание! Война за бизнес %s продлена еще на 4 минуты.",g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_NAME]);
			SendFactionMessage(g_BusinessWarAttacker,CBLUEE,string);
			return true;
		}
		else if(g_MafiaWarPlayerCount[1] > g_MafiaWarPlayerCount[0])
		{
			g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA] = g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA];
			format(string,sizeof(string),"Вам удалось отстоять свой бизнес: %s!",g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_NAME]);
			SendFactionMessage(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA],CGREEN,string);
			g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_UNDER_ATTACK] = 0;
			SendFactionMessage(g_BusinessWarAttacker,CREDD,"Вам не удалось взять под контроль новый бизнес.");
			g_MafiaWarActive = false;
			GangZoneStopFlashForAll(g_MafiaWarZone);
			GangZoneHideForAll(g_MafiaWarZone);
			GangZoneShowForAll(g_MafiaWarZone,CBOX);
			GangZoneDestroy(g_MafiaWarZone);
			g_MafiaWarPlayerCount[0] = 0;
			g_MafiaWarPlayerCount[1] = 0;
			return KillTimer(g_BusinessWarTimer);
		}
		else
		{
			SendFactionMessage(g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA],CREDD,"Вы потеряли контроль над одним из своих бизнесов.");
			g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_MAFIA] = g_BusinessWarAttacker;
			format(string,sizeof(string),"Вы завоевали новый бизнес: %s",g_BusinessInfo[g_CapturedBusiness][E_BUSINESS_NAME]);
			SendFactionMessage(g_BusinessWarAttacker,CGREEN,string);
			g_MafiaWarActive = false;
			GangZoneStopFlashForAll(g_MafiaWarZone);
			GangZoneHideForAll(g_MafiaWarZone);
			GangZoneShowForAll(g_MafiaWarZone,CBOX);
			GangZoneDestroy(g_MafiaWarZone);
			g_MafiaWarPlayerCount[0] = 0;
			g_MafiaWarPlayerCount[1] = 0;
			return KillTimer(g_BusinessWarTimer);
		}
	}
	return true;
}

CMD:mafiawar(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NO_ACCESS);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return SendClientMessage(playerid,CGRADD,"Захват возможен с 8 ранга");
	if(g_MafiaWarActive == true) return SendClientMessage(playerid, CGRADD, "Война уже начата.");
	if(g_MafiaWarBlocked == true) return SendClientMessage(playerid, CGRADD, "Война невозможна в этом часу.");
	if(sscanf(params, "i", g_MafiaWarPlace)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mafiawar [ID места, 0,1,2]");
	if(g_MafiaWarPlace < 0 || g_MafiaWarPlace > 2) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mafiawar [ID места, 0,1,2]");
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]) && g_BusinessInfo[h][E_BUSINESS_MAFIA] != g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			if(g_BusinessInfo[h][E_BUSINESS_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Данный бизнес на продаже");
			if(g_CapturedBusiness == h) return SendClientMessage(playerid, CGRADD, "За этот бизнес уже была война в этом часу");
			if(g_BusinessInfo[h][E_BUSINESS_MAFIA] == g_PlayerInfo[playerid][E_PLAYER_FACTION]) return SendClientMessage(playerid, CGRADD, "Бизнес принадлежит членам вашей мафии.");
			if(g_BusinessInfo[h][E_BUSINESS_MAFIA] == 0)
			{
				g_BusinessInfo[h][E_BUSINESS_MAFIA] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
				format(string,sizeof(string),"%s взял(a) под контроль бизнес: %s",PLAYER_NAME(playerid),g_BusinessInfo[h][E_BUSINESS_NAME]);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION],0x156391AA,string);
				return true;
			}
			if(g_BusinessInfo[h][E_BUSINESS_MAFIA] != 0)
			{
				format(string,sizeof(string),"Вы набили стрелу %s за бизнес %s. Место проведения стрелы: ID %i. Встреча через 20 минут.",GetMafiaName(g_BusinessInfo[h][E_BUSINESS_MAFIA]),g_BusinessInfo[h][E_BUSINESS_NAME],g_MafiaWarPlace);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION],CBLUEE,string);
				format(string,sizeof(string),"Внимание! %s набила вам стрелу за бизнес %s. Место проведения стрелы: ID %i. Встреча через 20 минут.",GetMafiaName(g_PlayerInfo[playerid][E_PLAYER_FACTION]),g_BusinessInfo[h][E_BUSINESS_NAME],g_MafiaWarPlace);
				SendFactionMessage(g_BusinessInfo[h][E_BUSINESS_MAFIA],CBLUEE,string);
				g_BusinessInfo[h][E_BUSINESS_UNDER_ATTACK] = 1;
				g_CapturedBusiness = h;
				g_BusinessWarTime = 1200;// Время до завоевания!
				g_BusinessWarAttacker = g_PlayerInfo[playerid][E_PLAYER_FACTION];
				g_MafiaWarPlayerCount[0] = 0;
				g_MafiaWarPlayerCount[1] = 0;
				g_BusinessWarTimer = SetTimer("BusinessWarTimer",1000,true);
				g_MafiaWarActive = true;
				g_MafiaWarBlocked = true;
				switch(g_MafiaWarPlace)
				{
					case 0: g_MafiaWarZone = GangZoneCreate(328.755706, 2412.644531, 448.755706, 2564.644531);
					case 1: g_MafiaWarZone = GangZoneCreate(275.881378, 797.211608, 443.881378, 973.211608);
					case 2: g_MafiaWarZone = GangZoneCreate(-1959.302978, -1763.315307, -1799.302978, -1595.315307);
				}
				GangZoneShowForAll(g_MafiaWarZone, CBOX);
				GangZoneFlashForAll(g_MafiaWarZone,CREDD);
			}
		}
	}
	return true;
}

CMD:bizlist(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NO_ACCESS);
	new businessCount;
	SendClientMessage(playerid, CYELLOW, "Завоёванные бизнесы:");
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 6:
				{
					format(string, sizeof(string), "");
					if (g_BusinessInfo[h][E_BUSINESS_MAFIA] == 6) { businessCount ++; format(string, sizeof(string), "%i. %s",businessCount,g_BusinessInfo[h][E_BUSINESS_NAME]); }
					if (strlen(string) > 1) SendClientMessage(playerid, -1, string);
				}
			case 5:
				{
					format(string, sizeof(string), "");
					if (g_BusinessInfo[h][E_BUSINESS_MAFIA] == 5) { businessCount ++; format(string, sizeof(string), "%i. %s",businessCount,g_BusinessInfo[h][E_BUSINESS_NAME]); }
					if (strlen(string) > 1) SendClientMessage(playerid, -1, string);
				}
			case 14:
				{
					format(string, sizeof(string), "");
					if (g_BusinessInfo[h][E_BUSINESS_MAFIA] == 14) { businessCount ++; format(string, sizeof(string), "%i. %s",businessCount,g_BusinessInfo[h][E_BUSINESS_NAME]); }
					if (strlen(string) > 1) SendClientMessage(playerid, -1, string);
				}
		}
	}
	return true;
}

CMD:mafmenu(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInMafia(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии.");
	Dialog_Show(playerid, Dialog:MafiaMenu);
	return true;
}

CMD:transmit(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 9) return SendClientMessage(playerid, CGRADD, "Вы не лидер / заместитель в мафии");
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]))
		{
			if(g_BusinessInfo[h][E_BUSINESS_OWNED] == 0) return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
			if(g_BusinessInfo[h][E_BUSINESS_MAFIA] !=g_PlayerInfo[playerid][E_PLAYER_FACTION]) return SendClientMessage(playerid, CGRADD, "Данный бизнес не принадлежит вашей мафии");
			Dialog_Show(playerid, Dialog:TransmitBiz);
			return true;
		}
	}
	return true;
}

CMD:diplomat(playerid, const params[]) // audit pawn.cmd
{
	new string[400];
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");
	new text[30],text1[30],text2[30];
	switch(g_MafiaDiplomacy[0])
	{
		case 0: text = "{F70A0A}война";
		case 1: text = "{12F70A}cоюз";
	}
	switch(g_MafiaDiplomacy[1])
	{
		case 0: text1 = "{F70A0A}война";
		case 1: text1 = "{12F70A}cоюз";
	}
	switch(g_MafiaDiplomacy[2])
	{
		case 0: text2 = "{F70A0A}война";
		case 1: text2 = "{12F70A}cоюз";
	}
	format(string, sizeof(string), "Русская мафия и LCN:\t\t%s\nРусская мафия и Якудза:\t%s\nLCN и Якудза:\t\t\t%s",text,text1,text2);
	Dialog_Open(playerid, Dialog:Diplomacy, DIALOG_STYLE_LIST, "{30C3F0}Дипломатия:", string, BUTTON_OK, BUTTON_BACK);
	return true;
}

CMD:tie(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid, CGRADD,"Вы должны быть 3 ранга");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /tie [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_TiedState[targetId] > 0) return       SendClientMessage(playerid, CGRADD, "Человек уже связан.");
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	new car = GetPlayerVehicleID(playerid);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, "Нельзя связать самого себя.");
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == g_PlayerInfo[playerid][E_PLAYER_FACTION]) return   SendClientMessage(playerid, CGRADD,"Нельзя связать члена вашей мафии");
	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER && IsPlayerInVehicle(targetId, car))
	{
		SendClientMessage(targetId, CBLUEE, "%s связал вас",PLAYER_NAME(playerid));
		format(string, sizeof(string), "%s связал %s",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		TogglePlayerControllable(targetId, false);
		g_TiedState[targetId] = 1;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Человек не в машине.");
}

CMD:ungag(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LCN || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_YAKUZA || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_RUSSIAN_MAFIA || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return    SendClientMessage(playerid, CGRADD,"Вы должны быть 3 ранга");
		if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ungag [ID]");
		if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
		if(!g_Gagged[targetId] ) return   SendClientMessage(playerid, CGRADD, "У него/неё нет кляпа");
		if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		SendClientMessage(targetId, CBLUEE, "%s вытащил у вас кляп",PLAYER_NAME(playerid));
		g_Gagged[targetId] = false;
		format(string, sizeof(string), "%s вытащил кляп у %s",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}

CMD:gag(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInMafia(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не состоите в мафии");
	if(!IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return     SendClientMessage(playerid, CGRADD,"Вы должны быть 3 ранга");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gag [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(g_Gagged[targetId] ) return    SendClientMessage(playerid, CGRADD, "У него/неё уже вставлен кляп");
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(!IsPlayerInAnyVehicle(targetId)) return  SendClientMessage(playerid, CGRADD, "Человек должен быть в машине.");
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == g_PlayerInfo[playerid][E_PLAYER_FACTION]) return     SendClientMessage(playerid, CGRADD,"Нельзя вставить кляп члену вашей мафии");
	SendClientMessage(targetId, CBLUEE, "%s вставил вам кляп в рот",PLAYER_NAME(playerid));
	g_Gagged[targetId] = true;
	format(string, sizeof(string), "%s вставил кляп в рот %s'у",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:untie(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_YAKUZA || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LCN  || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_RUSSIAN_MAFIA)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 ранга");
		if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /untie [ID]");
		if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
		if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
		if(g_TiedState[targetId])
		{
			SendClientMessage(targetId, CBLUEE, "Вы были развязаны %s.",PLAYER_NAME(playerid));
			format(string, sizeof(string), "%s развязал %s",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			TogglePlayerControllable(targetId, true);
			g_TiedState[targetId] = 0;
			return true;
		}
		else return SendClientMessage(playerid, CGRADD, "Этот человек не связан.");
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}

stock IsPlayerInMafia(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LCN ,F_YAKUZA ,F_RUSSIAN_MAFIA : return true;  }
	return false;
}

stock GetMafiaName(faction)
{
	new string[30];
	switch(faction)
	{
		case 6: format(string,sizeof(string),"Yakuza");
		case 14: format(string,sizeof(string),"Русская мафия");
		case 5: format(string,sizeof(string),"La Cosa Nostra");
	}
	return string;
}
