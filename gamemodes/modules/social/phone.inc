/*
	SRL - social/phone
	Телефон
*/
#if defined _srl_social_phone_included
	#endinput
#endif
#define _srl_social_phone_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_PhoneDisabled[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_PhoneDisabled[playerid] = false;
	return 1;
}

// ----- данные модуля -----
new g_CallTariff = 2;

// ----- события -----
hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_PhonePartner[playerid] != NO_CALL)
	{
		if(g_PhonePartner[playerid] != NO_CALL)
		{
			SendClientMessage(g_PhonePartner[playerid],  CGRADD, "Разговор завершен. Произошёл обрыв связи.");
			g_CallTime[g_PhonePartner[playerid]] = 0;
			g_CallTime[playerid] = 0;
			StopPhoneAnimation(playerid);
			StopPhoneAnimation(g_PhonePartner[playerid]);
			g_PhonePartner[g_PhonePartner[playerid]] = NO_CALL;
		}
		g_PhonePartner[playerid] = NO_CALL;
		g_CallTime[playerid] = 0;
	}
	return 1;
}

hook OnPlayerText(playerid, text[])
{
	new partnerId = g_PhonePartner[playerid];
	if(partnerId == NO_CALL) return 1;
	if(g_FloodDelay[playerid] > gettime()) return (SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD), Y_HOOKS_BREAK_RETURN_0);
	new string[156];
	format(string, sizeof(string), "[Телефон] - %s: %s", PLAYER_NAME(playerid), text);
	SendProximityMessage(20.0, playerid, string,CFADE1,CFADE2,CFADE3,CFADE4,CFADE5);
	g_FloodDelay[playerid] = gettime() + 3;
	if(!IsPlayerConnected(partnerId)) return 1;
	if(g_PhonePartner[partnerId] == playerid) { SendClientMessage(partnerId, CYELLOW,string); }
	else { SendClientMessage(playerid, CGRADD,"На второй линии ни кого нет"); }
	return Y_HOOKS_BREAK_RETURN_0;
}

// Оплата разговора посекундно, повтор звонка раз в 10 секунд, пока не ответят
hook OnPlayerSecond(playerid)
{
	if(g_CallTime[playerid] <= 0) return 1;
	g_CallTime[playerid] ++;
	new partnerId = g_PhonePartner[playerid];
	if(partnerId == NO_CALL) return 1; // audit timer: the phone is ringing, Mobile[NO_CALL] stopped the whole server timer
	if(g_PhonePartner[partnerId] == playerid) { g_CallCost[playerid] += g_CallTariff; }
	else if(g_PhonePartner[partnerId] == NO_CALL && g_CallTime[playerid] == 10)
	{
		g_CallTime[playerid] = 1;
		if(!IsPlayerConnected(partnerId)) return 1;
		new string[60];
		PlayerPlaySound(partnerId, 20600, 0.0, 0.0, 0.0);
		format(string, sizeof(string), "У %s звонит мобильник", PLAYER_NAME(partnerId));
		SendProximityMessage(20.0, partnerId, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	}
	return 1;
}

alias:sms("txt")
alias:pickup("p")
alias:hangup("h")

CMD:togphone(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 || g_PlayerInfo[playerid][E_PLAYER_LEADER] >= 1 || g_PlayerInfo[playerid][E_PLAYER_VIP] >=1)
	{
		if(!s_PhoneDisabled[playerid])
		{
			s_PhoneDisabled[playerid] = true;
			SetPlayerChatBubble(playerid,"выключил(a) телефон",CPURPLE,20.0,10000);
			SendClientMessage(playerid, CBLUEE, "Вы выключили свой телефон");
		}
		else
		{
			s_PhoneDisabled[playerid] = false;
			SetPlayerChatBubble(playerid,"включил(a) телефон",CPURPLE,20.0,10000);
			SendClientMessage(playerid, CBLUEE, "Вы включили свой телефон");
		}
	}
	else return SendClientMessage(playerid, CGRADD, "Вы не админ / лидер / VIP");
	return 1;
}

CMD:sms(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(g_PhonePartner[playerid] != NO_CALL) return	SendClientMessage(playerid, CGRADD, "Вы говорите по телефону. Невозможно отправить смс");
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sms [тел. номер / ID] [текст]");
	if(s_PhoneDisabled[playerid]) return	SendClientMessage(playerid, CGRADD, "Ваш телефон выключен, включите его.");
	if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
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
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sms [тел. номер / ID] [текст]");
	// первым словом может быть номер телефона, ID или часть ника
	new phoneNumber;
	if(sscanf(params, "i{s[128]}", phoneNumber)) phoneNumber = 0;
	if(phoneNumber == 11555)
	{
		if(g_NewsCallState == 0) return SendClientMessage(playerid, CGRADD, "Приём звонков / СМС отключен");
		new textLength = strlen(result);
		if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] < g_NewsCallPrice*textLength) return SendClientMessage(playerid, CGRADD, "На счету вашего телефона недостаточно средств для отправки СМС");
		format(string, sizeof(string), "[SA News]: » SMS: %s. От: %s[%i]",(result),PLAYER_NAME(playerid), playerid);
		SendFactionMessage(9, 0x00C161AA, string);
		SendClientMessage(playerid,  CYELLOW, "« SMS: %s. Получатель: SA News",(result));
		g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] -= g_NewsCallPrice*textLength;
		g_FactionBank[1] += g_NewsCallPrice*textLength;
		ShowMoneyChange(playerid, -g_NewsCallPrice*textLength);
		format(string, sizeof(string), "%s отправляет смс сообщение",PLAYER_NAME(playerid));
		SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	foreach (new i : Player)
	{
		if(phoneNumber != 0 && g_PlayerInfo[i][E_PLAYER_PHONE_NUMBER] == phoneNumber)
		{
			if(g_IsLoggedIn[i] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			if(s_PhoneDisabled[i]) return SendClientMessage(playerid, CGRADD, "Телефон абонента выключен");
			format(string, sizeof(string), "%s получил(а) смс сообщение", PLAYER_NAME(i));
			SendProximityMessage(5.0, i, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			SendClientMessage(i, CYELLOW, "» SMS от %s: %s Тел. номер: %i",PLAYER_NAME(playerid),(result),g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER]);
			format(string, sizeof(string), "%s отправляет смс сообщение",PLAYER_NAME(playerid));
			SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			SendClientMessage(playerid,  CYELLOW, "« SMS: %s. Получатель: %s Тел. номер: %i",(result),PLAYER_NAME(i),g_PlayerInfo[i][E_PLAYER_PHONE_NUMBER]);
			PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
			SendClientMessage(playerid,  -1, "Сообщение доставлено");
			g_FloodDelay[playerid] = gettime() + 2;
			return true;
		}
	}
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, "Извините, номер не существует или игрок не в сети.");
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(s_PhoneDisabled[targetId]) return SendClientMessage(playerid, CGRADD, "Телефон абонента выключен");
	if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] <=0) return SendClientMessage(playerid, CGRADD, "На счету вашего телефона недостаточно средств для отправки СМС");
	SendClientMessage(playerid,  CYELLOW2, "ЛС к %s[%i]: (( %s ))",PLAYER_NAME(targetId),targetId,(result));
	SendClientMessage(targetId, CYELLOW2, "ЛС от %s[%i]: (( %s ))",PLAYER_NAME(playerid),playerid,(result));
	g_FloodDelay[playerid] = gettime() + 2;
	g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] -=50;
	return true;
}

CMD:call(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] <= 0) return SendClientMessage(playerid, CGRADD, "Сумма на вашем счету недостаточна для совершения звонка");
	if(g_InterviewState[playerid] != NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вы в прямом эфире, звонок невозможен");
	if(g_OnAirState[playerid] != 255) return SendClientMessage(playerid, CGRADD, "Вы в прямом эфире, звонок невозможен");
	new phoneNumber;
	if(sscanf(params, "i", phoneNumber)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /call [номер]");
	format(string, sizeof(string), "%s достаёт мобильник", PLAYER_NAME(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	if(phoneNumber == g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER])
	{
		SendClientMessage(playerid, CGRADD, "Вы попытались позвонить на свой номер");
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:13);
		return true;
	}
	if(phoneNumber == 11555)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] < g_NewsCallPrice) return SendClientMessage(playerid, CGRADD, "Сумма на вашем счету недостаточна для совершения звонка");
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, "Приём звонков принимается со 2 уровня");
		if(g_CallState[playerid] == 9) return SendClientMessage(playerid, CGRADD, "Вы уже звоните в студию");
		if(g_NewsLineBusy !=false) return	SendClientMessage(playerid, CGRADD, "Извините, линия занята");
		if(g_NewsCallState == 0) return SendClientMessage(playerid, CGRADD, "Приём звонков и SMS отключен");
		format(string, sizeof(string), "[SA News]: Входящий вызов от %s. Чтобы принять звонок введите: {FFFFFF}: /ether [%i]", PLAYER_NAME(playerid),playerid);
		SendFactionMessage(9, 0x00C161AA, string);
		SendClientMessage(playerid, CYELLOW, "Исходящий вызов: SA News");
		SendClientMessage(playerid, CBLUEE, "- Чтобы завершить звонок, введите: {FFFFFF}/h.");
		StartPhoneAnimation(playerid);
		g_CallState[playerid] = 9;
		PlayerPlaySound(playerid, 3600, 0.0, 0.0, 0.0);
		return true;
	}
	if(g_PhonePartner[playerid] != NO_CALL) return	SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону ");
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_PHONE_NUMBER] == phoneNumber && phoneNumber != 0)
		{
			targetId = i;
			if(GetPlayerState(targetId) != PLAYER_STATE_ONFOOT && GetPlayerState(targetId) != PLAYER_STATE_DRIVER && GetPlayerState(targetId) != PLAYER_STATE_PASSENGER) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			if(s_PhoneDisabled[targetId]) return SendClientMessage(playerid, CGRADD, "Телефон абонента выключен, или находится вне зоны доступа сети");
			g_PhonePartner[playerid] = targetId; //caller connecting
			if(IsPlayerConnected(targetId))
			{
				if(targetId != INVALID_PLAYER_ID)
				{
					if (g_PhonePartner[targetId] == NO_CALL)
					{
						format(string, sizeof(string), "У %s звонит мобильник", PLAYER_NAME(targetId));
						SendProximityMessage(30.0, i, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
						SendClientMessage(targetId, CYELLOW, "Входящий вызов от: %s. Тел. номер: %i",PLAYER_NAME(playerid),g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER]);
						SendClientMessage(targetId, CBLUEE, "- Чтобы ответить на звонок, введите: {FFFFFF}/p.");
						PlayerPlaySound(targetId, 20600, 0.0, 0.0, 0.0);
						SendClientMessage(playerid, CYELLOW, "Исходящий вызов: %s. Тел. номер: %i",PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_PHONE_NUMBER]);
						SendClientMessage(playerid, CBLUEE, "- Чтобы завершить звонок, введите: {FFFFFF}/h.");
						StartPhoneAnimation(playerid);
						g_CallTime[playerid] = 1;
						g_CallTime[targetId] = 1;
						return true;
					}
				}
			}
		}
	}
	g_PhonePartner[playerid] = NO_CALL;
	SendClientMessage(playerid, CGRADD, "Извините, номер не существует или набран не правильно.");
	StopPhoneAnimation(playerid);
	return true;
}

CMD:pickup(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(g_PhonePartner[playerid] != NO_CALL) return	SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону.");
	if(g_InterviewState[playerid] == 1) return	SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону.");
	foreach (new i : Player)
	{
		if(g_PhonePartner[i] == playerid)
		{
			g_PhonePartner[playerid] = i; //caller connecting
			SendClientMessage(i,  CBLUEE, "%s поднял(а) трубку телефона",PLAYER_NAME(playerid));
			StartPhoneAnimation(playerid);
			format(string, sizeof(string), "%s ответил(а) на звонок",PLAYER_NAME(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
		}

	}
	return true;
}

CMD:hangup(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_InterviewState[playerid] == 1)
	{
		StopPhoneAnimation(playerid);
		format(string, sizeof(string), "[SA News]: %s повесил(а) трубку",PLAYER_NAME(playerid));
		SendFactionMessage(9, 0x00C161AA, string);
		g_NewsLineBusy = false;
		g_InterviewState[playerid] = NO_TARGET;
		g_CallState[playerid] = 0;
		g_InNewsCall[playerid] = false;
		if(g_NewsCallTime[playerid] != 0)
		{
			g_NewsCallTime[playerid] = 0;
			ShowMoneyChange(playerid, -g_CallCost[playerid]);
		}
		return true;
	}
	if(g_CallState[playerid] == 9)
	{
		g_CallState[playerid] = 0;
		StopPhoneAnimation(playerid);
		return true;
	}
	new caller = g_PhonePartner[playerid];
	if(caller == NO_TARGET) return SendClientMessage(playerid,  CGRADD, "Вам никто не звонил");
	SendClientMessage(caller,  CBLUEE, "%s положил(а) трубку",PLAYER_NAME(playerid));
	StopPhoneAnimation(caller);
	StopPhoneAnimation(playerid);
	//--------------------------------------
	ShowMoneyChange(caller, -g_CallCost[caller]);
	ShowMoneyChange(playerid, -g_CallCost[playerid]);
	g_PhonePartner[playerid] = NO_CALL;
	g_PhonePartner[caller] = NO_CALL;
	g_CallTime[playerid] = 0;
	g_CallTime[caller] = 0;
	return true;
}

stock StartPhoneAnimation(playerid)
{
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
	SetPlayerAttachedObject(playerid, 4, 330, 6);
	// 4 = attachment slot, 330 = cellphone model, 6 = right hand
	return true;
}

stock StopPhoneAnimation(playerid)
{
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObject(playerid, 4);
	return true;
}
