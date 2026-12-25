#if defined _srl_job_products_included
	#endinput
#endif
#define _srl_job_products_included

#include <YSI_Coding\y_hooks>



hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 440)
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(_:newkeys == 2)
				callcmd::sellprods(playerid, "");
		}
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= product_vehicles[0])
	{
		if(entered_vehicle <= product_vehicles[8])
		{
			if(player_info[playerid][pd_job] == JOB_PRODUCTS && player_info[playerid][pd_faction] == F_NONE && player_info[playerid][pd_business] == NO_BUSINESS)
			{
				if(product_vehicle_load[GetPlayerVehicleID(playerid)] < 3000)
				{
					SendClientMessage(
						playerid,
						TEAM_GROVE_COLOR,
						"Продуктов в машине: %i из 3000",
						product_vehicle_load[GetPlayerVehicleID(playerid)]
					);
					SendClientMessage(
						playerid,
						CYELLOW,
						"Для того, чтобы загрузить продукты, используйте команду: {FFFFFF}/loadprods"
					);

					return Y_HOOKS_BREAK_RETURN_0;
				}
				else
				{
					SendClientMessage(
						playerid,
						TEAM_GROVE_COLOR,
						"Продуктов в машине: %i из 3000",
						product_vehicle_load[GetPlayerVehicleID(playerid)]
					);
					SendClientMessage(
						playerid,
						-1,
						"Езжайте к бизнесу. Для разгрузки продуктов у бизнеса, используйте клавишу 'сигнала (H)'"
					);
				}
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не развозчик продуктов, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= fuel_truck_vehicles[0])
	{
		if(entered_vehicle <= fuel_truck_vehicles[9])
		{
			if(player_info[playerid][pd_job] == JOB_PRODUCTS && player_info[playerid][pd_faction] == F_NONE && player_info[playerid][pd_business] == NO_BUSINESS)
			{
				if(fuel_truck_load[GetPlayerVehicleID(playerid)] <= 0)
				{
					SendClientMessage(
						playerid,
						TEAM_GROVE_COLOR,
						"Топливо: %i литров",
						fuel_truck_load[GetPlayerVehicleID(playerid)]
					);
					SendClientMessage(
						playerid,
						CYELLOW,
						"Чтобы залить топливо в бак, используйте команду: {FFFFFF}/loadfuel"
					);

					return Y_HOOKS_BREAK_RETURN_0;
				}
				else
					return (SendClientMessage(playerid, TEAM_GROVE_COLOR, "Топливо: %i литров", fuel_truck_load[GetPlayerVehicleID(playerid)]), Y_HOOKS_BREAK_RETURN_0);
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не развозчик продуктов, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}



CMD:loadfuel(playerid, const params[])
{
	if(player_info[playerid][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить топливо, вы бизнесмен");


	if(player_info[playerid][pd_job] != JOB_PRODUCTS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 552)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине развозки топлива");


	if(!IsPlayerInRangeOfPoint(playerid, 100.0, -1025.0817, -663.5299, 32.0078))
		return SendClientMessage(playerid, CGRADD, "Вы не на нефтезаводе.");


	if(fuel_truck_load[GetPlayerVehicleID(playerid)] > 0)
		return SendClientMessage(playerid, CGRADD, "Данная машина уже заполнена");


	new item;

	if(sscanf(params, "i", item))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /loadfuel [номер бизнеса]");


	if(item < 0 || item > 15)
		return SendClientMessage(playerid, CGRADD, "Номер бизнеса не может быть меньше 0 и больше 15");


	if(fuel_station_info[item][fsd_order_paid] != 1)
		return SendClientMessage(playerid, CGRADD, "На складе нет топлива для этого бизнеса. Топливо не заказывали");


	if(fuel_truck_load[GetPlayerVehicleID(playerid)] > 0)
		return SendClientMessage(playerid, CGRADD, "Данная машина уже заполнена");


	fuel_truck_load[GetPlayerVehicleID(playerid)] += fuel_station_info[item][fsd_order_cost];


	SendClientMessage(
		playerid,
		CBLUE,
		"Рабочий день начат. Вы удачно загрузились езжайте к заправке %s",
		fuel_station_info[item][fsd_name]
	);
	SendClientMessage(playerid, CYELLOW, "Топлива в машине: %i л.", fuel_truck_load[GetPlayerVehicleID(playerid)]);


	return 1;
}


CMD:loadprods(playerid, const params[])
{
	if(player_info[playerid][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");


	if(player_info[playerid][pd_job] != JOB_PRODUCTS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 440)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине развозки продуктов.");


	if(!IsPlayerInRangeOfPoint(playerid, 60.0, 2171.7979, -2298.5405, 13.5469))
		return SendClientMessage(playerid, CGRADD, "Вы не у места загрузки");


	if(product_vehicle_load[GetPlayerVehicleID(playerid)] >= 3000)
		return SendClientMessage(playerid, CGRADD, "Машина уже загружена.");


	if(raw_materials[1] < 3000)
		return SendClientMessage(playerid, CGRADD, "На складе недостаточно продуктов.");


	raw_materials[1] -= 3000;
	product_vehicle_load[GetPlayerVehicleID(playerid)] += 3000;


	SendClientMessage(
		playerid,
		-1,
		"Вы удачно загрузились, езжайте к бизнесу. Для разгрузки продуктов у бизнеса, используйте клавишу 'сигнала (H)'"
	);
	SendClientMessage(
		playerid,
		TEAM_GROVE_COLOR,
		"Продуктов в машине: %i из 3000",
		product_vehicle_load[GetPlayerVehicleID(playerid)]
	);


	return 1;
}


CMD:sellfuel(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_job] != JOB_PRODUCTS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 552)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине развозки топлива");


	if(fuel_truck_load[GetPlayerVehicleID(playerid)] <= 0)
		return SendClientMessage(playerid, CGRADD, "Машина для развозки топлива пуста");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellfuel [ID владельца]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	new property = player_info[target_id][pd_business] - 100;

	if(!IsPlayerNearPlayer(15.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_business] == NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Данный игрок не бизнесмен");


	if(fuel_station_info[property][fsd_order_paid] == 0)
		return SendClientMessage(playerid, CGRADD, "Для данной заправки нет топлива. Топливо не заказывали");


	if(!IsPlayerInRangeOfPoint(playerid, 15.0, fuel_station_info[property][fsd_entrance_x], fuel_station_info[property][fsd_entrance_y], fuel_station_info[property][fsd_entrance_z]))
		return SendClientMessage(playerid, CGRADD, "Вы не у заправки");


	if(fuel_station_info[property][fsd_stock] + fuel_station_info[property][fsd_order_cost] > 20000)
		return SendClientMessage(playerid, CGRADD, "Нельзя заполнить более 20000 литрами");


	fuel_station_info[property][fsd_stock] += fuel_station_info[property][fsd_order_cost];


	SendClientMessage(playerid, CGREEN, "========= [ ЧЕК ] =========");
	SendClientMessage(playerid, CLIGHTGREEN, "Клиент: %s", PlayerName(target_id));
	SendClientMessage(playerid, CLIGHTGREEN, "Доставил: %s", PlayerName(playerid));
	SendClientMessage(playerid, CLIGHTGREEN, "Топливо доставлено: %i л.", fuel_station_info[property][fsd_order_cost]);
	SendClientMessage(playerid, CLIGHTGREEN, "Цена доставки: $%i", fuel_station_info[property][fsd_order_cost]);
	SendClientMessage(playerid, CGREEN, "==========================");
	GivePlayerMoneyAC(playerid, fuel_station_info[property][fsd_order_cost]);
	SendClientMessage(target_id, CGREEN, "========= [ ЧЕК ] =========");
	SendClientMessage(target_id, CLIGHTGREEN, "Клиент: %s", PlayerName(target_id));
	SendClientMessage(target_id, CLIGHTGREEN, "Доставил: %s", PlayerName(playerid));
	SendClientMessage(target_id, CLIGHTGREEN, "Топливо доставлено: %i", fuel_station_info[property][fsd_order_cost]);
	SendClientMessage(target_id, CLIGHTGREEN, "Цена доставки: $%i", fuel_station_info[property][fsd_order_cost]);
	SendClientMessage(target_id, CGREEN, "==========================");
	SendClientMessage(target_id, CYELLOW, "Топливо оплачено со счёта в банке");


	player_info[target_id][pd_bank] -= fuel_station_info[property][fsd_order_cost];
	fuel_truck_load[GetPlayerVehicleID(playerid)] = 0;
	fuel_station_info[property][fsd_order_paid] = 0;
	fuel_station_info[property][fsd_order_cost] = 0;


	return 1;
}


CMD:sellprods(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");


	if(player_info[playerid][pd_job] != JOB_PRODUCTS)
		return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 440)
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	for(new i = 0; i < sizeof business_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 5.0, business_info[i][bd_entrance_x], business_info[i][bd_entrance_y], business_info[i][bd_entrance_z]))
		{
			if(product_vehicle_load[GetPlayerVehicleID(playerid)] == 0)
				return SendClientMessage(playerid, CGRADD, "В данной машине нет продуктов");


			if(business_info[i][bd_order_cost] <= 0)
				return SendClientMessage(playerid, CGRADD, "Бизнесмен данного бизнеса ничего не заказывал.");


			if(business_info[i][bd_order_paid] == 0)
				return SendClientMessage(playerid, CGRADD, "Бизнесмен данного бизнеса еще не оплатил заказ.");


			if(business_info[i][bd_owned] == 0)
				return SendClientMessage(playerid, CGRADD, "Данный бизнес на продаже");


			if(business_info[i][bd_products] + product_vehicle_load[GetPlayerVehicleID(playerid)] > 20000)
				return SendClientMessage(playerid, CGRADD, "Нельзя заполнить бизнес более 20000 продуктов");


			business_info[i][bd_products] += product_vehicle_load[GetPlayerVehicleID(playerid)];
			product_vehicle_load[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, CGREEN, "========= [ Чек ] =========");
			SendClientMessage(playerid, CLIGHTGREEN, "Клиент: %s", business_info[i][bd_owner]);
			SendClientMessage(playerid, CLIGHTGREEN, "Продуктов доставлено: %i", business_info[i][bd_order_cost]);
			SendClientMessage(playerid, CLIGHTGREEN, "Цена доставки: $%i", business_info[i][bd_order_cost]);
			SendClientMessage(playerid, CGREEN, "==========================");
			format(
				string,
				sizeof string,
				"%s разгрузил(а) продукты на сумму $%i",
				PlayerName(playerid),
				business_info[i][bd_order_cost]
			);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			player_info[playerid][pd_cash] += business_info[i][bd_order_cost];
			business_info[i][bd_closed_hours] = 0;
			business_info[i][bd_order_cost] = 0;
			business_info[i][bd_order_paid] = 0;


			return 1;
		}
	}


	return 1;
}
