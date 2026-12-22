/*
	SRL - economy/donate
	Донат
*/
#if defined _srl_economy_donate_included
	#endinput
#endif
#define _srl_economy_donate_included

DialogCreate:DonateMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:DonateMenu, DIALOG_STYLE_LIST, "{30C3F0}Донат система:",
		"- Пополнить аккаунт\n- Изменить количество рублей\n- Изменить VIP статус",
		"DONE", BUTTON_HIDE);
}

DialogResponse:DonateMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				format(string, sizeof(string), "Вы открыли аккаунт %s, введите кол-во рублей", g_EditedAccountName[playerid]);
				Dialog_Open(playerid, Dialog:DonateAmount, DIALOG_STYLE_INPUT, "{30C3F0}Введите сумму:", string, BUTTON_OK, BUTTON_CANCEL);
			}
		case 1: Dialog_Show(playerid, Dialog:DonateRubles);
		case 2: Dialog_Open(playerid, Dialog:AccEditVip, DIALOG_STYLE_INPUT, "{30C3F0}VIP статус", "\nBRONZE - 1\nSILVER - 2\nGOLD - 3\nВведите значение:", BUTTON_OK, BUTTON_CANCEL);
	}
	return true;
}

DialogResponse:DonateAmount(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		if(Account_Exists(g_EditedAccountName[playerid]))
		{
			new donateBalance,rank,donateTotal;
			Account_GetInt(account,"donate_balance",donateBalance);
			if(donateBalance > 0)
			{
				Account_Close(account);
				SendClientMessage(playerid, CYELLOW2, "Данный игрок не получил еще предыдущую сумму: %i",donateBalance);
				return true;
			}
			Account_SetInt(account,"donate_balance",value);
			Account_SetInt(account,"last_donate",value);
			Account_GetInt(account,"vip",rank);
			Account_GetInt(account,"donate_total",donateTotal);
			Account_Close(account);
			SendClientMessage(playerid, CYELLOW, "- Аккаунт %s пополнен на сумму: %i. Донат счёт: %i. VIP: %i",g_EditedAccountName[playerid],value,donateTotal,rank);
		}
	}

	return true;
}

DialogCreate:PlayerUpgrades(playerid)
{
	return Dialog_Open(playerid, Dialog:PlayerUpgrades, DIALOG_STYLE_LIST, "{30C3F0}Улучшения:",
		"- Прокачать все скиллы оружия \t{02FA51}50р.\n- Прокачать все скиллы боя \t\t{02FA51}50р.\n- Купить 10 респектов\t\t\t{02FA51}50р.\n- Восстановить законопослушность\t{02FA51}50р.\n- Уволиться \t\t\t\t{02FA51}20р.",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:PlayerUpgrades(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::menu(playerid, "");
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] < 50) return SendClientMessage(playerid, CGRADD,"Недостаточно средств на балансе");
				g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] -=50;
				SendClientMessage(playerid, CTWHITE,"Вы успешно прокачали все скиллы оружия.");
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1] = 100;
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2] = 100;
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3] = 100;
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4] = 100;
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5] = 100;
				g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0] = 100;
				SetPlayerSkills(playerid);
				GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 50;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] < 50) return SendClientMessage(playerid, CGRADD,"Недостаточно средств на балансе");
				g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] -=50;
				SendClientMessage(playerid, CTWHITE,"Вы успешно прокачали все скиллы борьбы.");
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] = 10000;
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] = 10000;
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] = 10000;
				GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 50;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] < 50) return SendClientMessage(playerid, CGRADD,"Недостаточно средств на балансе");
				if(g_PlayerInfo[playerid][E_PLAYER_FACTION] ==F_NONE) return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");
				g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] -=50;
				SendClientMessage(playerid, CTWHITE,"Вы успешно купили 10 респектов. Введите: /respect.");
				g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] +=10;
				GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 50;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] < 50) return SendClientMessage(playerid, CGRADD,"Недостаточно средств на балансе");
				g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] -=50;
				SendClientMessage(playerid, CTWHITE,"Вы успешно восстановили законопослушность до 100");
				g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] = 100;
				GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 50;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] < 20) return SendClientMessage(playerid, CGRADD,"Недостаточно средств на балансе");
				if(g_PlayerInfo[playerid][E_PLAYER_FACTION] ==F_NONE) return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");
				g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] -=20;
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 20;
				new Float:posX, Float:posY, Float:posZ;
				GetPlayerPos(playerid, posX, posY, posZ);
				SetPlayerPosAC(playerid, posX, posY, posZ+5);
				g_PlayerInfo[playerid][E_PLAYER_FACTION] = F_NONE;
				g_PlayerInfo[playerid][E_PLAYER_LEADER] = 0;
				UpdateFactionMember(playerid);
				g_PlayerInfo[playerid][E_PLAYER_RANK] = 0;
				SetPlayerInterior(playerid, 0);
				SetPlayerArmourAC(playerid,0);
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
				g_OnDuty[playerid] = false;
				ResetPlayerWeaponsAC(playerid);
				RespawnPlayer(playerid);
				g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
				SendClientMessage(playerid, CBLUEE, "Вы добровольно уволились из организации");
				GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);
				g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] += 50;
			}
	}
	return true;
}

DialogCreate:DonateRubles(playerid)
{
	return Dialog_Open(playerid, Dialog:DonateRubles, DIALOG_STYLE_INPUT, "{30C3F0}Рубли",
		"Введите количество рублей",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:DonateRubles(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"donate_balance",value);
		Account_SetInt(account,"last_donate",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Рубли %s изменены на: %i", g_EditedAccountName[playerid],value);
	}
	return true;
}
