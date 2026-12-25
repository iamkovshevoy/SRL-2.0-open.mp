#if defined _srl_social_offers_included
	#endinput
#endif
#define _srl_social_offers_included

#include <YSI_Coding\y_hooks>



hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 65536)
	{
		if(offer_type[playerid] == 0)
			return (SendClientMessage(playerid, CGRADD, "Вам никто ничего не предлагал"), Y_HOOKS_BREAK_RETURN_1);


		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
			ApplyAnimation(playerid, "GANGS", "Invite_Yes", 4.0, false, false, false, false, 0, SYNC_ALL);


		if(offer_type[playerid] == 2)
			return (callcmd::use(playerid, "buydrugs"), Y_HOOKS_BREAK_RETURN_1);


		if(offer_type[playerid] == 4)
			return (callcmd::use(playerid, "car"), Y_HOOKS_BREAK_RETURN_1);


		if(offer_type[playerid] == 5)
			return (callcmd::use(playerid, "house"), Y_HOOKS_BREAK_RETURN_1);


		if(offer_type[playerid] == 6)
			return (callcmd::use(playerid, "ticket"), Y_HOOKS_BREAK_RETURN_1);


		if(offer_type[playerid] == 7)
			return (callcmd::use(playerid, "keys"), Y_HOOKS_BREAK_RETURN_1);


		if(offer_type[playerid] == 8)
			return (callcmd::use(playerid, "rab"), Y_HOOKS_BREAK_RETURN_1);
	}


	if(_:newkeys == 131072)
	{
		if(offer_type[playerid] == 0)
			return (SendClientMessage(playerid, CGRADD, "Вам никто ничего не предлагал"), Y_HOOKS_BREAK_RETURN_1);


		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
			ApplyAnimation(playerid, "GANGS", "Invite_No", 4.0, false, false, false, false, 0, SYNC_ALL);


		if(offer_type[playerid] == 2)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(drugs_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}


		if(offer_type[playerid] == 4)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(car_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}


		if(offer_type[playerid] == 5)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(house_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}


		if(offer_type[playerid] == 6)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(ticket_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}


		if(offer_type[playerid] == 7)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(lockpicks_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}


		if(offer_type[playerid] == 8)
		{
			SendClientMessage(playerid, CGRADD, "Вы отказались от предложения");
			SendClientMessage(foreman_offer[playerid], CREDD, "%s отказался от предложения", PlayerName(playerid));


			offer_type[playerid] = 0;
		}
	}


	return 1;
}



CMD:divorce(playerid, const params[])
{
	if(player_info[playerid][pd_married] < 1)
		return SendClientMessage(playerid, CGRADD, "Вы не женаты (замужем) ");


	SendClientMessage(playerid, CBLUEE, "Вы развелись, ваш(а) супруг(а) должна сделать тоже самое");


	player_info[playerid][pd_married] = 0;


	return 1;
}


CMD:propose(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_cash] < 100000)
		return SendClientMessage(playerid, CGRADD, "Вам нужно 100 000 на свадьбу.");


	if(player_info[playerid][pd_married] > 0)
		return SendClientMessage(playerid, CGRADD, "Вы уже женаты / замужем.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /propose [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_married] > 0)
		return SendClientMessage(playerid, CGRADD, "Человек уже состоит в браке.");


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	SendClientMessage(playerid, CBLUEE, "Вы предложили руку и сердце %s.", PlayerName(target_id));
	SendClientMessage(
		target_id,
		CBLUEE,
		"%s предлагает вам руку и сердце. Чтобы принять введите: {FFFFFF}/use marriage",
		PlayerName(playerid)
	);


	propose_offer[target_id] = playerid;


	return 1;
}


CMD:witness(playerid, const params[])
{
	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /witness [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return 1;
	}


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	SendClientMessage(playerid, CBLUEE, "Вы преложили %s быть свидетелем на вашей свадьбе.", PlayerName(target_id));
	SendClientMessage(
		target_id,
		CBLUEE,
		"%s предлагает Вам быть свидетелем на его/её свадьбе.(( Введите /use witness, чтобы принять )).",
		PlayerName(playerid)
	);


	marry_witness_offer[target_id] = playerid;


	return 1;
}


CMD:showpass(playerid, const params[])
{
	new
		string[512],
		target_id;

	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /showpass [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	}


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	new faction_text[32];

	switch(player_info[playerid][pd_faction])
	{
		case 0:
			faction_text = "-";

		case 1:
			faction_text = "Полиция LS";

		case 2:
			faction_text = "ФБР";

		case 3:
			faction_text = "ВМФ";

		case 7:
			faction_text = "Мэрия";

		case 8:
			faction_text = "Крупье";

		case 9:
			faction_text = "SA News";

		case 10:
			faction_text = "SFPD";

		case 11:
			faction_text = "Автошкола";

		case 12, 13, 14, 15, 17, 18, 5, 6, 4:
			faction_text = "Неизвестно";

		case 19:
			faction_text = "Армия ЛВ";

		case 21:
			faction_text = "LVPD";

		case F_MEDICS:
			faction_text = "МЧС";
	}


	new job_text[32];

	switch(player_info[playerid][pd_job])
	{
		case 1:
			job_text = "Водитель автобуса";

		case 2:
			job_text = "Механик";

		case 3:
			job_text = "Продавец хотдогов";

		case 4:
			job_text = "Таксист";

		case 5:
			job_text = "Развозчик продуктов";

		case 6:
			job_text = "Без работы";

		case 8:
			job_text = "Прораб";

		case 9:
			job_text = "Дальнобойщик";

		default:
			job_text = "Безработный";
	}


	new
		text3[20],
		text6[20],
		rank[10];

	switch(player_info[playerid][pd_rank])
	{
		case 0:
			rank = "-";

		case 1:
			rank = "1";

		case 2:
			rank = "2";

		case 3:
			rank = "3";

		case 4:
			rank = "4";

		case 5:
			rank = "5";

		case 6:
			rank = "6";

		case 7:
			rank = "7";

		case 8:
			rank = "8";

		case 9:
			rank = "9";

		case 10:
			rank = "10";

		case 11:
			rank = "11";

		case 12:
			rank = "12";

		case 13:
			rank = "13";

		case 14:
			rank = "14";

		case 15:
			rank = "15";

		case 16:
			rank = "16";
	}


	switch(player_info[playerid][pd_married])
	{
		case 1:
			text3 = "Есть";

		case 0:
			text3 = BUTTON_NO;
	}


	switch(player_info[playerid][pd_gun_license])
	{
		case true:
			text6 = "Есть";

		case false:
			text6 = BUTTON_NO;
	}


	new level = player_info[playerid][pd_level];

	format(
		string,
		sizeof string,
		"Имя: %s\tТелефон: %i\nЖена или Муж: %s\nПроживание в штате: %i лет\nРабота: %s\n\nОрганизация: %s\nРанг: %s\nРазрешение на оружие: %s\nЗаконопослушность: %i",
		PlayerName(playerid),
		player_info[playerid][pd_phone_number],
		text3,
		level,
		job_text,
		faction_text,
		rank,
		text6,
		player_info[playerid][pd_lawfulness]
	);
	Dialog_Message(target_id, "{30C3F0}Паспорт:", string, BUTTON_OK);
	SetPlayerChatBubble(playerid, "показал(а) свой паспорт", CPURPLE, 20.0, 10000);
	format(string, sizeof string, "%s показал(a) свой паспорт %s'у", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	flood_delay[playerid] = gettime() + 6;


	return 1;
}


CMD:use(playerid, const params[])
{
	new
		string[160],
		option[128];

	if(sscanf(params, "s[128]", option))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /use [действие]");


	if(strcmp(option, "witness", true) == 0)
	{
		if(marry_witness_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам не предлагали быть свидетелем.");


		if(IsPlayerConnected(marry_witness_offer[playerid]))
		{
			if(!IsPlayerNearPlayer(10.0, playerid, marry_witness_offer[playerid]))
			{
				return SendClientMessage(
					playerid,
					CGRADD,
					"Данный игрок, который просил, чтобы вы были свидетелем не рядом с вами "
				);
			}


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы приняли предложение  %s's быть свидетелем на свадьбе",
				PlayerName(marry_witness_offer[playerid])
			);
			SendClientMessage(
				marry_witness_offer[playerid],
				CBLUEE,
				"%s согласился быть вашим свидетелем на свадьбе.",
				PlayerName(playerid)
			);


			marry_witness[marry_witness_offer[playerid]] = playerid;
			marry_witness_offer[playerid] = NO_TARGET;
		}


		return 1;
	}

	else if(strcmp(option, "rab", true) == 0)
	{
		if(foreman_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал работу.");


		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы дали согласие на работу под руководством %s'a ",
			PlayerName(foreman_offer[playerid])
		);
		SendClientMessage(
			foreman_offer[playerid],
			CBLUEE,
			"%s дал(а) согласие на работу под вашим руководством",
			PlayerName(playerid)
		);


		job_foreman[playerid] = foreman_offer[playerid];
		foreman_offer[playerid] = NO_TARGET;
		offer_type[playerid] = 0;


		return 1;
	}

	else if(strcmp(option, "marriage", true) == 0)
	{
		if(propose_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал.");


		if(!IsPlayerInRangeOfPoint(playerid, 10.0, -1988.6638, 1117.8837, 54.4726))
			return SendClientMessage(playerid, CGRADD, "Вы не у церкви в Сан-Фиерро.");


		if(IsPlayerConnected(propose_offer[playerid]))
		{
			if(!IsPlayerNearPlayer(10.0, playerid, propose_offer[playerid]))
				return SendClientMessage(playerid, CGRADD, "Жених/Невеста не рядом с Вами.");


			if(marry_witness[propose_offer[playerid]] == NO_TARGET)
				return SendClientMessage(playerid, CGRADD, "У него/неё нет свидетеля.");


			if(IsPlayerConnected(marry_witness[propose_offer[playerid]]))
			{
				if(!IsPlayerNearPlayer(12.0, propose_offer[playerid], marry_witness[propose_offer[playerid]]))
					return SendClientMessage(playerid, CGRADD, "Нет рядом свидетелей.");


				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы приняли предложение от %s",
					PlayerName(propose_offer[playerid])
				);
				SendClientMessage(
					propose_offer[playerid],
					CBLUEE,
					"%s приняла ваш запрос быть вашей женой.",
					PlayerName(playerid)
				);

				new name[30];

				GetPlayerName(propose_offer[playerid], name, sizeof name);

				new second_name[30];

				GetPlayerName(playerid, second_name, sizeof second_name);


				if(Account_Exists(name))
				{
					new files = Account_Open(name);

					Account_SetString(files, "married_to", PlayerName(playerid));
					Account_Close(files);
				}


				if(Account_Exists(second_name))
				{
					new account = Account_Open(second_name);

					Account_SetString(account, "married_to", name);
					Account_Close(account);
				}


				SendClientMessageToAll(
					-1,
					"{0AF52D}Священник: {FFFFFF}Поздравляем! %s и %s теперь муж и жена",
					PlayerName(playerid),
					PlayerName(propose_offer[playerid])
				);


				player_info[propose_offer[playerid]][pd_cash] -= 100000;
				player_info[playerid][pd_married] = 1;
				player_info[propose_offer[playerid]][pd_married] = 1;
				marry_witness[propose_offer[playerid]] = NO_TARGET;
				propose_offer[playerid] = NO_TARGET;
			}
		}


		return 1;
	}

	else if(strcmp(option, "taxi", true) == 0)
	{
		if(transport_duty[playerid] != 1)
			return SendClientMessage(playerid, CGRADD, "Вы не работаете таксистом");


		if(taxi_caller == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");


		if(IsPlayerConnected(taxi_caller))
		{
			new
				Float:caller_x,
				Float:caller_y,
				Float:caller_z;

			GetPlayerPos(taxi_caller, caller_x, caller_y, caller_z);
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s.", PlayerName(taxi_caller));
			SendClientMessage(
				taxi_caller,
				CBLUEE,
				"Водитель такси %s принял ваш вызов, оставайтесь на месте.",
				PlayerName(playerid)
			);
			SetPlayerCP(playerid, caller_x, caller_y, caller_z, 8);


			called_service[taxi_caller] = 0;
			checkpoint_active[playerid] = true;
			taxi_caller = NO_TARGET;


			return 1;
		}
	}

	else if(strcmp(option, "ticket", true) == 0)
	{
		if(ticket_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам не выписывали штраф.");


		if(IsPlayerConnected(ticket_offer[playerid]))
		{
			if(!IsPlayerNearPlayer(5.0, playerid, ticket_offer[playerid]))
				return SendClientMessage(playerid, CGRADD, "Полицейский не рядом с вами.");


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы оплатили штраф в размере $%i офицеру %s.",
				ticket_amount[playerid],
				PlayerName(ticket_offer[playerid])
			);
			SendClientMessage(
				ticket_offer[playerid],
				CBLUEE,
				"%s оплатил штраф в размере $%i",
				PlayerName(playerid),
				ticket_amount[playerid]
			);


			player_info[playerid][pd_cash] -= ticket_amount[playerid];
			player_info[ticket_offer[playerid]][pd_cash] += ticket_amount[playerid];
			ticket_offer[playerid] = NO_TARGET;
			ticket_amount[playerid] = 0;
			offer_type[playerid] = 0;


			return 1;
		}
	}

	else if(strcmp(option, "keys", true) == 0)
	{
		if(lockpicks_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить ключи.");


		if(player_info[playerid][pd_cash] < lockpicks_offer_price[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		if(IsPlayerConnected(lockpicks_offer[playerid]))
		{
			if(!IsPlayerNearPlayer(8.0, playerid, lockpicks_offer[playerid]))
				return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


			if(player_info[playerid][pd_lockpicks] >= 20)
				return SendClientMessage(playerid, CGRADD, "Вы не можете унести больше ключей");


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы купили ключи (%i) за $%i у %s.",
				lockpicks_offer_amount[playerid],
				lockpicks_offer_price[playerid],
				PlayerName(lockpicks_offer[playerid])
			);
			SendClientMessage(
				lockpicks_offer[playerid],
				CBLUEE,
				"%s купил у вас ключи (%i) за $%i",
				PlayerName(playerid),
				lockpicks_offer_amount[playerid],
				lockpicks_offer_price[playerid]
			);


			player_info[playerid][pd_cash] -= lockpicks_offer_price[playerid];
			player_info[lockpicks_offer[playerid]][pd_cash] += lockpicks_offer_price[playerid];
			player_info[playerid][pd_lockpicks] += lockpicks_offer_amount[playerid];
			player_info[lockpicks_offer[playerid]][pd_lockpicks] -= lockpicks_offer_amount[playerid];
			lockpicks_offer[playerid] = NO_TARGET;
			lockpicks_offer_price[playerid] = 0;
			offer_type[playerid] = 0;


			return 1;
		}
	}

	else if(strcmp(option, "buydrugs", true) == 0)
	{
		if(drugs_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить наркотики.");


		if(player_info[playerid][pd_cash] < drugs_offer_price[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		if(player_info[playerid][pd_drugs] + drugs_offer_amount[playerid] > 1000)
			return SendClientMessage(playerid, CGRADD, "Вы не можете купить более 1000 грамм");


		if(IsPlayerConnected(drugs_offer[playerid]))
		{
			if(!IsPlayerNearPlayer(8.0, playerid, drugs_offer[playerid]))
				return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы купили %i грамм наркотиков за $%i у %s.",
				drugs_offer_amount[playerid],
				drugs_offer_price[playerid],
				PlayerName(drugs_offer[playerid])
			);
			SendClientMessage(
				drugs_offer[playerid],
				CBLUEE,
				"%s купил у вас %i грамм наркотиков за $%i",
				PlayerName(playerid),
				drugs_offer_amount[playerid],
				drugs_offer_price[playerid]
			);
			format(
				string,
				sizeof string,
				"%s достал(а) бумажник и передал(а) деньги %s'у",
				PlayerName(playerid),
				PlayerName(drugs_offer[playerid])
			);
			SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			player_info[playerid][pd_cash] -= drugs_offer_price[playerid];
			player_info[drugs_offer[playerid]][pd_cash] += drugs_offer_price[playerid];
			player_info[playerid][pd_drugs] += drugs_offer_amount[playerid];
			player_info[drugs_offer[playerid]][pd_drugs] -= drugs_offer_amount[playerid];
			drugs_offer[playerid] = NO_TARGET;
			drugs_offer_price[playerid] = 0;
			offer_type[playerid] = 0;
		}


		return 1;
	}

	else if(strcmp(option, "car", true) == 0)
	{
		new own_house = player_info[playerid][pd_house];

		if(car_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить машину.");


		if(own_house == NO_HOUSE || player_info[car_offer[playerid]][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		if(!IsPlayerNearPlayer(8.0, playerid, car_offer[playerid]))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(player_info[playerid][pd_cash] < car_offer_price[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		new seller = car_offer[playerid];

		SaveHouseCarState(playerid);
		SaveHouseCarState(seller);

		new
			model = player_info[playerid][pd_car][0],
			condition = player_info[playerid][pd_car_condition],
			fuel = player_info[playerid][pd_car_fuel];

		player_info[playerid][pd_car][0] = player_info[seller][pd_car][0];
		player_info[playerid][pd_car_condition] = player_info[seller][pd_car_condition];
		player_info[playerid][pd_car_fuel] = player_info[seller][pd_car_fuel];
		player_info[seller][pd_car][0] = model;
		player_info[seller][pd_car_condition] = condition;
		player_info[seller][pd_car_fuel] = fuel;
		player_info[playerid][pd_cash] -= car_offer_price[playerid];
		player_info[car_offer[playerid]][pd_cash] += car_offer_price[playerid];


		ResetPlayerCarDamage(car_offer[playerid]);
		ResetPlayerCarDamage(playerid);
		SendClientMessage(
			car_offer[playerid],
			CBLUEE,
			"Вы обменялись автомобилями с %s за $%i",
			PlayerName(playerid),
			car_offer_price[playerid]
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы обменялись автомобилями с %s за $%i",
			PlayerName(car_offer[playerid]),
			car_offer_price[playerid]
		);
		ResetPlayerCarTuning(playerid);
		ResetPlayerCarTuning(seller);
		RemoveHouseCar(own_house);
		RemoveHouseCar(player_info[seller][pd_house]);
		CreateHouseCar(playerid);
		CreateHouseCar(seller);


		car_offer[playerid] = NO_TARGET;
		car_offer_price[playerid] = 0;
		offer_type[playerid] = 0;


		return 1;
	}

	else if(strcmp(option, "house", true) == 0)
	{
		new own_house = player_info[playerid][pd_house];

		if(house_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал купить дом.");


		if(own_house == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		new house_id = player_info[house_offer[playerid]][pd_house];

		if(!IsPlayerNearPlayer(8.0, playerid, house_offer[playerid]))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(player_info[house_offer[playerid]][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, "У игрока нет дома");


		if(player_info[playerid][pd_cash] < house_offer_price[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		new offered_house;

		offered_house = player_info[house_offer[playerid]][pd_house];


		SaveHouseCarState(playerid);
		SaveHouseCarState(house_offer[playerid]);
		strmid(
			house_info[player_info[playerid][pd_house]][hd_owner],
			PlayerName(house_offer[playerid]),
			0,
			strlen(PlayerName(house_offer[playerid])),
			255
		);
		strmid(house_info[house_id][hd_owner], PlayerName(playerid), 0, strlen(PlayerName(playerid)), 255);


		player_info[house_offer[playerid]][pd_house] = player_info[playerid][pd_house];
		player_info[playerid][pd_house] = offered_house;
		house_info[own_house][hd_owner_id] = house_offer[playerid];
		house_info[house_id][hd_owner_id] = playerid;
		player_info[playerid][pd_cash] -= house_offer_price[playerid];
		player_info[house_offer[playerid]][pd_cash] += house_offer_price[playerid];


		SendClientMessage(
			house_offer[playerid],
			CBLUEE,
			"Вы обменялись домами с %s за $%i!",
			PlayerName(playerid),
			house_offer_price[playerid]
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы купили дом у %s за $%i",
			PlayerName(house_offer[playerid]),
			house_offer_price[playerid]
		);
		RemoveHouseCar(own_house);
		RemoveHouseCar(house_id);
		CreateHouseCar(playerid);
		CreateHouseCar(house_offer[playerid]);
		UpdateHouses();


		house_offer[playerid] = NO_TARGET;
		house_offer_price[playerid] = 0;
		offer_type[playerid] = 0;


		return 1;
	}

	else if(strcmp(option, "medic", true) == 0)
	{
		if(player_info[playerid][pd_faction] != F_MEDICS)
			return SendClientMessage(playerid, CGRADD, "Вы не медик.");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(medic_caller == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");


		if(IsPlayerConnected(medic_caller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли запрос от %s.", PlayerName(medic_caller));
			SendClientMessage(
				medic_caller,
				CBLUEE,
				"Медик %s принял ваш вызов, оставайтесь на месте.",
				PlayerName(playerid)
			);

			new
				Float:x,
				Float:y,
				Float:z;

			GetPlayerPos(medic_caller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);


			called_service[medic_caller] = 0;
			checkpoint_active[playerid] = true;
			medic_caller = NO_TARGET;


			return 1;
		}
	}

	else if(strcmp(option, "fbi", true) == 0)
	{
		if(player_info[playerid][pd_faction] != F_FBI)
			return SendClientMessage(playerid, CGRADD, "Вы не работаете в FBI.");


		if(fbi_caller == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");


		if(IsPlayerConnected(fbi_caller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли запрос от %s.", PlayerName(fbi_caller));
			SendClientMessage(
				fbi_caller,
				CBLUEE,
				"Агент FBI %s принял ваш вызов, оставайтесь на месте.",
				PlayerName(playerid)
			);

			new
				Float:x,
				Float:y,
				Float:z;

			GetPlayerPos(fbi_caller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);


			checkpoint_active[playerid] = true;
			fbi_caller = NO_TARGET;


			return 1;
		}
	}

	else if(strcmp(option, "police", true) == 0)
	{
		if(!IsPlayerInPoliceOrFbi(playerid))
			return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


		if(police_caller == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");


		if(IsPlayerConnected(police_caller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s", PlayerName(police_caller));
			SendClientMessage(
				police_caller,
				CBLUEE,
				"Патрульный %s принял Ваш вызов, оставайтесь на месте.",
				PlayerName(playerid)
			);

			new
				Float:x,
				Float:y,
				Float:z;

			GetPlayerPos(police_caller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);


			called_service[police_caller] = 0;
			checkpoint_active[playerid] = true;
			police_caller = NO_TARGET;


			return 1;
		}
	}

	else if(strcmp(option, "mechanic", true) == 0)
	{
		if(player_info[playerid][pd_job] != JOB_MECHANIC)
			return SendClientMessage(playerid, CGRADD, "Вы не работаете механиком");


		if(mechanic_caller == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Диспетчер: В данный момент вызовов нет");


		if(IsPlayerConnected(mechanic_caller))
		{
			SendClientMessage(playerid, CBLUEE, "Вы приняли вызов от %s", PlayerName(mechanic_caller));
			SendClientMessage(
				mechanic_caller,
				CBLUEE,
				"Механик %s принял Ваш вызов, оставайтесь на месте.",
				PlayerName(playerid)
			);

			new
				Float:x,
				Float:y,
				Float:z;

			GetPlayerPos(mechanic_caller, x, y, z);
			SetPlayerCP(playerid, x, y, z, 5);


			called_service[mechanic_caller] = 0;
			checkpoint_active[playerid] = true;
			mechanic_caller = NO_TARGET;


			return 1;
		}
	}

	else if(strcmp(option, "livesf", true) == 0)
	{
		if(interview_offer[playerid][0] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал дать интервъю.");


		if(IsPlayerConnected(interview_offer[playerid][0]))
		{
			if(!IsPlayerNearPlayer(9.0, playerid, interview_offer[playerid][0]))
				return SendClientMessage(playerid, CGRADD, "Вы далеко от репортёра.");


			SendClientMessage(interview_offer[playerid][0], CBLUEE, "Интервъю началось");
			SendClientMessage(playerid, CBLUEE, "Вы согласились на предложение репортёра, интервъю началось");


			interview_state[playerid] = 2;
			interview_state[interview_offer[playerid][0]] = 2;
			interview_offer[playerid][0] = NO_TARGET;


			return 1;
		}


		return 1;
	}

	else if(strcmp(option, "refill", true) == 0)
	{
		if(flood_delay[playerid] > gettime())
			return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


		if(refill_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам не предлагали заправиться.");


		if(!IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER || GetVehicleModel(GetPlayerVehicleID(playerid)) == 481 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 509 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 510)
			return SendClientMessage(playerid, CGRADD, "Вы не в машине");


		if(IsPlayerConnected(refill_offer[playerid]))
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
				return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


			if(!IsPlayerNearPlayer(10.0, playerid, refill_offer[playerid]))
				return SendClientMessage(playerid, CGRADD, "Рядом с вами нет механика.");


			if(player_info[playerid][pd_cash] < refill_offer_price[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			if(vehicle_fuel[GetPlayerVehicleID(playerid)] >= 300)
			{
				SendClientMessage(playerid, CGRADD, "В вашем баке залито 300 литров, заправка невозможна");


				refill_offer[playerid] = NO_TARGET;
				refill_offer_price[playerid] = 0;


				return 1;
			}


			new fuel_amount = 300 - vehicle_fuel[GetPlayerVehicleID(playerid)];

			SendClientMessage(
				playerid,
				CBLUEE,
				"Механик %s заправил вашу машину на 300 литров за $%i",
				PlayerName(refill_offer[playerid]),
				refill_offer_price[playerid]
			);
			SendClientMessage(
				refill_offer[playerid],
				CBLUEE,
				"Вы заправили машину  %s за $%i",
				PlayerName(playerid),
				refill_offer_price[playerid]
			);


			fuel_station_info[fuel_station_contract[refill_offer[playerid]]][fsd_stock] -= fuel_amount;
			fuel_station_info[fuel_station_contract[refill_offer[playerid]]][fsd_income] += refill_offer_price[playerid] / 2;
			player_info[playerid][pd_cash] -= refill_offer_price[playerid];
			player_info[refill_offer[playerid]][pd_job_salary] += refill_offer_price[playerid] / 2;
			vehicle_fuel[GetPlayerVehicleID(playerid)] += fuel_amount;

			new own_house = player_info[playerid][pd_house];

			if(own_house != NO_HOUSE)
			{
				if(GetPlayerVehicleID(playerid) == house_info[own_house][hd_car])
					player_info[playerid][pd_car_fuel] += fuel_amount;
			}


			refill_offer[playerid] = NO_TARGET;
			refill_offer_price[playerid] = 0;
			flood_delay[playerid] = gettime() + 5;


			return 1;
		}
	}

	else if(strcmp(option, "zone", true) == 0)
	{
		if(zone_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал территорию.");


		if(!IsPlayerNearPlayer(8.0, playerid, zone_offer[playerid]))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(!IsPlayerInGang(playerid))
			return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


		if(IsPlayerConnected(zone_offer[playerid]))
		{
			if(player_info[playerid][pd_cash] < zone_offer_price[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			for(new i = 1; i < sizeof gang_zone_info; i++)
			{
				if(IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
				{
					if(gang_zone_info[i][gd_owner] != zone_seller_gang[playerid])
						return SendClientMessage(playerid, -1, "Вам не предлагали купить эту территорию");


					gang_zone_info[i][gd_owner] = player_info[playerid][pd_faction];

					GangZoneStopFlashForAll(gang_zone_info[i][gd_id]);
					GangZoneHideForAll(gang_zone_info[i][gd_id]);
					GangZoneShowForAll(gang_zone_info[i][gd_id], GetGangZoneColor(i));
					SaveGangZones();
				}
			}


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы купили территорию у %s за $%i",
				PlayerName(zone_offer[playerid]),
				zone_offer_price[playerid]
			);
			SendClientMessage(
				zone_offer[playerid],
				CBLUEE,
				"Вы продали территорию %s за $%i",
				PlayerName(playerid),
				zone_offer_price[playerid]
			);


			player_info[playerid][pd_cash] -= zone_offer_price[playerid];
			player_info[zone_offer[playerid]][pd_cash] += zone_offer_price[playerid];
			zone_offer[playerid] = NO_TARGET;
			zone_offer_price[playerid] = 0;
			zone_seller_gang[playerid] = 0;


			return 1;
		}
	}

	else if(strcmp(option, "hotdog", true) == 0)
	{
		new Float:health;

		if(hotdog_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал хотдог.");


		if(!IsPlayerNearPlayer(8.0, playerid, hotdog_offer[playerid]))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(IsPlayerConnected(hotdog_offer[playerid]))
		{
			if(player_info[playerid][pd_cash] < hotdog_offer_price[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.1, false, false, false, false, 0, SYNC_ALL);


			if(player_info[playerid][pd_hunger] >= 100)
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
					ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0, SYNC_ALL);


				SetPlayerChatBubble(playerid, "блюёт", CPURPLE, 20.0, 10000);
			}


			GetPlayerHealth(playerid, health);
			PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


			player_info[hotdog_offer[playerid]][pd_job_salary] += hotdog_offer_price[playerid] / 2;


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы купили хотдог у %s за $%i",
				PlayerName(hotdog_offer[playerid]),
				hotdog_offer_price[playerid]
			);
			SetPlayerChatBubble(playerid, "съел(a) хотдог", CPURPLE, 20.0, 10000);
			GivePlayerSatiety(playerid, 10);
			SendClientMessage(
				hotdog_offer[playerid],
				CBLUEE,
				"Вы продали хотдог %s за $%i. Заработок: %i",
				PlayerName(playerid),
				hotdog_offer_price[playerid],
				player_info[hotdog_offer[playerid]][pd_job_salary]
			);


			player_info[playerid][pd_cash] -= hotdog_offer_price[playerid];
			business_info[hotdog_contract[hotdog_offer[playerid]]][bd_income] += hotdog_offer_price[playerid] / 2;
			business_info[hotdog_contract[hotdog_offer[playerid]]][bd_products] -= 5;
			hotdog_offer[playerid] = NO_TARGET;
			hotdog_offer_price[playerid] = 0;


			return 1;
		}
	}

	else if(strcmp(option, "free", true) == 0)
	{
		if(free_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам никто не предлагал свободу");


		if(!IsPlayerNearPlayer(8.0, playerid, free_offer[playerid]))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(IsPlayerConnected(free_offer[playerid]))
		{
			if(free_offer_method[playerid] == 0)
			{
				if(player_info[playerid][pd_cash] > free_offer_price[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы приняли услуги адвоката %s за $%i",
					PlayerName(free_offer[playerid]),
					free_offer_price[playerid]
				);
				SendClientMessage(
					free_offer[playerid],
					CBLUEE,
					"Вы выпустили %s из тюрьмы за $%i",
					PlayerName(playerid),
					free_offer_price[playerid]
				);


				player_info[playerid][pd_cash] -= free_offer_price[playerid];
				player_info[free_offer[playerid]][pd_cash] += free_offer_price[playerid];
				free_offer[playerid] = NO_TARGET;
				free_offer_price[playerid] = 0;
				free_offer_method[playerid] = 0;


				SetPlayerInterior(playerid, 0);


				player_info[playerid][pd_jail_time] = 0;
				player_info[playerid][pd_jailed] = 1;
				player_info[playerid][pd_wanted_level] = 0;


				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);


				return 1;
			}


			if(free_offer_method[playerid] == 1)
			{
				if(player_info[playerid][pd_bank] < free_offer_price[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы приняли услуги адвоката %s за $%i",
					PlayerName(free_offer[playerid]),
					free_offer_price[playerid]
				);
				SendClientMessage(
					free_offer[playerid],
					CBLUEE,
					"Вы выпустили %s из тюрьмы за $%i",
					PlayerName(playerid),
					free_offer_price[playerid]
				);


				player_info[playerid][pd_bank] -= free_offer_price[playerid];
				player_info[free_offer[playerid]][pd_cash] += free_offer_price[playerid];
				free_offer[playerid] = NO_TARGET;
				free_offer_price[playerid] = 0;
				free_offer_method[playerid] = 0;
				player_info[playerid][pd_jail_time] = 0;
				player_info[playerid][pd_jailed] = 1;
				player_info[playerid][pd_wanted_level] = 0;


				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);


				return 1;
			}
		}


		return 1;
	}

	else if(strcmp(option, "repair", true) == 0)
	{
		if(repair_offer[playerid] == NO_TARGET)
			return SendClientMessage(playerid, CGRADD, "Вам не предлагали чинить машину.");


		if(player_info[playerid][pd_cash] < repair_offer_price[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		if(IsPlayerInAnyVehicle(playerid))
		{
			if(IsPlayerConnected(repair_offer[playerid]))
			{
				if(!IsPlayerNearPlayer(10.0, playerid, repair_offer[playerid]))
					return SendClientMessage(playerid, CGRADD, "Рядом с вами нет механика.");


				if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
					return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


				repair_vehicle[playerid] = GetPlayerVehicleID(playerid);

				SetVehicleHealth(repair_vehicle[playerid], 1000.0);
				RepairVehicle(GetPlayerVehicleID(playerid));
				SendClientMessage(
					playerid,
					CBLUEE,
					"Механик %s починил вашу машину за $%i",
					PlayerName(repair_offer[playerid]),
					repair_offer_price[playerid]
				);
				SendClientMessage(
					repair_offer[playerid],
					CBLUEE,
					"Вы починили атомобиль %s за $%i",
					PlayerName(playerid),
					repair_offer_price[playerid]
				);


				player_info[playerid][pd_cash] -= repair_offer_price[playerid];
				player_info[repair_offer[playerid]][pd_job_salary] += repair_offer_price[playerid];
				repair_offer[playerid] = NO_TARGET;
				repair_offer_price[playerid] = 0;


				return 1;
			}
		}


		return 1;
	}

	else
		return 1;


	return 1;
}
