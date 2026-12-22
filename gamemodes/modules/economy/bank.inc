/*
	SRL - economy/bank
	Банк и банкоматы
*/
#if defined _srl_economy_bank_included
	#endinput
#endif
#define _srl_economy_bank_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_MobileBankOpen[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_MobileBankOpen[playerid] = false;
	return 1;
}

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MiscPickup[3]) // БАНК ЛС ВХОД
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 3);
		SetPlayerPosAC(playerid,2307.6462,-15.7474,26.7496);
		SetPlayerFacingAngle(playerid, 281.2246);
		return true;
	}
	else if(pickupid == g_MiscPickup[4]) //Банк ЛС выход
	{
		SetPlayerVirtualWorld(playerid, 0);
		if(s_MobileBankOpen[playerid] )
		{
			SetCameraBehindPlayer(playerid);
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid,-2169.2756,251.8620,35.3314);
			SetPlayerFacingAngle(playerid, 267.6245);
			s_MobileBankOpen[playerid] = false;
			return true;
		}
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,1414.14,-1702.78,13.5395);
		SetPlayerFacingAngle(playerid, 209.7472);
	}
	else if(pickupid == g_MiscPickup[1]) //Банк sf
	{
		SetPlayerVirtualWorld(playerid, 3);
		SetCameraBehindPlayer(playerid);
		s_MobileBankOpen[playerid] = true;
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,2307.6462,-15.7474,26.7496);
		SetPlayerFacingAngle(playerid, 281.2246);
		return true;
	}
	return 1;
}

DialogCreate:CheckBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:CheckBalance, DIALOG_STYLE_LIST, "{30C3F0}Проверить баланс:",
		"- Банк Якудза\n- Банк LCN\n- Банк RM\n- Казна\n- Банк новостей\n- Vagos Gang\n- Grove Gang\n- Ballas Gang\n- Aztecas Gang\n- Rifa Gang",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:CheckBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::apanel(playerid, "");
	switch(listitem)
	{
		case 0: SendClientMessage(playerid, CBLUEE, "В банке мафии Якудза: $%i",g_MafiaBank[1]);
		case 2: SendClientMessage(playerid, CBLUEE, "В банке Русской мафии: $%i",g_MafiaBank[2]);
		case 1: SendClientMessage(playerid, CBLUEE, "В банке LCN: $%i",g_MafiaBank[0]);
		case 3: SendClientMessage(playerid, CBLUEE, "В казне: $%i",g_FactionBank[8]);
		case 4: SendClientMessage(playerid, CBLUEE, "В банке новостей: $%i",g_FactionBank[1]);
		case 5: SendClientMessage(playerid, CBLUEE, "В банке Vagos: $%i",g_FactionBank[4]);
		case 6: SendClientMessage(playerid, CBLUEE, "В банке Grove: $%i",g_FactionBank[5]);
		case 7: SendClientMessage(playerid, CBLUEE, "В банке Ballas: $%i",g_FactionBank[3]);
		case 8: SendClientMessage(playerid, CBLUEE, "В банке AZTEC: $%i",g_FactionBank[6]);
		case 9: SendClientMessage(playerid, CBLUEE, "В банке Rifa: $%i",g_FactionBank[7]);
	}
	return true;
}

DialogCreate:BankServices(playerid)
{
	return Dialog_Open(playerid, Dialog:BankServices, DIALOG_STYLE_LIST, "{30C3F0}Банковские услуги:",
		"{11F721}[ 1 ] {FFFFFF}Снять со счёта\n{11F721}[ 2 ] {FFFFFF}Положить на счёт\n{11F721}[ 3 ] {FFFFFF}Проверить баланс\n{11F721}[ 4 ] {FFFFFF}Оплатить продукты\n{11F721}[ 5 ] {FFFFFF}Положить на счёт дома",
		BUTTON_NEXT, BUTTON_HIDE);
}

DialogResponse:BankServices(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	switch(listitem)
	{
		case 0:	Dialog_Show(playerid, Dialog:BankWithdraw);
		case 1: Dialog_Show(playerid, Dialog:BankDeposit);
		case 2: SendClientMessage(playerid, CBLUEE, "На вашем счету в банке: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);
				new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
				if (property >= 100)
				{
					if(g_FuelStationInfo[property-100][E_FUEL_ORDER_PAID] !=0) return SendClientMessage(playerid, CGRADD, "Вы не заказывали продукты, либо уже оплатили.");
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_FuelStationInfo[property-100][E_FUEL_ORDER_COST]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					if(g_FuelStationInfo[property-100][E_FUEL_ORDER_COST] <=0) return SendClientMessage(playerid, CGRADD, "Вы не заказывали продуктов.");
					g_PlayerInfo[playerid][E_PLAYER_CASH]-= g_FuelStationInfo[property-100][E_FUEL_ORDER_COST];
					SendClientMessage(playerid, 0xFF4242AA, "Банк: Вы заплатили за %i литров топлива $%i", g_FuelStationInfo[property-100][E_FUEL_ORDER_COST],g_FuelStationInfo[property-100][E_FUEL_ORDER_COST]);
					g_FuelStationInfo[property-100][E_FUEL_ORDER_PAID] = 1;
					format(string, sizeof(string), "- Диспетчер: %s заказал(а) и оплатил(а) %i л. топлива. Бизнес %s ждёт срочно доставки!",PLAYER_NAME(playerid),g_FuelStationInfo[property-100][E_FUEL_ORDER_COST],g_FuelStationInfo[property-100][E_FUEL_NAME]);
					SendJobMessage(5, 0xB30000AA, string);
					SendClientMessage(playerid,  CYELLOW, "« SMS: Прошу превести топливо к указанному бизнесу, топливо оплачено!. Получатель: Доставка SA");
					SendClientMessage(playerid, -1, "Ваше сообщение было отправлено развозчикам продуктов.");
				}
				else
				{
					if(g_BusinessInfo[property][E_BUSINESS_ORDER_PAID] !=0) return SendClientMessage(playerid, CGRADD, "Вы не заказывали продукты, либо уже оплатили.");
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_BusinessInfo[property][E_BUSINESS_ORDER_COST]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					if(g_BusinessInfo[property][E_BUSINESS_ORDER_COST] <=0) return SendClientMessage(playerid, CGRADD, "Вы не заказывали продуктов.");
					g_PlayerInfo[playerid][E_PLAYER_CASH]-= g_BusinessInfo[property][E_BUSINESS_ORDER_COST];
					SendClientMessage(playerid, 0xFF4242AA, "Банк: Вы заплатили за %i кг.продуктов $%i", g_BusinessInfo[property][E_BUSINESS_ORDER_COST],g_BusinessInfo[property][E_BUSINESS_ORDER_COST]);
					g_BusinessInfo[property][E_BUSINESS_ORDER_PAID] = 1;

					format(string, sizeof(string), "- Диспетчер: %s заказал(а) и оплатил(а) %i кг. продуктов. Бизнес %s ждёт срочно доставки!",PLAYER_NAME(playerid),g_BusinessInfo[property][E_BUSINESS_ORDER_COST],g_BusinessInfo[property][E_BUSINESS_NAME]);
					SendJobMessage(5, 0xB30000AA, string);
					SendClientMessage(playerid,  CYELLOW, "« SMS: Прошу превести продукты к указанному бизнесу, продукты оплачены!. Получатель: Доставка SA");
					SendClientMessage(playerid, -1, "Ваше сообщение было отправлено развозчикам продуктов.");
					return true;
				}
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
				Dialog_Open(playerid, Dialog:HomeAccountDeposit, DIALOG_STYLE_LIST, "{30C3F0}Положить на счёт дома:", "Другая сумма\n- На час\n- На 5 часов\n- На сутки\n- На 3 суток\n- На неделю\n- На месяц", "Перевести", BUTTON_CANCEL);
				return true;
			}
	}
	return true;
}

DialogCreate:BankWithdraw(playerid)
{
	return Dialog_Open(playerid, Dialog:BankWithdraw, DIALOG_STYLE_INPUT, "{30C3F0}Снятие со счёта:",
		"{FFFFFF}Введите сумму, которую вы хотите снять со счёта",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:BankWithdraw(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::atmbank(playerid, "");
	new sum;
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BankWithdraw);
	sum = strval(inputtext);
	if(g_PlayerInfo[playerid][E_PLAYER_BANK] < sum) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	if(sum < 1 || sum > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	GivePlayerMoneyAC(playerid,sum);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ОТ БАНКА SA ] ~~~~~~~~~~");
	SendClientMessage(playerid, CBLUE, "Снято со счёта: {FFFFFF}$%i",sum);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Старый баланс: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
	g_PlayerInfo[playerid][E_PLAYER_BANK] -= sum;
	SendClientMessage(playerid, CGRADD,"Новый баланс: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
	SendClientMessage(playerid,CYELLOW,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	return true;
}

DialogCreate:BankDeposit(playerid)
{
	return Dialog_Open(playerid, Dialog:BankDeposit, DIALOG_STYLE_INPUT, "{30C3F0}Положить на счёт:",
		"{FFFFFF}Введите сумму, которую вы хотите положить на счёт в банк",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:BankDeposit(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::atmbank(playerid, "");
	new sum;
	if(!strlen(inputtext)) return  Dialog_Show(playerid, Dialog:BankDeposit);
	sum = strval(inputtext);
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < sum) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	if(sum < 1 || sum > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	GivePlayerMoneyAC(playerid,-sum);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ОТ БАНКА SA ] ~~~~~~~~~~");
	SendClientMessage(playerid, CBLUE, "Внесено на счёт: {FFFFFF}$%i",sum);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Старый баланс: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
	g_PlayerInfo[playerid][E_PLAYER_BANK] += sum;
	SendClientMessage(playerid, CGRADD, "Новый баланс: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
	SendClientMessage(playerid,CYELLOW,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	return true;
}

DialogCreate:AtmMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:AtmMenu, DIALOG_STYLE_LIST, "{30C3F0}Банкомат:",
		"{11F721}[ 1 ] {FFFFFF}Выдача наличных\n{11F721}[ 2 ] {FFFFFF}Проверить баланс\n{11F721}[ 3 ] {FFFFFF}Оплата сотовой связи\n{11F721}[ 4 ] {FFFFFF}Оплатить коммунальные услуги",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:AtmMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:AtmCashOut);
		case 1:
			{
				new operationNumber = 100 + random(899);
				SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ] ~~~~~~~~~~");
				SendClientMessage(playerid, CGRADD, "Номер операции: #%i",operationNumber);
				SendClientMessage(playerid, CGRADD, "");
				SendClientMessage(playerid, CGRADD, "Заблокированные средства: 0$");
				SendClientMessage(playerid, CBLUE, "Доступный остаток: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
				SendClientMessage(playerid,CYELLOW,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
				return true;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
				Dialog_Open(playerid, Dialog:HomeAccountDeposit, DIALOG_STYLE_LIST, "{30C3F0}Оплатить коммунальные услуги:", "Другая сумма\n- На час\n- На 5 часов\n- На сутки\n- На 3 суток\n- На неделю\n- На месяц", "Перевести", BUTTON_CANCEL);
				return true;
			}
		case 2: Dialog_Open(playerid, Dialog:AcceptPayments, DIALOG_STYLE_INPUT, "{30C3F0}Приём платежей:", "Введите сумму, которую вы хотите положить на телефон:", BUTTON_NEXT, BUTTON_BACK);
	}
	return 1;
}

DialogCreate:AtmCashOut(playerid)
{
	return Dialog_Open(playerid, Dialog:AtmCashOut, DIALOG_STYLE_LIST, "{30C3F0}Выдача наличных:",
		" - 500$\n - $1000\n - 5000$\n - 10000$\n - 20000$\n - 50000$\n - 100000$",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:AtmCashOut(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new amount;
	if(!response)  return callcmd::atm(playerid, "");
	switch(listitem)
	{
		case 0: amount = 500;
		case 1: amount = 1000;
		case 2: amount = 5000;
		case 3: amount = 10000;
		case 4: amount = 20000;
		case 5: amount = 50000;
		case 6: amount = 100000;
	}
	if (amount > g_PlayerInfo[playerid][E_PLAYER_BANK]) return SendClientMessage(playerid, CGRADD,  MSG_NO_MONEY);
	GivePlayerMoneyAC(playerid,amount);
	g_PlayerInfo[playerid][E_PLAYER_BANK] = g_PlayerInfo[playerid][E_PLAYER_BANK]-amount;
	new operationNumber = 100 + random(899);
	SendClientMessage(playerid, CYELLOW, "~~~~~~~~~~ [ ЧЕК ] ~~~~~~~~~~");
	SendClientMessage(playerid, CGRADD, "Номер операции: #%i",operationNumber);
	SendClientMessage(playerid, CGRADD, "");
	SendClientMessage(playerid, CGRADD, "Cнятие: $%i",amount);
	SendClientMessage(playerid, CBLUE, "Доступный остаток: {FFFFFF}$%i", g_PlayerInfo[playerid][E_PLAYER_BANK]);
	SendClientMessage(playerid,CYELLOW,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	return true;
}

DialogResponse:AcceptPayments(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)  return callcmd::atm(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:AcceptPayments, DIALOG_STYLE_INPUT, "{30C3F0}Приём платежей", "Введите сумму, которую вы хотите положить на телефон:", BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 15000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 15000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] >= 5000) return	SendClientMessage(playerid, CGRADD, "Ваш баланс более 5000$, платёж невозможен.");
	GivePlayerMoneyAC(playerid,-amount);
	g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] +=amount;
	SendClientMessage(playerid, CYELLOW, "Ваш баланc пополнен на сумму $%i", amount);
	return true;
}

CMD:transfer(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	new amount;
	new hour, minute, second;
	gettime(hour, minute, second);
	if(GetPlayerVirtualWorld(playerid) != 3) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 уровня");
	if(!IsPlayerInRangeOfPoint(playerid, 6.0, 2308.6704, -13.2691, 26.7422)) return SendClientMessage(playerid, CGRADD, "Вы не в банке.");
	if(sscanf(params, "ui", targetId, amount)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /transfer [ID] [Сумма]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(amount > 100000 || amount < 1) { SendClientMessage(playerid, CGRADD, "Неправильное количество денег"); return true; }
	if(amount > g_PlayerInfo[playerid][E_PLAYER_BANK]) return SendClientMessage(playerid,CGRADD,"Недостаточно денег на банковском счету.");
	g_CommandFloodDelay[playerid] = gettime() + 3;
	g_PlayerInfo[playerid][E_PLAYER_BANK] -= amount;
	g_PlayerInfo[targetId][E_PLAYER_BANK] += amount;
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, CYELLOW, "Вы перевели $%i на счет %s. [Время: %i:%i:%i]", amount, PLAYER_NAME(targetId),hour,minute,second);
	SendClientMessage(targetId, CYELLOW,"%s перевел на ваш банковский счёт $%i. [Время: %i:%i:%i]",PLAYER_NAME(playerid),amount,hour,minute,second);
	PlayerPlaySound(targetId, 1052, 0.0, 0.0, 0.0);
	return true;
}

CMD:pay(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	new amount;
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(sscanf(params, "ui", targetId, amount)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pay [ID] [Сумма]");
	if(amount > 100 && g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вы должны быть 3 уровня, чтобы передать 100000$");
	if(amount < 1 || amount > 100000) return   SendClientMessage(playerid, CGRADD, "Нельзя передать меньше 1$ и больше 100000$");
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (!IsPlayerNearPlayer(5.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if (amount > 0 && g_PlayerInfo[playerid][E_PLAYER_CASH] >= amount)
	{
		g_CommandFloodDelay[playerid] = gettime() + 3;
		GivePlayerMoneyAC(playerid,-amount);
		GivePlayerMoneyAC(targetId,amount);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		PlayerPlaySound(targetId, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, CGRADD, "Вы передали %s[%i], $%i", PLAYER_NAME(targetId),targetId, amount);
		SendClientMessage(targetId, CGREEN, "Вы получили $%i от %s[%i].", amount, PLAYER_NAME(playerid), playerid);
		format(string,sizeof(string), "достал(a) деньги и передал(a) их %s",PLAYER_NAME(targetId));
		SetPlayerChatBubble(playerid,string,CPURPLE,20.0,10000);
		ApplyAnimation(playerid, "INT_SHOP", "shop_pay", 4.1, false, false, false, false,0,SYNC_ALL);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
}

CMD:atmbank(playerid, const params[]) // audit pawn.cmd
{
	return	Dialog_Show(playerid, Dialog:BankServices);
}

CMD:atm(playerid, const params[]) // audit pawn.cmd
{
	if(IsPlayerNearAtm(playerid))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT){ApplyAnimation(playerid,"CRIB","CRIB_Use_Switch",4.0,false,false,false,false,0);}
		Dialog_Show(playerid, Dialog:AtmMenu);
		return true;
	}
	return 1;
}

stock IsPlayerNearAtm(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 1.75, -1676.34570312, 434.01806641, 7.08183193) || IsPlayerInRangeOfPoint(playerid, 1.75, -818.55200195, 1567.63708496, 27.01933098) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -2421.45410156, 958.35540771, 45.18632126) || IsPlayerInRangeOfPoint(playerid, 1.75, 2174.20336914, 1402.93469238, 10.96464443) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -2621.31445312, 1415.23510742, 6.88521862) || IsPlayerInRangeOfPoint(playerid, 1.75, 1587.30920410, 2218.34838867, 10.96464443) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -2452.32275391, 2252.62988281, 4.87058449) || IsPlayerInRangeOfPoint(playerid, 1.75, 2187.36035156, 2478.89160156, 11.14433193) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -1282.38098145, 2715.18652344, 50.16842651) || IsPlayerInRangeOfPoint(playerid, 1.75, -2033.32604980, 159.50723267, 28.94120598) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 91.92106628, 1180.56555176, 18.56620598) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 847.58093262, -1799.19348145, 13.71945286) || IsPlayerInRangeOfPoint(playerid, 1.75, 1367.56359863, -1290.13696289, 13.44901943) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -78.74282837, -1171.64892578, 1.95329499) || IsPlayerInRangeOfPoint(playerid, 1.75, 1142.44287109, -1763.92932129, 13.59816360) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -1551.53637695, -2737.33691406, 48.64560318) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 661.71307373, -576.21777344, 16.25428581) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 557.32824707, -1294.28137207, 17.24994087) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, -2035.70605469, -102.35491180, 35.07402039) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 2395.1553, -1595.2886, 858.9099) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 1711.06469727, -1888.05468750, 13.46966457) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 2843.30444336, 1286.17187500, 11.29276943) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 1734.8171, -1624.5912, 13.5469) ||
		IsPlayerInRangeOfPoint(playerid, 1.75, 833.5958, 3.2319, 1004.1797) || // На гонках
		IsPlayerInRangeOfPoint(playerid, 1.75, 830.6956, -0.2802, 1004.1797) || // На гонках
		IsPlayerInRangeOfPoint(playerid, 1.75, 1919.78381348, -1766.21813965, 13.44901943)){return true;}
	return false;
}
