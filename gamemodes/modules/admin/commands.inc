#if defined _srl_admin_commands_included
	#endinput
#endif
#define _srl_admin_commands_included

new Float:teleport_destination[MAX_PLAYERS][3];



alias:sp("spawn")
CMD:sp(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	RespawnPlayer(playerid);


	return 1;
}


CMD:delcar(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(is_server_vehicle[GetPlayerVehicleID(playerid)])
		return SendClientMessage(playerid, CGRADD, "Нельзя удалить серверное авто");


	RemoveVehicle(GetPlayerVehicleID(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы удалили автомобиль, ID: %i", GetPlayerVehicleID(playerid));


	return 1;
}


alias:clearchat("cc")
CMD:clearchat(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new line_count;

	while(line_count++ < 50)
		SendClientMessageToAll(-1, "");


	return 1;
}


CMD:setname(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setname [ID], чтобы подтвердить заявку");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(Account_Exists(requested_nickname[target_id]))
		return SendClientMessage(playerid, CGRADD, "Ник уже занят!");


	if(strlen(requested_nickname[target_id]) < 3)
		return SendClientMessage(playerid, CGRADD, "Игрок не подавал заявки на смену ника");


	format(next_nickname, sizeof next_nickname, "%s", requested_nickname[target_id]);
	ChangePlayerName(target_id);


	return 1;
}


CMD:forceskin(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /forceskin [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SendClientMessage(target_id, CBLUEE, "Вы были допущены к изменению скина администратором сервера");
	SendClientMessage(playerid, CBLUEE, "Вы допустили %s к изменению скина", PlayerName(target_id));

	if(IsPlayerInWorkdayFaction(target_id))
		return Dialog_Show(target_id, Dialog:SkinActions);


	if(player_info[target_id][pd_faction] == F_NONE)
		return callcmd::buyodezhda(playerid, "");


	SendClientMessage(target_id, -1, "Выберите вид своего игрока:");
	SendClientMessage(target_id, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(target_id, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
	SetPlayerInterior(target_id, 5);
	ShowMenuForPlayer(skin_select_menu[0], target_id);


	previous_skin[target_id] = GetPlayerSkin(target_id);
	invite_skin[target_id] = previous_skin[target_id];

	new skin = 2 + random(100);

	SetPlayerVirtualWorld(target_id, skin);
	SetPlayerPosAC(target_id, 222.3489, -8.5845, 1002.2109);
	SetPlayerFacingAngle(target_id, 266.7302);
	SetPlayerCameraPos(target_id, 222.3489 + 3, -8.5845, 1002.2109);
	SetPlayerCameraLookAt(target_id, 222.3489, -8.5845, 1002.2109);
	TogglePlayerControllable(target_id, false);


	skin_select_faction[target_id] = player_info[target_id][pd_faction];
	skin_select_index[target_id] = 2;
	player_info[target_id][pd_uniform_skin] = invite_skin[target_id];
	buying_clothes[target_id] = false;


	return 1;
}


CMD:skin(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new level;

	if(sscanf(params, "i", level))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /skin [id скина]");


	if(level > 299 || level < 1)
		return SendClientMessage(playerid, CGRADD, "Неправильный ID скина.");


	player_info[playerid][pd_uniform_skin] = level;
	player_info[playerid][pd_skin][0] = level;

	SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);
	PlayerPlaySound(playerid, 1132, 0.0, 0.0, 0.0);


	return 1;
}


CMD:setskin(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		target_id,
		level;

	if(sscanf(params, "uI(0)", target_id, level))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskin [ID] [ID скина]");


	if(level > 299 || level < 1)
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskin [ID] [id скина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	player_info[target_id][pd_skin][0] = level;


	SendClientMessage(target_id, CBLUEE, "Ваш скин был изменен администратором %s ", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы изменили скин %s на номер: %i.", PlayerName(target_id), level);
	SetPlayerSkin(target_id, player_info[target_id][pd_skin][0]);


	return 1;
}


CMD:setmodel(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		target_id,
		level;

	if(sscanf(params, "uI(0)", target_id, level))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmodel [ID] [ID скина]");


	if(level > 299 || level < 1)
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmodel [ID] [id скина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	SendClientMessage(target_id, CBLUEE, "Ваш скин был изменен администратором %s ", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы изменили скин %s на номер: %i.", PlayerName(target_id), level);
	SetPlayerSkin(target_id, level);


	return 1;
}


CMD:setmats(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		stat_id,
		amount;

	if(sscanf(params, "ii", stat_id, amount))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmats [номер] [количество]");
		SendClientMessage(
			playerid,
			CYELLOW,
			"Подсказка: [1 - Армия LV], [2- ВМФ], [4- FBI], [5 - LSPD], [6 - SFPD], [7 - LVPD]"
		);
		SendClientMessage(
			playerid,
			CYELLOW,
			"Подсказка: [8 - Якудза], [9 - LCN], [10 - RM] [13 - Металлолома на складе]"
		);
		SendClientMessage(playerid, CYELLOW, "Подсказка: [14 - Продуктов на складе] [15 - Склад Байкеров]");

		return 1;
	}


	switch(stat_id)
	{
		case 1:
		{
			materials_storage[13] = amount;


			format(string, sizeof string, "[R]: Материалы Армии ЛВ: {FFFFFF}%i", amount);
		}

		case 2:
		{
			materials_storage[0] = amount;


			format(string, sizeof string, "[R]: Материалы ВМФ: {FFFFFF}%i", amount);
		}

		case 4:
		{
			materials_storage[4] = amount;


			format(string, sizeof string, "[R]: Материалы FBI: {FFFFFF}%i", amount);
		}

		case 5:
		{
			materials_storage[1] = amount;


			format(string, sizeof string, "[R]: Материалы LSP: {FFFFFF}%i", amount);
		}

		case 6:
		{
			materials_storage[2] = amount;


			format(string, sizeof string, "[R]: Материалы SFPD: {FFFFFF}%i", amount);
		}

		case 7:
		{
			materials_storage[3] = amount;


			format(string, sizeof string, "[R]: Материалы LVPD: {FFFFFF}%i", amount);
		}

		case 8:
		{
			materials_storage[5] = amount;


			format(string, sizeof string, "[R]: Материалы Якудза: {FFFFFF}%i", amount);
		}

		case 9:
		{
			materials_storage[7] = amount;


			format(string, sizeof string, "[R]: Материалы ЛКН: {FFFFFF}%i", amount);
		}

		case 10:
		{
			materials_storage[6] = amount;


			format(string, sizeof string, "[R]: Материалы РМ: {FFFFFF}%i", amount);
		}

		case 13:
		{
			raw_materials[0] = amount;


			format(string, sizeof string, "Металлолома на складе: {FFFFFF}%i", amount);
		}

		case 14:
		{
			raw_materials[1] = amount;


			format(string, sizeof string, "Продуктов на складе: {FFFFFF}%i", amount);
		}

		case 15:
		{
			materials_storage[14] = amount;


			format(string, sizeof string, "Склад Байкеров: {FFFFFF}%i", amount);
		}

		default:
			format(string, sizeof string, "[Ошибка]");
	}


	SendClientMessage(playerid, CYELLOW, string);


	return 1;
}


CMD:setmoney(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		stat_id,
		amount;

	if(sscanf(params, "ii", stat_id, amount))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmoney [номер] [количество]");
		SendClientMessage(playerid, CYELLOW, "Подсказка: [1 RM], [2- Якудза], [3- LCN]");

		return 1;
	}


	switch(stat_id)
	{
		case 1:
		{
			mafia_bank[2] = amount;


			format(string, sizeof string, "[R]: RM банк: {FFFFFF}%i", amount);
		}

		case 2:
		{
			mafia_bank[1] = amount;


			format(string, sizeof string, "[R]: Якудза банк: {FFFFFF}%i", amount);
		}

		case 3:
		{
			mafia_bank[0] = amount;


			format(string, sizeof string, "[R]: LCN банк: {FFFFFF}%i", amount);
		}

		default:
			format(string, sizeof string, "[Ошибка]");
	}


	SendClientMessage(playerid, CYELLOW, string);


	return 1;
}


CMD:setstat(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		stat_id,
		amount;

	if(sscanf(params, "uii", target_id, stat_id, amount))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setstat [ID] [номер] [количество]");
		SendClientMessage(playerid, CGRADD, "1. LVL | 2.  Законка | 3. Маты | 4. Скин | 5. Убийства");
		SendClientMessage(playerid, CGRADD, "6. Тел. номер | 7. Exp | 8. Дом | 9.  Бизнес");
		SendClientMessage(playerid, CGRADD, "10. VIP | 11. Работа | 12. Аптечки | 13. Банк");
		SendClientMessage(playerid, CGRADD, "14. Баланс моб | 15. Деньги | 16. Варны | 17. Наркотики");
		SendClientMessage(playerid, CGRADD, "18. Фракция | 19. Донат счёт | 20. Розыск");
		SendClientMessage(playerid, CGRADD, "21. Стиль: BOX | 22. Конг Фу | 23. КикБокс");
		SendClientMessage(
			playerid,
			CGRADD,
			"24. RP рейтин | 25. Ранг | 26. Машина | 27. Первый цвет авто | 29. Наркозависимость"
		);
		SendClientMessage(playerid, CGRADD, "31. Фрак. скин | 32. Женат | 33. Состояние авто | 34. Мастерская");
		SendClientMessage(
			playerid,
			CGRADD,
			"35. Вторая машина | 36. Номер акк | 37. Скилл дальноблойщика | 38. Скин на 2-ой полке"
		);
		SendClientMessage(playerid, CGRADD, "41. Скилл такси | 42. Exp таксиста | 43. Голод");

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return 1;


	switch(stat_id)
	{
		case 1:
		{
			player_info[target_id][pd_level] = amount;


			format(string, sizeof string, "[R]: LVL %s: {FFFFFF}%i", PlayerName(target_id), amount);
			SetPlayerScore(target_id, player_info[target_id][pd_level]);
		}

		case 2:
		{
			player_info[target_id][pd_lawfulness] = amount;


			format(string, sizeof string, "[R]: Законопослушность %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 3:
		{
			player_info[target_id][pd_materials] = amount;


			format(string, sizeof string, "[R]: Материалы %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 4:
		{
			player_info[target_id][pd_skin][0] = amount;


			format(string, sizeof string, "[R]: Skin %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 5:
		{
			player_info[target_id][pd_kills] = amount;


			format(string, sizeof string, "[R]: Убийства %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 6:
		{
			player_info[target_id][pd_phone_number] = amount;


			format(string, sizeof string, "[R]: Номер телефона %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 7:
		{
			player_info[target_id][pd_exp] = amount;


			format(string, sizeof string, "[R]: EXP %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 8:
		{
			player_info[target_id][pd_house] = amount;


			format(string, sizeof string, "[R]: Номер дома %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 9:
		{
			player_info[target_id][pd_business] = amount;


			format(string, sizeof string, "[R]: Бизнес %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 10:
		{
			player_info[target_id][pd_vip] = amount;


			format(string, sizeof string, "[R]: VIP статус %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 11:
		{
			player_info[target_id][pd_job] = amount;


			format(string, sizeof string, "[R]: Работа %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 13:
		{
			player_info[target_id][pd_bank] = amount;


			format(string, sizeof string, "[R]: Банк %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 15:
		{
			player_info[target_id][pd_cash] = amount;


			format(string, sizeof string, "[R]: Наличка %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 14:
		{
			player_info[target_id][pd_phone_balance] = amount;


			format(string, sizeof string, "[R]: Баланс мобильного %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 16:
		{
			player_info[target_id][pd_warns] = amount;


			format(string, sizeof string, "[R]: Warns %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 17:
		{
			player_info[target_id][pd_drugs] = amount;


			format(string, sizeof string, "[R]: Наркотики %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 18:
		{
			player_info[target_id][pd_faction] = amount;


			UpdateFactionMember(target_id);


			player_info[target_id][pd_rank] = 1;


			format(string, sizeof string, "[R]: Фракция %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 19:
		{
			player_info[target_id][pd_donate_total] = amount;


			format(string, sizeof string, "[R]: Донат счётчик %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 20:
		{
			player_info[target_id][pd_wanted_level] = amount;


			SetPlayerWantedLevel(target_id, amount);
			format(string, sizeof string, "[R]: Уровень розыска %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 21:
		{
			player_info[target_id][pd_fight_skill][0] = amount;


			format(string, sizeof string, "[R]: Скилл BOX %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 22:
		{
			player_info[target_id][pd_fight_skill][1] = amount;


			format(string, sizeof string, "[R]: Скилл Конг Фу %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 23:
		{
			player_info[target_id][pd_fight_skill][2] = amount;


			format(string, sizeof string, "[R]: Скилл Кик Бокс %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 25:
		{
			player_info[target_id][pd_rank] = amount;


			format(string, sizeof string, "[R]: Ранг %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 26:
		{
			ResetPlayerCarTuning(target_id);


			player_info[target_id][pd_car][0] = amount;


			format(string, sizeof string, "[R]: Машина %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 27:
		{
			player_info[target_id][pd_car_tuning][13] = amount;


			format(string, sizeof string, "[R]: Первый цвет машины %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 29:
		{
			player_info[target_id][pd_drug_addiction] = amount;


			format(string, sizeof string, "[R]: Наркозависимость %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 31:
		{
			player_info[target_id][pd_uniform_skin] = amount;


			format(string, sizeof string, "[R]: JobSkin %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 32:
		{
			player_info[target_id][pd_married] = amount;


			format(string, sizeof string, "[R]: Женат / Замужем %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 33:
		{
			player_info[target_id][pd_car_condition] = amount;


			format(string, sizeof string, "[R]: Проценты ТС %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 34:
		{
			player_info[target_id][pd_workshop] = amount;


			format(string, sizeof string, "[R]: Автомасерская %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 36:
		{
			player_info[target_id][pd_register_number] = amount;


			format(string, sizeof string, "[R]: Номер аккаунта %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 38:
		{
			player_info[target_id][pd_skin][1] = amount;


			format(string, sizeof string, "[R]: Скин со второй полке %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 37:
		{
			player_info[target_id][pd_trucker_level] = amount;
			player_info[target_id][pd_trucker_exp] = 100;


			format(string, sizeof string, "[R]: Скилл дальбойщика %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 41:
		{
			player_info[target_id][pd_taxi_level] = amount;


			format(string, sizeof string, "[R]: Скилл таксиста %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 42:
		{
			player_info[target_id][pd_taxi_exp] = amount;


			format(string, sizeof string, "[R]: Exp такси %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 43:
		{
			player_info[target_id][pd_hunger] = amount;


			format(string, sizeof string, "[R]: Голод %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		default:
			format(string, sizeof string, "Ошибка: %i", amount);
	}


	SendClientMessage(playerid, CYELLOW, string);


	return 1;
}


CMD:setskill(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		stat_id,
		amount;

	if(sscanf(params, "uii", target_id, stat_id, amount))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskill [ID] [номер] [количество]");
		SendClientMessage(playerid, -1, "1. Desert 2. M4 3. AK47 4. Shot 5. MP5");

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return 1;


	switch(stat_id)
	{
		case 1:
		{
			player_info[target_id][pd_gun_skill][1] = amount;


			format(string, sizeof string, "[R]: Skill Deagle %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 2:
		{
			player_info[target_id][pd_gun_skill][4] = amount;


			format(string, sizeof string, "[R]: Skill M4 %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 3:
		{
			player_info[target_id][pd_gun_skill][3] = amount;


			format(string, sizeof string, "[R]: Skill AK47 %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 4:
		{
			player_info[target_id][pd_gun_skill][5] = amount;


			format(string, sizeof string, "[R]: Skill ShotGun %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		case 5:
		{
			player_info[target_id][pd_gun_skill][2] = amount;


			format(string, sizeof string, "[R]: Skill MP5 %s: {FFFFFF}%i", PlayerName(target_id), amount);
		}

		default:
			format(string, sizeof string, "Ошибка: %i", amount);
	}


	SetPlayerSkills(target_id);
	SendClientMessage(playerid, CYELLOW, string);


	return 1;
}


CMD:noooc(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(!ooc_disabled)
	{
		ooc_disabled = true;


		SendClientMessageToAll(CBLUEE, "Уведомление: Общий чат выключен администратором сервера");
	}

	else if(ooc_disabled)
	{
		ooc_disabled = false;


		SendClientMessageToAll(CBLUEE, "Уведомление: Общий чат включен администратором сервера");
	}


	return 1;
}


CMD:fstyle(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new fight_style;

	if(sscanf(params, "i", fight_style))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /fstyle [style 1-4]");


	if(fight_style < 1 || fight_style > 4)
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /fstyle [style 1-4]");


	switch(fight_style)
	{
		case 1:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);

		case 2:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);

		case 3:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);

		case 4:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
	}


	SendClientMessage(playerid, -1, "Выбранный стиль борьбы: %i установлен", fight_style);


	return 1;
}


CMD:hi(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] <= 0)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /hi [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!IsPlayerNearPlayer(2.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	new Float:angle;

	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(target_id, angle + 180);
	format(string, sizeof string, "%s пожал(а) руку %s'у", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	ApplyAnimation(playerid, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, SYNC_ALL);
	ApplyAnimation(target_id, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, SYNC_ALL);


	return 1;
}


CMD:ram(playerid, const params[])
{
	for(new i = 0; i < sizeof business_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 6.0, business_info[i][bd_entrance_x], business_info[i][bd_entrance_y], business_info[i][bd_entrance_z]))
		{
			if(player_info[playerid][pd_admin_level] < 1)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			SetPlayerInterior(playerid, business_info[i][bd_interior]);
			SetPlayerPosAC(
				playerid,
				business_info[i][bd_exit_x],
				business_info[i][bd_exit_y],
				business_info[i][bd_exit_z]
			);
			SetPlayerVirtualWorld(playerid, business_info[i][bd_world]);


			return 1;
		}
	}


	if(IsPlayerInPoliceOrFbi(playerid) || IsPlayerInArmy(playerid) || player_info[playerid][pd_admin_level] >= 3)
	{
		for(new i = 0; i < sizeof house_info; i++)
		{
			if(IsPlayerInRangeOfPoint(playerid, 3.0, house_info[i][hd_entrance][0], house_info[i][hd_entrance][1], house_info[i][hd_entrance][2]))
			{
				SetPlayerVirtualWorld(playerid, i + 50);
				SetPlayerInterior(playerid, house_info[i][hd_interior]);
				SetPlayerPosAC(
					playerid,
					house_info[i][hd_exit][0],
					house_info[i][hd_exit][1],
					house_info[i][hd_exit][2]
				);
			}
		}
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не представитель Армии/ФБР/Полиции.");


	return 1;
}


CMD:fixveh(playerid, const params[])
{
	new tmp[128];

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, -1, "Используйте: /fixveh [радиус]");


	SendClientMessage(playerid, CYELLOW, "Машины в данном радиусе заправлены и отремонтированы");

	new
		Float:pos = floatstr(tmp),
		Float:car_x,
		Float:car_y,
		Float:car_z;

	foreach(new cars : Vehicle)
	{
		GetVehiclePos(cars, car_x, car_y, car_z);

		if(IsPlayerInRangeOfPoint(playerid, pos, car_x, car_y, car_z))
		{
			RepairVehicle(cars);


			vehicle_fuel[cars] = 100;
		}
	}


	return 1;
}


CMD:spveh(playerid, const params[])
{
	new tmp[128];

	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /spveh [радиус]");


	SendClientMessage(playerid, CYELLOW, "Машины в данном радиусе заспавнены");

	new
		Float:pos = floatstr(tmp),
		Float:car_x,
		Float:car_y,
		Float:car_z;

	if(pos < 1 || pos > 5000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5000");


	foreach(new cars : Vehicle)
	{
		GetVehiclePos(cars, car_x, car_y, car_z);

		if(IsPlayerInRangeOfPoint(playerid, pos, car_x, car_y, car_z))
		{
			RepairVehicle(cars);
			SetVehicleToRespawn(cars);
		}
	}


	return 1;
}


CMD:pm(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pm [ID] [текст]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pm [ID] [текст]");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	SendClientMessage(target_id, CYELLOW, "%s ответил(а) Вам: %s", PlayerName(playerid), (result));
	format(
		string,
		sizeof string,
		"<-Ответ от %s к %s[%i]: %s",
		PlayerName(playerid),
		PlayerName(target_id),
		target_id,
		(result)
	);
	SendAdminMessage(0xA85400AA, string, 1);
	PlayerPlaySound(target_id, 1052, 0.0, 0.0, 0.0);


	return 1;
}


CMD:house(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house_number;

	if(sscanf(params, "i", house_number))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /house [дом]");


	if(house_number < 0 || house_number >= sizeof house_info)
		return SendClientMessage(playerid, CGRADD, "Неверный номер.");


	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerInterior(playerid, 0);
	SetPlayerPosAC(
		playerid,
		house_info[house_number][hd_entrance][0],
		house_info[house_number][hd_entrance][1],
		house_info[house_number][hd_entrance][2]
	);
	SendClientMessage(playerid, -1, "Вы были телепортированы");


	return 1;
}


CMD:richmans(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRAD1, MSG_NO_ACCESS);


	SendClientMessage(playerid, CYELLOW, "Мажоры:");


	foreach(new i : Player)
	{
		if(player_info[i][pd_cash] >= 1000000 || player_info[i][pd_bank] >= 1000000)
		{
			SendClientMessage(
				playerid,
				-1,
				"- %s[%i]: Банк: %i и Наличка: %i | Донат счёт: %i",
				PlayerName(i),
				i,
				player_info[i][pd_bank],
				player_info[i][pd_cash],
				player_info[i][pd_donate_total]
			);
		}
	}


	return 1;
}


CMD:a(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	sscanf(params, "S()[64]", result);

	new text[144];

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/a)dmin [текст]");


	format(text, sizeof text, "<ADM-CHAT> %s[%i]: %s", PlayerName(playerid), playerid, result);
	SendAdminMessage(CYELLOW, text, 1);


	return 1;
}


CMD:cnn(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
	{
		return SendClientMessage(
			playerid,
			0x00D900C8,
			"- Подсказка:{FFFFFF} /cnn [cnn textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]"
		);
	}


	format(string, sizeof string, "~b~%s: ~w~%s", PlayerName(playerid), result);


	foreach(new i : Player)
		GameTextForPlayer(i, string, 5000, 6);


	return 1;
}


CMD:cnnn(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		style_id,
		result[64];

	if(sscanf(params, "iS()[64]", style_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cnnn <type> ");


	if(style_id == 2)
		return SendClientMessage(playerid, CGRADD, "Вы неможете выбрать 2");


	if(isnull(result))
	{
		return SendClientMessage(
			playerid,
			0x00D900C8,
			"- Подсказка:{FFFFFF} /cnnn <type> [cnnc textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]"
		);
	}


	format(string, sizeof string, "~w~%s", result);


	foreach(new i : Player)
		GameTextForPlayer(i, string, 5000, style_id);


	return 1;
}


CMD:settime(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new hour;

	if(sscanf(params, "i", hour))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /settime [час] (0-23)");


	SetWorldTime(hour);
	SendClientMessage(playerid, -1, "Время установлено на %i часов.", hour);


	return 1;
}


CMD:uval(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /uval [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_faction] == F_NONE)
		return SendClientMessage(playerid, CGRADD, "Игрок нигде не состоит.");


	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(target_id, pos_x, pos_y, pos_z);
	SetPlayerPosAC(target_id, pos_x, pos_y, pos_z + 5);
	SendClientMessage(target_id, CBLUEE, "Вы уволены из организации администратором %s", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы выгнали %s из организации", PlayerName(target_id));


	player_info[target_id][pd_faction] = F_NONE;
	player_info[target_id][pd_leader] = 0;


	UpdateFactionMember(target_id);


	player_info[target_id][pd_rank] = 0;


	SetPlayerInterior(target_id, 0);
	SetPlayerArmourAC(target_id, 0);


	on_duty[target_id] = false;
	player_info[target_id][pd_rank_points] = 0;
	player_info[target_id][pd_reprimands] = 0;


	ResetPlayerWeaponsAC(target_id);
	RespawnPlayer(target_id);


	return 1;
}


CMD:makeadmins(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		target_id,
		level;

	if(sscanf(params, "uI(0)", target_id, level))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /makeadmins [ID] [Уровень]");


	if(level > 7 || level < 0)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 7");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	player_info[target_id][pd_admin_level] = level;


	UpdateAdminMember(target_id);
	SendClientMessage(
		target_id,
		CBLUEE,
		"Администратор %s повысил вас до %i уровня администрирования",
		PlayerName(playerid),
		level
	);
	SendClientMessage(playerid, CBLUEE, "Вы повысили %s до %i уровня администрирования.", PlayerName(target_id), level);
	SendClientMessage(target_id, -1, "Личный админ-пароль вы установите сами при первом входе: /alogin");

	new target_account = Account_Open(PlayerName(target_id));

	if(target_account != ACC_INVALID)
	{
		Account_SetString(target_account, "admin_hash", "");
		Account_Close(target_account);
	}


	SendClientMessage(target_id, CGREEN, "Чтобы сохранить пароль, нажмите клавишу F8");
	SendClientMessage(target_id, -1, "Чтобы посмотреть команды, введите /apanel");
	callcmd::alogin(target_id, "");


	admin_access[target_id] = false;


	SetPlayerACEnabled(target_id, true);
	format(
		string,
		sizeof string,
		"Администратор %s повысил %s до %i уровня администрирования",
		PlayerName(playerid),
		PlayerName(target_id),
		level
	);
	WriteLog("MKAmin", string);


	return 1;
}


CMD:makeleader(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		target_id,
		level;

	if(sscanf(params, "uI(0)", target_id, level))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /makeleader [ID] [Number(1 - 22)]");


	if(level == 16)
		return SendClientMessage(playerid, CGRADD, "Данная фракция еще не создана.");


	if(level == 20)
		return SendClientMessage(playerid, CGRADD, "Данная фракция еще не создана.");


	if(level > 22 || level < 1)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 22");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_leader] != 0)
		return SendClientMessage(playerid, CGRADD, "Игрок является лидером, увольте его через /uval");


	if(player_info[target_id][pd_faction] == level)
		return SendClientMessage(playerid, CGRADD, "Для начала увольте игрока из данной организации.");


	if(player_info[target_id][pd_warns] >= 1)
		return SendClientMessage(playerid, CGRADD, "Действие невозможно, у игрока Warn");


	if(player_info[target_id][pd_business] != NO_BUSINESS)
	{
		if(level != 4)
			return SendClientMessage(playerid, CGRADD, "Данный игрок бизнесмен");
	}


	if(player_info[target_id][pd_workshop] != 255)
		return SendClientMessage(playerid, CGRADD, "У игрока мастерская");


	if(player_info[target_id][pd_level] < 1)
		return SendClientMessage(playerid, CGRADD, "У данного игрока маленький уровень для лидерки");


	player_info[target_id][pd_faction] = level;
	player_info[target_id][pd_leader] = level;


	UpdateFactionMember(target_id);


	on_duty[target_id] = false;
	player_info[target_id][pd_job] = JOB_NONE;


	SendClientMessage(
		target_id,
		CBLUEE,
		"Администратор: %s назначил вас контролировать данную организацию",
		PlayerName(playerid)
	);
	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы назначили %s контролировать фракцию номер %i.",
		PlayerName(target_id),
		level
	);
	SendClientMessage(target_id, -1, "Выберите вид своего игрока:");
	SendClientMessage(target_id, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(target_id, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");


	switch(level)
	{
		case 1, 10, 21:
		{
			player_info[target_id][pd_rank] = 15;
			invite_skin[target_id] = 280;
		}

		case 2:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 286;
		}

		case 3, 19:
		{
			player_info[target_id][pd_rank] = 16;
			invite_skin[target_id] = 287;
		}

		case 4:
		{
			player_info[target_id][pd_rank] = 9;
			invite_skin[target_id] = 100;
		}

		case 5:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 223;
		}

		case 6:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 120;
		}

		case 7:
		{
			player_info[target_id][pd_rank] = 7;
			invite_skin[target_id] = 57;
		}

		case 8:
		{
			player_info[target_id][pd_rank] = 5;
			invite_skin[target_id] = 171;
		}

		case 9:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 261;
		}

		case 11:
		{
			player_info[target_id][pd_rank] = 8;
			invite_skin[target_id] = 59;
		}

		case 12:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 102;
		}

		case 13:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 108;
		}

		case 14:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 111;
		}

		case 15:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 106;
		}

		case 17:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 115;
		}

		case 18:
		{
			player_info[target_id][pd_rank] = 10;
			invite_skin[target_id] = 174;
		}

		case F_MEDICS:
		{
			player_info[target_id][pd_rank] = 9;
			invite_skin[target_id] = 70;
		}
	}


	new world = random(123);

	SetPlayerInterior(target_id, 5);
	SetPlayerVirtualWorld(target_id, world);
	ShowMenuForPlayer(skin_select_menu[0], target_id);
	SetPlayerPosAC(target_id, 222.3489, -8.5845, 1002.2109);
	SetPlayerFacingAngle(target_id, 266.7302);
	SetPlayerCameraPos(target_id, 222.3489 + 3, -8.5845, 1002.2109);
	SetPlayerCameraLookAt(target_id, 222.3489, -8.5845, 1002.2109);
	TogglePlayerControllable(target_id, false);


	skin_select_faction[target_id] = player_info[target_id][pd_faction];
	skin_select_index[target_id] = 2;
	invite_spawn[target_id] = true;
	player_info[target_id][pd_uniform_skin] = invite_skin[target_id];


	SetPlayerArmourAC(target_id, 0);
	SetPlayerHealthAC(target_id, 100.0);
	SetPlayerSkin(target_id, invite_skin[target_id]);
	ResetPlayerWeaponsAC(target_id);


	return 1;
}


CMD:tp(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Функция недоступна в машине");


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[playerid] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения...");
	}


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	Dialog_Open(
		playerid,
		Dialog:TeleportA,
		DIALOG_STYLE_LIST,
		"{30C3F0}Выберите место:",
		"- Базы организаций\n- Вокзал [SF]\n- Мэрия\n- Больница [LS]\n- Работа шахтёра\n- Работа грузчика\n- Гетто\n- Автошкола\n- Лес\n- База новичков\n- Бизнес центр\n- Банк\n- КПП Армии [LV]\n- Казино\n- Магазин оружия [LS]\n- Авианосец: Армия [SF]\n- Склад: Армия [LV]\n- Автопарк\n- Регистрация: Гонки\n- Шоссе\n- Небоскрёб - 2\n- Регистрация: Пэинтбол\n- Авторынок [SF]\n- Военкомат",
		BUTTON_NEXT,
		BUTTON_HIDE
	);


	return 1;
}


CMD:mark(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	GetPlayerPos(
		playerid,
		teleport_destination[playerid][0],
		teleport_destination[playerid][1],
		teleport_destination[playerid][2]
	);
	SendClientMessage(playerid, -1, "Точка телепортирования установлена, используйте /gotomark");


	return 1;
}


CMD:gotomark(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(
			GetPlayerVehicleID(playerid),
			teleport_destination[playerid][0],
			teleport_destination[playerid][1],
			teleport_destination[playerid][2]
		);
	}
	else
	{
		SetPlayerPosAC(
			playerid,
			teleport_destination[playerid][0],
			teleport_destination[playerid][1],
			teleport_destination[playerid][2]
		);
	}


	SendClientMessage(playerid, -1, "Вы были телепортированы");
	SetPlayerInterior(playerid, 0);


	return 1;
}


alias:goto("g")
CMD:goto(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[playerid] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения...");
	}


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /g(oto) [ID]");


	new
		Float:target_x,
		Float:target_y,
		Float:target_z;

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	teleport_grace_time[playerid] = 7;


	if(GetPlayerState(target_id) != PLAYER_STATE_ONFOOT)
	{
		if(GetPlayerState(target_id) != PLAYER_STATE_DRIVER)
		{
			if(GetPlayerState(target_id) != PLAYER_STATE_PASSENGER)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
		}
	}


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, "Админ в режиме наблюдения");
	}


	GetPlayerPos(target_id, target_x, target_y, target_z);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SetVehiclePos(GetPlayerVehicleID(playerid), target_x, target_y + 4, target_z);
	else
	{
		SetPlayerPosAC(playerid, target_x, target_y + 1, target_z);
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(target_id));
		SetPlayerInterior(playerid, GetPlayerInterior(target_id));
	}


	SendClientMessage(playerid, -1, "Вы были телепортированы");


	return 1;
}


alias:gethere("gt")
CMD:gethere(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gethere [ID]");


	new
		Float:target_x,
		Float:target_y,
		Float:target_z,
		interior = GetPlayerInterior(playerid),
		world = GetPlayerVirtualWorld(playerid);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(GetPlayerState(target_id) != PLAYER_STATE_ONFOOT)
	{
		if(GetPlayerState(target_id) != PLAYER_STATE_DRIVER)
		{
			if(GetPlayerState(target_id) != PLAYER_STATE_PASSENGER)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
		}
	}


	if(afk_data[target_id][ad_seconds] > 1)
		return SendClientMessage(playerid, CGRADD, "Данный игрок AFK");


	if(skin_select_faction[target_id] != 0)
		return SendClientMessage(playerid, CGRADD, "Игрок находится в магазине одежды");


	GetPlayerPos(playerid, target_x, target_y, target_z);


	teleport_grace_time[target_id] = 7;


	if(interior > 0)
	{
		SetPlayerInterior(target_id, interior);
		SetPlayerVirtualWorld(target_id, world);
	}


	if(interior == 0)
	{
		SetPlayerInterior(target_id, 0);
		SetPlayerInterior(target_id, interior);
		SetPlayerVirtualWorld(target_id, world);
	}


	if(target_z > 930.0)
	{
		if(interior == 0)
			SetPlayerInterior(target_id, interior);
	}


	if(GetPlayerState(target_id) == PLAYER_STATE_DRIVER)
	{
		SetPlayerInterior(target_id, interior);
		LinkVehicleToInterior(GetPlayerVehicleID(target_id), interior);
		SetPlayerVirtualWorld(target_id, world);
		SetVehiclePos(GetPlayerVehicleID(target_id), target_x, target_y + 4, target_z);
	}
	else
	{
		SetPlayerPosAC(target_id, target_x, target_y + 2, target_z);
		SetPlayerInterior(target_id, interior);
		SetPlayerVirtualWorld(target_id, world);
	}


	SendClientMessage(target_id, -1, "Вы были телепортированы администратором сервера");


	return 1;
}


CMD:givegun(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		gun,
		ammo;

	if(sscanf(params, "uiI(0)", target_id, gun, ammo))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /givegun [ID] [ID оружия] [Патроны]");


	switch(gun)
	{
		case 16, 18, 26, 27, 28, 32, 17, 35, 36, 37, 33, 34, 38, 39, 40, 4, 44, 45:
		{
			SendClientMessage(playerid, CORANGE, "Данное оружие запрещено.");

			return 1;
		}
	}


	if(ammo < 1 || ammo > 9999)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 9999");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	GivePlayerWeaponAC(target_id, gun, ammo);
	SendClientMessage(playerid, CGRADD, "Вы выдали %s оружие ID: %i с %i патронами", PlayerName(target_id), gun, ammo);
	SendClientMessage(target_id, CBLUEE, "Вам выдано оружие ID: %i с %i патронами", gun, ammo);


	return 1;
}


CMD:nofuel(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не в машине.");


	vehicle_fuel[GetPlayerVehicleID(playerid)] = 0;


	SendClientMessage(playerid, CBLUEE, "Вы слили бензин из бака машины");


	return 1;
}


CMD:hp(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	if(IsPlayerInAnyVehicle(playerid))
	{
		RepairVehicle(GetPlayerVehicleID(playerid));


		vehicle_fuel[GetPlayerVehicleID(playerid)] = 300;
	}


	SetPlayerHealthAC(playerid, 100.0);
	GivePlayerSatiety(playerid, 100);
	SendClientMessage(playerid, CBLUEE, "Вы восстановили себе уровень HP и Голода");


	return 1;
}


CMD:sethp(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new health;

	if(sscanf(params, "uI(0)", target_id, health))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethp [ID] [уровень hp]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SetPlayerHealthAC(target_id, health);
	SendClientMessage(playerid, CBLUEE, "Вы установили [%s | HP: %i]", PlayerName(target_id), health);
	SetPlayerChatBubble(target_id, string, CPURPLE, 10.0, 10000);


	return 1;
}


CMD:veh(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		car,
		color1,
		color2;

	if(sscanf(params, "iii", car, color1, color2))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /veh [модель авто] [цвет1] [цвет2]");
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Подсказка: [ID 411 - Infernus] [541 - Bullet] [522 - NRG] [451 - Turismo]"
		);

		return 1;
	}


	if(car < 400 || car > 611)
	{
		SendClientMessage(playerid, CGRADD, "Номер машины не может быть меньше 400 и больше чем 611.");

		return 1;
	}


	if(color1 < 0 || color1 > 126)
	{
		SendClientMessage(playerid, CGRADD, "Номер цвета не может быть меньше 0 и больше 126.");

		return 1;
	}


	if(color2 < 0 || color2 > 126)
	{
		SendClientMessage(playerid, CGRADD, "Номер цвета не может быть меньше 0 и больше 126.");

		return 1;
	}


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);

	new vehicle_id;

	vehicle_id = CreateVehicle(car, x, y, z, 0.0, color1, color2, 60000);

	PutPlayerInVehicleAC(playerid, vehicle_id, 0);
	SetVehicleParamsEx(
		GetPlayerVehicleID(playerid),
		1,
		1,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	vehicle_fuel[vehicle_id] = 100;


	UnlockCar(vehicle_id);
	LinkVehicleToInterior(vehicle_id, GetPlayerInterior(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы создали машину: %i, удалить: /delcar", car);


	vehicle_lock_indicator[vehicle_id] = false;


	SetVehicleVirtualWorld(vehicle_id, GetPlayerVirtualWorld(playerid));


	is_server_vehicle[vehicle_id] = false;


	return 1;
}


CMD:weather(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new weather;

	if(sscanf(params, "i", weather))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /weather [id погоды]");


	if(weather < 0 || weather > 20)
	{
		SendClientMessage(playerid, CGRADD, "ID Погоды не может быть меньше 0 и больше 20.");

		return 1;
	}


	SetWeather(weather);
	SendClientMessage(playerid, CBLUEE, "Вы изменили погоду на ID: %i", weather);


	return 1;
}


CMD:giverub(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverub [ID] [рубли]");


	if(amount < 0)
	{
		SendClientMessage(playerid, CGRADD, "Вводите не менее 0.");

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SendClientMessage(
		playerid,
		CWANTED,
		"Донат: Вы перевели %i рублей на счёт игроку %s",
		amount,
		PlayerName(target_id)
	);


	player_info[target_id][pd_donate_balance] += amount;


	SendClientMessage(target_id, 0x00FF00AA, "Уведомление: На ваш аккаунт поступили денежные средства");
	SendClientMessage(target_id, -1, "Чтобы ими воспользоваться, введите: /menu далее выберите Донат");
	PlayerPlaySound(target_id, 6401, 0.0, 0.0, 0.0);


	return 1;
}


CMD:money(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /money [ID] [Сумма]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(amount < 0)
	{
		SendClientMessage(playerid, CGRADD, "Вводите не менее 0.");

		return 1;
	}


	SendClientMessage(playerid, CORANGE, "Вы перевели $%i на счёт игроку %s", amount, PlayerName(target_id));


	player_info[target_id][pd_bank] += amount;

	SendClientMessage(
		target_id,
		CBLUEE,
		"Администратор %s пополнил ваш баланс на $%i. В банке: $%i",
		PlayerName(playerid),
		amount,
		player_info[target_id][pd_bank]
	);


	return 1;
}


CMD:aad(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[100];

	sscanf(params, "S()[100]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /aad [сообщение]");


	SendClientMessageToAll(CORANGE, "Администратор %s: %s", PlayerName(playerid), result);


	return 1;
}


CMD:agiverep(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agiverep [ID] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_faction] == F_NONE)
		return SendClientMessage(playerid, CGRADD, "Игрок не состоит в организации");


	if(player_info[target_id][pd_leader] == 0)
		return SendClientMessage(playerid, CGRADD, "Игрок не является лидером");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agiverep [ID] [Причина]");


	SendClientMessage(playerid, CBLUEE, "Вы сделали выговор %s. Причина: {FFFFFF} %s", PlayerName(target_id), result);


	player_info[target_id][pd_reprimands] += 1;


	SendClientMessage(
		target_id,
		CBLUEE,
		"Админ: %s сделал вам выговор. Причина: {FFFFFF} %s",
		PlayerName(playerid),
		result
	);

	if(player_info[target_id][pd_reprimands] >= 3)
	{
		SendClientMessage(target_id, -1, "Вы уволены из организации администратором %s.", PlayerName(playerid));
		SendClientMessage(playerid, -1, "%s был(а) выгнан(а) из организации", PlayerName(target_id));


		player_info[target_id][pd_faction] = F_NONE;
		on_duty[target_id] = false;
		player_info[target_id][pd_rank] = 0;
		player_info[target_id][pd_leader] = 0;


		UpdateFactionMember(target_id);


		player_info[target_id][pd_job] = JOB_NONE;


		SetPlayerArmourAC(target_id, 0);


		player_info[target_id][pd_rank_points] = 0;


		ResetPlayerWeaponsAC(target_id);
		RemovePlayerFromVehicleAC(target_id);


		player_info[target_id][pd_reprimands] = 0;


		RespawnPlayer(target_id);
	}


	return 1;
}


CMD:gmx(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	SendClientMessageToAll(CUSAGE, "Сервер перезагружается...");
	GameTextForAll("~r~RESTART", 5000, 3);
	ShutdownGameMode();


	return 1;
}


CMD:saveall(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	SaveAll();
	SendClientMessage(playerid, CGREEN, "Все серверные файлы были успешно сохранены. Созданы новые резервы файлов");


	return 1;
}


CMD:serverstat(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		sold_houses = 0,
		sold_businesses = 0,
		sold_fuel_stations = 0,
		list_text[160],
		house_class_count[5];

	for(new h = 0; h < sizeof house_info; h++)
	{
		if(house_info[h][hd_owned] == 1)
			sold_houses++;


		switch(house_info[h][hd_class])
		{
			case 0:
			{
				if(house_info[h][hd_owned] == 1)
					house_class_count[0]++;
			}

			case 1:
			{
				if(house_info[h][hd_owned] == 1)
					house_class_count[1]++;
			}

			case 2:
			{
				if(house_info[h][hd_owned] == 1)
					house_class_count[2]++;
			}

			case 3:
			{
				if(house_info[h][hd_owned] == 1)
					house_class_count[3]++;
			}

			default:
			{
				if(house_info[h][hd_owned] == 1)
					house_class_count[4]++;
			}
		}
	}


	for(new i = 0; i < sizeof business_info; i++)
	{
		if(business_info[i][bd_owned] == 1)
			sold_businesses++;
	}


	for(new b = 0; b < sizeof fuel_station_info; b++)
	{
		if(fuel_station_info[b][fsd_owned] == 1)
			sold_fuel_stations++;
	}


	format(
		list_text,
		sizeof list_text,
		"Продано домов: %i из 667\nN: [%i]\tD: [%i]\tC: [%i]\tB: [%i]\tA: [%i]\nПродано бизнесов: %i из 36\nПродано заправок: %i из 16",
		sold_houses,
		house_class_count[0],
		house_class_count[1],
		house_class_count[2],
		house_class_count[3],
		house_class_count[4],
		sold_businesses,
		sold_fuel_stations
	);
	Dialog_Message(playerid, "{30C3F0}Статистика сервера", list_text, BUTTON_HIDE);


	return 1;
}


CMD:alock(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new near_vehicle = GetNearestVehicle(playerid);

	if(near_vehicle < 1)
		return SendClientMessage(playerid, CGRADD, "Рядом нет машины.");


	new
		Float:car_x,
		Float:car_y,
		Float:car_z;

	GetVehiclePos(near_vehicle, car_x, car_y, car_z);

	if(IsPlayerInRangeOfPoint(playerid, 4.0, car_x, car_y, car_z))
	{
		SendClientMessage(playerid, CBLUEE, "Вы открыли машину рядом с вами");
		UnlockCar(near_vehicle);


		is_vehicle_locked[near_vehicle] = false;
		vehicle_lock_indicator[near_vehicle] = false;
	}


	return 1;
}


CMD:biz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house_number;

	if(sscanf(params, "i", house_number))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /biz [bizid]");


	if(house_number < 0 || house_number > 36)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 36");


	SetPlayerInterior(playerid, 0);
	SetPlayerPosAC(
		playerid,
		business_info[house_number][bd_entrance_x],
		business_info[house_number][bd_entrance_y],
		business_info[house_number][bd_entrance_z]
	);
	SetPlayerVirtualWorld(playerid, 0);


	return 1;
}


CMD:avtom(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house_number;

	if(sscanf(params, "i", house_number))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /avtom [Номер]");


	if(house_number < 0 || house_number > 2)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 2");


	SetPlayerInterior(playerid, 0);
	SetPlayerPosAC(
		playerid,
		workshop_info[house_number][wd_entrance_x],
		workshop_info[house_number][wd_entrance_y],
		workshop_info[house_number][wd_entrance_z]
	);
	SetPlayerVirtualWorld(playerid, 0);


	return 1;
}


CMD:sbiz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new house_number;

	if(sscanf(params, "i", house_number))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sbiz [biznumber]");


	if(house_number < 0 || house_number > 16)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 16");


	SetPlayerPosAC(
		playerid,
		fuel_station_info[house_number][fsd_entrance_x],
		fuel_station_info[house_number][fsd_entrance_y],
		fuel_station_info[house_number][fsd_entrance_z]
	);
	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);


	return 1;
}


CMD:test(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return 1;


	SetPlayerInterior(playerid, 10);
	SetPlayerPosAC(playerid, 2016.2699, 1017.7790, 996.8750);


	return 1;
}


CMD:richcas(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return 1;


	business_info[4][bd_exit_x] = 2015.9565;
	business_info[4][bd_exit_y] = 1017.2611;
	business_info[4][bd_exit_z] = 996.8750;
	business_info[4][bd_angle] = 90.2591;


	return 1;
}


alias:amembers("am")
CMD:amembers(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 5)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new
		faction_name[50],
		faction_id;

	if(sscanf(params, "i", faction_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /(am)embers [ID фракции]");


	if(faction_id < 1 || faction_id > 22)
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /(am)embers [ID фракции 1..22]");


	switch(faction_id)
	{
		case 1:
			faction_name = "Полиция LS";

		case 2:
			faction_name = "ФБР";

		case 3:
			faction_name = "ВМФ";

		case 4:
			faction_name = "Байкеры";

		case 5:
			faction_name = "La Cosa Nostra";

		case 6:
			faction_name = "Yakuza";

		case 7:
			faction_name = "Мэрия";

		case 8:
			faction_name = "Казино";

		case 9:
			faction_name = "SA News";

		case 10:
			faction_name = "SFPD";

		case 11:
			faction_name = "Автошкола";

		case 12:
			faction_name = "The Ballas Gang";

		case 13:
			faction_name = "The Vagos Gang";

		case 14:
			faction_name = "Русская мафия";

		case 15:
			faction_name = "The Grove Street";

		case 17:
			faction_name = "The Aztecas Gang";

		case 18:
			faction_name = "The Rifa Gang";

		case 19:
			faction_name = "Армия ЛВ";

		case 21:
			faction_name = "LVPD";

		case F_MEDICS:
			faction_name = "МЧС";
	}


	SendClientMessage(playerid, CBLUEE, "Члены организации: %s", faction_name);


	foreach(new i : FactionMember[faction_id])
	{
		SendClientMessage(
			playerid,
			CYELLOW2,
			"%s, ранг: %i, lvl: %i",
			PlayerName(i),
			player_info[i][pd_rank],
			player_info[i][pd_level]
		);
	}


	return 1;
}
