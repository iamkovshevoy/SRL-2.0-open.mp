/*
	SRL - player/gps
	GPS и вызов служб
*/
#if defined _srl_player_gps_included
	#endinput
#endif
#define _srl_player_gps_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_FbiCallDelay[MAX_PLAYERS],
	s_MechanicCallDelay[MAX_PLAYERS],
	s_MedicCallDelay[MAX_PLAYERS],
	s_PoliceCallDelay[MAX_PLAYERS],
	s_TaxiCallDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_FbiCallDelay[playerid] = 0;
	s_MechanicCallDelay[playerid] = 0;
	s_MedicCallDelay[playerid] = 0;
	s_PoliceCallDelay[playerid] = 0;
	s_TaxiCallDelay[playerid] = 0;
	return 1;
}

alias:service("c")

DialogCreate:NavigatorMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:NavigatorMenu, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1. Автосалон: 'Grotti' {1AF053}[LS]\n2. Автосалон: 'WANG CARS' {2E8FF0}[SF]\n3. Автосалон: 'Otto;s Autos' {2E8FF0}[SF]\n4. Магазин одежды VICTIM {1AF053}[LS]\n5. Магазин одежды BINCO {1AF053}[LS]\n6. Оружейный магазин {1AF053}[LS]\n7. Оружейный магазин {2E8FF0}[SF]\n8. Оружейный магазин {DFFA2D}[LV]\n9. Автомастерская {1AF053}[LS]\n10. Автомастерская {2E8FF0}[SF]\n11. Автомастерская Lowriders{1AF053}[LS]",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:NavigatorMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//gps
	if(!response) return callcmd::gps(playerid, "");
	SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerGpsPoint(playerid,556.5834,-1256.2211,17.0623,5);
		case 1: SetPlayerGpsPoint(playerid,-1971.3259,293.6445,35.1719,5);
		case 2: SetPlayerGpsPoint(playerid,-1640.1090,1202.9150,7.2340,5);
		case 3: SetPlayerGpsPoint(playerid,458.6681,-1502.4088,31.0307,5);
		case 4: SetPlayerGpsPoint(playerid,2246.5239,-1663.0967,15.4690,5);
		case 5: SetPlayerGpsPoint(playerid,1363.1216,-1279.9681,13.5469,5);
		case 6: SetPlayerGpsPoint(playerid,-2628.2781,210.5849,4.5548,5);
		case 7: SetPlayerGpsPoint(playerid,2155.6631,942.3604,10.8203,5);
		case 8: SetPlayerGpsPoint(playerid,1045.3927,-1028.6102,32.1016,5);
		case 9: SetPlayerGpsPoint(playerid,-2710.7800,217.3250,4.1797,5);
		case 10: SetPlayerGpsPoint(playerid,2645.5051,-2033.2489,13.5540,5);
	}
	return true;
}

DialogCreate:CancelMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:CancelMenu, DIALOG_STYLE_LIST, "{30C3F0}Отменить",
		"Вызов полиции\nВызов скорой помощи\nВызов механика\nВызов таксиста\nВызов FBI\nОтменить предложение",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:CancelMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(g_CalledService[playerid] != 2) return SendClientMessage(playerid, CGRADD, "Вы не вызывали полицию.");
				SendClientMessage(playerid, CBLUEE, "Вы отменили вызов полиции.");
				g_CalledService[playerid] = 0;
				g_PoliceCaller = NO_TARGET;
				return true;
			}
		case 1:
			{
				if(g_CalledService[playerid] != 3) return SendClientMessage(playerid, CGRADD, "Вы не вызывали мед. службу.");
				SendClientMessage(playerid, CBLUEE, "Вы отменили вызов мед. службы.");
				g_CalledService[playerid] = 0;
				g_MedicCaller = NO_TARGET;
				return true;
			}
		case 2:
			{
				if(g_CalledService[playerid] != 4) return SendClientMessage(playerid, CGRADD, "Вы не вызывали механика.");
				SendClientMessage(playerid, CBLUEE, "Вы отменили механика.");
				g_CalledService[playerid] = 0;
				g_MechanicCaller = NO_TARGET;
				return true;
			}
		case 3:
			{
				if(g_CalledService[playerid] != 1) return SendClientMessage(playerid, CGRADD, "Вы не вызывали такси.");
				SendClientMessage(playerid, CBLUEE, "Вы отменили вызов такси.");
				g_CalledService[playerid] = 0;
				g_TaxiCaller = NO_TARGET;
				return true;
			}
		case 4:
			{
				if(g_CalledService[playerid] != 5) return SendClientMessage(playerid, CGRADD, "Вы не вызывали FBI");
				SendClientMessage(playerid, CBLUEE, "Вы отменили вызов FBI");
				g_CalledService[playerid] = 0;
				g_FbiCaller = NO_TARGET;
				return true;
			}
		case 5:
			{
				if(g_OfferType[playerid] == 0) return SendClientMessage(playerid, 0xB30000AA, "Вам ничего не предлагали");
				g_OfferType[playerid] = 0;
				SendClientMessage(playerid, CGRADD, "Вы отменили все вам предложения.");
				return true;
			}
	}
	return true;
}

DialogCreate:ServiceSelect(playerid)
{
	return Dialog_Open(playerid, Dialog:ServiceSelect, DIALOG_STYLE_INPUT, "{30C3F0}Какая служба вас интересует:",
		"{FFFFFF}- Таксопарк\t\t {2BE01B}050\n{FFFFFF}- Скорая помощь\t {2BE01B}03\n{FFFFFF}- Автомастерская\t {2BE01B}05\n{FFFFFF}- Полиция\t\t {2BE01B}02\n{FFFFFF}- FBI\t\t\t {2BE01B}04\n{FFFFFF}- Оператор\t\t {2BE01B}0611\n\n{BCC7BB}Введите номер телефона в строчку ниже:",
		"Вызвать", BUTTON_CANCEL);
}

DialogResponse:ServiceSelect(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:ServiceSelect);
	new found;
	if(strcmp(inputtext, "050", true) == 0)
	{
		foreach (new i : Player)
		{
			if(g_TransportDuty[i] == 1) found++;
		}
		if(found == 0)
		{
			SendClientMessage(playerid, CGRADD, "Нет таксистов поблизости");
			StopPhoneAnimation(playerid);
			return true;
		}
		if(s_TaxiCallDelay[playerid] > gettime()) return SendClientMessage(playerid, CGRADD, "Вы недавно совершали вызов");
		Dialog_Open(playerid, Dialog:ServiceLocationB, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:", "Введите ваше примерное местоположение:", BUTTON_OK, BUTTON_BACK);
		return true;
	}
	else if(strcmp(inputtext, "0611",  true) == 0)
	{
		format(string, sizeof(string), "{FFFFFF}Сообщение от оператора:\n{1FF514}- Баланс: $%i\n\n{FFFFFF}Исходящие смс на мобильные, кроме 11555 - {1FF514}бесплатны\n{FFFFFF}Входящие и исходящие за минуту - {1FF514}платны\n{FFFFFF}СМС на ID игрока - {1FF514}50$", g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE]);
		Dialog_Message(playerid, "{30C3F0}Оператор:", string, BUTTON_HIDE);
		return StopPhoneAnimation(playerid);
	}
	else if(strcmp(inputtext, "03",  true) == 0)
	{
		if(Iter_Count(FactionMember[F_MEDICS]) == 0)
		{
			SendClientMessage(playerid, CGRADD, "В данный момент нет медиков на дежурстве.");
			StopPhoneAnimation(playerid);
			return true;
		}
		if(s_MedicCallDelay[playerid] > gettime()) return SendClientMessage(playerid, CGRADD, "Вы недавно совершали вызов");
		Dialog_Show(playerid, Dialog:ServiceLocationC);
		return true;
	}
	else if(strcmp(inputtext, "05", true) == 0)
	{
		foreach (new i : Player)
		{
			if(g_FuelContract[i]) { found++; }
		}
		if(found == 0)
		{
			SendClientMessage(playerid, CGRADD, "В данный момент нет механиков на дежурстве.");
			StopPhoneAnimation(playerid);
			return true;
		}
		if(s_MechanicCallDelay[playerid] > gettime()) return SendClientMessage(playerid, CGRADD, "Вы недавно совершали вызов");
		Dialog_Show(playerid, Dialog:ServiceLocationD);
		return true;
	}
	else if(strcmp(inputtext, "02",  true) == 0)
	{
		if(Iter_Count(FactionMember[F_LSPD]) + Iter_Count(FactionMember[F_SFPD]) + Iter_Count(FactionMember[F_LVPD]) == 0)
		{
			SendClientMessage(playerid, CGRADD, "В данный момент нет патрульных на дежурстве.");
			StopPhoneAnimation(playerid);
			return true;
		}
		if(s_PoliceCallDelay[playerid] > gettime()) return SendClientMessage(playerid, CGRADD, "Вы недавно совершали вызов");
		Dialog_Show(playerid, Dialog:ServiceLocationA);
		return true;
	}
	else if(strcmp(inputtext, "04",  true) == 0)
	{
		if(Iter_Count(FactionMember[F_FBI]) == 0)
		{
			SendClientMessage(playerid, CGRADD, "В данный момент нет агентов FBI.");
			StopPhoneAnimation(playerid);
			return true;
		}
		if(s_FbiCallDelay[playerid] > gettime()) return SendClientMessage(playerid, CGRADD, "Вы недавно совершали вызов");
		Dialog_Open(playerid, Dialog:ServiceLocationE, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:", "Введите вашу причину, и примерное местоположение:", BUTTON_OK, BUTTON_BACK);
		return true;
	}
	else
	{
		format(string, sizeof(string), "/call %i",inputtext);
		PC_EmulateCommand(playerid,string);
		return true;
	}
}

DialogCreate:ServiceLocationA(playerid)
{
	return Dialog_Open(playerid, Dialog:ServiceLocationA, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:",
		"Введите вашу причину, и примерное местоположение:",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:ServiceLocationA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:ServiceLocationA);
	format(string, sizeof(string), "- %s вызывает полицию. Чтобы принять вызов, введите: {FFFFFF}/use police",PLAYER_NAME(playerid));
	SendPoliceMessage(0x00B9B9AA, string);
	format(string, sizeof(string), "- Местоположение: %s.",inputtext);
	SendPoliceMessage(0x00B9B9AA, string);
	SendClientMessage(playerid, 0x00B9B9AA, "- Диспетчер: ваше сообщение доставлено, подождите пока примут вызов");
	g_PoliceCaller = playerid;
	StopPhoneAnimation(playerid);
	g_CalledService[playerid] = 2;
	format(string, sizeof(string), "%s вызывает полицию", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_PoliceCallDelay[playerid] = gettime() + 600;
	return true;
}

DialogResponse:ServiceLocationB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:ServiceLocationB, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:", "Введите ваше примерное местоположение:", BUTTON_OK, BUTTON_CANCEL);
	format(string, sizeof(string), "- %s вызывает такси. Чтобы принять вызов, введите: {FFFFFF}/use taxi",PLAYER_NAME(playerid));
	SendJobMessage(4, 0xB30000AA, string);
	format(string, sizeof(string), "- Местоположение: %s.",inputtext);
	SendJobMessage(4, 0xB30000AA, string);
	SendClientMessage(playerid, 0x00B9B9AA, "- Диспетчер: ваше сообщение доставлено, подождите пока примут вызов");
	g_TaxiCaller = playerid;
	StopPhoneAnimation(playerid);
	g_CalledService[playerid] = 1;
	format(string, sizeof(string), "%s вызывает такси", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_TaxiCallDelay[playerid] = gettime() + 600;
	return true;
}

DialogCreate:ServiceLocationC(playerid)
{
	return Dialog_Open(playerid, Dialog:ServiceLocationC, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:",
		"Введите ваше примерное местоположение:",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:ServiceLocationC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:ServiceLocationC);
	format(string, sizeof(string), "- %s нуждается в медицинской помощи. Чтобы принять вызов, введите: {FFFFFF}/use medic",PLAYER_NAME(playerid));
	SendRadioMessage(F_MEDICS, 0xB30000AA, string);
	format(string, sizeof(string), "- Местоположение: %s.",inputtext);
	SendRadioMessage(F_MEDICS, 0xB30000AA, string);
	SendClientMessage(playerid, 0x00B9B9AA, "- Диспетчер: ваше сообщение доставлено, подождите пока примут вызов");
	g_MedicCaller = playerid;
	g_CalledService[playerid] = 3;
	StopPhoneAnimation(playerid);
	format(string, sizeof(string), "%s вызывает медицинскую помощь", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_MedicCallDelay[playerid] = gettime() + 600;
	return true;
}

DialogCreate:ServiceLocationD(playerid)
{
	return Dialog_Open(playerid, Dialog:ServiceLocationD, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:",
		"Введите ваше примерное местоположение:",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:ServiceLocationD(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:ServiceLocationD);
	format(string, sizeof(string), "- %s нуждается в помощи механика. Чтобы принять вызов, введите: {FFFFFF}/use mechanic",PLAYER_NAME(playerid));
	SendJobMessage(2, 0x00B9B9AA, string);
	format(string, sizeof(string), "- Местоположение: %s.",inputtext);
	SendJobMessage(2, 0x00B9B9AA, string);
	SendClientMessage(playerid, 0x00B9B9AA, "- Диспетчер: ваше сообщение доставлено, подождите пока примут вызов");
	g_MechanicCaller = playerid;
	g_CalledService[playerid] = 4;
	StopPhoneAnimation(playerid);
	format(string, sizeof(string), "%s вызывает механика", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_MechanicCallDelay[playerid] = gettime() + 600;
	return true;
}

DialogResponse:ServiceLocationE(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return StopPhoneAnimation(playerid);
	if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:ServiceLocationE, DIALOG_STYLE_INPUT, "{30C3F0}Местоположение:", "Введите ваше примерное местоположение:", BUTTON_OK, BUTTON_BACK);
	format(string, sizeof(string), "- %s нуждается в помощи ФБР. Чтобы принять вызов, введите: {FFFFFF}/use fbi",PLAYER_NAME(playerid));
	SendRadioMessage(2, 0xB30000AA, string);
	format(string, sizeof(string), "- Местоположение: %s.",inputtext);
	SendRadioMessage(2, 0xB30000AA, string);
	SendClientMessage(playerid, 0x00B9B9AA, "- Диспетчер: ваше сообщение доставлено, подождите пока примут вызов");
	g_FbiCaller = playerid;
	g_CalledService[playerid] = 5;
	StopPhoneAnimation(playerid);
	format(string, sizeof(string), "%s вызывает полицию", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_FbiCallDelay[playerid] = gettime() + 600;
	return true;
}

DialogCreate:GpsMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenu, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"{EDD30E}[ 1 ] {FFFFFF}Важные места\n{EDD30E}[ 2 ] {FFFFFF}По работе\n{EDD30E}[ 3 ] {FFFFFF}Клубы и Бары\n{EDD30E}[ 4 ] {FFFFFF}Магазины\n{EDD30E}[ 5 ] {FFFFFF}Базы организаций",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:GpsMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:GpsMenuA);
		case 1: Dialog_Show(playerid, Dialog:GpsMenuB);
		case 2: Dialog_Show(playerid, Dialog:GpsMenuC);
		case 3: Dialog_Show(playerid, Dialog:NavigatorMenu);
		case 4: Dialog_Show(playerid, Dialog:GpsMenuD);
	}
	return true;
}

DialogCreate:GpsMenuA(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenuA, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1. Мэрия {1AF053}[LS]\n2. Банк {1AF053}[LS]\n3. Автошкола {2E8FF0}[SF]\n4. ЖД Вокзал {1AF053}[LS]\n5. Авто/ЖД Вокзал {2E8FF0}[SF]\n6. Авто/ЖД Вокзал {DFFA2D}[LV]\n7. Fort Carson\n8. Аэропорт {2E8FF0}[SF]\n9. Наркопритон {1AF053}[LS]\n10. Аэропорт {1AF053}[LS]\n11. Военкомат {DFFA2D}[LV]\n12. Банк {2E8FF0}[SF]\n13. Гонки {1AF053}[LS]\n14. Пейнтбол {1AF053}[LS]\n15. Спорт зал {2E8FF0}[SF]\n16. Спорт зал {1AF053}[LS]",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:GpsMenuA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gps(playerid, "");
	SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0:  SetPlayerGpsPoint(playerid, 1480.8352,-1744.6354,13.5469,5);
		case 1:  SetPlayerGpsPoint(playerid, 1414.6471,-1701.7097,13.5395,5);
		case 2: SetPlayerGpsPoint(playerid, -2028.7373,-96.6684,35.1641,5);
		case 3: SetPlayerGpsPoint(playerid, 1723.0103,-1891.9625,13.5646,5);
		case 4:  SetPlayerGpsPoint(playerid, -1987.4613,143.8355,27.5391,5);
		case 5:  SetPlayerGpsPoint(playerid, 2833.2595,1291.3588,10.7771,5);
		case 6:  SetPlayerGpsPoint(playerid, 64.6199,1205.4785,18.7797,5);
		case 7:  SetPlayerGpsPoint(playerid, -1735.7765,-579.0375,16.3359,5);
		case 8:  SetPlayerGpsPoint(playerid, 2169.8511,-1675.6431,15.0859,5);
		case 9:  SetPlayerGpsPoint(playerid, 1961.4937,-2182.2505,13.5469,5);
		case 10:  SetPlayerGpsPoint(playerid, 1161.4518,1368.6605,10.8203,5);
		case 11:  SetPlayerGpsPoint(playerid, -2167.8770,251.1865,35.3271,5);
		case 12:  SetPlayerGpsPoint(playerid, 1960.8516,-2180.0784,13.5469,5);
		case 13:  SetPlayerGpsPoint(playerid, 517.8628,-1812.2113,6.5781,5);
		case 14:  SetPlayerGpsPoint(playerid, -2266.4585,-155.9638,35.3203,5);
		case 15:  SetPlayerGpsPoint(playerid, 2226.9412,-1722.1791,13.5678,5);
	}
	return true;
}

DialogCreate:GpsMenuB(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenuB, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1. Автобусный парк {1AF053}[LS]\n2. Таксопарк {1AF053}[LS]\n3. Стоянка машин Хот догов {1AF053}[LS]\n4. Склад продуктов {1AF053}[LS]\n5. Нефтезавод\n6. Работа грузчика {1AF053}[LS]\n7. Работа шахтёра\n8. Дальнобойщики",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:GpsMenuB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gps(playerid, "");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerGpsPoint(playerid, 1804.6224,-1887.0269,13.4074,5);
		case 1: SetPlayerGpsPoint(playerid, 1104.8860,-1748.8555,13.4085,5);
		case 2: SetPlayerGpsPoint(playerid, 1213.3298,-888.3550,42.9156,5);
		case 3: SetPlayerGpsPoint(playerid, 2171.7979,-2298.5405,13.5469,5);
		case 4: SetPlayerGpsPoint(playerid, -1030.2722,-592.2138,32.0078,5);
		case 5: SetPlayerGpsPoint(playerid, 2137.8918,-2280.1104,20.6719,5);
		case 6: SetPlayerGpsPoint(playerid, -1863.3453,-1562.9989,21.7500,5);
		case 7: Dialog_Show(playerid, Dialog:GpsMenuE);
	}
	return true;
}

DialogCreate:GpsMenuC(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenuC, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1. Клуб Alhambra \n2. Клуб Jizzy\n3. Клуб Pig Pen\n4. Казино 4 дракона\n5. Бар Grove Sreet\n6. Бар Misty\n7. Клуб Vinyl Countdown\n8. Клуб Gaydar Station\n9. Бар Sobrino De Bontin\n10. Клуб Big Spread Ranch\n11. Бар Bar Tierra Robada",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:GpsMenuC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gps(playerid, "");
	SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerGpsPoint(playerid, 1829.6379,-1682.2809,13.5469,5);
		case 1: SetPlayerGpsPoint(playerid, -2621.1609,1407.3453,7.1016,5);
		case 2: SetPlayerGpsPoint(playerid, 2420.6594,-1223.8656,25.2139,5);
		case 3: SetPlayerGpsPoint(playerid, 2015.9565,1017.2611,996.8750,5);
		case 4: SetPlayerGpsPoint(playerid, 2304.5588,-1651.1617,14.5197,5);
		case 5: SetPlayerGpsPoint(playerid, -2246.1838,-87.5408,35.3203,5);
		case 6: SetPlayerGpsPoint(playerid, 815.7612,-1390.7396,13.4593,5);
		case 7: SetPlayerGpsPoint(playerid, 2553.9299,193.4442,6.1664,5);
		case 8: SetPlayerGpsPoint(playerid, 2269.8623,-79.1730,26.5579,5);
		case 9: SetPlayerGpsPoint(playerid, 693.1526,1948.2726,5.5432,5);
		case 10: SetPlayerGpsPoint(playerid, -2488.2949,2362.3445,10.2701,5);
	}
	return 1;
}

DialogCreate:GpsMenuD(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenuD, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1) Полиция {1AF053}[LS]\n2) FBI\n3) Военная база{2E8FF0} [SF]\n4) Больница {1AF053}[LS]\n5) Особняк LCN\n6) Особняк Yakuza\n7) Мэрия\n8) Новости {1AF053}[LS]\n9) Полиция {2E8FF0}[SF]\n10) Автошкола\n11) Район Vagos\n12) Район Ballas\n13) Район Grove\n14) Район Aztecas\n15) Район Rifa\n16) Военная база {DFFA2D}[LV]\n17) Полиция {DFFA2D}[LV]\n18) Особняк Русской мафии",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:GpsMenuD(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gps(playerid, "");
	SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerGpsPoint(playerid,1545.5001,-1675.1385,13.5605,5);
		case 1: SetPlayerGpsPoint(playerid,-328.9247,1533.6267,75.3570,5);
		case 2: SetPlayerGpsPoint(playerid,-1335.7651,465.9061,7.1875,5);
		case 3: SetPlayerGpsPoint(playerid,1178.6598,-1326.0151,14.1310,5);
		case 4: SetPlayerGpsPoint(playerid,1131.1128,-2037.6941,69.0078,5);
		case 5: SetPlayerGpsPoint(playerid,687.7207,-1275.8671,13.5579,5);
		case 6: SetPlayerGpsPoint(playerid,1485.6344,-1742.0349,13.5469,5);
		case 7: SetPlayerGpsPoint(playerid,644.3418,-1360.4563,13.5871,5);
		case 8: SetPlayerGpsPoint(playerid,-1587.3979,717.6944,-5.2422,5);
		case 9: SetPlayerGpsPoint(playerid,-2027.2679,-97.3975,35.1641,5);
		case 10: SetPlayerGpsPoint(playerid,2259.4377,-1019.0958,59.2973,5);
		case 11: SetPlayerGpsPoint(playerid,2079.8638,-1164.7377,23.8413,5);
		case 12: SetPlayerGpsPoint(playerid,2494.3618,-1676.1915,13.3381,5);
		//			case 13: SetPlayerCP(playerid,1656.2771,-1698.6410,15.6094,5);
		case 13: SetPlayerGpsPoint(playerid,1715.1110,-2119.8770,13.5469,5);
		case 14: SetPlayerGpsPoint(playerid,2181.9028,-1805.7299,13.3713,5);
		case 15: SetPlayerGpsPoint(playerid,90.3836,1921.1908,17.9455,5);
		//			case 17: SetPlayerCP(playerid,2652.5244,1178.4573,10.8203,5);
		case 16: SetPlayerGpsPoint(playerid,2291.0232,2452.5156,10.8203,5);
		case 17: SetPlayerGpsPoint(playerid,947.3986,1733.9564,8.8516,5);
	}
	return true;
}

DialogCreate:GpsMenuE(playerid)
{
	return Dialog_Open(playerid, Dialog:GpsMenuE, DIALOG_STYLE_LIST, "{30C3F0}Навигатор:",
		"1. Порт ЛС\n2. Порт СФ\n3. Нефтезавод №1\n4. Нефтезавод №2\n5. Склад угля №1\n6. Склад угля №2\n7. Лесопилка №1\n8. Лесопилка №2\n9. Аренда машин",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:GpsMenuE(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::gps(playerid, "");
	SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
	g_CheckpointActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerGpsPoint(playerid,2768.8652,-2456.3130,13.6432,5);
		case 1: SetPlayerGpsPoint(playerid,-1731.2516,118.7760,3.5547,5);
		case 2: SetPlayerGpsPoint(playerid,256.3357,1414.8756,10.7075,5);
		case 3: SetPlayerGpsPoint(playerid,-1046.8665,-670.7180,32.3516,5);
		case 4: SetPlayerGpsPoint(playerid,608.5959,847.8583,-43.1546,5);
		case 5: SetPlayerGpsPoint(playerid,-1873.5098,-1720.3622,21.7500,5);
		case 6: SetPlayerGpsPoint(playerid,-449.1434,-65.1681,59.4134,5);
		case 7: SetPlayerGpsPoint(playerid,-1979.3334,-2435.7168,30.6250,5);
		case 8: SetPlayerGpsPoint(playerid,-85.3927,-1126.3805,1.0781,5);
	}
	return true;
}

CMD:gps(playerid, const params[]) // audit pawn.cmd
{
	if(g_TakingLesson[playerid]) return  SendClientMessage(playerid, CGRADD, "Вы начали урок по вождению. Навигатор недоступен");
	if(g_BusJobState[playerid] != 0) return SendClientMessage(playerid, CGRADD, "Завершите работу, чтобы воспользоваться навигатором");
	if(g_ArmyMaterialsLoading[playerid] != 0) return SendClientMessage(playerid, CGRADD, "Вы начали миссию по доставке материалов. Навигатор недоступен");
	if(g_HelicopterMissionStage[playerid] == 1) return SendClientMessage(playerid, CGRADD, "Вы начали миссию по доставке материалов. Навигатор недоступен");
	if(GetPlayerInterior(playerid) !=0) return SendClientMessage(playerid, CGRADD,"Навигатор не работает в помещение");
	if(g_CheckpointActive[playerid])
	{
		DisablePlayerRaceCP(playerid);
		g_RaceStage[playerid] = 0;
		g_CheckpointActive[playerid] = false;
		TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]);
	}
	g_ArmyMaterialsLoading[playerid] = 0;
	g_HelicopterMissionStage[playerid] = 0;
	Dialog_Show(playerid, Dialog:GpsMenu);
	return true;
}

CMD:service(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return true; }
	if(GetPlayerInterior(playerid) !=0) return SendClientMessage(playerid, CGRADD,"Нельзя использовать в помещение.");
	format(string, sizeof(string), "%s достаёт мобильник",PLAYER_NAME(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	StartPhoneAnimation(playerid);
	PlayerPlaySound(playerid, 3600, 0.0, 0.0, 0.0);
	Dialog_Show(playerid, Dialog:ServiceSelect);
	return true;
}

CMD:cancel(playerid, const params[]) // audit pawn.cmd
{
	return	Dialog_Show(playerid, Dialog:CancelMenu);
}
