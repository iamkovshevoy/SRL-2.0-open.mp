/*
	SRL - admin/commands
	Команды администраторов
*/
#if defined _srl_admin_commands_included
	#endinput
#endif
#define _srl_admin_commands_included

// ----- данные модуля -----
//-------------------------------------------------------------------------
new Float:g_TeleportDestination[MAX_PLAYERS][3];

alias:sp("spawn")
alias:clearchat("cc")
alias:goto("g")
alias:gethere("gt")
alias:amembers("am")

CMD:sp(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3)return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	//if(IsPlayerInAnyVehicle(playerid)) return  SendMe(playerid, CGRADD, "Нельзя использовать в машине.");
	RespawnPlayer(playerid);
	return true;
}

CMD:delcar(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_VEHICLE);
	if(g_IsServerVehicle[GetPlayerVehicleID(playerid)] == true) return SendClientMessage(playerid, CGRADD, "Нельзя удалить серверное авто");
	RemoveVehicle(GetPlayerVehicleID(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы удалили автомобиль, ID: %i",GetPlayerVehicleID(playerid));
	return true;
}

CMD:clearchat(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new lineCount;
	while(lineCount++ < 50)
	{
		SendClientMessageToAll(-1, "");
	}
	return true;
}

CMD:setname(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3)return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setname [ID], чтобы подтвердить заявку");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(Account_Exists(g_RequestedNickname[targetId])) return SendClientMessage(playerid,CGRADD,"Ник уже занят!");
	if(strlen(g_RequestedNickname[targetId]) < 3) return SendClientMessage(playerid,CGRADD,"Игрок не подавал заявки на смену ника");
	format(g_NewNickname,sizeof(g_NewNickname),"%s",g_RequestedNickname[targetId]);
	ChangePlayerName(targetId);
	return true;
}

CMD:forceskin(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /forceskin [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SendClientMessage(targetId, CBLUEE, "Вы были допущены к изменению скина администратором сервера");
	SendClientMessage(playerid, CBLUEE, "Вы допустили %s к изменению скина", PLAYER_NAME(targetId));
	if(IsPlayerInWorkdayFaction(targetId)) return Dialog_Show(targetId, Dialog:SkinActions);
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_NONE) return callcmd::buyodezhda(playerid, "");
	SendClientMessage(targetId, -1, "Выберите вид своего игрока:");
	SendClientMessage(targetId, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(targetId, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
	SetPlayerInterior(targetId,5);
	ShowMenuForPlayer(g_SkinSelectMenu[0],targetId);
	g_PreviousSkin[targetId] = GetPlayerSkin(targetId);
	g_InviteSkin[targetId] = g_PreviousSkin[targetId];
	new skin =2 + random(100);
	SetPlayerVirtualWorld(targetId,skin);
	SetPlayerPosAC(targetId, 222.3489,-8.5845,1002.2109);
	SetPlayerFacingAngle(targetId, 266.7302);
	SetPlayerCameraPos(targetId,222.3489 + 3, -8.5845,1002.2109);
	SetPlayerCameraLookAt(targetId,222.3489,-8.5845,1002.2109);
	TogglePlayerControllable(targetId, false);
	g_SkinSelectFaction[targetId] = g_PlayerInfo[targetId][E_PLAYER_FACTION];
	g_SkinSelectIndex[targetId] = 2;
	g_PlayerInfo[targetId][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[targetId];
	g_BuyingClothes[targetId] = false;
	return true;
}

CMD:skin(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new level;
	if(sscanf(params, "i", level)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /skin [id скина]");
	if(level > 299 || level < 1) return SendClientMessage(playerid, CGRADD, "Неправильный ID скина.");
	g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = level;
	g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = level;
	SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
	PlayerPlaySound(playerid, 1132, 0.0, 0.0, 0.0);
	return true;
}

CMD:setskin(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	new level;
	if(sscanf(params, "uI(0)", targetId, level)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskin [ID] [ID скина]");
	if(level > 299 || level < 1) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskin [ID] [id скина]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	g_PlayerInfo[targetId][E_PLAYER_SKIN][0] = level;
	SendClientMessage(targetId, CBLUEE,  "Ваш скин был изменен администратором %s ",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы изменили скин %s на номер: %i.", PLAYER_NAME(targetId),level);
	SetPlayerSkin(targetId, g_PlayerInfo[targetId][E_PLAYER_SKIN][0]);
	return true;
}

CMD:setmodel(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	new level;
	if(sscanf(params, "uI(0)", targetId, level)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmodel [ID] [ID скина]");
	if(level > 299 || level < 1) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmodel [ID] [id скина]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	SendClientMessage(targetId, CBLUEE,  "Ваш скин был изменен администратором %s ",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы изменили скин %s на номер: %i.", PLAYER_NAME(targetId),level);
	SetPlayerSkin(targetId, level);
	return true;
}

CMD:setmats(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new statId;
	new amount;
	if(sscanf(params, "ii", statId, amount)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmats [номер] [количество]");
		SendClientMessage(playerid, CYELLOW, "Подсказка: [1 - Армия LV], [2- ВМФ], [4- FBI], [5 - LSPD], [6 - SFPD], [7 - LVPD]");
		SendClientMessage(playerid, CYELLOW, "Подсказка: [8 - Якудза], [9 - LCN], [10 - RM] [13 - Металлолома на складе]");
		SendClientMessage(playerid, CYELLOW, "Подсказка: [14 - Продуктов на складе] [15 - Склад Байкеров]");
		return true;
	}
	switch (statId)
	{
		case 1:
			{
				g_MaterialsStorage[13] = amount;
				format(string, sizeof(string), "[R]: Материалы Армии ЛВ: {FFFFFF}%i", amount);
			}
		case 2:
			{
				g_MaterialsStorage[0] = amount;
				format(string, sizeof(string), "[R]: Материалы ВМФ: {FFFFFF}%i", amount);
			}
		case 4:
			{
				g_MaterialsStorage[4] = amount;
				format(string, sizeof(string), "[R]: Материалы FBI: {FFFFFF}%i", amount);
			}
		case 5:
			{
				g_MaterialsStorage[1] = amount;
				format(string, sizeof(string), "[R]: Материалы LSP: {FFFFFF}%i", amount);
			}
		case 6:
			{
				g_MaterialsStorage[2] = amount;
				format(string, sizeof(string), "[R]: Материалы SFPD: {FFFFFF}%i", amount);
			}
		case 7:
			{
				g_MaterialsStorage[3] = amount;
				format(string, sizeof(string), "[R]: Материалы LVPD: {FFFFFF}%i", amount);
			}
		case 8:
			{
				g_MaterialsStorage[5] = amount;
				format(string, sizeof(string), "[R]: Материалы Якудза: {FFFFFF}%i", amount);
			}
		case 9:
			{
				g_MaterialsStorage[7] = amount;
				format(string, sizeof(string), "[R]: Материалы ЛКН: {FFFFFF}%i", amount);
			}
		case 10:
			{
				g_MaterialsStorage[6] = amount;
				format(string, sizeof(string), "[R]: Материалы РМ: {FFFFFF}%i", amount);
			}
		case 13:
			{
				g_RawMaterials[0] = amount;
				format(string, sizeof(string), "Металлолома на складе: {FFFFFF}%i", amount);
			}
		case 14:
			{
				g_RawMaterials[1] = amount;
				format(string, sizeof(string), "Продуктов на складе: {FFFFFF}%i", amount);
			}
		case 15:
			{
				g_MaterialsStorage[14] = amount;
				format(string, sizeof(string), "Склад Байкеров: {FFFFFF}%i", amount);
			}
		default: format(string, sizeof(string), "[Ошибка]");
	}
	SendClientMessage(playerid, CYELLOW, string);
	return true;
}

CMD:setmoney(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new statId;
	new amount;
	if(sscanf(params, "ii", statId, amount)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setmoney [номер] [количество]");
		SendClientMessage(playerid, CYELLOW, "Подсказка: [1 RM], [2- Якудза], [3- LCN]");
		return true;
	}
	switch (statId)
	{
		case 1:
			{
				g_MafiaBank[2] = amount;
				format(string, sizeof(string), "[R]: RM банк: {FFFFFF}%i", amount);
			}
		case 2:
			{
				g_MafiaBank[1] = amount;
				format(string, sizeof(string), "[R]: Якудза банк: {FFFFFF}%i", amount);
			}
		case 3:
			{
				g_MafiaBank[0] = amount;
				format(string, sizeof(string), "[R]: LCN банк: {FFFFFF}%i", amount);
			}
		default: format(string, sizeof(string), "[Ошибка]");
	}
	SendClientMessage(playerid, CYELLOW, string);
	return true;
}

CMD:setstat(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new statId;
	new amount;
	if(sscanf(params, "uii", targetId, statId, amount)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setstat [ID] [номер] [количество]");
		SendClientMessage(playerid, CGRADD, "1. LVL | 2.  Законка | 3. Маты | 4. Скин | 5. Убийства");
		SendClientMessage(playerid, CGRADD, "6. Тел. номер | 7. Exp | 8. Дом | 9.  Бизнес");
		SendClientMessage(playerid, CGRADD, "10. VIP | 11. Работа | 12. Аптечки | 13. Банк");
		SendClientMessage(playerid, CGRADD, "14. Баланс моб | 15. Деньги | 16. Варны | 17. Наркотики");
		SendClientMessage(playerid, CGRADD, "18. Фракция | 19. Донат счёт | 20. Розыск");
		SendClientMessage(playerid, CGRADD, "21. Стиль: BOX | 22. Конг Фу | 23. КикБокс");
		SendClientMessage(playerid, CGRADD, "24. RP рейтин | 25. Ранг | 26. Машина | 27. Первый цвет авто | 29. Наркозависимость");
		SendClientMessage(playerid, CGRADD, "31. Фрак. скин | 32. Женат | 33. Состояние авто | 34. Мастерская");
		SendClientMessage(playerid, CGRADD, "35. Вторая машина | 36. Номер акк | 37. Скилл дальноблойщика | 38. Скин на 2-ой полке");
		SendClientMessage(playerid, CGRADD, "41. Скилл такси | 42. Exp таксиста | 43. Голод");
		return true;
	}
	if(!IsPlayerConnected(targetId)) return true;
	switch (statId)
	{
		case 1:
			{
				g_PlayerInfo[targetId][E_PLAYER_LEVEL] = amount;
				format(string, sizeof(string), "[R]: LVL %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
				SetPlayerScore(targetId, g_PlayerInfo[targetId][E_PLAYER_LEVEL]);
			}
		case 2:
			{
				g_PlayerInfo[targetId][E_PLAYER_LAWFULNESS] = amount;
				format(string, sizeof(string), "[R]: Законопослушность %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 3:
			{
				g_PlayerInfo[targetId][E_PLAYER_MATERIALS] = amount;
				format(string, sizeof(string), "[R]: Материалы %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 4:
			{
				g_PlayerInfo[targetId][E_PLAYER_SKIN][0] = amount;
				format(string, sizeof(string), "[R]: Skin %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 5:
			{
				g_PlayerInfo[targetId][E_PLAYER_KILLS] = amount;
				format(string, sizeof(string), "[R]: Убийства %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 6:
			{
				g_PlayerInfo[targetId][E_PLAYER_PHONE_NUMBER] = amount;
				format(string, sizeof(string), "[R]: Номер телефона %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 7:
			{
				g_PlayerInfo[targetId][E_PLAYER_EXP] = amount;
				format(string, sizeof(string), "[R]: EXP %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 8:
			{
				g_PlayerInfo[targetId][E_PLAYER_HOUSE] = amount;
				format(string, sizeof(string), "[R]: Номер дома %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 9:
			{
				g_PlayerInfo[targetId][E_PLAYER_BUSINESS] = amount;
				format(string, sizeof(string), "[R]: Бизнес %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 10:
			{
				g_PlayerInfo[targetId][E_PLAYER_VIP] = amount;
				format(string, sizeof(string), "[R]: VIP статус %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 11:
			{
				g_PlayerInfo[targetId][E_PLAYER_JOB] = amount;
				format(string, sizeof(string), "[R]: Работа %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 13:
			{
				g_PlayerInfo[targetId][E_PLAYER_BANK] = amount;
				format(string, sizeof(string), "[R]: Банк %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 15:
			{
				g_PlayerInfo[targetId][E_PLAYER_CASH] = amount;
				format(string, sizeof(string), "[R]: Наличка %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 14:
			{
				g_PlayerInfo[targetId][E_PLAYER_PHONE_BALANCE] = amount;
				format(string, sizeof(string), "[R]: Баланс мобильного %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 16:
			{
				g_PlayerInfo[targetId][E_PLAYER_WARNS] = amount;
				format(string, sizeof(string), "[R]: Warns %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 17:
			{
				g_PlayerInfo[targetId][E_PLAYER_DRUGS] = amount;
				format(string, sizeof(string), "[R]: Наркотики %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 18:
			{
				g_PlayerInfo[targetId][E_PLAYER_FACTION] = amount;
				UpdateFactionMember(targetId);
				g_PlayerInfo[targetId][E_PLAYER_RANK] = 1;
				format(string, sizeof(string), "[R]: Фракция %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 19:
			{
				g_PlayerInfo[targetId][E_PLAYER_DONATE_TOTAL] = amount;
				format(string, sizeof(string), "[R]: Донат счётчик %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 20:
			{
				g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] = amount;
				SetPlayerWantedLevel(targetId, amount);
				format(string, sizeof(string), "[R]: Уровень розыска %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 21:
			{
				g_PlayerInfo[targetId][E_PLAYER_FIGHT_SKILL][0] = amount;
				format(string, sizeof(string), "[R]: Скилл BOX %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 22:
			{
				g_PlayerInfo[targetId][E_PLAYER_FIGHT_SKILL][1] = amount;
				format(string, sizeof(string), "[R]: Скилл Конг Фу %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 23:
			{
				g_PlayerInfo[targetId][E_PLAYER_FIGHT_SKILL][2] = amount;
				format(string, sizeof(string), "[R]: Скилл Кик Бокс %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 25:
			{
				g_PlayerInfo[targetId][E_PLAYER_RANK] = amount;
				format(string, sizeof(string), "[R]: Ранг %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 26:
			{
				ResetPlayerCarTuning(targetId);
				g_PlayerInfo[targetId][E_PLAYER_CAR][0] = amount;
				format(string, sizeof(string), "[R]: Машина %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 27:
			{
				g_PlayerInfo[targetId][E_PLAYER_CAR_TUNING][13] = amount;
				format(string, sizeof(string), "[R]: Первый цвет машины %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 29:
			{
				g_PlayerInfo[targetId][E_PLAYER_DRUG_ADDICTION] = amount;
				format(string, sizeof(string), "[R]: Наркозависимость %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 31:
			{
				g_PlayerInfo[targetId][E_PLAYER_UNIFORM_SKIN] = amount;
				format(string, sizeof(string), "[R]: JobSkin %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 32:
			{
				g_PlayerInfo[targetId][E_PLAYER_MARRIED] = amount;
				format(string, sizeof(string), "[R]: Женат / Замужем %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 33:
			{
				g_PlayerInfo[targetId][E_PLAYER_CAR_CONDITION] = amount;
				format(string, sizeof(string), "[R]: Проценты ТС %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 34:
			{
				g_PlayerInfo[targetId][E_PLAYER_WORKSHOP] = amount;
				format(string, sizeof(string), "[R]: Автомасерская %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 36:
			{
				g_PlayerInfo[targetId][E_PLAYER_REGISTER_NUMBER] = amount;
				format(string, sizeof(string), "[R]: Номер аккаунта %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 38:
			{
				g_PlayerInfo[targetId][E_PLAYER_SKIN][1] = amount;
				format(string, sizeof(string), "[R]: Скин со второй полке %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 37:
			{
				g_PlayerInfo[targetId][E_PLAYER_TRUCKER_LEVEL] = amount;
				g_PlayerInfo[targetId][E_PLAYER_TRUCKER_EXP] = 100;
				format(string, sizeof(string), "[R]: Скилл дальбойщика %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 41:
			{
				g_PlayerInfo[targetId][E_PLAYER_TAXI_LEVEL] = amount;
				format(string, sizeof(string), "[R]: Скилл таксиста %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 42:
			{
				g_PlayerInfo[targetId][E_PLAYER_TAXI_EXP] = amount;
				format(string, sizeof(string), "[R]: Exp такси %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 43:
			{
				g_PlayerInfo[targetId][E_PLAYER_HUNGER] = amount;
				format(string, sizeof(string), "[R]: Голод %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		default: format(string, sizeof(string), "Ошибка: %i", amount);
	}
	SendClientMessage(playerid, CYELLOW, string);
	return true;

}

CMD:setskill(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new statId;
	new amount;
	if(sscanf(params, "uii", targetId, statId, amount)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setskill [ID] [номер] [количество]");
		SendClientMessage(playerid, -1, "1. Desert 2. M4 3. AK47 4. Shot 5. MP5");
		return true;
	}
	if(!IsPlayerConnected(targetId)) return true;
	switch (statId)
	{
		case 1:
			{
				g_PlayerInfo[targetId][E_PLAYER_GUN_SKILL][1] = amount;
				format(string, sizeof(string), "[R]: Skill Deagle %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 2:
			{
				g_PlayerInfo[targetId][E_PLAYER_GUN_SKILL][4] = amount;
				format(string, sizeof(string), "[R]: Skill M4 %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 3:
			{
				g_PlayerInfo[targetId][E_PLAYER_GUN_SKILL][3] = amount;
				format(string, sizeof(string), "[R]: Skill AK47 %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 4:
			{
				g_PlayerInfo[targetId][E_PLAYER_GUN_SKILL][5] = amount;
				format(string, sizeof(string), "[R]: Skill ShotGun %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		case 5:
			{
				g_PlayerInfo[targetId][E_PLAYER_GUN_SKILL][2] = amount;
				format(string, sizeof(string), "[R]: Skill MP5 %s: {FFFFFF}%i", PLAYER_NAME(targetId),amount);
			}
		default: format(string, sizeof(string), "Ошибка: %i", amount);
	}
	SetPlayerSkills(targetId);
	SendClientMessage(playerid, CYELLOW, string);
	return true;
}

CMD:noooc(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 4) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if (g_OocDisabled == false)
	{
		g_OocDisabled = true;
		SendClientMessageToAll(CBLUEE, "Уведомление: Общий чат выключен администратором сервера");
	}
	else if(g_OocDisabled == true)
	{
		g_OocDisabled = false;
		SendClientMessageToAll(CBLUEE, "Уведомление: Общий чат включен администратором сервера");
	}
	return true;
}

CMD:fstyle(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new fightStyle;
	if(sscanf(params, "i", fightStyle)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /fstyle [style 1-4]");
	if(fightStyle < 1 || fightStyle > 4) return  SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /fstyle [style 1-4]");
	switch(fightStyle)
	{
		case 1: SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
		case 2: SetPlayerFightingStyle (playerid, FIGHT_STYLE_BOXING);
		case 3: SetPlayerFightingStyle (playerid, FIGHT_STYLE_KUNGFU);
		case 4: SetPlayerFightingStyle (playerid, FIGHT_STYLE_KNEEHEAD);
	}
	SendClientMessage(playerid,-1, "Выбранный стиль борьбы: %i установлен",fightStyle);
	return true;
}

CMD:hi(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] <= 0) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");
	if(sscanf(params, "u", targetId)) return   	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /hi [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (!IsPlayerNearPlayer(2.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	new Float:angle;
	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(targetId, angle + 180);
	format(string, sizeof(string), "%s пожал(а) руку %s'у",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	ApplyAnimation(playerid,"GANGS","hndshkfa",4.0,false,false,false,false,0,SYNC_ALL);
	ApplyAnimation(targetId,"GANGS","hndshkfa",4.0,false,false,false,false,0,SYNC_ALL);
	return true;
}

CMD:ram(playerid, const params[]) // audit pawn.cmd
{
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 6.0, g_BusinessInfo[i][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Z]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
			SetPlayerInterior(playerid,g_BusinessInfo[i][E_BUSINESS_INTERIOR]);
			SetPlayerPosAC(playerid,g_BusinessInfo[i][E_BUSINESS_EXIT_X],g_BusinessInfo[i][E_BUSINESS_EXIT_Y],g_BusinessInfo[i][E_BUSINESS_EXIT_Z]);
			SetPlayerVirtualWorld(playerid,g_BusinessInfo[i][E_BUSINESS_WORLD]);
			return true;
		}

	}
	if(IsPlayerInPoliceOrFbi(playerid)|| IsPlayerInArmy(playerid) || g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 3)
	{
		for(new i = 0; i < sizeof(g_HouseInfo); i++)
		{
			if (IsPlayerInRangeOfPoint(playerid, 3.0, g_HouseInfo[i][E_HOUSE_ENTRANCE][0], g_HouseInfo[i][E_HOUSE_ENTRANCE][1], g_HouseInfo[i][E_HOUSE_ENTRANCE][2]))
			{
				SetPlayerVirtualWorld(playerid,i+50);
				SetPlayerInterior(playerid,g_HouseInfo[i][E_HOUSE_INTERIOR]);
				SetPlayerPosAC(playerid,g_HouseInfo[i][E_HOUSE_EXIT][0],g_HouseInfo[i][E_HOUSE_EXIT][1],g_HouseInfo[i][E_HOUSE_EXIT][2]);
			}
		}
	}
	else return SendClientMessage(playerid, CGRADD, "Вы не представитель Армии/ФБР/Полиции.");
	return 1;
}

CMD:fixveh(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid,-1,"Используйте: /fixveh [радиус]");
	SendClientMessage(playerid,CYELLOW,"Машины в данном радиусе заправлены и отремонтированы");
	new Float:pos = floatstr(tmp),Float:carX,Float:carY,Float:carZ;
	foreach(new cars : Vehicle) // audit perf: iterates only created vehicles
	{
		GetVehiclePos(cars,carX,carY,carZ);
		if(IsPlayerInRangeOfPoint(playerid,pos,carX,carY,carZ))
		{
			RepairVehicle(cars);
			g_VehicleFuel[cars] = 100;
		}
	}
	return true;
}

CMD:spveh(playerid, const params[]) // audit pawn.cmd
{
	new tmp[128];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "s[128]", tmp)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /spveh [радиус]");
	SendClientMessage(playerid,CYELLOW,"Машины в данном радиусе заспавнены");
	new Float:pos = floatstr(tmp),Float:carX,Float:carY,Float:carZ;
	if(pos < 1 || pos > 5000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5000");
	foreach(new cars : Vehicle) // audit perf: iterates only created vehicles
	{
		GetVehiclePos(cars,carX,carY,carZ);
		if(IsPlayerInRangeOfPoint(playerid,pos,carX,carY,carZ))
		{
			RepairVehicle(cars);
			SetVehicleToRespawn(cars);
		}
	}
	return true;
}

CMD:pm(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pm [ID] [текст]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /pm [ID] [текст]");
	if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
	SendClientMessage(targetId, CYELLOW,  "%s ответил(а) Вам: %s",PLAYER_NAME(playerid), (result));
	format(string, sizeof(string), "<-Ответ от %s к %s[%i]: %s",PLAYER_NAME(playerid),PLAYER_NAME(targetId), targetId, (result));
	SendAdminMessage(0xA85400AA,string,1);
	PlayerPlaySound(targetId, 1052, 0.0, 0.0, 0.0);
	return true;
}

CMD:house(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new houseNumber;
	if(sscanf(params, "i", houseNumber)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /house [дом]");
	if(houseNumber < 0 || houseNumber >= sizeof(g_HouseInfo)) return SendClientMessage(playerid, CGRADD, "Неверный номер."); // audit bug: the number is typed by the admin
	SetPlayerVirtualWorld(playerid,0);
	SetPlayerInterior(playerid,0);
	SetPlayerPosAC(playerid,g_HouseInfo[houseNumber][E_HOUSE_ENTRANCE][0],g_HouseInfo[houseNumber][E_HOUSE_ENTRANCE][1],g_HouseInfo[houseNumber][E_HOUSE_ENTRANCE][2]);
	SendClientMessage(playerid, -1, "Вы были телепортированы");
	return true;
}

CMD:richmans(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRAD1, MSG_NO_ACCESS);
	SendClientMessage(playerid, CYELLOW, "Мажоры:");
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_CASH] >= 1000000 || g_PlayerInfo[i][E_PLAYER_BANK] >= 1000000)
		{
			SendClientMessage(playerid, -1,  "- %s[%i]: Банк: %i и Наличка: %i | Донат счёт: %i",PLAYER_NAME(i), i,g_PlayerInfo[i][E_PLAYER_BANK],g_PlayerInfo[i][E_PLAYER_CASH],g_PlayerInfo[i][E_PLAYER_DONATE_TOTAL]);
		}
	}
	return true;
}

CMD:a(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	sscanf(params, "S()[64]", result);
	new text[144];
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/a)dmin [текст]");
	format(text, sizeof(text), "<ADM-CHAT> %s[%i]: %s",PLAYER_NAME(playerid), playerid,result);
	SendAdminMessage(CYELLOW, text,1);
	return true;
}

CMD:cnn(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	sscanf(params, "S()[64]", result);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cnn [cnn textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]");
	format(string, sizeof(string), "~b~%s: ~w~%s",PLAYER_NAME(playerid),result);
	foreach (new i : Player)
	{
		GameTextForPlayer(i, string, 5000, 6);
	}
	return true;
}

CMD:cnnn(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new styleId;
	new result[64];
	if(sscanf(params, "iS()[64]", styleId, result)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cnnn <type> ");
	if(styleId == 2) return SendClientMessage(playerid, CGRADD,  "Вы неможете выбрать 2");
	if(!strlen(result)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cnnn <type> [cnnc textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]");
	format(string, sizeof(string), "~w~%s",result);
	foreach (new i : Player)
	{
		GameTextForPlayer(i, string, 5000, styleId);
	}
	return true;
}

CMD:settime(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new hour;
	if(sscanf(params, "i", hour)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /settime [час] (0-23)");
	SetWorldTime(hour);
	SendClientMessage(playerid, -1, "Время установлено на %i часов.", hour);
	return true;
}

CMD:uval(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 4) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /uval [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_NONE) return SendClientMessage(playerid, CGRADD, "Игрок нигде не состоит.");
	new Float:posX, Float:posY, Float:posZ;
	GetPlayerPos(targetId, posX, posY, posZ);
	SetPlayerPosAC(targetId, posX, posY, posZ+5);
	SendClientMessage(targetId, CBLUEE, "Вы уволены из организации администратором %s",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы выгнали %s из организации", PLAYER_NAME(targetId));
	g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
	g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
	UpdateFactionMember(targetId);
	g_PlayerInfo[targetId][E_PLAYER_RANK] = 0;
	SetPlayerInterior(targetId, 0);
	SetPlayerArmourAC(targetId,0);
	g_OnDuty[targetId] = false;
	g_PlayerInfo[targetId][E_PLAYER_RANK_POINTS] = 0;
	g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] = 0;
	ResetPlayerWeaponsAC(targetId);
	RespawnPlayer(targetId);
	return true;
}

CMD:makeadmins(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	new level;
	if(sscanf(params, "uI(0)", targetId, level)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /makeadmins [ID] [Уровень]");
	if(level > 7 || level < 0) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 7");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	g_PlayerInfo[targetId][E_PLAYER_ADMIN_LEVEL] = level;
	UpdateAdminMember(targetId);
	SendClientMessage(targetId, CBLUEE,  "Администратор %s повысил вас до %i уровня администрирования",PLAYER_NAME(playerid), level);
	SendClientMessage(playerid, CBLUEE, "Вы повысили %s до %i уровня администрирования.", PLAYER_NAME(targetId),level);
	SendClientMessage(targetId, -1, "Личный админ-пароль вы установите сами при первом входе: /alogin");
	new targetAccount = Account_Open(PLAYER_NAME(targetId)); // audit security: a new appointment starts with no password set
	if(targetAccount != ACC_INVALID) { Account_SetString(targetAccount, "admin_hash", ""); Account_Close(targetAccount); }
	SendClientMessage(targetId, CGREEN, "Чтобы сохранить пароль, нажмите клавишу F8");
	SendClientMessage(targetId, -1, "Чтобы посмотреть команды, введите /apanel");
	callcmd::alogin(targetId, "");
	g_AdminAccess[targetId] = false;
	SetPlayerACEnabled(targetId, true); // audit anticheat
	format(string, sizeof(string), "Администратор %s повысил %s до %i уровня администрирования",PLAYER_NAME(playerid),PLAYER_NAME(targetId), level);
	WriteLog("MKAmin", string);
	return true;
}

CMD:makeleader(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new targetId;
	new level;
	if(sscanf(params, "uI(0)", targetId, level)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /makeleader [ID] [Number(1 - 22)]");
	if(level == 16) return SendClientMessage(playerid, CGRADD, "Данная фракция еще не создана.");
	if(level == 20) return SendClientMessage(playerid, CGRADD, "Данная фракция еще не создана.");
	if(level > 22 || level < 1) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 22");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_LEADER] != 0) return SendClientMessage(playerid, CGRADD,"Игрок является лидером, увольте его через /uval");
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == level) return SendClientMessage(playerid, CGRADD,"Для начала увольте игрока из данной организации.");
	if(g_PlayerInfo[targetId][E_PLAYER_WARNS] >= 1) return SendClientMessage(playerid, CGRADD,"Действие невозможно, у игрока Warn");
	if(g_PlayerInfo[targetId][E_PLAYER_BUSINESS] != NO_BUSINESS && level!=4)  return   SendClientMessage(playerid, CGRADD,"Данный игрок бизнесмен");
	if(g_PlayerInfo[targetId][E_PLAYER_WORKSHOP] != 255) return   SendClientMessage(playerid, CGRADD,"У игрока мастерская");
	if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 1) return SendClientMessage(playerid, CGRADD,"У данного игрока маленький уровень для лидерки");
	g_PlayerInfo[targetId][E_PLAYER_FACTION] = level;
	g_PlayerInfo[targetId][E_PLAYER_LEADER] = level;
	UpdateFactionMember(targetId);
	g_OnDuty[targetId] = false;
	g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
	SendClientMessage(targetId, CBLUEE, "Администратор: %s назначил вас контролировать данную организацию",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы назначили %s контролировать фракцию номер %i.", PLAYER_NAME(targetId),level);
	SendClientMessage(targetId, -1, "Выберите вид своего игрока:");
	SendClientMessage(targetId, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(targetId, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
	switch(level)
	{
		case 1,10,21: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 15; g_InviteSkin[targetId] = 280; }
		case 2: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 286; } //FBI/A
		case 3,19: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 16;  g_InviteSkin[targetId] = 287; }
		case 4: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 9;  g_InviteSkin[targetId] = 100; } //Baikers
		case 5: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 223; } //La Cosa Nostra
		case 6: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 120; } //Yakuza
		case 7: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 7;  g_InviteSkin[targetId] = 57; }//Мэрия
		case 8: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 5;  g_InviteSkin[targetId] = 171; }//крупте
		case 9: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10;  g_InviteSkin[targetId] = 261; } //News Reporters
		case 11: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 8;  g_InviteSkin[targetId] = 59; } //Driving/Flying School
		case 12: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 102; } //<ballas
		case 13: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 108; }
		case 14: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 111; } //Russian Mafia
		case 15: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 106;}
		case 17: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 115;}
		case 18: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 10; g_InviteSkin[targetId] = 174; }
		case F_MEDICS: {  g_PlayerInfo[targetId][E_PLAYER_RANK] = 9;  g_InviteSkin[targetId] = 70; } //Ambulance
	}
	new world = random(123);
	SetPlayerInterior(targetId,5);
	SetPlayerVirtualWorld(targetId,world);
	ShowMenuForPlayer(g_SkinSelectMenu[0],targetId);
	SetPlayerPosAC(targetId, 222.3489,-8.5845,1002.2109);
	SetPlayerFacingAngle(targetId, 266.7302);
	SetPlayerCameraPos(targetId,222.3489 + 3, -8.5845,1002.2109);
	SetPlayerCameraLookAt(targetId,222.3489,-8.5845,1002.2109);
	TogglePlayerControllable(targetId, false);
	g_SkinSelectFaction[targetId] = g_PlayerInfo[targetId][E_PLAYER_FACTION];
	g_SkinSelectIndex[targetId] = 2;
	g_InviteSpawn[targetId] = true;
	g_PlayerInfo[targetId][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[targetId];
	SetPlayerArmourAC(targetId,0);
	SetPlayerHealthAC(targetId,100.0);
	SetPlayerSkin(targetId, g_InviteSkin[targetId]);
	ResetPlayerWeaponsAC(targetId);
	return true;
}

CMD:tp(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) return SendClientMessage(playerid, CGRADD, "Функция недоступна в машине");
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения...");
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	Dialog_Open(playerid, Dialog:TeleportA, DIALOG_STYLE_LIST, "{30C3F0}Выберите место:", "- Базы организаций\n- Вокзал [SF]\n- Мэрия\n- Больница [LS]\n- Работа шахтёра\n- Работа грузчика\n- Гетто\n- Автошкола\n- Лес\n- База новичков\n- Бизнес центр\n- Банк\n- КПП Армии [LV]\n- Казино\n- Магазин оружия [LS]\n- Авианосец: Армия [SF]\n- Склад: Армия [LV]\n- Автопарк\n- Регистрация: Гонки\n- Шоссе\n- Небоскрёб - 2\n- Регистрация: Пэинтбол\n- Авторынок [SF]\n- Военкомат", BUTTON_NEXT, BUTTON_HIDE);
	return true;
}

CMD:mark(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	GetPlayerPos(playerid, g_TeleportDestination[playerid][0],g_TeleportDestination[playerid][1],g_TeleportDestination[playerid][2]);
	SendClientMessage(playerid, -1,"Точка телепортирования установлена, используйте /gotomark");
	return true;
}

CMD:gotomark(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(playerid), g_TeleportDestination[playerid][0], g_TeleportDestination[playerid][1], g_TeleportDestination[playerid][2]);
	}
	else
	{
		SetPlayerPosAC(playerid, g_TeleportDestination[playerid][0],g_TeleportDestination[playerid][1],g_TeleportDestination[playerid][2]);
	}
	SendClientMessage(playerid, -1,"Вы были телепортированы");
	SetPlayerInterior(playerid,0);
	return true;
}

CMD:goto(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, "Сначала выйдите из режима наблюдения...");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /g(oto) [ID]");
	new Float:targetX,Float:targetY,Float:targetZ;
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	g_TeleportGraceTime[playerid] = 7;
	if(GetPlayerState(targetId) != PLAYER_STATE_ONFOOT && GetPlayerState(targetId) != PLAYER_STATE_DRIVER && GetPlayerState(targetId) != PLAYER_STATE_PASSENGER) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, "Админ в режиме наблюдения");
	GetPlayerPos(targetId, targetX, targetY, targetZ);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(playerid), targetX, targetY+4, targetZ);
	}
	else
	{
		SetPlayerPosAC(playerid,targetX,targetY+1, targetZ);
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetId));
		SetPlayerInterior(playerid, GetPlayerInterior(targetId));
	}
	SendClientMessage(playerid, -1,"Вы были телепортированы");
	return true;
}

CMD:gethere(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3)return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /gethere [ID]");
	new Float:targetX,Float:targetY,Float:targetZ;
	new interior = GetPlayerInterior(playerid);
	new world = GetPlayerVirtualWorld(playerid);
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(GetPlayerState(targetId) != PLAYER_STATE_ONFOOT && GetPlayerState(targetId) != PLAYER_STATE_DRIVER && GetPlayerState(targetId) != PLAYER_STATE_PASSENGER) return	SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_AfkData[targetId][E_AFK_SECONDS] > 1) return SendClientMessage(playerid, CGRADD, "Данный игрок AFK");
	if(g_SkinSelectFaction[targetId] != 0)  return  SendClientMessage(playerid,CGRADD, "Игрок находится в магазине одежды");
	GetPlayerPos(playerid, targetX, targetY, targetZ);
	g_TeleportGraceTime[targetId] = 7;
	if(interior > 0)
	{
		SetPlayerInterior(targetId,interior);
		SetPlayerVirtualWorld(targetId,world);
	}
	if(interior == 0)
	{
		SetPlayerInterior(targetId,0);
		SetPlayerInterior(targetId,interior);
		SetPlayerVirtualWorld(targetId,world);
	}
	if(targetZ > 930.0 && interior == 0) //the highest land point in sa = 526.8
	{
		SetPlayerInterior(targetId,interior);
	}
	if (GetPlayerState(targetId) == PLAYER_STATE_DRIVER)
	{
		SetPlayerInterior(targetId,interior);
		LinkVehicleToInterior(GetPlayerVehicleID(targetId), interior);
		SetPlayerVirtualWorld(targetId,world);
		SetVehiclePos(GetPlayerVehicleID(targetId), targetX, targetY+4, targetZ);
	}
	else
	{
		SetPlayerPosAC(targetId,targetX,targetY+2, targetZ);
		SetPlayerInterior(targetId,interior);
		SetPlayerVirtualWorld(targetId,world);
	}
	SendClientMessage(targetId, -1,"Вы были телепортированы администратором сервера");
	return true;
}

CMD:givegun(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5)return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new gun;
	new ammo;
	if(sscanf(params, "uiI(0)", targetId, gun, ammo)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /givegun [ID] [ID оружия] [Патроны]");
	switch(gun)
	{
		case 16,18,26,27,28,32,17,35,36,37,33,34,38,39,40,4,44,45: { SendClientMessage(playerid, CORANGE, "Данное оружие запрещено."); return true; }
	}
	if(ammo <1||ammo > 9999) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 9999");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	GivePlayerWeaponAC(targetId, gun, ammo);
	SendClientMessage(playerid, CGRADD, "Вы выдали %s оружие ID: %i с %i патронами",PLAYER_NAME(targetId),gun,ammo);
	SendClientMessage(targetId, CBLUEE, "Вам выдано оружие ID: %i с %i патронами",gun,ammo);
	return true;
}

CMD:nofuel(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не в машине.");
	g_VehicleFuel[GetPlayerVehicleID(playerid)] = 0;
	SendClientMessage(playerid, CBLUEE, "Вы слили бензин из бака машины");
	return true;
}

CMD:hp(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(IsPlayerInAnyVehicle(playerid))
	{
		RepairVehicle(GetPlayerVehicleID(playerid));
		g_VehicleFuel[GetPlayerVehicleID(playerid)] = 300;
	}
	SetPlayerHealthAC(playerid, 100.0);
	GivePlayerSatiety(playerid, 100);
	SendClientMessage(playerid, CBLUEE, "Вы восстановили себе уровень HP и Голода");
	return true;
}

CMD:sethp(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new health;
	if(sscanf(params, "uI(0)", targetId, health)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sethp [ID] [уровень hp]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SetPlayerHealthAC(targetId, health);
	SendClientMessage(playerid, CBLUEE, "Вы установили [%s | HP: %i]",PLAYER_NAME(targetId), health);
	SetPlayerChatBubble(targetId,string,CPURPLE,10.0,10000);
	return true;
}

CMD:veh(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new car;
	new color1;
	new color2;
	if(sscanf(params, "iii", car, color1, color2))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /veh [модель авто] [цвет1] [цвет2]");
		SendClientMessage(playerid, 0x00D900C8, "Подсказка: [ID 411 - Infernus] [541 - Bullet] [522 - NRG] [451 - Turismo]");
		return true;
	}
	if(car < 400 || car > 611) { SendClientMessage(playerid, CGRADD, "Номер машины не может быть меньше 400 и больше чем 611."); return true; }
	if(color1 < 0 || color1 > 126) { SendClientMessage(playerid, CGRADD, "Номер цвета не может быть меньше 0 и больше 126."); return true; }
	if(color2 < 0 || color2 > 126) { SendClientMessage(playerid, CGRADD, "Номер цвета не может быть меньше 0 и больше 126."); return true; }
	new Float:x,Float:y,Float:z;
	GetPlayerPos(playerid, x,y,z);
	new vehicleId;
	vehicleId = CreateVehicle(car, x,y,z, 0.0, color1, color2, 60000);
	PutPlayerInVehicleAC(playerid, vehicleId, 0);
	SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	g_VehicleFuel[vehicleId] = 100;
	UnlockCar(vehicleId);
	LinkVehicleToInterior(vehicleId, GetPlayerInterior(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы создали машину: %i, удалить: /delcar",car);
	g_VehicleLockIndicator[vehicleId] = false;
	SetVehicleVirtualWorld(vehicleId, GetPlayerVirtualWorld(playerid));
	g_IsServerVehicle[vehicleId] = false;
	return true;
}

CMD:weather(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new weather;
	if(sscanf(params, "i", weather)) return    SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /weather [id погоды]");
	if(weather < 0||weather > 20) { SendClientMessage(playerid, CGRADD, "ID Погоды не может быть меньше 0 и больше 20."); return true; }
	SetWeather(weather);
	SendClientMessage(playerid, CBLUEE, "Вы изменили погоду на ID: %i",weather);
	return true;
}

CMD:giverub(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverub [ID] [рубли]");
	if(amount < 0) { SendClientMessage(playerid, CGRADD, "Вводите не менее 0."); return true; }
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SendClientMessage(playerid, CWANTED, "Донат: Вы перевели %i рублей на счёт игроку %s", amount,PLAYER_NAME(targetId));
	//-----------------------------------------------------
	g_PlayerInfo[targetId][E_PLAYER_DONATE_BALANCE] += amount;
	SendClientMessage(targetId, 0x00FF00AA,"Уведомление: На ваш аккаунт поступили денежные средства");
	SendClientMessage(targetId, -1,"Чтобы ими воспользоваться, введите: /menu далее выберите Донат");
	PlayerPlaySound(targetId, 6401, 0.0, 0.0, 0.0);
	return true;
}

CMD:money(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /money [ID] [Сумма]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(amount < 0) { SendClientMessage(playerid, CGRADD, "Вводите не менее 0."); return true; }
	SendClientMessage(playerid, CORANGE, "Вы перевели $%i на счёт игроку %s", amount,PLAYER_NAME(targetId));
	g_PlayerInfo[targetId][E_PLAYER_BANK] += amount;
	SendClientMessage(targetId, CBLUEE, "Администратор %s пополнил ваш баланс на $%i. В банке: $%i", PLAYER_NAME(playerid), amount,g_PlayerInfo[targetId][E_PLAYER_BANK]);
	return true;
}

CMD:aad(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[100];
	sscanf(params, "S()[100]", result);
	if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /aad [сообщение]");
	SendClientMessageToAll(CORANGE, "Администратор %s: %s",PLAYER_NAME(playerid), result);
	return true;
}

CMD:agiverep(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agiverep [ID] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_NONE) return SendClientMessage(playerid, CGRADD, "Игрок не состоит в организации");
	if(g_PlayerInfo[targetId][E_PLAYER_LEADER] == 0) return SendClientMessage(playerid, CGRADD, "Игрок не является лидером");
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /agiverep [ID] [Причина]");
	SendClientMessage(playerid, CBLUEE, "Вы сделали выговор %s. Причина: {FFFFFF} %s",PLAYER_NAME(targetId),result);
	g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] +=1;
	SendClientMessage(targetId, CBLUEE, "Админ: %s сделал вам выговор. Причина: {FFFFFF} %s",PLAYER_NAME(playerid),result);
	if(g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] >=3)
	{
		SendClientMessage(targetId, -1,  "Вы уволены из организации администратором %s.",PLAYER_NAME(playerid));
		SendClientMessage(playerid, -1,"%s был(а) выгнан(а) из организации", PLAYER_NAME(targetId));
		g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
		g_OnDuty[targetId] = false;
		g_PlayerInfo[targetId][E_PLAYER_RANK] = 0;
		g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
		UpdateFactionMember(targetId);
		g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
		SetPlayerArmourAC(targetId,0);
		g_PlayerInfo[targetId][E_PLAYER_RANK_POINTS] = 0;
		ResetPlayerWeaponsAC(targetId);
		RemovePlayerFromVehicleAC(targetId);
		g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] = 0;
		RespawnPlayer(targetId);
	}
	return true;
}

CMD:gmx(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	SendClientMessageToAll(CUSAGE,"Сервер перезагружается...");
	GameTextForAll("~r~RESTART",5000,3);
	ShutdownGameMode();
	return true;
}

CMD:saveall(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 6) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	SaveAll();
	SendClientMessage(playerid,CGREEN,"Все серверные файлы были успешно сохранены. Созданы новые резервы файлов");
	return true;
}

CMD:serverstat(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new soldHouses = 0;
	new soldBusinesses = 0;
	new soldFuelStations = 0;
	new listText[160];
	new houseClassCount[5];
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) { soldHouses ++; }
		switch(g_HouseInfo[h][E_HOUSE_CLASS])
		{
			case 0: { if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) { houseClassCount[0]++;} }
			case 1: { if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) {  houseClassCount[1]++;} }
			case 2: { if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) {  houseClassCount[2]++;} }
			case 3: { if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) {  houseClassCount[3]++;} }
			default: { if(g_HouseInfo[h][E_HOUSE_OWNED] == 1) {  houseClassCount[4]++;} }
		}
	}
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if(g_BusinessInfo[i][E_BUSINESS_OWNED] == 1) { soldBusinesses ++; }
	}
	for(new b = 0; b < sizeof(g_FuelStationInfo); b++)
	{
		if(g_FuelStationInfo[b][E_FUEL_OWNED] == 1) { soldFuelStations ++; }
	}
	format(listText, sizeof(listText), "Продано домов: %i из 667\nN: [%i]\tD: [%i]\tC: [%i]\tB: [%i]\tA: [%i]\nПродано бизнесов: %i из 36\nПродано заправок: %i из 16",soldHouses,houseClassCount[0], houseClassCount[1], houseClassCount[2], houseClassCount[3], houseClassCount[4],soldBusinesses,soldFuelStations);
	Dialog_Message(playerid, "{30C3F0}Статистика сервера", listText, BUTTON_HIDE);
	return true;
}

CMD:alock(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new nearVehicle = GetNearestVehicle(playerid);
	if(nearVehicle < 1) return SendClientMessage(playerid, CGRADD, "Рядом нет машины."); // audit bug: -1 when nothing is near
	new Float:carX,Float:carY,Float:carZ;
	GetVehiclePos(nearVehicle, carX, carY, carZ);
	if(IsPlayerInRangeOfPoint(playerid, 4.0, carX, carY, carZ) )
	{
		SendClientMessage(playerid, CBLUEE, "Вы открыли машину рядом с вами");
		UnlockCar(nearVehicle);
		g_IsVehicleLocked[nearVehicle] = false;
		g_VehicleLockIndicator[nearVehicle] = false;
	}
	return true;
}

CMD:biz(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new houseNumber;
	if(sscanf(params, "i", houseNumber)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /biz [bizid]");
	if(houseNumber < 0 || houseNumber > 36) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 36");
	SetPlayerInterior(playerid,0);
	SetPlayerPosAC(playerid,g_BusinessInfo[houseNumber][E_BUSINESS_ENTRANCE_X],g_BusinessInfo[houseNumber][E_BUSINESS_ENTRANCE_Y],g_BusinessInfo[houseNumber][E_BUSINESS_ENTRANCE_Z]);
	SetPlayerVirtualWorld(playerid,0);
	return true;
}

CMD:avtom(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new houseNumber;
	if(sscanf(params, "i", houseNumber)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /avtom [Номер]");
	if(houseNumber < 0 || houseNumber > 2) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 2");
	SetPlayerInterior(playerid,0);
	SetPlayerPosAC(playerid,g_WorkshopInfo[houseNumber][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[houseNumber][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[houseNumber][E_WORKSHOP_ENTRANCE_Z]);
	SetPlayerVirtualWorld(playerid,0);
	return true;
}

CMD:sbiz(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new houseNumber;
	if(sscanf(params, "i", houseNumber)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sbiz [biznumber]");
	if(houseNumber < 0 || houseNumber > 16) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 0 - 16");
	SetPlayerPosAC(playerid,g_FuelStationInfo[houseNumber][E_FUEL_ENTRANCE_X],g_FuelStationInfo[houseNumber][E_FUEL_ENTRANCE_Y],g_FuelStationInfo[houseNumber][E_FUEL_ENTRANCE_Z]);
	SetPlayerInterior(playerid,0);
	SetPlayerVirtualWorld(playerid,0);
	return true;
}

CMD:test(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return true;
	//DiceGame(playerid);
	SetPlayerInterior(playerid, 10);
	SetPlayerPosAC(playerid,2016.2699, 1017.7790,996.8750);
	return true;
}

CMD:richcas(playerid, const params[]) // audit pawn.cmd
{
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return true;
	g_BusinessInfo[4][E_BUSINESS_EXIT_X] = 2015.9565;
	g_BusinessInfo[4][E_BUSINESS_EXIT_Y] = 1017.2611;
	g_BusinessInfo[4][E_BUSINESS_EXIT_Z] = 996.8750;
	g_BusinessInfo[4][E_BUSINESS_ANGLE] = 90.2591;
	return true;
}

CMD:amembers(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new factionName[50];
	new factionId;
	if(sscanf(params, "i", factionId)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /(am)embers [ID фракции]");
	if(factionId < 1 || factionId > 22) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /(am)embers [ID фракции 1..22]");
	switch(factionId)
	{
		case 1: { factionName = "Полиция LS"; } //directory ранги
		case 2: { factionName = "ФБР"; }
		case 3: { factionName = "ВМФ"; }
		case 4: { factionName = "Байкеры"; }
		case 5: { factionName = "La Cosa Nostra"; }
		case 6: { factionName = "Yakuza"; }
		case 7: { factionName = "Мэрия"; }
		case 8: { factionName = "Казино"; }
		case 9: { factionName = "SA News"; }
		case 10: { factionName = "SFPD"; }
		case 11: { factionName = "Автошкола"; }
		case 12: { factionName = "The Ballas Gang"; }
		case 13: { factionName = "The Vagos Gang"; }
		case 14: { factionName = "Русская мафия"; }
		case 15: { factionName = "The Grove Street"; }
		case 17: { factionName = "The Aztecas Gang"; }
		case 18: { factionName = "The Rifa Gang"; }
		case 19: { factionName = "Армия ЛВ"; }
		case 21: { factionName = "LVPD"; }
		case F_MEDICS: { factionName = "МЧС"; }
	}
	SendClientMessage(playerid, CBLUEE, "Члены организации: %s",factionName);
	foreach (new i : FactionMember[factionId])
	{
		SendClientMessage(playerid, CYELLOW2, "%s, ранг: %i, lvl: %i", PLAYER_NAME(i),g_PlayerInfo[i][E_PLAYER_RANK],g_PlayerInfo[i][E_PLAYER_LEVEL]);
	}
	return true;
}
