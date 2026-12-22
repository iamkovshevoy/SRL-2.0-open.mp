/*
	SRL - faction/medics
	Медики
*/
#if defined _srl_faction_medics_included
	#endinput
#endif
#define _srl_faction_medics_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_SessionDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_SessionDelay[playerid] = 0;
	return 1;
}

// ----- данные модуля -----
new g_HealOffer[MAX_PLAYERS];
new g_HealOfferPrice[MAX_PLAYERS];

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];
	if(pickupid == g_MiscPickup[10])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_MEDICS) return  SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		if(g_MedicineCount[playerid] >= 10) return  SendClientMessage(playerid, CGRADD, "Вы не можете взять больше аптечек");
		g_MedicineCount[playerid] += 10;
		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов аптечек");
		format(string, sizeof(string), "%s взял(а) несколько комплектов аптечек", PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else if(pickupid == g_MedicsPickup[0])//ls
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2398.3997,-1597.5476,858.9099);
		SetPlayerFacingAngle(playerid, 175.7132);
		SetPlayerVirtualWorld(playerid, 1);
		return true;
	}
	else if(pickupid == g_MedicsPickup[1])//выход из больнице
	{
		if(g_HospitalQueue[playerid]) return SendClientMessage(playerid, CGRADD,"Вы записаны на лечение. Необходимо пройти весь курс");
		new Float: health;
		GetPlayerHealth(playerid, health); // Узнаем, сколько у игрока жизней
		if(health < 60)
		{
			SendClientMessage(playerid,CYELLOW,"Мы не можем вас отпустить в таком состояние. Вызовите врача для прохождения лечения");
			SendClientMessage(playerid, CGREEN, "{1CF211}Используйте справочник {FFFFFF}(( /(dir)ectory - медики)) {1CF211}, далее {FFFFFF}(( /call [номер медика]))");
			return true;
		}
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1175.1573,-1325.7268,14.3906);
		SetPlayerFacingAngle(playerid, 270.1118);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_MainPickup[48])
	{
		new Float: health;
		GetPlayerHealth(playerid, health); // Узнаем, сколько у игрока жизней
		if(health >=100) return SendClientMessage(playerid, CGRADD,"Вы здоровы");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_HospitalPrice) return SendClientMessage(playerid, CGRADD,MSG_NO_MONEY);
		if(g_HospitalQueue[playerid]) return SendClientMessage(playerid, CGRADD,"Вы уже записаны на лечение");
		SendClientMessage(playerid, 0xFF8000AA,"Вы записались на прохождение полного курса лечения");
		g_HospitalQueue[playerid] = true;
		GivePlayerMoneyAC(playerid, -g_HospitalPrice);
		return true;
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Медики машины ] ---------------------------------------------
	if(enteredVehicle >= g_MedicVehicles[0] && enteredVehicle <= g_MedicVehicles[10])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_MEDICS)
		{
			SendClientMessage(playerid, CGRADD, "Вы не медицинский работник, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnSpawnForced(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] == false) return 1;
	if(g_KickboxTraining[playerid]) return 1; // проигравший бой появляется в спортзале (activity/martialarts)
	SetPlayerHealthAC(playerid, 40.0);
	SpawnPlayerAt(playerid, 2397.2429,-1636.1230,858.9211, 357.7850, 0, 1);
	return Y_HOOKS_BREAK_RETURN_0;
}

hook OnSpawnPlace(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_MEDICS) return 1;
	SpawnPlayerAt(playerid, 2390.9116,-1601.2614,858.9099, 178.8232, 0, 1);
	return Y_HOOKS_BREAK_RETURN_0;
}

// Лечение в палате: +10 HP каждые 20 секунд
hook OnPlayerSecond(playerid)
{
	if(!g_HospitalQueue[playerid]) return 1;
	g_HospitalHealTime[playerid] ++;
	if(g_HospitalHealTime[playerid] < 20) return 1;
	g_HospitalHealTime[playerid] = 0;
	new Float:health;
	GetPlayerHealth(playerid,health);
	GameTextForPlayer(playerid, "~g~+10 HP", 2000, 3);
	SetPlayerChatBubble(playerid,"+10 HP",0x00FF40AA,10.0,10000);
	SetPlayerHealthAC(playerid, health+10.0);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	if(health >= 100.0)
	{
		SendClientMessage(playerid, -1, "Вы были выписаны из больницы");
		g_HospitalQueue[playerid] = false;
		GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);
		g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] = false;
	}
	return 1;
}

DialogCreate:HealPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:HealPrice, DIALOG_STYLE_INPUT, "{30C3F0}Цена лечения:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:HealPrice(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::fm(playerid, "");
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:HealPrice);
	new amount;
	amount = strval(inputtext);
	if(amount < 100 || amount > 300) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 100 - 300");
	g_HospitalPrice = amount;
	SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
	SendClientMessageToAll(0x0080C0AA, "Государственная цена за лечение установлена в размере - $%i", g_HospitalPrice);
	return true;
}

DialogResponse:HealMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!IsPlayerConnected(g_HealOffer[playerid])) return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера."); // audit bug: array index
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_HealOfferPrice[playerid]) return 	SendClientMessage(g_HealOffer[playerid], CGRADD, "У этого игрока нет столько денег на руках.");
	g_PlayerInfo[g_HealOffer[playerid]][E_PLAYER_CASH] +=g_HealOfferPrice[playerid];
	GivePlayerMoneyAC(playerid, -g_HealOfferPrice[playerid]);
	SendClientMessage(playerid, CBLUEE,"Врач %s вылечил вас за $%i",PLAYER_NAME(g_HealOffer[playerid]), g_HealOfferPrice[playerid]);
	SendClientMessage(g_HealOffer[playerid], CBLUEE,"Вы вылечили %s за $%i",PLAYER_NAME(playerid), g_HealOfferPrice[playerid]);
	ShowMoneyChange(g_HealOffer[playerid], g_HealOfferPrice[playerid]);
	SetPlayerHealthAC(playerid, 100.0);
	if(g_MedicineCount[g_HealOffer[playerid]] >0) { g_MedicineCount[g_HealOffer[playerid]] -=1;}
	g_HealOffer[playerid] = NO_TARGET;
	g_HealOfferPrice[playerid] = 0;
	return true;
}

CMD:healaddict(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_MEDICS) return  SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");
	if(!IsPlayerInRangeOfPoint(playerid, 30.0, 2397.0969, -1635.5596, 858.9211)) return SendClientMessage(playerid, CGRADD, "Вы не в больнице");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /healaddict [ID]");
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_DrugWithdrawal[targetId]) return  SendClientMessage(playerid,CGRADD,"У пациента ломка, используйте: /breaking");
	if(s_SessionDelay[playerid] > gettime() ) return SendClientMessage(playerid,CGRADD,"Следущий сеанс можно провести через час");
	if(g_PlayerInfo[targetId][E_PLAYER_DRUG_ADDICTION] < 100)  return  SendClientMessage(playerid,CGRADD,"Данный пациент еще не готов к сеансу");
	g_PlayerInfo[targetId][E_PLAYER_DRUG_ADDICTION] -=100;
	SendClientMessage(targetId,CBLUEE,"Врач %s провёл с вами сеанс от наркозависимости",PLAYER_NAME(playerid));
	SendClientMessage(playerid,CBLUEE,"Вы провели сеанс от наркозависимости с %s. Следующий сеанс можно провести через час",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s провел(а) сеанс от наркозависимости с %s",PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	s_SessionDelay[targetId] = gettime()+ 3600;
	return true;
}

CMD:breaking(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION]!=F_MEDICS) return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /breaking [ID]");
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	if(!g_DrugWithdrawal[targetId]) return  SendClientMessage(playerid,CGRADD,"У пациента нет ломки.");
	g_StonedLevel[targetId] = 0;
	SetPlayerWeather(targetId,14);
	SendClientMessage(playerid,CBLUEE,"Вы спасли %s от ломки",PLAYER_NAME(targetId));
	SendClientMessage(targetId,CBLUEE,"Врач %s спас вас от ломки",PLAYER_NAME(playerid));
	g_DrugWithdrawal[targetId] = false;
	ApplyAnimation(targetId, "PED", "getup_front",4.1,false,true,true,false,0,SYNC_ALL);
	format(string, sizeof(string), "%s вылечил(а) %s от ломки",PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:heal(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION]!=F_MEDICS) return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");
	if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_MedicineCount[playerid] == 0) return SendClientMessage(playerid, CGRADD, "У вас нет с собой аптечек");
	if(sscanf(params, "u", targetId)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /heal [ID]");
		SendClientMessage(playerid, CBLUEE, "Аптечек с собой: %i",g_MedicineCount[playerid]);
		return true;
	}
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_HospitalQueue[targetId]) return	SendClientMessage(playerid, CGRADD, "Игрок уже записан на курс. Лечение невозможно");
	new targetVehicle = GetPlayerVehicleID(targetId);
	new playerVehicle = GetPlayerVehicleID(playerid);
	if (IsAmbulance(playerVehicle) && playerVehicle == targetVehicle || IsPlayerInRangeOfPoint(playerid, 40.0, 2397.0969, -1635.5596, 858.9211))
	{
		//new hp = 100-g_PlayerInfo[giveplayerid][E_PLAYER_HEALTH];
		SendClientMessage(playerid, CBLUEE, "Вы предложили %s вылечиться за $%i",PLAYER_NAME(targetId),g_HospitalPrice);
		format(string,sizeof(string), "{FFFFFF}Врач %s предлагает вам восстановить уровень здоровья.\nЖелаете воспользоваться услугой за {13ED3B}$%i?",PLAYER_NAME(playerid),g_HospitalPrice);
		Dialog_Open(targetId, Dialog:HealMenu, DIALOG_STYLE_MSGBOX, "{30C3F0}Лечение:", string, BUTTON_YES, BUTTON_NO);
		g_HealOffer[targetId] = playerid;
		g_HealOfferPrice[targetId] = g_HospitalPrice;
		format(string, sizeof(string), "%s предлагает %s вылечиться",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Вы не в медицинской машине / больнице");
}
