/*
	SRL - activity/race
	Гонки
*/
#if defined _srl_activity_race_included
	#endinput
#endif
#define _srl_activity_race_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_RaceWinnerCount = 0;
new g_RaceResultText[3000] = " ";
new bool:g_RaceActive = false;
new bool:g_RaceRegistrationClosed = true;
new g_RaceWinners[3] = NO_TARGET;
new g_RaceStartTime;
new bool:g_RaceStarted;
new bool:g_RaceEnding;
new g_RaceEndTime;
new g_RaceCountdown;
new Float:g_RaceSpawns[10][3] = {
	{1467.3755,-2506.2107,13.2899}, // спавнскарr1
	{1467.3129,-2501.6650,13.2899}, // спавнскарr2
	{1467.2612,-2497.9148,13.2899}, // спавнскарr3
	{1467.1639,-2490.8682,13.2899}, // спавнскарr4
	{1467.0967,-2486.0012,13.2899}, // спавнскарr5
	{1467.0479,-2482.4634,13.2899}, // спавнскарr6
	{1459.4430,-2482.3569,13.2647}, // спавнскарr7!
	{1459.4965,-2486.2336,13.2647}, // спавнскарr8
	{1459.5585,-2490.7378,13.2647}, // спавнскарr9
	{1459.6490,-2497.3008,13.2648}
};

new g_RaceVehicleModels[] = {502,429,541,503,411};
new Float:g_RaceCheckpoints[6][3] = {
	{1522.6610,-2493.8652,13.5547},// чек1
	{1808.2319,-2493.6616,13.5547}, // чек2
	{2109.1980,-2552.8550,13.5547},// чек3
	{1745.5984,-2593.5420,13.5547}, // чек4ц
	{1436.6135,-2590.1357,13.5547}, // чек45
	{1422.2513,-2457.7205,13.5547} // финишный чек
};

forward RaceTimer();

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_EventRegisterPickup[0])
	{
		if(g_RaceRegistrationClosed == true) return SendClientMessage(playerid,CGRADD,"Регистрация закрыта.");
		if(g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] != true) return SendClientMessage(playerid,CGRADD,"У вас нет водительских прав");
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] <=2 ) return SendClientMessage(playerid,CGRADD,"Участвовать можно с 3 уровня");
		if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
		{
			SendClientMessage(playerid,CORANGE,"Вы не можете учавствовать с предупреждением.");
			SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
			return true;
		}
		if(Iter_Contains(RacePlayer, playerid))return SendClientMessage(playerid,CGRADD,"Вы уже зарегистрированы на гонку.");
		if(g_RacePlayerCount >=10) return SendClientMessage(playerid,CGRADD,"Все гоночные места уже заняты");
		g_RacePrize += 10000;
		g_RacePlayerCount += 1;
		g_EventPlaceNumber[playerid] = g_RacePlayerCount;
		if(g_EventPlaceNumber[playerid] < 0)  { g_EventPlaceNumber[playerid]  = 1;}
		SendClientMessage(playerid, CBLUEE, "Зарегистрирован гонщик под номером: %i",g_EventPlaceNumber[playerid]);
		SendClientMessage(playerid, -1, "Вы зарегистрировались на гонку");
		Iter_Add(RacePlayer, playerid);
		return true;
	}
	else if(pickupid == g_RacePickup[0]) //гонка вход
	{
		SetPlayerInterior(playerid,3);
		SetPlayerPosAC(playerid,831.7769,6.8750,1004.1797);
		SetPlayerFacingAngle(playerid,108.1610);
		return true;
	}
	else if(pickupid == g_RacePickup[1]) //гонка выход
	{
		g_RaceCheckpointCount[playerid] =0;
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1952.9702,-2177.6379,13.5469);
		SetPlayerFacingAngle(playerid,353.8560);
		SetPlayerVirtualWorld(playerid,0);
		if(Iter_Contains(RacePlayer, playerid))
		{
			Iter_Remove(RacePlayer, playerid);
			g_RacePlayerCount -= 1;
			g_RacePrize -= 10000;
			GivePlayerMoneyAC(playerid, 10000);
		}
		return true;
	}
	return 1;
}

hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	new string[400];
	switch(g_RaceStage[playerid])
	{
		case 10: { g_RaceStage[playerid] = 11; DisablePlayerRaceCP(playerid); g_RaceCheckpointCount[playerid] +=1; SetPlayerRaceCP(playerid,CP_TYPE:0,g_RaceCheckpoints[1][0],g_RaceCheckpoints[1][1],g_RaceCheckpoints[1][2], g_RaceCheckpoints[2][0],g_RaceCheckpoints[2][1],g_RaceCheckpoints[2][2],8.0); }
		case 11: { g_RaceStage[playerid] = 12; DisablePlayerRaceCP(playerid); g_RaceCheckpointCount[playerid] +=1; SetPlayerRaceCP(playerid,CP_TYPE:0,g_RaceCheckpoints[2][0],g_RaceCheckpoints[2][1],g_RaceCheckpoints[2][2],g_RaceCheckpoints[3][0],g_RaceCheckpoints[3][1],g_RaceCheckpoints[3][2],8); }
		case 12: { g_RaceStage[playerid] = 13; DisablePlayerRaceCP(playerid); g_RaceCheckpointCount[playerid] +=1; SetPlayerRaceCP(playerid,CP_TYPE:0,g_RaceCheckpoints[3][0],g_RaceCheckpoints[3][1],g_RaceCheckpoints[3][2],g_RaceCheckpoints[4][0],g_RaceCheckpoints[4][1],g_RaceCheckpoints[4][2],8); }
		case 13: { g_RaceStage[playerid] = 10; DisablePlayerRaceCP(playerid); g_RaceCheckpointCount[playerid] +=1; SetPlayerRaceCP(playerid,CP_TYPE:0,g_RaceCheckpoints[4][0],g_RaceCheckpoints[4][1],g_RaceCheckpoints[4][2],g_RaceCheckpoints[0][0],g_RaceCheckpoints[0][1],g_RaceCheckpoints[0][2],8); }
	}
	if(g_RaceCheckpointCount[playerid] == 6) { GameTextForPlayer(playerid, "Circles: ~b~1 / 5", 5000, GAME_TEXT_SUBTITLE); }
	else if(g_RaceCheckpointCount[playerid] == 10) { GameTextForPlayer(playerid, "Circles: ~b~2 / 5", 5000, GAME_TEXT_SUBTITLE); AddVehicleComponent(GetPlayerVehicleID(playerid), 1009); SendClientMessage(playerid, 0x00D900C8, "Подсказка: Нажмите ЛКМ, чтобы активировать закись азота");}
	else if(g_RaceCheckpointCount[playerid] == 14) { GameTextForPlayer(playerid, "Circles: ~b~3 / 5", 5000, GAME_TEXT_SUBTITLE); }
	else if(g_RaceCheckpointCount[playerid] == 18) { GameTextForPlayer(playerid, "Circles: ~b~4 / 5", 5000, GAME_TEXT_SUBTITLE); }
	else if(g_RaceCheckpointCount[playerid] == 22) { SetPlayerRaceCP(playerid,CP_TYPE:1,g_RaceCheckpoints[5][0],g_RaceCheckpoints[5][1],g_RaceCheckpoints[5][2],0.0,0.0,0.0,8); }
	else if(g_RaceCheckpointCount[playerid] > 22)
	{
		g_RaceWinnerCount +=1;
		GameTextForPlayer(playerid, "~g~YOU FINISHED!", 5000, 3);
		if(g_RaceWinnerCount <=3) { format(g_RaceResultText,3000,"%s\n{96E344}#%i. %s",g_RaceResultText,g_RaceWinnerCount,PLAYER_NAME(playerid)); }
		else { format(g_RaceResultText,3000,"%s\n{FFFFFF}#%i. %s",g_RaceResultText,g_RaceWinnerCount,PLAYER_NAME(playerid)); }
		g_RaceStage[playerid] = 0;
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));
		DisablePlayerRaceCP(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid,831.9918,1.6614,1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);
		g_RaceCheckpointCount[playerid] = 0;
		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		if(g_RaceWinners[0] == NO_TARGET)
		{
			g_RaceWinners[0] = playerid;
			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i",g_RacePrize/2);
			GivePlayerMoneyAC(playerid,g_RacePrize/2);
			g_RacePrize -= g_RacePrize/2;
			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof(string), "~g~%s~n~finished - 1st",PLAYER_NAME(playerid));
			foreach (new i : RacePlayer) GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
		}
		else if(g_RaceWinners[1] == NO_TARGET)
		{
			g_RaceWinners[1] = playerid;
			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i",g_RacePrize/2);
			GivePlayerMoneyAC(playerid,g_RacePrize/2);
			g_RacePrize -= g_RacePrize/2;
			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof(string), "~g~%s~n~finished - 2nd",PLAYER_NAME(playerid));
			foreach (new i : RacePlayer) GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
		}
		else if(g_RaceWinners[2] == NO_TARGET)
		{
			g_RaceWinners[2] = playerid;
			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i",g_RacePrize/2);
			GivePlayerMoneyAC(playerid,g_RacePrize/2);
			g_RacePrize -= g_RacePrize/2;
			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof(string), "~g~%s~n~finished - 3rd",PLAYER_NAME(playerid));
			foreach (new i : RacePlayer) GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
		}
		Iter_Remove(RacePlayer, playerid);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(Iter_Contains(RacePlayer, playerid))
	{
		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));
		g_RacePlayerCount -=1;
		g_RacePrize -= 10000;
		DisablePlayerRaceCP(playerid);
		Iter_Remove(RacePlayer, playerid);
		TogglePlayerControllable(playerid, true);
		SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы.");
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(Iter_Contains(RacePlayer, playerid))
	{
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));
		g_RacePlayerCount -=1;
		g_RacePrize -= 10000;
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	g_RaceStage[playerid] = 0;
	return 1;
}

// Регистрация открывается каждый час в 10 минут
hook OnSecond(hour, minute, second)
{
	if(minute != 10 || g_RaceActive) return 1;
	SendClientMessageToAll(0xD2D200AA, " Внимание! Начало гонок через 5 минут. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда");
	g_RaceResultText = " ";
	g_RaceRegistrationClosed = false;
	KillTimer(g_RaceTimer);
	g_RaceStartTime = 300;
	g_RaceTimer = SetTimer("RaceTimer",1000,true);
	g_RaceEnding = false;
	g_RacePrize = 0;
	g_RaceActive = true;
	return 1;
}

// удаляет машину и убирает её из списка: номер машины потом может получить чужая

public RaceTimer()
{
	new string[200];
	g_RaceStartTime -=1;
	if(g_RaceRegistrationClosed == false)
	{
		format(string,sizeof(string),"{DCF754}Начало гонок через:\n{FFFFFF}%s\n{E5FA28}Участников:\n{FFFFFF}%i\n{E5FA28}Призовой фонд:\n{FFFFFF}$%i",FormatDuration(g_RaceStartTime),g_RacePlayerCount,g_RacePrize);
		Update3DText(g_MiscLabels[80], 0x008080FF, string);
	}
	if(g_RaceEnding == true) {g_RaceEndTime -=1;  }
	if(g_RaceEndTime <=0)
	{
		if(g_RaceEnding == true)
		{
			g_RaceRegistrationClosed = true;
			g_RacePlayerCount = 0;
			g_RaceActive = false;
			g_RaceEnding = false;
			Update3DText(g_MiscLabels[80], 0x00D900C8, " ");
			foreach (new i : RaceVehicle)
			{
				ResetVehicleData(i);
				DestroyVehicle(i);
			}
			Iter_Clear(RaceVehicle);
			g_RaceWinnerCount = 0;
			SendClientMessageToAll(0xD2D200AA, " Внимание! Гонка завершенa. Посмотреть список победителей (( /racelist ))");
			foreach (new i : Player)
			{
				g_RaceStage[i] = 0;
				DisablePlayerCP(i);
				if(Iter_Contains(RacePlayer, i))
				{
					DisablePlayerRaceCP(i);
					SetPlayerInterior(i, 3);
					SetPlayerPosAC(i,831.9918,1.6614,1004.1797);
					SetPlayerFacingAngle(i, 39.0413);
				}
			}
			Iter_Clear(RacePlayer);
			KillTimer(g_RaceTimer);
		}
	}
	//-------------------------------
	if(g_RaceStarted == true)
	{
		g_RaceEndTime -=1;
		g_RaceCountdown -=1;
		foreach (new i : RacePlayer)
		{
			GameTextForPlayer(i, "%i", 1000, 3, g_RaceCountdown);
			PlayerPlaySound(i, 1056, 0.0, 0.0, 0.0);
		}
		//-------------------------------
		if(g_RaceCountdown <=0)
		{
			for(new h = 0; h < sizeof(g_RaceWinners); h++) { g_RaceWinners[h] = NO_TARGET; }
			foreach (new i : RacePlayer)
			{
				g_RaceStage[i] = 10;
				GameTextForPlayer(i, "~r~GO! GO! GO!", 5000, 3);
				PlayerPlaySound(i, 1057, 0.0, 0.0, 0.0);
				g_RaceCheckpointCount[i] +=1;
				SetPlayerRaceCP(i,CP_TYPE:0,g_RaceCheckpoints[0][0],g_RaceCheckpoints[0][1],g_RaceCheckpoints[0][2], g_RaceCheckpoints[1][0],g_RaceCheckpoints[1][1],g_RaceCheckpoints[1][2],8.0);
				TogglePlayerControllable(i, true);
				SetVehicleParamsEx(GetPlayerVehicleID(i) ,1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
			}
			SendClientMessageToAll(0xD2D200AA, " Внимание! Гонка началась. Трасса: Аэропорт Лос - Сантос. Призовой фонд: $%i",g_RacePrize);
			g_RaceRegistrationClosed = true;
			g_RaceResultText = " ";
			g_RaceStarted = false;
			g_RaceEnding = true;
			Update3DText(g_MiscLabels[80], 0x00D900C8, " ");
		}
	}
	//-------------------------------
	if(g_RaceStartTime == 120)
	{
		SendClientMessageToAll(0xD2D200AA, " Внимание! Начало гонок через 2 минуты. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда");
		g_RaceRegistrationClosed = false;
		g_RaceResultText = " ";
		foreach (new i : RacePlayer) SendClientMessage(i, CBLUEE, " Ваш регистрационный гоночный номер: %i",g_EventPlaceNumber[i]);
	}
	//-------------------------------
	if(g_RaceStartTime == 0)
	{
		new randomSpawn = random(sizeof(g_RaceVehicleModels));
		new raceModel = g_RaceVehicleModels[randomSpawn];
		g_RaceRegistrationClosed = false;
		if(g_RacePlayerCount < 3)
		{
			SendClientMessageToAll(0xD2D200AA, " Внимание! Гонка отменена из-за недостаточного колличества участников!");
			g_RaceRegistrationClosed = true;
			g_RaceActive = false;
			g_RaceResultText = " ";
			Update3DText(g_MiscLabels[80], 0x00D900C8,  " ");
			g_RacePlayerCount = 0;
			Iter_Clear(RacePlayer);
			for(new h = 0; h < sizeof(g_RaceWinners); h++) { g_RaceWinners[h] = NO_TARGET; }
			KillTimer(g_RaceTimer);
			return true;
		}
		foreach (new i : RacePlayer)
		{
			new randomIndex;
			randomIndex = random(sizeof(g_RaceSpawns));
			new vehicleId = CreateVehicle(raceModel, g_RaceSpawns[randomIndex][0],g_RaceSpawns[randomIndex][1],g_RaceSpawns[randomIndex][2],270.7900, -1, -1, 60000);
			Iter_Add(RaceVehicle, vehicleId);
			g_IsVehicleLocked[vehicleId] = false;
			PutPlayerInVehicleAC(i, vehicleId, 0);
			g_VehicleFuel[vehicleId] = 100;
			TogglePlayerControllable(i, false);
			SendClientMessage(i,CBLUEE,"Пожалуйста подождите...");
			g_RacePlayerCount = 0;
			g_RaceStarted = true;
			GameTextForPlayer(i, "3", 1000, 3);
			TogglePlayerControllable(i, false);
			SetPlayerInterior(i,0);
			g_RaceRegistrationClosed = true;
			g_RaceEndTime = 350;
			g_RaceStarted = true;
			g_RaceCountdown = 3;
			GameTextForPlayer(i, "3", 1000, 3);
			g_RaceResultText = " ";
			Update3DText(g_MiscLabels[80], 0x79F200AA, " ");
		}
	}
	return true;
}

CMD:arace(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(g_RaceActive == true) return SendClientMessage(playerid,CGRADD,"Гонка уже начата.");
	SendClientMessageToAll(0xD2D200AA, " Внимание! Начало гонок через 5 минут. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда");
	g_RaceStartTime = 300;
	g_RaceResultText = " ";
	g_RaceRegistrationClosed = false;
	KillTimer(g_RaceTimer);
	g_RaceTimer = SetTimer("RaceTimer",1000,true);
	g_RaceEnding = false;
	g_RacePrize = 0;
	g_RaceActive = true;
	return true;
}

CMD:racelist(playerid, const params[]) // audit pawn.cmd
{
	return Dialog_Message(playerid, "{30C3F0}Список гонщиков:", g_RaceResultText, BUTTON_HIDE);
}

