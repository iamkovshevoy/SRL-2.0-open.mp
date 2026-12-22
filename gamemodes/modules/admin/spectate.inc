/*
	SRL - admin/spectate
	Слежка
*/
#if defined _srl_admin_spectate_included
	#endinput
#endif
#define _srl_admin_spectate_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_SpectateInterior[MAX_PLAYERS];
new g_SpectateWorld[MAX_PLAYERS];

// ----- события -----
hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	new string[144];
	if(menu == g_SpectateMenu)
	{
		switch(row)
		{
			case 2:
				{
					format(string, sizeof(string), "/gm %i", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string);
					ShowMenuForPlayer(g_SpectateMenu,playerid);
					return true;
				}
			case 5:
				{
					if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) { SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS); ShowMenuForPlayer(g_SpectateMenu,playerid); return true;}
					format(string, sizeof(string), "/getip %i", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string);
					ShowMenuForPlayer(g_SpectateMenu,playerid);
				}
			case 3: {
					format(string, sizeof(string), "/getstats %i", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string); ShowMenuForPlayer(g_SpectateMenu,playerid); }
			case 4:
				{
					format(string, sizeof(string), "/slap %i", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string); ShowMenuForPlayer(g_SpectateMenu,playerid); }
			case 0: StartSpectate(playerid, g_SpectateTarget[playerid]);
			case 1:
				{
					format(string, sizeof(string), "/mute %i 60", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string); ShowMenuForPlayer(g_SpectateMenu,playerid); }
			case 9: StopSpectate(playerid);
			case 6:
				{
					if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) { SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS); ShowMenuForPlayer(g_SpectateMenu,playerid); return true;}
					format(string, sizeof(string), "/weapons %i", g_SpectateTarget[playerid]);
					PC_EmulateCommand(playerid,string); ShowMenuForPlayer(g_SpectateMenu,playerid);
					return true;
				}
			case 7:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) { SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS); ShowMenuForPlayer(g_SpectateMenu,playerid);return true; }
					Dialog_Show(playerid, Dialog:AdminKickInput);
					ShowMenuForPlayer(g_SpectateMenu,playerid);
					return true;
				}
			case 8:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2)  { SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS); ShowMenuForPlayer(g_SpectateMenu,playerid); return true;}
					Dialog_Show(playerid, Dialog:AdminWarnInput);
					ShowMenuForPlayer(g_SpectateMenu,playerid);
					return true;
				}
		}
		return true;
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	foreach (new i : Admin)
	{
		if(g_PlayerInfo[i][E_PLAYER_ADMIN_LEVEL] > 1 && g_SpectateTarget[i] == playerid)
		{
			StopSpectate(i);
			GameTextForPlayer(i, "~w~Player ~r~Disconnect", 1000, GAME_TEXT_SUBTITLE);
		}
	}
	return 1;
}

hook OnSpawnForced(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] <= 0) return 1;
	HideMenuForPlayer(g_SpectateMenu, playerid);
	g_SpectateTarget[playerid] = NO_TARGET;
	if(g_SpectateReturnPos[playerid][0] == 0.0) return 1;
	// возврат на место, где админ был до слежки
	SetPlayerPosAC(playerid, g_SpectateReturnPos[playerid][0], g_SpectateReturnPos[playerid][1], g_SpectateReturnPos[playerid][2]);
	SetPlayerVirtualWorld(playerid, g_SpectateWorld[playerid]);
	SetPlayerInterior(playerid, g_SpectateInterior[playerid]);
	g_SpectateReturnPos[playerid][0] = 0.0;
	g_SpectateReturnPos[playerid][1] = 0.0;
	g_SpectateReturnPos[playerid][2] = 0.0;
	g_SpectateWorld[playerid] = 0;
	g_SpectateInterior[playerid] = 0;
	return Y_HOOKS_BREAK_RETURN_0;
}

hook OnPlayerSecond(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 2 && GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && IsPlayerConnected(g_SpectateTarget[playerid])) { ShowReconInfo(playerid, g_SpectateTarget[playerid]); }
	return 1;
}

alias:recon("re", "ку")

CMD:weapons(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	if(sscanf(params, "i", targetId)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /weapons [id игрока]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid,0xB30000AA,MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	new weapons[7][2],gunName[20];
	SendClientMessage(playerid,CBLUEE, "Проверка слотов на оружие: %s",PLAYER_NAME(targetId));
	for (new gunSlot = 0; gunSlot < 7; gunSlot++)
	{
		GetPlayerWeaponData(targetId, WEAPON_SLOT:gunSlot, WEAPON:weapons[gunSlot][0], weapons[gunSlot][1]);
		if(weapons[gunSlot][0] <=0)
		{
			SendClientMessage(playerid,CGRADD, "[%i]: [Пусто]",gunSlot);
		}
		else
		{
			switch(weapons[gunSlot][0])
			{
				case 31: gunName = "M4";
				case 30: gunName = "AK47";
				case 25: gunName = "Shotgun";
				case 29: gunName = "MP5";
				case 24: gunName = "Deagle";
				case 33: gunName = "Rifle";
				case 23: gunName = "SDPistol";
				default: gunName = "Предмет";
			}
			SendClientMessage(playerid,-1, "Оружие: %s[%i] - патроны: %i",gunName,weapons[gunSlot][0], weapons[gunSlot][1]);
		}
	}
	return true;
}

CMD:getip(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /getip [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	new playerIp[20];
	GetPlayerIp(targetId,playerIp,sizeof(playerIp));
	SendClientMessage(playerid,CBLUEE,"[%s] IP: %s | L-IP: %s | R-IP: %s",PLAYER_NAME(targetId),playerIp,g_PlayerTemp[targetId][E_TEMP_LAST_IP],g_PlayerTemp[targetId][E_TEMP_REGISTER_IP]);
	return true;
}

CMD:getstats(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getstats [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	new sexText[32];
	switch(g_PlayerInfo[targetId][E_PLAYER_SEX])
	{
		case 1: { sexText = "Мужчина"; }
		case 2: { sexText = "Женщина"; }
	}
	new factionText[32];
	switch(g_PlayerInfo[targetId][E_PLAYER_FACTION])
	{
		case 0: { factionText = "Неизвестно"; }
		case 1: { factionText = "Полиция LS"; }
		case 2: { factionText = "ФБР"; }
		case 3: { factionText = "ВМФ"; }
		case 4: { factionText = "Байкеры"; }
		case 5: { factionText = "ЛКН"; }
		case 6: { factionText = "Yakuza"; }
		case 7: { factionText = "Мэрия"; }
		case 8: { factionText = "Казино"; }
		case 9: { factionText = "SA News"; }
		case 10: { factionText = "SFPD"; }
		case 11: { factionText = "Автошкола"; }
		case 12: { factionText = "Ballas"; }
		case 13: { factionText = "Vagos"; }
		case 14: { factionText = "Русская Мафия"; }
		case 15: { factionText = "Grove"; }
		case 16: { factionText = "LS NEWS"; }
		case 17: { factionText = "Aztecas"; }
		case 18: { factionText = "Rifa Gang"; }
		case 19: { factionText = "Армия ЛВ"; }
		case 20: { factionText = "LV NEWS"; }
		case 21: { factionText = "LVPD"; }
		case F_MEDICS: { factionText = "МЧС"; }
	}
	new rankText = g_PlayerInfo[targetId][E_PLAYER_RANK];
	new cash = g_PlayerInfo[targetId][E_PLAYER_CASH];
	new level = g_PlayerInfo[targetId][E_PLAYER_LEVEL];
	new exp = g_PlayerInfo[targetId][E_PLAYER_EXP];
	new nextLevel = g_PlayerInfo[targetId][E_PLAYER_LEVEL]+1;
	new expNeeded = nextLevel*g_LevelExp;
	new phoneNumber = g_PlayerInfo[targetId][E_PLAYER_PHONE_NUMBER];
	new warns = g_PlayerInfo[targetId][E_PLAYER_WARNS];
	new donateTotal = g_PlayerInfo[targetId][E_PLAYER_DONATE_TOTAL];
	new bank = g_PlayerInfo[targetId][E_PLAYER_BANK];
	new house = g_PlayerInfo[targetId][E_PLAYER_HOUSE];
	new business = g_PlayerInfo[targetId][E_PLAYER_BUSINESS];
	new car = g_PlayerInfo[targetId][E_PLAYER_CAR][0];
	new workshopText = g_PlayerInfo[targetId][E_PLAYER_WORKSHOP];
	new donateMoney = g_PlayerInfo[targetId][E_PLAYER_DONATE_BALANCE];
	new oldNick[30];
	if(Account_Exists(PLAYER_NAME(targetId)))
	{
		new account = Account_Open(PLAYER_NAME(targetId));
		Account_GetString(account,"old_name",oldNick);
		Account_Close(account);
	}
	new statsText[700];
	format(statsText, sizeof(statsText), "R-IP: %s\nДата регистрации: %s\nПредыдущий ник: %s\nИмя: %s\n\nУровень: %i\nExp: %i/%i\nMoney: %i\nТелефон: %i\nWarns: %i из 3\nДонат счёт: %i\nБанк: %i\n\nМашина: [ID: %i]\nБизнес: [#%i]\nДом: [#%i]\nМастерская: [#%i]\n\nОрганизация: %s\nРанг: %i\nПол: %s\nSkin: %i\nJobSkin: %i\nРубли: %i\nВложил(а): %i р\nМыло: %s\nVIP: %i", g_PlayerTemp[targetId][E_TEMP_REGISTER_IP],g_PlayerTemp[targetId][E_TEMP_REGISTER_DATE],oldNick,PLAYER_NAME(targetId),level,exp,expNeeded,cash,phoneNumber,warns,donateTotal,bank,car,business,house,workshopText,factionText,rankText,sexText,g_PlayerInfo[targetId][E_PLAYER_SKIN][0],g_PlayerInfo[targetId][E_PLAYER_UNIFORM_SKIN],donateMoney,g_PlayerInfo[targetId][E_PLAYER_DONATE_TOTAL]/2000,g_PlayerTemp[targetId][E_TEMP_EMAIL],g_PlayerInfo[targetId][E_PLAYER_VIP]);
	Dialog_Message(playerid, "{30C3F0}Статистика персонажа", statsText, BUTTON_HIDE);
	return true;
}

CMD:getafk(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(sscanf(params, "u", targetId)) return   	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getafk [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	if(g_AfkData[targetId][E_AFK_SECONDS] > 1) return SendClientMessage(playerid, CBLUEE, "%s находится в AFK",PLAYER_NAME(targetId));
	else SendClientMessage(playerid, CBLUEE, "%s не в AFK",PLAYER_NAME(targetId));
	return true;
}

CMD:recon(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /re(con) [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return	SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]) return SendClientMessage(playerid,CGRADD,"Наблюдение за администрацией запрещено.");
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения!");
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID && g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] > 0) return SendClientMessage(playerid, CGRADD, "Админ в режиме наблюдения");
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	format(string, sizeof(string), "%s начал(а) наблюдение за %s[%i]", PLAYER_NAME(playerid), PLAYER_NAME(targetId),targetId);
	SendAdminMessage(CORANGE,string,2);
	g_SpectateTarget[playerid] = targetId;
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	g_SpectateReturnPos[playerid][0] = x;
	g_SpectateReturnPos[playerid][1] = y;
	g_SpectateReturnPos[playerid][2] = z;
	g_SpectateInterior[playerid] = GetPlayerInterior(playerid);
	g_SpectateWorld[playerid] = GetPlayerVirtualWorld(playerid);
	HideSpeedometer(playerid);
	StartSpectate(playerid, g_SpectateTarget[playerid]);
	return true;
}

CMD:reoff(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING) return true;
	StopSpectate(playerid);
	SetPlayerWeapons(playerid);
	SetPlayerHealthAC(playerid, 100.0);
	return true;
}

CMD:bh(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION]== F_MEDICS || IsPlayerInPoliceOrFbi(playerid))
	{
		if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /bh [ID]");
		if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
		if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		new text1[20];
		if(GetPlayerDrunkLevel(targetId) > 0) { text1 = "Пьян"; } else { text1 = "Трезв"; }
		if(g_PlayerInfo[targetId][E_PLAYER_SEX] == 2) { if(GetPlayerDrunkLevel(targetId) > 0) { text1 = "Пьяна"; } else { text1 = "Трезва"; } }
		SendClientMessage(playerid, CBLUEE,  "Трезвость %s: %s", PLAYER_NAME(targetId),text1);
		format(string, sizeof(string), "%s протянул(а) к %s алкотестер",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник / полицейский");
}

CMD:gm(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "i", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gm [ID]");
	new Float:health;
	GetPlayerHealth(targetId,health);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	new Float:boomX, Float:boomY, Float:boomZ;
	GetPlayerPos(targetId,boomX, boomY, boomZ);
	CreateExplosion(boomX, boomY , boomZ-8.3, 5, 0.1);
	if(!IsPlayerInAnyVehicle(playerid)) { SendClientMessage(playerid, CBLUEE,"[Игрок: %s][HP: %.0f]",PLAYER_NAME(targetId), health); }
	else
	{
		new Float:oldHealth;
		GetVehicleHealth(GetPlayerVehicleID(playerid),oldHealth);
		SendClientMessage(playerid, CBLUEE,"[Игрок: %s][Car HP: %.0f]",PLAYER_NAME(targetId), oldHealth);
	}
	return true;
}

CMD:agetip(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 4) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	//	new text[20],text2[20];
	if(sscanf(params, "s[128]", tmp)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agetip [Ник]");
	if(!strcmp(tmp, "Rustam_Rich")) return true;
	if(!Account_Exists(tmp)) return SendClientMessage(playerid,CYELLOW,"Аккаунт не найден");
	if(Account_Exists(tmp))
	{
		new account = Account_Open(tmp);
		new currentIp[20],registerIp[20];
		Account_GetString(account,"last_ip",currentIp);
		Account_GetString(account,"register_ip",registerIp);
		Account_Close(account);
		SendClientMessage(playerid, CBLUEE, "Ник: %s | IP: %s | R-IP: %s",tmp,currentIp,registerIp);
	}
	return true;
}

CMD:getoffstats(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 4)return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getoffstats [Ник]");
	new onlineName[24];
	foreach (new i : Player)
	{
		GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
		if(!strcmp(tmp,onlineName,true)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
	}
	if(!Account_Exists(tmp)) return SendClientMessage(playerid,CYELLOW,"Аккаунт не найден");
	if(Account_Exists(tmp))
	{
		new account = Account_Open(tmp);
		if(Account_Exists(tmp))
		{
			new playerLevel,donateBalance,house,donateTotal,warns,model,banStatus,banText[30],drugs[24],business,workshop,admin,cash,bank,faction,rank,lastOnline[40],registerIp[30],ip[30],car,skinId,secondSkin;
			Account_GetInt(account,"level",playerLevel);
			Account_GetInt(account,"house",house);
			Account_GetInt(account,"business",business);
			Account_GetInt(account,"workshop",workshop);
			Account_GetInt(account,"skin",skinId);
			Account_GetInt(account,"second_skin",secondSkin);
			Account_GetInt(account,"car",car);
			Account_GetInt(account,"admin_level",admin);
			Account_GetInt(account,"cash",cash);
			Account_GetInt(account,"bank",bank);
			Account_GetInt(account,"faction",faction);
			Account_GetInt(account,"faction_rank",rank);
			Account_GetString(account,"last_online",lastOnline);
			Account_GetString(account,"register_ip",registerIp);
			Account_GetString(account,"last_ip",ip);
			Account_GetString(account,"referrer",drugs);
			Account_GetInt(account,"warns",warns);
			Account_GetInt(account, "ban_status", banStatus);
			Account_GetInt(account,"donate_balance",donateBalance);
			Account_GetInt(account,"donate_total",donateTotal);
			Account_GetInt(account,"uniform_skin",model);
			Account_Close(account);
			if(banStatus == 1) { banText = BUTTON_YES;} else { banText = BUTTON_NO;}
			new statsText[700];
			format(statsText, sizeof(statsText), "Name: %s\nLVL: %i\nWarns: %i/3\nАдмин LVL: %i\nЗабанен(а): %s\n\nДом: [#%i]\nБизнес: [#%i]\nМастерская: [#%i]\nMoney: %i\nBank: %i\nМашина: [ID: %i]\nФракция: %i\nРанг: %i\nSkin: %i\nSkin2: %i\nJobSkin: %i\n\nЗаходил(а): %s\nIP: %s\nR-IP: %s\n\nRefer: %s\nРубли: %i\nВложил(а): %i р.", tmp,playerLevel,warns,admin,banText,house,business,workshop,cash,bank,car,faction,rank,skinId,secondSkin,model,lastOnline,ip,registerIp,drugs,donateBalance,donateTotal/2000);
			Dialog_Message(playerid, "{30C3F0}Оффлайн статистика:", statsText, BUTTON_HIDE);
		}
	}
	return true;
}

CMD:pgetip(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new playerIp[20];
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pgetip [ip]");
	SendClientMessage(playerid, CREDD,"Игроки с данной подсети: %.100s", tmp);
	foreach (new i : Player)
	{
		GetPlayerIp(i,playerIp,sizeof(playerIp));
		if(strfind(playerIp, tmp, true) != -1) //returns 4 (!= -1 because -1 would be 'not found')
		{
			SendClientMessage(playerid, -1, "- %s[%i]. IP: {E2FA0C}%s{FFFFFF}",PLAYER_NAME(i),i,playerIp);
		}
	}
	return true;
}

CMD:getint(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	SendClientMessage(playerid, CBLUEE, "[Интеръер ID: %i | Виртуальный мир: %i | %i,%i,%i,]",GetPlayerInterior(playerid),GetPlayerVirtualWorld(playerid),x,y,z);
	return true;
}

stock ShowReconInfo(playerid, targetId)
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return true;
	new interior = GetPlayerInterior(targetId);
	new world = GetPlayerVirtualWorld(targetId);
	SetPlayerVirtualWorld(playerid,world);
	SetPlayerInterior(playerid,interior);
	new ping = GetPlayerPing(targetId);
	new Float:health;
	GetPlayerHealth(targetId, health);
	new playerLevel = g_PlayerInfo[targetId][E_PLAYER_LEVEL];
	new cash = g_PlayerInfo[targetId][E_PLAYER_CASH];
	new bankMoney = g_PlayerInfo[targetId][E_PLAYER_BANK];
	GameTextForPlayer(playerid, "LVL: ~g~%i ~w~HP: ~r~%.0f~w~ PING: ~y~%i ~n~~w~$: ~y~%i ~w~Bank: ~y~%i~n~~w~In Game: ~y~%s", 9999, GAME_TEXT_SUBTITLE, playerLevel, health, ping, cash, bankMoney, FormatDuration(g_PlayerTemp[targetId][E_TEMP_SESSION_TIME]));
	return true;
}

stock StartSpectate(playerid, targetId)
{
	HideSpeedometer(playerid);
	foreach(new x : Player)
	{
		if(GetPlayerState(x) == PLAYER_STATE_SPECTATING && g_SpectateID[x] == playerid)
		{
			AdvanceSpectate(x);
		}
	}
	ShowMenuForPlayer(g_SpectateMenu,playerid);
	if(IsPlayerInAnyVehicle(targetId))
	{
		SetPlayerInterior(playerid,GetPlayerInterior(targetId));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetId));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectateVehicle(playerid, GetPlayerVehicleID(targetId));
		g_SpectateID[playerid] = targetId;
	}
	else
	{
		SetPlayerInterior(playerid,GetPlayerInterior(targetId));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetId));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectatePlayer(playerid, targetId);
		g_SpectateID[playerid] = targetId;
	}
	return true;
}

stock StopSpectate(playerid)
{
	SetPlayerHealthAC(playerid, 100.0);
	g_SpectateTarget[playerid] = NO_TARGET;
	HideMenuForPlayer(g_SpectateMenu, playerid);
	TogglePlayerSpectating(playerid, false);
	g_SpectateID[playerid] = INVALID_PLAYER_ID;
	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	GameTextForPlayer(playerid, "~w~RECON ~r~OFF", 1000, GAME_TEXT_SUBTITLE);
	return true;
}

stock bool:CanBeSpectated(targetId)
{
	switch(GetPlayerState(targetId)) { case PLAYER_STATE_ONFOOT, PLAYER_STATE_DRIVER, PLAYER_STATE_PASSENGER: return true; }
	return false;
}

stock AdvanceSpectate(playerid)
{
	if(Iter_Count(Player) == 2) { StopSpectate(playerid); return true; }
	if(GetPlayerState(playerid) != PLAYER_STATE_SPECTATING || g_SpectateID[playerid] == INVALID_PLAYER_ID) return true;
	new firstTarget = INVALID_PLAYER_ID, nextTarget = INVALID_PLAYER_ID;
	foreach (new i : Player)
	{
		if(i == playerid || !CanBeSpectated(i)) continue;
		if(i > g_SpectateID[playerid]) { nextTarget = i; break; }
		if(firstTarget == INVALID_PLAYER_ID) firstTarget = i;
	}
	if(nextTarget == INVALID_PLAYER_ID) nextTarget = firstTarget; // end of the list: start again from the first player
	if(nextTarget != INVALID_PLAYER_ID) StartSpectate(playerid, nextTarget);
	return true;
}

