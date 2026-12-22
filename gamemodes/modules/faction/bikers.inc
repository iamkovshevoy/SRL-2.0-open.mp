/*
	SRL - faction/bikers
	Байкеры
*/
#if defined _srl_faction_bikers_included
	#endinput
#endif
#define _srl_faction_bikers_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid >= g_BikerGunPickup[0] && pickupid <= g_BikerGunPickup[1])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_BIKER) return SendClientMessage(playerid, CGRADD,"Вы не байкер.");
		if(g_GunTakeDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");
		if(g_MaterialsStorage[14] < 250) return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		GivePlayerWeaponAC(playerid, 5, 1);
		GivePlayerWeaponAC(playerid, 25, 50);
		GivePlayerWeaponAC(playerid, 24, 100);
		GivePlayerWeaponAC(playerid, 29, 100);
		g_MaterialsStorage[14] -=250;
		SendClientMessage(playerid, CBLUE,"Вы взяли со склада байкеров:");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Deagle: 100 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Дробовик: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- MP5: 100 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Бита");
		g_GunTakeDelay[playerid] = gettime() + 300;
		return true;
	}
	return 1;
}

hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	if(g_HijackMission[playerid])
	{

		switch(g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN])
		{
			case 1..5: GivePlayerMoneyAC(playerid, 1000);
			case 6..10: GivePlayerMoneyAC(playerid, 2000);
			case 11..15: GivePlayerMoneyAC(playerid, 3000);
			case 16..30: GivePlayerMoneyAC(playerid, 4000);
			default: GivePlayerMoneyAC(playerid, 5000);
		}
		SendClientMessage(playerid,CYELLOW,"Отличная работа! Получи свои бабки мужик!");
		g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN] +=1;
		SendClientMessage(playerid,CBLUEE,"Статистика: {FFFFFF}Ты всего угнал %i машин",g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN]);
		g_IsStolenVehicle[GetPlayerVehicleID(playerid)] = true;
		UnlockCar(GetPlayerVehicleID(playerid));
		g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = true;
		g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = true;
		SetVehicleParamsEx(GetPlayerVehicleID(playerid),0,0,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
		RemovePlayerFromVehicleAC(playerid);
		g_HijackMission[playerid] = false;
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ БАЙКЕРЫ ] ---------------------------------------------
	if(enteredVehicle >= g_BikerVehicles[0] && enteredVehicle <= g_BikerVehicles[16])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не байкер, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnSpawnPlace(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_BIKER) return 1;
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) { SpawnPlayerAt(playerid, -309.0035,1299.6584,53.6643, 267.6516, 0, 0); }
	else if(g_BusinessInfo[36][E_BUSINESS_OWNED] == 1) { SpawnPlayerAt(playerid, 1207.1439,-38.9815,1000.9531, 359.8865, 3, 19); } // В бизнесе
	else { SpawnPlayerAt(playerid, -86.8599,1375.1520,10.2734, 274.2319, 0, 0); }
	return Y_HOOKS_BREAK_RETURN_0;
}

CMD:hijack(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_BIKER) return SendClientMessage(playerid, CGRADD,"Вы не байкер.");
	if(g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN] > gettime() ) return SendClientMessage(playerid, CGRADD,"Взламывать авто можно раз в 30 минут");
	new vehicleId = GetNearestCar(playerid);
	if(vehicleId <= 0) return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");
	if(g_IsHouseVehicle[vehicleId] != true) return SendClientMessage(playerid, CGRADD,"Разрешено угонять только домашние авто");
	if(IsMotorcycle(vehicleId)) return SendClientMessage(playerid, CBLUEE, "Нельзя угнать данный вид транспорта");
	if(g_IsVehicleLocked[vehicleId] == false) return SendClientMessage(playerid, CGRADD,"Транспорт уже открыт");
	new chance = random(50);
	ApplyAnimation(playerid,"ped","roadcross_gang",4.0, false, false, false, false, 0 ,SYNC_ALL);
	if(chance <  25)
	{
		format(string, sizeof(string), "- %s попытался(ась) взломать замок | {F71414}Неудачно", PLAYER_NAME(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	}
	else if(chance >= 25)
	{
		SendClientMessage(playerid, CBLUEE, "Садись в машину и бестрее угоняй её! (/stealing)");
		GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
		PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
		UnlockCar(vehicleId);
		g_IsVehicleLocked[vehicleId] = false;
		g_VehicleLockIndicator[vehicleId] = false;
		format(string, sizeof(string), "- %s попытался(ась) взломать замок | {54F714}Удачно", PLAYER_NAME(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	}
	g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN] = gettime() + 1800;
	return true;
}

CMD:stealing(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_BIKER) return SendClientMessage(playerid, CGRADD,"Вы не байкер.");
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");
	if(g_IsStolenVehicle[GetPlayerVehicleID(playerid)] == true) return SendClientMessage(playerid, CGRADD, "Эта машина уже была угнана. Повторный угон невозможен");
	if(GetPlayerVehicleID(playerid) == g_HouseInfo[ g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]) return SendClientMessage(playerid, CGRADD, "Нельзя угнать собственный автомобиль.");
	if(g_IsHouseVehicle[GetPlayerVehicleID(playerid)] != true) return SendClientMessage(playerid, CGRADD,"Разрешено угонять только домашние авто");
	SetPlayerRaceCP(playerid,CP_TYPE:1,214.5340,-262.4472,1.5781, 0,0,0,5);
	SendClientMessage(playerid, CBLUEE,"Пригони машину в указанную точку и получи за это сумму денег");
	g_HijackMission[playerid] = true;
	return true;
}

CMD:robcar(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerInGang(playerid)) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);
	if(IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");
	if(g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN] > gettime() ) return SendClientMessage(playerid, CGRADD,"Грабить можно раз в 30 минут");
	new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: independent of the zone, evaluated once
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(inGangZone || (IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]))
		{
			new vehicleId = GetNearestCar(playerid);
			if(IsMotorcycle(vehicleId)) return SendClientMessage(playerid, CGRADD, "В транспорте ничего нет");
			if(vehicleId <= 0) return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");
			if (!IsPoliceCar(vehicleId)) return SendClientMessage(playerid, CGRADD, "Это не полицейская машина.");
			if(g_IsRobbedVehicle[vehicleId] == true) return SendClientMessage(playerid, CGRADD, "В данной машине ничего нет");
			new Float:vehicleX, Float:vehicleY, Float:vehicleZ;
			new panelDamage, tireDamage;
			GetVehiclePos(vehicleId, vehicleX, vehicleY, vehicleZ);
			format(string, sizeof(string), "{B2AAE3}Машина ограблена бандой:\n%s",GetGangName(g_PlayerInfo[playerid][E_PLAYER_FACTION]));
			g_RobbedVehicleLabel[vehicleId] = Create3DText(string,0x008080FF,vehicleX,vehicleY,vehicleZ,5,0);
			AttachLabelToVehicle(g_RobbedVehicleLabel[vehicleId], vehicleId, 0.0, 0.0, 1.5);
			g_IsRobbedVehicle[vehicleId] = true;
			GetVehicleDamageStatus(vehicleId, VEHICLE_PANEL_STATUS:panelDamage, VEHICLE_DOOR_STATUS:g_VehicleDoors, VEHICLE_LIGHT_STATUS:g_VehicleLights, VEHICLE_TYRE_STATUS:tireDamage);
			UpdateVehicleDamageStatus(vehicleId, VEHICLE_PANEL_STATUS:15, VEHICLE_DOOR_STATUS:1, VEHICLE_LIGHT_STATUS:15, VEHICLE_TYRE_STATUS:15);
			g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN] =gettime()+ 1800;
			SetPlayerSkin(playerid,282);
			SetPlayerColor(playerid, CDBLUE);
			GivePlayerRankPoint(playerid);
			RemovePlayerAttachedObject(playerid,0);
		}
	}
	return true;
}
