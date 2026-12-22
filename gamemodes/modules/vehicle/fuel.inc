/*
	SRL - vehicle/fuel
	Топливо и заправка
*/
#if defined _srl_vehicle_fuel_included
	#endinput
#endif
#define _srl_vehicle_fuel_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
/*3d end*/

new g_RefuelTimer[MAX_PLAYERS];

//Public 44
forward RefuelTimer(playerid);

// ----- события -----
hook OnPlayerDisconnect(playerid, reason)
{
	KillTimer(g_RefuelTimer[playerid]);
	return 1;
}

CMD:get(playerid, const params[]) // audit pawn.cmd
{
	new option[128];
	if(sscanf(params, "s[128]", option)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /get fuel / guns");
	if(strcmp(option,"fuel",true) == 0)
	{
		for(new i = 0; i < sizeof(g_FuelStationInfo); i++)
		{
			if (IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[i][E_FUEL_ENTRANCE_X], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Z]))
			{
				if(g_FuelStationInfo[i][E_FUEL_OWNED] == 0) return GameTextForPlayer(playerid, "~w~Filling ~r~Locked", 5000, GAME_TEXT_NOTICE);
				if(g_FuelStationInfo[i][E_FUEL_STOCK] < 30) return SendClientMessage(playerid,CGRADD,"Данная заправка не работает");
				if(g_Jerrycan[playerid]) return SendClientMessage(playerid,CGRADD,"У вас уже есть канистра.");
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 30*g_FuelStationInfo[i][E_FUEL_LITER_PRICE]) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				g_FuelStationInfo[i][E_FUEL_INCOME] += 30*g_FuelStationInfo[i][E_FUEL_LITER_PRICE];
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=30*g_FuelStationInfo[i][E_FUEL_LITER_PRICE];
				g_FuelStationInfo[i][E_FUEL_STOCK] -= 30;
				SendClientMessage(playerid, CBLUEE,  "Вы купили 30 литров бензина за $%i",30*g_FuelStationInfo[i][E_FUEL_LITER_PRICE]);
				g_Jerrycan[playerid] = true;
				SetPlayerAttachedObject( playerid, 1, 1650, 6, 0.085137, 0.025393, 0.000000, 349.523437, 281.280456, 0.000000, 1.000000, 1.000000, 1.000000 );
				return true;
			}
		}
	}
	else if(strcmp(option,"guns",true) == 0)
	{
		if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
		if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
		if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211) && GetPlayerVirtualWorld(playerid) ==1) return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
		new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: independent of the zone, evaluated once
		for(new i =1;i<sizeof(g_GangZoneInfo);i++)
		{
			if(inGangZone || (IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]))
			{
				Dialog_Open(playerid, Dialog:GetWeaponSelect, DIALOG_STYLE_LIST, "{30C3F0}Выберите оружие:", "- Deagle\t[ 50п. - 100 м. ]\n- Shotgun\t[ 50п. - 100 м. ]\n- M4\t\t[ 100п. - 200 м. ]\n- AK-47\t\t[ 100п. - 200 м. ]\n- Mp5\t\t[ 200п. - 400м. ]\n- Sdpistol\t[ 100п. - 200м. ]", "Сделать", BUTTON_CANCEL);
				return true;
			}
		}
	}
	return true;
}

CMD:fillcar(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerConnected(playerid)) return true;
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid))) return true;
	if(!g_Jerrycan[playerid]) return SendClientMessage(playerid, CGRADD, "У вас нет канистры.");
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_VEHICLE);
	if(g_VehicleFuel[GetPlayerVehicleID(playerid)] >=200) return  SendClientMessage(playerid,CGRADD,"Бак автомобиля полон");
	SendClientMessage(playerid, CBLUEE, "Вы заправили ваш автомобиль 30 литрами бензина");
	g_VehicleFuel[GetPlayerVehicleID(playerid)] += 30;
	g_Jerrycan[playerid] = false;
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(house !=NO_HOUSE)
	{
		if(GetPlayerVehicleID(playerid) == g_HouseInfo[house][E_HOUSE_CAR]) { g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] += 30; }
	}
	RemovePlayerAttachedObject(playerid,1);
	format(string, sizeof(string), "%s заправляет транспорт бензином с канистры", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:fill(playerid, const params[]) // audit pawn.cmd
{
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid))) return true;
	for(new b = 0; b < sizeof(g_FuelStationInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[b][E_FUEL_ENTRANCE_X], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Z]))
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
			if(g_VehicleFuel[GetPlayerVehicleID(playerid)] >= 200) return SendClientMessage(playerid, CGRADD, "Ваш бак уже полон.");
			if(!IsPlayerInAnyVehicle(playerid)) return	SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
			if(g_FuelStationInfo[b][E_FUEL_OWNED] == 1 && g_FuelStationInfo[b][E_FUEL_LOCKED] == 1) return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
			new fuelAmount = 200 - g_VehicleFuel[GetPlayerVehicleID(playerid)];
			new price = fuelAmount * g_FuelStationInfo[b][E_FUEL_LITER_PRICE];
			if(g_FuelStationInfo[b][E_FUEL_OWNED] == 1 && g_FuelStationInfo[b][E_FUEL_STOCK] < fuelAmount) return SendClientMessage(playerid,CGRADD,"Данная заправка не работает");
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < price) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
			KillTimer(g_RefuelTimer[playerid]);
			g_RefuelTimer[playerid] = SetTimerEx("RefuelTimer",10000,false,"%i",playerid);
			GameTextForPlayer(playerid, "~w~Please Wait", 10000, GAME_TEXT_SUBTITLE);
			TogglePlayerControllable(playerid, false);
			return true;
		}
	}
	return true;
}

public RefuelTimer(playerid)
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	TogglePlayerControllable(playerid, true);
	KillTimer(g_RefuelTimer[playerid]);
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	if(g_VehicleFuel[GetPlayerVehicleID(playerid)] >= 200) return SendClientMessage(playerid, CGRADD, "Ваш бак уже полон.");
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	for(new b = 0; b < sizeof(g_FuelStationInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[b][E_FUEL_ENTRANCE_X], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Z]))
		{
			if(g_FuelStationInfo[b][E_FUEL_OWNED] == 0)
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 3000) return SendClientMessage(playerid,CGRADD,"Вам необходимо иметь 3000$, чтобы залить полный бак");
				g_VehicleFuel[GetPlayerVehicleID(playerid)] = 200;
				GivePlayerMoneyAC(playerid,-3000);
				SendClientMessage(playerid,CBLUEE,"Вы залили полный бак за 3000$");
				if(house !=NO_HOUSE) { if(GetPlayerVehicleID(playerid) == g_HouseInfo[house][E_HOUSE_CAR]) { g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = 100; } }
				return true;
			}
			if(g_FuelStationInfo[b][E_FUEL_LOCKED] == 1) return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
			new fuelAmount = 200 - g_VehicleFuel[GetPlayerVehicleID(playerid)];
			new price = fuelAmount * g_FuelStationInfo[b][E_FUEL_LITER_PRICE];
			if(g_FuelStationInfo[b][E_FUEL_STOCK] < fuelAmount) return SendClientMessage(playerid,CGRADD,"Данная заправка не работает");
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < price) return SendClientMessage(playerid,CGRADD,"Вам необходимо $%i, чтобы заправиться",price);
			g_FuelStationInfo[b][E_FUEL_INCOME] += price;
			GivePlayerMoneyAC(playerid,-price);
			g_FuelStationInfo[b][E_FUEL_STOCK] -= fuelAmount;
			g_VehicleFuel[GetPlayerVehicleID(playerid)] += fuelAmount;
			g_FuelStationInfo[b][E_FUEL_CLOSED_HOURS] = 0;
			SendClientMessage(playerid,CBLUEE,"Вы залили полный бак за $%i", price);
			if(house !=NO_HOUSE) { if(GetPlayerVehicleID(playerid) == g_HouseInfo[house][E_HOUSE_CAR]) { g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = 200; } }
			return true;
		}
	}
	return true;
}
