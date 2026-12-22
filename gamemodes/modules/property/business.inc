/*
	SRL - property/business
	Бизнесы и заправки
*/
#if defined _srl_property_business_included
	#endinput
#endif
#define _srl_property_business_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerDisconnect(playerid, reason)
{
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(property != NO_BUSINESS)
	{
		if(property < 100) { g_BusinessInfo[property][E_BUSINESS_OWNER_ONLINE] = 0; }
		if(property >=100) { g_FuelStationInfo[property-100][E_FUEL_OWNER_ONLINE] = 0; }
	}
	return 1;
}

DialogResponse:FuelPanelSetPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	new string[256];
	if(!response) return callcmd::bpanel(playerid, "");
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:FuelPanelSetPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 10 || amount > 100) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 10 - 100");
	g_FuelStationInfo[property-100][E_FUEL_LITER_PRICE] = amount;
	format(string,sizeof(string), "{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i", g_FuelStationInfo[property-100][E_FUEL_NAME], g_FuelStationInfo[property-100][E_FUEL_OWNER],g_FuelStationInfo[property-100][E_FUEL_LITER_PRICE]);
	Update3DText(g_FuelStationInfo[property-100][E_FUEL_LABEL], 0x008080FF, string);
	SendClientMessage(playerid, CBLUEE, "Вы установили $%i за 1 литр бензина", g_FuelStationInfo[property-100][E_FUEL_LITER_PRICE]);
	return true;
}

DialogResponse:FuelPanelTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	if(!response) return callcmd::bpanel(playerid, "");
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:FuelPanelTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Cнять деньги с бизнеса:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	if(g_FuelStationInfo[property-100][E_FUEL_BALANCE] < amount ) return SendClientMessage(playerid, CGRADD, "На счету бизнеса нет столько денег");
	GivePlayerMoneyAC(playerid,amount);
	g_FuelStationInfo[property-100][E_FUEL_BALANCE] -= amount;
	SendClientMessage(playerid, CBLUEE, "Вы сняли $%i со счёта вашего бизнеса. Остаток: $%i ", amount,g_FuelStationInfo[property-100][E_FUEL_BALANCE]);
	return true;
}

DialogResponse:BizSetProductPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS || g_PlayerInfo[playerid][E_PLAYER_BUSINESS] >= 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	if(!response) return callcmd::bpanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:BizSetProductPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену за товар:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 50 || amount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 50 - 1000");
	g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_GOODS_PRICE] = amount;
	SendClientMessage(playerid, CBLUEE, "Цена за товар установлена: $%i", g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_GOODS_PRICE]);
	return true;
}

DialogResponse:BizTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS || g_PlayerInfo[playerid][E_PLAYER_BUSINESS] >= 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	if(!response) return callcmd::bpanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:BizTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Cнять деньги с бизнеса:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	if(g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_BALANCE] < amount ) return SendClientMessage(playerid, CGRADD, "На счету бизнеса нет столько денег");
	GivePlayerMoneyAC(playerid,amount);
	g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_BALANCE] -= amount;
	SendClientMessage(playerid, CBLUEE, "Вы сняли $%i со счёта вашего бизнеса. Остаток: $%i ", amount,g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_BALANCE]);
	return true;
}

DialogResponse:BizEntryPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS || g_PlayerInfo[playerid][E_PLAYER_BUSINESS] >= 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	new string[160];
	if(!response) return callcmd::bpanel(playerid, "");
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "{30C3F0}Цена за вход:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 10000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 10000");
	g_BusinessInfo[property][E_BUSINESS_ENTRANCE_COST] = amount;
	SendClientMessage(playerid, CBLUEE, "Цена за вход установлена: $%i", g_BusinessInfo[property][E_BUSINESS_ENTRANCE_COST]);
	format(string,sizeof(string), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i", g_BusinessInfo[property][E_BUSINESS_NAME], g_BusinessInfo[property][E_BUSINESS_OWNER],g_BusinessInfo[property][E_BUSINESS_ENTRANCE_COST]);
	Update3DText(g_BusinessInfo[property][E_BUSINESS_LABEL], 0x008080FF, string);
	return true;
}

DialogCreate:IdleHours(playerid)
{
	return Dialog_Open(playerid, Dialog:IdleHours, DIALOG_STYLE_INPUT, "Часы простоя:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:IdleHours(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_CLOSED_HOURS] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Часы простоя: %i",value);
	return true;
}

DialogCreate:EnergyBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:EnergyBalance, DIALOG_STYLE_INPUT, "Баланс энергии:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:EnergyBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_ELECTRICITY] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Баланс электроэнергии: %i",value);
	return true;
}

DialogResponse:PayElectricity(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:PayElectricity, DIALOG_STYLE_INPUT, "{30C3F0}Перевод денег на счёт электроэнергии", "Введите сумму, которую вы хотите положить на счёт электроэнергии", "Ok", BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1000 || amount > 1000000)
	{
		SendClientMessage(playerid, CGRADD, "Минимальная сумма 1000, максимальная - $1000000.");
		Dialog_Open(playerid, Dialog:PayElectricity, DIALOG_STYLE_INPUT, "{30C3F0}Перевод денег на счёт электроэнергии", "Введите сумму, которую вы хотите положить на счёт электроэнергии", "Ok", BUTTON_CANCEL);
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_BANK] < amount) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	if(property >=100)
	{
		g_PlayerInfo[playerid][E_PLAYER_BANK] -= amount;
		g_FuelStationInfo[property-100][E_FUEL_ELECTRICITY] += amount;
		g_FuelStationInfo[property-100][E_FUEL_CLOSED_HOURS] = 0;
		SendClientMessage(playerid, CBLUEE, "Вы внесли на счёт электроэнергии бизнеса $%i", amount);
		SetPlayerChatBubble(playerid,"кладёт на счёт бизнеса",CPURPLE,10.0,10000);
	}
	else
	{
		g_PlayerInfo[playerid][E_PLAYER_BANK] -= amount;
		g_BusinessInfo[property][E_BUSINESS_ELECTRICITY] += amount;
		SendClientMessage(playerid, CBLUEE, "Вы внесли на счёт банка для оплаты электроэнергии $%i", amount);
		g_BusinessInfo[property][E_BUSINESS_CLOSED_HOURS] = 0;
		SetPlayerChatBubble(playerid,"кладёт на счёт бизнеса",CPURPLE,10.0,10000);
	}
	return true;
}

DialogCreate:ElectricityMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:ElectricityMenu, DIALOG_STYLE_INPUT, "{30C3F0}Электроэнергия",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:ElectricityMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_ELECTRICITY] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Баланс электроэнергии: %i",value);
	return true;
}

DialogResponse:OrderProducts(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::bpanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:OrderProducts, DIALOG_STYLE_INPUT, "{30C3F0}Заказать продукты:", MSG_ENTER_AMOUNT, "Заказать", BUTTON_BACK);
	new found;
	foreach (new i : Player)
	{
		switch(g_PlayerInfo[i][E_PLAYER_JOB]) { case 5: found ++; }
	}
	if(found == 0) return SendClientMessage(playerid, CGRADD, "Нет развозчиков продуктов поблизости.");
	new orderAmount;
	orderAmount = strval(inputtext);
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < orderAmount) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	if(orderAmount > 3000 || orderAmount < 1) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 3000");
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if (property >= 100)
	{
		if(g_FuelStationInfo[property-100][E_FUEL_STOCK]+orderAmount > 20000) return  SendClientMessage(playerid,CGRADD,"Нельзя заполнить бизнес более 20000 литрами");
		if(g_FuelStationInfo[property-100][E_FUEL_ORDER_PAID] !=0) return SendClientMessage(playerid, CGRADD, "Ваш предыдущий заказ еще не был выполнен.");
		g_FuelStationInfo[property-100][E_FUEL_ORDER_COST] = orderAmount;
		SendClientMessage(playerid, CBLUEE, "Вы заказали %i литров топлива, езжайте в банк, чтобы их оплатить!", orderAmount);
	}
	else
	{
		if(g_BusinessInfo[property][E_BUSINESS_PRODUCTS]+orderAmount > 20000) return	SendClientMessage(playerid,CGRADD,"Нельзя заполнить бизнес более 20000 продуктов");
		if(g_BusinessInfo[property][E_BUSINESS_ORDER_PAID] !=0) return SendClientMessage(playerid, CGRADD, "Ваш предыдущий заказ еще не был выполнен.");
		g_BusinessInfo[property][E_BUSINESS_ORDER_COST] = orderAmount;
		SendClientMessage(playerid, CBLUEE, "Вы заказали %i кг. продуктов, езжайте в банк, чтобы их оплатить!", orderAmount);
	}
	return true;
}

DialogCreate:FuelPanel(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelPanel, DIALOG_STYLE_LIST, "{30C3F0}Панель управления заправкой:",
		"0. Заказать топливо\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n4. Изменить цену за бензин\n5. Снять деньги с бизнеса\n6. Статистика бизнеса",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:FuelPanel(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	new string[400];
	if(!response) return true;
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS] -100;
	switch(listitem)
	{
		case 2: callcmd::sellbiznes(playerid, "");
		case 1: callcmd::bizneslock(playerid, "");
		case 0:
			{
				new text[20];
				switch(g_FuelStationInfo[property][E_FUEL_ORDER_PAID])
				{
					case 1: text="{11F53B}Да";
					case 0: text="{F51120}Нет";
				}
				format(string, sizeof(string), "Статистика:{FFFFFF}\n- Заказано: {5196F0}%i{FFFFFF}\n- Оплачено: %s{FFFFFF}\n\nВведите кол-во, в строчку ниже:",g_FuelStationInfo[property][E_FUEL_ORDER_COST], text);
				Dialog_Open(playerid, Dialog:OrderProducts, DIALOG_STYLE_INPUT, "{30C3F0}Заказать продукты:", string, "Заказать", BUTTON_BACK);
			}
		case 3: Dialog_Open(playerid, Dialog:FuelPanelSetPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 4: Dialog_Open(playerid, Dialog:FuelPanelTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Cнять деньги с бизнеса:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 5: callcmd::stats(playerid, "");
	}
	return true;
}

DialogResponse:BizPanel(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS || g_PlayerInfo[playerid][E_PLAYER_BUSINESS] >= 100) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS); // audit bug: array index
	new string[400];
	if(!response) return true;
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	switch(listitem)
	{
		case 2: callcmd::sellbiznes(playerid, "");
		case 1: callcmd::bizneslock(playerid, "");
		case 0:
			{
				new text[20];
				switch(g_BusinessInfo[property][E_BUSINESS_ORDER_PAID])
				{
					case 1: text="{11F53B}Да";
					case 0: text="{F51120}Нет";
				}
				format(string, sizeof(string), "Статистика:{FFFFFF}\n- Заказано: {5196F0}%i{FFFFFF}\n- Оплачено: %s{FFFFFF}\n\nВведите кол-во, в строчку ниже:",g_BusinessInfo[property][E_BUSINESS_ORDER_COST], text);
				Dialog_Open(playerid, Dialog:OrderProducts, DIALOG_STYLE_INPUT, "{30C3F0}Заказать продукты:", string, "Заказать", BUTTON_BACK);
			}
		case 3: Dialog_Open(playerid, Dialog:BizSetProductPrice, DIALOG_STYLE_INPUT, "{30C3F0}Установить цену за товар:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 4: Dialog_Open(playerid, Dialog:BizTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Cнять деньги с бизнеса:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 5: Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "{30C3F0}Цена за вход:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 6: callcmd::stats(playerid, "");
	}
	return true;
}

CMD:sellbiznes(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == NO_BUSINESS) return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] >= 100)
	{
		new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS]-100;
		if (!IsPlayerInRangeOfPoint(playerid, 3.0, g_FuelStationInfo[property][E_FUEL_ENTRANCE_X], g_FuelStationInfo[property][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[property][E_FUEL_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не у своего бизнеса.");
		new salePrice = g_FuelStationInfo[property][E_FUEL_BALANCE]+g_FuelStationInfo[property][E_FUEL_INCOME]+g_FuelStationInfo[property][E_FUEL_ELECTRICITY];
		g_PlayerInfo[playerid][E_PLAYER_BANK] +=salePrice/2;
		SendClientMessage(playerid, CYELLOW, "Вы продали свой бизнес за $%i, деньги переведены в банк", salePrice/2);
		g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = NO_BUSINESS;
		ResetFuelStation(property);
	}
	else /*if(strcmp(sendername, g_BusinessInfo[g_PlayerInfo[playerid][E_PLAYER_BUSINESS]][E_BUSINESS_OWNER], true) == 0)*/
	{
		new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
		if (!IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[property][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[property][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[property][E_BUSINESS_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не у своего бизнеса.");
		new salePrice = g_BusinessInfo[property][E_BUSINESS_BALANCE] + g_BusinessInfo[property][E_BUSINESS_INCOME]+ g_BusinessInfo[property][E_BUSINESS_ELECTRICITY];
		g_PlayerInfo[playerid][E_PLAYER_BANK] +=salePrice/2;
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, CYELLOW, "Вы продали свой бизнес за $%i, деньги переведены в банк", salePrice/2);
		g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = NO_BUSINESS;
		ResetBusiness(property);
	}
	return true;
}

CMD:bpanel(playerid, const params[]) // audit pawn.cmd
{
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if (property == NO_BUSINESS) return SendClientMessage(playerid, CGRADD, "Вы не владеете бизнесом");
	if (property >= 100)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[property-100][E_FUEL_ENTRANCE_X], g_FuelStationInfo[property-100][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[property-100][E_FUEL_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не рядом с вашим бизнесом.");
		Dialog_Show(playerid, Dialog:FuelPanel);
	}
	else
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[property][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[property][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[property][E_BUSINESS_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не рядом с вашим бизнесом.");
		switch(property)
		{
			case 0,1,2,3,4,5,34,35,28:
				{
					Dialog_Open(playerid, Dialog:BizPanel, DIALOG_STYLE_LIST, "{30C3F0}Панель управления бизнесом:", "0. Заказать продукты\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n3. Изменить цену за товар\n4. Снять деньги с бизнеса\n5. Изменить цену за вход\n6. Статистика бизнеса", BUTTON_NEXT, BUTTON_CANCEL);
					return true;
				}
		}
		Dialog_Open(playerid, Dialog:BizPanel, DIALOG_STYLE_LIST, "{30C3F0}Панель управления бизнесом:", "0. Заказать продукты\n1. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} бизнес\n2. Продать бизнес\n3. Изменить цену за товар\n4. Снять деньги с бизнеса", BUTTON_NEXT, BUTTON_CANCEL);
	}
	return true;
}

CMD:bizstats(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerConnected(playerid)) return true;
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(property == NO_BUSINESS)  return SendClientMessage(playerid, CGRADD, "Вы не владеете бизнесом");
	if (property >= 100) return ShowFuelStationStats(playerid,property-100);
	else return ShowBusinessStats(playerid,property);
}

CMD:bizlock(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_FBI) return SendClientMessage(targetId, CGRADD, "Вы не агент ФБР.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return SendClientMessage(targetId, CGRADD, MSG_BAD_RANK);
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Z]) || IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_EXIT_X], g_BusinessInfo[i][E_BUSINESS_EXIT_Y], g_BusinessInfo[i][E_BUSINESS_EXIT_Z]))
		{
			if(g_BusinessInfo[i][E_BUSINESS_LICENSE] == 1) return SendClientMessage(targetId, CGRADD, "Бизнес имеет лицензию.");
			if(g_BusinessInfo[i][E_BUSINESS_LOCKED] == 1)
			{
				g_BusinessInfo[i][E_BUSINESS_LOCKED] = 0;
				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
			if(g_BusinessInfo[i][E_BUSINESS_LOCKED] == 0)
			{
				g_BusinessInfo[i][E_BUSINESS_LOCKED] = 1;
				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
		}
	}
	for(new i = 0; i < sizeof(g_FuelStationInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_FuelStationInfo[i][E_FUEL_ENTRANCE_X], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Z]))
		{
			if(g_FuelStationInfo[i][E_FUEL_LICENSE] == 1) return SendClientMessage(targetId, CGRADD, "Бизнес имеет лицензию.");
			if(g_FuelStationInfo[i][E_FUEL_LOCKED] == 1)
			{
				g_FuelStationInfo[i][E_FUEL_LOCKED] = 0;
				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
			if(g_FuelStationInfo[i][E_FUEL_LOCKED] == 0)
			{
				g_FuelStationInfo[i][E_FUEL_LOCKED] = 1;
				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
		}
	}
	return true;
}

CMD:bizneslock(playerid, const params[]) // audit pawn.cmd
{
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Z]) || IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_EXIT_X], g_BusinessInfo[i][E_BUSINESS_EXIT_Y], g_BusinessInfo[i][E_BUSINESS_EXIT_Z]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == i || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI  && g_PlayerInfo[playerid][E_PLAYER_RANK] >= 5)
			{
				if(g_BusinessInfo[i][E_BUSINESS_LOCKED] == 1)
				{
					if(g_BusinessInfo[i][E_BUSINESS_ELECTRICITY] <=0) return SendClientMessage(playerid, CGRADD, "Чтобы открыть бизнес, оплатите счет электроэнергии в банке");
					g_BusinessInfo[i][E_BUSINESS_LOCKED] = 0;
					g_BusinessInfo[i][E_BUSINESS_CLOSED_HOURS] = 0;
					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
				if(g_BusinessInfo[i][E_BUSINESS_LOCKED] == 0)
				{
					g_BusinessInfo[i][E_BUSINESS_LOCKED] = 1;
					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
			}
			else return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}
	for(new i = 0; i < sizeof(g_FuelStationInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_FuelStationInfo[i][E_FUEL_ENTRANCE_X], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[i][E_FUEL_ENTRANCE_Z]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == i+100)
			{
				if(g_FuelStationInfo[i][E_FUEL_ELECTRICITY] <=0) return SendClientMessage(playerid, CGRADD, "Чтобы открыть бизнес, оплатите счет электроэнергии в банке");
				if(g_FuelStationInfo[i][E_FUEL_LOCKED] == 1)
				{
					g_FuelStationInfo[i][E_FUEL_LOCKED] = 0;
					callcmd::bpanel(playerid, "");
					g_FuelStationInfo[i][E_FUEL_CLOSED_HOURS] = 0;
					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
				if(g_FuelStationInfo[i][E_FUEL_LOCKED] == 0)
				{
					g_FuelStationInfo[i][E_FUEL_LOCKED] = 1;
					callcmd::bpanel(playerid, "");
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
			}
			else return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}
	return true;
}

CMD:buybiz(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");
	if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
	{
		SendClientMessage(playerid,CORANGE,"На ваш аккаунт наложены ограничения.");
		SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS)  return SendClientMessage(playerid, CGRADD, "У вас уже есть бизнес.");
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] != 255) return SendClientMessage(playerid, CGRADD, "У вас уже есть автомастерская.");
	if(!CanFactionOwnBusiness(playerid)) return SendClientMessage(playerid, CGRADD, "Бизнес могут покупать только граждане / репортёры / байкеры / крупье");
	new Float:oldX, Float:oldY, Float:oldZ;
	GetPlayerPos(playerid, oldX, oldY, oldZ);
	new string2[250];
	for(new b = 0; b < sizeof(g_BusinessInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.0, g_BusinessInfo[b][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Z]) && g_BusinessInfo[b][E_BUSINESS_OWNED] == 0)
		{
			if(b == 4 && g_PlayerInfo[playerid][E_PLAYER_LEADER] !=F_CASINO) return SendClientMessage(playerid, CGRADD, "Казино может купить только лидер крупье!");
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_BusinessInfo[b][E_BUSINESS_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			SendClientMessage(playerid, -1, "Поздравляем с успешной покупкой.");
			SendClientMessage(playerid, 0x00D900C8, "Каждый час, даже когда вас нет в игре, с вашего бизнеса будет взыматься плата за электричество.");
			SendClientMessage(playerid, 0x00D900C8, "Пополнить баланс банка за электричество, вы можете в местном банке.");
			SendClientMessage(playerid, 0x00D900C8, "Если бизнес простоит 15 часов закрытым, он будет продан государству");
			SendClientMessage(playerid, -1, "Настройки и помощь по бизнесу: /bpanel");
			g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
			g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = b;
			g_BusinessInfo[b][E_BUSINESS_OWNED] = 1;
			g_BusinessInfo[b][E_BUSINESS_OWNER_ONLINE] = 1;
			g_BusinessInfo[b][E_BUSINESS_LOCKED] = 0;
			g_BusinessInfo[b][E_BUSINESS_GOODS_PRICE] = 100;
			g_BusinessInfo[b][E_BUSINESS_BALANCE] = 0;
			g_BusinessInfo[b][E_BUSINESS_INCOME] = 0;
			g_BusinessInfo[b][E_BUSINESS_PRODUCTS] = 0;
			g_BusinessInfo[b][E_BUSINESS_MAFIA] = 0;
			g_BusinessInfo[b][E_BUSINESS_CLIENTS] = 0;
			g_BusinessInfo[b][E_BUSINESS_ORDER_COST] = 0;
			g_BusinessInfo[b][E_BUSINESS_ORDER_PAID] = 0;
			g_BusinessInfo[b][E_BUSINESS_ELECTRICITY] =  g_BusinessInfo[b][E_BUSINESS_PRICE];
			g_BusinessInfo[b][E_BUSINESS_LICENSE] = g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE];
			g_BusinessInfo[b][E_BUSINESS_ENTRANCE_COST] = 100;
			strmid(g_BusinessInfo[b][E_BUSINESS_OWNER], PLAYER_NAME(playerid), 0, strlen(PLAYER_NAME(playerid)), 255);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_BusinessInfo[b][E_BUSINESS_PRICE];
			SetPlayerInterior(playerid,g_BusinessInfo[b][E_BUSINESS_INTERIOR]);
			SetPlayerPosAC(playerid,g_BusinessInfo[b][E_BUSINESS_EXIT_X],g_BusinessInfo[b][E_BUSINESS_EXIT_Y],g_BusinessInfo[b][E_BUSINESS_EXIT_Z]);
			SetPlayerVirtualWorld(playerid, g_BusinessInfo[b][E_BUSINESS_WORLD]);
			SetPlayerFacingAngle(playerid,g_BusinessInfo[b][E_BUSINESS_ANGLE]);
			switch(b)
			{
				case 0,1,2,3,4,5,34,35,28: format(string,sizeof(string), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i", g_BusinessInfo[b][E_BUSINESS_NAME], g_BusinessInfo[b][E_BUSINESS_OWNER],g_BusinessInfo[b][E_BUSINESS_ENTRANCE_COST]);
				default: format(string,sizeof(string), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный", g_BusinessInfo[b][E_BUSINESS_NAME], g_BusinessInfo[b][E_BUSINESS_OWNER]);
			}
			Update3DText(g_BusinessInfo[b][E_BUSINESS_LABEL], 0x008080FF, string);
			return true;
		}
	}
	for(new s = 0; s < sizeof(g_FuelStationInfo); s++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 5.0, g_FuelStationInfo[s][E_FUEL_ENTRANCE_X], g_FuelStationInfo[s][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[s][E_FUEL_ENTRANCE_Z]) && g_FuelStationInfo[s][E_FUEL_OWNED] == 0)
		{
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_FuelStationInfo[s][E_FUEL_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			SendClientMessage(playerid, -1, "Поздравляем с успешной покупкой.");
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			SendClientMessage(playerid, 0x00D900C8, "Каждый час, даже когда вас нет в игре, с вашего бизнеса будет взыматься плата за электричество.");
			SendClientMessage(playerid, 0x00D900C8, "Пополнить баланс банка за электричество, вы можете в местном банке.");
			SendClientMessage(playerid, 0x00D900C8, "Если бизнес простоит 15 часов закрытым, он будет продан государству");
			SendClientMessage(playerid, -1, "Настройки и помощь по бизнесу: /bpanel");
			g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = s+100;
			g_FuelStationInfo[s][E_FUEL_OWNED] = 1;
			g_FuelStationInfo[s][E_FUEL_OWNER_ONLINE] = 1;
			g_FuelStationInfo[s][E_FUEL_CLOSED_HOURS] = 0;
			g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
			g_FuelStationInfo[s][E_FUEL_LOCKED] = 0;
			g_FuelStationInfo[s][E_FUEL_LITER_PRICE] = 100;
			g_FuelStationInfo[s][E_FUEL_STOCK] = 0;
			g_FuelStationInfo[s][E_FUEL_BALANCE] = 0;
			g_FuelStationInfo[s][E_FUEL_INCOME] = 0;
			g_FuelStationInfo[s][E_FUEL_ELECTRICITY] = g_FuelStationInfo[s][E_FUEL_PRICE];
			g_FuelStationInfo[s][E_FUEL_LICENSE] = g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE];
			strmid(g_FuelStationInfo[s][E_FUEL_OWNER],PLAYER_NAME(playerid), 0, strlen(PLAYER_NAME(playerid)), 255);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_FuelStationInfo[s][E_FUEL_PRICE];
			format(string2,sizeof(string2), "{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i", g_FuelStationInfo[s][E_FUEL_NAME], g_FuelStationInfo[s][E_FUEL_OWNER],g_FuelStationInfo[s][E_FUEL_LITER_PRICE]);
			Update3DText(g_FuelStationInfo[s][E_FUEL_LABEL], 0x008080FF, string2);
			return true;
		}
	}
	return true;
}

stock ProcessBusinessBills()
{
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(g_BusinessInfo[h][E_BUSINESS_OWNED] == 1 && g_BusinessInfo[h][E_BUSINESS_OWNER_ONLINE] == 0)
		{
			g_BusinessInfo[h][E_BUSINESS_BALANCE] += g_BusinessInfo[h][E_BUSINESS_INCOME];
			g_BusinessInfo[h][E_BUSINESS_INCOME] = 0;
			g_BusinessInfo[h][E_BUSINESS_CLIENTS] = 0;
			new donateBalance = g_BusinessInfo[h][E_BUSINESS_BALANCE]*20/100;
			if(g_BusinessInfo[h][E_BUSINESS_MAFIA] !=0 && g_BusinessInfo[h][E_BUSINESS_BALANCE] >=donateBalance)
			{
				switch(g_BusinessInfo[h][E_BUSINESS_MAFIA])
				{
					case 6:  g_MafiaBank[1] +=donateBalance;
					case 14:  g_MafiaBank[2] +=donateBalance;
					case 5:  g_MafiaBank[0] +=donateBalance;
				}
				g_BusinessInfo[h][E_BUSINESS_BALANCE] -= donateBalance;
			}
			new electricityBill = g_BusinessInfo[h][E_BUSINESS_PRICE] / 1000;
			if(g_BusinessInfo[h][E_BUSINESS_ELECTRICITY] >=electricityBill)  { g_BusinessInfo[h][E_BUSINESS_ELECTRICITY] -=electricityBill; } else { g_BusinessInfo[h][E_BUSINESS_LOCKED] = 1;}
			if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] <=0) { g_BusinessInfo[h][E_BUSINESS_LOCKED] = 1;}
			if(g_BusinessInfo[h][E_BUSINESS_LOCKED] == 1)
			{
				g_BusinessInfo[h][E_BUSINESS_CLOSED_HOURS] +=1;
			}
			if(g_BusinessInfo[h][E_BUSINESS_CLOSED_HOURS] >=15)
			{
				if(Account_Exists(g_BusinessInfo[h][E_BUSINESS_OWNER]))
				{
					new account = Account_Open(g_BusinessInfo[h][E_BUSINESS_OWNER]);
					Account_SetInt(account,"business",NO_BUSINESS);
					Account_SetInt(account,"login_notice",2);
					Account_Close(account);
				}
				ResetBusiness(h);
			}
		}
	}
	//--sbiz
	for(new fuelStation = 0; fuelStation < sizeof(g_FuelStationInfo); fuelStation++)
	{
		if(g_FuelStationInfo[fuelStation][E_FUEL_OWNED] == 1 && g_FuelStationInfo[fuelStation][E_FUEL_OWNER_ONLINE] == 0)
		{
			g_FuelStationInfo[fuelStation][E_FUEL_BALANCE] += g_FuelStationInfo[fuelStation][E_FUEL_INCOME];
			g_FuelStationInfo[fuelStation][E_FUEL_INCOME] = 0;
			new electricityBill = g_FuelStationInfo[fuelStation][E_FUEL_PRICE] / 1000;
			if(g_FuelStationInfo[fuelStation][E_FUEL_ELECTRICITY] >=electricityBill) { g_FuelStationInfo[fuelStation][E_FUEL_ELECTRICITY] -=electricityBill; } else { g_FuelStationInfo[fuelStation][E_FUEL_LOCKED] = 1;}
			if(g_FuelStationInfo[fuelStation][E_FUEL_STOCK] <=0) { g_FuelStationInfo[fuelStation][E_FUEL_LOCKED] = 1;}
			if(g_FuelStationInfo[fuelStation][E_FUEL_LOCKED] == 1)
			{
				g_FuelStationInfo[fuelStation][E_FUEL_CLOSED_HOURS] +=1;
			}
			if(g_FuelStationInfo[fuelStation][E_FUEL_CLOSED_HOURS] >=15)
			{
				if(Account_Exists(g_FuelStationInfo[fuelStation][E_FUEL_OWNER]))
				{
					new account = Account_Open(g_FuelStationInfo[fuelStation][E_FUEL_OWNER]);
					Account_SetInt(account,"business",NO_BUSINESS);
					Account_SetInt(account,"login_notice",2);
					Account_Close(account);
				}
				ResetFuelStation(fuelStation);
			}
		}
	}
	return true;
}

//----------------------------------------- ЗАГРУЗКА ФАЙЛОВ и СКРИПТОВ ---------
stock LoadBusinesses()
{
	new rows, tmp[256];
	new Cache:cachedRows = mysql_query(g_SqlHandle, "SELECT * FROM `businesses` ORDER BY `idx`");
	cache_get_row_count(rows);
	for (new index = 0; index < rows && index < sizeof(g_BusinessInfo); index++)
	{
		cache_get_value_name_int(index, "owned", g_BusinessInfo[index][E_BUSINESS_OWNED]);
		cache_get_value_name(index, "owner", tmp, sizeof(tmp));
		strmid(g_BusinessInfo[index][E_BUSINESS_OWNER], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof(tmp));
		strmid(g_BusinessInfo[index][E_BUSINESS_NAME], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "extortion", tmp, sizeof(tmp));
		strmid(g_BusinessInfo[index][E_BUSINESS_EXTORTION], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", g_BusinessInfo[index][E_BUSINESS_ENTRANCE_X]);
		cache_get_value_name_float(index, "entrance_y", g_BusinessInfo[index][E_BUSINESS_ENTRANCE_Y]);
		cache_get_value_name_float(index, "entrance_z", g_BusinessInfo[index][E_BUSINESS_ENTRANCE_Z]);
		cache_get_value_name_float(index, "exit_x", g_BusinessInfo[index][E_BUSINESS_EXIT_X]);
		cache_get_value_name_float(index, "exit_y", g_BusinessInfo[index][E_BUSINESS_EXIT_Y]);
		cache_get_value_name_float(index, "exit_z", g_BusinessInfo[index][E_BUSINESS_EXIT_Z]);
		cache_get_value_name_int(index, "price", g_BusinessInfo[index][E_BUSINESS_PRICE]);
		cache_get_value_name_int(index, "entrance_cost", g_BusinessInfo[index][E_BUSINESS_ENTRANCE_COST]);
		cache_get_value_name_int(index, "balance", g_BusinessInfo[index][E_BUSINESS_BALANCE]);
		cache_get_value_name_int(index, "locked", g_BusinessInfo[index][E_BUSINESS_LOCKED]);
		cache_get_value_name_int(index, "interior", g_BusinessInfo[index][E_BUSINESS_INTERIOR]);
		cache_get_value_name_int(index, "products", g_BusinessInfo[index][E_BUSINESS_PRODUCTS]);
		cache_get_value_name_int(index, "clients", g_BusinessInfo[index][E_BUSINESS_CLIENTS]);
		cache_get_value_name_int(index, "product_price", g_BusinessInfo[index][E_BUSINESS_PRODUCT_PRICE]);
		cache_get_value_name_int(index, "income", g_BusinessInfo[index][E_BUSINESS_INCOME]);
		cache_get_value_name_int(index, "goods_price", g_BusinessInfo[index][E_BUSINESS_GOODS_PRICE]);
		cache_get_value_name_float(index, "bar_x", g_BusinessInfo[index][E_BUSINESS_BAR_X]);
		cache_get_value_name_float(index, "bar_y", g_BusinessInfo[index][E_BUSINESS_BAR_Y]);
		cache_get_value_name_float(index, "bar_z", g_BusinessInfo[index][E_BUSINESS_BAR_Z]);
		cache_get_value_name_int(index, "mafia", g_BusinessInfo[index][E_BUSINESS_MAFIA]);
		cache_get_value_name_int(index, "world", g_BusinessInfo[index][E_BUSINESS_WORLD]);
		cache_get_value_name_int(index, "closed_hours", g_BusinessInfo[index][E_BUSINESS_CLOSED_HOURS]);
		cache_get_value_name_int(index, "electricity", g_BusinessInfo[index][E_BUSINESS_ELECTRICITY]);
		cache_get_value_name_int(index, "license", g_BusinessInfo[index][E_BUSINESS_LICENSE]);
		cache_get_value_name_int(index, "order_cost", g_BusinessInfo[index][E_BUSINESS_ORDER_COST]);
		cache_get_value_name_int(index, "order_paid", g_BusinessInfo[index][E_BUSINESS_ORDER_PAID]);
		cache_get_value_name_float(index, "angle", g_BusinessInfo[index][E_BUSINESS_ANGLE]);
		cache_get_value_name_int(index, "owner_online", g_BusinessInfo[index][E_BUSINESS_OWNER_ONLINE]);
	}
	cache_delete(cachedRows);
	printf("- businesses loaded: %i", rows);
	new string2[200];
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		g_BusinessInfo[h][E_BUSINESS_OWNER_ONLINE] = 0;
		if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] > 20000) { g_BusinessInfo[h][E_BUSINESS_PRODUCTS] = 20000; }
		Create3DText("{CCFF00}Вызвать меню:\n{FFFFFF}нажмите: 'F'",CYELLOW,g_BusinessInfo[h][E_BUSINESS_BAR_X], g_BusinessInfo[h][E_BUSINESS_BAR_Y], g_BusinessInfo[h][E_BUSINESS_BAR_Z],10.0,g_BusinessInfo[h][E_BUSINESS_WORLD],true);
		if(g_BusinessInfo[h][E_BUSINESS_OWNED] == 0)
		{
			switch(h)
			{
				case 0,1,2,3,4,5,34,35,28,36: CreateDynamicPickup(19132, 23, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]);
				default: CreateDynamicPickup(1318, 23, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]);
			}
			switch(h)
			{
				case 0,36,28,1,2,3,4,5,6,23: g_BusinessInfo[h][E_BUSINESS_PRICE] = 500000;
				case 7,8,9,10,11,16,17,18,19,20,21,22,24,25,26,27,29,30,31,32,33: g_BusinessInfo[h][E_BUSINESS_PRICE] = 200000;
				default: g_BusinessInfo[h][E_BUSINESS_PRICE] = 300000;
			}
			format(string2, sizeof(string2), "{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",g_BusinessInfo[h][E_BUSINESS_NAME],g_BusinessInfo[h][E_BUSINESS_PRICE]);
			g_BusinessInfo[h][E_BUSINESS_LABEL] = Create3DText(string2,CYELLOW,g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]+1.2,10.0,0,true);
			g_BusinessInfo[h][E_BUSINESS_LOCKED] = 1;
			g_BusinessInfo[h][E_BUSINESS_ENTRANCE_COST] = 100;
			g_BusinessInfo[h][E_BUSINESS_BALANCE] = 0;
			g_BusinessInfo[h][E_BUSINESS_PRODUCTS] = 0;
			g_BusinessInfo[h][E_BUSINESS_INCOME] = 0;
			g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] = 100;
			g_BusinessInfo[h][E_BUSINESS_UNDER_ATTACK] = 0;
			g_BusinessInfo[h][E_BUSINESS_ELECTRICITY] = 100;
			g_BusinessInfo[h][E_BUSINESS_LICENSE] = 0;
			g_BusinessInfo[h][E_BUSINESS_ORDER_COST] = 0;
			g_BusinessInfo[h][E_BUSINESS_ORDER_PAID] = 0;
			g_BusinessInfo[h][E_BUSINESS_MAFIA] = 0;
		}
		else if(g_BusinessInfo[h][E_BUSINESS_OWNED] == 1)
		{
			switch(h)
			{
				case 0,1,2,3,4,5,34,35: CreateDynamicPickup(19132, 23, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]);
				default: CreateDynamicPickup(1318, 23, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]);
			}
			switch(h)
			{
				case 0,1,2,3,4,5,34,35,28: format(string2,sizeof(string2), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i", g_BusinessInfo[h][E_BUSINESS_NAME], g_BusinessInfo[h][E_BUSINESS_OWNER],g_BusinessInfo[h][E_BUSINESS_ENTRANCE_COST]);
				default: format(string2,sizeof(string2), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный", g_BusinessInfo[h][E_BUSINESS_NAME], g_BusinessInfo[h][E_BUSINESS_OWNER]);
			}
			g_BusinessInfo[h][E_BUSINESS_LABEL] = Create3DText(string2,0x008080FF,g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]+1.2,10.0,0,true);
		}
	}
	return true;
}

stock LoadFuelStations()
{
	new rows, tmp[256];
	new Cache:cachedRows = mysql_query(g_SqlHandle, "SELECT * FROM `fillings` ORDER BY `idx`");
	cache_get_row_count(rows);
	for (new index = 0; index < rows && index < sizeof(g_FuelStationInfo); index++)
	{
		cache_get_value_name_int(index, "owned", g_FuelStationInfo[index][E_FUEL_OWNED]);
		cache_get_value_name(index, "owner", tmp, sizeof(tmp));
		strmid(g_FuelStationInfo[index][E_FUEL_OWNER], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof(tmp));
		strmid(g_FuelStationInfo[index][E_FUEL_NAME], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", g_FuelStationInfo[index][E_FUEL_ENTRANCE_X]);
		cache_get_value_name_float(index, "entrance_y", g_FuelStationInfo[index][E_FUEL_ENTRANCE_Y]);
		cache_get_value_name_float(index, "entrance_z", g_FuelStationInfo[index][E_FUEL_ENTRANCE_Z]);
		cache_get_value_name_int(index, "level_needed", g_FuelStationInfo[index][E_FUEL_LEVEL_NEEDED]);
		cache_get_value_name_int(index, "price", g_FuelStationInfo[index][E_FUEL_PRICE]);
		cache_get_value_name_int(index, "entrance_cost", g_FuelStationInfo[index][E_FUEL_ENTRANCE_COST]);
		cache_get_value_name_int(index, "balance", g_FuelStationInfo[index][E_FUEL_BALANCE]);
		cache_get_value_name_int(index, "locked", g_FuelStationInfo[index][E_FUEL_LOCKED]);
		cache_get_value_name_int(index, "map_icon", g_FuelStationInfo[index][E_FUEL_MAP_ICON]);
		cache_get_value_name_int(index, "stock", g_FuelStationInfo[index][E_FUEL_STOCK]);
		cache_get_value_name_int(index, "liter_price", g_FuelStationInfo[index][E_FUEL_LITER_PRICE]);
		cache_get_value_name_int(index, "income", g_FuelStationInfo[index][E_FUEL_INCOME]);
		cache_get_value_name_int(index, "mafia", g_FuelStationInfo[index][E_FUEL_MAFIA]);
		cache_get_value_name_int(index, "closed_hours", g_FuelStationInfo[index][E_FUEL_CLOSED_HOURS]);
		cache_get_value_name_int(index, "electricity", g_FuelStationInfo[index][E_FUEL_ELECTRICITY]);
		cache_get_value_name_int(index, "order_cost", g_FuelStationInfo[index][E_FUEL_ORDER_COST]);
		cache_get_value_name_int(index, "order_paid", g_FuelStationInfo[index][E_FUEL_ORDER_PAID]);
		cache_get_value_name_int(index, "license", g_FuelStationInfo[index][E_FUEL_LICENSE]);
		cache_get_value_name_int(index, "owner_online", g_FuelStationInfo[index][E_FUEL_OWNER_ONLINE]);
	}
	cache_delete(cachedRows);
	printf("- fillings loaded: %i", rows);
	new string2[200];
	for(new h = 0; h < sizeof(g_FuelStationInfo); h++)
	{
		if(g_FuelStationInfo[h][E_FUEL_STOCK] > 20000) { g_FuelStationInfo[h][E_FUEL_STOCK] = 20000; }
		g_FuelStationInfo[h][E_FUEL_OWNER_ONLINE] = 0;
		g_FuelStationInfo[h][E_FUEL_MAP_ICON] = CreateDynamicMapIcon(g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],56,0);
		if(g_FuelStationInfo[h][E_FUEL_OWNED] == 0)
		{
			g_FuelStationInfo[h][E_FUEL_PRICE] = 200000;
			g_FuelStationInfo[h][E_FUEL_LOCKED] = 1;
			g_FuelStationInfo[h][E_FUEL_BALANCE] = 0;
			g_FuelStationInfo[h][E_FUEL_INCOME] = 0;
			g_FuelStationInfo[h][E_FUEL_STOCK] = 0;
			g_FuelStationInfo[h][E_FUEL_LICENSE] = 0;
			g_FuelStationInfo[h][E_FUEL_ELECTRICITY] = 100;
			g_FuelStationInfo[h][E_FUEL_LITER_PRICE] = 100;
			format(string2, sizeof(string2), "{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",g_FuelStationInfo[h][E_FUEL_NAME],g_FuelStationInfo[h][E_FUEL_PRICE]);
			g_FuelStationInfo[h][E_FUEL_LABEL] = Create3DText(string2,CYELLOW,g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],10.0,0,true);
		}
		else if(g_FuelStationInfo[h][E_FUEL_OWNED] == 1)
		{
			format(string2,sizeof(string2), "{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i", g_FuelStationInfo[h][E_FUEL_NAME], g_FuelStationInfo[h][E_FUEL_OWNER],g_FuelStationInfo[h][E_FUEL_LITER_PRICE]);
			g_FuelStationInfo[h][E_FUEL_LABEL] = Create3DText(string2,0x008080FF,g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],5.0,0,true);
		}
	}
	return true;
}

stock ShowFuelStationStats(playerid,targetid)
{
	if(!IsPlayerConnected(playerid))return true;
	new electricityBill = g_FuelStationInfo[targetid][E_FUEL_PRICE] / 1000;
	new menuText[700];
	new text1[20],text2[20];
	for(new h = 0; h < sizeof(g_FuelStationInfo); h++)
	{
		if(g_FuelStationInfo[targetid][E_FUEL_LOCKED]) { text1 = "Закрыт"; } else { text1 = "Открыт"; }
		if(g_FuelStationInfo[targetid][E_FUEL_LICENSE]) { text2 = "Есть"; } else { text2 = "Отсутствует"; }
		format(menuText,sizeof(menuText),"{FFFFFF}№ {2BE809}%i\n{FFFFFF}Автозаправка: {2BE809}%s\n\n{FFFFFF}Всего заработано: {2BE809}$%i\t{FFFFFF}В этот час: {2BE809}$%i\n{FFFFFF}Цена за 1л топлива: {2BE809}%i\n\n{FFFFFF}Плата за электричество: {2BE809}$%i\n{FFFFFF}Лицензия: {2BE809}%s\n\n{FFFFFF}Состояние: {2BE809}%s\n{FFFFFF}Баланс банка для оплаты электорэнергии: {2BE809}%i\n{FFFFFF}Топливо: {2BE809}%i / 20000 {FFFFFF}литров\n{FFFFFF}Автозаправка закрыта: {2BE809}%i из 15 {FFFFFF}часов",
			targetid,g_FuelStationInfo[targetid][E_FUEL_NAME],g_FuelStationInfo[targetid][E_FUEL_BALANCE],g_FuelStationInfo[targetid][E_FUEL_INCOME],g_FuelStationInfo[targetid][E_FUEL_LITER_PRICE],electricityBill,text2,text1,g_FuelStationInfo[targetid][E_FUEL_ELECTRICITY],g_FuelStationInfo[targetid][E_FUEL_STOCK],g_FuelStationInfo[targetid][E_FUEL_CLOSED_HOURS]);
		Dialog_Message(playerid, "{30C3F0}Статистика автозаправки:", menuText, BUTTON_HIDE);
	}
	return true;
}

stock ShowBusinessStats(playerid,targetid)
{
	if(!IsPlayerConnected(playerid))return true;
	new electricityBill = g_BusinessInfo[targetid][E_BUSINESS_PRICE] / 1000;
	new text1[20],text2[20],text3[20];
	if(g_BusinessInfo[targetid][E_BUSINESS_LOCKED]) { text1 = "Закрыт"; } else { text1 = "Открыт"; }
	if(g_BusinessInfo[targetid][E_BUSINESS_LICENSE]) { text2 = "Есть"; } else { text2 = "Отсутствует"; }
	new menuText[700];
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		switch(g_BusinessInfo[targetid][E_BUSINESS_MAFIA])
		{
			case 6: { text3 = "Yakuza"; }
			case 14: { text3 = "Русская мафия"; }
			case 5: { text3 = "LCN"; }
			default: { text3 = "Нет"; }
		}
		format(menuText,sizeof(menuText),"{FFFFFF}№ {2BE809}%i\n{FFFFFF}Название: {2BE809}%s\n\n{FFFFFF}Всего заработано: {2BE809}$%i\t{FFFFFF}В этот час: {2BE809}$%i\nКлиентов в час: {2BE809}%i\n\n{FFFFFF}Плата за электричество: {2BE809}$%i\n{FFFFFF}Лицензия: {2BE809}%s\n{FFFFFF}Цена товара: {2BE809}%i\n{FFFFFF}Под контролем: {2BE809}%s \n\n{FFFFFF}Состояние: {2BE809}%s\n{FFFFFF}Баланс банка для оплаты электроэнергии: {2BE809}%i\n{FFFFFF}Продукты: {2BE809}%i / 20000\n{FFFFFF}Бизнес закрыт: {2BE809}%i из 15 ч.",
			targetid,g_BusinessInfo[targetid][E_BUSINESS_NAME],g_BusinessInfo[targetid][E_BUSINESS_BALANCE],g_BusinessInfo[targetid][E_BUSINESS_INCOME],g_BusinessInfo[targetid][E_BUSINESS_CLIENTS],electricityBill,text2,g_BusinessInfo[targetid][E_BUSINESS_GOODS_PRICE],text3,text1,g_BusinessInfo[targetid][E_BUSINESS_ELECTRICITY],g_BusinessInfo[targetid][E_BUSINESS_PRODUCTS],g_BusinessInfo[targetid][E_BUSINESS_CLOSED_HOURS]);
		Dialog_Message(playerid, "{30C3F0}Статистика бизнеса", menuText, BUTTON_HIDE);
	}
	return true;
}

stock UpdateFuelStations()
{
	new string2[150];
	for(new h = 0; h < sizeof(g_FuelStationInfo); h++)
	{
		if(g_FuelStationInfo[h][E_FUEL_OWNED] == 0)
		{
			DestroyDynamicMapIcon(g_FuelStationInfo[h][E_FUEL_MAP_ICON]);
			Delete3DText(g_FuelStationInfo[h][E_FUEL_LABEL]);
			g_FuelStationInfo[h][E_FUEL_MAP_ICON] = CreateDynamicMapIcon(g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],48,0);
			format(string2, sizeof(string2), "{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",g_FuelStationInfo[h][E_FUEL_NAME],g_FuelStationInfo[h][E_FUEL_PRICE]);
			g_FuelStationInfo[h][E_FUEL_LABEL] = Create3DText(string2,CYELLOW,g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],10.0,0,true);
		}
		if(g_FuelStationInfo[h][E_FUEL_OWNED] == 1)
		{
			DestroyDynamicMapIcon(g_FuelStationInfo[h][E_FUEL_MAP_ICON]);
			Delete3DText(g_FuelStationInfo[h][E_FUEL_LABEL]);
			g_FuelStationInfo[h][E_FUEL_MAP_ICON] = CreateDynamicMapIcon(g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],48,0);
			format(string2,sizeof(string2), "{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i", g_FuelStationInfo[h][E_FUEL_NAME], g_FuelStationInfo[h][E_FUEL_OWNER],g_FuelStationInfo[h][E_FUEL_LITER_PRICE]);
			g_FuelStationInfo[h][E_FUEL_LABEL] = Create3DText(string2,0x008080FF,g_FuelStationInfo[h][E_FUEL_ENTRANCE_X], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[h][E_FUEL_ENTRANCE_Z],5.0,0,true);
		}
	}
	return true;
}

stock CanFactionOwnBusiness(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_BIKER ,9 ,8,F_NONE : return true;  }
	return false;
}

stock ResetBusiness(business)
{
	new string[150];
	strmid(g_BusinessInfo[business][E_BUSINESS_OWNER], "The State", 0, strlen("The State"), 255);
	strmid(g_BusinessInfo[business][E_BUSINESS_EXTORTION], "No-one", 0, strlen("No-one"), 255);
	g_BusinessInfo[business][E_BUSINESS_LOCKED] = 1;
	g_BusinessInfo[business][E_BUSINESS_OWNER_ONLINE] = 0;
	g_BusinessInfo[business][E_BUSINESS_OWNED] = 0;
	g_BusinessInfo[business][E_BUSINESS_PRODUCTS] = 0;
	g_BusinessInfo[business][E_BUSINESS_CLOSED_HOURS] = 0;
	g_BusinessInfo[business][E_BUSINESS_ELECTRICITY] = 0;
	g_BusinessInfo[business][E_BUSINESS_BALANCE] = 0;
	g_BusinessInfo[business][E_BUSINESS_LICENSE] = 0;
	g_BusinessInfo[business][E_BUSINESS_INCOME] = 0;
	g_BusinessInfo[business][E_BUSINESS_MAFIA] = 0;
	g_BusinessInfo[business][E_BUSINESS_ELECTRICITY] = 0;
	g_BusinessInfo[business][E_BUSINESS_LICENSE] = 0;
	g_BusinessInfo[business][E_BUSINESS_ORDER_COST] = 0;
	g_BusinessInfo[business][E_BUSINESS_ORDER_PAID] = 0;
	g_BusinessInfo[business][E_BUSINESS_UNDER_ATTACK] = 0;
	g_BusinessInfo[business][E_BUSINESS_ENTRANCE_COST] = 10;
	format(string, sizeof(string), "{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",g_BusinessInfo[business][E_BUSINESS_NAME],g_BusinessInfo[business][E_BUSINESS_PRICE]);
	Update3DText(g_BusinessInfo[business][E_BUSINESS_LABEL], CYELLOW, string);
	return true;
}

stock ResetFuelStation(business)
{
	new string[140];
	g_FuelStationInfo[business][E_FUEL_LOCKED] = 1;
	g_FuelStationInfo[business][E_FUEL_OWNED] = 0;
	g_FuelStationInfo[business][E_FUEL_OWNER_ONLINE] = 0;
	g_FuelStationInfo[business][E_FUEL_CLOSED_HOURS] = 0;
	g_FuelStationInfo[business][E_FUEL_ELECTRICITY] = 0;
	g_FuelStationInfo[business][E_FUEL_STOCK] = 0;
	g_FuelStationInfo[business][E_FUEL_BALANCE] = 0;
	g_FuelStationInfo[business][E_FUEL_INCOME] = 0;
	g_FuelStationInfo[business][E_FUEL_ORDER_COST] = 0;
	g_FuelStationInfo[business][E_FUEL_ORDER_PAID] = 0;
	strmid(g_FuelStationInfo[business][E_FUEL_OWNER], "The State", 0, strlen("The State"), 255);
	format(string, sizeof(string), "{D5F026}Бизнес продаётся\n{8ACF30}%s\n{D5F026}Гос. Цена: %i\nКупить: /buybiz",g_FuelStationInfo[business][E_FUEL_NAME],g_FuelStationInfo[business][E_FUEL_PRICE]);
	Update3DText(g_FuelStationInfo[business][E_FUEL_LABEL], CYELLOW, string);
	return true;
}
