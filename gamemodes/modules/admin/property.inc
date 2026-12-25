#if defined _srl_admin_property_included
	#endinput
#endif
#define _srl_admin_property_included



DialogCreate:BizEditor(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор бизнеса",
		"- Цена\n- Кол-во продуктов\n- Виртуальный мир\n- Баланс\n- Название\n- Цена входа\n- В часу заработано\n- Интеръер\n- Открыть / Закрыть\n- Крыша\n- Часы простоя\n- Баланс электроэнергиии\n- Статистика\n- Продать бизнес",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:BizEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:BizEditPrice);

		case 1:
			Dialog_Show(playerid, Dialog:BizEditProducts);

		case 2:
			Dialog_Show(playerid, Dialog:BizEditWorld);

		case 3:
			Dialog_Show(playerid, Dialog:BizEditBalance);

		case 4:
			Dialog_Show(playerid, Dialog:BizEditName);

		case 5:
			Dialog_Show(playerid, Dialog:BizEditEntryPrice);

		case 6:
			Dialog_Show(playerid, Dialog:BizEditHourIncome);

		case 7:
			Dialog_Show(playerid, Dialog:BizEditInterior);

		case 8:
			Dialog_Show(playerid, Dialog:BizEditOpenClose);

		case 9:
			Dialog_Show(playerid, Dialog:BizEditRoof);

		case 10:
			Dialog_Show(playerid, Dialog:IdleHours);

		case 11:
			Dialog_Show(playerid, Dialog:EnergyBalance);

		case 12:
			ShowBusinessStats(playerid, edited_property[playerid]);

		case 13:
		{
			format(string, sizeof string, "/asellbiz %i", edited_property[playerid]);
			PC_EmulateCommand(playerid, string);

			return 1;
		}
	}


	return 1;
}


DialogCreate:BizEditPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditPrice,
		DIALOG_STYLE_INPUT,
		"Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Цена установлена: %i", value);


	return 1;
}


DialogCreate:BizEditProducts(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditProducts,
		DIALOG_STYLE_INPUT,
		"Продукты:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditProducts(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_products] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Продукты %i", value);


	return 1;
}


DialogCreate:BizEditWorld(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditWorld,
		DIALOG_STYLE_INPUT,
		"Вирт мир:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditWorld(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_world] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса: - Виртуальный мир: %i", value);


	return 1;
}


DialogCreate:BizEditBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditBalance,
		DIALOG_STYLE_INPUT,
		"Счёт:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_balance] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Баланс: %i", value);


	return 1;
}


DialogCreate:BizEditName(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditName,
		DIALOG_STYLE_INPUT,
		"Название:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditName(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	strmid(business_info[edited_property[playerid]][bd_name], inputtext, 0, strlen(inputtext), 255);

	switch(edited_property[playerid])
	{
		case 0, 1, 2, 3, 4, 5, 34, 35, 28:
		{
			format(
				string,
				sizeof string,
				"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: $%i",
				business_info[edited_property[playerid]][bd_name],
				business_info[edited_property[playerid]][bd_owner],
				business_info[edited_property[playerid]][bd_entrance_cost]
			);
		}

		default:
		{
			format(
				string,
				sizeof string,
				"{CCFF00}%s\n{FFFFFF}Владелец:\n {F58B11}%s\n{E8FC0A}Вход: Бесплатный",
				business_info[edited_property[playerid]][bd_name],
				business_info[edited_property[playerid]][bd_owner]
			);
		}
	}


	Update3DText(business_info[edited_property[playerid]][bd_label], 0x008080FF, string);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Название: %.100s", inputtext);


	return 1;
}


DialogCreate:BizEditEntryPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditEntryPrice,
		DIALOG_STYLE_INPUT,
		"Цена входа:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditEntryPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_entrance_cost] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Цена входа: %i", value);


	return 1;
}


DialogCreate:BizEditHourIncome(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditHourIncome,
		DIALOG_STYLE_INPUT,
		"В часу заработано:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditHourIncome(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_income] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Заработано за час: %i", value);


	return 1;
}


DialogCreate:BizEditInterior(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditInterior,
		DIALOG_STYLE_INPUT,
		"Интеръер:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditInterior(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_interior] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Интеръер: %i", value);


	return 1;
}


DialogCreate:BizEditRoof(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditRoof,
		DIALOG_STYLE_INPUT,
		"Крыша:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditRoof(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_mafia] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Крыша: %i", value);


	return 1;
}


DialogCreate:BizEditOpenClose(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizEditOpenClose,
		DIALOG_STYLE_INPUT,
		"Открыт / Закрыт:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BizEditOpenClose(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	business_info[edited_property[playerid]][bd_locked] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор бизнеса - Открыт или закрыт: %i", value);


	return 1;
}


DialogCreate:FuelEditor(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор заправки",
		"- Цена\n- Кол-во продуктов\n- Баланс\n- Название\n- Цена бензина\n- В часу заработано\n- Открыть / Закрыть\n- Баланс электроэнергиии\n- Продать заправку",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:FuelEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:FuelEditCost);

		case 1:
			Dialog_Show(playerid, Dialog:FuelEditProducts);

		case 2:
			Dialog_Show(playerid, Dialog:FuelEditBalance);

		case 3:
			Dialog_Show(playerid, Dialog:FuelEditName);

		case 4:
			Dialog_Show(playerid, Dialog:FuelEditPrice);

		case 5:
			Dialog_Show(playerid, Dialog:FuelEditHourIncome);

		case 6:
			Dialog_Show(playerid, Dialog:FuelEditOpenClose);

		case 7:
			Dialog_Show(playerid, Dialog:ElectricityMenu);

		case 8:
		{
			format(string, sizeof string, "/asellsbiz %i", edited_property[playerid]);
			PC_EmulateCommand(playerid, string);

			return 1;
		}
	}


	return 1;
}


DialogCreate:FuelEditProducts(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditProducts,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Продукты",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditProducts(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_stock] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Продукты: %i", value);


	return 1;
}


DialogCreate:FuelEditBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditBalance,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Счёт",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_balance] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Баланс: %i", value);


	return 1;
}


DialogCreate:FuelEditName(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditName,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Название",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditName(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	strmid(fuel_station_info[edited_property[playerid]][fsd_name], inputtext, 0, strlen(inputtext), 255);
	format(
		string,
		sizeof string,
		"{2594F5}%s\nВладелец:\n %s",
		fuel_station_info[edited_property[playerid]][fsd_name],
		fuel_station_info[edited_property[playerid]][fsd_owner]
	);
	Update3DText(fuel_station_info[edited_property[playerid]][fsd_label], 0x008080FF, string);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Название: %.100s", inputtext);


	return 1;
}


DialogCreate:FuelEditPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditPrice,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Цена бензина",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_liter_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Цена бензина: %i", value);
	format(
		string,
		sizeof string,
		"{2594F5}%s\nВладелец:\n %s\n{DAFF1F}Цена за 1л: $%i",
		fuel_station_info[edited_property[playerid]][fsd_name],
		fuel_station_info[edited_property[playerid]][fsd_owner],
		fuel_station_info[edited_property[playerid]][fsd_liter_price]
	);
	Update3DText(fuel_station_info[edited_property[playerid]][fsd_label], 0x008080FF, string);


	return 1;
}


DialogCreate:FuelEditHourIncome(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditHourIncome,
		DIALOG_STYLE_INPUT,
		"{30C3F0}В часу заработано",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditHourIncome(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_income] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Заработано за час: %i", value);


	return 1;
}


DialogCreate:FuelEditCost(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditCost,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Цена",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditCost(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Цена: %i", value);


	return 1;
}


DialogCreate:FuelEditOpenClose(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelEditOpenClose,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Открыть / Закрыть",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:FuelEditOpenClose(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	fuel_station_info[edited_property[playerid]][fsd_locked] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор заправки - Открыт или закрыт: %i", value);


	return 1;
}


DialogCreate:HouseEditor(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор дома",
		"Аптечки\nОткрыть / закрыть\nВладелец [Имя]\nБаланс\nКласс дома\nИнтеръер\nЦена\nИнформация",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:HouseEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:HouseEditMedkits);

		case 1:
			Dialog_Show(playerid, Dialog:HouseEditLock);

		case 2:
			Dialog_Show(playerid, Dialog:HouseEditOwner);

		case 3:
			Dialog_Show(playerid, Dialog:HouseEditBalance);

		case 4:
			Dialog_Show(playerid, Dialog:HouseEditClass);

		case 5:
			Dialog_Show(playerid, Dialog:HouseInteriorList);

		case 6:
			Dialog_Show(playerid, Dialog:HouseEditPrice);

		case 7:
			ShowHouseStats(playerid, edited_property[playerid]);
	}


	return 1;
}


DialogCreate:HouseEditMedkits(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditMedkits,
		DIALOG_STYLE_INPUT,
		"Аптечки:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditMedkits(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	house_info[edited_property[playerid]][hd_heal_upgrade] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Аптечки: %i", value);


	return 1;
}


DialogCreate:HouseEditLock(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditLock,
		DIALOG_STYLE_INPUT,
		"Открыть или закрыть:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditLock(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	house_info[edited_property[playerid]][hd_locked] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Открыт или закрыт: %i", value);


	return 1;
}


DialogCreate:HouseEditOwner(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditOwner,
		DIALOG_STYLE_INPUT,
		"Владелец:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditOwner(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	strmid(house_info[edited_property[playerid]][hd_owner], inputtext, 0, strlen(inputtext), 255);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Владелец: %.100s", inputtext);


	return 1;
}


DialogCreate:HouseEditBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditBalance,
		DIALOG_STYLE_INPUT,
		"Счёт дома:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	house_info[edited_property[playerid]][hd_account] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Баланс: %i", value);


	return 1;
}


DialogCreate:HouseEditClass(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditClass,
		DIALOG_STYLE_INPUT,
		"Класс:",
		"Введите значение\n0 N\n1 D\n2 C\n3 B\n4 A\n5 S",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditClass(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	house_info[edited_property[playerid]][hd_class] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Класс установлен: %i", value);


	return 1;
}


DialogCreate:HouseEditPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseEditPrice,
		DIALOG_STYLE_INPUT,
		"Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseEditPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::redit(playerid, "");


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	house_info[edited_property[playerid]][hd_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор дома - Цена установлена: %i", value);


	return 1;
}


DialogCreate:WorkshopEditName(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditName,
		DIALOG_STYLE_INPUT,
		"Название:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:WorkshopEditName(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	strmid(workshop_info[edited_property[playerid]][wd_name], inputtext, 0, strlen(inputtext), 255);
	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Название: %.100s", inputtext);
	format(
		string,
		sizeof string,
		"{2594F5}Автомастерская\n%s\nВладелец:\n{FFFFFF}%s",
		workshop_info[edited_property[playerid]][wd_name],
		workshop_info[edited_property[playerid]][wd_owner]
	);
	Update3DText(workshop_info[edited_property[playerid]][wd_label], 0x008080FF, string);


	return 1;
}


DialogCreate:WorkshopEditor(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор мастерской:",
		"Название\nБаланс\nБаланс аренды\nСтоимость тюнинга\nЦена\nИнформация",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:WorkshopEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:WorkshopEditName);

		case 1:
			Dialog_Show(playerid, Dialog:WorkshopEditBalance);

		case 2:
			Dialog_Show(playerid, Dialog:WorkshopEditRentBalance);

		case 3:
			Dialog_Show(playerid, Dialog:WorkshopEditTuneCost);

		case 4:
			Dialog_Show(playerid, Dialog:WorkshopEditPrice);

		case 5:
			ShowWorkshopStats(playerid, edited_property[playerid]);
	}


	return 1;
}


DialogCreate:WorkshopEditBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditBalance,
		DIALOG_STYLE_INPUT,
		"Баланс:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:WorkshopEditBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	workshop_info[edited_property[playerid]][wd_balance] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Баланс: %i", value);


	return 1;
}


DialogCreate:WorkshopEditRentBalance(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditRentBalance,
		DIALOG_STYLE_INPUT,
		"Баланс аренды:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:WorkshopEditRentBalance(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	workshop_info[edited_property[playerid]][wd_rent] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Баланс аренды: %i", value);


	return 1;
}


DialogCreate:WorkshopEditTuneCost(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditTuneCost,
		DIALOG_STYLE_INPUT,
		"Стоимость тюнинга:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:WorkshopEditTuneCost(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	workshop_info[edited_property[playerid]][wd_tuning_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Стоимость тюнинга: %i", value);


	return 1;
}


DialogCreate:WorkshopEditPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:WorkshopEditPrice,
		DIALOG_STYLE_INPUT,
		"Цена:",
		MSG_ENTER_VALUE,
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:WorkshopEditPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return callcmd::redit(playerid, "");


	new value = strval(inputtext);

	workshop_info[edited_property[playerid]][wd_price] = value;


	SendClientMessage(playerid, CYELLOW, "[R]: Редактор мастерской - Цена: %i", value);


	return 1;
}



CMD:setbiz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new business;

	if(sscanf(params, "i", business))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setbiz [ bizz ]");


	if(business < 0 || business >= sizeof business_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);


	business_info[business][bd_entrance_x] = x;
	business_info[business][bd_entrance_y] = y;
	business_info[business][bd_entrance_z] = z;


	SendClientMessage(
		playerid,
		-1,
		"Вы переместили %i бизнес на новые координаты. Обновление вступит после рестарта",
		business
	);


	return 1;
}


CMD:setbizbar(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return 1;


	new business;

	if(sscanf(params, "i", business))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setbizbar [ biz ]");


	if(business < 0 || business >= sizeof business_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);


	business_info[business][bd_bar_x] = x;
	business_info[business][bd_bar_y] = y;
	business_info[business][bd_bar_z] = z;


	SendClientMessage(
		playerid,
		-1,
		"Координаты бара для %i бизнеса установлены. Обновление вступит после рестарта",
		business
	);


	return 1;
}


CMD:setsbiz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new business;

	if(sscanf(params, "i", business))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setsbiz [ SBIZZ ]");


	if(business < 0 || business >= sizeof fuel_station_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(playerid, pos_x, pos_y, pos_z);


	fuel_station_info[business][fsd_entrance_x] = pos_x;
	fuel_station_info[business][fsd_entrance_y] = pos_y;
	fuel_station_info[business][fsd_entrance_z] = pos_z;


	UpdateFuelStations();
	SendClientMessage(
		playerid,
		-1,
		"Вы переместили %i заправку, на новые координаты: %i,%i,%i",
		business,
		pos_x,
		pos_y,
		pos_z
	);


	return 1;
}


CMD:setavtom(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house;

	if(sscanf(params, "i", house))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setavtom [ мастерская ]");


	if(house < 0 || house >= sizeof workshop_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(playerid, pos_x, pos_y, pos_z);


	workshop_info[house][wd_entrance_x] = pos_x;
	workshop_info[house][wd_entrance_y] = pos_y;
	workshop_info[house][wd_entrance_z] = pos_z;


	SendClientMessage(playerid, -1, "Вы переместили %i мастерскую, на новые координаты:", house);


	return 1;
}


CMD:sethome(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house;

	if(sscanf(params, "i", house))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethome [ Дом ]");


	if(house < 0 || house >= sizeof house_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(playerid, pos_x, pos_y, pos_z);


	house_info[house][hd_entrance][0] = pos_x;
	house_info[house][hd_entrance][1] = pos_y;
	house_info[house][hd_entrance][2] = pos_z;


	UpdateHouses();
	SendClientMessage(playerid, -1, "Вы переместили %i дом, на новые координаты:", house);


	return 1;
}


CMD:sethomecar(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house;

	if(sscanf(params, "i", house))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethomecar [ дом ]");


	if(house < 0 || house >= sizeof house_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	new
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);


	house_info[house][hd_car_pos][0] = x;
	house_info[house][hd_car_pos][1] = y;
	house_info[house][hd_car_pos][2] = z;
	house_info[house][hd_car_pos][3] = angle;


	SendClientMessage(playerid, -1, "Координаты машины для дома %i установлены", house);
	SetVehicleToRespawn(house_info[house][hd_car]);


	return 1;
}


CMD:redit(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
		{
			edited_property[playerid] = h;


			Dialog_Show(playerid, Dialog:BizEditor);


			return 1;
		}
	}


	for(new s = 0; s < sizeof fuel_station_info; s++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, fuel_station_info[s][fsd_entrance_x], fuel_station_info[s][fsd_entrance_y], fuel_station_info[s][fsd_entrance_z]))
		{
			edited_property[playerid] = s;


			Dialog_Show(playerid, Dialog:FuelEditor);


			return 1;
		}
	}


	for(new h = 0; h < sizeof house_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, house_info[h][hd_entrance][0], house_info[h][hd_entrance][1], house_info[h][hd_entrance][2]))
		{
			edited_property[playerid] = h;


			Dialog_Show(playerid, Dialog:HouseEditor);


			return 1;
		}
	}


	for(new cell_value = 0; cell_value < sizeof workshop_info; cell_value++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, workshop_info[cell_value][wd_entrance_x], workshop_info[cell_value][wd_entrance_y], workshop_info[cell_value][wd_entrance_z]))
		{
			edited_property[playerid] = cell_value;


			Dialog_Show(playerid, Dialog:WorkshopEditor);


			return 1;
		}
	}


	return 1;
}


CMD:asellsbiz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new fuel_station;

	if(sscanf(params, "i", fuel_station))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellsbiz [sbizid]");


	if(fuel_station < 0 || fuel_station >= sizeof fuel_station_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	if(fuel_station_info[fuel_station][fsd_owned] == 0)
		return SendClientMessage(playerid, CGRADD, "Данная заправка уже на продаже");


	if(fuel_station_info[fuel_station][fsd_owner_online] == 0)
	{
		new account = Account_Open(fuel_station_info[fuel_station][fsd_owner]);

		if(Account_Exists(fuel_station_info[fuel_station][fsd_owner]))
		{
			Account_SetInt(account, "business", NO_BUSINESS);
			Account_Close(account);
		}
	}
	else
	{
		foreach(new i : Player)
		{
			if(player_info[i][pd_business] == fuel_station + 100)
				player_info[i][pd_business] = NO_BUSINESS;
		}
	}


	SendClientMessage(
		playerid,
		CYELLOW,
		"[R]: Заправка %s[%i] продана. Владелец %s снят",
		fuel_station_info[fuel_station][fsd_name],
		fuel_station,
		fuel_station_info[fuel_station][fsd_owner]
	);
	ResetFuelStation(fuel_station);


	return 1;
}


CMD:asellbiz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new business;

	if(sscanf(params, "i", business))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellbiz [bizid]");


	if(business < 0 || business >= sizeof business_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	if(business_info[business][bd_owned] == 0)
		return SendClientMessage(playerid, CGRADD, "Данный бизнес уже на продаже");


	if(business_info[business][bd_owner_online] == 0)
	{
		new account = Account_Open(business_info[business][bd_owner]);

		if(Account_Exists(business_info[business][bd_owner]))
		{
			Account_SetInt(account, "business", NO_BUSINESS);
			Account_Close(account);
		}
	}
	else
	{
		foreach(new i : Player)
		{
			if(player_info[i][pd_business] == business)
				player_info[i][pd_business] = NO_BUSINESS;
		}
	}


	SendClientMessage(
		playerid,
		CYELLOW,
		"[R]: Бизнес %s[%i] продан. Владелец %s снят",
		business_info[business][bd_name],
		business,
		business_info[business][bd_owner]
	);
	ResetBusiness(business);


	return 1;
}


CMD:aselltune(playerid, const params[])
{
	new string[256];

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new business;

	if(sscanf(params, "i", business))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /aselltune [ID мастерской]");


	if(business < 0 || business >= sizeof workshop_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	if(workshop_info[business][wd_owned] == 0)
		return SendClientMessage(playerid, CGRADD, "Данная мастерская уже на продаже");


	if(workshop_info[business][wd_owner_online] == 0)
	{
		new account = Account_Open(workshop_info[business][wd_owner]);

		if(Account_Exists(workshop_info[business][wd_owner]))
		{
			Account_SetInt(account, "workshop", 255);
			Account_Close(account);
		}
	}
	else
	{
		foreach(new i : Player)
		{
			if(player_info[i][pd_workshop] == business)
				player_info[i][pd_workshop] = 255;
		}
	}


	workshop_info[business][wd_locked] = 1;
	workshop_info[business][wd_owned] = 0;
	workshop_info[business][wd_balance] = 0;
	workshop_info[business][wd_owner_online] = 0;
	workshop_info[business][wd_rent] = 0;

	SendClientMessage(
		playerid,
		CYELLOW,
		"[R]: Автомастерская %s продана. Владелец %s снят",
		workshop_info[business][wd_name],
		workshop_info[business][wd_owner]
	);
	strmid(workshop_info[business][wd_owner], "The State", 0, strlen("The State"), 255);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	format(
		string,
		sizeof string,
		"{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",
		workshop_info[business][wd_name],
		workshop_info[business][wd_price]
	);
	Update3DText(workshop_info[business][wd_label], CYELLOW, string);


	return 1;
}


CMD:asellhouse(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house;

	if(sscanf(params, "i", house))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /asellhouse [houseid]");


	if(house < 0 || house >= sizeof house_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	if(house_info[house][hd_owned] == 0)
		return SendClientMessage(playerid, CGRADD, "Данный дом уже на продаже");


	if(house_info[house][hd_owner_online] == 0)
	{
		new account = Account_Open(house_info[house][hd_owner]);

		if(Account_Exists(house_info[house][hd_owner]))
		{
			Account_SetInt(account, "house", NO_HOUSE);
			Account_Close(account);
		}
	}
	else
	{
		foreach(new i : Player)
		{
			if(player_info[i][pd_house] == house)
				player_info[i][pd_house] = NO_HOUSE;
		}
	}


	house_info[house][hd_heal_upgrade] = 0;
	house_info[house][hd_locked] = 1;
	house_info[house][hd_owned] = 0;

	SendClientMessage(playerid, CGREEN, "[R]: Дом %i продан. Владелец %s снят", house, house_info[house][hd_owner]);
	strmid(house_info[house][hd_owner], "The State", 0, strlen("The State"), 255);
	UpdateHouses();


	return 1;
}
