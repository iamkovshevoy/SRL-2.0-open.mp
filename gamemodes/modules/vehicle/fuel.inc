#if defined _srl_vehicle_fuel_included
	#endinput
#endif
#define _srl_vehicle_fuel_included

#include <YSI_Coding\y_hooks>

forward RefuelTimer(playerid);

new refuel_timer[MAX_PLAYERS];



hook OnPlayerDisconnect(playerid, reason)
{
	KillTimer(refuel_timer[playerid]);

	return 1;
}


public RefuelTimer(playerid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	TogglePlayerControllable(playerid, true);
	KillTimer(refuel_timer[playerid]);


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(vehicle_fuel[GetPlayerVehicleID(playerid)] >= 200)
		return SendClientMessage(playerid, CGRADD, "Ваш бак уже полон.");


	new house = player_info[playerid][pd_house];

	for(new b = 0; b < sizeof fuel_station_info; b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[b][fsd_entrance_x], fuel_station_info[b][fsd_entrance_y], fuel_station_info[b][fsd_entrance_z]))
		{
			if(fuel_station_info[b][fsd_owned] == 0)
			{
				if(player_info[playerid][pd_cash] < 3000)
					return SendClientMessage(playerid, CGRADD, "Вам необходимо иметь 3000$, чтобы залить полный бак");


				vehicle_fuel[GetPlayerVehicleID(playerid)] = 200;


				GivePlayerMoneyAC(playerid, -3000);
				SendClientMessage(playerid, CBLUEE, "Вы залили полный бак за 3000$");


				if(house != NO_HOUSE)
				{
					if(GetPlayerVehicleID(playerid) == house_info[house][hd_car])
						player_info[playerid][pd_car_fuel] = 100;
				}


				return 1;
			}


			if(fuel_station_info[b][fsd_locked] == 1)
				return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);


			new
				fuel_amount = 200 - vehicle_fuel[GetPlayerVehicleID(playerid)],
				price = fuel_amount * fuel_station_info[b][fsd_liter_price];

			if(fuel_station_info[b][fsd_stock] < fuel_amount)
				return SendClientMessage(playerid, CGRADD, "Данная заправка не работает");


			if(player_info[playerid][pd_cash] < price)
				return SendClientMessage(playerid, CGRADD, "Вам необходимо $%i, чтобы заправиться", price);


			fuel_station_info[b][fsd_income] += price;


			GivePlayerMoneyAC(playerid, -price);


			fuel_station_info[b][fsd_stock] -= fuel_amount;
			vehicle_fuel[GetPlayerVehicleID(playerid)] += fuel_amount;
			fuel_station_info[b][fsd_closed_hours] = 0;


			SendClientMessage(playerid, CBLUEE, "Вы залили полный бак за $%i", price);


			if(house != NO_HOUSE)
			{
				if(GetPlayerVehicleID(playerid) == house_info[house][hd_car])
					player_info[playerid][pd_car_fuel] = 200;
			}


			return 1;
		}
	}


	return 1;
}



CMD:get(playerid, const params[])
{
	new option[128];

	if(sscanf(params, "s[128]", option))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /get fuel / guns");


	if(strcmp(option, "fuel", true) == 0)
	{
		for(new i = 0; i < sizeof fuel_station_info; i++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[i][fsd_entrance_x], fuel_station_info[i][fsd_entrance_y], fuel_station_info[i][fsd_entrance_z]))
			{
				if(fuel_station_info[i][fsd_owned] == 0)
					return GameTextForPlayer(playerid, "~w~Filling ~r~Locked", 5000, GAME_TEXT_NOTICE);


				if(fuel_station_info[i][fsd_stock] < 30)
					return SendClientMessage(playerid, CGRADD, "Данная заправка не работает");


				if(jerrycan[playerid])
					return SendClientMessage(playerid, CGRADD, "У вас уже есть канистра.");


				if(player_info[playerid][pd_cash] < 30 * fuel_station_info[i][fsd_liter_price])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				fuel_station_info[i][fsd_income] += 30 * fuel_station_info[i][fsd_liter_price];
				player_info[playerid][pd_cash] -= 30 * fuel_station_info[i][fsd_liter_price];
				fuel_station_info[i][fsd_stock] -= 30;

				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы купили 30 литров бензина за $%i",
					30 * fuel_station_info[i][fsd_liter_price]
				);


				jerrycan[playerid] = true;


				SetPlayerAttachedObject(
					playerid,
					1,
					1650,
					6,
					0.085137,
					0.025393,
					0.000000,
					349.523437,
					281.280456,
					0.000000,
					1.000000,
					1.000000,
					1.000000
				);


				return 1;
			}
		}
	}

	else if(strcmp(option, "guns", true) == 0)
	{
		if(!IsPlayerInGang(playerid))
			return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


		if(player_info[playerid][pd_jailed] != 0)
			return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


		if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211))
		{
			if(GetPlayerVirtualWorld(playerid) == 1)
				return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
		}


		new in_gang_zone = IsPlayerInGangTerritory(playerid);

		for(new i = 1; i < sizeof gang_zone_info; i++)
		{
			if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
			{
				Dialog_Open(
					playerid,
					Dialog:GetWeaponSelect,
					DIALOG_STYLE_LIST,
					"{30C3F0}Выберите оружие:",
					"- Deagle\t[ 50п. - 100 м. ]\n- Shotgun\t[ 50п. - 100 м. ]\n- M4\t\t[ 100п. - 200 м. ]\n- AK-47\t\t[ 100п. - 200 м. ]\n- Mp5\t\t[ 200п. - 400м. ]\n- Sdpistol\t[ 100п. - 200м. ]",
					"Сделать",
					BUTTON_CANCEL
				);

				return 1;
			}
		}
	}


	return 1;
}


CMD:fillcar(playerid, const params[])
{
	new string[160];

	if(!IsPlayerConnected(playerid))
		return 1;


	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		return 1;


	if(!jerrycan[playerid])
		return SendClientMessage(playerid, CGRADD, "У вас нет канистры.");


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(vehicle_fuel[GetPlayerVehicleID(playerid)] >= 200)
		return SendClientMessage(playerid, CGRADD, "Бак автомобиля полон");


	SendClientMessage(playerid, CBLUEE, "Вы заправили ваш автомобиль 30 литрами бензина");


	vehicle_fuel[GetPlayerVehicleID(playerid)] += 30;
	jerrycan[playerid] = false;

	new house = player_info[playerid][pd_house];

	if(house != NO_HOUSE)
	{
		if(GetPlayerVehicleID(playerid) == house_info[house][hd_car])
			player_info[playerid][pd_car_fuel] += 30;
	}


	RemovePlayerAttachedObject(playerid, 1);
	format(string, sizeof string, "%s заправляет транспорт бензином с канистры", PlayerName(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:fill(playerid, const params[])
{
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		return 1;


	for(new b = 0; b < sizeof fuel_station_info; b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[b][fsd_entrance_x], fuel_station_info[b][fsd_entrance_y], fuel_station_info[b][fsd_entrance_z]))
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
				return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


			if(vehicle_fuel[GetPlayerVehicleID(playerid)] >= 200)
				return SendClientMessage(playerid, CGRADD, "Ваш бак уже полон.");


			if(!IsPlayerInAnyVehicle(playerid))
				return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


			if(fuel_station_info[b][fsd_owned] == 1)
			{
				if(fuel_station_info[b][fsd_locked] == 1)
					return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
			}


			new
				fuel_amount = 200 - vehicle_fuel[GetPlayerVehicleID(playerid)],
				price = fuel_amount * fuel_station_info[b][fsd_liter_price];

			if(fuel_station_info[b][fsd_owned] == 1)
			{
				if(fuel_station_info[b][fsd_stock] < fuel_amount)
					return SendClientMessage(playerid, CGRADD, "Данная заправка не работает");
			}


			if(player_info[playerid][pd_cash] < price)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			KillTimer(refuel_timer[playerid]);


			refuel_timer[playerid] = SetTimerEx("RefuelTimer", 10000, false, "%i", playerid);


			GameTextForPlayer(playerid, "~w~Please Wait", 10000, GAME_TEXT_SUBTITLE);
			TogglePlayerControllable(playerid, false);


			return 1;
		}
	}


	return 1;
}
