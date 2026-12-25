#if defined _srl_job_taxi_included
	#endinput
#endif
#define _srl_job_taxi_included

#include <YSI_Coding\y_hooks>



hook OnPlayerOnFoot(playerid)
{
	if(transport_duty[playerid] != 0)
		SetVehicleToRespawn(GetPlayerVehicleID(playerid));

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= taxi_vehicles[0])
	{
		if(entered_vehicle <= taxi_vehicles[61])
		{
			if(player_info[playerid][pd_job] == JOB_TAXI && player_info[playerid][pd_faction] == F_NONE)
			{
				if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
				{
					if(transport_duty[playerid] == 0)
					{
						TogglePlayerControllable(playerid, false);
						Dialog_Open(
							playerid,
							Dialog:RentCar,
							DIALOG_STYLE_MSGBOX,
							"{30C3F0}Аренда такси:",
							"{FFFFFF}Стоимость аренды такси {3FEB1C}250$",
							"Снять",
							BUTTON_CANCEL
						);
						SendClientMessage(playerid, CYELLOW, "Чтобы начать рабочий день, введите: {FFFFFF}/fare");
					}
				}
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не таксист, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(transport_duty[playerid] == 1)
	{
		Delete3DText(job_labels[playerid][1]);


		transport_duty[playerid] = 0;


		SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(transport_duty[playerid] == 1)
		Delete3DText(job_labels[playerid][1]);

	return 1;
}


hook OnSpawnReset(playerid)
{
	map_point_set[playerid] = false;
	transport_duty[playerid] = 0;
	taxi_driver[playerid] = NO_TARGET;

	return 1;
}


public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	if(transport_duty[playerid] == 1)
		return 1;


	if(!IsPlayerInAnyVehicle(playerid))
	{
		if(player_info[playerid][pd_admin_level] >= 2)
		{
			teleport_grace_time[playerid] = 6;


			SetPlayerPosFindZ(playerid, fX, fY, fZ);
		}
	}


	if(taxi_driver[playerid] != NO_TARGET)
	{
		if(checkpoint_active[taxi_driver[playerid]])
			return SendClientMessage(playerid, CGRADD, "Водителю такси уже проложен маршрут");


		if(map_point_set[playerid])
			return SendClientMessage(playerid, CGRADD, "У вас уже отмечена точка на карте");


		map_point_set[playerid] = true;


		SendClientMessage(
			taxi_driver[playerid],
			CBLUEE,
			"Внимание! Пассажир %s отметил место назначения на карте красной меткой",
			PlayerName(playerid)
		);


		checkpoint_active[taxi_driver[playerid]] = true;


		SetPlayerCP(taxi_driver[playerid], fX, fY, fZ, 5);
		SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");


		return 1;
	}


	return 1;
}



DialogCreate:TaxiMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TaxiMenu,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Такси:",
		"{FFFFFF}Оцените работу таксиста:",
		"Хорошо",
		"Плохо"
	);
}

DialogResponse:TaxiMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!IsPlayerConnected(taxi_driver[playerid]))
		return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера.");


	if(response)
	{
		if(rated_taxi_driver[playerid] == taxi_driver[playerid])
		{
			DisablePlayerCP(taxi_driver[playerid]);


			checkpoint_active[taxi_driver[playerid]] = false;
			taxi_driver[playerid] = NO_TARGET;
			map_point_set[playerid] = false;


			SendClientMessage(playerid, CGRADD, "Вы уже оценивали данного таксиста");


			return 1;
		}


		SendClientMessage(
			taxi_driver[playerid],
			CBLUEE,
			"Клиент %s оценил вашу работу на 'Хорошо'",
			PlayerName(playerid)
		);
		DisablePlayerCP(taxi_driver[playerid]);


		checkpoint_active[taxi_driver[playerid]] = false;
		player_info[taxi_driver[playerid]][pd_taxi_exp] += 1;

		new
			exp = player_info[taxi_driver[playerid]][pd_taxi_exp],
			next_level = player_info[taxi_driver[playerid]][pd_taxi_level] + 1,
			exp_needed = next_level * level_exp;

		if(exp >= exp_needed)
		{
			SendClientMessage(taxi_driver[playerid], CUSAGE, "Поздравляем! Ваш скилл таксиста повысился");


			player_info[taxi_driver[playerid]][pd_taxi_level] += 1;
			player_info[taxi_driver[playerid]][pd_taxi_exp] = 1;
		}


		rated_taxi_driver[playerid] = taxi_driver[playerid];
		taxi_client_count[taxi_driver[playerid]] += 1;


		SendClientMessage(playerid, CGREEN, "Вы оценили работу таксиста на 'Хорошо'");


		taxi_driver[playerid] = NO_TARGET;
		map_point_set[playerid] = false;


		return 1;
	}
	else
	{
		if(rated_taxi_driver[playerid] == taxi_driver[playerid])
		{
			DisablePlayerCP(taxi_driver[playerid]);


			checkpoint_active[taxi_driver[playerid]] = false;
			taxi_driver[playerid] = NO_TARGET;
			map_point_set[playerid] = false;


			SendClientMessage(playerid, CGRADD, "Вы уже оценивали данного таксиста");


			return 1;
		}


		DisablePlayerCP(taxi_driver[playerid]);


		checkpoint_active[taxi_driver[playerid]] = false;
		rated_taxi_driver[playerid] = taxi_driver[playerid];


		SendClientMessage(
			taxi_driver[playerid],
			CBLUEE,
			"Клиент %s оценил вашу работу на 'Плохо'",
			PlayerName(playerid)
		);
		SendClientMessage(playerid, CREDD, "Вы оценили работу таксиста на 'Плохо'");


		taxi_driver[playerid] = NO_TARGET;
		map_point_set[playerid] = false;


		return 1;
	}
}



CMD:taxiskill(playerid, const params[])
{
	if(player_info[playerid][pd_job] != JOB_TAXI)
		return SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");


	new
		next_level = player_info[playerid][pd_taxi_level] + 1,
		exp_needed = next_level * level_exp;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Ваш уровень таксиста %i. До следующего уровня осталось %i/%i exp. Клиентов: %i",
		player_info[playerid][pd_taxi_level],
		player_info[playerid][pd_taxi_exp],
		exp_needed,
		taxi_client_count[playerid]
	);


	return 1;
}


CMD:fare(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_job] != JOB_TAXI)
		return SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");


	if(transport_duty[playerid] == 1)
	{
		Delete3DText(job_labels[playerid][1]);


		transport_duty[playerid] = 0;


		SendClientMessage(playerid, CBLUEE, "Рабочий день завершен.");


		return 1;
	}


	if(GetPlayerVehicleID(playerid) >= taxi_vehicles[0] && GetPlayerVehicleID(playerid) <= taxi_vehicles[61])
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
			{
				if(transport_duty[playerid] == 0)
				{
					TogglePlayerControllable(playerid, false);
					Dialog_Open(
						playerid,
						Dialog:RentCar,
						DIALOG_STYLE_MSGBOX,
						"{30C3F0}Аренда такси:",
						"{FFFFFF}Стоимость аренды такси {3FEB1C}250$",
						"Снять",
						BUTTON_CANCEL
					);

					return 1;
				}
			}


			new
				Float:vehicle_x,
				Float:vehicle_y,
				Float:vehicle_z;

			GetVehiclePos(GetPlayerVehicleID(playerid), vehicle_x, vehicle_y, vehicle_z);
			format(string, sizeof string, "Водитель такси %s вышел на работу", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			transport_duty[playerid] = 1;


			format(
				string,
				sizeof string,
				"Бесплатное такси\n{3CF536}Уровень таксиста: {FFFFFF}%i",
				player_info[playerid][pd_taxi_level]
			);


			job_labels[playerid][1] = Create3DText(string, CYELLOW, vehicle_x, vehicle_y, vehicle_z, 20, 0);

			AttachLabelToVehicle(job_labels[playerid][1], GetPlayerVehicleID(playerid), 0.0, 0.0, 1.3);


			return 1;
		}
		else
			return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
}
