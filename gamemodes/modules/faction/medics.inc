#if defined _srl_faction_medics_included
	#endinput
#endif
#define _srl_faction_medics_included

#include <YSI_Coding\y_hooks>

static session_delay[MAX_PLAYERS];

new heal_offer[MAX_PLAYERS];
new heal_offer_price[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	session_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];

	if(pickupid == misc_pickup[10])
	{
		if(player_info[playerid][pd_faction] != F_MEDICS)
			return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(medicine_count[playerid] >= 10)
			return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше аптечек");


		medicine_count[playerid] += 10;


		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов аптечек");
		format(string, sizeof string, "%s взял(а) несколько комплектов аптечек", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}

	else if(pickupid == medics_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2398.3997, -1597.5476, 858.9099);
		SetPlayerFacingAngle(playerid, 175.7132);
		SetPlayerVirtualWorld(playerid, 1);

		return 1;
	}

	else if(pickupid == medics_pickup[1])
	{
		if(hospital_queue[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы записаны на лечение. Необходимо пройти весь курс");


		new Float:health;

		GetPlayerHealth(playerid, health);

		if(health < 60)
		{
			SendClientMessage(
				playerid,
				CYELLOW,
				"Мы не можем вас отпустить в таком состояние. Вызовите врача для прохождения лечения"
			);
			SendClientMessage(
				playerid,
				CGREEN,
				"{1CF211}Используйте справочник {FFFFFF}(( /(dir)ectory - медики)) {1CF211}, далее {FFFFFF}(( /call [номер медика]))"
			);

			return 1;
		}


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1175.1573, -1325.7268, 14.3906);
		SetPlayerFacingAngle(playerid, 270.1118);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == main_pickup[48])
	{
		new Float:health;

		GetPlayerHealth(playerid, health);

		if(health >= 100)
			return SendClientMessage(playerid, CGRADD, "Вы здоровы");


		if(player_info[playerid][pd_cash] < hospital_price)
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		if(hospital_queue[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже записаны на лечение");


		SendClientMessage(playerid, 0xFF8000AA, "Вы записались на прохождение полного курса лечения");


		hospital_queue[playerid] = true;


		GivePlayerMoneyAC(playerid, -hospital_price);


		return 1;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= medic_vehicles[0])
	{
		if(entered_vehicle <= medic_vehicles[10])
		{
			if(player_info[playerid][pd_faction] != F_MEDICS)
			{
				SendClientMessage(playerid, CGRADD, "Вы не медицинский работник, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}

	return 1;
}


hook OnSpawnForced(playerid)
{
	if(!player_info[playerid][pd_in_hospital])
		return 1;


	if(kickbox_training[playerid])
		return 1;


	SetPlayerHealthAC(playerid, 40.0);
	SpawnPlayerAt(playerid, 2397.2429, -1636.1230, 858.9211, 357.7850, 0, 1);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnSpawnPlace(playerid)
{
	if(player_info[playerid][pd_faction] != F_MEDICS)
		return 1;


	SpawnPlayerAt(playerid, 2390.9116, -1601.2614, 858.9099, 178.8232, 0, 1);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerSecond(playerid)
{
	if(!hospital_queue[playerid])
		return 1;


	hospital_heal_time[playerid]++;

	if(hospital_heal_time[playerid] < 20)
		return 1;


	hospital_heal_time[playerid] = 0;

	new Float:health;

	GetPlayerHealth(playerid, health);
	GameTextForPlayer(playerid, "~g~+10 HP", 2000, 3);
	SetPlayerChatBubble(playerid, "+10 HP", 0x00FF40AA, 10.0, 10000);
	SetPlayerHealthAC(playerid, health + 10.0);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	if(health >= 100.0)
	{
		SendClientMessage(playerid, -1, "Вы были выписаны из больницы");


		hospital_queue[playerid] = false;


		GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);


		player_info[playerid][pd_in_hospital] = false;
	}


	return 1;
}



DialogCreate:HealPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HealPrice,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Цена лечения:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:HealPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::fm(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:HealPrice);


	new amount;

	amount = strval(inputtext);

	if(amount < 100 || amount > 300)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 100 - 300");


	hospital_price = amount;


	SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
	SendClientMessageToAll(0x0080C0AA, "Государственная цена за лечение установлена в размере - $%i", hospital_price);


	return 1;
}


DialogResponse:HealMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!IsPlayerConnected(heal_offer[playerid]))
		return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера.");


	if(!response)
		return 1;


	if(player_info[playerid][pd_cash] < heal_offer_price[playerid])
		return SendClientMessage(heal_offer[playerid], CGRADD, "У этого игрока нет столько денег на руках.");


	player_info[heal_offer[playerid]][pd_cash] += heal_offer_price[playerid];


	GivePlayerMoneyAC(playerid, -heal_offer_price[playerid]);
	SendClientMessage(
		playerid,
		CBLUEE,
		"Врач %s вылечил вас за $%i",
		PlayerName(heal_offer[playerid]),
		heal_offer_price[playerid]
	);
	SendClientMessage(
		heal_offer[playerid],
		CBLUEE,
		"Вы вылечили %s за $%i",
		PlayerName(playerid),
		heal_offer_price[playerid]
	);
	ShowMoneyChange(heal_offer[playerid], heal_offer_price[playerid]);
	SetPlayerHealthAC(playerid, 100.0);


	if(medicine_count[heal_offer[playerid]] > 0)
		medicine_count[heal_offer[playerid]] -= 1;


	heal_offer[playerid] = NO_TARGET;
	heal_offer_price[playerid] = 0;


	return 1;
}



CMD:healaddict(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] != F_MEDICS)
		return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");


	if(!IsPlayerInRangeOfPoint(playerid, 30.0, 2397.0969, -1635.5596, 858.9211))
		return SendClientMessage(playerid, CGRADD, "Вы не в больнице");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /healaddict [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(drug_withdrawal[target_id])
		return SendClientMessage(playerid, CGRADD, "У пациента ломка, используйте: /breaking");


	if(session_delay[playerid] > gettime())
		return SendClientMessage(playerid, CGRADD, "Следущий сеанс можно провести через час");


	if(player_info[target_id][pd_drug_addiction] < 100)
		return SendClientMessage(playerid, CGRADD, "Данный пациент еще не готов к сеансу");


	player_info[target_id][pd_drug_addiction] -= 100;


	SendClientMessage(target_id, CBLUEE, "Врач %s провёл с вами сеанс от наркозависимости", PlayerName(playerid));
	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы провели сеанс от наркозависимости с %s. Следующий сеанс можно провести через час",
		PlayerName(target_id)
	);
	format(
		string,
		sizeof string,
		"%s провел(а) сеанс от наркозависимости с %s",
		PlayerName(playerid),
		PlayerName(target_id)
	);
	SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	session_delay[target_id] = gettime() + 3600;


	return 1;
}


CMD:breaking(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] != F_MEDICS)
		return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /breaking [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(!drug_withdrawal[target_id])
		return SendClientMessage(playerid, CGRADD, "У пациента нет ломки.");


	stoned_level[target_id] = 0;


	SetPlayerWeather(target_id, 14);
	SendClientMessage(playerid, CBLUEE, "Вы спасли %s от ломки", PlayerName(target_id));
	SendClientMessage(target_id, CBLUEE, "Врач %s спас вас от ломки", PlayerName(playerid));


	drug_withdrawal[target_id] = false;


	ApplyAnimation(target_id, "PED", "getup_front", 4.1, false, true, true, false, 0, SYNC_ALL);
	format(string, sizeof string, "%s вылечил(а) %s от ломки", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:heal(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_faction] != F_MEDICS)
		return SendClientMessage(playerid, CGRADD, "Вы не медицинский работник.");


	if(Iter_Contains(PaintballPlayer, playerid))
		return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(medicine_count[playerid] == 0)
		return SendClientMessage(playerid, CGRADD, "У вас нет с собой аптечек");


	if(sscanf(params, "u", target_id))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /heal [ID]");
		SendClientMessage(playerid, CBLUEE, "Аптечек с собой: %i", medicine_count[playerid]);

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(hospital_queue[target_id])
		return SendClientMessage(playerid, CGRADD, "Игрок уже записан на курс. Лечение невозможно");


	new
		target_vehicle = GetPlayerVehicleID(target_id),
		player_vehicle = GetPlayerVehicleID(playerid);

	if(IsAmbulance(player_vehicle) && player_vehicle == target_vehicle || IsPlayerInRangeOfPoint(playerid, 40.0, 2397.0969, -1635.5596, 858.9211))
	{
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы предложили %s вылечиться за $%i",
			PlayerName(target_id),
			hospital_price
		);
		format(
			string,
			sizeof string,
			"{FFFFFF}Врач %s предлагает вам восстановить уровень здоровья.\nЖелаете воспользоваться услугой за {13ED3B}$%i?",
			PlayerName(playerid),
			hospital_price
		);
		Dialog_Open(target_id, Dialog:HealMenu, DIALOG_STYLE_MSGBOX, "{30C3F0}Лечение:", string, BUTTON_YES, BUTTON_NO);


		heal_offer[target_id] = playerid;
		heal_offer_price[target_id] = hospital_price;


		format(string, sizeof string, "%s предлагает %s вылечиться", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не в медицинской машине / больнице");
}
