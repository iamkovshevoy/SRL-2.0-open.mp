#if defined _srl_admin_spectate_included
	#endinput
#endif
#define _srl_admin_spectate_included

#include <YSI_Coding\y_hooks>

new spectate_interior[MAX_PLAYERS];
new spectate_world[MAX_PLAYERS];



hook OnPlayerSelectedMenuRow(playerid, row)
{
	new
		Menu:menu = GetPlayerMenu(playerid),
		string[144];

	if(menu == spectate_menu)
	{
		switch(row)
		{
			case 2:
			{
				format(string, sizeof string, "/gm %i", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);

				return 1;
			}

			case 5:
			{
				if(player_info[playerid][pd_admin_level] < 2)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
					ShowMenuForPlayer(spectate_menu, playerid);

					return 1;
				}


				format(string, sizeof string, "/getip %i", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);
			}

			case 3:
			{
				format(string, sizeof string, "/getstats %i", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);
			}

			case 4:
			{
				format(string, sizeof string, "/slap %i", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);
			}

			case 0:
				StartSpectate(playerid, spectate_target[playerid]);

			case 1:
			{
				format(string, sizeof string, "/mute %i 60", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);
			}

			case 9:
				StopSpectate(playerid);

			case 6:
			{
				if(player_info[playerid][pd_admin_level] < 3)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
					ShowMenuForPlayer(spectate_menu, playerid);

					return 1;
				}


				format(string, sizeof string, "/weapons %i", spectate_target[playerid]);
				PC_EmulateCommand(playerid, string);
				ShowMenuForPlayer(spectate_menu, playerid);


				return 1;
			}

			case 7:
			{
				if(player_info[playerid][pd_admin_level] < 3)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
					ShowMenuForPlayer(spectate_menu, playerid);

					return 1;
				}


				Dialog_Show(playerid, Dialog:AdminKickInput);
				ShowMenuForPlayer(spectate_menu, playerid);


				return 1;
			}

			case 8:
			{
				if(player_info[playerid][pd_admin_level] < 2)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
					ShowMenuForPlayer(spectate_menu, playerid);

					return 1;
				}


				Dialog_Show(playerid, Dialog:AdminWarnInput);
				ShowMenuForPlayer(spectate_menu, playerid);


				return 1;
			}
		}

		return 1;
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	foreach(new i : Admin)
	{
		if(player_info[i][pd_admin_level] <= 1)
			continue;


		if(spectate_target[i] != playerid)
			continue;


		StopSpectate(i);
		GameTextForPlayer(i, "~w~Player ~r~Disconnect", 1000, GAME_TEXT_SUBTITLE);
	}

	return 1;
}


hook OnSpawnForced(playerid)
{
	if(player_info[playerid][pd_admin_level] <= 0)
		return 1;


	HideMenuForPlayer(spectate_menu, playerid);


	spectate_target[playerid] = NO_TARGET;


	if(spectate_return_pos[playerid][0] == 0.0)
		return 1;


	SetPlayerPosAC(
		playerid,
		spectate_return_pos[playerid][0],
		spectate_return_pos[playerid][1],
		spectate_return_pos[playerid][2]
	);
	SetPlayerVirtualWorld(playerid, spectate_world[playerid]);
	SetPlayerInterior(playerid, spectate_interior[playerid]);


	spectate_return_pos[playerid][0] = 0.0;
	spectate_return_pos[playerid][1] = 0.0;
	spectate_return_pos[playerid][2] = 0.0;
	spectate_world[playerid] = 0;
	spectate_interior[playerid] = 0;


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerSecond(playerid)
{
	if(player_info[playerid][pd_admin_level] >= 2)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
		{
			if(IsPlayerConnected(spectate_target[playerid]))
				ShowReconInfo(playerid, spectate_target[playerid]);
		}
	}

	return 1;
}



stock ShowReconInfo(playerid, target_id)
{
	if(player_info[playerid][pd_admin_level] < 2)
		return 1;


	new
		interior = GetPlayerInterior(target_id),
		world = GetPlayerVirtualWorld(target_id);

	SetPlayerVirtualWorld(playerid, world);
	SetPlayerInterior(playerid, interior);

	new
		ping = GetPlayerPing(target_id),
		Float:health;

	GetPlayerHealth(target_id, health);

	new
		player_level = player_info[target_id][pd_level],
		cash = player_info[target_id][pd_cash],
		bank_money = player_info[target_id][pd_bank];

	GameTextForPlayer(
		playerid,
		"LVL: ~g~%i ~w~HP: ~r~%.0f~w~ PING: ~y~%i ~n~~w~$: ~y~%i ~w~Bank: ~y~%i~n~~w~In Game: ~y~%s",
		9999,
		GAME_TEXT_SUBTITLE,
		player_level,
		health,
		ping,
		cash,
		bank_money,
		FormatDuration(player_temp[target_id][pt_session_time])
	);


	return 1;
}


stock StartSpectate(playerid, target_id)
{
	HideSpeedometer(playerid);


	foreach(new x : Player)
	{
		if(GetPlayerState(x) != PLAYER_STATE_SPECTATING)
			continue;


		if(spectate_id[x] != playerid)
			continue;


		AdvanceSpectate(x);
	}


	ShowMenuForPlayer(spectate_menu, playerid);


	if(IsPlayerInAnyVehicle(target_id))
	{
		SetPlayerInterior(playerid, GetPlayerInterior(target_id));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(target_id));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectateVehicle(playerid, GetPlayerVehicleID(target_id));


		spectate_id[playerid] = target_id;
	}
	else
	{
		SetPlayerInterior(playerid, GetPlayerInterior(target_id));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(target_id));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectatePlayer(playerid, target_id);


		spectate_id[playerid] = target_id;
	}


	return 1;
}


stock StopSpectate(playerid)
{
	SetPlayerHealthAC(playerid, 100.0);


	spectate_target[playerid] = NO_TARGET;


	HideMenuForPlayer(spectate_menu, playerid);
	TogglePlayerSpectating(playerid, false);


	spectate_id[playerid] = INVALID_PLAYER_ID;


	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	GameTextForPlayer(playerid, "~w~RECON ~r~OFF", 1000, GAME_TEXT_SUBTITLE);


	return 1;
}


stock bool:CanBeSpectated(target_id)
{
	switch(GetPlayerState(target_id))
	{
		case PLAYER_STATE_ONFOOT, PLAYER_STATE_DRIVER, PLAYER_STATE_PASSENGER:
			return true;
	}

	return false;
}


stock AdvanceSpectate(playerid)
{
	if(Iter_Count(Player) == 2)
	{
		StopSpectate(playerid);

		return 1;
	}


	if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING || spectate_id[playerid] == INVALID_PLAYER_ID)
		return 1;


	new
		first_target = INVALID_PLAYER_ID,
		next_target = INVALID_PLAYER_ID;

	foreach(new i : Player)
	{
		if(i == playerid || !CanBeSpectated(i))
			continue;


		if(i > spectate_id[playerid])
		{
			next_target = i;

			break;
		}


		if(first_target == INVALID_PLAYER_ID)
			first_target = i;
	}


	if(next_target == INVALID_PLAYER_ID)
		next_target = first_target;


	if(next_target != INVALID_PLAYER_ID)
		StartSpectate(playerid, next_target);


	return 1;
}



CMD:weapons(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new target_id;

	if(sscanf(params, "i", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /weapons [id игрока]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, 0xB30000AA, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	new
		weapons[7][2],
		gun_name[20];

	SendClientMessage(playerid, CBLUEE, "Проверка слотов на оружие: %s", PlayerName(target_id));


	for(new gun_slot = 0; gun_slot < 7; gun_slot++)
	{
		GetPlayerWeaponData(target_id, WEAPON_SLOT:gun_slot, WEAPON:weapons[gun_slot][0], weapons[gun_slot][1]);

		if(weapons[gun_slot][0] <= 0)
			SendClientMessage(playerid, CGRADD, "[%i]: [Пусто]", gun_slot);
		else
		{
			switch(weapons[gun_slot][0])
			{
				case 31:
					gun_name = "M4";

				case 30:
					gun_name = "AK47";

				case 25:
					gun_name = "Shotgun";

				case 29:
					gun_name = "MP5";

				case 24:
					gun_name = "Deagle";

				case 33:
					gun_name = "Rifle";

				case 23:
					gun_name = "SDPistol";

				default:
					gun_name = "Предмет";
			}


			SendClientMessage(
				playerid,
				-1,
				"Оружие: %s[%i] - патроны: %i",
				gun_name,
				weapons[gun_slot][0],
				weapons[gun_slot][1]
			);
		}
	}


	return 1;
}


CMD:getip(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getip [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	new player_ip[20];

	GetPlayerIp(target_id, player_ip, sizeof player_ip);
	SendClientMessage(
		playerid,
		CBLUEE,
		"[%s] IP: %s | L-IP: %s | R-IP: %s",
		PlayerName(target_id),
		player_ip,
		player_temp[target_id][pt_last_ip],
		player_temp[target_id][pt_register_ip]
	);


	return 1;
}


CMD:getstats(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getstats [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	new sex_text[32];

	switch(player_info[target_id][pd_sex])
	{
		case 1:
			sex_text = "Мужчина";

		case 2:
			sex_text = "Женщина";
	}


	new faction_text[32];

	switch(player_info[target_id][pd_faction])
	{
		case 0:
			faction_text = "Неизвестно";

		case 1:
			faction_text = "Полиция LS";

		case 2:
			faction_text = "ФБР";

		case 3:
			faction_text = "ВМФ";

		case 4:
			faction_text = "Байкеры";

		case 5:
			faction_text = "ЛКН";

		case 6:
			faction_text = "Yakuza";

		case 7:
			faction_text = "Мэрия";

		case 8:
			faction_text = "Казино";

		case 9:
			faction_text = "SA News";

		case 10:
			faction_text = "SFPD";

		case 11:
			faction_text = "Автошкола";

		case 12:
			faction_text = "Ballas";

		case 13:
			faction_text = "Vagos";

		case 14:
			faction_text = "Русская Мафия";

		case 15:
			faction_text = "Grove";

		case 16:
			faction_text = "LS NEWS";

		case 17:
			faction_text = "Aztecas";

		case 18:
			faction_text = "Rifa Gang";

		case 19:
			faction_text = "Армия ЛВ";

		case 20:
			faction_text = "LV NEWS";

		case 21:
			faction_text = "LVPD";

		case F_MEDICS:
			faction_text = "МЧС";
	}


	new
		rank_text = player_info[target_id][pd_rank],
		cash = player_info[target_id][pd_cash],
		level = player_info[target_id][pd_level],
		exp = player_info[target_id][pd_exp],
		next_level = player_info[target_id][pd_level] + 1,
		exp_needed = next_level * level_exp,
		phone_number = player_info[target_id][pd_phone_number],
		warns = player_info[target_id][pd_warns],
		donate_total = player_info[target_id][pd_donate_total],
		bank = player_info[target_id][pd_bank],
		house = player_info[target_id][pd_house],
		business = player_info[target_id][pd_business],
		car = player_info[target_id][pd_car][0],
		workshop_text = player_info[target_id][pd_workshop],
		donate_money = player_info[target_id][pd_donate_balance],
		old_nick[30];

	if(Account_Exists(PlayerName(target_id)))
	{
		new account = Account_Open(PlayerName(target_id));

		Account_GetString(account, "old_name", old_nick);
		Account_Close(account);
	}


	new stats_text[700];

	format(
		stats_text,
		sizeof stats_text,
		"R-IP: %s\nДата регистрации: %s\nПредыдущий ник: %s\nИмя: %s\n\nУровень: %i\nExp: %i/%i\nMoney: %i\nТелефон: %i\nWarns: %i из 3\nДонат счёт: %i\nБанк: %i\n\nМашина: [ID: %i]\nБизнес: [#%i]\nДом: [#%i]\nМастерская: [#%i]\n\nОрганизация: %s\nРанг: %i\nПол: %s\nSkin: %i\nJobSkin: %i\nРубли: %i\nВложил(а): %i р\nМыло: %s\nVIP: %i",
		player_temp[target_id][pt_register_ip],
		player_temp[target_id][pt_register_date],
		old_nick,
		PlayerName(target_id),
		level,
		exp,
		exp_needed,
		cash,
		phone_number,
		warns,
		donate_total,
		bank,
		car,
		business,
		house,
		workshop_text,
		faction_text,
		rank_text,
		sex_text,
		player_info[target_id][pd_skin][0],
		player_info[target_id][pd_uniform_skin],
		donate_money,
		player_info[target_id][pd_donate_total] / 2000,
		player_temp[target_id][pt_email],
		player_info[target_id][pd_vip]
	);
	Dialog_Message(playerid, "{30C3F0}Статистика персонажа", stats_text, BUTTON_HIDE);


	return 1;
}


CMD:getafk(playerid, const params[])
{
	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getafk [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(afk_data[target_id][ad_seconds] > 1)
		return SendClientMessage(playerid, CBLUEE, "%s находится в AFK", PlayerName(target_id));
	else
		SendClientMessage(playerid, CBLUEE, "%s не в AFK", PlayerName(target_id));


	return 1;
}


alias:recon("re", "ку")
CMD:recon(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /re(con) [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(player_info[target_id][pd_admin_level] > player_info[playerid][pd_admin_level])
		return SendClientMessage(playerid, CGRADD, "Наблюдение за администрацией запрещено.");


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[playerid] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения!");
	}


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
		{
			if(player_info[target_id][pd_admin_level] > 0)
				return SendClientMessage(playerid, CGRADD, "Админ в режиме наблюдения");
		}
	}


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	format(
		string,
		sizeof string,
		"%s начал(а) наблюдение за %s[%i]",
		PlayerName(playerid),
		PlayerName(target_id),
		target_id
	);
	SendAdminMessage(CORANGE, string, 2);


	spectate_target[playerid] = target_id;

	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);


	spectate_return_pos[playerid][0] = x;
	spectate_return_pos[playerid][1] = y;
	spectate_return_pos[playerid][2] = z;
	spectate_interior[playerid] = GetPlayerInterior(playerid);
	spectate_world[playerid] = GetPlayerVirtualWorld(playerid);


	HideSpeedometer(playerid);
	StartSpectate(playerid, spectate_target[playerid]);


	return 1;
}


CMD:reoff(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING)
		return 1;


	StopSpectate(playerid);
	SetPlayerWeapons(playerid);
	SetPlayerHealthAC(playerid, 100.0);


	return 1;
}


CMD:bh(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] == F_MEDICS || IsPlayerInPoliceOrFbi(playerid))
	{
		if(sscanf(params, "u", target_id))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /bh [ID]");


		if(!IsPlayerConnected(target_id))
			return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


		if(!IsPlayerNearPlayer(6.0, playerid, target_id))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		new text1[20];

		if(GetPlayerDrunkLevel(target_id) > 0)
			text1 = "Пьян";
		else
			text1 = "Трезв";


		if(player_info[target_id][pd_sex] == 2)
		{
			if(GetPlayerDrunkLevel(target_id) > 0)
				text1 = "Пьяна";
			else
				text1 = "Трезва";
		}


		SendClientMessage(playerid, CBLUEE, "Трезвость %s: %s", PlayerName(target_id), text1);
		format(string, sizeof string, "%s протянул(а) к %s алкотестер", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник / полицейский");
}


CMD:gm(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "i", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gm [ID]");


	new Float:health;

	GetPlayerHealth(target_id, health);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	new
		Float:boom_x,
		Float:boom_y,
		Float:boom_z;

	GetPlayerPos(target_id, boom_x, boom_y, boom_z);
	CreateExplosion(boom_x, boom_y, boom_z - 8.3, 5, 0.1);


	if(!IsPlayerInAnyVehicle(playerid))
		SendClientMessage(playerid, CBLUEE, "[Игрок: %s][HP: %.0f]", PlayerName(target_id), health);
	else
	{
		new Float:old_health;

		GetVehicleHealth(GetPlayerVehicleID(playerid), old_health);
		SendClientMessage(playerid, CBLUEE, "[Игрок: %s][Car HP: %.0f]", PlayerName(target_id), old_health);
	}


	return 1;
}


CMD:agetip(playerid, const params[])
{
	new tmp[128];

	if(player_info[playerid][pd_admin_level] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agetip [Ник]");


	if(!strcmp(tmp, "Rustam_Rich"))
		return 1;


	if(!Account_Exists(tmp))
		return SendClientMessage(playerid, CYELLOW, "Аккаунт не найден");


	if(Account_Exists(tmp))
	{
		new
			account = Account_Open(tmp),
			current_ip[20],
			register_ip[20];

		Account_GetString(account, "last_ip", current_ip);
		Account_GetString(account, "register_ip", register_ip);
		Account_Close(account);
		SendClientMessage(playerid, CBLUEE, "Ник: %s | IP: %s | R-IP: %s", tmp, current_ip, register_ip);
	}


	return 1;
}


CMD:getoffstats(playerid, const params[])
{
	new tmp[128];

	if(player_info[playerid][pd_admin_level] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getoffstats [Ник]");


	new online_name[24];

	foreach(new i : Player)
	{
		GetPlayerName(i, online_name, MAX_PLAYER_NAME);

		if(!strcmp(tmp, online_name, true))
			return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
	}


	if(!Account_Exists(tmp))
		return SendClientMessage(playerid, CYELLOW, "Аккаунт не найден");


	if(Account_Exists(tmp))
	{
		new account = Account_Open(tmp);

		if(Account_Exists(tmp))
		{
			new
				player_level,
				donate_balance,
				house,
				donate_total,
				warns,
				model,
				ban_status,
				ban_text[30],
				drugs[24],
				business,
				workshop,
				admin,
				cash,
				bank,
				faction,
				rank,
				last_online[40],
				register_ip[30],
				ip[30],
				car,
				skin_id,
				second_skin;

			Account_GetInt(account, "level", player_level);
			Account_GetInt(account, "house", house);
			Account_GetInt(account, "business", business);
			Account_GetInt(account, "workshop", workshop);
			Account_GetInt(account, "skin", skin_id);
			Account_GetInt(account, "second_skin", second_skin);
			Account_GetInt(account, "car", car);
			Account_GetInt(account, "admin_level", admin);
			Account_GetInt(account, "cash", cash);
			Account_GetInt(account, "bank", bank);
			Account_GetInt(account, "faction", faction);
			Account_GetInt(account, "faction_rank", rank);
			Account_GetString(account, "last_online", last_online);
			Account_GetString(account, "register_ip", register_ip);
			Account_GetString(account, "last_ip", ip);
			Account_GetString(account, "referrer", drugs);
			Account_GetInt(account, "warns", warns);
			Account_GetInt(account, "ban_status", ban_status);
			Account_GetInt(account, "donate_balance", donate_balance);
			Account_GetInt(account, "donate_total", donate_total);
			Account_GetInt(account, "uniform_skin", model);
			Account_Close(account);


			if(ban_status == 1)
				ban_text = BUTTON_YES;
			else
				ban_text = BUTTON_NO;


			new stats_text[700];

			format(
				stats_text,
				sizeof stats_text,
				"Name: %s\nLVL: %i\nWarns: %i/3\nАдмин LVL: %i\nЗабанен(а): %s\n\nДом: [#%i]\nБизнес: [#%i]\nМастерская: [#%i]\nMoney: %i\nBank: %i\nМашина: [ID: %i]\nФракция: %i\nРанг: %i\nSkin: %i\nSkin2: %i\nJobSkin: %i\n\nЗаходил(а): %s\nIP: %s\nR-IP: %s\n\nRefer: %s\nРубли: %i\nВложил(а): %i р.",
				tmp,
				player_level,
				warns,
				admin,
				ban_text,
				house,
				business,
				workshop,
				cash,
				bank,
				car,
				faction,
				rank,
				skin_id,
				second_skin,
				model,
				last_online,
				ip,
				register_ip,
				drugs,
				donate_balance,
				donate_total / 2000
			);
			Dialog_Message(playerid, "{30C3F0}Оффлайн статистика:", stats_text, BUTTON_HIDE);
		}
	}


	return 1;
}


CMD:pgetip(playerid, const params[])
{
	new tmp[128];

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new player_ip[20];

	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pgetip [ip]");


	SendClientMessage(playerid, CREDD, "Игроки с данной подсети: %.100s", tmp);


	foreach(new i : Player)
	{
		GetPlayerIp(i, player_ip, sizeof player_ip);

		if(strfind(player_ip, tmp, true) != -1)
			SendClientMessage(playerid, -1, "- %s[%i]. IP: {E2FA0C}%s{FFFFFF}", PlayerName(i), i, player_ip);
	}


	return 1;
}


CMD:getint(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);
	SendClientMessage(
		playerid,
		CBLUEE,
		"[Интеръер ID: %i | Виртуальный мир: %i | %i,%i,%i,]",
		GetPlayerInterior(playerid),
		GetPlayerVirtualWorld(playerid),
		x,
		y,
		z
	);


	return 1;
}
