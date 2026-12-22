/*
	SRL - faction/gangs
	Банды
*/
#if defined _srl_faction_gangs_included
	#endinput
#endif
#define _srl_faction_gangs_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_MaterialsDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_MaterialsDelay[playerid] = 0;
	return 1;
}

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];
	if(pickupid == g_DrugsPickup[1]) //
	{
		SetPlayerInterior(playerid,5);
		SetPlayerPosAC(playerid,318.2598,1118.8209,1083.8828);
		SetPlayerFacingAngle(playerid, 2.7967);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_DrugsPickup[0]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2168.0977,-1673.5548,15.0826);
		SetPlayerFacingAngle(playerid,217.7220);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid >= g_ArmyMaterialsPickup[0] && pickupid <= g_ArmyMaterialsPickup[9])//  Пикапы материалов
	{
		if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
		if(g_MaterialsStorage[13] <  100) return	SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		if(s_MaterialsDelay[playerid] > gettime() )
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'Cleo Mаты'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #900");
			KickPlayerDelayed(playerid);
			return true;
		}
		if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+100 > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете унести больше");
		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");
		g_MaterialsStorage[13] -= 100;
		g_PlayerInfo[playerid][E_PLAYER_MATERIALS] += 100;
		s_MaterialsDelay[playerid] = gettime() + 3;
		return true;
	}
	else if(pickupid >= g_ArmySfMaterialsPickup[0]&& pickupid <= g_ArmySfMaterialsPickup[2])
	{
		if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
		if(g_MaterialsStorage[0] <  100) return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		if(s_MaterialsDelay[playerid] > gettime() )
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'Cleo Mаты'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9003");
			KickPlayerDelayed(playerid);
			return true;
		}
		if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+100 > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете унести больше");
		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");
		g_MaterialsStorage[0] -= 100;
		g_PlayerInfo[playerid][E_PLAYER_MATERIALS] += 100;
		s_MaterialsDelay[playerid] = gettime() + 3;
		return true;
	}
	else if(pickupid == g_VagosPickup[0])//Vagos вход в интерьер
	{
		SetPlayerCP(playerid,300.4796,305.7785,1003.5391,1.0);
		g_KeepCheckpoint[playerid] = true;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,4);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,302.3452,310.3325,1003.3047);
		SetPlayerFacingAngle(playerid, 260.9478);
		return true;
	}
	else if(pickupid == g_VagosPickup[1])//Vagos выход
	{
		DisablePlayerCP(playerid);
		g_KeepCheckpoint[playerid] = false;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,2260.7598,-1021.0800,59.2799);
		SetPlayerFacingAngle(playerid, 173.2245);
		return true;
	}
	else if(pickupid == g_RifaPickup[0]) //Rifa
	{
		g_KeepCheckpoint[playerid] = true;
		SetPlayerCP(playerid,2818.5454,-1173.1067,1025.5703,1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,8);
		SetPlayerPosAC(playerid,2807.6326,-1171.4982,1025.5703);
		SetPlayerFacingAngle(playerid,1.9501);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_RifaPickup[1]) //Rifa
	{
		DisablePlayerCP(playerid);
		g_KeepCheckpoint[playerid] = false;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2185.2607,-1811.8113,13.5469);
		SetPlayerFacingAngle(playerid,3.2586);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_GrovePickup[1]) //грув
	{
		g_KeepCheckpoint[playerid] = true;
		SetPlayerCP(playerid,2492.0986,-1710.9407,1014.7422,1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerPosAC(playerid,2496.1580,-1694.5743,1014.7422);
		SetPlayerFacingAngle(playerid,177.8856);
		SetPlayerVirtualWorld(playerid, 1);
		return true;
	}
	else if(pickupid == g_GrovePickup[0]) //грув
	{
		DisablePlayerCP(playerid);
		g_KeepCheckpoint[playerid] = false;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2495.1199,-1688.3727,13.7653);
		SetPlayerFacingAngle(playerid, 4.2929);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_AztecasPickup[0])//Aztecas вход в интерьер
	{
		g_KeepCheckpoint[playerid] = true;
		SetPlayerCP(playerid,-45.9193,1401.2159,1084.4370,1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,8);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,-42.7200,1408.0604,1084.4297);
		SetPlayerFacingAngle(playerid, 359.3785);
		return true;
	}
	else if(pickupid == g_AztecasPickup[1])//Aztecas выход
	{
		DisablePlayerCP(playerid);
		g_KeepCheckpoint[playerid] = false;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,1667.7374,-2109.9124,13.5469);
		SetPlayerFacingAngle(playerid, 212.4983);
		return true;
	}
	else if(pickupid == g_BallasPickup[0])//Балас вход на улицу
	{
		DisablePlayerCP(playerid);
		g_KeepCheckpoint[playerid] = false;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,2087.3442,-1166.4790,25.4412);
		SetPlayerFacingAngle(playerid, 93.1451);
		return true;
	}
	else if(pickupid == g_BallasPickup[1])//Балас вход в дом
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,-68.6755,1353.7490,1080.2109);
		SetPlayerFacingAngle(playerid, 359.2102);
		SetPlayerCP(playerid,-71.5424,1366.1405,1080.2185,1.0);
		g_KeepCheckpoint[playerid] = true;
		return true;
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Фуры машины ] ---------------------------------------------
	if(enteredVehicle == g_GangMaterialsVehicles[4])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BALLAS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[GetPlayerVehicleID(playerid)]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Ballas Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	if(enteredVehicle == g_GangMaterialsVehicles[1])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GROVE)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[GetPlayerVehicleID(playerid)]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Grove Street Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	if(enteredVehicle == g_GangMaterialsVehicles[2])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_AZTECAS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[GetPlayerVehicleID(playerid)]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Varios Los Aztecas Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	if(enteredVehicle == g_GangMaterialsVehicles[0])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_VAGOS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[GetPlayerVehicleID(playerid)]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Los Santos Vagos Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	if(enteredVehicle == g_GangMaterialsVehicles[3])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_RIFA)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[GetPlayerVehicleID(playerid)]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Rifa Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------------[Ballas Cars]---------------------------------------------
	if(enteredVehicle >= g_BallasVehicles[0] && enteredVehicle <= g_BallasVehicles[5])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_BALLAS)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Ballas Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//--------------------------------------------------[Grove Cars]-----------------------------------------
	if(enteredVehicle >= g_GroveVehicles[0] && enteredVehicle <= g_GroveVehicles[5])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_GROVE)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Grove Street Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------------[AztecsCars]-----------------------------------------
	if(enteredVehicle >= g_AztecasVehicles[0] && enteredVehicle <= g_AztecasVehicles[5])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_AZTECAS)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Varios Los Aztecas Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//-----------------------------------------[Вагос]-------------------------------------
	if(enteredVehicle >= g_VagosVehicles[0] && enteredVehicle <= g_VagosVehicles[4])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_VAGOS)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Los Santos Vagos Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//-------------------------------------------[RIFA Cars]--------------------------------
	if(enteredVehicle >= g_RifaVehicles[0] && enteredVehicle <= g_RifaVehicles[5])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_RIFA)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Rifa Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnPlayerKill(playerid, killerid)
{
	if(IsPlayerInGang(killerid))
	{
		if(IsPlayerInArmy(playerid) && GetPlayerSkin(playerid) == 287)
		{
			new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: does not depend on the zone, evaluated once
			for(new i =1;i<sizeof(g_GangZoneInfo);i++)
			{
				if(inGangZone || IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]))
				{
					g_ArmyUniform[killerid] = true;
					g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = 252;
					SendClientMessage(playerid,  CYELLOW, "Вы потеряли армейскую форму! Посетите магазин одежды, чтобы переодеться.");
					SendClientMessage(killerid,  CBLUEE, "Вы получили армейскую форму. Введите: /switchskin, чтобы переодеться.");
					GivePlayerRankPoint(killerid);
					return Y_HOOKS_BREAK_RETURN_0;
				}
			}
		}
	}
	if(IsPlayerInGang(killerid) && IsPlayerInPoliceOrFbi(playerid))
	{
		new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: does not depend on the zone, evaluated once
		for(new i =1;i<sizeof(g_GangZoneInfo);i++)
		{
			if(inGangZone || IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]))
			{
				if(g_OnDuty[playerid])
				{
					g_PlayerInfo[killerid][E_PLAYER_LOCKPICKS] += 1;
					SendClientMessage(playerid,  CYELLOW, "Вы потеряли ключ от камеры.");
					SendClientMessage(killerid,  CYELLOW, "Вы забрали у полицейского ключ от камеры. Используйте: /escape, когда будете в тюрьме / наручниках.");
					GivePlayerRankPoint(killerid);
					return Y_HOOKS_BREAK_RETURN_0;
				}
			}
		}
	}
	return 1;
}

hook OnSpawnPlace(playerid)
{
	if(!IsPlayerInGang(playerid)) return 1;
	g_KeepCheckpoint[playerid] = true;
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_BALLAS:
			{
				SetPlayerCP(playerid,-71.5424,1366.1405,1080.2185,1.0);
				SpawnPlayerAt(playerid, -60.0011,1364.6802,1080.2109, 89.0332, 6, 0);
			}
		case F_VAGOS:
			{
				SetPlayerCP(playerid,300.4796,305.7785,1003.5391,1.0);
				SpawnPlayerAt(playerid, 301.5627,303.5082,999.1484, 0.7062, 4, 0);
			}
		case F_GROVE:
			{
				SetPlayerCP(playerid,2492.0986,-1710.9407,1014.7422,1.0);
				SpawnPlayerAt(playerid, 2496.012939,-1708.923217,1014.742187, 0.191693, 3, 1);
			}
		case F_AZTECAS:
			{
				SetPlayerCP(playerid,-45.9193,1401.2159,1084.4370,1.0);
				SpawnPlayerAt(playerid, -50.4165,1400.4911,1084.4297, 357.4684, 8, 0);
			}
		case F_RIFA:
			{
				SetPlayerCP(playerid,2818.5454,-1173.1067,1025.5703,1.0);
				SpawnPlayerAt(playerid, 2807.7693,-1167.2642,1025.5703, 180.2151, 8, 0);
			}
	}
	return Y_HOOKS_BREAK_RETURN_0;
}

// Распальцовка в ответ на приветствие
hook OnPlayerGreet(playerid, word)
{
	if(word == GREET_SALUTE) return 1;
	new string[64];
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_VAGOS: string = "показал(a) распальцовку Los Santos Vagos Gang";
		case F_GROVE: string = "показал(a) распальцовку Grove Street Gang";
		case F_AZTECAS: string = "показал(a) распальцовку Varios Los Aztecas Gang";
		case F_BALLAS: string = "показал(a) распальцовку The Ballas Gang";
		case F_RIFA: string = "показал(a) распальцовку The Rifa Gang";
		default: return 1;
	}
	PlayerEmote(playerid, string);
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && !IsPlayerPlayingAnimation(playerid, "handscower"))
	{
		ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,SYNC_ALL);
	}
	return Y_HOOKS_BREAK_RETURN_0;
}

DialogCreate:MaterialsToGangs(playerid)
{
	return Dialog_Open(playerid, Dialog:MaterialsToGangs, DIALOG_STYLE_LIST, "{30C3F0}Бандам:",
		"1. Разгрузка The Ballas Gang\n2. Разгрузка The Vagos Gang\n3. Разгрузка The Grove Gang\n4. Разгрузка The Aztecas Gang\n5. Разгрузка The Rifa Gang",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:MaterialsToGangs(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if (g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_ARMY_LV || g_UniformOn[playerid])
	{
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433) return     SendClientMessage(playerid,CGRADD,"Вы не в матовозе.");
		switch(listitem)
		{
			case 0:
				{
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,2077.8159,-1170.4154,23.8370,6.0); // ballas
					g_ArmyMaterialsLoading[playerid] = 100;
					return true;
				}
			case 1:
				{
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,2263.0493,-1040.5831,51.9073,6.0);
					g_ArmyMaterialsLoading[playerid] = 101;
					return true;
				}
			case 2:
				{
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,2489.2656,-1670.0692,13.3359,6.0);
					g_ArmyMaterialsLoading[playerid] = 102;
					return true;
				}
			case 3:
				{
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,1715.4744,-2112.1699,13.3828,6.0);
					g_ArmyMaterialsLoading[playerid] = 103;
					return true;
				}
			case 4:
				{
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,2176.5503,-1803.5483,13.3692,6.0);
					g_ArmyMaterialsLoading[playerid] = 104;
					return true;
				}
		}
	}
	return true;
}

DialogCreate:GangTakeMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:GangTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Взять деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:GangTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gangmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 50000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 50000");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_BALLAS:
			{
				if(g_FactionBank[3] < amount) return SendClientMessage(playerid,CGRADD,"В банке банды нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей банды: $%i",amount);
				g_FactionBank[3] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
		case F_VAGOS:
			{
				if(g_FactionBank[4] < amount) return SendClientMessage(playerid,CGRADD,"В банке банды нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей банды: $%i",amount);
				g_FactionBank[4] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
		case F_GROVE:
			{
				if(g_FactionBank[5] < amount) return SendClientMessage(playerid,CGRADD,"В банке банды нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей банды: $%i",amount);
				g_FactionBank[5] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
		case F_AZTECAS:
			{
				if(g_FactionBank[6] < amount) return SendClientMessage(playerid,CGRADD,"В банке банды нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей банды: $%i",amount);
				g_FactionBank[6] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
		case F_RIFA:
			{
				if(g_FactionBank[7] < amount) return SendClientMessage(playerid,CGRADD,"В банке банды нет столько денег");
				SendClientMessage(playerid,CBLUEE,"Вы взяли из банка своей банды: $%i",amount);
				g_FactionBank[7] -=amount;
				GivePlayerMoneyAC(playerid,amount);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
	}
	return true;
}

DialogCreate:GangPutMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:GangPutMoney, DIALOG_STYLE_INPUT, "{30C3F0}Положить деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:GangPutMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gangmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_BALLAS:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей банды: $%i",amount);
				g_FactionBank[3] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_VAGOS:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей банды: $%i",amount);
				g_FactionBank[4] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_GROVE:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей банды: $%i",amount);
				g_FactionBank[5] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_AZTECAS:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей банды: $%i",amount);
				g_FactionBank[6] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
		case F_RIFA:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
				SendClientMessage(playerid,CBLUEE,"Вы положили в банк своей банды: $%i",amount);
				g_FactionBank[7] +=amount;
				GivePlayerMoneyAC(playerid,-amount);
				return true;
			}
	}
	return true;
}

DialogCreate:GangTakeMaterials(playerid)
{
	return Dialog_Open(playerid, Dialog:GangTakeMaterials, DIALOG_STYLE_INPUT, "{30C3F0}Взять материалы:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:GangTakeMaterials(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return callcmd::gangmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 500) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 500");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 12:
			{
				if(g_MaterialsStorage[9] < amount) return SendClientMessage(playerid,0xB30000AA,"На складе нет столько материалов.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+amount > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
				SendClientMessage(playerid,CBLUEE,"Вы взяли со склада своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s взял(а) со склада банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[9] -=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] +=amount;
				format(string, sizeof(string), "%s взял(а) со склада банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case 13:
			{
				if(g_MaterialsStorage[11] < amount) return SendClientMessage(playerid,0xB30000AA,"На складе нет столько материалов.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+amount > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
				SendClientMessage(playerid,CBLUEE,"Вы взяли со склада своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s взял(а) со склада банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[11] -=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] +=amount;
				format(string, sizeof(string), "%s взял(а) со склада банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case 15:
			{
				if(g_MaterialsStorage[10] < amount) return SendClientMessage(playerid,0xB30000AA,"На складе нет столько материалов.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+amount > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
				SendClientMessage(playerid,CBLUEE,"Вы взяли со склада своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s взял(а) со склада банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[10] -=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] +=amount;
				format(string, sizeof(string), "%s взял(а) со склада банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case 17:
			{
				if(g_MaterialsStorage[12] < amount) return SendClientMessage(playerid,0xB30000AA,"На складе нет столько материалов.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+amount > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
				SendClientMessage(playerid,CBLUEE,"Вы взяли со склада своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s взял(а) со склада банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[12] -=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] +=amount;
				format(string, sizeof(string), "%s взял(а) со склада банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case 18:
			{
				if(g_MaterialsStorage[8] < amount) return SendClientMessage(playerid,0xB30000AA,"На складе нет столько материалов.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]+amount > 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
				SendClientMessage(playerid,CBLUEE,"Вы взяли со склада своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s взял(а) со склада банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[8] -=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] +=amount;
				format(string, sizeof(string), "%s взял(а) со склада банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
	}
	return true;
}

DialogCreate:GangPutMaterials(playerid)
{
	return Dialog_Open(playerid, Dialog:GangPutMaterials, DIALOG_STYLE_INPUT, "{30C3F0}Положить материалы:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:GangPutMaterials(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return callcmd::gangmenu(playerid, "");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_BALLAS:
			{
				if(g_MaterialsStorage[9] >=50000) return SendClientMessage(playerid,CGRADD,"Склад заполнен.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < amount) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				SendClientMessage(playerid,CBLUEE,"Вы положили на склад своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s положил(а) на склад банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[9] +=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=amount;
				format(string, sizeof(string), "%s положил(а) на склад банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case F_VAGOS:
			{
				if(g_MaterialsStorage[11] >=50000) return SendClientMessage(playerid,CGRADD,"Склад заполнен.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < amount) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				SendClientMessage(playerid,CBLUEE,"Вы положили на склад своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s положил(а) на склад банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[11] +=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=amount;
				format(string, sizeof(string), "%s положил(а) на склад банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case F_GROVE:
			{
				if(g_MaterialsStorage[10] >=50000) return SendClientMessage(playerid,CGRADD,"Склад заполнен.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < amount) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				SendClientMessage(playerid,CBLUEE,"Вы положили на склад своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s положил(а) на склад банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[10] +=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=amount;
				format(string, sizeof(string), "%s положил(а) на склад банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case F_AZTECAS:
			{
				if(g_MaterialsStorage[12] >=50000) return SendClientMessage(playerid,CGRADD,"Склад заполнен.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < amount) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				SendClientMessage(playerid,CBLUEE,"Вы положили на склад своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s положил(а) на склад банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[12] +=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=amount;
				format(string, sizeof(string), "%s положил(а) на склад банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
		case F_RIFA:
			{
				if(g_MaterialsStorage[8] >=50000) return SendClientMessage(playerid,CGRADD,"Склад заполнен.");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < amount) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				SendClientMessage(playerid,CBLUEE,"Вы положили на склад своей банды: %i материалов",amount);
				format(string, sizeof(string), "%s положил(а) на склад банды %i материалов",PLAYER_NAME(playerid), amount);
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
				g_MaterialsStorage[8] +=amount;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=amount;
				format(string, sizeof(string), "%s положил(а) на склад банды материалы", PLAYER_NAME(playerid));
				SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				return true;
			}
	}
	return true;
}

DialogCreate:GangMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:GangMenu, DIALOG_STYLE_LIST, "{30C3F0}Меню банды:",
		"{1C93E8}[ 1 ] {FFFFFF}Положить материалы\n{1C93E8}[ 2 ] {FFFFFF}Взять материалы\n{1C93E8}[ 3 ] {FFFFFF}Положить деньги в банк\n{1C93E8}[ 4 ] {FFFFFF}Снять деньги с банка\n{1C93E8}[ 5 ] {FFFFFF}Статистика",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:GangMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:GangPutMaterials);
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,"Вам нужен 3 ранг");
				Dialog_Show(playerid, Dialog:GangTakeMaterials);
			}
		case 2: Dialog_Show(playerid, Dialog:GangPutMoney);
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == 0) return SendClientMessage(playerid,CGRADD,MSG_NOT_LEADER);
				Dialog_Show(playerid, Dialog:GangTakeMoney);
				return true;
			}
		case 4:
			{
				for(new i =0;i<sizeof(g_GangZoneCount);i++) { g_GangZoneCount[i] = 0; }
				for(new i =1;i<sizeof(g_GangZoneInfo);i++)
				{
					switch(g_GangZoneInfo[i][E_GANGZONE_OWNER])
					{
						case 12: g_GangZoneCount[0] +=1;
						case 13: g_GangZoneCount[1] +=1;
						case 15: g_GangZoneCount[2] +=1;
						case 17: g_GangZoneCount[3] +=1;
						case 18: g_GangZoneCount[4] +=1;
					}
				}
				switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
				{
					case 12:format(string, sizeof(string), "{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",g_GangZoneCount[0],300*g_GangZoneCount[0],g_MaterialsStorage[9],g_FactionBank[3]);
					case 13:format(string, sizeof(string), "{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",g_GangZoneCount[1],300*g_GangZoneCount[1],g_MaterialsStorage[11],g_FactionBank[4]);
					case 17:format(string, sizeof(string), "{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",g_GangZoneCount[3],300*g_GangZoneCount[3],g_MaterialsStorage[12],g_FactionBank[6]);
					case 18:format(string, sizeof(string), "{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",g_GangZoneCount[4],300*g_GangZoneCount[4],g_MaterialsStorage[8],g_FactionBank[7]);
					case 15:format(string, sizeof(string), "{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",g_GangZoneCount[2],300*g_GangZoneCount[2],g_MaterialsStorage[10],g_FactionBank[5]);
				}
				Dialog_Message(playerid, "{30C3F0}Статистика:", string, BUTTON_OK);
				return true;
			}
	}
	return true;
}

CMD:sellkeys(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) { SendClientMessage(playerid, CGRADD, MSG_BAD_RANK); return true; }
	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211) && GetPlayerVirtualWorld(playerid) ==1) return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: independent of the zone, evaluated once
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(inGangZone || (IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]))
		{
			new needed;
			new amount;
			if(sscanf(params, "uii", targetId, needed, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellkeys [ID] [Количество] [Цена]");
			if(needed < 1 || needed > 5) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5");
			if(amount < 100 || amount > 100000) { SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 100 и больше $100000."); return true; }
			if(needed > g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS]) { SendClientMessage(playerid, CGRADD, "У вас нет столько ключей."); return true; }
			if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
			if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
			if(IsPlayerInPoliceOrFbi(targetId)) return SendClientMessage(playerid, CGRADD, "Ключи нельзя продать законнику.");
			SendClientMessage(playerid, CBLUEE,"Вы предложили %s купить %i ключей за $%i", PLAYER_NAME(targetId), needed, amount);
			SendClientMessage(targetId, CBLUEE, "Бандит: %s предлагает вам купить %i ключей за $%i",PLAYER_NAME(playerid), needed, amount);
			SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
			g_LockpicksOffer[targetId] = playerid;
			g_LockpicksOfferPrice[targetId] = amount;
			g_LockpicksOfferAmount[targetId] = needed;
			format(string, sizeof(string), "%s предлагает %s купить ключи",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			g_OfferType[targetId] = 7;
		}
	}
	return true;
}

CMD:gangmenu(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInGang(playerid)) return  SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);
	Dialog_Show(playerid, Dialog:GangMenu);
	return true;
}

CMD:putmats(playerid, const params[]) // audit pawn.cmd
{
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	new vehicleId = GetNearestVehicle(playerid);
	if(GetVehicleModel(vehicleId) != 482)  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона");
	if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 250) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
	if(GetPlayerState(playerid)!=PLAYER_STATE_ONFOOT) return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 12:
			{
				if(vehicleId != g_GangMaterialsVehicles[4])  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона своей банды");
				if(g_VehicleGangMaterials[vehicleId] >= 3000) return SendClientMessage(playerid,CGRADD,"Фургон уже заполнен материалами");
				SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");
				g_VehicleGangMaterials[vehicleId] += 250;//
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=250;
				g_CarryingMaterials[playerid] = false;
				if(IsPlayerAttachedObjectSlotUsed(playerid, 1)) { SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0); RemovePlayerAttachedObject(playerid, 1); ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
				SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[vehicleId]);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
				return true;
			}
		case 13:
			{
				if(vehicleId != g_GangMaterialsVehicles[0])  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона своей банды");
				if(g_VehicleGangMaterials[vehicleId] >= 3000) return SendClientMessage(playerid,CGRADD,"Фургон уже заполнен материалами");
				SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");
				g_VehicleGangMaterials[vehicleId] += 250;//
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=250;
				g_CarryingMaterials[playerid] = false;
				if(IsPlayerAttachedObjectSlotUsed(playerid, 1)) { SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0); RemovePlayerAttachedObject(playerid, 1); ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
				SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[vehicleId]);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
				return true;
			}
		case 15:
			{
				if(vehicleId != g_GangMaterialsVehicles[1])  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона своей банды");
				if(g_VehicleGangMaterials[vehicleId] >= 3000) return SendClientMessage(playerid,CGRADD,"Фургон уже заполнен материалами");
				SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");
				g_VehicleGangMaterials[vehicleId] += 250;//
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=250;
				g_CarryingMaterials[playerid] = false;
				if(IsPlayerAttachedObjectSlotUsed(playerid, 01)) { SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0); RemovePlayerAttachedObject(playerid, 1); ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
				SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[vehicleId]);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
				return true;
			}
		case 17:
			{
				if(vehicleId != g_GangMaterialsVehicles[2])  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона своей банды");
				if(g_VehicleGangMaterials[vehicleId] >= 3000) return SendClientMessage(playerid,CGRADD,"Фургон уже заполнен материалами");
				SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");
				g_VehicleGangMaterials[vehicleId] += 250;//
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=250;
				g_CarryingMaterials[playerid] = false;
				if(IsPlayerAttachedObjectSlotUsed(playerid, 1)) { SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0); RemovePlayerAttachedObject(playerid, 1); ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
				SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[vehicleId]);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
				return true;
			}
		case 18:
			{
				if(vehicleId!= g_GangMaterialsVehicles[3])  return SendClientMessage(playerid,CGRADD,"Необходимо находиться у фургона своей банды");
				if(g_VehicleGangMaterials[vehicleId] >= 3000) return SendClientMessage(playerid,CGRADD,"Фургон уже заполнен материалами");
				SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");
				g_VehicleGangMaterials[vehicleId] += 250;//
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -=250;
				g_CarryingMaterials[playerid] = false;
				if(IsPlayerAttachedObjectSlotUsed(playerid, 1)) { SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0); RemovePlayerAttachedObject(playerid, 1); ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
				SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", g_VehicleGangMaterials[vehicleId]);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");
				return true;
			}
	}
	return true;
}

CMD:sellgun(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211) && GetPlayerVirtualWorld(playerid) ==1) return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: independent of the zone, evaluated once
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(inGangZone || (IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]))
		{
			new buyerId;
			new gunId;
			if(sscanf(params, "ii", buyerId, gunId)) {
				SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellgun [ID] [ID оружия] [Патроны] [Цена]");
				SendClientMessage(playerid, CYELLOW, "ID оружия: [Deagle - 24] <> [Shot - 25] <>  [MP5 - 29] <> [SDPistol - 23] <>  [AK47 - 30] <>  [M4 -31]");
				return true;
			}
			if(!IsPlayerConnected(buyerId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
			if(g_IsLoggedIn[buyerId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			if(buyerId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
			if (!IsPlayerNearPlayer(5.0, playerid, buyerId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			if(gunId == 24 || gunId == 25 || gunId == 29  || gunId == 23 || gunId == 30 || gunId == 31 )
			{
				new ammo;
				new price;
				if(sscanf(params, "{ii}ii", ammo, price)) {
					SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellgun [ID] [ID оружия] [Патроны] [Цена]");
					SendClientMessage(playerid, CYELLOW, "ID оружия: [Deagle - 24] <> [Shot - 25] <>  [MP5 - 29] <> [SDPistol - 23] <>  [AK47 - 30] <>  [M4 -31]");
					return true;
				}
				if(ammo < 1 || ammo > 999) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения патронов: 1 - 999");
				if(price < 1 || price > 10000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения цены: 1 - 10000");
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < (2*ammo)) return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);
				new saleInfo[512],gunName[30];
				switch(gunId)
				{
					case 24: gunName = "Deagle";
					case 25: gunName = "ShotGun";
					case 29: gunName = "SMG";
					case 23: gunName = "SDPistol";
					case 30: gunName = "AK47";
					case 31: gunName = "M4";
					case 33: gunName = "Riffle";
				}
				g_GunSaleData[4] = playerid;
				g_GunSaleData[0] = targetId;
				g_GunSaleData[2] = gunId;
				g_GunSaleData[1] = ammo;
				g_GunSaleData[3] = price;
				format(saleInfo,sizeof(saleInfo),"{457BF7}Информация о покупке:{FFFFFF}\n- Оружие: {0DDE1F}%s\n{FFFFFF}- Стоимость: {0DDE1F}$%i\n{FFFFFF}- Патроны: {0DDE1F}%i",gunName,price,ammo);
				Dialog_Open(buyerId, Dialog:BuyWeapon, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка оружия", saleInfo, "Купить", BUTTON_CANCEL);
				SendClientMessage(playerid, CBLUEE, "Вы предложили купить оружие %s, за $%i",PLAYER_NAME(buyerId),price);
				return true;
			}
			else return SendClientMessage(playerid, CGRADD, "Ошибка: Неверный ID оружия");
		}
	}
	return 1;
}

CMD:unloading(playerid, const params[]) // audit pawn.cmd
{
	if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 482) return   SendClientMessage(playerid,CGRADD,"Вы не в фургоне.");
	if(g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] <=0) return SendClientMessage(playerid,0xBB0000AA,"Недостаточно материалов, для разгрузки");
	if(IsPlayerInRangeOfPoint(playerid, 6.0, 1127.7521, -2053.7283, 69.0078))
	{
		if(g_MaterialsStorage[7] >=50000) return SendClientMessage(playerid,CGRADD,"Склад мафии полностью заполнен");
		g_MaterialsStorage[7] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);
		return true;
	}
	else if(IsPlayerInRangeOfPoint(playerid, 6.0, 966.9163, 1683.7914, 8.8516))
	{
		if(g_MaterialsStorage[6] >=50000) return SendClientMessage(playerid,CGRADD,"Склад мафии полностью заполнен");
		g_MaterialsStorage[6] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);
		return true;
	}
	else if(IsPlayerInRangeOfPoint(playerid, 6.0, 685.7549, -1291.4976, 13.5860))
	{
		if(g_MaterialsStorage[5] >= 50000) return SendClientMessage(playerid,CGRADD,"Склад мафии полностью заполнен");
		g_MaterialsStorage[5] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BALLAS)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2086.7251, -1168.3009, 25.1506)) return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");
		if(g_MaterialsStorage[9] >= 50000) return  SendClientMessage(playerid,CGRADD,"Склад вашей банды полностью заполнен");
		g_MaterialsStorage[9] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад вашей банды");
	}
	else if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_VAGOS)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2261.8552, -1039.4525, 52.2382)) return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");
		if(g_MaterialsStorage[11] >= 50000) return  SendClientMessage(playerid,CGRADD,"Склад вашей банды полностью заполнен");
		g_MaterialsStorage[11] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад вашей банды");
	}
	//-----------------------------
	else if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GROVE)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2491.8423, -1670.2268, 13.3359)) return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");
		if(g_MaterialsStorage[10] >= 50000) return  SendClientMessage(playerid,CGRADD,"Склад вашей банды полностью заполнен");
		g_MaterialsStorage[10] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад вашей банды");
	}
	//-------------
	else if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_AZTECAS)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, 1678.1079, -2110.2742, 13.5469)) return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");
		if(g_MaterialsStorage[12] >= 50000) return  SendClientMessage(playerid,CGRADD,"Склад вашей банды полностью заполнен");
		g_MaterialsStorage[12] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад вашей банды");
	}
	//-----------
	else if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_RIFA)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2181.9238, -1803.5293, 13.3692)) return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");
		if(g_MaterialsStorage[8] >= 50000) return  SendClientMessage(playerid,CGRADD,"Склад вашей банды полностью заполнен");
		g_MaterialsStorage[8] += g_VehicleGangMaterials[GetPlayerVehicleID(playerid)];
		g_VehicleGangMaterials[GetPlayerVehicleID(playerid)] = 0;//
		SendClientMessage(playerid,TEAM_GROVE_COLOR,"Материалы успешно разгружены на склад вашей банды");
	}
	return true;
}

CMD:getmats(playerid, const params[]) // audit pawn.cmd
{
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(IsPlayerInRangeOfPoint(playerid, 10.0, -1290.9072, 501.4489, 11.1953))
	{
		if(g_MaterialsStorage[0] < 250)return SendClientMessage(playerid,CGRADD,"Склад армии пуст");
		if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] >= 250) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");
		g_PlayerInfo[playerid][E_PLAYER_MATERIALS] += 250;
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:25);
		SetPlayerAttachedObject(playerid, 1 , 2358, 1,0.11,0.36,0.0,0.0,90.0);
		g_CarryingMaterials[playerid] = true;
		g_MaterialsStorage[0] -= 250;
		return true;
	}
	else if(IsPlayerInRangeOfPoint(playerid, 10.0, 316.8127, -167.5395, 999.5938) &&  GetPlayerVirtualWorld(playerid) == 0)
	{
		if(g_MaterialsStorage[13] < 250)return SendClientMessage(playerid,CGRADD,"Склад армии пуст");
		if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] >= 250) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");
		g_PlayerInfo[playerid][E_PLAYER_MATERIALS] += 250;
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:25);
		SetPlayerAttachedObject(playerid, 1 , 2358, 1,0.11,0.36,0.0,0.0,90.0);
		g_CarryingMaterials[playerid] = true;
		g_MaterialsStorage[13] -= 250;
		return true;
	}
	return true;
}

stock IsPlayerInGang(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_BALLAS ,F_VAGOS ,F_GROVE ,F_AZTECAS ,F_RIFA : return true;  }
	return false;
}

stock SendGangMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(g_IsLoggedIn[i] == false) continue;
		if(IsPlayerInGang(i))
		{
			if(!g_FactionChatDisabled[i])
			{
				SendClientMessage(i, color, string);
			}
		}
	}
	return true;
}

stock GetGangName(faction)
{
	new string[30];
	switch(faction)
	{
		case 15: format(string,sizeof(string),"Grove Street Gang");
		case 17: format(string,sizeof(string),"Los Aztecas Gang");
		case 12: format(string,sizeof(string),"The Ballas Gang");
		case 18: format(string,sizeof(string),"The Rifa Gang");
		case 13: format(string,sizeof(string),"Los Santos Vagos Gang");
	}
	return string;
}
