#if defined _srl_admin_bans_included
	#endinput
#endif
#define _srl_admin_bans_included

#include <YSI_Coding\y_hooks>

static bool:admin_chat_watch[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	admin_chat_watch[playerid] = false;

	return 1;
}



stock CheckPlayerBan(playerid)
{
	new
		banned_name[MAX_PLAYER_NAME],
		string[255];

	GetPlayerName(playerid, banned_name, MAX_PLAYER_NAME);

	new
		ban_time,
		unban_time,
		banned_by[MAX_PLAYER_NAME],
		reason[128];

	if(Account_Exists(banned_name))
	{
		new account = Account_Open(banned_name);

		if(Account_Exists(banned_name))
		{
			Account_GetInt(account, "ban_time", ban_time);
			Account_GetInt(account, "unban_time", unban_time);
			Account_GetString(account, "banned_by", banned_by);
			Account_GetString(account, "ban_reason", reason);
			Account_Close(account);
		}


		if(gettime() >= unban_time)
		{
			new target_account = Account_Open(PlayerName(playerid));

			if(target_account >= 0)
			{
				Account_SetInt(target_account, "ban_time", 0);
				Account_SetInt(target_account, "unban_time", 0);
				Account_SetInt(target_account, "banned_by", 0);
				Account_SetInt(target_account, "ban_reason", 0);
				Account_Close(target_account);
			}

			return 1;
		}
		else
		{
			SendClientMessage(playerid, CWANTED, "Внимание! Ваш аккаунт разблокируется по истечению срока");
			format(
				string,
				sizeof string,
				"{FF6347}Аккаунт: %s\nДата блокировки: %s\nАдминистратор: %s\nПричина: %s\n\nДата разблокировки: %s",
				PlayerName(playerid),
				date("%id/%mm/%yyyy в %hh:%ii:%ss", ban_time),
				banned_by,
				reason,
				date("%id/%mm/%yyyy в %hh:%ii:%ss", unban_time)
			);
			Dialog_Message(playerid, "{30C3F0}Аккаунт заблокирован:", string, BUTTON_HIDE);

			return KickPlayerDelayed(playerid);
		}
	}

	return 1;
}


stock AddBan(player, const target_id[], days = 0, const reason[])
{
	new
		ban_duration = 86400 * days,
		name[30];

	GetPlayerName(player, name, sizeof name);

	new account = Account_Open(name);

	if(Account_Exists(name))
	{
		Account_SetInt(account, "ban_time", gettime());
		Account_SetInt(account, "unban_time", gettime() + ban_duration);


		if(admin_chat_watch[player])
			Account_SetString(account, "banned_by", "Неизвестен");
		else
			Account_SetString(account, "banned_by", target_id);


		Account_SetInt(account, "ban_status", 1);
		Account_SetString(account, "ban_reason", reason);
		Account_Close(account);
	}


	CheckPlayerBan(player);
	SavePlayer(player);
	KickPlayerDelayed(player);


	return 1;
}


stock IsIpArgument(const text[])
{
	new len = strlen(text);

	if(len < 1 || len > 15)
		return 0;


	for(new i = 0; i < len; i++)
	{
		if((text[i] >= '0' && text[i] <= '9'))
			continue;


		if(text[i] == '.')
			continue;


		if(text[i] == '*')
			continue;


		return 0;
	}


	return 1;
}



DialogResponse:AdminJail(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::apanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:AdminJail,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Посадить в присон:",
			"Введите ник игрока в строчку ниже:",
			"Посадить",
			BUTTON_CANCEL
		);
	}


	new online_name[MAX_PLAYER_NAME];

	foreach(new i : Player)
	{
		GetPlayerName(i, online_name, MAX_PLAYER_NAME);

		if(!strcmp(inputtext, online_name, true))
			return SendClientMessage(playerid, CGRADD, "Данный игрок в сети, используйте /prison");
	}


	if(!Account_Exists(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:AdminJail,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"Данный аккаунт не существует:",
			"Посадить",
			BUTTON_CANCEL
		);
	}


	SendClientMessage(playerid, CYELLOW, "%.100s посажен в присон", inputtext);

	new account = Account_Open(inputtext);

	Account_SetInt(account, "jailed", 4);
	Account_SetInt(account, "jail_time", 3600);
	Account_Close(account);


	return 1;
}


DialogCreate:AdminKickInput(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminKickInput,
		DIALOG_STYLE_INPUT,
		"Кик",
		"Введите причину кика в строчку ниже:",
		"Кик",
		"Отмена"
	);
}

DialogResponse:AdminKickInput(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new chat_command[150];

	format(chat_command, sizeof chat_command, "/kick %i %s", spectate_target[playerid], inputtext);
	PC_EmulateCommand(playerid, chat_command);


	return 1;
}


DialogCreate:AdminWarnInput(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminWarnInput,
		DIALOG_STYLE_INPUT,
		"Варн",
		"Введите причину в строчку ниже",
		"Варн",
		"Отмена"
	);
}

DialogResponse:AdminWarnInput(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new chat_command[150];

	format(chat_command, sizeof chat_command, "/warn %i %s", spectate_target[playerid], inputtext);
	PC_EmulateCommand(playerid, chat_command);


	return 1;
}



CMD:GetBan_Player(playerid, const params[])
{
	new
		tmp[128],
		string[330];

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /GetBan_Player [Ник]");


	if(!Account_Exists(tmp))
		return SendClientMessage(playerid, CYELLOW2, "Игрок не найден.");


	new account = Account_Open(tmp);

	if(Account_Exists(tmp))
	{
		new warn_time;

		Account_GetInt(account, "ban_time", warn_time);

		if(warn_time >= 1)
		{
			new
				ban_time,
				unban_time,
				banned_by[MAX_PLAYER_NAME],
				reason[128];

			SendClientMessage(playerid, CREDD, "Данный игрок заблокирован");
			Account_GetInt(account, "ban_time", ban_time);
			Account_GetInt(account, "unban_time", unban_time);
			Account_GetString(account, "banned_by", banned_by);
			Account_GetString(account, "ban_reason", reason);
			Account_Close(account);
			format(
				string,
				sizeof string,
				"\
				{FF6347}Этот аккаунт заблокирован: %s\n\
				Дата разбана: %s\n\
				Администратор: %s\n\
				Причина: %s\n\n\
				",
				date("%id/%mm/%yyyy Время: %hh:%ii:%ss", ban_time),
				date("%id/%mm/%yyyy Время: %hh:%ii:%ss", unban_time),
				banned_by,
				reason
			);
			Dialog_Message(playerid, "{FFFFFF}Внимание!", string, BUTTON_HIDE);

			return 1;
		}
		else
			return SendClientMessage(playerid, CGREEN, "Данный игрок не заблокирован.");
	}


	return 1;
}


CMD:cmd(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cmd [ID] [команда]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(isnull(result))
		return SendClientMessage(playerid, CGRADD, "Введите: /cmd [ID] [команда]");


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(player_info[target_id][pd_admin_level] >= 7)
		return SendClientMessage(playerid, CGRADD, "Установлен запрет");


	PC_EmulateCommand(target_id, result);


	return 1;
}


CMD:prison(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /prison [ID] [минуты]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SendClientMessage(target_id, CORANGE, "Вы были посажены в тюрьму администратором на %i мин.", amount);
	SendClientMessage(playerid, CORANGE, "%.100s посажен в присон, на %i мин.", PlayerName(target_id), amount);


	player_info[target_id][pd_jailed] = 4;
	player_info[target_id][pd_jail_time] = amount * 60;


	SetPlayerInterior(target_id, 0);
	SetPlayerVirtualWorld(target_id, 1);
	SetPlayerPosAC(target_id, 5508.3706, 1244.7594, 23.1886);
	ResetPlayerWeaponsAC(target_id);


	return 1;
}


CMD:slap(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /slap [ID]");


	new Float:current_health;

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	GetPlayerHealth(target_id, current_health);
	SetPlayerHealthAC(target_id, current_health - 5);

	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(target_id, pos_x, pos_y, pos_z);
	SetPlayerPosAC(target_id, pos_x, pos_y, pos_z + 5);
	PlayerPlaySound(target_id, 1130, pos_x, pos_y, pos_z + 5);
	format(string, sizeof string, "- %s пнул(а) %s", PlayerName(playerid), PlayerName(target_id));
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}


CMD:mute(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mute [ID] [минуты]");


	new mute_time;

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!player_info[target_id][pd_muted])
	{
		if(sscanf(params, "{u}i", mute_time))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mute [ID] [минуты]");


		if(GetPlayerState(target_id) != PLAYER_STATE_ONFOOT)
		{
			if(GetPlayerState(target_id) != PLAYER_STATE_DRIVER)
			{
				if(GetPlayerState(target_id) != PLAYER_STATE_PASSENGER)
					return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			}
		}


		player_info[target_id][pd_muted] = true;
		player_info[target_id][pd_mute_time] = mute_time * 60;


		SendClientMessageToAll(
			CORANGE,
			"%s получил(a) бан чата от администратора %s на %i мин.",
			PlayerName(target_id),
			PlayerName(playerid),
			mute_time
		);
		SendClientMessage(
			target_id,
			-1,
			"Вы получили бан чата на %i мин. Бан чата снимется автоматически по истечению времени.",
			mute_time
		);
	}
	else
	{
		SendClientMessageToAll(
			CORANGE,
			"Администратор %s снял бан чата у %s. ",
			PlayerName(playerid),
			PlayerName(target_id)
		);


		player_info[target_id][pd_muted] = false;
		player_info[target_id][pd_mute_time] = 0;
	}


	return 1;
}


CMD:kick(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /kick [ID] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_admin_level] > player_info[playerid][pd_admin_level])
		return SendClientMessage(playerid, CGRADD, "Администратор не может быть кикнут.");


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /kick [ID] [Причина]");


	SendClientMessageToAll(
		CORANGE,
		"Администратор %s кикнул %s. Причина: %s.",
		PlayerName(playerid),
		PlayerName(target_id),
		(result)
	);
	ResetPlayerWeaponsAC(target_id);
	KickPlayerDelayed(target_id);


	return 1;
}


CMD:skick(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /skick [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_admin_level] > player_info[playerid][pd_admin_level])
		return SendClientMessage(playerid, CGRADD, "Нельзя кикнуть администратора");


	SendClientMessage(playerid, CORANGE, "Вы кикнули %s[%i]", PlayerName(target_id), target_id);
	ResetPlayerWeaponsAC(target_id);
	KickPlayerDelayed(target_id);


	return 1;
}


alias:deleteaccount("del")
CMD:deleteaccount(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		account_name[30],
		log_text[70];

	if(sscanf(params, "s[30]", account_name))
		return SendClientMessage(playerid, -1, "Используйте: /deleteaccount [ник]");


	if(!Account_Exists(account_name))
		return SendClientMessage(playerid, CYELLOW, "Аккаунт не найден");


	new online_name[MAX_PLAYER_NAME];

	foreach(new i : Player)
	{
		GetPlayerName(i, online_name, MAX_PLAYER_NAME);

		if(!strcmp(account_name, online_name, true))
			KickPlayerDelayed(i);
	}


	new email[50];

	if(Account_Exists(account_name))
	{
		new account = Account_Open(account_name);

		Account_GetString(account, "email", email);

		if(Mail_Exists(email))
			Mail_Delete(email);


		Account_Close(account);
	}


	Account_Delete(account_name);
	format(log_text, sizeof log_text, "Аккаунт %s удалён, удалил %s", account_name, PlayerName(playerid));
	WriteLog("DelAck", log_text);
	SendClientMessage(playerid, CYELLOW, "Вы удалили игровой аккаунт:{FFFFFF} %s", account_name);


	return 1;
}


CMD:offban(playerid, const params[])
{
	new
		tmp[128],
		string[400];

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new reason[128];

	if(sscanf(params, "s[128]S()[128]", tmp, reason))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /offban [Ник] [Причина]");


	if(isnull(reason))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /offban [Ник] [Причина]");


	new online_name[MAX_PLAYER_NAME];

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
		new
			ban_duration = 86400 * 7,
			account = Account_Open(tmp);

		Account_SetInt(account, "ban_time", gettime());
		Account_SetInt(account, "unban_time", gettime() + ban_duration);
		Account_SetString(account, "banned_by", PlayerName(playerid));
		Account_SetString(account, "ban_reason", reason);
		Account_SetInt(account, "ban_status", 1);
		Account_Close(account);
		format(
			string,
			sizeof string,
			"[OFFBAN]: Администратор %s: заблокировал %s на 7 дней. Причина: %s ",
			PlayerName(playerid),
			tmp,
			reason
		);
		WriteLog("Offban", string);
		SendAdminMessage(CORANGE, string, 1);
	}


	return 1;
}


CMD:warn(playerid, const params[])
{
	new
		string[160],
		target_id,
		year,
		month,
		day;

	getdate(year, month, day);


	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /warn [ID] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /warn [ID] [Причина]");


	new player_ip[30];

	GetPlayerIp(target_id, player_ip, sizeof player_ip);


	player_info[target_id][pd_warns] += 1;

	if(player_info[target_id][pd_warns] >= 3)
	{
		SendClientMessageToAll(
			CORANGE,
			"Администратор %s заблокировал %s [3/3 Warns]. Причина: %.26s. Дата: [%i/%i/%i]",
			PlayerName(playerid),
			PlayerName(target_id),
			(result),
			day,
			month,
			year
		);
		format(string, sizeof string, "- Уровень: %i | IP: %s", player_info[target_id][pd_level], player_ip);
		SendAdminMessage(CORANGE, string, 1);


		player_info[target_id][pd_faction] = F_NONE;
		player_info[target_id][pd_leader] = 0;


		UpdateFactionMember(target_id);


		player_info[target_id][pd_job] = JOB_NONE;


		AddBan(target_id, PlayerName(playerid), 3, "3 Warns");


		return 1;
	}


	SendClientMessageToAll(
		CORANGE,
		"Администратор %s выдал Warn %s [%i из 3]. Причина: %.30s. Дата: [%i/%i/%i]",
		PlayerName(playerid),
		PlayerName(target_id),
		player_info[target_id][pd_warns],
		(result),
		day,
		month,
		year
	);
	SendClientMessage(target_id, -1, "Для снятия предупреждения подайте заявку в личном меню. (/menu - Мой аккаунт)");


	player_info[target_id][pd_faction] = F_NONE;
	player_info[target_id][pd_leader] = 0;


	UpdateFactionMember(target_id);


	player_info[target_id][pd_job] = JOB_NONE;


	ResetPlayerWeaponsAC(target_id);
	KickPlayerDelayed(target_id);


	return 1;
}


CMD:unwarn(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /unwarn [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_warns] <= 0)
		return SendClientMessage(playerid, CGRADD, "У данного игрока нет предупреждений");


	player_info[target_id][pd_warns]--;
	player_info[target_id][pd_warn_expire_time] = 0;
	player_info[target_id][pd_warn_expires] = false;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы сняли предупреждение с %s. Осталось: %i/3",
		PlayerName(target_id),
		player_info[target_id][pd_warns]
	);
	SendClientMessage(
		target_id,
		CBLUEE,
		"Администратор %s снял с вас предупреждение. Осталось: %i из 3",
		PlayerName(playerid),
		player_info[target_id][pd_warns]
	);


	return 1;
}


CMD:sban(playerid, const params[])
{
	new
		string[256],
		target_id;

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		days,
		result[64];

	if(sscanf(params, "iiS()[64]", target_id, days, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sban [ID] [дни] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_admin_level] > player_info[playerid][pd_admin_level])
		return SendClientMessage(playerid, CGRADD, "Нельзя забанить администратора");


	if(days > 20)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 20");


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sban [ID] [дни] [Причина]");


	new ip[15];

	GetPlayerIp(target_id, ip, 15);


	admin_chat_watch[target_id] = true;


	format(
		string,
		sizeof string,
		"[S]: Администратор: %s заблокировал %s. Причина: %s",
		PlayerName(playerid),
		PlayerName(target_id),
		(result)
	);
	SendAdminMessage(CORANGE, string, 1);
	WriteLog("sBan", string);
	format(
		string,
		sizeof string,
		"- Ник: [%s] | R-IP: [%s] | L-IP: [%s] | IP: [%s]",
		PlayerName(target_id),
		player_temp[target_id][pt_register_ip],
		player_temp[target_id][pt_last_ip],
		ip
	);
	SendAdminMessage(CORANGE, string, 1);
	AddBan(target_id, PlayerName(playerid), days, result);


	return 1;
}


CMD:ban(playerid, const params[])
{
	new
		string[160],
		target_id,
		year,
		month,
		day;

	getdate(year, month, day);


	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new days;

	if(sscanf(params, "ii", target_id, days))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ban [ID] [Кол-во дней] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_admin_level] > player_info[playerid][pd_admin_level])
		return SendClientMessage(playerid, CGRADD, "Нельзя забанить администратора");


	if(days > 20)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 20");


	if(target_id != INVALID_PLAYER_ID)
	{
		new result[64];

		sscanf(params, "{ii}S()[64]", result);

		if(isnull(result))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ban [ID] [Кол-во дней] [Причина]");


		SendClientMessageToAll(
			CORANGE,
			"Администратор %s заблокировал %s. Причина: %.38s. Дата: [%i/%i/%i]",
			PlayerName(playerid),
			PlayerName(target_id),
			(result),
			day,
			month,
			year
		);

		new ip[15];

		GetPlayerIp(target_id, ip, 15);
		format(
			string,
			sizeof string,
			"- Ник: [%s] | R-IP: [%s] | L-IP: [%s] | IP: [%s]",
			PlayerName(target_id),
			player_temp[target_id][pt_register_ip],
			player_temp[target_id][pt_last_ip],
			ip
		);
		SendAdminMessage(CORANGE, string, 1);
		AddBan(target_id, PlayerName(playerid), days, result);
	}


	return 1;
}


CMD:unban(playerid, const params[])
{
	new
		tmp[128],
		string[256];

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, -1, "Используйте: /unban [Ник]");


	if(Account_Exists(tmp))
	{
		new target_account = Account_Open(tmp);

		Account_SetInt(target_account, "ban_time", 0);
		Account_SetInt(target_account, "unban_time", 0);
		Account_SetInt(target_account, "banned_by", 0);
		Account_SetInt(target_account, "ban_reason", 0);
		Account_SetInt(target_account, "ban_status", 0);
		Account_Close(target_account);
		format(string, sizeof string, "[UNBAN]: Администратор %s разблокировал аккаунт %s", PlayerName(playerid), tmp);
		SendAdminMessage(CORANGE, string, 1);
		WriteLog("Unban", string);

		return 1;
	}
	else
		return SendClientMessage(playerid, CYELLOW, "Аккаунт не найден.");
}


CMD:freeze(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /freeze [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	TogglePlayerControllable(target_id, false);
	format(string, sizeof string, "%s был заморожен админом %s", PlayerName(target_id), PlayerName(playerid));
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}


CMD:unfreeze(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /unfreeze [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	TogglePlayerControllable(target_id, true);
	format(string, sizeof string, "%s был разморожен админом %s ", PlayerName(target_id), PlayerName(playerid));
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}


CMD:unbanip(playerid, const params[])
{
	new
		tmp[128],
		string[256];

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /unbanip [IP адрес]");


	if(!IsIpArgument(tmp))
		return SendClientMessage(playerid, CGRADD, "Неверный IP-адрес.");


	format(string, sizeof string, "unbanip %s", tmp);
	SendRconCommand(string);
	SendRconCommand("reloadbans");
	format(string, sizeof string, "%s разблокировал IP: %s", PlayerName(playerid), tmp);
	WriteLog("UnBanip", string);
	SendAdminMessage(CGREEN, string, 1);


	return 1;
}


CMD:banip(playerid, const params[])
{
	new
		tmp[128],
		string[256];

	if(player_info[playerid][pd_admin_level] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /banip [IP адрес]");


	if(!IsIpArgument(tmp))
		return SendClientMessage(playerid, CGRADD, "Неверный IP-адрес.");


	format(string, sizeof string, "banip %s", tmp);
	SendRconCommand(string);
	SendRconCommand("reloadbans");
	format(string, sizeof string, "%s заблокировал IP: %s", PlayerName(playerid), tmp);
	WriteLog("Banip", string);
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}
