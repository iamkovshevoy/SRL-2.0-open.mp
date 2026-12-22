/*
	SRL - faction/news
	Новости: эфиры и объявления
*/
#if defined _srl_faction_news_included
	#endinput
#endif
#define _srl_faction_news_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_AdvertId[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_AdvertId[playerid] = 0;
	return 1;
}

// ----- данные модуля -----
new g_AdvertDelay = 0;
new g_AdvertCount;
enum e_ADVERT_DATA
{
	E_ADVERT_PHONE,
	E_ADVERT_TEXT[128],
	E_ADVERT_NAME[MAX_PLAYER_NAME]
};
new g_AdvertInfo[30][e_ADVERT_DATA];

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_NewsPickup[0])
	{
		SetPlayerVirtualWorld(playerid,1);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,1000.7120,1000.7621,1999.7999);
		SetPlayerFacingAngle(playerid, 273.4565);
		return true;
	}
	else if(pickupid == g_NewsPickup[1])// СФ НЬБЗ выход на улицу
	{
		if(g_OnAirState[playerid] != 255)
		{
			SendClientMessage(playerid, CBLUEE, "Вы вышли из прямого эфира");
			g_OnAirState[playerid] = 255;
		}
		if(g_InterviewState[playerid] != NO_TARGET)
		{
			SendClientMessage(playerid, CBLUEE, "Интервъю завершено");
			g_InterviewState[playerid] = NO_TARGET;
		}
		SetPlayerVirtualWorld(playerid,0);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,644.8732,-1361.3556,13.5920);
		SetPlayerFacingAngle(playerid, 92.7808);
		return true;
	}
	return 1;
}

hook OnPlayerOnFoot(playerid)
{
	if(g_InterviewState[playerid] == 2)
	{
		SendClientMessage(playerid, CBLUEE, "Прямой эфир завершен.");
		SendClientMessage(g_InterviewState[playerid], CBLUEE, "Прямой эфир завершен.");
		TogglePlayerControllable(playerid, true);
		TogglePlayerControllable(g_InterviewState[playerid], true);
		g_InterviewState[g_InterviewState[playerid]] = NO_TARGET;
		g_InterviewState[playerid] = NO_TARGET;
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//------------------------------------[CNN Cars]--------------------------------
	if(enteredVehicle >= g_NewsVehicles[0] && enteredVehicle <= g_NewsVehicles[5])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_SF_NEWS) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в SA News, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(g_InNewsCall[playerid] == true) { g_NewsLineBusy = false; }
	return 1;
}

hook OnSpawnPlace(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SF_NEWS) return 1;
	SpawnPlayerAt(playerid, 997.5317,1005.2097,1999.7999, 269.7198, 0, 1);
	return Y_HOOKS_BREAK_RETURN_0;
}

// Кто в прямом эфире, того слышит весь сервер
hook OnPlayerText(playerid, text[])
{
	new string[156];
	if(g_InterviewState[playerid] == 1)
	{
		format(string, sizeof(string), "< Новости > Тел. %s: %s", PLAYER_NAME(playerid), text);
		SendOocMessage(0x00B000AA, string);
		format(string, sizeof(string), "[Телефон] - %s: %s",PLAYER_NAME(playerid), text);
		SendProximityMessage(20.0, playerid, string,CFADE1,CFADE2,CFADE3,CFADE4,CFADE5);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	if(g_InterviewState[playerid] == 2)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3 && HasManyDigits(text)) return Y_HOOKS_BREAK_RETURN_0;
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_SF_NEWS) format(string, sizeof(string), "< Новости > Ведущий %s: %s", PLAYER_NAME(playerid), text);
		else format(string, sizeof(string), "< Новости > Гость %s: %s", PLAYER_NAME(playerid), text);
	}
	else if(g_OnAirState[playerid] != 255 && !IsPlayerConnected(g_PhonePartner[playerid])) // во время звонка говорит в телефон
	{
		format(string, sizeof(string), "< Новости > %s: %s",PLAYER_NAME(playerid), text);
	}
	else return 1;
	SendOocMessage(0x00B000AA, string);
	SetPlayerChatBubble(playerid, "[В эфире новостей]", CYELLOW, 15.0, 1200);
	return Y_HOOKS_BREAK_RETURN_0;
}

hook OnPlayerSecond(playerid)
{
	if(g_NewsCallTime[playerid] < 1) return 1;
	g_NewsCallTime[playerid] ++;
	if(g_NewsCallTime[playerid] == 60) // минута разговора со студией
	{
		if(g_InNewsCall[playerid] == true)
		{
			g_FactionBank[1] += g_NewsCallPrice;
			g_CallCost[playerid] += g_NewsCallPrice;
		}
		g_NewsCallTime[playerid] = 1;
	}
	return 1;
}

hook OnSecond(hour, minute, second)
{
	static advertTick;
	if(g_AdvertDelay > 0) { g_AdvertDelay -=1; }
	if(++advertTick >= 600) // подсказки раз в 10 минут
	{
		advertTick = 0;
		SendServerTips();
	}
	return 1;
}

alias:advertise("ad")

DialogResponse:NewsAdPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:NewsAdPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 300) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 300");
	SendClientMessage(playerid, CBLUEE,  "Вы установили стоимость символа в объявлениях, в размере $%i", amount);
	g_NewsAdvertPrice = amount;
	return true;
}

DialogResponse:InterviewStart(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	if(!strlen(inputtext))return  Dialog_Open(playerid, Dialog:InterviewStart, DIALOG_STYLE_INPUT, "{30C3F0}Начать интервъю:", MSG_ENTER_PLAYER_ID, BUTTON_NEXT, BUTTON_HIDE);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return  SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
	if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return  SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerInRangeOfPoint(targetId, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Данный игрок не в студии");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, "Вы не можете брать интервъю у себя."); return true; }
	if(g_InterviewState[targetId] == 2) return  SendClientMessage(playerid, CGRADD, "Данный игрок уже даёт интервъю");
	SendClientMessage(playerid, CBLUEE,  "Вы предложили %s дать интервъю", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CBLUEE, "%s предлагает вам дать интервъю",PLAYER_NAME(playerid));
	Dialog_Show(targetId, Dialog:InterviewInfo); g_InterviewOffer[targetId][0] = playerid;
	return true;
}

DialogCreate:InterviewStop(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewStop, DIALOG_STYLE_INPUT, "{30C3F0}Прекратить интервъю:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_NEXT, BUTTON_HIDE);
}

DialogResponse:InterviewStop(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	if(!strlen(inputtext))return  Dialog_Show(playerid, Dialog:InterviewStop);
	new targetId = strval(inputtext);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return  SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы находитесь не в студии.");
	if(g_InterviewState[targetId] == NO_TARGET)  return	SendClientMessage(playerid, CGRADD, "Данный игрок не даёт интервъю в данный момент");
	SendClientMessage(playerid, CBLUEE,  "Вы завершили интервъю с %s", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CBLUEE, "Репортёр %s завершил с вами интервъю", PLAYER_NAME(playerid));
	g_InterviewOffer[targetId][0] = NO_TARGET;
	g_InterviewState[targetId] = NO_TARGET;
	g_InterviewState[playerid] = NO_TARGET;
	g_InterviewOffer[playerid][0] = NO_TARGET;
	return true;
}

DialogCreate:InterviewInfo(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewInfo, DIALOG_STYLE_MSGBOX, "{30C3F0}Интервъю:",
		"{FFFFFF}Репортёр хочет взять у вас интервъю.\nВы согласны дать интервъю?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:InterviewInfo(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return g_InterviewOffer[playerid][0] = NO_TARGET;
	callcmd::use(playerid, "livesf");
	return true;
}

DialogResponse:NewsMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[400];
	new vehicleId = GetPlayerVehicleID(playerid);
	if(!response) return true;
	switch(listitem)
	{
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
				if(g_NewsCallState == 0) return SendClientMessage(playerid, CGRADD, "Приём не начинался");
				switch(g_PlayerInfo[playerid][E_PLAYER_SEX])
				{
					case 1: format(string, sizeof(string), "[SA News]: %s завершил приём звонков от слушателей", PLAYER_NAME(playerid));
					case 2: format(string, sizeof(string), "[SA News]: %s завершила приём звонков от слушателей", PLAYER_NAME(playerid));
				}
				SendFactionMessage(9,CBLUEE, string);
				g_NewsCallState = 0;
				return true;
			}
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
				if(g_NewsCallState == 1) return SendClientMessage(playerid, CGRADD, "Приём уже начат");
				switch(g_PlayerInfo[playerid][E_PLAYER_SEX])
				{
					case 1: format(string, sizeof(string), "[SA News]: %s начал приём звонков от слушателей", PLAYER_NAME(playerid));
					case 2: format(string, sizeof(string), "[SA News]: %s начала приём звонков от слушателей", PLAYER_NAME(playerid));
				}
				SendFactionMessage(9,CBLUEE, string);
				g_NewsCallState = 1;
				return true;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
				if(vehicleId >= g_NewsVehicles[0] && vehicleId <= g_NewsVehicles[5] || IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
				{
					if(g_OnAirState[playerid] != NO_TARGET)
					{
						g_OnAirState[playerid] = NO_TARGET;
						format(string, sizeof(string), "[SA News]: %s вошёл в прямой эфир", PLAYER_NAME(playerid));
						SendFactionMessage(9,CBLUEE, string);
						return true;
					}
					else return SendClientMessage(playerid, CGRADD, "Вы уже в эфире.");
				}
				else  return SendClientMessage(playerid, CGRADD, "Вы не в машине / студии.");
			}
		case 3:
			{
				if(g_OnAirState[playerid] != 255)
				{
					g_OnAirState[playerid] = 255;
					format(string, sizeof(string), "[SA News]: %s вышел из прямого эфира", PLAYER_NAME(playerid));
					SendFactionMessage(9,CBLUEE, string);
					return true;
				}
				else return SendClientMessage(playerid, CGRADD, "Вы не в эфире");
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEADER] !=F_SF_NEWS) return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);
				Dialog_Show(playerid, Dialog:NewsPriceMenu);///11555
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
				if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");
				Dialog_Open(playerid, Dialog:InterviewStart, DIALOG_STYLE_INPUT, "{30C3F0}Взять интервъю у игрока:", MSG_ENTER_PLAYER_ID, BUTTON_NEXT, BUTTON_HIDE);
			}
		case 6:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
				if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");
				Dialog_Show(playerid, Dialog:InterviewStop);
			}
		case 7: ShowAdvertList(playerid);
		case 8:
			{
				format(string, sizeof(string), "{FFFFFF}Информация:\n{FFFFFF}Цена за звонки и СМС: {27F21F}$%i.\n{FFFFFF}Цена за символ в объявлениях: {27F21F}$%i\n\nРасчёт:\n{FFFFFF}- Стоимость звонка в студию составляет {27F21F}$%i\n{FFFFFF}за одну минуту разговора\n{FFFFFF}- За один символ в СМС вы заплатите {27F21F}$%i", g_NewsCallPrice, g_NewsAdvertPrice,g_NewsCallPrice,g_NewsCallPrice);
				Dialog_Message(playerid, "{30C3F0}INFO:", string, BUTTON_OK);
			}
	}
	return true;
}

DialogCreate:NewsPriceMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:NewsPriceMenu, DIALOG_STYLE_LIST, "{30C3F0}Новостное меню:",
		" [ 0 ] Установить цену за звонки / смс\n [ 1 ] Установить цену за объявления\n [ 2 ] Проверить банк новостей\n [ 3 ] Снять деньги с банка новостей",
		"Enter", BUTTON_BACK);
}

DialogResponse:NewsPriceMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	switch(listitem)
	{
		case 0: Dialog_Open(playerid, Dialog:NewsCallPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 1: Dialog_Open(playerid, Dialog:NewsAdPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 2: SendClientMessage(playerid, CBLUEE, "В банке SA News: $%i",g_FactionBank[1] );
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 9) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
				Dialog_Show(playerid, Dialog:NewsTakeMoney);
			}
	}
	return true;
}

DialogResponse:NewsCallPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	if(!strlen(inputtext))return  Dialog_Open(playerid, Dialog:NewsCallPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 2000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 2000");
	SendClientMessage(playerid, CBLUEE,  "Вы установили стоимость за символ СМС и минуту разговора в размере $%i", amount);
	g_NewsCallPrice = amount;
	return true;
}

DialogCreate:NewsTakeMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:NewsTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Снять деньги:",
		MSG_ENTER_SUM,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:NewsTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::n(playerid, "");
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:NewsTakeMoney);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	if( g_FactionBank[1] < amount) return SendClientMessage(playerid,CGRADD,"В банке новостей нет столько денег");
	SendClientMessage(playerid,CBLUEE,"Вы взяли из банка новостей: $%i",amount);
	g_FactionBank[1] -=amount;
	GivePlayerMoneyAC(playerid,amount);
	return true;
}

DialogResponse:AdvertDesk(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	s_AdvertId[playerid] = 0;
	s_AdvertId[playerid] = listitem+1;
	Dialog_Show(playerid, Dialog:AdvertList);
	return true;
}

DialogCreate:AdvertList(playerid)
{
	return Dialog_Open(playerid, Dialog:AdvertList, DIALOG_STYLE_LIST, "Объявления",
		"- Прочитать объявление\n- Редактировать объявление\n- Удалить объявление\n- Отправить объявление\n- Отправить администрации",
		"Принять", "Назад");
}

DialogResponse:AdvertList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) { s_AdvertId[playerid] = 0; return ShowAdvertList(playerid); }
	switch(listitem)
	{
		case 0:
			{
				format(string, 128, "Текст: %s - Прислал: %s",g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT],g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_NAME]);
				Dialog_Open(playerid, Dialog:AdvertView, DIALOG_STYLE_MSGBOX, "{30C3F0}Объявления:", string, BUTTON_BACK, "");
			}
		case 1:
			{
				format(string, 128, "Текст: %s - Прислал: %s",g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT],g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_NAME]);
				Dialog_Open(playerid, Dialog:AdvertAction, DIALOG_STYLE_INPUT, "{30C3F0}Объявления:", string, BUTTON_OK, BUTTON_BACK);
			}
		case 2:
			{
				for(new i = s_AdvertId[playerid]; i <= g_AdvertCount - 1; i++) g_AdvertInfo[i] = g_AdvertInfo[i+1]; // audit bug: memcpy moved 512 bytes, the author name stayed old
				g_AdvertCount--;
				SendClientMessage(playerid, CWHITE, "Объявление было удалено");
				s_AdvertId[playerid] = 0;
				ShowAdvertList(playerid);
			}
		case 3:
			{
				SendClientMessageToAll(TEAM_GROVE_COLOR, "- Обьявление: %.80s. Прислал(а): %s. Тел: %i",g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT], g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_NAME],g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_PHONE]);
				SendClientMessageToAll(CLIGHTGREEN, "        Отправил сотрудник новостей: %s ",PLAYER_NAME(playerid));
				for(new i = s_AdvertId[playerid]; i <= g_AdvertCount - 1; i++) g_AdvertInfo[i] = g_AdvertInfo[i+1]; // audit bug: memcpy moved 512 bytes, the author name stayed old
				g_AdvertCount--;
				s_AdvertId[playerid] = 0;
				ShowAdvertList(playerid);
			}
		case 4:
			{
				format(string, 128, "[A] Обьявление: %s. Прислал: %s (Отправил: %s)",g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT], g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_NAME], PLAYER_NAME(playerid));
				SendAdminMessage(CORANGE, string,1);
				for(new i = s_AdvertId[playerid]; i <= g_AdvertCount- 1; i++) g_AdvertInfo[i] = g_AdvertInfo[i+1]; // audit bug: memcpy moved 512 bytes, the author name stayed old
				g_AdvertCount--;
				SendClientMessage(playerid, CWHITE, "Объявление отправлено администрации сервера");
				s_AdvertId[playerid] = 0;
				ShowAdvertList(playerid);
			}
	}
	return true;
}

DialogResponse:AdvertView(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	ShowAdvertList(playerid);
	return 1;
}

DialogResponse:AdvertAction(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return ShowAdvertList(playerid);
	if(!strlen(inputtext))
	{
		format(string, 128, "Текст: %s - Прислал: %s",g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT],g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_NAME]);
		return Dialog_Open(playerid, Dialog:AdvertAction, DIALOG_STYLE_INPUT, "Объявления", string, "Принять", "Назад");
	}
	strmid(g_AdvertInfo[s_AdvertId[playerid]][E_ADVERT_TEXT], inputtext, 0, 128, 128);
	SendClientMessage(playerid, CYELLOW, "Объявление отредактировано и сохранено");
	ShowAdvertList(playerid);
	return true;
}

DialogResponse:AdvertCheck(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];

	if(!response)  return true;
	if(g_AdvertCount >= sizeof(g_AdvertInfo) - 1) return SendClientMessage(playerid, CGRADD, "Очередь объявлений заполнена, попробуйте позже."); // audit bug: no limit, out of bounds
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_AdvertCost[playerid]) return   SendClientMessage(playerid, CGRADD,  MSG_NO_MONEY);
	new advertText[100];
	if(Account_Exists(PLAYER_NAME(playerid)))
	{
		new account = Account_Open(PLAYER_NAME(playerid));
		Account_GetString(account,"advert",advertText);
		Account_Close(account);
	}
	g_AdvertDelay = 10;
	GivePlayerMoneyAC(playerid, -g_AdvertCost[playerid]);
	g_FactionBank[1] +=g_AdvertCost[playerid];
	SendClientMessage(playerid, -1, "Ваше объявление было отправлено в студию новостей, ждите одобрения.");
	g_AdvertCount++;
	format(string, sizeof(string), "[SA NEWS]: %s прислал(а): %s", PLAYER_NAME(playerid),advertText);
	SendFactionMessage(9,CBLUEE, string);
	g_AdvertInfo[g_AdvertCount][E_ADVERT_PHONE] = g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER];
	strmid(g_AdvertInfo[g_AdvertCount][E_ADVERT_TEXT],advertText,0,128,128);
	strmid(g_AdvertInfo[g_AdvertCount][E_ADVERT_NAME],PLAYER_NAME(playerid),0,MAX_PLAYER_NAME,MAX_PLAYER_NAME);
	return true;
}

CMD:n(playerid, const params[]) // audit pawn.cmd
{
	new string[400];
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SF_NEWS) return true;
	new vehicleId = GetPlayerVehicleID(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(vehicleId >= g_NewsVehicles[0] && vehicleId <= g_NewsVehicles[5]  || IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999) ||  IsPlayerInRangeOfPoint(playerid, 10.0, 1778.9059, -1306.2983, 120.2656)) { } else return SendClientMessage(playerid, CGRADD, "Вы не в репортёрской машине / студии.");
	format(string, sizeof(string), " [ 1 ] Начать принимать звонки / смс\n [ 2 ] Завершить принимать звонки / смс\n [ 3 ] Войти в прямой эфир\n [ 4 ] Выйти из прямого эфира\n [ 5 ] Раздел лидера\n [ 6 ] Взять интервъю\n [ 7 ] Прекратить интервъю\n{A9F538} [ 8 ] Объявления [ Новых: %i ]\n [ 9 ] INFO",g_AdvertCount);
	Dialog_Open(playerid, Dialog:NewsMenu, DIALOG_STYLE_LIST, "{30C3F0}Новостное меню:", string, "Enter", BUTTON_HIDE);///11555
	return true;
}

CMD:reklama(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 5) { SendServerTips(); }
	return 1;
}

CMD:ether(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SF_NEWS) return SendClientMessage(playerid, CGRADD,  "Вы не сотрудник новостей");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(sscanf(params, "u", targetId)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ether [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_InNewsCall[targetId] != false) return  SendClientMessage(playerid, CGRADD, "Игрок уже говорит по телефону");
	if(g_CallState[targetId] != 9) return  SendClientMessage(playerid, CGRADD, "Этот человек не звонил в студию");
	SendClientMessage(playerid, CBLUEE, "Вы приняли звонок от %s", PLAYER_NAME(targetId));
	g_NewsCallTime[targetId] = 1;
	g_InterviewState[targetId] = 1;
	g_PlayerInfo[targetId][E_PLAYER_PHONE_BALANCE] -= g_NewsCallPrice;
	g_FactionBank[1] += g_NewsCallPrice;
	g_NewsLineBusy = true;
	SendClientMessage(targetId, -1, "Вы попали в прямой эфир студии SA News, говорите...");
	g_InNewsCall[targetId] = true;
	return true;
}

CMD:etheroff(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SF_NEWS) return SendClientMessage(playerid, CGRADD,  "Вы не сотрудник новостей");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999)) return  SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /etheroff [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_CallState[targetId] != 9) return   SendClientMessage(playerid, CGRADD, "Этот человек не звонил в студию.");
	SendClientMessage(playerid, CBLUEE, "Вы завершили звонок с %s", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CYELLOW, "Репортёр %s завершил с вами звонок",PLAYER_NAME(playerid));
	callcmd::hangup(targetId, "");
	return true;
}

CMD:advertise(playerid, const params[]) // audit pawn.cmd
{
	new string[512];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return  SendClientMessage(playerid, CGRADD, "Доступно с 3 Level.");
	if(g_AdvertDelay > 0) return SendClientMessage(playerid,CGRADD,"~ Объявление можно подать через %i секунд(ы)",g_AdvertDelay);
	// audit bug: removed a leftover digit scan, its result was unused and it read past the end of params
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/ad)vertise [текст]");
	new textLength = strlen(result);
	if(textLength < 10) return SendClientMessage(playerid, CGRADD, "В вашем объявление должно быть не менее 10 символов.");
	new account = Account_Open(PLAYER_NAME(playerid));
	if(Account_Exists(PLAYER_NAME(playerid)))
	{
		Account_SetString(account,"advert",result);
	}
	Account_Close(account);
	g_AdvertCost[playerid] = g_NewsAdvertPrice*textLength;
	format(string,sizeof(string), "{D8E0D7}Вы собираетесь отправить объявление:\n                           {76DE68}%s\n\n{D8E0D7}Цена за символ: {76DE68}$%i\n{D8E0D7}Символов: {76DE68}%i\n{D8E0D7}{D8E0D7}Общая стоимость: {76DE68}$%i\n\n{4E9AF2}Объявление будет подано после проверки!\nСпасибо, что воспользовались услугами SA News",result,g_NewsAdvertPrice,textLength,g_AdvertCost[playerid]);
	Dialog_Open(playerid, Dialog:AdvertCheck, DIALOG_STYLE_MSGBOX, "{30C3F0}Проверка", string, "Отправить", BUTTON_CANCEL);
	return true;
}

stock SendServerTips()
{
	SendClientMessageToAll(CLIGHTGREEN,"~ Для связи с администрацией используйте: /menu, затем выберите - Сообщение администрации");
	SendClientMessageToAll(CLIGHTGREEN,"~ При приглашении друга, который укажет ваш ник при регистрации, вы получите денежный бонус");
	return true;
}

stock ShowAdvertList(playerid)
{
	new line[60];
	static advertList[30 * 60]; // не в стеке: список бывает длинным
	advertList[0] = '\0';
	for(new i = 1; i <= g_AdvertCount;i++)
	{
		format(line, sizeof(line), "№%i - Прислал: %s\n",i, g_AdvertInfo[i][E_ADVERT_NAME]);
		strcat(advertList, line);
	}
	if(g_AdvertCount == 0) return Dialog_Message(playerid, "{30C3F0}Стол заказов:", "{FFFFFF}Нет новых объявлений", BUTTON_HIDE);
	Dialog_Open(playerid, Dialog:AdvertDesk, DIALOG_STYLE_LIST, "{30C3F0}Стол заказов:", advertList, BUTTON_OK, BUTTON_CANCEL);
	return true;
}
