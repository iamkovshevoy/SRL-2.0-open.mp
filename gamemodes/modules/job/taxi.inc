/*
	SRL - job/taxi
	Такси
*/
#if defined _srl_job_taxi_included
	#endinput
#endif
#define _srl_job_taxi_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerOnFoot(playerid)
{
	if(g_TransportDuty[playerid] != 0) { SetVehicleToRespawn(GetPlayerVehicleID(playerid)); }
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Такси машины ] ---------------------------------------------
	if(enteredVehicle >= g_TaxiVehicles[0] && enteredVehicle <= g_TaxiVehicles[61])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TAXI && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
		{
			if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
			{
				if(g_TransportDuty[playerid] == 0 )
				{
					TogglePlayerControllable(playerid, false);
					Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда такси:", "{FFFFFF}Стоимость аренды такси {3FEB1C}250$", "Снять", BUTTON_CANCEL);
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
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_TransportDuty[playerid] == 1)
	{
		Delete3DText(g_JobLabels[playerid][1]);
		g_TransportDuty[playerid] = 0;
		SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(g_TransportDuty[playerid] == 1)
	{
		Delete3DText(g_JobLabels[playerid][1]);
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	g_MapPointSet[playerid] = false;
	g_TransportDuty[playerid] = 0;
	g_TaxiDriver[playerid] = NO_TARGET;
	return 1;
}

DialogCreate:TaxiMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:TaxiMenu, DIALOG_STYLE_MSGBOX, "{30C3F0}Такси:",
		"{FFFFFF}Оцените работу таксиста:",
		"Хорошо", "Плохо");
}

DialogResponse:TaxiMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!IsPlayerConnected(g_TaxiDriver[playerid])) return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера."); // audit bug: array index
	if(response)
	{
		if(g_RatedTaxiDriver[playerid] == g_TaxiDriver[playerid])
		{
			DisablePlayerCP(g_TaxiDriver[playerid]);
			g_CheckpointActive[g_TaxiDriver[playerid]] = false;
			g_TaxiDriver[playerid] = NO_TARGET;
			g_MapPointSet[playerid] = false;
			SendClientMessage(playerid, CGRADD, "Вы уже оценивали данного таксиста");
			return true;
		}
		SendClientMessage(g_TaxiDriver[playerid], CBLUEE, "Клиент %s оценил вашу работу на 'Хорошо'", PLAYER_NAME(playerid));
		DisablePlayerCP(g_TaxiDriver[playerid]);
		g_CheckpointActive[g_TaxiDriver[playerid]] = false;
		g_PlayerInfo[g_TaxiDriver[playerid]][E_PLAYER_TAXI_EXP] +=1;
		new exp = g_PlayerInfo[g_TaxiDriver[playerid]][E_PLAYER_TAXI_EXP];
		new nextLevel = g_PlayerInfo[g_TaxiDriver[playerid]][E_PLAYER_TAXI_LEVEL]+1;
		new expNeeded = nextLevel*g_LevelExp;
		if(exp  >= expNeeded)
		{
			SendClientMessage(g_TaxiDriver[playerid],CUSAGE, "Поздравляем! Ваш скилл таксиста повысился");
			g_PlayerInfo[g_TaxiDriver[playerid]][E_PLAYER_TAXI_LEVEL] += 1;
			g_PlayerInfo[g_TaxiDriver[playerid]][E_PLAYER_TAXI_EXP] = 1;
		}
		g_RatedTaxiDriver[playerid] = g_TaxiDriver[playerid];
		g_TaxiClientCount[g_TaxiDriver[playerid]] +=1;
		SendClientMessage(playerid, CGREEN, "Вы оценили работу таксиста на 'Хорошо'");
		g_TaxiDriver[playerid] = NO_TARGET;
		g_MapPointSet[playerid] = false;
		return true;
	}
	else
	{
		if(g_RatedTaxiDriver[playerid] == g_TaxiDriver[playerid])
		{
			DisablePlayerCP(g_TaxiDriver[playerid]);
			g_CheckpointActive[g_TaxiDriver[playerid]] = false;
			g_TaxiDriver[playerid] = NO_TARGET;
			g_MapPointSet[playerid] = false;
			SendClientMessage(playerid, CGRADD, "Вы уже оценивали данного таксиста");
			return true;
		}
		DisablePlayerCP(g_TaxiDriver[playerid]);
		g_CheckpointActive[g_TaxiDriver[playerid]] = false;
		g_RatedTaxiDriver[playerid] = g_TaxiDriver[playerid];
		SendClientMessage(g_TaxiDriver[playerid], CBLUEE, "Клиент %s оценил вашу работу на 'Плохо'", PLAYER_NAME(playerid));
		SendClientMessage(playerid, CREDD, "Вы оценили работу таксиста на 'Плохо'");
		g_TaxiDriver[playerid] = NO_TARGET;
		g_MapPointSet[playerid] = false;
		return true;
	}
}

CMD:taxiskill(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TAXI) return SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");
	new nextLevel = g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL]+1;
	new expNeeded = nextLevel*g_LevelExp;
	SendClientMessage(playerid, CBLUEE, "Ваш уровень таксиста %i. До следующего уровня осталось %i/%i exp. Клиентов: %i",g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL],g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP],expNeeded,g_TaxiClientCount[playerid]);
	return true;
}

CMD:fare(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TAXI) return SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");
	if(g_TransportDuty[playerid] == 1)
	{
		Delete3DText(g_JobLabels[playerid][1]);
		g_TransportDuty[playerid] = 0;
		SendClientMessage(playerid, CBLUEE, "Рабочий день завершен.");
		return true;
	}
	if(GetPlayerVehicleID(playerid) >= g_TaxiVehicles[0] && GetPlayerVehicleID(playerid) <= g_TaxiVehicles[61])
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
			{
				if(g_TransportDuty[playerid] == 0)
				{
					TogglePlayerControllable(playerid, false);
					Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда такси:", "{FFFFFF}Стоимость аренды такси {3FEB1C}250$", "Снять", BUTTON_CANCEL);
					return true;
				}
			}
			new Float:vehicleX, Float:vehicleY, Float:vehicleZ;
			GetVehiclePos(GetPlayerVehicleID(playerid), vehicleX, vehicleY, vehicleZ);
			format(string, sizeof(string), "Водитель такси %s вышел на работу",PLAYER_NAME(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			g_TransportDuty[playerid] = 1;
			format(string, sizeof(string), "Бесплатное такси\n{3CF536}Уровень таксиста: {FFFFFF}%i",g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL]);
			g_JobLabels[playerid][1] = Create3DText(string,CYELLOW,vehicleX,vehicleY,vehicleZ,20,0);
			AttachLabelToVehicle( g_JobLabels[playerid][1], GetPlayerVehicleID(playerid), 0.0, 0.0, 1.3);
			return true;
		}
		else return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
}

//Public 46
public OnPlayerClickMap(playerid, Float:fX, Float:fY, Float:fZ)// клик по карте
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	if(g_TransportDuty[playerid] == 1) return true;
	if(!IsPlayerInAnyVehicle(playerid)) { if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 2) { g_TeleportGraceTime[playerid] = 6; SetPlayerPosFindZ(playerid, fX, fY, fZ); } }
	if(g_TaxiDriver[playerid] !=NO_TARGET)
	{
		if(g_CheckpointActive[g_TaxiDriver[playerid]])  return SendClientMessage(playerid, CGRADD,"Водителю такси уже проложен маршрут");
		if(g_MapPointSet[playerid]) return SendClientMessage(playerid, CGRADD,"У вас уже отмечена точка на карте");
		g_MapPointSet[playerid] = true;
		SendClientMessage(g_TaxiDriver[playerid], CBLUEE,"Внимание! Пассажир %s отметил место назначения на карте красной меткой", PLAYER_NAME(playerid));
		g_CheckpointActive[g_TaxiDriver[playerid]] = true;
		SetPlayerCP(g_TaxiDriver[playerid], fX,fY,fZ,5);
		SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
		return true;
	}
	return true;
}
