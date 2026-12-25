#if defined _srl_core_anticheat_included
	#endinput
#endif
#define _srl_core_anticheat_included

#include <YSI_Coding\y_hooks>

forward CheckVehicleRemoved(playerid);
forward OnKickDelayEnd(playerid);

new shot_count[MAX_PLAYERS];
new Float:player_health[MAX_PLAYERS];
new Float:player_armour[MAX_PLAYERS];



hook OnSecond(hour, minute, second)
{
	static health_tick;

	if(++health_tick < 20)
		return 1;


	health_tick = 0;


	CheckAllPlayersHealth();


	return 1;
}


public OnEnterExitModShop(playerid, enterexit, interiorid)
{
	printf("OnEnterExitModShop Name: %s", PlayerName(playerid));

	new
		string[200],
		house = player_info[playerid][pd_house];

	if(enterexit == 0)
	{
		teleport_grace_time[playerid] = 5;


		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			if(in_tuning[playerid])
			{
				if(house != NO_HOUSE)
				{
					if(GetPlayerVehicleID(playerid) == house_info[house][hd_car])
					{
						SendClientMessage(
							playerid,
							CYELLOW,
							"Если вы не можете двигаться, нажмите два раза клавишу 'ESC'"
						);


						if(tuning_shop[playerid] == 1)
						{
							format(
								string,
								sizeof string,
								"{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",
								workshop_info[0][wd_tuning_price]
							);
							Dialog_Open(
								playerid,
								Dialog:TuneSave,
								DIALOG_STYLE_MSGBOX,
								"{30C3F0}Сохранение тюнинга:",
								string,
								BUTTON_YES,
								BUTTON_NO
							);
						}


						if(tuning_shop[playerid] == 3)
						{
							format(
								string,
								sizeof string,
								"{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",
								workshop_info[1][wd_tuning_price]
							);
							Dialog_Open(
								playerid,
								Dialog:TuneSave,
								DIALOG_STYLE_MSGBOX,
								"{30C3F0}Сохранение тюнинга:",
								string,
								BUTTON_YES,
								BUTTON_NO
							);
						}


						if(tuning_shop[playerid] == 2)
						{
							format(
								string,
								sizeof string,
								"{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",
								workshop_info[2][wd_tuning_price]
							);
							Dialog_Open(
								playerid,
								Dialog:TuneSave,
								DIALOG_STYLE_MSGBOX,
								"{30C3F0}Сохранение тюнинга:",
								string,
								BUTTON_YES,
								BUTTON_NO
							);
						}
					}
				}
			}
		}


		in_tuning[playerid] = false;


		TogglePlayerControllable(playerid, true);
		GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);
	}


	if(enterexit == 1)
	{
		teleport_grace_time[playerid] = 5;


		SetPlayerHealthAC(playerid, 100.0);


		if(house != NO_HOUSE)
		{
			if(GetPlayerVehicleID(playerid) == house_info[house][hd_car])
			{
				tuning_shop[playerid] = interiorid;


				Dialog_Show(playerid, Dialog:TuneRemove);
			}
		}
	}


	return 1;
}


public CheckVehicleRemoved(playerid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new
		string[144],
		vehicle_id = GetPlayerVehicleID(playerid);

	if(IsPlane(vehicle_id))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			if(!player_info[playerid][pd_fly_license])
			{
				if(afk_data[playerid][ad_seconds] <= 0)
				{
					format(
						string,
						sizeof string,
						"[Античит] %s[%i] кикнут 'NOP AntiRemovePlayerFromVehicle'",
						PlayerName(playerid),
						playerid
					);
					SendAdminMessage(CORANGE, string, 1);
					SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9009");
					KillTimer(vehicle_remove_timer[playerid]);
					KickPlayerDelayed(playerid);
				}
			}
		}
	}

	else if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(afk_data[playerid][ad_seconds] <= 0)
		{
			format(
				string,
				sizeof string,
				"[Античит] %s[%i] кикнут 'NOP AntiRemovePlayerFromVehicle'",
				PlayerName(playerid),
				playerid
			);
			SendAdminMessage(CORANGE, string, 1);
			SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9010");
			KillTimer(vehicle_remove_timer[playerid]);
			KickPlayerDelayed(playerid);
		}
	}


	return 1;
}


public OnKickDelayEnd(playerid)
{
	return Kick(playerid);
}



AntiDeAMX()
{
	new dummy[][] =
	{
		"Unarmed (Fist)",
		"Brass K"
	};
	#pragma unused dummy
}



stock CheckPlayerCheats(playerid)
{
	new
		string[128],
		vehicle_id = GetPlayerVehicleID(playerid),
		model = vehicle_id ? GetVehicleModel(vehicle_id) : 0;

	CheckPlayerArmour(playerid);


	if(player_info[playerid][pd_jailed] != 0)
	{
		if(!IsPlayerInPrisonZone(playerid))
			RespawnPlayer(playerid);
	}


	if(model == 432 || model == 520 || model == 425)
	{
		if(player_info[playerid][pd_level] < 2)
		{
			if(player_info[playerid][pd_faction] == F_NONE)
				KickPlayerDelayed(playerid);
		}
	}


	if(weapon_check_delay[playerid] == 0)
	{
		if(is_logged_in[playerid])
		{
			new weapon = _:GetPlayerWeapon(playerid);

			if(weapon != 0)
			{
				if(!allowed_weapons[playerid][weapon])
				{
					if(weapon != 40)
					{
						new ip[20];

						GetPlayerIp(playerid, ip, sizeof ip);
						format(
							string,
							sizeof string,
							"[Античит]: %s[%i] был(а) кикнут(а) 'Чит на оружие'",
							PlayerName(playerid),
							playerid
						);
						SendAdminMessage(CORANGE, string, 1);
						format(
							string,
							sizeof string,
							"- Warns: %i из 3 | LVL: %i | IP: %s",
							player_info[playerid][pd_warns],
							player_info[playerid][pd_level],
							ip
						);
						SendAdminMessage(CGRADD, string, 1);
						SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9007");
						ResetPlayerWeaponsAC(playerid);
						KickPlayerDelayed(playerid);
					}
				}
			}
		}
	}


	if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
	{
		format(string, sizeof string, "[Античит] %s[%i] заблокирован за 'Jet Pack'", PlayerName(playerid), playerid);
		SendAdminMessage(CORANGE, string, 1);
		SendClientMessage(playerid, CORANGE, "Вы были заблокированы за использование чит программ");
		AddBan(playerid, "Античит", 3, "Jet Pack");

		return 1;
	}


	if(model != 538)
	{
		if(GetPlayerVehicleSpeed(playerid) >= 150)
		{
			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);

			if(pos_z < 20)
			{
				format(string, sizeof string, "[Античит] %s[%i] кикнут 'СпидХак'", PlayerName(playerid), playerid);
				SendAdminMessage(CORANGE, string, 1);
				SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9001");
				KickPlayerDelayed(playerid);

				return 1;
			}
		}
	}


	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return 1;


	new anim_index = GetPlayerAnimationIndex(playerid);

	if(!anim_index)
		return 1;


	new
		anim_lib[32],
		anim_name[32];

	GetAnimationName(anim_index, anim_lib, sizeof anim_lib, anim_name, sizeof anim_name);


	if(player_info[playerid][pd_level] < 2)
	{
		if(!strcmp(anim_lib, "PED", true))
		{
			if(!strcmp(anim_name, "RUN_PLAYER", true))
			{
				SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9000");
				KickPlayerDelayed(playerid);

				return 1;
			}
		}
	}


	if(!strcmp(anim_lib, "SWIM", true))
	{
		if(!strcmp(anim_name, "SWIM_crawl", true))
		{
			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);

			if(pos_z >= 15)
			{
				if(GetPlayerSpeed(playerid) > 60)
				{
					if(GetPlayerInterior(playerid) == 0)
					{
						format(
							string,
							sizeof string,
							"[Античит] %s[%i] кикнут 'Fly Hack'",
							PlayerName(playerid),
							playerid
						);
						SendAdminMessage(CORANGE, string, 1);
						ResetPlayerWeaponsAC(playerid);
						SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9008");
						KickPlayerDelayed(playerid);
					}
				}
			}
		}
	}


	return 1;
}


stock SyncPlayerMoney(playerid)
{
	new amount = GetPlayerMoney(playerid);

	if(player_info[playerid][pd_cash] != amount)
	{
		ResetPlayerMoney(playerid);
		GivePlayerMoney(playerid, player_info[playerid][pd_cash]);
	}

	return 1;
}


stock UpdatePlayerAfk(playerid)
{
	if(afk_data[playerid][ad_checked_tick] < afk_data[playerid][ad_update_tick])
	{
		if(afk_data[playerid][ad_active])
		{
			afk_data[playerid][ad_seconds] = 0;
			afk_data[playerid][ad_active] = false;
		}
	}


	if(afk_data[playerid][ad_active])
		afk_data[playerid][ad_seconds]++;


	if(player_info[playerid][pd_admin_level] < 1)
	{
		if(afk_data[playerid][ad_seconds] > 1800)
		{
			SendClientMessage(playerid, CORANGE, "Вы были отсоеденены от сервера (AFK)");


			afk_data[playerid][ad_seconds] = 0;


			KickPlayerDelayed(playerid);
		}
	}


	if(afk_data[playerid][ad_seconds] > 5)
	{
		if(Iter_Contains(RacePlayer, playerid))
		{
			race_player_count -= 1;
			race_prize -= 10000;


			Iter_Remove(RacePlayer, playerid);
			SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы. Причина: AFK");
		}


		if(Iter_Contains(PaintballPlayer, playerid))
		{
			Iter_Remove(PaintballPlayer, playerid);


			paintball_player_count -= 1;


			SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы. Причина: AFK");
		}
	}


	if(afk_data[playerid][ad_seconds] > 0)
	{
		new afk_text[50];

		format(afk_text, sizeof afk_text, "[AFK: %s]", FormatDuration(afk_data[playerid][ad_seconds]));
		SetPlayerChatBubble(playerid, afk_text, CYELLOW, 15.0, 1200);
		GameTextForPlayer(playerid, "~r~AFK: ~w~%s sec", 3000, 3, FormatDuration(afk_data[playerid][ad_seconds]));
	}


	return 1;
}


stock CheckAllPlayersHealth()
{
	foreach(new i : Player)
	{
		if(is_logged_in[i])
			UpdateSatietyBar(i);


		new Float:health;

		GetPlayerHealth(i, health);

		if(player_health[i] < health)
			SetPlayerHealth(i, player_health[i]);
		else
			player_health[i] = health;
	}

	return 1;
}


stock CheckPlayerArmour(playerid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new Float:armour;

	GetPlayerArmour(playerid, armour);

	if(player_armour[playerid] < armour)
		SetPlayerArmour(playerid, player_armour[playerid]);
	else
		player_armour[playerid] = armour;


	return 1;
}


stock UpdatePlayerGunSkill(playerid, newammo, oldammo)
{
	if(newammo >= oldammo)
		return 1;


	new
		skill,
		shots;

	switch(_:GetPlayerWeapon(playerid))
	{
		case 23:
			skill = 0, shots = 30;

		case 24:
			skill = 1, shots = 24;

		case 25:
			skill = 5, shots = 15;

		case 29:
			skill = 2, shots = 75;

		case 30:
			skill = 3, shots = 100;

		case 31:
			skill = 4, shots = 89;

		default:
			return 1;
	}


	shot_count[playerid]++;

	if(shot_count[playerid] < shots || player_info[playerid][pd_gun_skill][skill] >= 100)
		return 1;


	player_info[playerid][pd_gun_skill][skill]++;
	shot_count[playerid] = 0;


	SetPlayerSkills(playerid);


	return 1;
}


stock CheckMinerCart(playerid)
{
	if(carrying_ore[playerid])
	{
		new anim_index = GetPlayerAnimationIndex(playerid);

		if(!anim_index)
			return 1;


		new
			anim_lib[32],
			anim_name[32];

		GetAnimationName(anim_index, anim_lib, sizeof anim_lib, anim_name, sizeof anim_name);

		if(!strcmp(anim_lib, "PED", true))
		{
			if(!strcmp(anim_name, "FALL_", true, 5) || !strcmp(anim_name, "JUMP_", true, 5))
			{
				carrying_ore[playerid] = false;


				PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
				SendClientMessage(playerid, CRED, "Вы сломали телегу");


				if(IsPlayerAttachedObjectSlotUsed(playerid, 2))
					RemovePlayerAttachedObject(playerid, 2);


				if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
					RemovePlayerAttachedObject(playerid, 3);


				DisablePlayerCP(playerid);


				mining_started[playerid] = false;


				ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 1, SYNC_ALL);
				SetPlayerCP(playerid, -1808.0415, -1649.4071, 23.6948, 5);


				miner_point_active[playerid] = true;


				SetPlayerAttachedObject(
					playerid,
					1,
					18634,
					6,
					0.078222,
					0.000000,
					0.110844,
					298.897308,
					264.126861,
					193.350555,
					1.000000,
					1.000000,
					1.000000
				);
			}
		}
	}

	return 1;
}


stock ResetPlayerCarTuning(playerid)
{
	player_info[playerid][pd_car_tuning][0] = 0;
	player_info[playerid][pd_car_tuning][1] = 0;
	player_info[playerid][pd_car_tuning][2] = 0;
	player_info[playerid][pd_car_tuning][3] = 0;
	player_info[playerid][pd_car_tuning][4] = 0;
	player_info[playerid][pd_car_tuning][5] = 0;
	player_info[playerid][pd_car_tuning][6] = 0;
	player_info[playerid][pd_car_tuning][7] = 0;
	player_info[playerid][pd_car_tuning][8] = 0;
	player_info[playerid][pd_car_tuning][9] = 0;
	player_info[playerid][pd_car_tuning][10] = 0;
	player_info[playerid][pd_car_tuning][11] = 0;
	player_info[playerid][pd_car_tuning][12] = 0;

	return 1;
}


stock PutPlayerInVehicleAC(playerid, vehicleid, ispassenger)
{
	teleport_grace_time[playerid] = 7;


	PutPlayerInVehicle(playerid, vehicleid, ispassenger);


	return 1;
}


stock SetPlayerPosAC(playerid, Float:x, Float:y, Float:z)
{
	teleport_grace_time[playerid] = 7;


	SetPlayerPos(playerid, x, y, z);
	SetCameraBehindPlayer(playerid);


	selected_vehicle_colors[playerid][1] = 0;
	selected_vehicle_colors[playerid][0] = 0;


	return 1;
}


stock GivePlayerWeaponAC(playerid, weaponid, ammo)
{
	weapon_check_delay[playerid] = 7;


	GivePlayerWeapon(playerid, WEAPON:weaponid, ammo);


	allowed_weapons[playerid][weaponid] = 1;


	return 1;
}


stock ResetPlayerWeaponsAC(playerid)
{
	weapon_check_delay[playerid] = 7;


	ResetPlayerWeapons(playerid);


	return 1;
}


stock RemovePlayerFromVehicleAC(playerid)
{
	KillTimer(speedometer_timer[playerid]);
	HideSpeedometer(playerid);


	if(Iter_Contains(RacePlayer, playerid))
	{
		DisablePlayerRaceCP(playerid);
		RemoveVehicle(GetPlayerVehicleID(playerid));


		race_stage[playerid] = 0;
		race_checkpoint_count[playerid] = 0;


		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 831.9918, 1.6614, 1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);
		Iter_Remove(RacePlayer, playerid);
	}


	TogglePlayerControllable(playerid, true);
	RemovePlayerFromVehicle(playerid);


	vehicle_remove_timer[playerid] = SetTimerEx("CheckVehicleRemoved", 5800, false, "i", playerid);


	return 1;
}


stock SetPlayerHealthAC(playerid, Float:health)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	player_health[playerid] = health;


	SetPlayerHealth(playerid, health);


	player_info[playerid][pd_health] = health;

	new afk_text[50];

	if(health < 30)
	{
		format(afk_text, sizeof afk_text, "Здоровье: {E01B1B}%.0f", health);
		SetPlayerChatBubble(playerid, afk_text, 0x00FF40AA, 10.0, 10000);
	}
	else
	{
		format(afk_text, sizeof afk_text, "Здоровье: {FFFF00}%.0f", health);
		SetPlayerChatBubble(playerid, afk_text, 0x00FF40AA, 10.0, 10000);
	}


	return 1;
}


stock SetPlayerArmourAC(playerid, Float:armour)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	player_armour[playerid] = armour;


	SetPlayerArmour(playerid, armour);


	return 1;
}


stock SetPlayerACEnabled(playerid, bool:enable)
{
	for(new code = 0; code < 100; code++)
	{
		if(EnableAntiCheatForPlayer(playerid, code, _:enable) == -1)
			break;
	}

	return 1;
}


stock CheckPlayerConnection(playerid)
{
	new player_ip[32];

	GetPlayerIp(playerid, player_ip, sizeof player_ip);


	if(connect_checks {playerid} == 2)
	{
		SendClientMessage(playerid, CORANGE, "Вы были отсоеденены от сервера");
		KickPlayerDelayed(playerid);

		return 1;
	}


	connect_checks {playerid} += 1;

	new ip[2][16];

	GetPlayerIp(playerid, ip[0], 16);

	new x;

	foreach(new i : Player)
	{
		if(i == playerid)
			continue;


		GetPlayerIp(i, ip[1], 16);

		if(!strcmp(ip[0], ip[1]))
		{
			x++;

			if(x > 3)
			{
				SendClientMessage(i, CORANGE, "Вы были отсоеденены от сервера. #102");
				KickPlayerDelayed(i);

				return 1;
			}
		}
	}


	if(strfind(PlayerName(playerid), "[", true) != -1 || strfind(PlayerName(playerid), "]", true) != -1)
	{
		SendClientMessage(playerid, CORANGE, "Ошибка: В вашем имени слишком много недопустимых символов");
		KickPlayerDelayed(playerid);

		return 1;
	}


	if(strfind(PlayerName(playerid), "CM_", true) != -1 || strfind(PlayerName(playerid), "_CM", true) != -1)
	{
		SendClientMessage(playerid, CORANGE, "Ошибка: В вашем имени используются запрещённые символы");
		KickPlayerDelayed(playerid);

		return 1;
	}


	if(ContainsIpAddress(playerid, PlayerName(playerid)))
	{
		SendClientMessage(playerid, CORANGE, "Ошибка: В вашем имени слишком много цифр.");
		KickPlayerDelayed(playerid);

		return 1;
	}


	new
		player_name[MAX_PLAYER_NAME],
		count;

	GetPlayerName(playerid, player_name, sizeof player_name);

	for(new i, text_length = strlen(player_name); i < text_length; i++)
	{
		if(player_name[i] < '0')
			continue;


		if(player_name[i] > '9')
			continue;


		count++;

		if(count >= 2)
		{
			SendClientMessage(playerid, CUSAGE, "Ошибка: В вашем имени слишком много цифр. Цифры недопустимы в имени");
			KickPlayerDelayed(playerid);

			break;
		}
	}


	if(IsIpAddress(PlayerName(playerid)) || ContainsWebSite(PlayerName(playerid)))
	{
		SendClientMessage(playerid, CUSAGE, "Ошибка: В вашем имени слишком много недопустимых символов.");
		KickPlayerDelayed(playerid);

		return 1;
	}


	return 1;
}


stock KickPlayerDelayed(playerid)
{
	SetTimerEx("OnKickDelayEnd", 200, false, "i", playerid);

	return 1;
}
