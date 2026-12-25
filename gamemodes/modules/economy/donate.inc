#if defined _srl_economy_donate_included
	#endinput
#endif
#define _srl_economy_donate_included



DialogCreate:DonateMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:DonateMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Донат система:",
		"- Пополнить аккаунт\n- Изменить количество рублей\n- Изменить VIP статус",
		"DONE",
		BUTTON_HIDE
	);
}

DialogResponse:DonateMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			format(
				string,
				sizeof string,
				"Вы открыли аккаунт %s, введите кол-во рублей",
				edited_account_name[playerid]
			);
			Dialog_Open(
				playerid,
				Dialog:DonateAmount,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Введите сумму:",
				string,
				BUTTON_OK,
				BUTTON_CANCEL
			);
		}

		case 1:
			Dialog_Show(playerid, Dialog:DonateRubles);

		case 2:
		{
			Dialog_Open(
				playerid,
				Dialog:AccEditVip,
				DIALOG_STYLE_INPUT,
				"{30C3F0}VIP статус",
				"\nBRONZE - 1\nSILVER - 2\nGOLD - 3\nВведите значение:",
				BUTTON_OK,
				BUTTON_CANCEL
			);
		}
	}


	return 1;
}


DialogResponse:DonateAmount(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new value = strval(inputtext);

	if(Account_Exists(edited_account_name[playerid]))
	{
		new account = Account_Open(edited_account_name[playerid]);

		if(Account_Exists(edited_account_name[playerid]))
		{
			new
				donate_balance,
				rank,
				donate_total;

			Account_GetInt(account, "donate_balance", donate_balance);

			if(donate_balance > 0)
			{
				Account_Close(account);
				SendClientMessage(
					playerid,
					CYELLOW2,
					"Данный игрок не получил еще предыдущую сумму: %i",
					donate_balance
				);

				return 1;
			}


			Account_SetInt(account, "donate_balance", value);
			Account_SetInt(account, "last_donate", value);
			Account_GetInt(account, "vip", rank);
			Account_GetInt(account, "donate_total", donate_total);
			Account_Close(account);
			SendClientMessage(
				playerid,
				CYELLOW,
				"- Аккаунт %s пополнен на сумму: %i. Донат счёт: %i. VIP: %i",
				edited_account_name[playerid],
				value,
				donate_total,
				rank
			);
		}
	}


	return 1;
}


DialogCreate:PlayerUpgrades(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:PlayerUpgrades,
		DIALOG_STYLE_LIST,
		"{30C3F0}Улучшения:",
		"- Прокачать все скиллы оружия \t{02FA51}50р.\n- Прокачать все скиллы боя \t\t{02FA51}50р.\n- Купить 10 респектов\t\t\t{02FA51}50р.\n- Восстановить законопослушность\t{02FA51}50р.\n- Уволиться \t\t\t\t{02FA51}20р.",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:PlayerUpgrades(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_donate_balance] < 50)
				return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


			player_info[playerid][pd_donate_balance] -= 50;


			SendClientMessage(playerid, CTWHITE, "Вы успешно прокачали все скиллы оружия.");


			player_info[playerid][pd_gun_skill][1] = 100;
			player_info[playerid][pd_gun_skill][2] = 100;
			player_info[playerid][pd_gun_skill][3] = 100;
			player_info[playerid][pd_gun_skill][4] = 100;
			player_info[playerid][pd_gun_skill][5] = 100;
			player_info[playerid][pd_gun_skill][0] = 100;


			SetPlayerSkills(playerid);
			GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);


			player_info[playerid][pd_donate_total] += 50;
		}

		case 1:
		{
			if(player_info[playerid][pd_donate_balance] < 50)
				return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


			player_info[playerid][pd_donate_balance] -= 50;


			SendClientMessage(playerid, CTWHITE, "Вы успешно прокачали все скиллы борьбы.");


			player_info[playerid][pd_fight_skill][0] = 10000;
			player_info[playerid][pd_fight_skill][1] = 10000;
			player_info[playerid][pd_fight_skill][2] = 10000;


			GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);


			player_info[playerid][pd_donate_total] += 50;
		}

		case 2:
		{
			if(player_info[playerid][pd_donate_balance] < 50)
				return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


			if(player_info[playerid][pd_faction] == F_NONE)
				return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");


			player_info[playerid][pd_donate_balance] -= 50;


			SendClientMessage(playerid, CTWHITE, "Вы успешно купили 10 респектов. Введите: /respect.");


			player_info[playerid][pd_rank_points] += 10;


			GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);


			player_info[playerid][pd_donate_total] += 50;
		}

		case 3:
		{
			if(player_info[playerid][pd_donate_balance] < 50)
				return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


			player_info[playerid][pd_donate_balance] -= 50;


			SendClientMessage(playerid, CTWHITE, "Вы успешно восстановили законопослушность до 100");


			player_info[playerid][pd_lawfulness] = 100;


			GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);


			player_info[playerid][pd_donate_total] += 50;
		}

		case 4:
		{
			if(player_info[playerid][pd_donate_balance] < 20)
				return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


			if(player_info[playerid][pd_faction] == F_NONE)
				return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");


			player_info[playerid][pd_donate_balance] -= 20;
			player_info[playerid][pd_donate_total] += 20;

			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);
			SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);


			player_info[playerid][pd_faction] = F_NONE;
			player_info[playerid][pd_leader] = 0;


			UpdateFactionMember(playerid);


			player_info[playerid][pd_rank] = 0;


			SetPlayerInterior(playerid, 0);
			SetPlayerArmourAC(playerid, 0);
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


			on_duty[playerid] = false;


			ResetPlayerWeaponsAC(playerid);
			RespawnPlayer(playerid);


			player_info[playerid][pd_rank_points] = 0;


			SendClientMessage(playerid, CBLUEE, "Вы добровольно уволились из организации");
			GameTextForPlayer(playerid, "~b~-50 RUB", 3000, 1);


			player_info[playerid][pd_donate_total] += 50;
		}
	}


	return 1;
}


DialogCreate:DonateRubles(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:DonateRubles,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Рубли",
		"Введите количество рублей",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:DonateRubles(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(isnull(inputtext))
		return 1;


	new value = strval(inputtext);

	if(Account_Exists(edited_account_name[playerid]))
	{
		new account = Account_Open(edited_account_name[playerid]);

		Account_SetInt(account, "donate_balance", value);
		Account_SetInt(account, "last_donate", value);
		Account_Close(account);
		SendClientMessage(playerid, CYELLOW, "[R]: Рубли %s изменены на: %i", edited_account_name[playerid], value);
	}


	return 1;
}
