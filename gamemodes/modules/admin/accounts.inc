/*
	SRL - admin/accounts
	Редактор аккаунтов
*/
#if defined _srl_admin_accounts_included
	#endinput
#endif
#define _srl_admin_accounts_included

DialogCreate:AccountEditorA(playerid)
{
	return Dialog_Open(playerid, Dialog:AccountEditorA, DIALOG_STYLE_INPUT, "{30C3F0}Редактор аккаунта:",
		"Введите имя аккаунта в строчку ниже:",
		"Изменить", BUTTON_CANCEL);
}

DialogResponse:AccountEditorA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext)) return callcmd::editchar(playerid, "");
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >=7)
	{
		new onlineName[MAX_PLAYER_NAME];
		foreach(new i : Player)
		{
			GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
			if(!strcmp(inputtext,onlineName,true)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
		}
		if(Account_Exists(inputtext))
		{
			SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт найден. Меню редактирования открыто.");
			strmid(g_EditedAccountName[playerid], inputtext, 0, strlen(inputtext), 255);
			Dialog_Open(playerid, Dialog:AccountEditorB, DIALOG_STYLE_LIST, "{30C3F0}Редактор аккаунта:", "[0] LVL\n[1] Админ LVL\n[2] свободное место\n[3] Проверка IP [ON/OFF]\n[4] Ключ IP\n[5] Пароль от аккаунта\n[7] Донат счёт\n[8] Машина\n[9] Статус VIP\n[10] EXP\n[11] Наличка \n[12] Банк\n[13] Лидер\n[14] Организация\n[15] Ранг\n[16] Скин\n[17] Фракционный скин\n[18] Номер дома\n[19] Номер бизнеса\n[20] Автомастерская\n[21] Warns\n[22] Донат система", BUTTON_OK, BUTTON_CANCEL);
		}
		else
		{
			SendClientMessage(playerid, 0xB30000AA, "Файл аккаунта не найден.");
			callcmd::editchar(playerid, "");
		}
	}
	return true;
}

DialogResponse:AccountEditorB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:AccEditLevel);
		case 1:	Dialog_Show(playerid, Dialog:AccEditAdminLevel);
		//case 2: Dialog_Open(playerid,Dialog:Message, DIALOG_STYLE_INPUT,"{30C3F0}Админ пароль",Znachenie, Ok, Cancel);
		case 3: Dialog_Show(playerid, Dialog:AccEditCheckIp);
		case 4:	Dialog_Show(playerid, Dialog:AccEditKeyIp);
		case 5:	Dialog_Show(playerid, Dialog:AccEditPassword);
		case 6:	Dialog_Show(playerid, Dialog:AccEditDonate);
		case 7: Dialog_Show(playerid, Dialog:AccEditCar);
		case 8: Dialog_Open(playerid, Dialog:AccEditVip, DIALOG_STYLE_INPUT, "{30C3F0}Статус VIP", MSG_ENTER_VALUE, BUTTON_OK, BUTTON_CANCEL);
		case 9: Dialog_Show(playerid, Dialog:AccEditExp);
		case 10: Dialog_Show(playerid, Dialog:AccEditCash);
		case 11: Dialog_Show(playerid, Dialog:AccEditBank);
		case 12: Dialog_Show(playerid, Dialog:AccEditLeader);
		case 13: Dialog_Show(playerid, Dialog:AccEditFaction);
		case 14: Dialog_Show(playerid, Dialog:AccEditRank);
		case 15: Dialog_Show(playerid, Dialog:AccEditSkin);
		case 16: Dialog_Show(playerid, Dialog:AccEditFracSkin);
		case 17: Dialog_Show(playerid, Dialog:AccEditHouse);
		case 18: Dialog_Show(playerid, Dialog:AccEditBiz);
		case 19: Dialog_Show(playerid, Dialog:AccEditWorkshop);
		case 20: Dialog_Show(playerid, Dialog:AccEditWarns);
		case 21: Dialog_Show(playerid, Dialog:DonateMenu);
	}
	return true;
}

DialogCreate:AccEditLevel(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditLevel, DIALOG_STYLE_INPUT, "{30C3F0}LVL",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditLevel(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"level",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - LVL: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditAdminLevel(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditAdminLevel, DIALOG_STYLE_INPUT, "{30C3F0}Админ LVL",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditAdminLevel(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"admin_level",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Админ LVL: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditCheckIp(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditCheckIp, DIALOG_STYLE_INPUT, "{30C3F0}Проверка IP",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditCheckIp(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"ip_check",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Проверка IP [ON/OFF]: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditKeyIp(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditKeyIp, DIALOG_STYLE_INPUT, "{30C3F0}Ключ IP",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditKeyIp(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		Account_SetHash(g_EditedAccountName[playerid], "pin_hash", inputtext); // audit bcrypt
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Ключ от IP защиты: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditPassword(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditPassword, DIALOG_STYLE_INPUT, "{30C3F0}Пароль",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditPassword(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		Account_SetHash(g_EditedAccountName[playerid], "password_hash", inputtext); // audit bcrypt
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Пароль: %i",g_EditedAccountName[playerid],inputtext);
	}
	return true;
}

DialogCreate:AccEditDonate(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditDonate, DIALOG_STYLE_INPUT, "{30C3F0}Донат счёт",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditDonate(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"donate_total",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Донат счёт: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditCar(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditCar, DIALOG_STYLE_INPUT, "{30C3F0}Машина",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditCar(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"car",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Машина: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogResponse:AccEditVip(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"vip",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: VIP статус %s изменён на: %i", g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditExp(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditExp, DIALOG_STYLE_INPUT, "{30C3F0}EXP",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditExp(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"exp",value);
		Account_Close(account);
		SendClientMessage(playerid,CYELLOW, "[R]: Аккаунт: %s - EXP: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditCash(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditCash, DIALOG_STYLE_INPUT, "{30C3F0}Наличка",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditCash(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"cash",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Наличка: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditBank(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditBank, DIALOG_STYLE_INPUT, "{30C3F0}Банк",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditBank(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"bank",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Банк: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditLeader(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditLeader, DIALOG_STYLE_INPUT, "{30C3F0}Лидер",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditLeader(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"leader",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Лидерка: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditFaction(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditFaction, DIALOG_STYLE_INPUT, "{30C3F0}Организация",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditFaction(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"faction",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Организация: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditRank(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditRank, DIALOG_STYLE_INPUT, "{30C3F0}Ранг",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditRank(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"faction_rank",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Ранг: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditSkin(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditSkin, DIALOG_STYLE_INPUT, "{30C3F0}Скин",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditSkin(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"skin",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Скин на первой полке: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditFracSkin(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditFracSkin, DIALOG_STYLE_INPUT, "{30C3F0}Фракционный скин",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditFracSkin(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"uniform_skin",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - JobSkin: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditHouse(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditHouse, DIALOG_STYLE_INPUT, "{30C3F0}Дом",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditHouse(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"house",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Дом: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditBiz(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditBiz, DIALOG_STYLE_INPUT, "{30C3F0}Бизнес",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditBiz(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"business",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Бизнес: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditWorkshop(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditWorkshop, DIALOG_STYLE_INPUT, "{30C3F0}Мастерская",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditWorkshop(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"workshop",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Мастерская: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

DialogCreate:AccEditWarns(playerid)
{
	return Dialog_Open(playerid, Dialog:AccEditWarns, DIALOG_STYLE_INPUT, "{30C3F0}Варны",
		MSG_ENTER_VALUE,
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:AccEditWarns(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!strlen(inputtext))return true;
	new value = strval(inputtext);
	if(Account_Exists(g_EditedAccountName[playerid]))
	{
		new account = Account_Open(g_EditedAccountName[playerid]);
		Account_SetInt(account,"warns",value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Аккаунт: %s - Варны: %i",g_EditedAccountName[playerid],value);
	}
	return true;
}

CMD:editchar(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	g_EditedAccountName[playerid] = 0;
	Dialog_Show(playerid, Dialog:AccountEditorA);
	return true;
}
