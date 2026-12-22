/*
	SRL - property/workshops
	Автомастерские и тюнинг
*/
#if defined _srl_property_workshops_included
	#endinput
#endif
#define _srl_property_workshops_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerDisconnect(playerid, reason)
{
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] !=255)
	{
		g_WorkshopInfo[g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]][E_WORKSHOP_OWNER_ONLINE] = 0;
	}
	return 1;
}

DialogResponse:TuneSave(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)
	{
		SendClientMessage(playerid,-1,"Вы отменили сохранение тюнинга.");
		TogglePlayerControllable(playerid, true);
		return true;
	}
	if(g_TuningShop[playerid] == 1)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_WorkshopInfo[0][E_WORKSHOP_TUNING_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_PlayerInfo[playerid][E_PLAYER_CASH]-=g_WorkshopInfo[0][E_WORKSHOP_TUNING_PRICE];
		ShowMoneyChange(playerid, -g_WorkshopInfo[0][E_WORKSHOP_TUNING_PRICE]);
		g_WorkshopInfo[0][E_WORKSHOP_BALANCE] += g_WorkshopInfo[0][E_WORKSHOP_TUNING_PRICE];  g_WorkshopInfo[0][E_WORKSHOP_CLIENTS] += 1;
	}
	else if(g_TuningShop[playerid] == 3)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_WorkshopInfo[1][E_WORKSHOP_TUNING_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_PlayerInfo[playerid][E_PLAYER_CASH]-=g_WorkshopInfo[1][E_WORKSHOP_TUNING_PRICE];
		ShowMoneyChange(playerid, -g_WorkshopInfo[1][E_WORKSHOP_TUNING_PRICE]);
		g_WorkshopInfo[1][E_WORKSHOP_BALANCE] += g_WorkshopInfo[1][E_WORKSHOP_TUNING_PRICE];  g_WorkshopInfo[1][E_WORKSHOP_CLIENTS] += 1;
	}
	else if(g_TuningShop[playerid] == 2)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_WorkshopInfo[2][E_WORKSHOP_TUNING_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_PlayerInfo[playerid][E_PLAYER_CASH]-=g_WorkshopInfo[2][E_WORKSHOP_TUNING_PRICE];
		ShowMoneyChange(playerid, -g_WorkshopInfo[2][E_WORKSHOP_TUNING_PRICE]);
		g_WorkshopInfo[2][E_WORKSHOP_BALANCE] += g_WorkshopInfo[2][E_WORKSHOP_TUNING_PRICE];  g_WorkshopInfo[2][E_WORKSHOP_CLIENTS] += 1;
	}
	new component[13];
	component[0] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_SPOILER);
	component[1] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_NITRO);
	component[2] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_WHEELS);
	component[3] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_HYDRAULICS);
	component[4] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_FRONT_BUMPER);
	component[5] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_REAR_BUMPER);
	component[6] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_HOOD);
	component[7] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_ROOF);
	component[8] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_SIDESKIRT);
	component[9] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_LAMPS);
	component[10] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_EXHAUST);
	component[11] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid),  CARMODTYPE_VENT_RIGHT);
	component[12] = GetVehicleComponentInSlot(GetPlayerVehicleID(playerid), CARMODTYPE_VENT_LEFT);
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2] = component[0];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6] = component[1];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0] = component[2];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7] = component[3];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3] = component[4];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4] = component[5];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1] = component[6];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5] = component[7];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8] = component[8];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9] = component[9];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10] = component[10];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11] = component[11];
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12] = component[12];
	TogglePlayerControllable(playerid, true);
	SendClientMessage(playerid,CYELLOW,"Тюнинг успешно сохранён");
	return true;
}

DialogCreate:TuneRemove(playerid)
{
	return Dialog_Open(playerid, Dialog:TuneRemove, DIALOG_STYLE_MSGBOX, "{30C3F0}Удаление тюнинга:",
		"{FFFFFF}Хотите удалить весь тюнинг со своего ТС?",
		BUTTON_NO, BUTTON_YES);
}

DialogResponse:TuneRemove(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)
	{
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11]);
		RemoveVehicleComponent(GetPlayerVehicleID(playerid),g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12]);
		ResetPlayerCarTuning(playerid);
		SendClientMessage(playerid, CBLUEE, "Вы удалили весь тюнинг с ТС");
		return true;
	}
	else return true;
}

DialogResponse:TuneRentTransfer(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской."); // audit bug: array index
	if(!response) return callcmd::tpanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:TuneRentTransfer, DIALOG_STYLE_INPUT, "{30C3F0}Перевод на счёт аренды:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 100000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 100000");
	if(g_PlayerInfo[playerid][E_PLAYER_BANK] < amount) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
	g_PlayerInfo[playerid][E_PLAYER_BANK] -= amount;
	g_WorkshopInfo[property][E_WORKSHOP_RENT] +=amount;
	SendClientMessage(playerid, CBLUEE, "Вы внесли на счёт оплаты помещения $%i. На счету: $%i", amount,g_WorkshopInfo[property][E_WORKSHOP_RENT]);
	return true;
}

DialogResponse:TuneTakeMoney(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской."); // audit bug: array index
	if(!response) return callcmd::tpanel(playerid, "");
	if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:TuneTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Снять деньги:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_CANCEL);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 1000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");
	new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
	if(g_WorkshopInfo[property][E_WORKSHOP_BALANCE] < amount) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerMoneyAC(playerid,amount);
	g_WorkshopInfo[property][E_WORKSHOP_BALANCE] -=amount;
	SendClientMessage(playerid, CBLUEE, "Вы сняли со счёта автомастерской $%i. На счету осталось: $%i", amount,g_WorkshopInfo[property][E_WORKSHOP_BALANCE]);
	return true;
}

DialogCreate:TuneSetPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:TuneSetPrice, DIALOG_STYLE_INPUT, "{30C3F0}Цена тюнинга:",
		MSG_ENTER_SUM,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:TuneSetPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской."); // audit bug: array index
	if(!response) return callcmd::tpanel(playerid, "");
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:TuneSetPrice);
	new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
	new amount;
	amount = strval(inputtext);
	if(amount < 1000 || amount > 500000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1000 - 500000");
	g_WorkshopInfo[property][E_WORKSHOP_TUNING_PRICE] =amount;
	SendClientMessage(playerid, CBLUEE, "Вы установили цену за тюнинг в размере $%i", amount);
	return true;
}

DialogResponse:TunePanel(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской."); // audit bug: array index
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Open(playerid, Dialog:TuneRentTransfer, DIALOG_STYLE_INPUT, "{30C3F0}Перевод на счёт аренды:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 2: Dialog_Open(playerid, Dialog:TuneTakeMoney, DIALOG_STYLE_INPUT, "{30C3F0}Снять деньги:", MSG_ENTER_SUM, BUTTON_OK, BUTTON_BACK);
		case 1:
			{
				new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
				if(g_WorkshopInfo[property][E_WORKSHOP_LOCKED] == 1)
				{
					if(g_WorkshopInfo[property][E_WORKSHOP_RENT] <=0) return SendClientMessage(playerid, CGRADD, "Чтобы открыть мастерскую, пополните счёт аренды помещения");
					g_WorkshopInfo[property][E_WORKSHOP_LOCKED] = 0;
					callcmd::tpanel(playerid, "");
					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
				if(g_WorkshopInfo[property][E_WORKSHOP_LOCKED] == 0)
				{
					g_WorkshopInfo[property][E_WORKSHOP_LOCKED] = 1;
					callcmd::tpanel(playerid, "");
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					return true;
				}
			}
		case 3: Dialog_Show(playerid, Dialog:WorkshopSell);
		case 4: Dialog_Show(playerid, Dialog:TuneSetPrice);
		case 5: callcmd::stats(playerid, "");
	}
	return true;
}

DialogCreate:WorkshopForSale(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopForSale, DIALOG_STYLE_MSGBOX, "{32F20C}Автомастерская продаётся:",
		"Стоимость автомастерской: 2000 000$\nЖелаете купить автомастерскую?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:WorkshopForSale(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
	{
		SendClientMessage(playerid,CORANGE,"На ваш аккаунт наложены ограничения.");
		SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, "Вам необходим 5 уровень");
	if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS) return SendClientMessage(playerid, CGRADD, "Вы бизнесмен.");
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return SendClientMessage(playerid, CGRADD, "Автомастерские могут покупать только граждане");
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] != 255)return SendClientMessage(playerid, CGRADD, "У вас уже есть автомастерская.");
	new Float:oldX, Float:oldY, Float:oldZ;
	GetPlayerPos(playerid, oldX, oldY, oldZ);
	for(new b = 0; b < sizeof(g_WorkshopInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.0, g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_Z]) && g_WorkshopInfo[b][E_WORKSHOP_OWNED] == 0)
		{
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] > g_WorkshopInfo[b][E_WORKSHOP_PRICE])
			{
				g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] = b;
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
				g_WorkshopInfo[b][E_WORKSHOP_OWNED] = 1;
				g_WorkshopInfo[b][E_WORKSHOP_LOCKED] = 1;
				g_WorkshopInfo[b][E_WORKSHOP_OWNER_ONLINE] = 1;
				g_WorkshopInfo[b][E_WORKSHOP_RENT] = 0;
				g_WorkshopInfo[b][E_WORKSHOP_BALANCE] = 0;
				g_WorkshopInfo[b][E_WORKSHOP_CLIENTS]  = 0;
				strmid(g_WorkshopInfo[b][E_WORKSHOP_OWNER], PLAYER_NAME(playerid), 0, strlen(PLAYER_NAME(playerid)), 255);
				GivePlayerMoneyAC(playerid,-g_WorkshopInfo[b][E_WORKSHOP_PRICE]);
				PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
				SendClientMessage(playerid, -1,"Поздравляем вас с покупкой автомастерской %s.", g_WorkshopInfo[b][E_WORKSHOP_NAME]);
				SendClientMessage(playerid, 0x00D900C8, "Каждый час, даже когда вас нет в игре, с вашей мастерской будет взыматься плата за аренду в размере 500$");
				SendClientMessage(playerid, 0x00D900C8, "Помощь: /menu - Команды сервера - Автомастерские  ");
				SendClientMessage(playerid, -1, "Панель управления автомастерской /tpanel");
				format(string,sizeof(string), "{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s", g_WorkshopInfo[b][E_WORKSHOP_NAME], g_WorkshopInfo[b][E_WORKSHOP_OWNER]);
				Update3DText(g_WorkshopInfo[b][E_WORKSHOP_LABEL], 0x008080FF, string);
				return true;
			}
			else return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		}
	}
	return true;
}

DialogCreate:WorkshopSell(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopSell, DIALOG_STYLE_MSGBOX, "{30C3F0}Продажа автомастерской",
		"{FF6347}Вы уверены что хотите продать автомастерскую?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:WorkshopSell(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, "У вас нет автомастерской."); // audit bug: array index
	new string[256];
	if(!response) return callcmd::tpanel(playerid, "");
	if(strcmp(PLAYER_NAME(playerid), g_WorkshopInfo[g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]][E_WORKSHOP_OWNER], true) == 0)
	{
		new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
		if (!IsPlayerInRangeOfPoint(playerid, 3.0, g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не у своей автомастерской.");
		g_WorkshopInfo[property][E_WORKSHOP_OWNED] = 0;
		g_WorkshopInfo[property][E_WORKSHOP_OWNER_ONLINE] = 0;
		strmid(g_WorkshopInfo[property][E_WORKSHOP_OWNER], "The State", 0, strlen("The State"), 255);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, CYELLOW, "Вы продали автомастерскую за $%i, деньги переведены в банк",g_WorkshopInfo[property][E_WORKSHOP_RENT]+g_WorkshopInfo[property][E_WORKSHOP_BALANCE]+g_WorkshopInfo[property][E_WORKSHOP_PRICE]);
		g_PlayerInfo[playerid][E_PLAYER_BANK] += g_WorkshopInfo[property][E_WORKSHOP_RENT]+g_WorkshopInfo[property][E_WORKSHOP_BALANCE]+g_WorkshopInfo[property][E_WORKSHOP_PRICE];
		format(string, sizeof(string), "{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",g_WorkshopInfo[property][E_WORKSHOP_NAME],g_WorkshopInfo[property][E_WORKSHOP_PRICE]);
		Update3DText(g_WorkshopInfo[property][E_WORKSHOP_LABEL], CYELLOW, string);
		g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] = 255;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);
}

CMD:tinfo(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255)  return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);
	ShowWorkshopStats(playerid,g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]);
	return true;
}

CMD:tpanel(playerid, const params[]) // audit pawn.cmd
{
	if( g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] == 255) return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);
	new property = g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
	if(!IsPlayerInRangeOfPoint(playerid, 15.0, g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[property][E_WORKSHOP_ENTRANCE_Z])) return SendClientMessage(playerid, CGRADD, "Вы не рядом с мастерской.");
	if(property == 255)  return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);
	Dialog_Open(playerid, Dialog:TunePanel, DIALOG_STYLE_LIST, "{30C3F0}Панель управления:", "1. Внести деньги за аренду помещения\n2. {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} мастерскую\n3. Снять деньги с банка мастерской\n4. Продать мастерскую\n5. Установить цену за тюнинг\n6. Статистика мастерской", BUTTON_NEXT, BUTTON_CANCEL);
	return true;
}

//----------------------- Разбитый payday
stock ProcessWorkshopBills()
{
	new string[128];
	for(new h = 0; h < sizeof(g_WorkshopInfo); h++)
	{
		if(g_WorkshopInfo[h][E_WORKSHOP_OWNED] == 1 && g_WorkshopInfo[h][E_WORKSHOP_OWNER_ONLINE] == 0)
		{
			g_WorkshopInfo[h][E_WORKSHOP_RENT] -= 500;
		}
		if(g_WorkshopInfo[h][E_WORKSHOP_RENT] <= 0 && g_WorkshopInfo[h][E_WORKSHOP_OWNED] == 1)
		{
			if(Account_Exists(g_WorkshopInfo[h][E_WORKSHOP_OWNER]))
			{
				new account = Account_Open(g_WorkshopInfo[h][E_WORKSHOP_OWNER]);
				Account_SetInt(account,"workshop",255);
				Account_Close(account);
			}
			g_WorkshopInfo[h][E_WORKSHOP_LOCKED] = 1;
			g_WorkshopInfo[h][E_WORKSHOP_OWNED] = 0;
			g_WorkshopInfo[h][E_WORKSHOP_BALANCE] = 0;
			g_WorkshopInfo[h][E_WORKSHOP_RENT] = 0;
			strmid(g_WorkshopInfo[h][E_WORKSHOP_OWNER], "The State", 0, strlen("The State"), 255);
			format(string, sizeof(string), "{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",g_WorkshopInfo[h][E_WORKSHOP_NAME],g_WorkshopInfo[h][E_WORKSHOP_PRICE]);
			Update3DText(g_WorkshopInfo[h][E_WORKSHOP_LABEL], CYELLOW, string);
			g_WorkshopInfo[h][E_WORKSHOP_RENT] = 0;
		}
	}
	return true;
}

stock LoadWorkshops()
{
	new rows, tmp[256];
	new Cache:cachedRows = mysql_query(g_SqlHandle, "SELECT * FROM `garages` ORDER BY `idx`");
	cache_get_row_count(rows);
	for (new index = 0; index < rows && index < sizeof(g_WorkshopInfo); index++)
	{
		cache_get_value_name_int(index, "owned", g_WorkshopInfo[index][E_WORKSHOP_OWNED]);
		cache_get_value_name(index, "owner", tmp, sizeof(tmp));
		strmid(g_WorkshopInfo[index][E_WORKSHOP_OWNER], tmp, 0, strlen(tmp), 255);
		cache_get_value_name(index, "name", tmp, sizeof(tmp));
		strmid(g_WorkshopInfo[index][E_WORKSHOP_NAME], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_float(index, "entrance_x", g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_X]);
		cache_get_value_name_float(index, "entrance_y", g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_Y]);
		cache_get_value_name_float(index, "entrance_z", g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_Z]);
		cache_get_value_name_float(index, "exit_x", g_WorkshopInfo[index][E_WORKSHOP_EXIT_X]);
		cache_get_value_name_float(index, "exit_y", g_WorkshopInfo[index][E_WORKSHOP_EXIT_Y]);
		cache_get_value_name_float(index, "exit_z", g_WorkshopInfo[index][E_WORKSHOP_EXIT_Z]);
		cache_get_value_name_int(index, "price", g_WorkshopInfo[index][E_WORKSHOP_PRICE]);
		cache_get_value_name_int(index, "world", g_WorkshopInfo[index][E_WORKSHOP_WORLD]);
		cache_get_value_name_int(index, "locked", g_WorkshopInfo[index][E_WORKSHOP_LOCKED]);
		cache_get_value_name_int(index, "clients", g_WorkshopInfo[index][E_WORKSHOP_CLIENTS]);
		cache_get_value_name_int(index, "tuning_price", g_WorkshopInfo[index][E_WORKSHOP_TUNING_PRICE]);
		cache_get_value_name_int(index, "rent", g_WorkshopInfo[index][E_WORKSHOP_RENT]);
		cache_get_value_name_int(index, "balance", g_WorkshopInfo[index][E_WORKSHOP_BALANCE]);
		cache_get_value_name_int(index, "owner_online", g_WorkshopInfo[index][E_WORKSHOP_OWNER_ONLINE]);
		cache_get_value_name_int(index, "mafia", g_WorkshopInfo[index][E_WORKSHOP_MAFIA]);
	}
	cache_delete(cachedRows);
	printf("- garages loaded: %i", rows);
	new string2[200];
	for(new h = 0; h < sizeof(g_WorkshopInfo); h ++)
	{
		g_WorkshopInfo[h][E_WORKSHOP_OWNER_ONLINE] = 0;
		g_WorkshopInfo[h][E_WORKSHOP_PRICE] = 2000000;
		if(g_WorkshopInfo[h][E_WORKSHOP_OWNED] == 0)
		{
			g_WorkshopInfo[h][E_WORKSHOP_TUNING_PRICE] = 100000;
			CreateDynamicPickup(1239, 23, g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Z]);
			format(string2, sizeof(string2), "{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",g_WorkshopInfo[h][E_WORKSHOP_NAME],g_WorkshopInfo[h][E_WORKSHOP_PRICE]);
			g_WorkshopInfo[h][E_WORKSHOP_LOCKED] = 1;
			g_WorkshopInfo[h][E_WORKSHOP_LABEL] = Create3DText(string2,CYELLOW,g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Z]+1.2,10.0,0,true);
		}
		else if(g_WorkshopInfo[h][E_WORKSHOP_OWNED] == 1)
		{
			CreateDynamicPickup(1239, 23, g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Z]);
			format(string2,sizeof(string2), "{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s", g_WorkshopInfo[h][E_WORKSHOP_NAME], g_WorkshopInfo[h][E_WORKSHOP_OWNER]);
			g_WorkshopInfo[h][E_WORKSHOP_LABEL] = Create3DText(string2,0x008080FF,g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Z]+1.2,10.0,0,true);
		}
		CreateDynamicMapIcon(g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[h][E_WORKSHOP_ENTRANCE_Z],27,0);
	}
	return true;
}

stock ShowWorkshopStats(playerid,targetid)
{
	if(!IsPlayerConnected(playerid))return true;
	new text1[20];
	new menuText[512];
	if(g_WorkshopInfo[targetid][E_WORKSHOP_LOCKED]) { text1 = "Закрыта"; } else { text1 = "Открыта"; }
	format(menuText,sizeof(menuText),"{FFFFFF}№ {65F734}%i\n{FFFFFF}Название: {65F734}%s\n{FFFFFF}Владелец: {65F734}%s\n{FFFFFF}Клиентов обслужено: {65F734}%i ч.\n{FFFFFF}Стоимость тюнинга: {65F734}$%i\n\n{FFFFFF}На счету: {65F734}$%i\n{FFFFFF}Баланс для оплаты аренды: {65F734}$%i\n\n{FFFFFF}Состояние открытия: {65F734}%s",
		targetid,g_WorkshopInfo[targetid][E_WORKSHOP_NAME],g_WorkshopInfo[targetid][E_WORKSHOP_OWNER],g_WorkshopInfo[targetid][E_WORKSHOP_CLIENTS],g_WorkshopInfo[targetid][E_WORKSHOP_TUNING_PRICE],g_WorkshopInfo[targetid][E_WORKSHOP_BALANCE],g_WorkshopInfo[targetid][E_WORKSHOP_RENT],text1);
	Dialog_Message(playerid, "{30C3F0}Статистика мастерской:", menuText, BUTTON_HIDE);
	return true;
}
