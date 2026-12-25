#if defined _srl_job_mechanic_included
	#endinput
#endif
#define _srl_job_mechanic_included

#include <YSI_Coding\y_hooks>

new mechanic_refill_price[MAX_PLAYERS];



hook OnPlayerOnFoot(playerid)
{
	if(player_info[playerid][pd_job] == JOB_MECHANIC)
	{
		if(fuel_contract[playerid])
		{
			Delete3DText(job_labels[playerid][2]);


			fuel_contract[playerid] = false;


			SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");
		}
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= mechanic_vehicles[0])
	{
		if(entered_vehicle <= mechanic_vehicles[12])
		{
			if(player_info[playerid][pd_job] == JOB_MECHANIC && player_info[playerid][pd_faction] == F_NONE)
			{
				if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
				{
					Dialog_Open(
						playerid,
						Dialog:RentCar,
						DIALOG_STYLE_MSGBOX,
						"{30C3F0}Аренда машины:",
						"{FFFFFF}Стоимость аренды машины {27F535}500$",
						"Снять",
						BUTTON_CANCEL
					);
					TogglePlayerControllable(playerid, false);

					return Y_HOOKS_BREAK_RETURN_0;
				}
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не механик, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(fuel_contract[playerid])
	{
		Delete3DText(job_labels[playerid][2]);


		fuel_contract[playerid] = false;


		SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(player_info[playerid][pd_job] == JOB_MECHANIC)
	{
		if(fuel_contract[playerid])
			Delete3DText(job_labels[playerid][2]);
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	fuel_station_contract[playerid] = NO_TARGET;

	return 1;
}



CMD:gcontract(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_job] != JOB_FOREMAN)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(!loader_job[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы не вышли на работу.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gcontract [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!IsPlayerNearPlayer(5.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_faction] > 0)
		return SendClientMessage(playerid, CGRADD, "Данный человек в организации.");


	if(player_info[target_id][pd_job] == JOB_FOREMAN)
		return SendClientMessage(playerid, CGRADD, "Данный человек является прорабом.");


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(job_foreman[target_id] != NO_TARGET)
		return SendClientMessage(playerid, CGRADD, "Этот игрок уже работает на другого прораба.");


	if(!loader_job[target_id])
		return SendClientMessage(playerid, CGRADD, "Этот игрок не на работе.");


	SendClientMessage(target_id, CBLUEE, "%s предлагает вам работать под его руководством", PlayerName(playerid));
	SendClientMessage(target_id, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(
		string,
		sizeof string,
		"%s предлагает %s'у работать под его руководством",
		PlayerName(playerid),
		PlayerName(target_id)
	);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	foreman_offer[target_id] = playerid;
	offer_type[target_id] = 8;


	return 1;
}


CMD:mcontract(playerid, const params[])
{
	new string[256];

	if(player_info[playerid][pd_job] != JOB_MECHANIC)
		return SendClientMessage(playerid, CGRADD, "Вы не механик.");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине механика.");


	if(fuel_contract[playerid])
	{
		Delete3DText(job_labels[playerid][2]);


		mechanic_refill_price[playerid] = 0;
		fuel_contract[playerid] = false;


		SendClientMessage(
			playerid,
			CREDD,
			"Вы разорвали контракт с %s",
			fuel_station_info[fuel_station_contract[playerid]][fsd_name]
		);


		fuel_station_contract[playerid] = NO_TARGET;


		return 1;
	}


	for(new b = 0; b < sizeof fuel_station_info; b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[b][fsd_entrance_x], fuel_station_info[b][fsd_entrance_y], fuel_station_info[b][fsd_entrance_z]))
		{
			if(fuel_station_info[b][fsd_owner] == 0)
				return SendClientMessage(playerid, CGRADD, "У заправки нет владельца");


			if(fuel_station_info[b][fsd_stock] <= 0)
				return SendClientMessage(playerid, CGRADD, "На заправке нет бензина");


			fuel_contract[playerid] = true;
			mechanic_refill_price[playerid] = fuel_station_info[b][fsd_liter_price] * 300 / 2;

			format(
				string,
				sizeof string,
				"{78F518}« Партнёр: %s »\n{F50C62}<< Заправка: $%i - 300 литров >>",
				fuel_station_info[b][fsd_name],
				mechanic_refill_price[playerid]
			);


			job_labels[playerid][2] = Create3DText(string, 0xB30000AA, 9999.0, 9999.0, 9999.0, 30.0, 0, true);

			AttachLabelToVehicle(job_labels[playerid][2], GetPlayerVehicleID(playerid), 0, 0, 2.1);
			SendClientMessage(playerid, CGREEN, "Вы подписали контракт с заправкой %s", fuel_station_info[b][fsd_name]);
			SendClientMessage(
				playerid,
				-1,
				"Вы можете заправлять машины до 300 литров за $%i",
				mechanic_refill_price[playerid]
			);
			SendClientMessage(
				playerid,
				-1,
				"Внимание! 50 процентов вашего заработка, будет уходить заправке, с которой у вас контракт"
			);
			SendClientMessage(playerid, CGREEN, "Деньги за работу будут начислены по время зарплаты");


			fuel_station_contract[playerid] = b;


			return 1;
		}
	}


	return 1;
}


CMD:refill(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_job] != JOB_MECHANIC)
		return SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
		return SendClientMessage(playerid, CGRADD, "Вы не в эвакуаторе.");


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(!fuel_contract[playerid])
		return SendClientMessage(playerid, CGRADD, "У вас не подписан контракт с заправкой.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /refill [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(vehicle_fuel[GetPlayerVehicleID(target_id)] >= 300)
		return SendClientMessage(playerid, CGRADD, "Бак машины полон");


	if(fuel_station_info[fuel_station_contract[playerid]][fsd_stock] <= 0)
		return SendClientMessage(playerid, CGRADD, "У вашего партнёра закончился бензин");


	if(IsPlayerNearPlayer(8.0, playerid, target_id) && IsPlayerInAnyVehicle(target_id))
	{
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы предложили %s заправить его машину за $%i",
			PlayerName(target_id),
			mechanic_refill_price[playerid]
		);
		SendClientMessage(
			target_id,
			CBLUEE,
			"Механик %s предлагает заправить вашу машину за $%i. Чтобы подтвердить введите: {FFFFFF}/use refill",
			PlayerName(playerid),
			mechanic_refill_price[playerid]
		);


		refill_offer[target_id] = playerid;
		refill_offer_price[target_id] = mechanic_refill_price[playerid];


		format(
			string,
			sizeof string,
			"%s предлагает %s заправить автомобиль",
			PlayerName(playerid),
			PlayerName(target_id)
		);
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, PlayerName(playerid));


		flood_delay[playerid] = gettime() + 5;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в машине");
}


CMD:repair(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_job] != JOB_MECHANIC)
		return SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
		return SendClientMessage(playerid, CGRADD, "Вы не на эвакуаторе.");


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /repair [ID] [Цена]");


	if(amount < 1 || amount > 5000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5000");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(IsPlayerNearPlayer(8.0, playerid, target_id) && IsPlayerInAnyVehicle(target_id))
	{
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы предложили %s отремонтировать его машину за $%i",
			PlayerName(target_id),
			amount
		);
		SendClientMessage(
			target_id,
			CBLUEE,
			"Механик %s предлагает отремонтировать ваш автомобиль за $%i. Чтобы подтвердить введите: {FFFFFF}/use repair",
			PlayerName(playerid),
			amount
		);


		repair_offer[target_id] = playerid;
		repair_offer_price[target_id] = amount;


		format(
			string,
			sizeof string,
			"%s предлагает %s отремонтировать машину",
			PlayerName(playerid),
			PlayerName(target_id)
		);
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		flood_delay[playerid] = gettime() + 5;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в машине");
}
