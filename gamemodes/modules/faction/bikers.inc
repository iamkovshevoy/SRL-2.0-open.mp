#if defined _srl_faction_bikers_included
	#endinput
#endif
#define _srl_faction_bikers_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid >= biker_gun_pickup[0])
	{
		if(pickupid <= biker_gun_pickup[1])
		{
			if(player_info[playerid][pd_faction] != F_BIKER)
				return SendClientMessage(playerid, CGRADD, "Вы не байкер.");


			if(gun_take_delay[playerid] > gettime())
				return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


			if(materials_storage[14] < 250)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			GivePlayerWeaponAC(playerid, 5, 1);
			GivePlayerWeaponAC(playerid, 25, 50);
			GivePlayerWeaponAC(playerid, 24, 100);
			GivePlayerWeaponAC(playerid, 29, 100);


			materials_storage[14] -= 250;


			SendClientMessage(playerid, CBLUE, "Вы взяли со склада байкеров:");
			SendClientMessage(playerid, 0xFFBD9DAA, "- Deagle: 100 п.");
			SendClientMessage(playerid, 0xFFBD9DAA, "- Дробовик: 50 п.");
			SendClientMessage(playerid, 0xFFBD9DAA, "- MP5: 100 п.");
			SendClientMessage(playerid, 0xFFBD9DAA, "- Бита");


			gun_take_delay[playerid] = gettime() + 300;


			return 1;
		}
	}

	return 1;
}


hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	if(hijack_mission[playerid])
	{
		switch(player_info[playerid][pd_cars_stolen])
		{
			case 1..5:
				GivePlayerMoneyAC(playerid, 1000);

			case 6..10:
				GivePlayerMoneyAC(playerid, 2000);

			case 11..15:
				GivePlayerMoneyAC(playerid, 3000);

			case 16..30:
				GivePlayerMoneyAC(playerid, 4000);

			default:
				GivePlayerMoneyAC(playerid, 5000);
		}


		SendClientMessage(playerid, CYELLOW, "Отличная работа! Получи свои бабки мужик!");


		player_info[playerid][pd_cars_stolen] += 1;

		SendClientMessage(
			playerid,
			CBLUEE,
			"Статистика: {FFFFFF}Ты всего угнал %i машин",
			player_info[playerid][pd_cars_stolen]
		);


		is_stolen_vehicle[GetPlayerVehicleID(playerid)] = true;


		UnlockCar(GetPlayerVehicleID(playerid));


		is_vehicle_locked[GetPlayerVehicleID(playerid)] = true;
		vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = true;


		SetVehicleParamsEx(
			GetPlayerVehicleID(playerid),
			0,
			0,
			vehicle_alarm,
			vehicle_doors,
			vehicle_bonnet,
			vehicle_boot,
			vehicle_objective
		);
		RemovePlayerFromVehicleAC(playerid);


		hijack_mission[playerid] = false;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= biker_vehicles[0])
	{
		if(entered_vehicle <= biker_vehicles[16])
		{
			if(player_info[playerid][pd_faction] == F_BIKER)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не байкер, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}

	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(player_info[playerid][pd_faction] != F_BIKER)
		return 1;


	if(player_info[playerid][pd_rank] < 5)
		SpawnPlayerAt(playerid, -309.0035, 1299.6584, 53.6643, 267.6516, 0, 0);

	else if(business_info[36][bd_owned] == 1)
		SpawnPlayerAt(playerid, 1207.1439, -38.9815, 1000.9531, 359.8865, 3, 19);

	else
		SpawnPlayerAt(playerid, -86.8599, 1375.1520, 10.2734, 274.2319, 0, 0);


	return Y_HOOKS_BREAK_RETURN_0;
}



CMD:hijack(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_faction] != F_BIKER)
		return SendClientMessage(playerid, CGRADD, "Вы не байкер.");


	if(player_info[playerid][pd_hijack_cooldown] > gettime())
		return SendClientMessage(playerid, CGRADD, "Взламывать авто можно раз в 30 минут");


	new vehicle_id = GetNearestCar(playerid);

	if(vehicle_id <= 0)
		return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");


	if(!is_house_vehicle[vehicle_id])
		return SendClientMessage(playerid, CGRADD, "Разрешено угонять только домашние авто");


	if(IsMotorcycle(vehicle_id))
		return SendClientMessage(playerid, CBLUEE, "Нельзя угнать данный вид транспорта");


	if(!is_vehicle_locked[vehicle_id])
		return SendClientMessage(playerid, CGRADD, "Транспорт уже открыт");


	new chance = random(50);

	ApplyAnimation(playerid, "ped", "roadcross_gang", 4.0, false, false, false, false, 0, SYNC_ALL);


	if(chance < 25)
	{
		format(string, sizeof string, "- %s попытался(ась) взломать замок | {F71414}Неудачно", PlayerName(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	}

	else if(chance >= 25)
	{
		SendClientMessage(playerid, CBLUEE, "Садись в машину и бестрее угоняй её! (/stealing)");
		GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
		PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
		UnlockCar(vehicle_id);


		is_vehicle_locked[vehicle_id] = false;
		vehicle_lock_indicator[vehicle_id] = false;


		format(string, sizeof string, "- %s попытался(ась) взломать замок | {54F714}Удачно", PlayerName(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	}


	player_info[playerid][pd_hijack_cooldown] = gettime() + 1800;


	return 1;
}


CMD:stealing(playerid, const params[])
{
	if(player_info[playerid][pd_faction] != F_BIKER)
		return SendClientMessage(playerid, CGRADD, "Вы не байкер.");


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");


	if(is_stolen_vehicle[GetPlayerVehicleID(playerid)])
		return SendClientMessage(playerid, CGRADD, "Эта машина уже была угнана. Повторный угон невозможен");


	if(GetPlayerVehicleID(playerid) == house_info[player_info[playerid][pd_house]][hd_car])
		return SendClientMessage(playerid, CGRADD, "Нельзя угнать собственный автомобиль.");


	if(!is_house_vehicle[GetPlayerVehicleID(playerid)])
		return SendClientMessage(playerid, CGRADD, "Разрешено угонять только домашние авто");


	SetPlayerRaceCP(playerid, CP_TYPE:1, 214.5340, -262.4472, 1.5781, 0, 0, 0, 5);
	SendClientMessage(playerid, CBLUEE, "Пригони машину в указанную точку и получи за это сумму денег");


	hijack_mission[playerid] = true;


	return 1;
}


CMD:robcar(playerid, const params[])
{
	new string[160];

	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");


	if(player_info[playerid][pd_rob_cooldown] > gettime())
		return SendClientMessage(playerid, CGRADD, "Грабить можно раз в 30 минут");


	new in_gang_zone = IsPlayerInGangTerritory(playerid);

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
		{
			new vehicle_id = GetNearestCar(playerid);

			if(IsMotorcycle(vehicle_id))
				return SendClientMessage(playerid, CGRADD, "В транспорте ничего нет");


			if(vehicle_id <= 0)
				return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");


			if(!IsPoliceCar(vehicle_id))
				return SendClientMessage(playerid, CGRADD, "Это не полицейская машина.");


			if(is_robbed_vehicle[vehicle_id])
				return SendClientMessage(playerid, CGRADD, "В данной машине ничего нет");


			new
				Float:vehicle_x,
				Float:vehicle_y,
				Float:vehicle_z,
				panel_damage,
				tire_damage;

			GetVehiclePos(vehicle_id, vehicle_x, vehicle_y, vehicle_z);
			format(
				string,
				sizeof string,
				"{B2AAE3}Машина ограблена бандой:\n%s",
				GetGangName(player_info[playerid][pd_faction])
			);


			robbed_vehicle_label[vehicle_id] = Create3DText(string, 0x008080FF, vehicle_x, vehicle_y, vehicle_z, 5, 0);

			AttachLabelToVehicle(robbed_vehicle_label[vehicle_id], vehicle_id, 0.0, 0.0, 1.5);


			is_robbed_vehicle[vehicle_id] = true;


			GetVehicleDamageStatus(
				vehicle_id,
				VEHICLE_PANEL_STATUS:panel_damage,
				VEHICLE_DOOR_STATUS:vehicle_doors,
				VEHICLE_LIGHT_STATUS:vehicle_lights,
				VEHICLE_TYRE_STATUS:tire_damage
			);
			UpdateVehicleDamageStatus(
				vehicle_id,
				VEHICLE_PANEL_STATUS:15,
				VEHICLE_DOOR_STATUS:1,
				VEHICLE_LIGHT_STATUS:15,
				VEHICLE_TYRE_STATUS:15
			);


			player_info[playerid][pd_rob_cooldown] = gettime() + 1800;


			SetPlayerSkin(playerid, 282);
			SetPlayerColor(playerid, CDBLUE);
			GivePlayerRankPoint(playerid);
			RemovePlayerAttachedObject(playerid, 0);
		}
	}


	return 1;
}
