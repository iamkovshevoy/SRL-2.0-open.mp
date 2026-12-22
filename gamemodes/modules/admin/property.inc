/*
	SRL - admin/property
	Редакторы домов, бизнесов, заправок и мастерских
*/
#if defined _srl_admin_property_included
	#endinput
#endif
#define _srl_admin_property_included

DialogCreate:BizEditor(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор бизнеса",
		"- Цена\n- Кол-во продуктов\n- Виртуальный мир\n- Баланс\n- Название\n- Цена входа\n- В часу заработано\n- Интеръер\n- Открыть / Закрыть\n- Крыша\n- Часы простоя\n- Баланс электроэнергиии\n- Статистика\n- Продать бизнес",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:BizEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:BizEditPrice);
		case 1:	Dialog_Show(playerid, Dialog:BizEditProducts);
		case 2: Dialog_Show(playerid, Dialog:BizEditWorld);
		case 3: Dialog_Show(playerid, Dialog:BizEditBalance);
		case 4:	Dialog_Show(playerid, Dialog:BizEditName);
		case 5:	Dialog_Show(playerid, Dialog:BizEditEntryPrice);
		case 6:	Dialog_Show(playerid, Dialog:BizEditHourIncome);
		case 7: Dialog_Show(playerid, Dialog:BizEditInterior);
		case 8: Dialog_Show(playerid, Dialog:BizEditOpenClose);
		case 9:	Dialog_Show(playerid, Dialog:BizEditRoof);
		case 10: Dialog_Show(playerid, Dialog:IdleHours);
		case 11: Dialog_Show(playerid, Dialog:EnergyBalance);
		case 12: ShowBusinessStats(playerid,g_EditedProperty[playerid]);
		case 13:
			{
				format(string, sizeof(string), "/asellbiz %i", g_EditedProperty[playerid]);
				PC_EmulateCommand(playerid,string);
				return true;
			}
	}
	return true;
}

DialogCreate:BizEditPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditPrice, DIALOG_STYLE_INPUT, "Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//цена
	if(!response)return callcmd::redit(playerid, "");
	if(!strlen(inputtext)) return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Цена установлена: %i",value);
	return true;
}

DialogCreate:BizEditProducts(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditProducts, DIALOG_STYLE_INPUT, "Продукты:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditProducts(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//Продукты
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_PRODUCTS] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Продукты %i",value);
	return true;
}

DialogCreate:BizEditWorld(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditWorld, DIALOG_STYLE_INPUT, "Вирт мир:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditWorld(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_WORLD] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса: - Виртуальный мир: %i",value);
	return true;
}

DialogCreate:BizEditBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditBalance, DIALOG_STYLE_INPUT, "Счёт:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//виртуальны
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_BALANCE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Баланс: %i",value);
	return true;
}

DialogCreate:BizEditName(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditName, DIALOG_STYLE_INPUT, "Название:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditName(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	//Название
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	strmid(g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_NAME], inputtext, 0, strlen(inputtext), 255);
	switch(g_EditedProperty[playerid])
	{
		case 0,1,2,3,4,5,34,35,28: format(string,sizeof(string), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i", g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_NAME], g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_OWNER],g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_ENTRANCE_COST]);
		default: format(string,sizeof(string), "{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный", g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_NAME], g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_OWNER]);
	}
	Update3DText(g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_LABEL], 0x008080FF, string);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Название: %.100s",inputtext);
	return true;
}

DialogCreate:BizEditEntryPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditEntryPrice, DIALOG_STYLE_INPUT, "Цена входа:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditEntryPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//вход
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_ENTRANCE_COST] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Цена входа: %i",value);
	return true;
}

DialogCreate:BizEditHourIncome(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditHourIncome, DIALOG_STYLE_INPUT, "В часу заработано:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditHourIncome(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_INCOME] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Заработано за час: %i",value);
	return true;
}

DialogCreate:BizEditInterior(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditInterior, DIALOG_STYLE_INPUT, "Интеръер:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditInterior(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_INTERIOR] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Интеръер: %i",value);
	return true;
}

DialogCreate:BizEditRoof(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditRoof, DIALOG_STYLE_INPUT, "Крыша:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditRoof(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_MAFIA] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Крыша: %i",value);
	return true;
}

DialogCreate:BizEditOpenClose(playerid)
{
	return Dialog_Open(playerid, Dialog:BizEditOpenClose, DIALOG_STYLE_INPUT, "Открыт / Закрыт:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BizEditOpenClose(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_BusinessInfo[g_EditedProperty[playerid]][E_BUSINESS_LOCKED] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Открыт или закрыт: %i",value);
	return true;
}

DialogCreate:FuelEditor(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор заправки",
		"- Цена\n- Кол-во продуктов\n- Баланс\n- Название\n- Цена бензина\n- В часу заработано\n- Открыть / Закрыть\n- Баланс электроэнергиии\n- Продать заправку",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:FuelEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:FuelEditCost);
		case 1:	Dialog_Show(playerid, Dialog:FuelEditProducts);
		case 2: Dialog_Show(playerid, Dialog:FuelEditBalance);
		case 3:	Dialog_Show(playerid, Dialog:FuelEditName);
		case 4:	Dialog_Show(playerid, Dialog:FuelEditPrice);
		case 5:	Dialog_Show(playerid, Dialog:FuelEditHourIncome);
		case 6:	Dialog_Show(playerid, Dialog:FuelEditOpenClose);
		case 7:	Dialog_Show(playerid, Dialog:ElectricityMenu);
		case 8:
			{
				format(string, sizeof(string), "/asellsbiz %i", g_EditedProperty[playerid]);
				PC_EmulateCommand(playerid,string);
				return true;
			}
	}
	return true;
}

DialogCreate:FuelEditProducts(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditProducts, DIALOG_STYLE_INPUT, "{30C3F0}Продукты",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditProducts(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_STOCK] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Продукты: %i",value);
	return true;
}

DialogCreate:FuelEditBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditBalance, DIALOG_STYLE_INPUT, "{30C3F0}Счёт",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_BALANCE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Баланс: %i",value);
	return true;
}

DialogCreate:FuelEditName(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditName, DIALOG_STYLE_INPUT, "{30C3F0}Название",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditName(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	//Название
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	strmid(g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_NAME], inputtext, 0, strlen(inputtext), 255);
	format(string,sizeof(string), "{2594F5}%s\nВладелец:\n %s", g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_NAME], g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_OWNER]);
	Update3DText(g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_LABEL], 0x008080FF, string);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Название: %.100s",inputtext);
	return true;
}

DialogCreate:FuelEditPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditPrice, DIALOG_STYLE_INPUT, "{30C3F0}Цена бензина",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_LITER_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Цена бензина: %i",value);
	format(string,sizeof(string), "{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i", g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_NAME], g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_OWNER],g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_LITER_PRICE]);
	Update3DText(g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_LABEL], 0x008080FF, string);
	return true;
}

DialogCreate:FuelEditHourIncome(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditHourIncome, DIALOG_STYLE_INPUT, "{30C3F0}В часу заработано",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditHourIncome(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_INCOME] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Заработано за час: %i",value);
	return true;
}

DialogCreate:FuelEditCost(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditCost, DIALOG_STYLE_INPUT, "{30C3F0}Цена",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditCost(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//цена
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Цена: %i",value);
	return true;
}

DialogCreate:FuelEditOpenClose(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelEditOpenClose, DIALOG_STYLE_INPUT, "{30C3F0}Открыть / Закрыть",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:FuelEditOpenClose(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_FuelStationInfo[g_EditedProperty[playerid]][E_FUEL_LOCKED] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Открыт или закрыт: %i",value);
	return true;
}

DialogCreate:HouseEditor(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор дома",
		"Аптечки\nОткрыть / закрыть\nВладелец [Имя]\nБаланс\nКласс дома\nИнтеръер\nЦена\nИнформация",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:HouseEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:HouseEditMedkits);
		case 1:	Dialog_Show(playerid, Dialog:HouseEditLock);
		case 2: Dialog_Show(playerid, Dialog:HouseEditOwner);
		case 3: Dialog_Show(playerid, Dialog:HouseEditBalance);
		case 4:	Dialog_Show(playerid, Dialog:HouseEditClass);
		case 5:	Dialog_Show(playerid, Dialog:HouseInteriorList);
		case 6:	Dialog_Show(playerid, Dialog:HouseEditPrice);
		case 7: ShowHouseStats(playerid,g_EditedProperty[playerid]);
	}
	return true;
}

DialogCreate:HouseEditMedkits(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditMedkits, DIALOG_STYLE_INPUT, "Аптечки:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditMedkits(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_HEAL_UPGRADE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Аптечки: %i",value);
	return true;
}

DialogCreate:HouseEditLock(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditLock, DIALOG_STYLE_INPUT, "Открыть или закрыть:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditLock(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_LOCKED] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Открыт или закрыт: %i",value);
	return true;
}

DialogCreate:HouseEditOwner(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditOwner, DIALOG_STYLE_INPUT, "Владелец:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditOwner(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	strmid(g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_OWNER], inputtext, 0, strlen(inputtext), 255);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Владелец: %.100s",inputtext);
	return true;
}

DialogCreate:HouseEditBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditBalance, DIALOG_STYLE_INPUT, "Счёт дома:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_ACCOUNT] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Баланс: %i",value);
	return true;
}

DialogCreate:HouseEditClass(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditClass, DIALOG_STYLE_INPUT, "Класс:",
		"Введите значение\n0 N\n1 D\n2 C\n3 B\n4 A\n5 S",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditClass(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_CLASS] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Класс установлен: %i",value);
	return true;
}

DialogCreate:HouseEditPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseEditPrice, DIALOG_STYLE_INPUT, "Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseEditPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::redit(playerid, "");
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_HouseInfo[g_EditedProperty[playerid]][E_HOUSE_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Цена установлена: %i",value);
	return true;
}

DialogCreate:WorkshopEditName(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditName, DIALOG_STYLE_INPUT, "Название:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:WorkshopEditName(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return true;
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	strmid(g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_NAME], inputtext, 0, strlen(inputtext), 255);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Название: %.100s",inputtext);
	format(string,sizeof(string), "{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s", g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_NAME], g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_OWNER]);
	Update3DText(g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_LABEL], 0x008080FF, string);
	return true;
}

DialogCreate:WorkshopEditor(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор мастерской:",
		"Название\nБаланс\nБаланс аренды\nСтоимость тюнинга\nЦена\nИнформация",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:WorkshopEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:WorkshopEditName);
		case 1: Dialog_Show(playerid, Dialog:WorkshopEditBalance);
		case 2: Dialog_Show(playerid, Dialog:WorkshopEditRentBalance);
		case 3: Dialog_Show(playerid, Dialog:WorkshopEditTuneCost);
		case 4: Dialog_Show(playerid, Dialog:WorkshopEditPrice);
		case 5: ShowWorkshopStats(playerid,g_EditedProperty[playerid]);
	}
	return true;
}

DialogCreate:WorkshopEditBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditBalance, DIALOG_STYLE_INPUT, "Баланс:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:WorkshopEditBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_BALANCE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Баланс: %i",value);
	return true;
}

DialogCreate:WorkshopEditRentBalance(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditRentBalance, DIALOG_STYLE_INPUT, "Баланс аренды:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:WorkshopEditRentBalance(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_RENT] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Баланс аренды: %i",value);
	return true;
}

DialogCreate:WorkshopEditTuneCost(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditTuneCost, DIALOG_STYLE_INPUT, "Стоимость тюнинга:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:WorkshopEditTuneCost(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_TUNING_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Стоимость тюнинга: %i",value);
	return true;
}

DialogCreate:WorkshopEditPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:WorkshopEditPrice, DIALOG_STYLE_INPUT, "Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:WorkshopEditPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return callcmd::redit(playerid, "");
	new value = strval(inputtext);
	g_WorkshopInfo[g_EditedProperty[playerid]][E_WORKSHOP_PRICE] = value;
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Цена: %i",value);
	return true;
}

CMD:setbiz(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new business;
	if(sscanf(params, "i", business)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setbiz [ bizz ]");
	if(business < 0 || business >= sizeof(g_BusinessInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float:x,Float:y,Float:z,Float:angle; GetPlayerPos(playerid,x,y,z); GetPlayerFacingAngle(playerid,angle);
	g_BusinessInfo[business][E_BUSINESS_ENTRANCE_X] = x;
	g_BusinessInfo[business][E_BUSINESS_ENTRANCE_Y]= y;
	g_BusinessInfo[business][E_BUSINESS_ENTRANCE_Z] = z;
	SendClientMessage(playerid, -1, "Вы переместили %i бизнес на новые координаты. Обновление вступит после рестарта",business);
	return true;
}

CMD:setbizbar(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return true;
	new business;
	if(sscanf(params, "i", business)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setbizbar [ biz ]");
	if(business < 0 || business >= sizeof(g_BusinessInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float:x,Float:y,Float:z; GetPlayerPos(playerid,x,y,z);
	g_BusinessInfo[business][E_BUSINESS_BAR_X] = x;
	g_BusinessInfo[business][E_BUSINESS_BAR_Y]= y;
	g_BusinessInfo[business][E_BUSINESS_BAR_Z] = z;
	SendClientMessage(playerid, -1, "Координаты бара для %i бизнеса установлены. Обновление вступит после рестарта",business);
	return true;
}

CMD:setsbiz(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new business;
	if(sscanf(params, "i", business)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setsbiz [ SBIZZ ]");
	if(business < 0 || business >= sizeof(g_FuelStationInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float: posX, Float:posY, Float:posZ;
	GetPlayerPos(playerid, posX, posY, posZ);
	g_FuelStationInfo[business][E_FUEL_ENTRANCE_X] = posX;
	g_FuelStationInfo[business][E_FUEL_ENTRANCE_Y]= posY;
	g_FuelStationInfo[business][E_FUEL_ENTRANCE_Z] = posZ;
	UpdateFuelStations();
	SendClientMessage(playerid, -1, "Вы переместили %i заправку, на новые координаты: %i,%i,%i",business,posX,posY,posZ);
	return true;
}

CMD:setavtom(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new house;
	if(sscanf(params, "i", house)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setavtom [ мастерская ]");
	if(house < 0 || house >= sizeof(g_WorkshopInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float: posX, Float:posY, Float:posZ;
	GetPlayerPos(playerid, posX, posY, posZ);
	g_WorkshopInfo[house][E_WORKSHOP_ENTRANCE_X] = posX;
	g_WorkshopInfo[house][E_WORKSHOP_ENTRANCE_Y]= posY;
	g_WorkshopInfo[house][E_WORKSHOP_ENTRANCE_Z] = posZ;
	SendClientMessage(playerid, -1, "Вы переместили %i мастерскую, на новые координаты:",house);
	return true;
}

CMD:sethome(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new house;
	if(sscanf(params, "i", house)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethome [ Дом ]");
	if(house < 0 || house >= sizeof(g_HouseInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float: posX, Float:posY, Float:posZ;
	GetPlayerPos(playerid, posX, posY, posZ);
	g_HouseInfo[house][E_HOUSE_ENTRANCE][0] = posX;
	g_HouseInfo[house][E_HOUSE_ENTRANCE][1]= posY;
	g_HouseInfo[house][E_HOUSE_ENTRANCE][2] = posZ;
	UpdateHouses();
	SendClientMessage(playerid, -1, "Вы переместили %i дом, на новые координаты:",house);
	return true;
}

CMD:sethomecar(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new house;
	if(sscanf(params, "i", house)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethomecar [ дом ]");
	if(house < 0 || house >= sizeof(g_HouseInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	new Float:x,Float:y,Float:z,Float:angle; GetPlayerPos(playerid,x,y,z); GetPlayerFacingAngle(playerid,angle);
	g_HouseInfo[house][E_HOUSE_CAR_POS][0] = x;
	g_HouseInfo[house][E_HOUSE_CAR_POS][1]= y;
	g_HouseInfo[house][E_HOUSE_CAR_POS][2] = z;
	g_HouseInfo[house][E_HOUSE_CAR_POS][3] = angle;
	SendClientMessage(playerid, -1, "Координаты машины для дома %i установлены",house);
	SetVehicleToRespawn(g_HouseInfo[house][E_HOUSE_CAR]);
	return true;
}

CMD:redit(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[h][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[h][E_BUSINESS_ENTRANCE_Z]))
		{
			g_EditedProperty[playerid] = h;
			Dialog_Show(playerid, Dialog:BizEditor);
			return true;
		}
	}
	for(new s = 0; s < sizeof(g_FuelStationInfo); s++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 10.0, g_FuelStationInfo[s][E_FUEL_ENTRANCE_X], g_FuelStationInfo[s][E_FUEL_ENTRANCE_Y], g_FuelStationInfo[s][E_FUEL_ENTRANCE_Z]))
		{
			g_EditedProperty[playerid] = s;
			Dialog_Show(playerid, Dialog:FuelEditor);
			return true;
		}
	}
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]))
		{
			g_EditedProperty[playerid] = h;
			Dialog_Show(playerid, Dialog:HouseEditor);
			return true;
		}
	}
	for(new cellValue = 0; cellValue < sizeof(g_WorkshopInfo); cellValue++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 10.0, g_WorkshopInfo[cellValue][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[cellValue][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[cellValue][E_WORKSHOP_ENTRANCE_Z]))
		{
			g_EditedProperty[playerid] = cellValue;
			Dialog_Show(playerid, Dialog:WorkshopEditor);
			return true;
		}
	}
	return true;
}

CMD:asellsbiz(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new fuelStation;
	if(sscanf(params, "i", fuelStation)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellsbiz [sbizid]");
	if(fuelStation < 0 || fuelStation >= sizeof(g_FuelStationInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	if(g_FuelStationInfo[fuelStation][E_FUEL_OWNED] ==0) return SendClientMessage(playerid, CGRADD, "Данная заправка уже на продаже");
	if(g_FuelStationInfo[fuelStation][E_FUEL_OWNER_ONLINE] == 0)
	{
		new account = Account_Open(g_FuelStationInfo[fuelStation][E_FUEL_OWNER]);
		if(Account_Exists(g_FuelStationInfo[fuelStation][E_FUEL_OWNER]))
		{
			Account_SetInt(account,"business",NO_BUSINESS);
			Account_Close(account);
		}
	}
	else
	{
		foreach (new i : Player)
		{
			if(g_PlayerInfo[i][E_PLAYER_BUSINESS] == fuelStation+100) { g_PlayerInfo[i][E_PLAYER_BUSINESS] = NO_BUSINESS; }
		}
	}
	SendClientMessage(playerid, CYELLOW, "[R]: Заправка %s[%i] продана. Владелец %s снят",g_FuelStationInfo[fuelStation][E_FUEL_NAME],fuelStation,g_FuelStationInfo[fuelStation][E_FUEL_OWNER]);
	ResetFuelStation(fuelStation);
	return true;
}

CMD:asellbiz(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new business;
	if(sscanf(params, "i", business)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellbiz [bizid]");
	if(business < 0 || business >= sizeof(g_BusinessInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	if(g_BusinessInfo[business][E_BUSINESS_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Данный бизнес уже на продаже");
	if(g_BusinessInfo[business][E_BUSINESS_OWNER_ONLINE] == 0)
	{
		new account = Account_Open(g_BusinessInfo[business][E_BUSINESS_OWNER]);
		if(Account_Exists(g_BusinessInfo[business][E_BUSINESS_OWNER]))
		{
			Account_SetInt(account,"business",NO_BUSINESS);
			Account_Close(account);
		}
	}
	else
	{
		foreach (new i : Player)
		{
			if(g_PlayerInfo[i][E_PLAYER_BUSINESS] == business) { g_PlayerInfo[i][E_PLAYER_BUSINESS] = NO_BUSINESS; }
		}
	}
	SendClientMessage(playerid, CYELLOW,"[R]: Бизнес %s[%i] продан. Владелец %s снят",g_BusinessInfo[business][E_BUSINESS_NAME],business,g_BusinessInfo[business][E_BUSINESS_OWNER]);
	ResetBusiness(business);
	return true;
}

CMD:aselltune(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new business;
	if(sscanf(params, "i", business)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /aselltune [ID мастерской]");
	if(business < 0 || business >= sizeof(g_WorkshopInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	if(g_WorkshopInfo[business][E_WORKSHOP_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Данная мастерская уже на продаже");
	if(g_WorkshopInfo[business][E_WORKSHOP_OWNER_ONLINE] == 0)
	{
		new account = Account_Open(g_WorkshopInfo[business][E_WORKSHOP_OWNER]);
		if(Account_Exists(g_WorkshopInfo[business][E_WORKSHOP_OWNER]))
		{
			Account_SetInt(account,"workshop",255);
			Account_Close(account);
		}
	}
	else
	{
		foreach (new i : Player)
		{
			if(g_PlayerInfo[i][E_PLAYER_WORKSHOP] == business) { g_PlayerInfo[i][E_PLAYER_WORKSHOP] = 255; }
		}
	}
	g_WorkshopInfo[business][E_WORKSHOP_LOCKED] = 1;
	g_WorkshopInfo[business][E_WORKSHOP_OWNED] = 0;
	g_WorkshopInfo[business][E_WORKSHOP_BALANCE] = 0;
	g_WorkshopInfo[business][E_WORKSHOP_OWNER_ONLINE] = 0;
	g_WorkshopInfo[business][E_WORKSHOP_RENT] = 0;
	SendClientMessage(playerid, CYELLOW,"[R]: Автомастерская %s продана. Владелец %s снят",g_WorkshopInfo[business][E_WORKSHOP_NAME],g_WorkshopInfo[business][E_WORKSHOP_OWNER]);
	strmid(g_WorkshopInfo[business][E_WORKSHOP_OWNER], "The State", 0, strlen("The State"), 255);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	format(string, sizeof(string), "{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",g_WorkshopInfo[business][E_WORKSHOP_NAME],g_WorkshopInfo[business][E_WORKSHOP_PRICE]);
	Update3DText(g_WorkshopInfo[business][E_WORKSHOP_LABEL], CYELLOW, string);
	return true;
}

CMD:asellhouse(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new house;
	if(sscanf(params, "i", house)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellhouse [houseid]");
	if(house < 0 || house >= sizeof(g_HouseInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	if(g_HouseInfo[house][E_HOUSE_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Данный дом уже на продаже");
	if(g_HouseInfo[house][E_HOUSE_OWNER_ONLINE] == 0)
	{
		new account = Account_Open(g_HouseInfo[house][E_HOUSE_OWNER]);
		if(Account_Exists(g_HouseInfo[house][E_HOUSE_OWNER]))
		{
			Account_SetInt(account,"house",NO_HOUSE);
			Account_Close(account);
		}
	}
	else
	{
		foreach (new i : Player)
		{
			if(g_PlayerInfo[i][E_PLAYER_HOUSE] == house) { g_PlayerInfo[i][E_PLAYER_HOUSE] = NO_HOUSE; }
		}
	}
	g_HouseInfo[house][E_HOUSE_HEAL_UPGRADE] = 0;
	g_HouseInfo[house][E_HOUSE_LOCKED] = 1;
	g_HouseInfo[house][E_HOUSE_OWNED] = 0;
	SendClientMessage(playerid, CGREEN, "[R]: Дом %i продан. Владелец %s снят",house,g_HouseInfo[house][E_HOUSE_OWNER]);
	strmid(g_HouseInfo[house][E_HOUSE_OWNER], "The State", 0, strlen("The State"), 255);
	UpdateHouses();
	return true;
}
