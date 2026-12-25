#if defined _srl_core_timers_included
	#endinput
#endif
#define _srl_core_timers_included

forward ServerSecondTimer();



public ServerSecondTimer()
{
	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);
	UpdateAllPlayers();
	CallLocalFunction("OnSecond", "iii", hour, minute, second);

	if(hour == 5)
	{
		if(minute == 0)
		{
			if(second == 1)
			{
				restart_time = 180;


				SendClientMessageToAll(CREDD, "Внимание! Автоматический рестарт через 3 минуты");
			}
		}
	}


	if(restart_time)
		RestartCountdown();


	return 1;
}



stock RestartCountdown()
{
	restart_time--;

	GameTextForAll("~y~RESTART: ~w~%i SEC", 5000, 3, restart_time);

	if(restart_time == 60)
	{
		SendClientMessageToAll(CREDD, "Внимание! Автоматический рестарт через 1 минуту");
		SendClientMessageToAll(-1, "Рекомендуем завершить работу и получить зарплату");
	}


	if(restart_time == 30)
		SaveAll();


	if(restart_time <= 1)
	{
		SendClientMessageToAll(CUSAGE, "Сервер перезагружается.");
		GameTextForAll("~r~RESTART", 5000, 3);
		ShutdownGameMode();
	}


	return 1;
}


stock UpdateAllPlayers()
{
	foreach(new i : Player)
	{
		player_temp[i][pt_session_time] += 1;


		if(teleport_grace_time[i])
			teleport_grace_time[i]--;


		if(weapon_check_delay[i])
			weapon_check_delay[i]--;


		if(login_wait_time[i] >= 1)
		{
			if(!is_logged_in[i])
			{
				login_wait_time[i] += 1;

				if(login_wait_time[i] == 150)
				{
					SendClientMessage(i, -1, "Вам необходимо авторизоваться или зарегестрироваться");
					KickPlayerDelayed(i);
				}
			}
		}


		if(GetPlayerVirtualWorld(i) != 0)
		{
			if(IsPlayerInRangeOfPoint(i, 20.0, 2482.3381, -1668.3782, 13.3407))
				RespawnPlayer(i);
		}


		if(is_logged_in[i])
			CallLocalFunction("OnPlayerSecond", "i", i);


		CheckPlayerCheats(i);
		UpdatePlayerAfk(i);
	}

	return 1;
}


stock LoadTimers()
{
	processor_timer = SetTimer("ServerSecondTimer", PROCESSOR_UPDATE, true);
	countdown_timer = SetTimer("AfkTimer", 5000, true);
	minimap_timer = SetTimer("MiniMapTimer", 4000, true);


	printf("- Таймеры запущены");


	return 1;
}
