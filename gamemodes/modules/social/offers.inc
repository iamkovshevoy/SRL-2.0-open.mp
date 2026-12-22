/*
	SRL - social/offers
	Предложения игроков: /use, свадьба, документы
*/
#if defined _srl_social_offers_included
	#endinput
#endif
#define _srl_social_offers_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 65536)// ответ YES
	{
		if(g_OfferType[playerid] == 0) return (SendClientMessage(playerid, CGRADD, "Вам никто ничего не предлагал"), Y_HOOKS_BREAK_RETURN_1);
		if(GetPlayerState(playerid)==PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid, "GANGS", "Invite_Yes", 4.0, false, false, false, false, 0,SYNC_ALL); }
		if(g_OfferType[playerid] == 2) return (callcmd::use(playerid, "buydrugs"), Y_HOOKS_BREAK_RETURN_1);
		if(g_OfferType[playerid] == 4) return (callcmd::use(playerid, "car"), Y_HOOKS_BREAK_RETURN_1);
		if(g_OfferType[playerid] == 5) return (callcmd::use(playerid, "house"), Y_HOOKS_BREAK_RETURN_1);
		if(g_OfferType[playerid] == 6) return (callcmd::use(playerid, "ticket"), Y_HOOKS_BREAK_RETURN_1);
		if(g_OfferType[playerid] == 7) return (callcmd::use(playerid, "keys"), Y_HOOKS_BREAK_RETURN_1);
		if(g_OfferType[playerid] == 8) return (callcmd::use(playerid, "rab"), Y_HOOKS_BREAK_RETURN_1);
	}
	if(_:newkeys == 131072)// ответ NO
	{
		if(g_OfferType[playerid] == 0) return (SendClientMessage(playerid, CGRADD, "Вам никто ничего не предлагал"), Y_HOOKS_BREAK_RETURN_1);
		if(GetPlayerState(playerid)==PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid, "GANGS", "Invite_No", 4.0, false, false, false, false, 0,SYNC_ALL); }
		if(g_OfferType[playerid] == 2) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_DrugsOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
		if(g_OfferType[playerid] == 4) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_CarOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
		if(g_OfferType[playerid] == 5) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_HouseOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
		if(g_OfferType[playerid] == 6) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_TicketOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
		if(g_OfferType[playerid] == 7) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_LockpicksOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
		if(g_OfferType[playerid] == 8) { SendClientMessage(playerid, CGRADD, "Вы отказались от предложения"); SendClientMessage(g_ForemanOffer[playerid], CREDD, "%s отказался от предложения",PLAYER_NAME(playerid));g_OfferType[playerid] = 0;}
	}
	return 1;
}

CMD:divorce(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_MARRIED] < 1) return    SendClientMessage(playerid, CGRADD, "Вы не женаты (замужем) ");
	SendClientMessage(playerid, CBLUEE, "Вы развелись, ваш(а) супруг(а) должна сделать тоже самое");
	g_PlayerInfo[playerid][E_PLAYER_MARRIED] = 0;
	return true;
}

CMD:propose(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100000) return SendClientMessage(playerid, CGRADD, "Вам нужно 100 000 на свадьбу.");
	if(g_PlayerInfo[playerid][E_PLAYER_MARRIED] > 0) return   SendClientMessage(playerid, CGRADD, "Вы уже женаты / замужем.");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /propose [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_MARRIED] > 0) return SendClientMessage(playerid, CGRADD, "Человек уже состоит в браке.");
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	SendClientMessage(playerid, CBLUEE, "Вы предложили руку и сердце %s.", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CBLUEE, "%s предлагает вам руку и сердце. Чтобы принять введите: {FFFFFF}/use marriage",PLAYER_NAME(playerid));
	g_ProposeOffer[targetId] = playerid;
	return true;
}

CMD:witness(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /witness [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID) return true;
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	SendClientMessage(playerid, CBLUEE, "Вы преложили %s быть свидетелем на вашей свадьбе.", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CBLUEE, "%s предлагает Вам быть свидетелем на его/её свадьбе.(( Введите /use witness, чтобы принять )).",PLAYER_NAME(playerid));
	g_MarryWitnessOffer[targetId] = playerid;
	return true;
}

CMD:showpass(playerid, const params[]) // audit pawn.cmd
{
	new string[512];
	new targetId;
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	if(sscanf(params, "u", targetId)) return  	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /showpass [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	//фракции
	new factionText[32];
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 0: { factionText = "-"; }
		case 1: { factionText = "Полиция LS"; }
		case 2: { factionText = "ФБР"; }
		case 3: { factionText = "ВМФ"; }
		case 7: { factionText = "Мэрия"; }
		case 8: { factionText = "Крупье"; }
		case 9: { factionText = "SA News"; }
		case 10: { factionText = "SFPD"; }
		case 11: { factionText = "Автошкола"; }
		case 12,13,14,15,17,18,5,6,4: { factionText = "Неизвестно"; }
		case 19:{ factionText = "Армия ЛВ"; }
		case 21: { factionText = "LVPD"; }
		case F_MEDICS: { factionText = "МЧС"; }
	}
	new jobText[32];
	switch(g_PlayerInfo[playerid][E_PLAYER_JOB])
	{
		case 1: { jobText = "Водитель автобуса"; }
		case 2: { jobText = "Механик"; }
		case 3: { jobText = "Продавец хотдогов"; }
		case 4: { jobText = "Таксист"; }
		case 5: { jobText = "Развозчик продуктов"; }
		case 6: { jobText = "Без работы"; }
		case 8: { jobText = "Прораб"; }
		case 9: { jobText = "Дальнобойщик"; }
		default: { jobText = "Безработный"; }
	}
	new text3[20],text6[20],rank[10];
	switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
	{
		case 0: rank = "-";
		case 1: rank = "1";
		case 2: rank = "2";
		case 3: rank = "3";
		case 4: rank = "4";
		case 5: rank = "5";
		case 6: rank = "6";
		case 7: rank = "7";
		case 8: rank = "8";
		case 9: rank = "9";
		case 10: rank = "10";
		case 11: rank = "11";
		case 12: rank = "12";
		case 13: rank = "13";
		case 14: rank = "14";
		case 15: rank = "15";
		case 16: rank = "16";
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_MARRIED])
	{
		case 1: { text3 = "Есть"; }
		case 0: { text3 = BUTTON_NO; }
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE])
	{
		case true: { text6 = "Есть"; }
		case false: { text6 = BUTTON_NO; }
	}
	new level = g_PlayerInfo[playerid][E_PLAYER_LEVEL];
	format(string, sizeof(string),"Имя: %s\tТелефон: %i\nЖена или Муж: %s\nПроживание в штате: %i лет\nРабота: %s\n\nОрганизация: %s\nРанг: %s\nРазрешение на оружие: %s\nЗаконопослушность: %i",
		PLAYER_NAME(playerid),g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER],text3,level,jobText,factionText,rank,text6,g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS]);
	Dialog_Message(targetId, "{30C3F0}Паспорт:", string, BUTTON_OK);
	SetPlayerChatBubble(playerid,"показал(а) свой паспорт",CPURPLE,20.0,10000);
	format(string, sizeof(string), "%s показал(a) свой паспорт %s'у",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_FloodDelay[playerid] = gettime() + 6;
	return true;
}

CMD:use(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new option[128];
	if(sscanf(params, "s[128]", option)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /use [действие]");
	if(strcmp(option,"witness",true) == 0)
	{
		if(g_MarryWitnessOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам не предлагали быть свидетелем.");
		if(IsPlayerConnected(g_MarryWitnessOffer[playerid]))
		{
			if(!IsPlayerNearPlayer(10.0, playerid, g_MarryWitnessOffer[playerid])) return    SendClientMessage(playerid, CGRADD, "Данный игрок, который просил, чтобы вы были свидетелем не рядом с вами ");
			SendClientMessage(playerid, CBLUEE, "Вы приняли предложение  %s's быть свидетелем на свадьбе", PLAYER_NAME(g_MarryWitnessOffer[playerid]));
			SendClientMessage(g_MarryWitnessOffer[playerid], CBLUEE, "%s согласился быть вашим свидетелем на свадьбе.",PLAYER_NAME(playerid));
			g_MarryWitness[g_MarryWitnessOffer[playerid]] = playerid;
			g_MarryWitnessOffer[playerid] = NO_TARGET;
		}
		return true;
	}
	else if(strcmp(option,"rab",true) == 0)
	{
		if(g_ForemanOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал работу.");
		SendClientMessage(playerid, CBLUEE, "Вы дали согласие на работу под руководством %s'a ", PLAYER_NAME(g_ForemanOffer[playerid]));
		SendClientMessage(g_ForemanOffer[playerid], CBLUEE, "%s дал(а) согласие на работу под вашим руководством",PLAYER_NAME(playerid));
		g_JobForeman[playerid] = g_ForemanOffer[playerid];
		g_ForemanOffer[playerid] = NO_TARGET;
		g_OfferType[playerid] = 0;
		return true;
	}
	else if(strcmp(option,"marriage",true) == 0)
	{
		if(g_ProposeOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал.");
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, -1988.6638, 1117.8837, 54.4726)) return SendClientMessage(playerid, CGRADD, "Вы не у церкви в Сан-Фиерро.");
		if(IsPlayerConnected(g_ProposeOffer[playerid]))
		{
			if(!IsPlayerNearPlayer(10.0, playerid, g_ProposeOffer[playerid])) return SendClientMessage(playerid, CGRADD, "Жених/Невеста не рядом с Вами.");
			if(g_MarryWitness[g_ProposeOffer[playerid]] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "У него/неё нет свидетеля.");
			if(IsPlayerConnected(g_MarryWitness[g_ProposeOffer[playerid]]))
			{
				if(!IsPlayerNearPlayer(12.0, g_ProposeOffer[playerid], g_MarryWitness[g_ProposeOffer[playerid]])) return SendClientMessage(playerid, CGRADD, "Нет рядом свидетелей.");
				SendClientMessage(playerid, CBLUEE, "Вы приняли предложение от %s", PLAYER_NAME(g_ProposeOffer[playerid]));
				SendClientMessage(g_ProposeOffer[playerid], CBLUEE, "%s приняла ваш запрос быть вашей женой.",PLAYER_NAME(playerid));
				new name[30];
				GetPlayerName(g_ProposeOffer[playerid], name, sizeof(name));
				new secondName[30];
				GetPlayerName(playerid, secondName, sizeof(secondName));
				if(Account_Exists(name))
				{
					new files = Account_Open(name);
					Account_SetString(files,"married_to",PLAYER_NAME(playerid));
					Account_Close(files);
				}
				if(Account_Exists(secondName))
				{
					new account = Account_Open(secondName);
					Account_SetString(account,"married_to",name);
					Account_Close(account);
				}
				SendClientMessageToAll(-1, "{0AF52D}Священник: {FFFFFF}Поздравляем! %s и %s теперь муж и жена",PLAYER_NAME(playerid), PLAYER_NAME(g_ProposeOffer[playerid]));
				g_PlayerInfo[g_ProposeOffer[playerid]][E_PLAYER_CASH] -= 100000;
				g_PlayerInfo[playerid][E_PLAYER_MARRIED] = 1;
				g_PlayerInfo[g_ProposeOffer[playerid]][E_PLAYER_MARRIED] = 1;
				g_MarryWitness[g_ProposeOffer[playerid]] = NO_TARGET;
				g_ProposeOffer[playerid] = NO_TARGET;
			}
		}
		return true;
	}
	else if(strcmp(option,"taxi",true) == 0)
	{
		if(g_TransportDuty[playerid] != 1) return  SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");
		if(g_TaxiCaller == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");
		if(IsPlayerConnected(g_TaxiCaller))
		{
			new Float:callerX,Float:callerY,Float:callerZ;
			GetPlayerPos(g_TaxiCaller, callerX, callerY, callerZ);
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s.",PLAYER_NAME(g_TaxiCaller));
			SendClientMessage(g_TaxiCaller, CBLUEE, "Водитель такси %s принял ваш вызов, оставайтесь на месте.",PLAYER_NAME(playerid));
			SetPlayerCP(playerid, callerX,callerY,callerZ,8);
			g_CalledService[g_TaxiCaller] = 0;
			g_CheckpointActive[playerid] = true;
			g_TaxiCaller = NO_TARGET;
			return true;
		}
	}
	else if(strcmp(option,"ticket",true) == 0)
	{
		if(g_TicketOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам не выписывали штраф.");
		if(IsPlayerConnected(g_TicketOffer[playerid]))
		{
			if (!IsPlayerNearPlayer(5.0, playerid, g_TicketOffer[playerid])) return SendClientMessage(playerid, CGRADD, "Полицейский не рядом с вами.");
			SendClientMessage(playerid, CBLUEE, "Вы оплатили штраф в размере $%i офицеру %s.", g_TicketAmount[playerid], PLAYER_NAME(g_TicketOffer[playerid]));
			SendClientMessage(g_TicketOffer[playerid], CBLUEE, "%s оплатил штраф в размере $%i",PLAYER_NAME(playerid), g_TicketAmount[playerid]);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -= g_TicketAmount[playerid];
			g_PlayerInfo[g_TicketOffer[playerid]][E_PLAYER_CASH] +=g_TicketAmount[playerid];
			g_TicketOffer[playerid] = NO_TARGET;
			g_TicketAmount[playerid] = 0;
			g_OfferType[playerid] = 0;
			return true;
		}
	}
	else if(strcmp(option,"keys",true) == 0)
	{
		if(g_LockpicksOffer[playerid] == NO_TARGET)  return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить ключи.");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_LockpicksOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		if(IsPlayerConnected(g_LockpicksOffer[playerid]))
		{
			if(!IsPlayerNearPlayer(8.0, playerid, g_LockpicksOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			if(g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] >= 20) return SendClientMessage(playerid, CGRADD, "Вы не можете унести больше ключей");
			SendClientMessage(playerid, CBLUEE, "Вы купили ключи (%i) за $%i у %s.",g_LockpicksOfferAmount[playerid],g_LockpicksOfferPrice[playerid],PLAYER_NAME(g_LockpicksOffer[playerid]));
			SendClientMessage(g_LockpicksOffer[playerid], CBLUEE, "%s купил у вас ключи (%i) за $%i",PLAYER_NAME(playerid),g_LockpicksOfferAmount[playerid],g_LockpicksOfferPrice[playerid]);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_LockpicksOfferPrice[playerid];
			g_PlayerInfo[g_LockpicksOffer[playerid]][E_PLAYER_CASH] += g_LockpicksOfferPrice[playerid];
			g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] += g_LockpicksOfferAmount[playerid];
			g_PlayerInfo[g_LockpicksOffer[playerid]][E_PLAYER_LOCKPICKS] -= g_LockpicksOfferAmount[playerid];
			g_LockpicksOffer[playerid] = NO_TARGET;
			g_LockpicksOfferPrice[playerid] = 0;
			g_OfferType[playerid] = 0;
			return true;
		}
	}
	else if(strcmp(option,"buydrugs",true) == 0)
	{
		if(g_DrugsOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить наркотики.");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_DrugsOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		if(g_PlayerInfo[playerid][E_PLAYER_DRUGS]+g_DrugsOfferAmount[playerid] >1000) return SendClientMessage(playerid, CGRADD, "Вы не можете купить более 1000 грамм");
		if(IsPlayerConnected(g_DrugsOffer[playerid]))
		{
			if(!IsPlayerNearPlayer(8.0, playerid, g_DrugsOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			SendClientMessage(playerid, CBLUEE,"Вы купили %i грамм наркотиков за $%i у %s.",g_DrugsOfferAmount[playerid],g_DrugsOfferPrice[playerid],PLAYER_NAME(g_DrugsOffer[playerid]));
			SendClientMessage(g_DrugsOffer[playerid], CBLUEE, "%s купил у вас %i грамм наркотиков за $%i",PLAYER_NAME(playerid),g_DrugsOfferAmount[playerid],g_DrugsOfferPrice[playerid]);
			format(string, sizeof(string), "%s достал(а) бумажник и передал(а) деньги %s'у",PLAYER_NAME(playerid) ,PLAYER_NAME(g_DrugsOffer[playerid]));
			SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_DrugsOfferPrice[playerid];
			g_PlayerInfo[g_DrugsOffer[playerid]][E_PLAYER_CASH] += g_DrugsOfferPrice[playerid];
			g_PlayerInfo[playerid][E_PLAYER_DRUGS] += g_DrugsOfferAmount[playerid];
			g_PlayerInfo[g_DrugsOffer[playerid]][E_PLAYER_DRUGS] -= g_DrugsOfferAmount[playerid];
			g_DrugsOffer[playerid] = NO_TARGET;
			g_DrugsOfferPrice[playerid] = 0;
			g_OfferType[playerid] = 0;
		}
		return true;
	}
	else if(strcmp(option,"car",true) == 0)
	{
		new ownHouse = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		if(g_CarOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить машину.");
		if(ownHouse == NO_HOUSE || g_PlayerInfo[g_CarOffer[playerid]][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
		if(!IsPlayerNearPlayer(8.0, playerid, g_CarOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_CarOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		new seller = g_CarOffer[playerid];
		SaveHouseCarState(playerid);
		SaveHouseCarState(seller);
		new model = g_PlayerInfo[playerid][E_PLAYER_CAR][0];
		new condition = g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION];
		new fuel = g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL];
		g_PlayerInfo[playerid][E_PLAYER_CAR][0] = g_PlayerInfo[seller][E_PLAYER_CAR][0];
		g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = g_PlayerInfo[seller][E_PLAYER_CAR_CONDITION];
		g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = g_PlayerInfo[seller][E_PLAYER_CAR_FUEL];
		g_PlayerInfo[seller][E_PLAYER_CAR][0] = model;
		g_PlayerInfo[seller][E_PLAYER_CAR_CONDITION] = condition;
		g_PlayerInfo[seller][E_PLAYER_CAR_FUEL] = fuel;
		g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_CarOfferPrice[playerid];
		g_PlayerInfo[g_CarOffer[playerid]][E_PLAYER_CASH] +=g_CarOfferPrice[playerid];
		ResetPlayerCarDamage(g_CarOffer[playerid]);
		ResetPlayerCarDamage(playerid);
		SendClientMessage(g_CarOffer[playerid], CBLUEE, "Вы обменялись автомобилями с %s за $%i",PLAYER_NAME(playerid), g_CarOfferPrice[playerid]);
		SendClientMessage(playerid, CBLUEE, "Вы обменялись автомобилями с %s за $%i",PLAYER_NAME(g_CarOffer[playerid]), g_CarOfferPrice[playerid]);
		ResetPlayerCarTuning(playerid);
		ResetPlayerCarTuning(seller);
		RemoveHouseCar(ownHouse);
		RemoveHouseCar(g_PlayerInfo[seller][E_PLAYER_HOUSE]);
		CreateHouseCar(playerid);
		CreateHouseCar(seller);
		g_CarOffer[playerid] = NO_TARGET;
		g_CarOfferPrice[playerid] = 0;
		g_OfferType[playerid] = 0;
		return true;
	}
	else if(strcmp(option,"house",true) == 0)
	{
		new ownHouse = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		if(g_HouseOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить дом.");
		if(ownHouse == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
		new houseId = g_PlayerInfo[g_HouseOffer[playerid]][E_PLAYER_HOUSE];
		if(!IsPlayerNearPlayer(8.0, playerid, g_HouseOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(g_PlayerInfo[g_HouseOffer[playerid]][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У игрока нет дома");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_HouseOfferPrice[playerid])return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		new offeredHouse;
		offeredHouse = g_PlayerInfo[g_HouseOffer[playerid]][E_PLAYER_HOUSE];
		//---------------------------------------------------------------
		SaveHouseCarState(playerid);
		SaveHouseCarState(g_HouseOffer[playerid]);
		strmid(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_OWNER], PLAYER_NAME(g_HouseOffer[playerid]), 0, strlen(PLAYER_NAME(g_HouseOffer[playerid])), 255);
		strmid(g_HouseInfo[houseId][E_HOUSE_OWNER],PLAYER_NAME(playerid), 0, strlen(PLAYER_NAME(playerid)), 255);
		g_PlayerInfo[g_HouseOffer[playerid]][E_PLAYER_HOUSE] = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		g_PlayerInfo[playerid][E_PLAYER_HOUSE] = offeredHouse;
		g_HouseInfo[ownHouse][E_HOUSE_OWNER_ID] = g_HouseOffer[playerid];
		g_HouseInfo[houseId][E_HOUSE_OWNER_ID] = playerid;
		g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_HouseOfferPrice[playerid];
		g_PlayerInfo[g_HouseOffer[playerid]][E_PLAYER_CASH] +=g_HouseOfferPrice[playerid];
		SendClientMessage(g_HouseOffer[playerid], CBLUEE, "Вы обменялись домами с %s за $%i!",PLAYER_NAME(playerid), g_HouseOfferPrice[playerid]);
		SendClientMessage(playerid, CBLUEE, "Вы купили дом у %s за $%i", PLAYER_NAME(g_HouseOffer[playerid]), g_HouseOfferPrice[playerid]);
		RemoveHouseCar(ownHouse);
		RemoveHouseCar(houseId);
		CreateHouseCar(playerid);
		CreateHouseCar(g_HouseOffer[playerid]);
		UpdateHouses();
		g_HouseOffer[playerid] = NO_TARGET;
		g_HouseOfferPrice[playerid] = 0;
		g_OfferType[playerid] = 0;
		return true;
	}
	else if(strcmp(option,"medic",true) == 0)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_MEDICS) return SendClientMessage(playerid, CGRADD,  "Вы не медик.");
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		if(g_MedicCaller == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");
		if(IsPlayerConnected(g_MedicCaller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли запрос от %s.",PLAYER_NAME(g_MedicCaller));
			SendClientMessage(g_MedicCaller, CBLUEE,  "Медик %s принял ваш вызов, оставайтесь на месте.",PLAYER_NAME(playerid));
			new Float:x,Float:y,Float:z;
			GetPlayerPos(g_MedicCaller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);
			g_CalledService[g_MedicCaller] = 0;
			g_CheckpointActive[playerid] = true;
			g_MedicCaller = NO_TARGET;
			return true;
		}
	}
	else if(strcmp(option,"fbi",true) == 0)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_FBI) return SendClientMessage(playerid, CGRADD, "Вы не работаете в FBI.");
		if(g_FbiCaller == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");
		if(IsPlayerConnected(g_FbiCaller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли запрос от %s.",PLAYER_NAME(g_FbiCaller));
			SendClientMessage(g_FbiCaller, CBLUEE, "Агент FBI %s принял ваш вызов, оставайтесь на месте.",PLAYER_NAME(playerid));
			new Float:x,Float:y,Float:z;
			GetPlayerPos(g_FbiCaller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);
			g_CheckpointActive[playerid] = true;
			g_FbiCaller = NO_TARGET;
			return true;
		}
	}
	else if(strcmp(option,"police",true) == 0)
	{
		if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
		if(g_PoliceCaller == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");
		if(IsPlayerConnected(g_PoliceCaller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s",PLAYER_NAME(g_PoliceCaller));
			SendClientMessage(g_PoliceCaller, CBLUEE, "Патрульный %s принял Ваш вызов, оставайтесь на месте.",PLAYER_NAME(playerid));
			new Float:x,Float:y,Float:z;
			GetPlayerPos(g_PoliceCaller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);
			g_CalledService[g_PoliceCaller] = 0;
			g_CheckpointActive[playerid] = true;
			g_PoliceCaller = NO_TARGET;
			return true;
		}
	}
	else if(strcmp(option,"mechanic",true) == 0)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_MECHANIC) return SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");
		if(g_MechanicCaller == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");
		if(IsPlayerConnected(g_MechanicCaller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s",PLAYER_NAME(g_MechanicCaller));
			SendClientMessage(g_MechanicCaller, CBLUEE, "Механик %s принял Ваш вызов, оставайтесь на месте.",PLAYER_NAME(playerid));
			new Float:x,Float:y,Float:z;
			GetPlayerPos(g_MechanicCaller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);
			g_CalledService[g_MechanicCaller] = 0;
			g_CheckpointActive[playerid] = true;
			g_MechanicCaller = NO_TARGET;
			return true;
		}
	}
	else if(strcmp(option,"livesf",true) == 0)
	{
		if(g_InterviewOffer[playerid][0] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал дать интервъю.");
		if(IsPlayerConnected(g_InterviewOffer[playerid][0]))
		{
			if (!IsPlayerNearPlayer(9.0, playerid, g_InterviewOffer[playerid][0]))return SendClientMessage(playerid, CGRADD, "Вы далеко от репортёра.");
			SendClientMessage(g_InterviewOffer[playerid][0], CBLUEE, "Интервъю началось");
			SendClientMessage(playerid, CBLUEE, "Вы согласились на предложение репортёра, интервъю началось");
			g_InterviewState[playerid] = 2;
			g_InterviewState[g_InterviewOffer[playerid][0]] = 2;
			g_InterviewOffer[playerid][0] = NO_TARGET;
			return true;
		}
		return true;
	}
	/*else if(strcmp(x_job,"livels",true) == 0)
		{
			if(g_InterviewOffer[playerid][1] == NO_TARGET)  return SendMe(playerid, CGRADD, "Вам никто не предлагал дать интервъю.");
			if(IsPlayerConnected(g_InterviewOffer[playerid][1]))
			{
				if (!IsPlayerNearPlayer(9.0, playerid, g_InterviewOffer[playerid][1])) return SendMe(playerid, CGRADD, "Вы далеко от репортёра.");
				SendMe(g_InterviewOffer[playerid][1], -1, "Интервъю начато");
				SendMe(playerid, CBLUEE, "Вы согласились на предложение репортёра");
				g_InterviewState[playerid][1] = 2;
				g_InterviewState[g_InterviewOffer[playerid][1]][1] = 2;
				g_InterviewOffer[playerid][1] = NO_TARGET;
				return true;
			}
		}
		else if(strcmp(x_job,"livelv",true) == 0)
		{
			if(g_InterviewOffer[playerid][2] == NO_TARGET) return SendMe(playerid, CGRADD, "Вам никто не предлагал дать интервъю.");
			if(IsPlayerConnected(g_InterviewOffer[playerid][2]))
			{
				if (!IsPlayerNearPlayer(9.0, playerid, g_InterviewOffer[playerid][2])) return SendMe(playerid, CGRADD, "Вы далеко от репортёра.");
				SendMe(g_InterviewOffer[playerid][2], -1, "Интервъю начато");
				SendMe(playerid, CBLUEE, "Вы согласились на предложение репортёра");
				g_InterviewState[playerid][2] = 2;
				g_InterviewState[g_InterviewOffer[playerid][2]][2] = 2;
				g_InterviewOffer[playerid][2] = NO_TARGET;
				return true;
			}
		}*/
	else if(strcmp(option,"refill",true) == 0)
	{
		if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
		if(g_RefillOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам не предлагали заправиться.");
		if(!IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER || GetVehicleModel(GetPlayerVehicleID(playerid)) == 481 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 509 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 510) return SendClientMessage(playerid,CGRADD,"Вы не в машине");
		if(IsPlayerConnected(g_RefillOffer[playerid]))
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
			if(!IsPlayerNearPlayer(10.0, playerid, g_RefillOffer[playerid])) return	SendClientMessage(playerid, CGRADD, "Рядом с вами нет механика.");
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_RefillOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			if(g_VehicleFuel[GetPlayerVehicleID(playerid)] >=300)
			{
				SendClientMessage(playerid,CGRADD,"В вашем баке залито 300 литров, заправка невозможна");
				g_RefillOffer[playerid] = NO_TARGET;
				g_RefillOfferPrice[playerid] = 0;
				return true;
			}
			new fuelAmount = 300 - g_VehicleFuel[GetPlayerVehicleID(playerid)];
			SendClientMessage(playerid, CBLUEE, "Механик %s заправил вашу машину на 300 литров за $%i",PLAYER_NAME(g_RefillOffer[playerid]),g_RefillOfferPrice[playerid]);
			SendClientMessage(g_RefillOffer[playerid], CBLUEE, "Вы заправили машину  %s за $%i",PLAYER_NAME(playerid),g_RefillOfferPrice[playerid]);
			g_FuelStationInfo[g_FuelStationContract[g_RefillOffer[playerid]]][E_FUEL_STOCK] -= fuelAmount;
			g_FuelStationInfo[g_FuelStationContract[g_RefillOffer[playerid]]][E_FUEL_INCOME] += g_RefillOfferPrice[playerid]/2;
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_RefillOfferPrice[playerid];
			g_PlayerInfo[g_RefillOffer[playerid]][E_PLAYER_JOB_SALARY] +=g_RefillOfferPrice[playerid]/2;
			g_VehicleFuel[GetPlayerVehicleID(playerid)] += fuelAmount;
			new ownHouse = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
			if(ownHouse !=NO_HOUSE)
			{
				if(GetPlayerVehicleID(playerid) == g_HouseInfo[ownHouse][E_HOUSE_CAR]) { g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] += fuelAmount; }
			}
			g_RefillOffer[playerid] = NO_TARGET;
			g_RefillOfferPrice[playerid] = 0;
			g_FloodDelay[playerid] = gettime() + 5;
			return true;
		}
	}
	else if(strcmp(option,"zone",true) == 0)
	{
		if(g_ZoneOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал территорию.");
		if(!IsPlayerNearPlayer(8.0, playerid, g_ZoneOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
		if(IsPlayerConnected( g_ZoneOffer[playerid]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_ZoneOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			for(new i =1;i<sizeof(g_GangZoneInfo);i++)
			{
				if(IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]))
				{
					if(g_GangZoneInfo[i][E_GANGZONE_OWNER] != g_ZoneSellerGang[playerid]) return 	SendClientMessage(playerid, -1, "Вам не предлагали купить эту территорию");
					g_GangZoneInfo[i][E_GANGZONE_OWNER] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
					GangZoneStopFlashForAll(g_GangZoneInfo[i][E_GANGZONE_ID]);
					GangZoneHideForAll(g_GangZoneInfo[i][E_GANGZONE_ID]);
					GangZoneShowForAll(g_GangZoneInfo[i][E_GANGZONE_ID],GetGangZoneColor(i));
					SaveGangZones();
				}
			}
			SendClientMessage(playerid, CBLUEE, "Вы купили территорию у %s за $%i",PLAYER_NAME(g_ZoneOffer[playerid]), g_ZoneOfferPrice[playerid]);
			SendClientMessage(g_ZoneOffer[playerid], CBLUEE,  "Вы продали территорию %s за $%i",PLAYER_NAME(playerid),g_ZoneOfferPrice[playerid]);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_ZoneOfferPrice[playerid];
			g_PlayerInfo[g_ZoneOffer[playerid]][E_PLAYER_CASH]+= g_ZoneOfferPrice[playerid];
			g_ZoneOffer[playerid] = NO_TARGET;
			g_ZoneOfferPrice[playerid] = 0;
			g_ZoneSellerGang[playerid] = 0;
			return true;
		}
	}
	else if(strcmp(option,"hotdog",true) == 0)
	{
		new Float:health;
		if(g_HotdogOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал хотдог.");
		if(!IsPlayerNearPlayer(8.0, playerid, g_HotdogOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(IsPlayerConnected( g_HotdogOffer[playerid]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_HotdogOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.1, false, false, false, false, 0,SYNC_ALL); }
			if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] >=100)
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0,SYNC_ALL); }
				SetPlayerChatBubble(playerid,"блюёт",CPURPLE,20.0,10000);
			}
			GetPlayerHealth(playerid, health);
			PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			g_PlayerInfo[g_HotdogOffer[playerid]][E_PLAYER_JOB_SALARY] += g_HotdogOfferPrice[playerid]/2;
			SendClientMessage(playerid, CBLUEE, "Вы купили хотдог у %s за $%i",PLAYER_NAME(g_HotdogOffer[playerid]), g_HotdogOfferPrice[playerid]);
			SetPlayerChatBubble(playerid,"съел(a) хотдог",CPURPLE,20.0,10000);
			GivePlayerSatiety(playerid, 10);
			SendClientMessage(g_HotdogOffer[playerid], CBLUEE,  "Вы продали хотдог %s за $%i. Заработок: %i",PLAYER_NAME(playerid),g_HotdogOfferPrice[playerid],g_PlayerInfo[g_HotdogOffer[playerid]][E_PLAYER_JOB_SALARY]);
			g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_HotdogOfferPrice[playerid];
			g_BusinessInfo[g_HotdogContract[g_HotdogOffer[playerid]]][E_BUSINESS_INCOME] +=g_HotdogOfferPrice[playerid]/2;
			g_BusinessInfo[g_HotdogContract[g_HotdogOffer[playerid]]][E_BUSINESS_PRODUCTS] -=5;
			g_HotdogOffer[playerid] = NO_TARGET;
			g_HotdogOfferPrice[playerid] = 0;
			return true;
		}
	}
	else if(strcmp(option,"free",true) == 0)
	{
		if(g_FreeOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал свободу");
		if(!IsPlayerNearPlayer(8.0, playerid, g_FreeOffer[playerid])) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(IsPlayerConnected(g_FreeOffer[playerid]))
		{
			if(g_FreeOfferMethod[playerid] == 0)
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] > g_FreeOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SendClientMessage(playerid, CBLUEE, "Вы приняли услуги адвоката %s за $%i",PLAYER_NAME(g_FreeOffer[playerid]), g_FreeOfferPrice[playerid]);
				SendClientMessage(g_FreeOffer[playerid], CBLUEE, "Вы выпустили %s из тюрьмы за $%i",PLAYER_NAME(playerid),g_FreeOfferPrice[playerid]);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_FreeOfferPrice[playerid];
				g_PlayerInfo[g_FreeOffer[playerid]][E_PLAYER_CASH]+= g_FreeOfferPrice[playerid];
				g_FreeOffer[playerid] = NO_TARGET;
				g_FreeOfferPrice[playerid] = 0;
				g_FreeOfferMethod[playerid] = 0;
				SetPlayerInterior(playerid, 0);
				g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAILED] = 1;
				g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				return true;
			}
			if(g_FreeOfferMethod[playerid] == 1)
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < g_FreeOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SendClientMessage(playerid, CBLUEE, "Вы приняли услуги адвоката %s за $%i",PLAYER_NAME(g_FreeOffer[playerid]), g_FreeOfferPrice[playerid]);
				SendClientMessage(g_FreeOffer[playerid], CBLUEE,  "Вы выпустили %s из тюрьмы за $%i",PLAYER_NAME(playerid),g_FreeOfferPrice[playerid]);
				g_PlayerInfo[playerid][E_PLAYER_BANK] -=g_FreeOfferPrice[playerid];
				g_PlayerInfo[g_FreeOffer[playerid]][E_PLAYER_CASH]+= g_FreeOfferPrice[playerid];
				g_FreeOffer[playerid] = NO_TARGET;
				g_FreeOfferPrice[playerid] = 0;
				g_FreeOfferMethod[playerid] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAILED] = 1;
				g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				return true;
			}
		}
		return true;
	}
	else if(strcmp(option,"repair",true) == 0)
	{
		if(g_RepairOffer[playerid] == NO_TARGET) return SendClientMessage(playerid, CGRADD, "Вам не предлагали чинить машину.");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_RepairOfferPrice[playerid]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(IsPlayerConnected(g_RepairOffer[playerid]))
			{
				if(!IsPlayerNearPlayer(10.0, playerid, g_RepairOffer[playerid])) return	SendClientMessage(playerid, CGRADD, "Рядом с вами нет механика.");
				if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
				g_RepairVehicle[playerid] = GetPlayerVehicleID(playerid);
				SetVehicleHealth(g_RepairVehicle[playerid], 1000.0);
				RepairVehicle(GetPlayerVehicleID(playerid));
				SendClientMessage(playerid, CBLUEE, "Механик %s починил вашу машину за $%i",PLAYER_NAME(g_RepairOffer[playerid]), g_RepairOfferPrice[playerid]);
				SendClientMessage(g_RepairOffer[playerid], CBLUEE, "Вы починили атомобиль %s за $%i",PLAYER_NAME(playerid),g_RepairOfferPrice[playerid]);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=g_RepairOfferPrice[playerid];
				g_PlayerInfo[g_RepairOffer[playerid]][E_PLAYER_JOB_SALARY]+=g_RepairOfferPrice[playerid];
				g_RepairOffer[playerid] = NO_TARGET;
				g_RepairOfferPrice[playerid] = 0;
				return true;
			}
		}
		return true;
	}
	else { return true; }
	return 1;
}
