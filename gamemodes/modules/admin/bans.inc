/*
	SRL - admin/bans
	Наказания: бан, кик, варн, мут
*/
#if defined _srl_admin_bans_included
	#endinput
#endif
#define _srl_admin_bans_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_AdminChatWatch[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_AdminChatWatch[playerid] = false;
	return 1;
}

alias:deleteaccount("del")

DialogResponse:AdminJail(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)  return callcmd::apanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:AdminJail, DIALOG_STYLE_INPUT, "{30C3F0}Посадить в присон:", "Введите ник игрока в строчку ниже:", "Посадить", BUTTON_CANCEL);
	new onlineName[MAX_PLAYER_NAME];
	foreach(new i : Player)
	{
		GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
		if(!strcmp(inputtext,onlineName,true)) return SendClientMessage(playerid, CGRADD, "Данный игрок в сети, используйте /prison");
	}
	if(!Account_Exists(inputtext)) return Dialog_Open(playerid, Dialog:AdminJail, DIALOG_STYLE_INPUT, MSG_ERROR, "Данный аккаунт не существует:", "Посадить", BUTTON_CANCEL);
	SendClientMessage(playerid, CYELLOW, "%.100s посажен в присон",inputtext);
	new account = Account_Open(inputtext);
	Account_SetInt(account,"jailed",4);
	Account_SetInt(account,"jail_time",3600);
	Account_Close(account);
	return true;
}

DialogCreate:AdminKickInput(playerid)
{
	return Dialog_Open(playerid, Dialog:AdminKickInput, DIALOG_STYLE_INPUT, "Кик",
		"Введите причину кика в строчку ниже:",
		"Кик", "Отмена");
}

DialogResponse:AdminKickInput(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new chatCommand[150];
	format(chatCommand, sizeof(chatCommand), "/kick %i %s",g_SpectateTarget[playerid],inputtext);
	PC_EmulateCommand(playerid,chatCommand);
	return true;
}

DialogCreate:AdminWarnInput(playerid)
{
	return Dialog_Open(playerid, Dialog:AdminWarnInput, DIALOG_STYLE_INPUT, "Варн",
		"Введите причину в строчку ниже",
		"Варн", "Отмена");
}

DialogResponse:AdminWarnInput(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new chatCommand[150];
	format(chatCommand, sizeof(chatCommand), "/warn %i %s",g_SpectateTarget[playerid],inputtext);
	PC_EmulateCommand(playerid,chatCommand);
	return true;
}

CMD:GetBan_Player(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new string[330];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /GetBan_Player [Ник]");
	if(!Account_Exists(tmp)) return SendClientMessage(playerid, CYELLOW2, "Игрок не найден.");
	new account = Account_Open(tmp);
	if(Account_Exists(tmp))
	{
		new warnTime;
		Account_GetInt(account,"ban_time",warnTime);
		if(warnTime >= 1)
		{
			new banTime, unbanTime, bannedBy[MAX_PLAYER_NAME], reason[128];
			SendClientMessage(playerid, CREDD, "Данный игрок заблокирован");
			Account_GetInt(account, "ban_time", banTime);
			Account_GetInt(account, "unban_time", unbanTime);
			Account_GetString(account, "banned_by", bannedBy);
			Account_GetString(account, "ban_reason", reason);
			Account_Close(account);
			format(string, sizeof(string), "\
				{FF6347}Этот аккаунт заблокирован: %s\n\
				Дата разбана: %s\n\
				Администратор: %s\n\
				Причина: %s\n\n\
				",
				date("%id/%mm/%yyyy Время: %hh:%ii:%ss",banTime),
				date("%id/%mm/%yyyy Время: %hh:%ii:%ss",unbanTime),
				bannedBy,reason);
			Dialog_Message(playerid, "{FFFFFF}Внимание!", string, BUTTON_HIDE);
			return true;
		}
		else return SendClientMessage(playerid, CGREEN, "Данный игрок не заблокирован.");
	}
	return true;
}

CMD:cmd(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return  SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cmd [ID] [команда]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(!strlen(result)) return SendClientMessage(playerid, CGRADD, "Введите: /cmd [ID] [команда]");
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] >= 7) return SendClientMessage(playerid,CGRADD,"Установлен запрет");
	PC_EmulateCommand(targetId,result);
	return true;
}

CMD:prison(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /prison [ID] [минуты]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SendClientMessage(targetId, CORANGE, "Вы были посажены в тюрьму администратором на %i мин.", amount);
	SendClientMessage(playerid, CORANGE, "%.100s посажен в присон, на %i мин.", PLAYER_NAME(targetId),amount);
	g_PlayerInfo[targetId][E_PLAYER_JAILED] = 4;
	g_PlayerInfo[targetId][E_PLAYER_JAIL_TIME] = amount*60;
	SetPlayerInterior(targetId, 0);
	SetPlayerVirtualWorld(targetId,1);
	SetPlayerPosAC(targetId,5508.3706,1244.7594,23.1886);
	ResetPlayerWeaponsAC(targetId);
	return true;
}

CMD:slap(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /slap [ID]");
	new Float:currentHealth;
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	GetPlayerHealth(targetId, currentHealth);
	SetPlayerHealthAC(targetId, currentHealth-5);
	new Float:posX, Float:posY, Float:posZ;
	GetPlayerPos(targetId, posX, posY, posZ);
	SetPlayerPosAC(targetId, posX, posY, posZ+5);
	PlayerPlaySound(targetId, 1130, posX, posY, posZ+5);
	format(string, sizeof(string), "- %s пнул(а) %s",PLAYER_NAME(playerid), PLAYER_NAME(targetId));
	SendAdminMessage(CORANGE,string,1);
	return true;
}

CMD:mute(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mute [ID] [минуты]");
	new muteTime;
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_MUTED] == false)
	{
		if(sscanf(params, "{u}i", muteTime)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mute [ID] [минуты]");
		if(GetPlayerState(targetId) != PLAYER_STATE_ONFOOT && GetPlayerState(targetId) != PLAYER_STATE_DRIVER && GetPlayerState(targetId) != PLAYER_STATE_PASSENGER) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
		g_PlayerInfo[targetId][E_PLAYER_MUTED] = true;
		g_PlayerInfo[targetId][E_PLAYER_MUTE_TIME] = muteTime*60;
		SendClientMessageToAll(CORANGE, "%s получил(a) бан чата от администратора %s на %i мин.",PLAYER_NAME(targetId) ,PLAYER_NAME(playerid),muteTime);
		SendClientMessage(targetId, -1, "Вы получили бан чата на %i мин. Бан чата снимется автоматически по истечению времени.",muteTime);
	}
	else
	{
		SendClientMessageToAll(CORANGE, "Администратор %s снял бан чата у %s. ",PLAYER_NAME(playerid),PLAYER_NAME(targetId));
		g_PlayerInfo[targetId][E_PLAYER_MUTED] = false;
		g_PlayerInfo[targetId][E_PLAYER_MUTE_TIME] = 0;
	}
	return true;
}

CMD:kick(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /kick [ID] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]) return SendClientMessage(playerid, CGRADD, "Администратор не может быть кикнут.");
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /kick [ID] [Причина]");
	SendClientMessageToAll(CORANGE, "Администратор %s кикнул %s. Причина: %s.",PLAYER_NAME(playerid),PLAYER_NAME(targetId), (result));
	ResetPlayerWeaponsAC(targetId);
	KickPlayerDelayed(targetId);
	return true;
}

CMD:skick(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /skick [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]) return SendClientMessage(playerid,CGRADD,"Нельзя кикнуть администратора");
	SendClientMessage(playerid, CORANGE, "Вы кикнули %s[%i]",PLAYER_NAME(targetId),targetId);
	ResetPlayerWeaponsAC(targetId);
	KickPlayerDelayed(targetId);
	return true;
}

CMD:deleteaccount(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new accountName[30],logText[70];
	if(sscanf(params, "s[30]", accountName)) return SendClientMessage(playerid,-1,"Используйте: /deleteaccount [ник]");
	if(!Account_Exists(accountName)) return SendClientMessage(playerid,CYELLOW,"Аккаунт не найден");
	new onlineName[MAX_PLAYER_NAME];
	foreach(new i : Player)
	{
		GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
		if(!strcmp(accountName,onlineName,true)) { KickPlayerDelayed(i); }
	}
	new email[50];
	if(Account_Exists(accountName))
	{
		new account = Account_Open(accountName);
		Account_GetString(account,"email",email);
		if(Mail_Exists(email))
		{
			Mail_Delete(email);
		}
		Account_Close(account);
	}
	Account_Delete(accountName);
	format(logText,sizeof(logText),"Аккаунт %s удалён, удалил %s",accountName,PLAYER_NAME(playerid));
	WriteLog("DelAck", logText);
	SendClientMessage(playerid,CYELLOW,"Вы удалили игровой аккаунт:{FFFFFF} %s",accountName);
	return true;
}

CMD:offban(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new string[400];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new reason[128];
	if(sscanf(params, "s[128]S()[128]", tmp, reason)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /offban [Ник] [Причина]");
	if (!strlen(reason)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /offban [Ник] [Причина]");
	new onlineName[MAX_PLAYER_NAME];
	foreach(new i : Player)
	{
		GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
		if(!strcmp(tmp,onlineName,true)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
	}
	if(!Account_Exists(tmp)) return SendClientMessage(playerid,CYELLOW,"Аккаунт не найден");
	if(Account_Exists(tmp))
	{
		new banDuration = 86400*7;
		new account = Account_Open(tmp);
		Account_SetInt(account, "ban_time", gettime());
		Account_SetInt(account, "unban_time", gettime()+banDuration);
		Account_SetString(account, "banned_by",PLAYER_NAME(playerid));
		Account_SetString(account, "ban_reason", reason);
		Account_SetInt(account, "ban_status", 1);
		Account_Close(account);
		format(string, sizeof(string), "[OFFBAN]: Администратор %s: заблокировал %s на 7 дней. Причина: %s ",PLAYER_NAME(playerid),tmp,reason);
		WriteLog("Offban", string);
		SendAdminMessage(CORANGE,string,1);
	}
	return true;
}

CMD:warn(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	new year, month, day;
	getdate(year, month, day);
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /warn [ID] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /warn [ID] [Причина]");
	new playerIp[30];
	GetPlayerIp(targetId,playerIp,sizeof(playerIp));
	g_PlayerInfo[targetId][E_PLAYER_WARNS] += 1;
	//-------------------
	if(g_PlayerInfo[targetId][E_PLAYER_WARNS] >= 3)
	{
		SendClientMessageToAll(CORANGE, "Администратор %s заблокировал %s [3/3 Warns]. Причина: %.26s. Дата: [%i/%i/%i]",PLAYER_NAME(playerid),PLAYER_NAME(targetId), (result),day,month,year);
		format(string, sizeof(string), "- Уровень: %i | IP: %s",g_PlayerInfo[targetId][E_PLAYER_LEVEL],playerIp);
		SendAdminMessage(CORANGE,string,1);
		g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
		g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
		UpdateFactionMember(targetId);
		g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
		AddBan(targetId, PLAYER_NAME(playerid), 3, "3 Warns");
		return true;
	}
	SendClientMessageToAll(CORANGE, "Администратор %s выдал Warn %s [%i из 3]. Причина: %.30s. Дата: [%i/%i/%i]",PLAYER_NAME(playerid),PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_WARNS], (result),day,month,year);
	SendClientMessage(targetId, -1, "Для снятия предупреждения подайте заявку в личном меню. (/menu - Мой аккаунт)");
	g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
	g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
	UpdateFactionMember(targetId);
	g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
	ResetPlayerWeaponsAC(targetId);
	KickPlayerDelayed(targetId);
	return true;
}

CMD:unwarn(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /unwarn [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_WARNS] <= 0) return SendClientMessage(playerid, CGRADD, "У данного игрока нет предупреждений");
	g_PlayerInfo[targetId][E_PLAYER_WARNS] --;
	g_PlayerInfo[targetId][E_PLAYER_WARN_EXPIRE_TIME] = 0;
	g_PlayerInfo[targetId][E_PLAYER_WARN_EXPIRES] = false;
	SendClientMessage(playerid, CBLUEE, "Вы сняли предупреждение с %s. Осталось: %i/3", PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_WARNS]);
	SendClientMessage(targetId, CBLUEE,"Администратор %s снял с вас предупреждение. Осталось: %i из 3", PLAYER_NAME(playerid),g_PlayerInfo[targetId][E_PLAYER_WARNS]);
	return true;
}

CMD:sban(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new days;
	new result[64];
	if(sscanf(params, "iiS()[64]", targetId, days, result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sban [ID] [дни] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]) return SendClientMessage(playerid,CGRADD,"Нельзя забанить администратора");
	if(days > 20) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 20");
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sban [ID] [дни] [Причина]");
	new ip[15];
	GetPlayerIp(targetId,ip,15);
	s_AdminChatWatch[targetId] = true;
	format(string, sizeof(string), "[S]: Администратор: %s заблокировал %s. Причина: %s",PLAYER_NAME(playerid), PLAYER_NAME(targetId), (result));
	SendAdminMessage(CORANGE,string,1);
	WriteLog("sBan", string);
	format(string, sizeof(string), "- Ник: [%s] | R-IP: [%s] | L-IP: [%s] | IP: [%s]",PLAYER_NAME(targetId),g_PlayerTemp[targetId][E_TEMP_REGISTER_IP],g_PlayerTemp[targetId][E_TEMP_LAST_IP],ip);
	SendAdminMessage(CORANGE,string,1);
	AddBan(targetId, PLAYER_NAME(playerid), days, result);
	return true;
}

CMD:ban(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	new year, month, day;
	getdate(year, month, day);
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new days;
	if(sscanf(params, "ii", targetId, days)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ban [ID] [Кол-во дней] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]) return SendClientMessage(playerid,CGRADD,"Нельзя забанить администратора");
	if(days > 20) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 20");
	if(targetId != INVALID_PLAYER_ID)
	{
		new result[64];
		sscanf(params, "{ii}S()[64]", result);
		if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ban [ID] [Кол-во дней] [Причина]");
		SendClientMessageToAll(CORANGE, "Администратор %s заблокировал %s. Причина: %.38s. Дата: [%i/%i/%i]",PLAYER_NAME(playerid),PLAYER_NAME(targetId),(result),day,month,year);
		new ip[15];
		GetPlayerIp(targetId,ip,15);
		format(string, sizeof(string), "- Ник: [%s] | R-IP: [%s] | L-IP: [%s] | IP: [%s]",PLAYER_NAME(targetId),g_PlayerTemp[targetId][E_TEMP_REGISTER_IP],g_PlayerTemp[targetId][E_TEMP_LAST_IP],ip);
		SendAdminMessage(CORANGE,string,1);
		AddBan(targetId, PLAYER_NAME(playerid), days, result);
	}
	return true;
}

CMD:unban(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new string[256];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid,-1,"Используйте: /unban [Ник]");
	if(Account_Exists(tmp))
	{
		new targetAccount = Account_Open(tmp);
		Account_SetInt(targetAccount, "ban_time", 0);
		Account_SetInt(targetAccount, "unban_time", 0);
		Account_SetInt(targetAccount, "banned_by", 0);
		Account_SetInt(targetAccount, "ban_reason", 0);
		Account_SetInt(targetAccount, "ban_status", 0);
		Account_Close(targetAccount);
		format(string, sizeof(string), "[UNBAN]: Администратор %s разблокировал аккаунт %s",PLAYER_NAME(playerid),tmp);
		SendAdminMessage(CORANGE,string,1);
		WriteLog("Unban", string);
		return true;
	}
	else return SendClientMessage(playerid,CYELLOW,"Аккаунт не найден.");
}

CMD:freeze(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /freeze [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	TogglePlayerControllable(targetId, false);
	format(string, sizeof(string), "%s был заморожен админом %s",PLAYER_NAME(targetId) ,PLAYER_NAME(playerid));
	SendAdminMessage(CORANGE,string,1);
	return true;
}

CMD:unfreeze(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /unfreeze [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	TogglePlayerControllable(targetId, true);
	format(string, sizeof(string), "%s был разморожен админом %s ", PLAYER_NAME(targetId),PLAYER_NAME(playerid));
	SendAdminMessage(CORANGE,string,1);
	return true;
}

CMD:unbanip(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new string[256];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /unbanip [IP адрес]");
	if(!IsIpArgument(tmp)) return SendClientMessage(playerid, CGRADD, "Неверный IP-адрес."); // audit security: the text goes to the RCON console
	format(string,sizeof(string),"unbanip %s",tmp);
	SendRconCommand(string);
	SendRconCommand("reloadbans");
	format(string, sizeof(string), "%s разблокировал IP: %s",PLAYER_NAME(playerid), tmp);
	WriteLog("UnBanip", string);
	SendAdminMessage(CGREEN,string,1);
	return true;
}

CMD:banip(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new string[256];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 4) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return  SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /banip [IP адрес]");
	if(!IsIpArgument(tmp)) return SendClientMessage(playerid, CGRADD, "Неверный IP-адрес."); // audit security: the text goes to the RCON console
	format(string,sizeof(string),"banip %s",tmp);
	SendRconCommand(string);
	SendRconCommand("reloadbans");
	format(string, sizeof(string), "%s заблокировал IP: %s",PLAYER_NAME(playerid), tmp);
	WriteLog("Banip", string);
	SendAdminMessage(CORANGE,string,1);
	return true;
}

//------------------------------------------ -------------------------------------
stock CheckPlayerBan(playerid)
{
	new bannedName[MAX_PLAYER_NAME],string[255];
	GetPlayerName(playerid, bannedName, MAX_PLAYER_NAME);
	new banTime, unbanTime, bannedBy[MAX_PLAYER_NAME], reason[128];
	if(Account_Exists(bannedName))
	{
		new account = Account_Open(bannedName);
		if(Account_Exists(bannedName))
		{
			Account_GetInt(account, "ban_time", banTime);
			Account_GetInt(account, "unban_time", unbanTime);
			Account_GetString(account, "banned_by", bannedBy);
			Account_GetString(account, "ban_reason", reason);
			Account_Close(account);
		}
		if(gettime() >= unbanTime)
		{
			new targetAccount = Account_Open(PLAYER_NAME(playerid));
			if (targetAccount >= 0)
			{
				Account_SetInt(targetAccount, "ban_time", 0);
				Account_SetInt(targetAccount, "unban_time", 0);
				Account_SetInt(targetAccount, "banned_by", 0);
				Account_SetInt(targetAccount, "ban_reason", 0);
				Account_Close(targetAccount);
			}
			return true;
		}
		else
		{
			SendClientMessage(playerid, CWANTED, "Внимание! Ваш аккаунт разблокируется по истечению срока");
			format(string, sizeof(string), "{FF6347}Аккаунт: %s\nДата блокировки: %s\nАдминистратор: %s\nПричина: %s\n\nДата разблокировки: %s",PLAYER_NAME(playerid),
				date("%id/%mm/%yyyy в %hh:%ii:%ss",banTime),bannedBy,reason,date("%id/%mm/%yyyy в %hh:%ii:%ss",unbanTime));
			Dialog_Message(playerid, "{30C3F0}Аккаунт заблокирован:", string, BUTTON_HIDE);
			return KickPlayerDelayed(playerid);
		}
	}
	return true;
}

stock AddBan(player, const targetId[], days = 0, const reason[])
{
	new banDuration = 86400*days;
	new name[30];
	GetPlayerName(player, name, sizeof(name));
	new account = Account_Open(name);
	if(Account_Exists(name))
	{
		Account_SetInt(account, "ban_time", gettime());
		Account_SetInt(account, "unban_time", gettime()+banDuration);
		if(s_AdminChatWatch[player])
		{
			Account_SetString(account, "banned_by", "Неизвестен");
		}
		else
		{
			Account_SetString(account, "banned_by", targetId);
		}
		Account_SetInt(account, "ban_status", 1);
		Account_SetString(account, "ban_reason", reason);
		Account_Close(account);
	}
	CheckPlayerBan(player);
	SavePlayer(player);
	KickPlayerDelayed(player);
	return true;
}

// audit security: banip / unbanip pass the text to the RCON console, only an address (digits, dots, '*') is allowed
stock IsIpArgument(const text[])
{
	new len = strlen(text);
	if(len < 1 || len > 15) return false;
	for(new i = 0; i < len; i++)
	{
		if(!(text[i] >= '0' && text[i] <= '9') && text[i] != '.' && text[i] != '*') return false;
	}
	return true;
}
