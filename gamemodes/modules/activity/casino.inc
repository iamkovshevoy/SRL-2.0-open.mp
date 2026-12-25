#if defined _srl_activity_casino_included
	#endinput
#endif
#define _srl_activity_casino_included

#include <YSI_Coding\y_hooks>

static bool:has_dice[MAX_PLAYERS];

new Text:slot_machine_text_draw[12];

new dice_bank = 0;

static const Float:slot_machine_pos[][3] =
{
	{
		1963.7969, 998.3613, 992.4745
	},
	{
		1961.3652, 1042.8125, 992.4688
	},
	{
		1963.8179, 1037.1244, 992.4745
	},
	{
		1961.3245, 992.5911, 992.4688
	}
};



hook OnPlayerReset(playerid)
{
	has_dice[playerid] = false;

	return 1;
}


hook OnPlayerSecond(playerid)
{
	if(slot_machine_open[playerid])
		return 1;


	new machine = GetNearSlotMachine(playerid);

	if(machine != -1)
	{
		if(slot_machine_user[machine] == NO_SLOT_USER)
			GameTextForPlayer(playerid, "~g~PRESS ~k~~SNEAK_ABOUT~", 1500, GAME_TEXT_SUBTITLE);
	}


	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == main_pickup[3])
	{
		if(has_dice[playerid])
			return SendClientMessage(playerid, CGRADD, "У вас уже есть игральные кости {FFFFFF}(/dice)");


		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);


		has_dice[playerid] = true;


		SendClientMessage(playerid, CBLUEE, "Вам выдали игральные кости.");


		return 1;
	}

	else if(pickupid == main_pickup[50])
	{
		Dialog_Message(
			playerid,
			"{30C3F0}Правила игры:",
			"\
			{00B7FF}Игра - 'Однорукий бандит'{8AA0A8}\n\
			Чтобы начать игру, подойдите к автомату и нажмите кнопку 'Alt' \n\
			Для начала игры вам необходимо сделать ставку.\n\
			При этом ставка может быть не менее $500 и не более $1000\n\n\
			{FFF700}1. Функции{ffffff}\n\
			~ Bank: сумма вашей ставки;\n\
			~ Roll: Сыграть;\n~ Exit: Выход из интерфейса и получение денег из ставки\n\n\
			{FFF700}2. Комбинации{ffffff}\n\
			~ При совпадении двух любых соседствующих звезд, в ваш банк будет добавлено 1000 вирт.\n\
			~ При абсолютном несовпадении вы полностью теряете вашу ставку\n\n\
			{48F725}Подсказка:{FFFFFF}\n\
			- Проигранные средства не возвращаются.\n\
			- Чтобы получить выигранные средства, просто нажмите 'Exit'",
			BUTTON_CANCEL
		);


		pickup_delay[playerid] = gettime() + 5;


		return 1;
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY_WALK)
	{
		new machine = GetNearSlotMachine(playerid);

		if(machine != -1)
		{
			if(player_info[playerid][pd_level] < 3)
				return (SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень"), Y_HOOKS_BREAK_RETURN_1);


			if(slot_machine_user[machine] != NO_SLOT_USER)
				return (SendClientMessage(playerid, CGRADD, "Автомат занят в данный момент!"), Y_HOOKS_BREAK_RETURN_1);


			ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0, SYNC_ALL);
			ShowSlotMachine(playerid);
		}
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	HideSlotMachine(playerid);
	CancelSelectTextDraw(playerid);

	return 1;
}


hook OnGameModeExit()
{
	TextDrawDestroy(slot_machine_text_draw[0]);
	TextDrawDestroy(slot_machine_text_draw[1]);
	TextDrawDestroy(slot_machine_text_draw[2]);
	TextDrawDestroy(slot_machine_text_draw[3]);
	TextDrawDestroy(slot_machine_text_draw[4]);
	TextDrawDestroy(slot_machine_text_draw[5]);
	TextDrawDestroy(slot_machine_text_draw[6]);
	TextDrawDestroy(slot_machine_text_draw[7]);
	TextDrawDestroy(slot_machine_text_draw[8]);
	TextDrawDestroy(slot_machine_text_draw[9]);
	TextDrawDestroy(slot_machine_text_draw[10]);
	TextDrawDestroy(slot_machine_text_draw[11]);

	return 1;
}


hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(!is_logged_in[playerid])
		return 1;
	#if defined SRL_DEBUG_CALLBACKS
		printf("OnPlayerClickTextDraw Name: %s", PlayerName(playerid));
	#endif
	if(clickedid == INVALID_TEXT_DRAW)
		HideSlotMachine(playerid);


	if(clickedid == slot_machine_text_draw[7])
		HideSlotMachine(playerid);


	if(clickedid == slot_machine_text_draw[9])
	{
		if(slot_machine_bet[playerid] > 1000)
			return SendClientMessage(playerid, CGRADD, "Продолжение невозможно! Забирайте деньги: {FFFFFF}EXIT");


		if(slot_machine_open[playerid])
		{
			if(slot_machine_bet[playerid] < 500)
				return Dialog_Show(playerid, Dialog:BetTextDraw);
		}


		if(slot_machine_bet[playerid] >= 500)
		{
			new
				first_reel = random(5),
				second_reel = random(5),
				third_reel = random(5);

			switch(first_reel)
			{
				case 0:
					TextDrawSetString(slot_machine_text_draw[4], "~b~]");

				case 1:
					TextDrawSetString(slot_machine_text_draw[4], "~g~]");

				case 2:
					TextDrawSetString(slot_machine_text_draw[4], "~p~]");

				case 3:
					TextDrawSetString(slot_machine_text_draw[4], "~y~]");

				case 4:
					TextDrawSetString(slot_machine_text_draw[4], "~r~]");
			}


			switch(second_reel)
			{
				case 0:
					TextDrawSetString(slot_machine_text_draw[5], "~b~]");

				case 1:
					TextDrawSetString(slot_machine_text_draw[5], "~g~]");

				case 2:
					TextDrawSetString(slot_machine_text_draw[5], "~p~]");

				case 3:
					TextDrawSetString(slot_machine_text_draw[5], "~y~]");

				case 4:
					TextDrawSetString(slot_machine_text_draw[5], "~r~]");
			}


			switch(third_reel)
			{
				case 0:
					TextDrawSetString(slot_machine_text_draw[6], "~b~]");

				case 1:
					TextDrawSetString(slot_machine_text_draw[6], "~g~]");

				case 2:
					TextDrawSetString(slot_machine_text_draw[6], "~p~]");

				case 3:
					TextDrawSetString(slot_machine_text_draw[6], "~y~]");

				case 4:
					TextDrawSetString(slot_machine_text_draw[5], "~r~]");
			}


			if(first_reel == 4)
			{
				if(second_reel == 4)
				{
					if(third_reel == 4)
					{
						slot_machine_bet[playerid] += 2000;


						SendClientMessage(playerid, 0x00FF00AA, "Поздравляем с супер выигрышем!");
						SendClientMessage(playerid, 0x00FF00AA, "Выигрыш: $%i", slot_machine_bet[playerid]);
						PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
						SendClientMessage(playerid, CYELLOW, "Для снятия денег со ставки, нажмите {FFFFFF}'Exit'");
						SetPlayerChatBubble(playerid, "Выиграл(а) cупер приз!", CGREEN, 20.0, 10000);


						return 1;
					}
				}
			}


			if(first_reel == second_reel)
			{
				if(second_reel == third_reel)
				{
					SendClientMessage(playerid, CGRADD, "К сожалению, вы ничего не выиграли!");
					PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);


					switch(business_info[4][bd_mafia])
					{
						case 6:
							mafia_bank[1] += slot_machine_bet[playerid];

						case 14:
							mafia_bank[2] += slot_machine_bet[playerid];

						case 5:
							mafia_bank[0] += slot_machine_bet[playerid];
					}


					slot_machine_bet[playerid] = 0;


					return 1;
				}
			}


			if(first_reel != second_reel)
			{
				if(second_reel == third_reel)
				{
					slot_machine_bet[playerid] += 1000;


					SendClientMessage(playerid, CBLUEE, "Поздравляем с выигрышем!");
					PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
					SetPlayerChatBubble(playerid, "Выиграл(а)", CGREEN, 20.0, 10000);
					SendClientMessage(playerid, 0x00FF00AA, "Выигрыш: $%i", slot_machine_bet[playerid]);
				}
			}


			if(first_reel != second_reel)
			{
				if(second_reel != third_reel)
				{
					SendClientMessage(playerid, CGRADD, "К сожалению, вы ничего не выиграли!");
					PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);


					switch(business_info[4][bd_mafia])
					{
						case 6:
							mafia_bank[1] += slot_machine_bet[playerid];

						case 14:
							mafia_bank[2] += slot_machine_bet[playerid];

						case 5:
							mafia_bank[0] += slot_machine_bet[playerid];
					}


					slot_machine_bet[playerid] = 0;


					return 1;
				}
			}


			if(first_reel == second_reel)
			{
				if(second_reel != third_reel)
				{
					slot_machine_bet[playerid] += 1000;


					SendClientMessage(playerid, CBLUEE, "Поздравляем с выигрышем!");
					PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
					SetPlayerChatBubble(playerid, "Выиграл(а) Супер приз!", CGREEN, 20.0, 10000);
					SendClientMessage(playerid, 0x00FF00AA, "Выигрыш: $%i", slot_machine_bet[playerid]);
				}
			}


			SendClientMessage(playerid, CYELLOW, "Для снятия денег со ставки, нажмите {FFFFFF}'Exit'");
		}


		return 1;
	}


	return 1;
}


hook OnSpawnReset(playerid)
{
	HideSlotMachine(playerid);

	return 1;
}



stock LoadSlotMachines()
{
	main_pickup[50] = CreateDynamicPickup(1239, 23, 1964.4067, 1001.4101, 992.4688, 0);


	CreateDynamicObject(2640, 1964.651977, 998.287902, 992.765258, 2.599999, 0.000000, -101.600006);
	CreateDynamicObject(2640, 1962.036743, 992.134155, 992.738769, -0.600000, 0.000000, -124.000015);
	CreateDynamicObject(2640, 1964.734985, 1037.402587, 992.622741, 0.099999, -0.600000, -79.799964);
	CreateDynamicObject(2640, 1962.027221, 1043.450927, 992.648132, -0.099999, -0.499999, -56.999996);


	slot_machine_text_draw[0] = TextDrawCreate(138.000000, 181.000000, ".");

	TextDrawBackgroundColour(slot_machine_text_draw[0], BACKGROUND_COLOR);
	TextDrawFont(slot_machine_text_draw[0], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(slot_machine_text_draw[0], 0.500000, 14.000000);
	TextDrawColour(slot_machine_text_draw[0], 255);
	TextDrawSetOutline(slot_machine_text_draw[0], 0);
	TextDrawSetProportional(slot_machine_text_draw[0], true);
	TextDrawUseBox(slot_machine_text_draw[0], true);
	TextDrawBoxColour(slot_machine_text_draw[0], BACKGROUND_COLOR);
	TextDrawTextSize(slot_machine_text_draw[0], 528.000000, 68.000000);


	slot_machine_text_draw[1] = TextDrawCreate(138.000000, 160.000000, "Slot Machine");

	TextDrawBackgroundColour(slot_machine_text_draw[1], BACKGROUND_COLOR);
	TextDrawFont(slot_machine_text_draw[1], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(slot_machine_text_draw[1], 0.549999, 1.700000);
	TextDrawColour(slot_machine_text_draw[1], -1);
	TextDrawSetOutline(slot_machine_text_draw[1], 0);
	TextDrawSetProportional(slot_machine_text_draw[1], true);
	TextDrawSetShadow(slot_machine_text_draw[1], 1);
	TextDrawUseBox(slot_machine_text_draw[1], true);
	TextDrawBoxColour(slot_machine_text_draw[1], BACKGROUND_COLOR);
	TextDrawTextSize(slot_machine_text_draw[1], 262.000000, 0.000000);


	slot_machine_text_draw[2] = TextDrawCreate(191.000000, 206.000000, ".");

	TextDrawBackgroundColour(slot_machine_text_draw[2], FIELD_BACKGROUND);
	TextDrawFont(slot_machine_text_draw[2], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(slot_machine_text_draw[2], 0.500000, 8.000000);
	TextDrawColour(slot_machine_text_draw[2], FIELD_BACKGROUND);
	TextDrawSetOutline(slot_machine_text_draw[2], 0);
	TextDrawSetProportional(slot_machine_text_draw[2], true);
	TextDrawUseBox(slot_machine_text_draw[2], true);
	TextDrawBoxColour(slot_machine_text_draw[2], FIELD_BACKGROUND);
	TextDrawTextSize(slot_machine_text_draw[2], 474.000000, 0.000000);


	slot_machine_text_draw[4] = TextDrawCreate(227.000000, 213.000000, "]");

	TextDrawBackgroundColour(slot_machine_text_draw[4], 255);
	TextDrawFont(slot_machine_text_draw[4], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(slot_machine_text_draw[4], 1.760000, 6.399999);
	TextDrawColour(slot_machine_text_draw[4], -1);
	TextDrawSetOutline(slot_machine_text_draw[4], 0);
	TextDrawSetProportional(slot_machine_text_draw[4], true);
	TextDrawSetShadow(slot_machine_text_draw[4], 1);


	slot_machine_text_draw[5] = TextDrawCreate(307.000000, 213.000000, "]");

	TextDrawBackgroundColour(slot_machine_text_draw[5], 255);
	TextDrawFont(slot_machine_text_draw[5], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(slot_machine_text_draw[5], 1.760000, 6.399999);
	TextDrawColour(slot_machine_text_draw[5], -1);
	TextDrawSetOutline(slot_machine_text_draw[5], 0);
	TextDrawSetProportional(slot_machine_text_draw[5], true);
	TextDrawSetShadow(slot_machine_text_draw[5], 1);


	slot_machine_text_draw[6] = TextDrawCreate(397.000000, 213.000000, "]");

	TextDrawBackgroundColour(slot_machine_text_draw[6], 255);
	TextDrawFont(slot_machine_text_draw[6], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(slot_machine_text_draw[6], 1.760000, 6.399999);
	TextDrawColour(slot_machine_text_draw[6], -1);
	TextDrawSetOutline(slot_machine_text_draw[6], 0);
	TextDrawSetProportional(slot_machine_text_draw[6], true);
	TextDrawSetShadow(slot_machine_text_draw[6], 1);


	slot_machine_text_draw[3] = TextDrawCreate(476.000000, 314.000000, ".");

	TextDrawBackgroundColour(slot_machine_text_draw[3], BACKGROUND_COLOR);
	TextDrawFont(slot_machine_text_draw[3], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(slot_machine_text_draw[3], 0.680000, 2.300001);
	TextDrawColour(slot_machine_text_draw[3], 0x00000000);
	TextDrawSetOutline(slot_machine_text_draw[3], 0);
	TextDrawSetProportional(slot_machine_text_draw[3], true);
	TextDrawUseBox(slot_machine_text_draw[3], true);
	TextDrawBoxColour(slot_machine_text_draw[3], BACKGROUND_COLOR);
	TextDrawTextSize(slot_machine_text_draw[3], 528.000000, -40.000000);


	slot_machine_text_draw[7] = TextDrawCreate(486.000000, 317.000000, "EXIT");

	TextDrawBackgroundColour(slot_machine_text_draw[7], 255);
	TextDrawFont(slot_machine_text_draw[7], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(slot_machine_text_draw[7], 0.509999, 1.300000);
	TextDrawColour(slot_machine_text_draw[7], -1);
	TextDrawSetOutline(slot_machine_text_draw[7], 0);
	TextDrawSetProportional(slot_machine_text_draw[7], true);
	TextDrawSetShadow(slot_machine_text_draw[7], 1);
	TextDrawSetSelectable(slot_machine_text_draw[7], true);


	slot_machine_text_draw[8] = TextDrawCreate(241.000000, 357.000000, ".");

	TextDrawBackgroundColour(slot_machine_text_draw[8], BLACK_PLUS);
	TextDrawFont(slot_machine_text_draw[8], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(slot_machine_text_draw[8], 0.500000, 3.299999);
	TextDrawColour(slot_machine_text_draw[8], 0x00000000);
	TextDrawSetOutline(slot_machine_text_draw[8], 0);
	TextDrawSetProportional(slot_machine_text_draw[8], true);
	TextDrawUseBox(slot_machine_text_draw[8], true);
	TextDrawBoxColour(slot_machine_text_draw[8], BLACK_PLUS);
	TextDrawTextSize(slot_machine_text_draw[8], 410.000000, 30.000000);


	slot_machine_text_draw[9] = TextDrawCreate(292.000000, 357.000000, "ROLL");

	TextDrawBackgroundColour(slot_machine_text_draw[9], 255);
	TextDrawFont(slot_machine_text_draw[9], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(slot_machine_text_draw[9], 1.100000, 3.100000);
	TextDrawColour(slot_machine_text_draw[9], -1);
	TextDrawSetOutline(slot_machine_text_draw[9], 0);
	TextDrawSetProportional(slot_machine_text_draw[9], true);
	TextDrawSetShadow(slot_machine_text_draw[9], 1);
	TextDrawSetSelectable(slot_machine_text_draw[9], true);


	slot_machine_text_draw[10] = TextDrawCreate(396.000000, 339.000000, "]");

	TextDrawBackgroundColour(slot_machine_text_draw[10], 255);
	TextDrawFont(slot_machine_text_draw[10], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(slot_machine_text_draw[10], 1.010000, 3.399999);
	TextDrawColour(slot_machine_text_draw[10], -16776961);
	TextDrawSetOutline(slot_machine_text_draw[10], 0);
	TextDrawSetProportional(slot_machine_text_draw[10], true);
	TextDrawSetShadow(slot_machine_text_draw[10], 1);


	slot_machine_text_draw[11] = TextDrawCreate(220.000000, 339.000000, "]");

	TextDrawBackgroundColour(slot_machine_text_draw[11], 255);
	TextDrawFont(slot_machine_text_draw[11], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(slot_machine_text_draw[11], 1.010000, 3.399999);
	TextDrawColour(slot_machine_text_draw[11], -16776961);
	TextDrawSetOutline(slot_machine_text_draw[11], 0);
	TextDrawSetProportional(slot_machine_text_draw[11], true);
	TextDrawSetShadow(slot_machine_text_draw[11], 1);


	return 1;
}


stock ShowSlotMachine(playerid)
{
	new string[50];

	if(!slot_machine_open[playerid])
	{
		format(string, sizeof string, "%s начал(а) игру", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

		new machine = GetNearSlotMachine(playerid);

		if(machine != -1)
			slot_machine_user[machine] = playerid;


		slot_machine_open[playerid] = true;


		TextDrawShowForPlayer(playerid, slot_machine_text_draw[0]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[1]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[2]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[3]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[4]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[5]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[6]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[7]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[8]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[9]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[10]);
		TextDrawShowForPlayer(playerid, slot_machine_text_draw[11]);
		SelectTextDraw(playerid, 0x00FF00FF);


		slot_machine_bet[playerid] = 0;
	}

	return 1;
}


stock HideSlotMachine(playerid)
{
	if(slot_machine_open[playerid])
	{
		if(slot_machine_user[0] == playerid)
			slot_machine_user[0] = NO_SLOT_USER;


		if(slot_machine_user[1] == playerid)
			slot_machine_user[1] = NO_SLOT_USER;


		if(slot_machine_user[2] == playerid)
			slot_machine_user[2] = NO_SLOT_USER;


		if(slot_machine_user[3] == playerid)
			slot_machine_user[3] = NO_SLOT_USER;


		slot_machine_open[playerid] = false;


		TextDrawHideForPlayer(playerid, slot_machine_text_draw[0]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[1]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[2]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[3]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[4]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[5]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[6]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[7]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[8]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[9]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[10]);
		TextDrawHideForPlayer(playerid, slot_machine_text_draw[11]);
		CancelSelectTextDraw(playerid);


		if(slot_machine_bet[playerid] > 0)
		{
			GivePlayerMoneyAC(playerid, slot_machine_bet[playerid]);


			slot_machine_bet[playerid] = 0;
		}
	}

	return 1;
}



static stock GetNearSlotMachine(playerid)
{
	for(new i = 0; i < sizeof slot_machine_pos; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.5, slot_machine_pos[i][0], slot_machine_pos[i][1], slot_machine_pos[i][2]))
			return i;
	}

	return -1;
}



DialogCreate:BetTextDraw(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BetTextDraw,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Ставка:",
		"{FFFFFF}Введите сумму вашей ставки:\n{D94E86}Минимум: 500$, максимум $1000",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BetTextDraw(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(!slot_machine_open[playerid])
		return SendClientMessage(playerid, CGRADD, "Интерфейс игры закрыт, продолжение невозможно!");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BetTextDraw);


	if(slot_machine_bet[playerid] >= 500)
		return SendClientMessage(playerid, CGRADD, "Стачка уже установлена. Нажмите: {FFFFFF}'Roll'");


	new amount;

	amount = strval(inputtext);

	if(amount < 500 || amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 500 - 1000");


	if(player_info[playerid][pd_cash] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	slot_machine_bet[playerid] = amount;


	GivePlayerMoneyAC(playerid, -amount);
	SendClientMessage(
		playerid,
		0x00FF00AA,
		"Ставка в размере $%i принята. Чтобы начать игру. нажмите {FFFFFF}'Roll' ",
		amount
	);
	SendClientMessage(playerid, CYELLOW, "Чтобы получить деньги обратно или забрать выигрыш, нажмите {FFFFFF}'Exit'");
	SendClientMessage(playerid, -1, "Внимание! Проигранная сумма возврату не подлежит.");


	return 1;
}


DialogCreate:BetMap(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BetMap,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Ставка:",
		"{FFFFFF}Введите сумму ставки:\n{D94E86}Минимум: $10000, максимум $500000",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:BetMap(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(!dice_open[playerid])
		return SendClientMessage(playerid, CGRADD, "Интерфейс игры закрыт, продолжение невозможно!");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BetMap);


	new amount;

	amount = strval(inputtext);

	if(amount < dice_bank)
		return SendClientMessage(playerid, CGRADD, "Нельзя установить менее $%i", dice_bank);


	if(amount < 10000 || amount > 500000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 10000 - 500000");


	if(player_info[playerid][pd_cash] < strval(inputtext))
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	SendClientMessage(playerid, 0x00FF00AA, "Ставка принята. Чтобы начать игру. нажмите {FFFFFF}'Dice' ");
	SendClientMessage(playerid, -1, "Внимание! Проигранная сумма возврату не подлежит.");
	GivePlayerMoneyAC(playerid, -amount);


	dice_bank += amount;

	format(string, sizeof string, "Столик: {FFFFFF}#1\n{D6FF33}Ставка: $%i\nБанк: %i", amount, dice_bank);
	Update3DText(misc_labels[82], 0x00FF40AA, string);


	slot_bet_done[playerid] = true;


	return 1;
}



CMD:coin(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_cash] <= 0)
		return SendClientMessage(playerid, CGRADD, "У вас нет монетки.");


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	new coin_side = random(4);

	if(coin_side < 2)
	{
		format(string, sizeof string, "%s бросил(а) монетку, выпал орел", PlayerName(playerid));
		SendProximityMessage(5.0, playerid, string, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA);
		SetPlayerChatBubble(playerid, "выпал орел", CPURPLE, 20.0, 10000);
	}
	else
	{
		format(string, sizeof string, "%s бросил(а) монетку, выпала решка", PlayerName(playerid));
		SendProximityMessage(5.0, playerid, string, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA);
		SetPlayerChatBubble(playerid, "выпала решка", CPURPLE, 20.0, 10000);
	}


	flood_delay[playerid] = gettime() + 5;


	return 1;
}


CMD:newdice(playerid, const params[])
{
	new string[160];

	if(dice_bet_done[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы уже кидали кости");


	if(!slot_bet_done[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы не сделали ставку");


	new dice = random(12) + 1;

	format(
		string,
		sizeof string,
		"{F52075}%s бросил(а) игральные кости на стол, выпало {FFFFFF}%i {F52075}очков из {FFFFFF}12",
		PlayerName(playerid),
		dice
	);
	SendProximityMessage(5.0, playerid, string, 0xFF0080AA, 0xFF0080AA, 0xFF0080AA, 0xFF0080AA, 0xFF0080AA);
	format(string, sizeof string, "бросил(а) игральные кости на стол, выпало %i очков из 12", dice);
	SetPlayerChatBubble(playerid, string, CPURPLE, 20.0, 10000);
	ApplyAnimation(playerid, "CASINO", "Roulette_bet", 4.1, false, false, false, false, 0, SYNC_ALL);


	dice_bet_done[playerid] = true;


	return 1;
}
