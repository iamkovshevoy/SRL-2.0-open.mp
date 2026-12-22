/*
	SRL - social/chat
	Чаты и антиреклама
*/
#if defined _srl_social_chat_included
	#endinput
#endif
#define _srl_social_chat_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_DepartmentChatDelay;
new g_LastChatText[MAX_PLAYERS][145]; // audit memory: chat text is at most 144 chars
new bool: g_ChatEnabled = true;

//--------------------------------------------- [ Фильтр нон Рп слов ] -----------------------
new g_NonRpWords[35][30] = { "lvl","лвл","спавн","скайп","skype", "админ","warn", "варн","администратор","читер", "читак","читы","собейт",
	"скрипт","репорт","донат","яндекс","сайт","форум","скиллы","nonrp","нонрп","вконтакте","эрпэ","vk","скрин","офф","афк","afk","тп","samp","самп","rp","role play","payday"};
//------------------------- ------------------------- [ Антимат by Rich ]----------------
new g_SwearWords[32][32] = { "хуй","сука","суки","ебаные","пизда", "тварь","пидор", "пидар","пидорас","блять", "блядь","долбаёб","долбаеб",
	"гандон","уёбок","уебок","пиздец","ебало",
	"пидарас", "еблан","ебать","охуеть","ебаться","чмошник","сучара","казлина",".ru","ебал","даун","пнх","пидорасы","пидр"};

new g_WebSites[][] ={".ws",".ru",".tk",".com","www.",".org",".net",".cc",".рф",".by",".biz",".su",".info"};
new g_IpDelimiters[]={'.', ' ', ',', '*', '/', ';', '\\', '|'};

forward ContainsIpAddress(playerid,const string[]);

// ----- события -----
hook OnSecond(hour, minute, second)
{
	if(g_DepartmentChatDelay > 0) { g_DepartmentChatDelay -=1; }
	return 1;
}

hook OnPlayerSecond(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == false) return 1;
	g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] -=1;
	if(g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] <= 0)
	{
		g_PlayerInfo[playerid][E_PLAYER_MUTED] = false;
		g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] = 0;
		SendClientMessage(playerid,-1,"Вам включили чат. Пожалуйста больше не нарушайте правила");
	}
	return 1;
}

alias:ooc("o")
alias:shout("s")
alias:megaphone("m")
alias:family("f")
alias:radio("r")
alias:departments("d")

//------------------------------------------------------------------------------
//Public 29
public OnPlayerCommandReceived(playerid, cmd[], params[], flags) // audit pawn.cmd
{
	if(!IsPlayerConnected(playerid))
	{
		return 0;
	}
	if(g_IsLoggedIn[playerid] == false)
	{
		SendClientMessage(playerid, 0xFF7979AA, "Пожалуйста авторизуйтесь или зарегистрируйтесь");
		return 0;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 && !g_AdminAccess[playerid])
	{
		ShowAdminLogin(playerid);
		return 0;
	}
	if(g_CommandFloodDelay[playerid] > gettime() )
	{
		SendClientMessage(playerid, CGRADD, "Нельзя использовать команду так быстро!");
		return 0;
	}
	if(Dialog_IsOpen(playerid))
	{
		GameTextForPlayer(playerid, "~r~Error", 3000, 1);
		return 0;
	}
	printf("CMD: %s: /%s", PLAYER_NAME(playerid), cmd);
	return 1;
}

public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags) // audit pawn.cmd
{
	// unknown commands stay silent, as before
	return 1;
}

CMD:ooc(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");
	if ((g_OocDisabled) && g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return 	SendClientMessage(playerid, CGRADD, "Общий чат выключен администратором.");
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/o)oc [текст]");
	SendClientMessageToAll(COOC, "(( %s[%i]: %s ))",PLAYER_NAME(playerid), playerid, result);
	g_FloodDelay[playerid] = gettime() + 5;
	return true;
}

CMD:me(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 5)
	{
		if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /me [действие]");
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(params); i < textLength; i++)
		{
			if (params[i] >= '0' && params[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(IsIpAddress(result) || ContainsWebSite(result)) return MutePlayerForAdvert(playerid);
	format(string, sizeof(string), "%s %s",PLAYER_NAME(playerid), result);
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	SetPlayerChatBubble(playerid,result,CPURPLE,20.0,10000);
	g_FloodDelay[playerid] = gettime() + 3;
	return true;
}

CMD:shout(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Чтобы крикнуть, вам необходим 3 уровень");
	if(g_Gagged[playerid] )
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid,"Мычит",CPURPLE,20.0,10000);
		return true;
	}
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(IsIpAddress(result) || ContainsWebSite(result)) return MutePlayerForAdvert(playerid);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/s)hout [текст]");
	new playerName[MAX_PLAYER_NAME+1];
	GetPlayerName(playerid, playerName, MAX_PLAYER_NAME);
	new pos;
	while((pos = strfind(playerName, "_", true)) != -1) for(new i = pos, j = pos + strlen("_"); i < j; i++)
	{
		playerName[i] = ' ';
	}
	format(string, sizeof(string), "- %s крикнул(а): %s!",playerName, result);
	SendProximityMessage(40.0, playerid, string,-1,-1,-1,CFADE1,CFADE2);
	SetPlayerChatBubble(playerid,result,CYELLOW,30.0,10000);
	g_FloodDelay[playerid] = gettime() + 3;
	if(IsPlayerPlayingAnimation(playerid, "handscower")) return true;
	if(IsPlayerPlayingAnimation(playerid, "crry_prtial")) return true;
	if(g_DrugWithdrawal[playerid]) return true;
	if(g_AnimActive[playerid]) return true;
	if(g_CarryingOre[playerid]) return true;
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid,"ON_LOOKERS","shout_01",6000.9,false,false,false,false,0,SYNC_ALL); }
	return true;
}

CMD:megaphone(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if (g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LSPD || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_ARMY_SF || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_ARMY_LV || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LVPD  || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_SFPD)
	{
		new result[64];
		sscanf(params, "S()[64]", result);
		new vehicleId = GetPlayerVehicleID(playerid);
		if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/m)egaphone [текст]");
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 2:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(vehicleId >= g_FbiVehicles[0] && vehicleId <= g_FbiVehicles[13])
					{
						format(string, sizeof(string), "Мегафон: Агент FBI %s: %s",PLAYER_NAME(playerid), result);
						SendProximityMessage(50.0, playerid, string,CYELLOW,CYELLOW,CYELLOW,CYELLOW,CYELLOW);
					}
				}
			case 21,10,1:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(vehicleId >= g_LvpdVehicles[0] && vehicleId <= g_LvpdVehicles[18] || vehicleId >= g_SfpdVehicles[0] && vehicleId <= g_SfpdVehicles[28] || vehicleId >= g_LspdVehicles[0] && vehicleId <= g_LspdVehicles[26])
					{
						format(string, sizeof(string), "Мегафон: Полицейский %s: %s",PLAYER_NAME(playerid), result);
						SendProximityMessage(50.0, playerid, string,CYELLOW,CYELLOW,CYELLOW,CYELLOW,CYELLOW);
					}
				}
			case 19,3:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(vehicleId >= g_ArmyLvVehicles[0] && vehicleId <= g_ArmyLvVehicles[36]|| vehicleId >= g_ArmySfVehicles[0] && vehicleId <= g_ArmySfVehicles[31])
					{
						format(string, sizeof(string), "Мегафон: Солдат %s: %s",PLAYER_NAME(playerid), result);
						SendProximityMessage(50.0, playerid, string,CYELLOW,CYELLOW,CYELLOW,CYELLOW,CYELLOW);
					}
				}
			default: SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
		}
	}
	else
		return true;
	return 1;
}

CMD:family(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_Gagged[playerid] ) return SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/f)amily [текст]");
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(result); i < textLength; i++)
		{
			if (result[i] >= '0' && result[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 5:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Дон %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Консильери %s: %s",PLAYER_NAME(playerid), result);
					case 8: format(string, sizeof(string), "[F]: Младший Босс %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Капо %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Сотто-Капо %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Боец %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Солдато %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Сомбаттенте %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Ассосиатоёр %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Новицио %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 8:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 5:  format(string, sizeof(string), "[F]: Директор %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Зам. директора %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Крупье %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Охранник %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Чипер %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 6:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Кумитё %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Оябун-кобун %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Cайко комон %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Оядзи %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Камбу %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Со-хобунтё %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Вакагасира %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Сятейгасира %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Кёдай %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Вакасю %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 9,16,20:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Ген. Директор %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Программный Директор %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Технический Директор %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Главный Редактор %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Редактор %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Менеджер %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Ведущий %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Репортёр %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Звукооператор %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Стажер %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 11:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 8:  format(string, sizeof(string), "[F]: Управляющий %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Директор %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Старший менеджер %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Мл. менеджер %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Координатор %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Инструктор %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Экзаменатор %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Стажёр %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 12:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Биг Вилли %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Райч Нига %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Фолкс %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Федерал Блок %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Гангстер %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Ап Бро %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Гун брo %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Крэкер  %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Младший Нига %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Блайд %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 15:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Мэд Дог %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Легенда %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Де Кинг %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Мобста %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: О.Г. %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Гангста %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Юонг %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Килла %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Хастла %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Плэйя %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 14:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Авторитет %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Вор в законе %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Вор %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Браток %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Свояк %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Блатной %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Барыга %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Бык %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Фраер %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Шнырь %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 4:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 9:  format(string, sizeof(string), "[F]: Президент %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Вице-президент %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Treasurer %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Sergeant At Arms %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Road Captain %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Member %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Prospect %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Hang around %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Support %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 17:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Падре %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Нестро %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Тесосеро %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Инвасор %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Сабио %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Мирандо %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Лас Геррас %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Геттор %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Тирадор %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Перро %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 18:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Падре %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Аджунто %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Ауторидад %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Бандидо %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: Эрмано %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Джуниор %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Мачo %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Амиго  %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Новато %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Ладрон %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 13:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[F]: Падре %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[F]: Падрино %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[F]: Лидер VEG %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[F]: Ассосиато %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[F]: VEG %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[F]: Амиго %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[F]: Верификадо %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[F]: Локал %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[F]: Криминаль %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[F]: Новато %s: %s",PLAYER_NAME(playerid), result);
				}
				SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x00BBBBAA, string);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		default: SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}
	return 1;
}

CMD:rb(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_Gagged[playerid] )
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid,"Мычит",CPURPLE,20.0,10000);
		return true;
	}
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /rb [текст]");
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(result); i < textLength; i++)
		{
			if (result[i] >= '0' && result[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
	new chatCommand[150];
	format(chatCommand, sizeof(chatCommand), "/r (( %s ))",result);
	PC_EmulateCommand(playerid,chatCommand);
	return 1;
}

CMD:fb(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_Gagged[playerid] )
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid,"Мычит",CPURPLE,20.0,10000);
		return true;
	}
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /fb [текст]");
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(result); i < textLength; i++)
		{
			if (result[i] >= '0' && result[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
	new chatCommand[150];
	format(chatCommand, sizeof(chatCommand), "/f (( %s ))",result);
	PC_EmulateCommand(playerid,chatCommand);
	return 1;
}

CMD:radio(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return   SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_Gagged[playerid] )
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid,"Мычит",CPURPLE,20.0,10000);
		return true;
	}
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/r)adio [текст]");
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(result); i < textLength; i++)
		{
			if (result[i] >= '0' && result[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 1,10,21:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 15:  format(string, sizeof(string), "[R]: Шериф %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[R]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[R]: Подполковник %s: %s.",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[R]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[R]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[R]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[R]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[R]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid),result);
					case 7:  format(string, sizeof(string), "[R]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 6:  format(string, sizeof(string), "[R]: Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 5:  format(string, sizeof(string), "[R]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[R]: Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[R]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[R]: Офицер %s: %s",PLAYER_NAME(playerid),result);
					case 1:  format(string, sizeof(string), "[R]: Кадет %s: %s",PLAYER_NAME(playerid), result);
				}
				SendRadioMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], TEAM_BLUE_COLOR, string);
				SetPlayerChatBubble(playerid,"достал(а) рацию",CPURPLE,20.0,10000);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 7:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 7:  format(string, sizeof(string), "[R]: Губернатор %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[R]: Заместитель %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[R]: Член ФССП %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[R]: Начальник охраны %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[R]: Охранник %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[R]: Адвокат %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[R]: Секретарь %s: %s",PLAYER_NAME(playerid), result);
				}
				SendRadioMessage(7, TEAM_BLUE_COLOR, string);
				SetPlayerChatBubble(playerid,"достал(а) рацию",CPURPLE,20.0,10000);
				return true;
			}
		case 2:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[R]: Директор FBI %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[R]: Зам.Директора FBI %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[R]: Инспектор %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[R]: Глава отдела CID %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[R]: Глава отдела GNC %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[R]: Агент отдела CID %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[R]: Агент отдела GNC %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[R]: Мл. Агент %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[R]: Дежурный %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[R]: Стажёр %s: %s",PLAYER_NAME(playerid), result);
				}
				SendRadioMessage(2, TEAM_BLUE_COLOR, string);
				SetPlayerChatBubble(playerid,"достал(а) рацию",CPURPLE,20.0,10000);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case 3,19:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 16:  format(string, sizeof(string), "[R]: Генерал %s: %s",PLAYER_NAME(playerid), result);
					case 15:  format(string, sizeof(string), "[R]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[R]: Подполковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[R]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[R]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[R]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[R]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[R]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[R]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[R]: Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[R]: Старшина %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[R]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[R]: Сержант %s: %s",  PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[R]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[R]: Ефрейтор %s: %s",  PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[R]: Рядовой %s: %s",  PLAYER_NAME(playerid), result);
				}
				SendRadioMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], TEAM_BLUE_COLOR, string);
				SetPlayerChatBubble(playerid,"достал(а) рацию",CPURPLE,20.0,10000);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		case F_MEDICS:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 9:  format(string, sizeof(string), "[R]: Глав. Врач %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[R]: Зам.глав врача %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[R]: Хирург %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[R]: Психолог %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[R]: Доктор %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[R]: Спасатель %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[R]: Мед.брат %s: %s. ",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[R]: Санитар %s: %s. ",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[R]: Интерн %s: %s",PLAYER_NAME(playerid), result);
				}
				SendRadioMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], TEAM_BLUE_COLOR, string);
				SetPlayerChatBubble(playerid,"достал(а) рацию",CPURPLE,20.0,10000);
				g_FloodDelay[playerid] = gettime() + 3;
				return 1;
			}
		default: SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}
	return true;
}

CMD:departments(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return	SendClientMessage(playerid, CGRADD, "Вы не уполномочены писать в департамент.");
	if(g_DepartmentChatDelay > 0) return SendClientMessage(playerid,CGRADD,"Сообщение можно отправить через %i секунд(ы)",g_DepartmentChatDelay);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/d)epartments [текст]");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 11:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 8:  format(string, sizeof(string), "[Автошкола]: Управляющий %s: %s",PLAYER_NAME(playerid),result);
					case 7:  format(string, sizeof(string), "[Автошкола]: Директор %s: %s",PLAYER_NAME(playerid),result);
					case 6:  format(string, sizeof(string), "[Автошкола]: Старший менеджер %s: %s",PLAYER_NAME(playerid),result);
					case 5:  format(string, sizeof(string), "[Автошкола]: Мл. менеджер %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[Автошкола]: Координатор %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[Автошкола]: Инструктор %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[Автошкола]: Экзаменатор %s: %s",PLAYER_NAME(playerid),result);
					case 1:  format(string, sizeof(string), "[Автошкола]: Стажёр %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 1:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 15:  format(string, sizeof(string), "[LSPD]: Шериф %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[LSPD]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[LSPD]: Подполковник %s: %s.",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[LSPD]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[LSPD]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[LSPD]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[LSPD]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[LSPD]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid),result);
					case 7:  format(string, sizeof(string), "[LSPD]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 6:  format(string, sizeof(string), "[LSPD]: Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 5:  format(string, sizeof(string), "[LSPD]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[LSPD]: Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[LSPD]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[LSPD]: Офицер %s: %s",PLAYER_NAME(playerid),result);
					case 1:  format(string, sizeof(string), "[LSPD]: Кадет %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 10:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 15:  format(string, sizeof(string), "[SFPD]: Шериф %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[SFPD]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[SFPD]: Подполковник %s: %s.",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[SFPD]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[SFPD]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[SFPD]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string,  sizeof(string), "[SFPD]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[SFPD]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid),result);
					case 7:  format(string, sizeof(string), "[SFPD]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 6:  format(string, sizeof(string), "[SFPD]: Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 5:  format(string,  sizeof(string), "[SFPD]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[SFPD]: Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[SFPD]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[SFPD]: Офицер %s: %s",PLAYER_NAME(playerid),result);
					case 1:  format(string, sizeof(string), "[SFPD]: Кадет %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case F_MEDICS:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 9:  format(string, sizeof(string), "[МЧС]: Глав. Врач %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[МЧС]: Зам.глав врача %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[МЧС]: Хирург %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[МЧС]: Психолог %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[МЧС]: Доктор %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[МЧС]: Спасатель %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[МЧС]: Мед.брат %s: %s. ",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[МЧС]: Санитар %s: %s. ",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[МЧС]: Интерн %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 21:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 15:  format(string, sizeof(string), "[LVPD]: Шериф %s: %s",PLAYER_NAME(playerid), result);
					case 14: format(string, sizeof(string), "[LVPD]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[LVPD]: Подполковник %s: %s.",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[LVPD]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[LVPD]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 10: format(string, sizeof(string), "[LVPD]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[LVPD]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[LVPD]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid),result);
					case 7:  format(string, sizeof(string), "[LVPD]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 6:  format(string, sizeof(string), "[LVPD]: Прапорщик %s: %s",PLAYER_NAME(playerid),result);
					case 5:  format(string, sizeof(string), "[LVPD]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[LVPD]: Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[LVPD]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[LVPD]: Офицер %s: %s",PLAYER_NAME(playerid),result);
					case 1:  format(string, sizeof(string), "[LVPD]: Кадет %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 2:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 10:  format(string, sizeof(string), "[ФБР]: Директор %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[ФБР]: Зам.Директора %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[ФБР]: Инспектор %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[ФБР]: Глава отдела CID %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[ФБР]: Глава отдела GNC %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[ФБР]: Агент отдела CID %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[ФБР]: Агент отдела GNC %s: %s",PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[ФБР]: Мл. Агент %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[ФБР]: Дежурный %s: %s",PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[ФБР]: Стажёр %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 3:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 16:  format(string, sizeof(string), "[ВМФ]: Генерал %s: %s",PLAYER_NAME(playerid), result);
					case 15:  format(string, sizeof(string), "[ВМФ]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[ВМФ]: Подполковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[ВМФ]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[ВМФ]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[ВМФ]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[ВМФ]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[ВМФ]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[ВМФ]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[ВМФ]: Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[ВМФ]: Старшина %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[ВМФ]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[ВМФ]: Сержант %s: %s",  PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[ВМФ]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[ВМФ]: Ефрейтор %s: %s",  PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[ВМФ]: Рядовой %s: %s",  PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 19:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 16:  format(string, sizeof(string), "[Армия ЛВ]: Генерал %s: %s",PLAYER_NAME(playerid), result);
					case 15:  format(string, sizeof(string), "[Армия ЛВ]: Полковник %s: %s",PLAYER_NAME(playerid), result);
					case 14:  format(string, sizeof(string), "[Армия ЛВ]: Подполковник %s: %s",PLAYER_NAME(playerid), result);
					case 13:  format(string, sizeof(string), "[Армия ЛВ]: Майор %s: %s",PLAYER_NAME(playerid), result);
					case 12:  format(string, sizeof(string), "[Армия ЛВ]: Капитан %s: %s",PLAYER_NAME(playerid), result);
					case 11:  format(string, sizeof(string), "[Армия ЛВ]: Ст. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 10:  format(string, sizeof(string), "[Армия ЛВ]: Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 9:  format(string, sizeof(string), "[Армия ЛВ]: Мл. Лейтенант %s: %s",PLAYER_NAME(playerid), result);
					case 8:  format(string, sizeof(string), "[Армия ЛВ]: Ст. Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 7:  format(string, sizeof(string), "[Армия ЛВ]: Прапорщик %s: %s",PLAYER_NAME(playerid), result);
					case 6:  format(string, sizeof(string), "[Армия ЛВ]: Старшина %s: %s",PLAYER_NAME(playerid), result);
					case 5:  format(string, sizeof(string), "[Армия ЛВ]: Ст. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 4:  format(string, sizeof(string), "[Армия ЛВ]: Сержант %s: %s",  PLAYER_NAME(playerid), result);
					case 3:  format(string, sizeof(string), "[Армия ЛВ]: Мл. Сержант %s: %s",PLAYER_NAME(playerid), result);
					case 2:  format(string, sizeof(string), "[Армия ЛВ]: Ефрейтор %s: %s",  PLAYER_NAME(playerid), result);
					case 1:  format(string, sizeof(string), "[Армия ЛВ]: Рядовой %s: %s",  PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		case 7:
			{
				if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 7: format(string, sizeof(string), "[Мэрия]: Губернатор %s: %s",PLAYER_NAME(playerid), result);
					case 6: format(string, sizeof(string), "[Мэрия]: Заместитель %s: %s",PLAYER_NAME(playerid), result);
					case 5: format(string, sizeof(string), "[Мэрия]: Член ФССП %s: %s",PLAYER_NAME(playerid), result);
					case 4: format(string, sizeof(string), "[Мэрия]: Начальник Охраны %s: %s",PLAYER_NAME(playerid), result);
					case 3: format(string, sizeof(string), "[Мэрия]: Охранник %s: %s",PLAYER_NAME(playerid), result);
					case 2: format(string, sizeof(string), "[Мэрия]: Адвокат %s: %s",PLAYER_NAME(playerid), result);
					case 1: format(string, sizeof(string), "[Мэрия]: Секретарь %s: %s",PLAYER_NAME(playerid), result);
				}
				SendTeamMessage(CALLDEPT, string);
				return g_DepartmentChatDelay = 30;
			}
		default: SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}
	return true;
}

CMD:chat(playerid, const params[]) // audit pawn.cmd
{
	if(!(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 2)) return 0;
	if (!g_AdminHearsAll[playerid])
	{
		g_AdminHearsAll[playerid] = 1;
		SendClientMessage(playerid, CGRADD, "Вы можете видеть чат");
	}
	else if (g_AdminHearsAll[playerid])
	{
		(g_AdminHearsAll[playerid] = 0);
		SendClientMessage(playerid, CGRADD, "Вы не можете видеть чат");
	}
	return true;
}

CMD:id(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	new text[30];
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /id [Ник / Часть ника]");
	SendClientMessage(playerid, -1, "Результаты поиска: %.100s",tmp);
	foreach (new i : Player)
	{
		if(strfind(PLAYER_NAME(i), tmp, true) != -1) //returns 4 (!= -1 because -1 would be 'not found')
		{
			if(g_AfkData[i][E_AFK_SECONDS] > 1) { text = "[AFK]"; }
			else { text = " "; }
			SendClientMessage(playerid, -1, "{24F04D}[%i] {FFFFFF}%s %s{FFFFFF}",i,PLAYER_NAME(i),text);
		}
	}
	return true;
}

CMD:b(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return	SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(params); i < textLength; i++)
		{
			if (params[i] >= '0' && params[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /b [текст]");
	new playerName[MAX_PLAYER_NAME+1];
	GetPlayerName(playerid, playerName, MAX_PLAYER_NAME);
	new pos;
	while((pos = strfind(playerName, "_", true)) != -1) for(new i = pos, j = pos + strlen("_"); i < j; i++)
	{
		playerName[i] = ' ';
	}
	format(string, sizeof(string), "%s[%i]: {FFFFFF}(( {C9BFC3}%s {FFFFFF}))",playerName,playerid, result);
	SendProximityMessage(10.0, playerid, string,-1,-1,-1,-1,-1);
	g_FloodDelay[playerid] = gettime() + 3;
	return true;
}

CMD:do(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	new result[64];
	sscanf(params, "S()[64]", result);
	if(IsIpAddress(result) || ContainsWebSite(result)) return MutePlayerForAdvert(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(params); i < textLength; i++)
		{
			if (params[i] >= '0' && params[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /do [действие]");
	format(string, sizeof(string), "%s (( %s ))", result, PLAYER_NAME(playerid));
	SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:try(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	new result[64];
	sscanf(params, "S()[64]", result);
	if(IsIpAddress(result) || ContainsWebSite(result)) return MutePlayerForAdvert(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3)
	{
		new count;
		for (new i, textLength = strlen(params); i < textLength; i++)
		{
			if (params[i] >= '0' && params[i] <= '9')
			{
				count++;
				if(count > 5) return true;
			}
		}
	}
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /try [действие]");
	new chance = random(50);
	if(chance < 25)
	{
		format(string, sizeof(string), "%s попытался(ась) %s | {F71414}Неудачно", PLAYER_NAME(playerid), result);
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	}
	else if(chance >= 25)
	{
		format(string, sizeof(string), "%s попытался(ась) %s | {54F714}Удачно", PLAYER_NAME(playerid), result);
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	}
	return true;
}

//------------------------------------------------------------------------------------------------------

//Public 30
public OnPlayerText(playerid, text[])
{
	new word = GetGreeting(text);
	if(word != GREET_NONE)
	{
		if(word != GREET_SALUTE)
		{
			if(g_FloodDelay[playerid] > gettime()) { SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD); return false; }
			if(ShakeHands(playerid)) return false;
		}
		if(!CallLocalFunction("OnPlayerGreet", "ii", playerid, word)) return false; // audit modules: gangs, army
	}
	if(TextEmote(playerid, text)) return false;
	if(!g_ChatEnabled) return true;
	SayText(playerid, text);
	return false;
}

stock CensorText(text[])
{
	for(new s; s<sizeof(g_SwearWords); s++)
	{
		new pos;
		while((pos = strfind(text,g_SwearWords[s],true)) != -1) for(new i = pos, j = pos + strlen(g_SwearWords[s]); i < j; i++)
		{
			text[i] = '*';
		}
	}
}

// Больше пяти цифр: похоже на номер или адрес
stock HasManyDigits(const text[])
{
	new count;
	for (new i, textLength = strlen(text); i < textLength; i++)
	{
		if (text[i] >= '0' && text[i] <= '9' && ++count > 5) return true;
	}
	return false;
}

stock GetGreeting(const text[])
{
	if(strcmp(text, "привет", true) == 0) return GREET_HELLO;
	if(strcmp(text, "здравия", true) == 0) return GREET_SALUTE;
	if(strcmp(text, "ку", true) == 0 || strcmp(text, "хай", true) == 0 || strcmp(text, "q", true) == 0) return GREET_OTHER;
	return GREET_NONE;
}

// Рукопожатие с ближайшим игроком своей организации
stock ShakeHands(playerid)
{
	new suspect = GetClosestPlayer(playerid);
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || GetPlayerState(suspect) != PLAYER_STATE_ONFOOT) return false;
	if(!IsPlayerNearPlayer(3.0, playerid, suspect) || g_PlayerInfo[playerid][E_PLAYER_FACTION] != g_PlayerInfo[suspect][E_PLAYER_FACTION]) return false;
	new string[80];
	format(string, sizeof(string), "%s пожал(а) руку %s'у", PLAYER_NAME(playerid), PLAYER_NAME(suspect));
	SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	ApplyAnimation(playerid,"GANGS","hndshkfa",4.0,false,false,false,false,0,SYNC_ALL);
	ApplyAnimation(suspect,"GANGS","hndshkfa",4.0,false,false,false,false,0,SYNC_ALL);
	g_FloodDelay[playerid] = gettime() + 5;
	return true;
}

// Действие от третьего лица: в чат рядом и над головой
stock PlayerEmote(playerid, const action[], Float:distance = 20.0)
{
	new string[100];
	format(string, sizeof(string), "%s %s", PLAYER_NAME(playerid), action);
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	SetPlayerChatBubble(playerid, action, CPURPLE, distance, 10000);
	return true;
}

// Смайлы. true - сообщение было смайлом
stock TextEmote(playerid, const text[])
{
	new bool:woman = (g_PlayerInfo[playerid][E_PLAYER_SEX] == 2);
	if(strcmp(text, "(", true) == 0) return (PlayerEmote(playerid, woman ? "расстроилась" : "расстроился"), true);
	if(strcmp(text, "((", true) == 0) return (PlayerEmote(playerid, woman ? "сильно расстроилась" : "сильно расстроился"), true);
	new smileText;
	if(strcmp(text, "xd", true) == 0 || strcmp(text, ":в", true) == 0) smileText = 1;
	else if(strcmp(text, "чВ", true) == 0 || strcmp(text, "хд", true) == 0 || strcmp(text, "xDD", true) == 0) smileText = 2;
	else if(strcmp(text, ")", true) == 0 || strcmp(text, "))", true) == 0) smileText = 3;
	else if(strcmp(text, ":D", true) == 0) smileText = 4;
	else return false;
	if(g_FloodDelay[playerid] > gettime()) { SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD); return true; }
	g_FloodDelay[playerid] = gettime() + 3;
	switch(smileText)
	{
		case 1: PlayerEmote(playerid, "смеётся", 30.0);
		case 2:
			{
				PlayerEmote(playerid, "валяется от смеха");
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsPlayerPlayingAnimation(playerid, "handscower")) return true;
				ApplyAnimation(playerid,"FINALE","FIN_Land_Die",4.1,false,true,true,true,1,SYNC_ALL);
				SetTimerEx("StandPlayerUp",800,false,"%i",playerid);
			}
		case 3: PlayerEmote(playerid, "улыбается");
		case 4: PlayerEmote(playerid, "хохочет во весь голос");
	}
	return true;
}

// Обычная речь: слышат игроки рядом
stock SayText(playerid, const text[])
{
	new string[156];
	if(g_Gagged[playerid] )
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid,"Мычит",CPURPLE,20.0,10000);
		return false;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] <= 2)
	{
		new sameChars;
		for (new i, textLength = strlen(text); i < textLength; i++)
		{
			if(g_LastChatText[playerid][i] == text[i]) sameChars++;
		}
		if(sameChars == strlen(text))
		{
			SendClientMessage(playerid,0xFF7979AA, MSG_DONT_FLOOD);
			return false;
		}
	}
	for(new s; s<sizeof(g_NonRpWords); s++)
	{
		if(strfind(text,g_NonRpWords[s],true) == -1) continue;
		format(string, sizeof(string), "/b %s", text);
		PC_EmulateCommand(playerid,string);
		return false;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3 && HasManyDigits(text)) return false;
	strmid(g_LastChatText[playerid],text,0,144,145);
	format(string, sizeof(string), "- %s: %s",PLAYER_NAME(playerid), text);
	SetPlayerChatBubble(playerid, text, CBLUEE, 20.0, 10000);
	SendProximityMessage(20.0, playerid, string,CFADE1,CFADE2,CFADE3,CFADE4,CFADE5);
	g_FloodDelay[playerid] = gettime() + 3;
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(IsPlayerPlayingAnimation(playerid, "handscower")) return false;
		if(IsPlayerPlayingAnimation(playerid, "crry_prtial")) return false;
		if(g_DrugWithdrawal[playerid]) return false;
		if(g_AnimActive[playerid]) return false;
		if(g_CarryingOre[playerid]) return false;
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 12: ApplyAnimation(playerid,"GANGS","prtial_gngtlkH",4.1,false,true,true,true,1,SYNC_ALL);
			case 15: ApplyAnimation(playerid,"GANGS","prtial_gngtlkG",4.1,false,true,true,true,1,SYNC_ALL);
			case 17: ApplyAnimation(playerid,"GANGS","prtial_gngtlkB",4.1,false,true,true,true,1,SYNC_ALL);
			case 18,13: ApplyAnimation(playerid,"GANGS","prtial_gngtlkF",4.1,false,true,true,true,1,SYNC_ALL);
			default: ApplyAnimation(playerid,"PED","IDLE_CHAT",4.1,false,true,true,true,1,SYNC_ALL);
		}
		new animSeconds = strlen(text);
		SetTimerEx("ClearPlayerAnimation", 130*animSeconds, false, "i", playerid);
	}
	return true;
}

//Public 34
public OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)//Клик меню
{
	if(!IsPlayerConnected(playerid)) return true;
#if defined SRL_DEBUG_CALLBACKS // audit perf: per-event console output only in debug builds
	printf("OnPlayerClickPlayer Name: %s.",PLAYER_NAME(playerid));
#endif
	if(g_IsLoggedIn[playerid] != true) return true;
	if(g_IsLoggedIn[clickedplayerid] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	new string[50];
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION]==F_INSTRUCTORS )
	{
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid,CGRADD,"Вам нужно начать рабочий день в автошколе");
		Dialog_Show(playerid, Dialog:InstructorMenu);
		g_SelectedPlayer[playerid] = clickedplayerid;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]>= 2 && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
	{
		format(string, sizeof(string), "/getstats %i", clickedplayerid);
		PC_EmulateCommand(playerid,string);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK] ==true)
	{
		format(string, sizeof(string), "/number %i", clickedplayerid);
		PC_EmulateCommand(playerid,string);
	}
	return true;
}

//Public 49
public ContainsIpAddress(playerid,const string[])
{
	new isInNumber=false;
	new stringBegin;
	new ipDigits=0;
	for (new i=0, textLength = strlen(string); i < textLength; i++)
	{
		if(string[i]<='9' && string[i]>='0')
		{
			if(!isInNumber)
			{
				isInNumber=true;
				stringBegin=i;
				if(i==strlen(string)-1)
				{
					ipDigits++;
					if(ipDigits>3)
						return true;
				}
			}
			else
			{
				if(i==strlen(string)-1)
				{
					new numberText[256];
					new number;
					for(new j=stringBegin; j<i+1; j++)
						numberText[j-stringBegin]=string[j];
					numberText[i-stringBegin+1]=0;
					number=strval(numberText);
					if(number>=0 && number<256)
					{
						ipDigits++;
						if(ipDigits>3)
							return true;
					}
				}
			}
		}
		else
		{
			if(isInNumber)
			{
				isInNumber=false;
				new numberText[256];
				new number;
				for(new j=stringBegin; j<i; j++)
					numberText[j-stringBegin]=string[j];
				numberText[i-stringBegin]=0;
				number=strval(numberText);
				if(number>=0 && number<256)
				{
					ipDigits++;
					if(ipDigits>3)
						return true;
				}
				else
					ipDigits=0;
			}
		}
	}
	return false;
}

stock ContainsWebSite(const string[])
{
	for(new i = 0;i<sizeof(g_WebSites);i++)
	{
		if(strfind(string,g_WebSites[i],true) != -1)
		{
			return true;
		}
	}
	return false;
}

stock IsIpAddress(const line[])
{
	//new stringi[256];
	for(new ipParts[4]; ipParts[0] != strlen(line)+1; ipParts[0]++)
	{
		switch(line[ipParts[0]])
		{
			case '.', ' ', ':', ',', '*', '/', ';', '\\', '|' : continue;
			case '0' .. '9': ipParts[1]++;
		}
		if(ipParts[1] == 1){ ipParts[2] = ipParts[0];}
		if(ipParts[1] >= 8)
		{
			new ipText[16];
			new octets[4][4];
			ipParts[3] = ipParts[0]+8;
			strmid(ipText,line,ipParts[2],ipParts[3],16);
			for(new i =strlen(ipText);i>8;i--)
			{
				switch(ipText[i])
				{
					case '0' .. '9','.', ' ', ':', ',', '*', '/', ';', '\\', '|': continue;
					default: ipText[i] =0;
				}
			}
			for(new i =0;i<sizeof(g_IpDelimiters);i++)
			{
				SplitString(ipText,octets,g_IpDelimiters[i]);
				if(strlen(octets[0]) == 1 ||strlen(octets[1]) == 1 ||strlen(octets[2]) == 1 ||strlen(octets[3]) == 1)
				{
					continue;
				}
				if(strlen(octets[0]) >3 ||strlen(octets[1]) >3 ||strlen(octets[2]) >3)
				{
					continue;
				}
				else return true;
			}
		}
	}
	return false;
}

stock MutePlayerForAdvert(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] > 2) return SendClientMessage(playerid, CORANGE, "Ваше сообщение похоже на рекламу, отправка невозможна");
	new string[50];
	format(string, sizeof(string), "%s[%i] получил(а) бан чата на 3 часа", PLAYER_NAME(playerid), playerid);
	SendAdminMessage(CORANGE,string,1);
	g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] = 10800;
	g_PlayerInfo[playerid][E_PLAYER_MUTED] = true;
	SendClientMessage(playerid, CORANGE, "Вы получили бан чата на 3 часа.");
	SendClientMessage(playerid, CORANGE, "Если вы считаете, что получили его ошибочно, свяжитесь с администрацией /menu - Сообщение администрации.");
	return true;
}

stock SendOocMessage(color,const string[])
{
	foreach (new i : Player)
	{
		if(g_IsLoggedIn[i] == false) continue;
		SendClientMessage(i, color, string);
	}
	return true;
}
