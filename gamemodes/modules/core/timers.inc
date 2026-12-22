/*
	SRL - core/timers
	Секундный таймер сервера и игроков
*/
#if defined _srl_core_timers_included
	#endinput
#endif
#define _srl_core_timers_included

//------------------ Главный таймер -------------------------------
forward ServerSecondTimer();

// Раз в секунду. Что делать, решают модули: hook OnSecond и hook OnPlayerSecond
public ServerSecondTimer()
{
	new hour, minute, second;
	gettime(hour, minute, second);
	UpdateAllPlayers();
	CallLocalFunction("OnSecond", "iii", hour, minute, second); // audit modules
	if(hour == 5 && minute == 0 && second == 1)
	{
		g_RestartTime = 180;
		SendClientMessageToAll(CREDD,"Внимание! Автоматический рестарт через 3 минуты");
	}
	if(g_RestartTime) { RestartCountdown(); }
	return true;
}

stock RestartCountdown()
{
	g_RestartTime --;
	GameTextForAll("~y~RESTART: ~w~%i SEC", 5000, 3, g_RestartTime);
	if(g_RestartTime == 60)
	{
		SendClientMessageToAll(CREDD,"Внимание! Автоматический рестарт через 1 минуту");
		SendClientMessageToAll(-1,"Рекомендуем завершить работу и получить зарплату");
	}
	if(g_RestartTime == 30) { SaveAll(); }
	if(g_RestartTime <= 1)
	{
		SendClientMessageToAll(CUSAGE,"Сервер перезагружается.");
		GameTextForAll( "~r~RESTART",5000,3);
		ShutdownGameMode();
	}
	return true;
}

stock UpdateAllPlayers()
{
	foreach (new i : Player)
	{
		g_PlayerTemp[i][E_TEMP_SESSION_TIME] +=1;
		if(g_TeleportGraceTime[i]) { g_TeleportGraceTime[i]--; }
		if(g_WeaponCheckDelay[i]) { g_WeaponCheckDelay[i] --; }
		if(g_LoginWaitTime[i] >=1 && g_IsLoggedIn[i] == false)
		{
			g_LoginWaitTime[i] +=1;
			if(g_LoginWaitTime[i] ==150) { SendClientMessage(i, -1, "Вам необходимо авторизоваться или зарегестрироваться"); KickPlayerDelayed(i);}
		}
		if(GetPlayerVirtualWorld(i) != 0 && IsPlayerInRangeOfPoint(i, 20.0, 2482.3381, -1668.3782, 13.3407)) { RespawnPlayer(i); }
		if(g_IsLoggedIn[i]) { CallLocalFunction("OnPlayerSecond", "i", i); } // audit modules
		CheckPlayerCheats(i);
		UpdatePlayerAfk(i);
	}
	return true;
}

stock LoadTimers()
{
	g_ProcessorTimer = SetTimer("ServerSecondTimer",PROCESSOR_UPDATE,true);
	g_CountdownTimer = SetTimer("AfkTimer", 5000,true);
	//Таймер
	g_MinimapTimer = SetTimer("MiniMapTimer", 4000, true);
	printf("- Таймеры запущены");
	return true;
}
