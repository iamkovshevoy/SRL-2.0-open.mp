#if defined _srl_activity_race_included
	#endinput
#endif
#define _srl_activity_race_included

#include <YSI_Coding\y_hooks>

forward RaceTimer();

new race_winner_count = 0;
new race_result_text[3000] = " ";
new bool:race_active = false;
new bool:race_registration_closed = true;
new race_winners[3] = NO_TARGET;
new race_start_time;
new bool:race_started;
new bool:race_ending;
new race_end_time;
new race_countdown;

new Float:race_spawns[10][3] =
{
	{
		1467.3755, -2506.2107, 13.2899
	},
	{
		1467.3129, -2501.6650, 13.2899
	},
	{
		1467.2612, -2497.9148, 13.2899
	},
	{
		1467.1639, -2490.8682, 13.2899
	},
	{
		1467.0967, -2486.0012, 13.2899
	},
	{
		1467.0479, -2482.4634, 13.2899
	},
	{
		1459.4430, -2482.3569, 13.2647
	},
	{
		1459.4965, -2486.2336, 13.2647
	},
	{
		1459.5585, -2490.7378, 13.2647
	},
	{
		1459.6490, -2497.3008, 13.2648
	}
};

new race_vehicle_models[] =
{
	502, 429, 541, 503, 411
};

new Float:race_checkpoints[6][3] =
{
	{
		1522.6610, -2493.8652, 13.5547
	},
	{
		1808.2319, -2493.6616, 13.5547
	},
	{
		2109.1980, -2552.8550, 13.5547
	},
	{
		1745.5984, -2593.5420, 13.5547
	},
	{
		1436.6135, -2590.1357, 13.5547
	},
	{
		1422.2513, -2457.7205, 13.5547
	}
};



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == event_register_pickup[0])
	{
		if(race_registration_closed)
			return SendClientMessage(playerid, CGRADD, "Регистрация закрыта.");


		if(!player_info[playerid][pd_drive_license])
			return SendClientMessage(playerid, CGRADD, "У вас нет водительских прав");


		if(player_info[playerid][pd_level] <= 2)
			return SendClientMessage(playerid, CGRADD, "Участвовать можно с 3 уровня");


		if(player_info[playerid][pd_warns] >= 1)
		{
			SendClientMessage(playerid, CORANGE, "Вы не можете учавствовать с предупреждением.");
			SendClientMessage(
				playerid,
				CORANGE,
				"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт"
			);

			return 1;
		}


		if(Iter_Contains(RacePlayer, playerid))
			return SendClientMessage(playerid, CGRADD, "Вы уже зарегистрированы на гонку.");


		if(race_player_count >= 10)
			return SendClientMessage(playerid, CGRADD, "Все гоночные места уже заняты");


		race_prize += 10000;
		race_player_count += 1;
		event_place_number[playerid] = race_player_count;

		if(event_place_number[playerid] < 0)
			event_place_number[playerid] = 1;


		SendClientMessage(playerid, CBLUEE, "Зарегистрирован гонщик под номером: %i", event_place_number[playerid]);
		SendClientMessage(playerid, -1, "Вы зарегистрировались на гонку");
		Iter_Add(RacePlayer, playerid);


		return 1;
	}

	else if(pickupid == race_pickup[0])
	{
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 831.7769, 6.8750, 1004.1797);
		SetPlayerFacingAngle(playerid, 108.1610);

		return 1;
	}

	else if(pickupid == race_pickup[1])
	{
		race_checkpoint_count[playerid] = 0;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1952.9702, -2177.6379, 13.5469);
		SetPlayerFacingAngle(playerid, 353.8560);
		SetPlayerVirtualWorld(playerid, 0);


		if(Iter_Contains(RacePlayer, playerid))
		{
			Iter_Remove(RacePlayer, playerid);


			race_player_count -= 1;
			race_prize -= 10000;


			GivePlayerMoneyAC(playerid, 10000);
		}


		return 1;
	}

	return 1;
}


hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	new string[400];

	switch(race_stage[playerid])
	{
		case 10:
		{
			race_stage[playerid] = 11;


			DisablePlayerRaceCP(playerid);


			race_checkpoint_count[playerid] += 1;


			SetPlayerRaceCP(
				playerid,
				CP_TYPE:0,
				race_checkpoints[1][0],
				race_checkpoints[1][1],
				race_checkpoints[1][2],
				race_checkpoints[2][0],
				race_checkpoints[2][1],
				race_checkpoints[2][2],
				8.0
			);
		}

		case 11:
		{
			race_stage[playerid] = 12;


			DisablePlayerRaceCP(playerid);


			race_checkpoint_count[playerid] += 1;


			SetPlayerRaceCP(
				playerid,
				CP_TYPE:0,
				race_checkpoints[2][0],
				race_checkpoints[2][1],
				race_checkpoints[2][2],
				race_checkpoints[3][0],
				race_checkpoints[3][1],
				race_checkpoints[3][2],
				8
			);
		}

		case 12:
		{
			race_stage[playerid] = 13;


			DisablePlayerRaceCP(playerid);


			race_checkpoint_count[playerid] += 1;


			SetPlayerRaceCP(
				playerid,
				CP_TYPE:0,
				race_checkpoints[3][0],
				race_checkpoints[3][1],
				race_checkpoints[3][2],
				race_checkpoints[4][0],
				race_checkpoints[4][1],
				race_checkpoints[4][2],
				8
			);
		}

		case 13:
		{
			race_stage[playerid] = 10;


			DisablePlayerRaceCP(playerid);


			race_checkpoint_count[playerid] += 1;


			SetPlayerRaceCP(
				playerid,
				CP_TYPE:0,
				race_checkpoints[4][0],
				race_checkpoints[4][1],
				race_checkpoints[4][2],
				race_checkpoints[0][0],
				race_checkpoints[0][1],
				race_checkpoints[0][2],
				8
			);
		}
	}


	if(race_checkpoint_count[playerid] == 6)
		GameTextForPlayer(playerid, "Circles: ~b~1 / 5", 5000, GAME_TEXT_SUBTITLE);

	else if(race_checkpoint_count[playerid] == 10)
	{
		GameTextForPlayer(playerid, "Circles: ~b~2 / 5", 5000, GAME_TEXT_SUBTITLE);
		AddVehicleComponent(GetPlayerVehicleID(playerid), 1009);
		SendClientMessage(playerid, 0x00D900C8, "Подсказка: Нажмите ЛКМ, чтобы активировать закись азота");
	}

	else if(race_checkpoint_count[playerid] == 14)
		GameTextForPlayer(playerid, "Circles: ~b~3 / 5", 5000, GAME_TEXT_SUBTITLE);

	else if(race_checkpoint_count[playerid] == 18)
		GameTextForPlayer(playerid, "Circles: ~b~4 / 5", 5000, GAME_TEXT_SUBTITLE);

	else if(race_checkpoint_count[playerid] == 22)
	{
		SetPlayerRaceCP(
			playerid,
			CP_TYPE:1,
			race_checkpoints[5][0],
			race_checkpoints[5][1],
			race_checkpoints[5][2],
			0.0,
			0.0,
			0.0,
			8
		);
	}

	else if(race_checkpoint_count[playerid] > 22)
	{
		race_winner_count += 1;


		GameTextForPlayer(playerid, "~g~YOU FINISHED!", 5000, 3);


		if(race_winner_count <= 3)
		{
			format(
				race_result_text,
				3000,
				"%s\n{96E344}#%i. %s",
				race_result_text,
				race_winner_count,
				PlayerName(playerid)
			);
		}
		else
		{
			format(
				race_result_text,
				3000,
				"%s\n{FFFFFF}#%i. %s",
				race_result_text,
				race_winner_count,
				PlayerName(playerid)
			);
		}


		race_stage[playerid] = 0;


		RemoveVehicleComponent(GetPlayerVehicleID(playerid), 1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));
		DisablePlayerRaceCP(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 831.9918, 1.6614, 1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);


		race_checkpoint_count[playerid] = 0;


		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);


		if(race_winners[0] == NO_TARGET)
		{
			race_winners[0] = playerid;


			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i", race_prize / 2);
			GivePlayerMoneyAC(playerid, race_prize / 2);


			race_prize -= race_prize / 2;


			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof string, "~g~%s~n~finished - 1st", PlayerName(playerid));


			foreach(new i : RacePlayer)
				GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
		}

		else if(race_winners[1] == NO_TARGET)
		{
			race_winners[1] = playerid;


			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i", race_prize / 2);
			GivePlayerMoneyAC(playerid, race_prize / 2);


			race_prize -= race_prize / 2;


			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof string, "~g~%s~n~finished - 2nd", PlayerName(playerid));


			foreach(new i : RacePlayer)
				GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
		}

		else if(race_winners[2] == NO_TARGET)
		{
			race_winners[2] = playerid;


			SendClientMessage(playerid, CBLUEE, "Вы выиграли $%i", race_prize / 2);
			GivePlayerMoneyAC(playerid, race_prize / 2);


			race_prize -= race_prize / 2;


			Iter_Remove(RacePlayer, playerid);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			format(string, sizeof string, "~g~%s~n~finished - 3rd", PlayerName(playerid));


			foreach(new i : RacePlayer)
				GameTextForPlayer(i, string, 6000, GAME_TEXT_SUBTITLE);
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
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), 1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));


		race_player_count -= 1;
		race_prize -= 10000;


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
		RemoveVehicleComponent(GetPlayerVehicleID(playerid), 1009);
		RemoveVehicle(GetPlayerVehicleID(playerid));


		race_player_count -= 1;
		race_prize -= 10000;
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	race_stage[playerid] = 0;

	return 1;
}


hook OnSecond(hour, minute, second)
{
	if(minute != 10 || race_active)
		return 1;


	SendClientMessageToAll(
		0xD2D200AA,
		" Внимание! Начало гонок через 5 минут. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда"
	);


	race_result_text = " ";
	race_registration_closed = false;


	KillTimer(race_timer);


	race_start_time = 300;
	race_timer = SetTimer("RaceTimer", 1000, true);
	race_ending = false;
	race_prize = 0;
	race_active = true;


	return 1;
}


public RaceTimer()
{
	new string[200];

	race_start_time -= 1;


	if(!race_registration_closed)
	{
		format(
			string,
			sizeof string,
			"{DCF754}Начало гонок через:\n{FFFFFF}%s\n{E5FA28}Участников:\n{FFFFFF}%i\n{E5FA28}Призовой фонд:\n{FFFFFF}$%i",
			FormatDuration(race_start_time),
			race_player_count,
			race_prize
		);
		Update3DText(misc_labels[80], 0x008080FF, string);
	}


	if(race_ending)
		race_end_time -= 1;


	if(race_end_time <= 0)
	{
		if(race_ending)
		{
			race_registration_closed = true;
			race_player_count = 0;
			race_active = false;
			race_ending = false;


			Update3DText(misc_labels[80], 0x00D900C8, " ");


			foreach(new i : RaceVehicle)
			{
				ResetVehicleData(i);
				DestroyVehicle(i);
			}


			Iter_Clear(RaceVehicle);


			race_winner_count = 0;


			SendClientMessageToAll(
				0xD2D200AA,
				" Внимание! Гонка завершенa. Посмотреть список победителей (( /racelist ))"
			);


			foreach(new i : Player)
			{
				race_stage[i] = 0;


				DisablePlayerCP(i);

				if(Iter_Contains(RacePlayer, i))
				{
					DisablePlayerRaceCP(i);
					SetPlayerInterior(i, 3);
					SetPlayerPosAC(i, 831.9918, 1.6614, 1004.1797);
					SetPlayerFacingAngle(i, 39.0413);
				}
			}


			Iter_Clear(RacePlayer);
			KillTimer(race_timer);
		}
	}


	if(race_started)
	{
		race_end_time -= 1;
		race_countdown -= 1;


		foreach(new i : RacePlayer)
		{
			GameTextForPlayer(i, "%i", 1000, 3, race_countdown);
			PlayerPlaySound(i, 1056, 0.0, 0.0, 0.0);
		}


		if(race_countdown <= 0)
		{
			for(new h = 0; h < sizeof race_winners; h++)
				race_winners[h] = NO_TARGET;


			foreach(new i : RacePlayer)
			{
				race_stage[i] = 10;


				GameTextForPlayer(i, "~r~GO! GO! GO!", 5000, 3);
				PlayerPlaySound(i, 1057, 0.0, 0.0, 0.0);


				race_checkpoint_count[i] += 1;


				SetPlayerRaceCP(
					i,
					CP_TYPE:0,
					race_checkpoints[0][0],
					race_checkpoints[0][1],
					race_checkpoints[0][2],
					race_checkpoints[1][0],
					race_checkpoints[1][1],
					race_checkpoints[1][2],
					8.0
				);
				TogglePlayerControllable(i, true);
				SetVehicleParamsEx(
					GetPlayerVehicleID(i),
					1,
					1,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					vehicle_boot,
					vehicle_objective
				);
			}


			SendClientMessageToAll(
				0xD2D200AA,
				" Внимание! Гонка началась. Трасса: Аэропорт Лос - Сантос. Призовой фонд: $%i",
				race_prize
			);


			race_registration_closed = true;
			race_result_text = " ";
			race_started = false;
			race_ending = true;


			Update3DText(misc_labels[80], 0x00D900C8, " ");
		}
	}


	if(race_start_time == 120)
	{
		SendClientMessageToAll(
			0xD2D200AA,
			" Внимание! Начало гонок через 2 минуты. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда"
		);


		race_registration_closed = false;
		race_result_text = " ";


		foreach(new i : RacePlayer)
			SendClientMessage(i, CBLUEE, " Ваш регистрационный гоночный номер: %i", event_place_number[i]);
	}


	if(race_start_time == 0)
	{
		new
			random_spawn = random(sizeof race_vehicle_models),
			race_model = race_vehicle_models[random_spawn];

		race_registration_closed = false;


		if(race_player_count < 3)
		{
			SendClientMessageToAll(
				0xD2D200AA,
				" Внимание! Гонка отменена из-за недостаточного колличества участников!"
			);


			race_registration_closed = true;
			race_active = false;
			race_result_text = " ";


			Update3DText(misc_labels[80], 0x00D900C8, " ");


			race_player_count = 0;


			Iter_Clear(RacePlayer);


			for(new h = 0; h < sizeof race_winners; h++)
				race_winners[h] = NO_TARGET;


			KillTimer(race_timer);


			return 1;
		}


		foreach(new i : RacePlayer)
		{
			new random_index;

			random_index = random(sizeof race_spawns);

			new vehicle_id = CreateVehicle(
				race_model,
				race_spawns[random_index][0],
				race_spawns[random_index][1],
				race_spawns[random_index][2],
				270.7900,
				-1,
				-1,
				60000
			);

			Iter_Add(RaceVehicle, vehicle_id);


			is_vehicle_locked[vehicle_id] = false;


			PutPlayerInVehicleAC(i, vehicle_id, 0);


			vehicle_fuel[vehicle_id] = 100;


			TogglePlayerControllable(i, false);
			SendClientMessage(i, CBLUEE, "Пожалуйста подождите...");


			race_player_count = 0;
			race_started = true;


			GameTextForPlayer(i, "3", 1000, 3);
			TogglePlayerControllable(i, false);
			SetPlayerInterior(i, 0);


			race_registration_closed = true;
			race_end_time = 350;
			race_started = true;
			race_countdown = 3;


			GameTextForPlayer(i, "3", 1000, 3);


			race_result_text = " ";


			Update3DText(misc_labels[80], 0x79F200AA, " ");
		}
	}


	return 1;
}



CMD:arace(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(race_active)
		return SendClientMessage(playerid, CGRADD, "Гонка уже начата.");


	SendClientMessageToAll(
		0xD2D200AA,
		" Внимание! Начало гонок через 5 минут. Трасса: Аэропорт Лос - Сантос. Регистрация у въезда"
	);


	race_start_time = 300;
	race_result_text = " ";
	race_registration_closed = false;


	KillTimer(race_timer);


	race_timer = SetTimer("RaceTimer", 1000, true);
	race_ending = false;
	race_prize = 0;
	race_active = true;


	return 1;
}


CMD:racelist(playerid, const params[])
{
	return Dialog_Message(playerid, "{30C3F0}Список гонщиков:", race_result_text, BUTTON_HIDE);
}
