#if defined _srl_admin_access_included
	#endinput
#endif
#define _srl_admin_access_included

#include <YSI_Coding\y_hooks>

forward OnAdminKeyHashed(playerid, session_id, hash_id);
forward OnAdminKeyCheck(playerid, session_id, bool:success);



hook OnPlayerDisconnect(playerid, reason)
{
	new string[128];

	if(is_logged_in[playerid])
	{
		if(player_info[playerid][pd_admin_level] > 0)
		{
			switch(reason)
			{
				case 0:
					format(string, sizeof string, "<Alogin> %s[%i] вышел. Крэш", PlayerName(playerid), playerid);

				case 1:
					format(string, sizeof string, "<Alogin> %s[%i] вышел. Выход", PlayerName(playerid), playerid);

				case 2:
					format(string, sizeof string, "<Alogin> %s[%i] вышел. Кик / Бан", PlayerName(playerid), playerid);
			}


			SendAdminMessage(0xD2D200AA, string, 1);
		}
	}

	return 1;
}


public OnRconCommand(cmd[])
{
	return 1;
}


public OnRconLoginAttempt(ip[], password[], success)
{
	if(!success)
	{
		printf("FAILED RCON LOGIN BY IP %s", ip);

		new
			player_ip[16],
			string[64];

		foreach(new i : Player)
		{
			GetPlayerIp(i, player_ip, sizeof player_ip);

			if(!strcmp(ip, player_ip, true))
			{
				format(string, 64, "[Внимание!]: %s[%i] был(a) кикнут(a) за попытку взлома RCON", PlayerName(i), i);
				SendAdminMessage(CORANGE, string, 1);
				KickPlayerDelayed(i);

				return 1;
			}
		}
	}

	return 1;
}


public OnAdminKeyHashed(playerid, session_id, hash_id)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	new hash[BCRYPT_HASH_LENGTH];

	bcrypt_get_hash(hash);

	new account = Account_Open(PlayerName(playerid));

	if(account == ACC_INVALID)
		return 0;


	Account_SetString(account, "admin_hash", hash);
	Account_Close(account);
	SendClientMessage(playerid, CGREEN, "Админ-пароль сохранён.");


	return GrantAdminAccess(playerid);
}


public OnAdminKeyCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	if(success)
		return GrantAdminAccess(playerid);


	new string[128];

	if(admin_login_attempts[playerid] >= 3)
	{
		Dialog_Message(
			playerid,
			MSG_ERROR,
			"{FF6347}Вы ввели неверный админ-пароль 3 раза!\nНажмите '/q', чтобы выйти",
			BUTTON_HIDE
		);
		KickPlayerDelayed(playerid);

		return 1;
	}


	admin_login_attempts[playerid] += 1;


	format(string, sizeof string, "<Alogin> %s[%i] неудачная попытка авторизации", PlayerName(playerid), playerid);
	SendAdminMessage(0xD2D200AA, string, 6);
	SendClientMessage(playerid, CYELLOW, "Пароль неверный, попробуйте ещё раз");


	return ShowAdminLogin(playerid);
}



stock AdminKeyExists(playerid)
{
	new
		admin_hash[BCRYPT_HASH_LENGTH],
		account = Account_Open(PlayerName(playerid));

	if(account == ACC_INVALID)
		return 0;


	Account_GetString(account, "admin_hash", admin_hash);
	Account_Close(account);


	return admin_hash[0] != '\0';
}


stock ShowAdminLogin(playerid)
{
	if(!AdminKeyExists(playerid))
		return Dialog_Show(playerid, Dialog:AdminSetPassword);

	return Dialog_Show(playerid, Dialog:AdminLogin);
}


stock GrantAdminAccess(playerid)
{
	new string[128];

	admin_login_attempts[playerid] = 0;
	admin_access[playerid] = true;


	SetPlayerACEnabled(playerid, false);
	format(string, sizeof string, "<Alogin> %s[%i] авторизовался", PlayerName(playerid), playerid);
	SendAdminMessage(0xD2D200AA, string, 1);
	callcmd::admins(playerid, "");


	return 1;
}


stock SendAdminMessage(color, const string[], level)
{
	foreach(new i : Admin)
	{
		if(player_info[i][pd_admin_level] >= level)
			SendClientMessage(i, color, string);
	}

	return 1;
}



DialogCreate:AdminLogin(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminLogin,
		DIALOG_STYLE_PASSWORD,
		"Админ-панель:",
		"Введите ваш личный админ-пароль.",
		"Войти",
		"Отмена"
	);
}

DialogResponse:AdminLogin(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_admin_level] <= 0)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(isnull(inputtext))
		return callcmd::alogin(playerid, "");


	Account_VerifyHash(playerid, PlayerName(playerid), "admin_hash", inputtext, "OnAdminKeyCheck");


	return 1;
}


DialogCreate:AdminSetPassword(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminSetPassword,
		DIALOG_STYLE_PASSWORD,
		"Админ-пароль:",
		"У вас ещё нет админ-пароля.\nПридумайте его (6-32 символа) и запомните: он нужен при каждом входе в админ-панель.",
		"Сохранить",
		"Отмена"
	);
}

DialogResponse:AdminSetPassword(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_admin_level] <= 0)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(strlen(inputtext) < 6 || strlen(inputtext) > 32)
	{
		SendClientMessage(playerid, CGRADD, "Пароль должен быть от 6 до 32 символов.");

		return ShowAdminLogin(playerid);
	}


	bcrypt_hash(playerid, "OnAdminKeyHashed", inputtext, BCRYPT_COST, "i", player_session_id[playerid]);


	return 1;
}


DialogCreate:AdminCommands(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminCommands,
		DIALOG_STYLE_LIST,
		"{30C3F0}Команды администратора",
		"Уровень: 1\nУровень: 2\nУровень: 3\nУровень: 4\nУровень: 5\nУровень: 6\nУровень: 7",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:AdminCommands(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::apanel(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_admin_level] < 1)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 1 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /a - админ чат");
			SendClientMessage(playerid, CBLUEE, "<> /alogin - войти в админ панель");
			SendClientMessage(playerid, CBLUEE, "<> /apanel - меню админ панели");
			SendClientMessage(playerid, CBLUEE, "<> /pm - ответ на репорт");
			SendClientMessage(playerid, CBLUEE, "<> /hp - восстановиться");
			SendClientMessage(playerid, CBLUEE, "<> /fstyle - сменить стиль боя");
			SendClientMessage(playerid, CBLUEE, "<> /mute - бан чата");
			SendClientMessage(playerid, CBLUEE, "<> /jail - посадить в тюрьму");


			return 1;
		}

		case 1:
		{
			if(player_info[playerid][pd_admin_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 2 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /gm /goto");
			SendClientMessage(playerid, CBLUEE, "<> /prison - посадить в присон");
			SendClientMessage(playerid, CBLUEE, "<> /slap - пнуть игрока");
			SendClientMessage(playerid, CBLUEE, "<> /freeze - заморозить игрока");
			SendClientMessage(playerid, CBLUEE, "<> /unfreeze - разморозить игрока");
			SendClientMessage(playerid, CBLUEE, "<> /warn - выдать предупреждение");
			SendClientMessage(playerid, CBLUEE, "<> /pgetip - проверить подсеть");
			SendClientMessage(playerid, CBLUEE, "<> /getip - IP игрока");
			SendClientMessage(playerid, CBLUEE, "<> /skin - изменить свой скин (Меняется с первой полки)");
			SendClientMessage(playerid, CBLUEE, "<> /getstats - посмотреть статистику");
			SendClientMessage(playerid, CBLUEE, "<> /(re)con - наблюдать за игроком");
			SendClientMessage(playerid, CBLUEE, "<> /agiverep - сделать выговор лидеру");


			return 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_admin_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 3 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /gethere - тп к себе /tp - телепорт лист");
			SendClientMessage(playerid, CBLUEE, "<> /mark - установить точку телепорта /gotomark - тп к точке");
			SendClientMessage(playerid, CBLUEE, "<> /ban - заблокировать игрока");
			SendClientMessage(playerid, CBLUEE, "<> /forceskin - отправить игрока на смену скина");
			SendClientMessage(playerid, CBLUEE, "<> /setname - подтвердить смену никнейма");
			SendClientMessage(playerid, CBLUEE, "<> /kick - кикнуть игрока");
			SendClientMessage(playerid, CBLUEE, "<> /weapons - проверка слотов оружия");
			SendClientMessage(playerid, CBLUEE, "<> /ram - войти в дом / бизнес");
			SendClientMessage(playerid, CBLUEE, "<> /(sp)awn - тп на точку спавна");


			return 1;
		}

		case 3:
		{
			if(player_info[playerid][pd_admin_level] < 4)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 4 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /uval - уволить игрока");
			SendClientMessage(playerid, CBLUEE, "<> /noooc - включить / выключить OCC чат");
			SendClientMessage(playerid, CBLUEE, "<> /pgetip - проверить подсеть");
			SendClientMessage(playerid, CBLUEE, "<> /spveh - спавн машину");
			SendClientMessage(playerid, CBLUEE, "<> /agetip - проверить IP игрока не в сети");
			SendClientMessage(playerid, CBLUEE, "<> /getoffstats - проверка статистики оффлайн игрока");
			SendClientMessage(playerid, CBLUEE, "<> /banip - забанить IP игрока");


			return 1;
		}

		case 4:
		{
			if(player_info[playerid][pd_admin_level] < 5)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 5 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /veh - создать транспорт");
			SendClientMessage(playerid, CBLUEE, "<> /makeleader - назначить лидером");
			SendClientMessage(playerid, CBLUEE, "<> /unban - разблокировать игрока");
			SendClientMessage(playerid, CBLUEE, "<> /GetBan_Player - проверить блокировку игрока");
			SendClientMessage(playerid, CBLUEE, "<> /sethp - установить уровень HP игроку");
			SendClientMessage(playerid, CBLUEE, "<> /givegun - выдать оружие");
			SendClientMessage(playerid, CBLUEE, "<> /unbanip - разблокировать IP");
			SendClientMessage(playerid, CBLUEE, "<> /offban - заблокировать OFFLINE игрока");
			SendClientMessage(playerid, CBLUEE, "<> /(am)embers - посмотреть список игроков");
			SendClientMessage(playerid, CBLUEE, "<> /setmodel - выдать скин (без сохранения)");


			return 1;
		}

		case 5:
		{
			if(player_info[playerid][pd_admin_level] < 6)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 6 уровня администрирования:");
			SendClientMessage(playerid, CBLUEE, "<> /setmats - установить материалы организации");
			SendClientMessage(playerid, CBLUEE, "<> /sban - 'тихий' бан");
			SendClientMessage(playerid, CBLUEE, "<> /skick - 'тихий' кик игрока");
			SendClientMessage(playerid, CBLUEE, "<> /house - телепорт к дому");
			SendClientMessage(playerid, CBLUEE, "<> /fixveh - отремонтировать транспорт в радиусе");
			SendClientMessage(playerid, CBLUEE, "<> /unwarn - снять предупреждение с игрока");


			return 1;
		}

		case 6:
		{
			if(player_info[playerid][pd_admin_level] < 7)
				return SendClientMessage(playerid, CGRADD, "Вы не можете просматривать данный список");


			SendClientMessage(playerid, -1, "Команды 7 уровня администрирования:");
			SendClientMessage(playerid, CLIGHTGREEN, "<HOUSES> /sethome /sethomecar /asellhouse ");
			SendClientMessage(playerid, CLIGHTGREEN, "<BIZNES> /setbiz /setbizbar /biz /sbiz /setsbiz");
			SendClientMessage(playerid, CLIGHTGREEN, "<AVTO> /setmesto /aselltune /avtom");
			SendClientMessage(playerid, CLIGHTGREEN, "<ПРОЧЕЕ> /cmd /getint /setmoney");
			SendClientMessage(playerid, CBLUEE, "<> /setskin /alock /setstat /nofuel");
			SendClientMessage(playerid, CBLUEE, "<> /money - выдать деньги");
			SendClientMessage(playerid, CBLUEE, "<> /redit - редактор домов / бизов / мастерских");
			SendClientMessage(playerid, CBLUEE, "<> /giverub - выдать рубли");
			SendClientMessage(playerid, CBLUEE, "<> /setgz - установить банду территории");
			SendClientMessage(playerid, CBLUEE, "<> /editchar - редактор аккаунта");
			SendClientMessage(playerid, CBLUEE, "<> /setskill - уровень скиллов оружия");
			SendClientMessage(playerid, CBLUEE, "<> /soe - редактор объектов");
			SendClientMessage(playerid, CBLUEE, "<> /(del)eteaccount - удалить аккаунт");


			return 1;
		}
	}


	return 1;
}



CMD:alogin(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] == 0)
		return 1;


	if(admin_access[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы уже авторизованы как администратор");


	ShowAdminLogin(playerid);


	return 1;
}


CMD:admins(playerid, const params[])
{
	new text[30];

	if(player_info[playerid][pd_admin_level] >= 1 || player_info[playerid][pd_vip] >= 2)
	{
		SendClientMessage(playerid, CBLUEE, "Администрация в сети:");

		new vip_text[20];

		foreach(new i : Admin)
		{
			switch(player_info[i][pd_admin_level])
			{
				case 1:
					vip_text = "1-ый";

				case 2:
					vip_text = "2-ой";

				case 3:
					vip_text = "3-ий";

				case 4:
					vip_text = "4-ый";

				case 5:
					vip_text = "5-ый";

				case 6:
					vip_text = "6-ой";

				case 7:
					vip_text = "7-ой";
			}


			if(afk_data[i][ad_seconds] > 1)
				text = "{68FA43}[AFK]";
			else
				text = " ";


			SendClientMessage(playerid, -1, "- %s[%i]: %s %s", PlayerName(i), i, vip_text, text);
		}

		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не админ или VIP");
}
