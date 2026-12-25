#if defined _srl_activity_paintball_included
	#endinput
#endif
#define _srl_activity_paintball_included

#include <YSI_Coding\y_hooks>

forward PaintballTimer();

new paintball_arena;
new paintball_start_time;
new bool:paintball_round_started = true;
new bool:paintball_active = false;

new Float:paintball_spawns_first[6][3] =
{
	{
		2563.6877, 2807.0288, 10.8203
	},
	{
		2554.0505, 2837.7419, 10.8203
	},
	{
		2585.6748, 2848.5283, 10.8203
	},
	{
		2598.7083, 2843.5200, 10.8203
	},
	{
		2546.7622, 2830.9004, 14.2559
	},
	{
		2575.9900, 2839.3103, 19.9922
	}
};

new Float:paintball_spawns_second[6][3] =
{
	{
		-973.7027, 1077.1874, 1344.9927
	},
	{
		-968.8734, 1098.9012, 1345.0068
	},
	{
		-970.1556, 1019.8835, 1345.0763
	},
	{
		-1136.8641, 1019.9990, 1345.7513
	},
	{
		-1131.6132, 1042.1890, 1345.7379
	},
	{
		-1135.4269, 1099.0701, 1345.8190
	}
};

new paintball_result_text[3000] = " ";
new paintball_end_time;
new bool:paintball_running;
new paintball_kills[MAX_PLAYERS];
new paintball_deaths[MAX_PLAYERS];



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == paintball_gun_pickup[1] || pickupid == paintball_gun_pickup[4] || pickupid == paintball_gun_pickup[7])
	{
		if(Iter_Contains(PaintballPlayer, playerid))
			return GivePlayerWeaponAC(playerid, 25, 25);
	}

	else if(pickupid == paintball_gun_pickup[0])
	{
		if(Iter_Contains(PaintballPlayer, playerid))
			return GivePlayerWeaponAC(playerid, 24, 24);
	}

	else if(pickupid == paintball_gun_pickup[2] || pickupid == paintball_gun_pickup[6] || pickupid == paintball_gun_pickup[9])
	{
		if(Iter_Contains(PaintballPlayer, playerid))
			return GivePlayerWeaponAC(playerid, 31, 25);
	}

	else if(pickupid == paintball_gun_pickup[3] || pickupid == paintball_gun_pickup[5] || pickupid == paintball_gun_pickup[8])
	{
		if(Iter_Contains(PaintballPlayer, playerid))
			return GivePlayerWeaponAC(playerid, 29, 25);
	}

	else if(pickupid == paintball_pickup[0])
	{
		if(paintball_round_started)
			return SendClientMessage(playerid, CGRADD, "Регистрация закрыта.");


		if(player_info[playerid][pd_level] <= 2)
			return SendClientMessage(playerid, CGRADD, "Участвовать можно с 3-х лет проживания в штате.");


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


		SetPlayerInterior(playerid, 7);
		SetPlayerArmedWeapon(playerid, WEAPON:0);
		SetPlayerPosAC(playerid, 315.0114, -141.0909, 999.6016);
		SetPlayerFacingAngle(playerid, 5.9869);
		SetPlayerVirtualWorld(playerid, 1);


		if(!Iter_Contains(PaintballPlayer, playerid))
		{
			SendClientMessage(
				playerid,
				0x00D900C8,
				"Подсказка: Для того, чтобы принять участие в пейнтболе, Вам следует зарегистрироваться на матч."
			);
			SendClientMessage(
				playerid,
				0x00D900C8,
				"Подсказка: Чем больше убийств и меньше смертей, тем больше будет размер приза, который вы получите в конце матча."
			);
			SendClientMessage(
				playerid,
				CLIGHTGREEN,
				"Подсказка: Цена одного убийства составляет $1000. За каждую свою смерть вы проиграете 500$."
			);
		}


		return 1;
	}

	else if(pickupid == paintball_pickup[1])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 520.7940, -1812.6935, 6.5781);
		SetPlayerFacingAngle(playerid, 85.5874);
		SetPlayerVirtualWorld(playerid, 0);


		if(Iter_Contains(PaintballPlayer, playerid))
		{
			Iter_Remove(PaintballPlayer, playerid);


			paintball_player_count -= 1;
		}


		return 1;
	}

	else if(pickupid == event_register_pickup[1])
	{
		if(paintball_round_started)
			return SendClientMessage(playerid, CGRADD, "Регистрация закрыта.");


		if(player_info[playerid][pd_level] <= 2)
			return SendClientMessage(playerid, CGRADD, "Участвовать можно с 3-х лет проживания в штате.");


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


		if(Iter_Contains(PaintballPlayer, playerid))
			return SendClientMessage(playerid, CGRADD, " Вы уже зарегистрированы на матч.");


		paintball_player_count += 1;
		event_place_number[playerid] = paintball_player_count;

		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы зарегистрировались на матч под номером: %i",
			event_place_number[playerid]
		);
		Iter_Add(PaintballPlayer, playerid);


		return 1;
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(Iter_Contains(PaintballPlayer, playerid))
	{
		if(paintball_arena == 1)
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2581.7427, 2825.7510, 10.8203))
			{
				SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы.");
				Iter_Remove(PaintballPlayer, playerid);
			}
		}
	}


	if(killerid != INVALID_PLAYER_ID)
	{
		if(Iter_Contains(PaintballPlayer, killerid))
		{
			if(Iter_Contains(PaintballPlayer, playerid))
			{
				SetPlayerHealthAC(killerid, 100.0);


				paintball_kills[killerid]++;
				paintball_deaths[playerid]++;

				GameTextForPlayer(
					playerid,
					"~r~Kills: ~w~%i ~r~Death: ~w~%i",
					5000,
					GAME_TEXT_SUBTITLE,
					paintball_kills[playerid],
					paintball_deaths[playerid]
				);
				GameTextForPlayer(
					killerid,
					"~g~100HP~n~~r~ Kills: ~w~%i ~r~Death: ~w~%i",
					5000,
					GAME_TEXT_SUBTITLE,
					paintball_kills[killerid],
					paintball_deaths[killerid]
				);
			}
		}
	}


	return 1;
}


hook OnSpawnForced(playerid)
{
	if(!paintball_round_started || !Iter_Contains(PaintballPlayer, playerid))
	{
		Iter_Remove(PaintballPlayer, playerid);

		return 1;
	}


	ResetPlayerWeaponsAC(playerid);
	SetPlayerHealthAC(playerid, 100.0);
	SetPlayerArmourAC(playerid, 0);

	new random_index;

	if(paintball_arena == 1)
	{
		random_index = random(sizeof paintball_spawns_first);

		SetPlayerPosAC(
			playerid,
			paintball_spawns_first[random_index][0],
			paintball_spawns_first[random_index][1],
			paintball_spawns_first[random_index][2]
		);
		SetPlayerInterior(playerid, 0);
	}
	else
	{
		random_index = random(sizeof paintball_spawns_second);

		SetPlayerPosAC(
			playerid,
			paintball_spawns_second[random_index][0],
			paintball_spawns_second[random_index][1],
			paintball_spawns_second[random_index][2]
		);
		SetPlayerInterior(playerid, 10);
	}


	SetPlayerVirtualWorld(playerid, 0);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnSecond(hour, minute, second)
{
	if(minute != 40 || paintball_active)
		return 1;


	switch(hour)
	{
		case 0, 12, 14, 16, 18, 20, 22:
		{
		}

		default:
			return 1;
	}


	paintball_active = true;
	paintball_start_time = 300;
	paintball_round_started = false;
	paintball_timer = SetTimer("PaintballTimer", 1000, true);


	if(random(2) == 1)
	{
		SendClientMessageToAll(
			0xFFAAFFAA,
			" Внимание! Начало пейнтболa через 5 минут. Место проведения: Заброшенный военный завод K.A.C.C. Регистрация на пляже ЛС"
		);


		paintball_arena = 1;
	}
	else
	{
		SendClientMessageToAll(
			0xFFAAFFAA,
			" Внимание! Начало пейнтболa через 5 минут. Место проведения: RC Battlefield. Регистрация на пляже ЛС"
		);


		paintball_arena = 2;
	}


	return 1;
}


public PaintballTimer()
{
	new string[130];

	paintball_start_time -= 1;


	if(paintball_running)
	{
		paintball_end_time -= 1;


		if(paintball_arena == 1)
		{
			format(
				string,
				sizeof string,
				"{E5FA28}Раунд закончится через:\n{FFFFFF}%s минут(ы)",
				FormatDuration(paintball_end_time)
			);
			Update3DText(misc_labels[79], 0x008080FF, string);
		}
		else
		{
			format(
				string,
				sizeof string,
				"{E5FA28}Раунд закончится через:\n{FFFFFF}%s минут(ы)",
				FormatDuration(paintball_end_time)
			);
			Update3DText(misc_labels[81], 0x008080FF, string);
		}


		if(paintball_end_time == 0)
		{
			Update3DText(misc_labels[78], 0x00D900C8, " ");
			Update3DText(misc_labels[79], 0x79F200AA, " ");
			Update3DText(misc_labels[81], 0x79F200AA, " ");
			SendClientMessageToAll(
				0xFFAAFFAA,
				" Внимание! Пейнтбол окончен. (( Посмотреть список участников: /paintlist ))"
			);


			foreach(new i : PaintballPlayer)
			{
				new price = paintball_kills[i] * 1000 - paintball_deaths[i] * 500;

				SendClientMessage(
					i,
					-1,
					" Вы убили: %i. Вы погибли: %i. Вы выиграли или проиграли: {37EB23}$%i",
					paintball_kills[i],
					paintball_deaths[i],
					price
				);
				format(
					paintball_result_text,
					3000,
					"%s\n- %s  [ +%i ] [ -%i ] [ $%i ]",
					paintball_result_text,
					PlayerName(i),
					paintball_kills[i],
					paintball_deaths[i],
					price
				);
				ResetPlayerWeaponsAC(i);
				PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);
				SetPlayerPosAC(i, 307.4971, -142.1225, 1004.0625);
				SetPlayerFacingAngle(i, 270.7548);
				SetPlayerVirtualWorld(i, 1);
				SetPlayerInterior(i, 7);
				SetPlayerFactionColor(i);


				player_info[i][pd_bank] += price;
				paintball_kills[i] = 0;
				paintball_deaths[i] = 0;
			}


			Iter_Clear(PaintballPlayer);


			paintball_round_started = true;
			paintball_running = false;
			paintball_active = false;


			KillTimer(paintball_timer);
		}


		return 1;
	}


	if(!paintball_round_started)
	{
		if(paintball_arena == 1)
		{
			format(
				string,
				sizeof string,
				"{D7EB23}Матч начнётся через:\n{FFFFFF}%s\n{D7EB23}Место проведения:\n {FFFFFF}Заброшенный военный завод K.A.C.C",
				FormatDuration(paintball_start_time)
			);
			Update3DText(misc_labels[78], 0x008080FF, string);
		}
		else
		{
			format(
				string,
				sizeof string,
				"{D7EB23}Матч начнётся через:\n{FFFFFF}%s\n{D7EB23}Место проведения:\n {FFFFFF}RC Battlefield",
				FormatDuration(paintball_start_time)
			);
			Update3DText(misc_labels[78], 0x008080FF, string);
		}
	}


	if(paintball_start_time == 120)
	{
		SendClientMessageToAll(
			0xFFAAFFAA,
			" Внимание! Начало пейнтболa через 2 минуты. Место регистрации: Пляж Лос Сантос"
		);


		paintball_round_started = false;
	}


	if(paintball_start_time == 0)
	{
		if(paintball_player_count < 1)
		{
			Update3DText(misc_labels[78], 0x00D900C8, " ");
			Update3DText(misc_labels[79], 0x79F200AA, " ");
			Update3DText(misc_labels[81], 0x79F200AA, " ");
			SendClientMessageToAll(
				0xFFAAFFAA,
				" Внимание! Матч по пейнтболу отменен из-за недостаточного количества участников"
			);


			paintball_round_started = true;
			paintball_active = false;
			paintball_player_count = 0;


			Iter_Clear(PaintballPlayer);


			return KillTimer(paintball_timer);
		}


		paintball_round_started = true;
		paintball_end_time = 300;
		paintball_player_count = 0;
		paintball_running = true;
		paintball_result_text = " ";


		Update3DText(misc_labels[78], CREDD, " ");
		SendClientMessageToAll(0xFFAAFFAA, " Внимание! Матч по пейнтболу стартовал. Длительность матча: 5 минут");


		foreach(new i : PaintballPlayer)
		{
			teleport_grace_time[i] = 5;
			paintball_kills[i] = 0;
			paintball_deaths[i] = 0;

			new random_index;

			SetPlayerArmourAC(i, 0);
			ResetPlayerWeaponsAC(i);
			SendClientMessage(i, CYELLOW, "Здесь каждый сам за себя! Найдите себе оружие, чтобы убить противника!");
			PlayerPlaySound(i, 1097, 0.0, 0.0, 0.0);


			if(paintball_arena == 1)
			{
				SetPlayerVirtualWorld(i, 0);
				SetPlayerInterior(i, 0);


				random_index = random(sizeof paintball_spawns_first);

				SetPlayerPosAC(
					i,
					paintball_spawns_first[random_index][0],
					paintball_spawns_first[random_index][1],
					paintball_spawns_first[random_index][2]
				);
			}
			else
			{
				SetPlayerVirtualWorld(i, 0);
				SetPlayerInterior(i, 10);


				random_index = random(sizeof paintball_spawns_second);

				SetPlayerPosAC(
					i,
					paintball_spawns_second[random_index][0],
					paintball_spawns_second[random_index][1],
					paintball_spawns_second[random_index][2]
				);
			}
		}
	}


	return 1;
}



CMD:apaint(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(paintball_active)
		return SendClientMessage(playerid, CGRADD, "Пеинтбол уже начат.");


	paintball_start_time = 300;
	paintball_active = true;
	paintball_round_started = false;
	paintball_timer = SetTimer("PaintballTimer", 1000, true);

	new random_index = 0 + random(2);

	if(random_index == 1)
	{
		SendClientMessageToAll(
			0xFFAAFFAA,
			" Внимание! Начало пейнтболa через 5 минут. Место проведения: Заброшенный военный завод K.A.C.C. Регистрация на пляже ЛС"
		);


		paintball_arena = 1;
	}
	else
	{
		SendClientMessageToAll(
			0xFFAAFFAA,
			" Внимание! Начало пейнтболa через 5 минут. Место проведения: RC Battlefield. Регистрация на пляже ЛС"
		);


		paintball_arena = 2;
	}


	return 1;
}


CMD:paintlist(playerid, const params[])
{
	return Dialog_Message(playerid, "{30C3F0}Список участников:", paintball_result_text, BUTTON_HIDE);
}
