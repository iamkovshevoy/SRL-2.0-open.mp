/*
	SRL - job/products
	Развозчик продуктов и топлива
*/
#if defined _srl_job_products_included
	#endinput
#endif
#define _srl_job_products_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 440)
	{
		if(IsPlayerInAnyVehicle(playerid) && _:newkeys == 2) { callcmd::sellprods(playerid, ""); }
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Продуктовозы машины ] ---------------------------------------------
	if(enteredVehicle >= g_ProductVehicles[0] && enteredVehicle <= g_ProductVehicles[8])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_PRODUCTS && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS )
		{
			if(g_ProductVehicleLoad[GetPlayerVehicleID(playerid)]  < 3000)
			{
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Продуктов в машине: %i из 3000",g_ProductVehicleLoad[GetPlayerVehicleID(playerid)]);
				SendClientMessage(playerid, CYELLOW, "Для того, чтобы загрузить продукты, используйте команду: {FFFFFF}/loadprods");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			else
			{
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Продуктов в машине: %i из 3000",g_ProductVehicleLoad[GetPlayerVehicleID(playerid)]);
				SendClientMessage(playerid, -1, "Езжайте к бизнесу. Для разгрузки продуктов у бизнеса, используйте клавишу 'сигнала (H)'");
			}
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не развозчик продуктов, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------- [ Бензоовоых машины ] ---------------------------------------------
	if(enteredVehicle >= g_FuelTruckVehicles[0] && enteredVehicle <= g_FuelTruckVehicles[9])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_PRODUCTS && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS )
		{
			if(g_FuelTruckLoad[GetPlayerVehicleID(playerid)] <=0)
			{
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Топливо: %i литров",g_FuelTruckLoad[GetPlayerVehicleID(playerid)]);
				SendClientMessage(playerid, CYELLOW, "Чтобы залить топливо в бак, используйте команду: {FFFFFF}/loadfuel");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			else return (SendClientMessage(playerid, TEAM_GROVE_COLOR, "Топливо: %i литров",g_FuelTruckLoad[GetPlayerVehicleID(playerid)]), Y_HOOKS_BREAK_RETURN_0);
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не развозчик продуктов, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

CMD:loadfuel(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить топливо, вы бизнесмен");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_PRODUCTS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 552) return  SendClientMessage(playerid,CGRADD,"Вы не в машине развозки топлива");
	if(!IsPlayerInRangeOfPoint(playerid, 100.0, -1025.0817, -663.5299, 32.0078)) return	SendClientMessage(playerid,CGRADD,"Вы не на нефтезаводе.");
	if(g_FuelTruckLoad[GetPlayerVehicleID(playerid)]  > 0) return SendClientMessage(playerid, CGRADD, "Данная машина уже заполнена");
	new item;
	if(sscanf(params, "i", item)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /loadfuel [номер бизнеса]");
	if(item < 0 || item > 15) return SendClientMessage(playerid, CGRADD, "Номер бизнеса не может быть меньше 0 и больше 15");
	if(g_FuelStationInfo[item][E_FUEL_ORDER_PAID] != 1) return SendClientMessage(playerid, CGRADD, "На складе нет топлива для этого бизнеса. Топливо не заказывали");
	if(g_FuelTruckLoad[GetPlayerVehicleID(playerid)]  > 0) return SendClientMessage(playerid, CGRADD, "Данная машина уже заполнена");
	g_FuelTruckLoad[GetPlayerVehicleID(playerid)] += g_FuelStationInfo[item][E_FUEL_ORDER_COST];// Згрузили грузовик..
	SendClientMessage(playerid, CBLUE, "Рабочий день начат. Вы удачно загрузились езжайте к заправке %s",g_FuelStationInfo[item][E_FUEL_NAME]);
	SendClientMessage(playerid, CYELLOW, "Топлива в машине: %i л.",g_FuelTruckLoad[GetPlayerVehicleID(playerid)]);
	return true;
}

CMD:loadprods(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_PRODUCTS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 440) return SendClientMessage(playerid, CGRADD, "Вы не в машине развозки продуктов.");
	if(!IsPlayerInRangeOfPoint(playerid, 60.0, 2171.7979, -2298.5405, 13.5469)) return SendClientMessage(playerid, CGRADD, "Вы не у места загрузки");
	if(g_ProductVehicleLoad[GetPlayerVehicleID(playerid)]  >= 3000) return SendClientMessage(playerid, CGRADD, "Машина уже загружена.");
	if(g_RawMaterials[1] < 3000) return SendClientMessage(playerid, CGRADD, "На складе недостаточно продуктов.");
	g_RawMaterials[1] -=3000;
	g_ProductVehicleLoad[GetPlayerVehicleID(playerid)] += 3000;
	SendClientMessage(playerid, -1, "Вы удачно загрузились, езжайте к бизнесу. Для разгрузки продуктов у бизнеса, используйте клавишу 'сигнала (H)'");
	SendClientMessage(playerid, TEAM_GROVE_COLOR, "Продуктов в машине: %i из 3000",g_ProductVehicleLoad[GetPlayerVehicleID(playerid)]);
	return true;
}

CMD:sellfuel(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_PRODUCTS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты, вы бизнесмен");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 552) return SendClientMessage(playerid,CGRADD,"Вы не в машине развозки топлива");
	if(g_FuelTruckLoad[GetPlayerVehicleID(playerid)] <= 0) return SendClientMessage(playerid,CGRADD,"Машина для развозки топлива пуста");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellfuel [ID владельца]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	new property = g_PlayerInfo[targetId][E_PLAYER_BUSINESS]-100;
	if(!IsPlayerNearPlayer(15.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_BUSINESS] == NO_BUSINESS) return	SendClientMessage(playerid, CGRADD, "Данный игрок не бизнесмен");
	if(g_FuelStationInfo[property][E_FUEL_ORDER_PAID] == 0) return SendClientMessage(playerid,CGRADD,"Для данной заправки нет топлива. Топливо не заказывали");
	if (!IsPlayerInRangeOfPoint(playerid, 15.0, g_FuelStationInfo[property][E_FUEL_ENTRANCE_X], g_FuelStationInfo[property][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[property][E_FUEL_ENTRANCE_Z])) return SendClientMessage(playerid,CGRADD,"Вы не у заправки");
	if(g_FuelStationInfo[property][E_FUEL_STOCK] +g_FuelStationInfo[property][E_FUEL_ORDER_COST] > 20000) return SendClientMessage(playerid, CGRADD, "Нельзя заполнить более 20000 литрами");
	g_FuelStationInfo[property][E_FUEL_STOCK] += g_FuelStationInfo[property][E_FUEL_ORDER_COST];
	SendClientMessage(playerid, CGREEN, "========= [ ЧЕК ] =========");
	SendClientMessage(playerid, CLIGHTGREEN, "Клиент: %s", PLAYER_NAME(targetId));
	SendClientMessage(playerid, CLIGHTGREEN, "Доставил: %s",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CLIGHTGREEN, "Топливо доставлено: %i л.", g_FuelStationInfo[property][E_FUEL_ORDER_COST]);
	SendClientMessage(playerid, CLIGHTGREEN,	"Цена доставки: $%i", g_FuelStationInfo[property][E_FUEL_ORDER_COST]);
	SendClientMessage(playerid, CGREEN, "==========================");
	GivePlayerMoneyAC(playerid, g_FuelStationInfo[property][E_FUEL_ORDER_COST]);
	// --------------------------------------
	SendClientMessage(targetId, CGREEN, "========= [ ЧЕК ] =========");
	SendClientMessage(targetId, CLIGHTGREEN, "Клиент: %s", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CLIGHTGREEN, "Доставил: %s",PLAYER_NAME(playerid));
	SendClientMessage(targetId, CLIGHTGREEN, "Топливо доставлено: %i", g_FuelStationInfo[property][E_FUEL_ORDER_COST]);
	SendClientMessage(targetId, CLIGHTGREEN, "Цена доставки: $%i", g_FuelStationInfo[property][E_FUEL_ORDER_COST]);
	SendClientMessage(targetId, CGREEN, "==========================");
	SendClientMessage(targetId, CYELLOW, "Топливо оплачено со счёта в банке");
	g_PlayerInfo[targetId][E_PLAYER_BANK] -=g_FuelStationInfo[property][E_FUEL_ORDER_COST];
	g_FuelTruckLoad[GetPlayerVehicleID(playerid)] = 0;
	g_FuelStationInfo[property][E_FUEL_ORDER_PAID] = 0;
	g_FuelStationInfo[property][E_FUEL_ORDER_COST] = 0;
	return true;
}

CMD:sellprods(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS) return SendClientMessage(playerid,CGRADD,"Вы не можете развозить продукты, вы бизнесмен");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_PRODUCTS) return SendClientMessage(playerid, CGRADD, "Вы не можете развозить продукты");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 440) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_VEHICLE);
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 5.0, g_BusinessInfo[i][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Z]))
		{
			if(g_ProductVehicleLoad[GetPlayerVehicleID(playerid)] == 0) return SendClientMessage(playerid,CGRADD,"В данной машине нет продуктов");
			if(g_BusinessInfo[i][E_BUSINESS_ORDER_COST] <= 0) return SendClientMessage(playerid,CGRADD,"Бизнесмен данного бизнеса ничего не заказывал.");
			if(g_BusinessInfo[i][E_BUSINESS_ORDER_PAID] == 0) return SendClientMessage(playerid,CGRADD,"Бизнесмен данного бизнеса еще не оплатил заказ.");
			if(g_BusinessInfo[i][E_BUSINESS_OWNED] == 0) return SendClientMessage(playerid,CGRADD,"Данный бизнес на продаже");
			if(g_BusinessInfo[i][E_BUSINESS_PRODUCTS]+g_ProductVehicleLoad[GetPlayerVehicleID(playerid)] > 20000) return	SendClientMessage(playerid,CGRADD,"Нельзя заполнить бизнес более 20000 продуктов");
			g_BusinessInfo[i][E_BUSINESS_PRODUCTS] += g_ProductVehicleLoad[GetPlayerVehicleID(playerid)];
			g_ProductVehicleLoad[GetPlayerVehicleID(playerid)] = 0;
			SendClientMessage(playerid, CGREEN, "========= [ Чек ] =========");
			SendClientMessage(playerid, CLIGHTGREEN, "Клиент: %s", g_BusinessInfo[i][E_BUSINESS_OWNER]);
			SendClientMessage(playerid, CLIGHTGREEN, "Продуктов доставлено: %i", g_BusinessInfo[i][E_BUSINESS_ORDER_COST]);
			SendClientMessage(playerid, CLIGHTGREEN, "Цена доставки: $%i", g_BusinessInfo[i][E_BUSINESS_ORDER_COST]);
			SendClientMessage(playerid, CGREEN, "==========================");
			format(string, sizeof(string), "%s разгрузил(а) продукты на сумму $%i", PLAYER_NAME(playerid),g_BusinessInfo[i][E_BUSINESS_ORDER_COST]);
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			g_PlayerInfo[playerid][E_PLAYER_CASH]+= g_BusinessInfo[i][E_BUSINESS_ORDER_COST];
			g_BusinessInfo[i][E_BUSINESS_CLOSED_HOURS] =0;
			g_BusinessInfo[i][E_BUSINESS_ORDER_COST] = 0;
			g_BusinessInfo[i][E_BUSINESS_ORDER_PAID] = 0;
			return true;
		}
	}
	return true;
}
