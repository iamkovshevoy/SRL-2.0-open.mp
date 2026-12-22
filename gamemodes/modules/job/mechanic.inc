/*
	SRL - job/mechanic
	Механик
*/
#if defined _srl_job_mechanic_included
	#endinput
#endif
#define _srl_job_mechanic_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_MechanicRefillPrice[MAX_PLAYERS];

// ----- события -----
hook OnPlayerOnFoot(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB]  ==JOB_MECHANIC &&  g_FuelContract[playerid])
	{
		Delete3DText(g_JobLabels[playerid][2]);
		g_FuelContract[playerid] = false;
		SendClientMessage(playerid,CBLUE,"Рабочий день завершен.");
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Механики машины ] ---------------------------------------------
	if(enteredVehicle >= g_MechanicVehicles[0] && enteredVehicle <= g_MechanicVehicles[12])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_MECHANIC && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
		{
			if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
			{
				Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины:", "{FFFFFF}Стоимость аренды машины {27F535}500$", "Снять", BUTTON_CANCEL);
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
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_FuelContract[playerid])
	{
		Delete3DText(g_JobLabels[playerid][2]);
		g_FuelContract[playerid] = false;
		SendClientMessage(playerid,CBLUE,"Рабочий день завершен.");
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB]  ==JOB_MECHANIC && g_FuelContract[playerid])
	{
		Delete3DText(g_JobLabels[playerid][2]);
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	g_FuelStationContract[playerid] = NO_TARGET;
	return 1;
}

CMD:gcontract(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_FOREMAN) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(!g_LoaderJob[playerid]) return SendClientMessage(playerid,CGRADD, "Вы не вышли на работу.");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gcontract [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (!IsPlayerNearPlayer(5.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] > 0) return  SendClientMessage(playerid, CGRADD,"Данный человек в организации.");
	if(g_PlayerInfo[targetId][E_PLAYER_JOB] == JOB_FOREMAN) return  SendClientMessage(playerid, CGRADD,"Данный человек является прорабом.");
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if(g_JobForeman[targetId] != NO_TARGET) return SendClientMessage(playerid,CGRADD, "Этот игрок уже работает на другого прораба.");
	if(!g_LoaderJob[targetId]) return SendClientMessage(playerid,CGRADD, "Этот игрок не на работе.");
	SendClientMessage(targetId, CBLUEE,  "%s предлагает вам работать под его руководством",PLAYER_NAME(playerid));
	SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(string, sizeof(string), "%s предлагает %s'у работать под его руководством",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_ForemanOffer[targetId] = playerid;
	g_OfferType[targetId] = 8;
	return true;
}

CMD:mcontract(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_MECHANIC) return SendClientMessage(playerid,CGRADD,"Вы не механик.");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return SendClientMessage(playerid,CGRADD,"Вы не в машине механика.");
	if(g_FuelContract[playerid])
	{
		Delete3DText(g_JobLabels[playerid][2]);
		g_MechanicRefillPrice[playerid] = 0;
		g_FuelContract[playerid] = false;
		SendClientMessage(playerid,CREDD,"Вы разорвали контракт с %s",g_FuelStationInfo[g_FuelStationContract[playerid]][E_FUEL_NAME]);
		g_FuelStationContract[playerid] = NO_TARGET;
		return true;
	}
	for(new b = 0; b < sizeof(g_FuelStationInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[b][E_FUEL_ENTRANCE_X], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[b][E_FUEL_ENTRANCE_Z]))
		{
			if(g_FuelStationInfo[b][E_FUEL_OWNER] == 0) return SendClientMessage(playerid,CGRADD,"У заправки нет владельца");
			if(g_FuelStationInfo[b][E_FUEL_STOCK] <=0) return SendClientMessage(playerid,CGRADD,"На заправке нет бензина");
			g_FuelContract[playerid] = true;
			g_MechanicRefillPrice[playerid] = g_FuelStationInfo[b][E_FUEL_LITER_PRICE]*300/2;
			format(string, sizeof(string), "{78F518}« Партнёр: %s »\n{F50C62}<< Заправка: $%i - 300 литров >>", g_FuelStationInfo[b][E_FUEL_NAME],g_MechanicRefillPrice[playerid]);
			g_JobLabels[playerid][2] = Create3DText(string, 0xB30000AA, 9999.0, 9999.0, 9999.0, 30.0, 0, true);
			AttachLabelToVehicle(g_JobLabels[playerid][2], GetPlayerVehicleID(playerid), 0, 0, 2.1);
			SendClientMessage(playerid,CGREEN,"Вы подписали контракт с заправкой %s", g_FuelStationInfo[b][E_FUEL_NAME]);
			SendClientMessage(playerid,-1,"Вы можете заправлять машины до 300 литров за $%i", g_MechanicRefillPrice[playerid]);
			SendClientMessage(playerid,-1,"Внимание! 50 процентов вашего заработка, будет уходить заправке, с которой у вас контракт");
			SendClientMessage(playerid,CGREEN,"Деньги за работу будут начислены по время зарплаты");
			g_FuelStationContract[playerid]= b;
			return true;
		}
	}
	return true;
}

CMD:refill(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_MECHANIC) return    SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return    SendClientMessage(playerid, CGRADD, "Вы не в эвакуаторе.");
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(!g_FuelContract[playerid]) return SendClientMessage(playerid, CGRADD, "У вас не подписан контракт с заправкой.");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /refill [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_VehicleFuel[GetPlayerVehicleID(targetId)] >=300) return  SendClientMessage(playerid,CGRADD,"Бак машины полон");
	if(g_FuelStationInfo[g_FuelStationContract[playerid]][E_FUEL_STOCK] <=0) return SendClientMessage(playerid,CGRADD,"У вашего партнёра закончился бензин");
	if(IsPlayerNearPlayer(8.0, playerid, targetId)&& IsPlayerInAnyVehicle(targetId))
	{
		SendClientMessage(playerid, CBLUEE, "Вы предложили %s заправить его машину за $%i",PLAYER_NAME(targetId),g_MechanicRefillPrice[playerid]);
		SendClientMessage(targetId, CBLUEE, "Механик %s предлагает заправить вашу машину за $%i. Чтобы подтвердить введите: {FFFFFF}/use refill",PLAYER_NAME(playerid),g_MechanicRefillPrice[playerid]);
		g_RefillOffer[targetId] = playerid;
		g_RefillOfferPrice[targetId] = g_MechanicRefillPrice[playerid];
		format(string, sizeof(string), "%s предлагает %s заправить автомобиль",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,PLAYER_NAME(playerid));
		g_FloodDelay[playerid] = gettime() + 5;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Данный игрок не в машине");
}

CMD:repair(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_MECHANIC) return SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return   SendClientMessage(playerid, CGRADD, "Вы не на эвакуаторе.");
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /repair [ID] [Цена]");
	if(amount < 1 || amount > 5000)  return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5000");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(IsPlayerNearPlayer(8.0, playerid, targetId)&& IsPlayerInAnyVehicle(targetId))
	{
		SendClientMessage(playerid, CBLUEE, "Вы предложили %s отремонтировать его машину за $%i",PLAYER_NAME(targetId),amount);
		SendClientMessage(targetId, CBLUEE, "Механик %s предлагает отремонтировать ваш автомобиль за $%i. Чтобы подтвердить введите: {FFFFFF}/use repair",PLAYER_NAME(playerid),amount);
		g_RepairOffer[targetId] = playerid;
		g_RepairOfferPrice[targetId] = amount;
		format(string, sizeof(string), "%s предлагает %s отремонтировать машину",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		g_FloodDelay[playerid] = gettime() + 5;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Данный игрок не в машине");
}
