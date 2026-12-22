/*
	SRL - activity/casino
	Казино: однорукий бандит и кости
*/
#if defined _srl_activity_casino_included
	#endinput
#endif
#define _srl_activity_casino_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_HasDice[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_HasDice[playerid] = false;
	return 1;
}

// ----- данные модуля -----
new Text:g_SlotMachineTextDraw[12];
//new PlayerDice = 0;
new g_DiceBank = 0;

static const Float:s_SlotMachinePos[][3] =
{
	{1963.7969,998.3613,992.4745},
	{1961.3652,1042.8125,992.4688},
	{1963.8179,1037.1244,992.4745},
	{1961.3245,992.5911,992.4688}
};

// номер автомата рядом с игроком или -1
static stock GetNearSlotMachine(playerid)
{
	for(new i = 0; i < sizeof(s_SlotMachinePos); i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.5, s_SlotMachinePos[i][0], s_SlotMachinePos[i][1], s_SlotMachinePos[i][2])) return i;
	}
	return -1;
}

// ----- события -----
hook OnPlayerSecond(playerid)
{
	if(g_SlotMachineOpen[playerid]) return 1;
	new machine = GetNearSlotMachine(playerid);
	if(machine != -1 && g_SlotMachineUser[machine] == NO_SLOT_USER) GameTextForPlayer(playerid, "~g~PRESS ~k~~SNEAK_ABOUT~", 1500, GAME_TEXT_SUBTITLE);
	return 1;
}

hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MainPickup[3])
	{
		if(s_HasDice[playerid]) return SendClientMessage(playerid, CGRADD,"У вас уже есть игральные кости {FFFFFF}(/dice)");
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		s_HasDice[playerid] = true;
		SendClientMessage(playerid, CBLUEE,"Вам выдали игральные кости.");
		return true;
	}
	else if(pickupid == g_MainPickup[50])
	{
		Dialog_Message(playerid, "{30C3F0}Правила игры:", "\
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
			- Чтобы получить выигранные средства, просто нажмите 'Exit'", BUTTON_CANCEL);
		g_PickupDelay[playerid] = gettime() + 5;
		return true;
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
			if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return (SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень"), Y_HOOKS_BREAK_RETURN_1);
			if(g_SlotMachineUser[machine] != NO_SLOT_USER) return (SendClientMessage(playerid, CGRADD, "Автомат занят в данный момент!"), Y_HOOKS_BREAK_RETURN_1);
			ApplyAnimation(playerid,"CRIB","CRIB_Use_Switch",4.0,false,false,false,false,0,SYNC_ALL);
			ShowSlotMachine(playerid);
		}
		//----------------------
		/*	if(IsPlayerInRangeOfPoint(playerid, 1.75, 1960.3164, 1011.7056, 992.4688))
		{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendMe(playerid, CGRADD, "Вам необходим 3 уровень");
		ShowDice(playerid);
		}*/
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	HideSlotMachine(playerid);
	// HideDice(playerid);
	CancelSelectTextDraw(playerid);
	return 1;
}

hook OnGameModeExit()
{
	/*TextDrawDestroy(DiceText[0]);
    TextDrawDestroy(DiceText[1]);
    TextDrawDestroy(DiceText[2]);*/
	TextDrawDestroy(g_SlotMachineTextDraw[0]);
	TextDrawDestroy(g_SlotMachineTextDraw[1]);
	TextDrawDestroy(g_SlotMachineTextDraw[2]);
	TextDrawDestroy(g_SlotMachineTextDraw[3]);
	TextDrawDestroy(g_SlotMachineTextDraw[4]);
	TextDrawDestroy(g_SlotMachineTextDraw[5]);
	TextDrawDestroy(g_SlotMachineTextDraw[6]);
	TextDrawDestroy(g_SlotMachineTextDraw[7]);
	TextDrawDestroy(g_SlotMachineTextDraw[8]);
	TextDrawDestroy(g_SlotMachineTextDraw[9]);
	TextDrawDestroy(g_SlotMachineTextDraw[10]);
	TextDrawDestroy(g_SlotMachineTextDraw[11]);
	return 1;
}

DialogCreate:BetTextDraw(playerid)
{
	return Dialog_Open(playerid, Dialog:BetTextDraw, DIALOG_STYLE_INPUT, "{30C3F0}Ставка:",
		"{FFFFFF}Введите сумму вашей ставки:\n{D94E86}Минимум: 500$, максимум $1000",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BetTextDraw(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!g_SlotMachineOpen[playerid]) return SendClientMessage(playerid,CGRADD,"Интерфейс игры закрыт, продолжение невозможно!");
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BetTextDraw);
	if(g_SlotMachineBet[playerid] >= 500) return SendClientMessage(playerid,CGRADD,"Стачка уже установлена. Нажмите: {FFFFFF}'Roll'");
	new amount;
	amount = strval(inputtext);
	if(amount < 500 || amount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 500 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < amount) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
	g_SlotMachineBet[playerid] = amount;
	GivePlayerMoneyAC(playerid, -amount);
	SendClientMessage(playerid,0x00FF00AA,"Ставка в размере $%i принята. Чтобы начать игру. нажмите {FFFFFF}'Roll' ",amount);
	SendClientMessage(playerid,CYELLOW,"Чтобы получить деньги обратно или забрать выигрыш, нажмите {FFFFFF}'Exit'");
	SendClientMessage(playerid,-1,"Внимание! Проигранная сумма возврату не подлежит.");
	return true;
}

DialogCreate:BetMap(playerid)
{
	return Dialog_Open(playerid, Dialog:BetMap, DIALOG_STYLE_INPUT, "{30C3F0}Ставка:",
		"{FFFFFF}Введите сумму ставки:\n{D94E86}Минимум: $10000, максимум $500000",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:BetMap(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!g_DiceOpen[playerid]) return SendClientMessage(playerid,CGRADD,"Интерфейс игры закрыт, продолжение невозможно!");
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BetMap);
	new amount;
	amount = strval(inputtext);
	if(amount < g_DiceBank) return SendClientMessage(playerid, CGRADD, "Нельзя установить менее $%i",g_DiceBank);
	if(amount < 10000 || amount > 500000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 10000 - 500000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < strval(inputtext)) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
	SendClientMessage(playerid,0x00FF00AA,"Ставка принята. Чтобы начать игру. нажмите {FFFFFF}'Dice' ");
	SendClientMessage(playerid,-1,"Внимание! Проигранная сумма возврату не подлежит.");
	GivePlayerMoneyAC(playerid, -amount);
	g_DiceBank+=amount;
	format(string,sizeof(string),"Столик: {FFFFFF}#1\n{D6FF33}Ставка: $%i\nБанк: %i",amount,g_DiceBank);
	Update3DText(g_MiscLabels[82], 0x00FF40AA, string);
	g_SlotBetDone[playerid] = true;
	return true;
}

CMD:coin(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] <= 0) return SendClientMessage(playerid, CGRADD, "У вас нет монетки.");
	if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	new coinSide = random(4);
	if(coinSide < 2)
	{
		format(string, sizeof(string), "%s бросил(а) монетку, выпал орел",PLAYER_NAME(playerid));
		SendProximityMessage(5.0, playerid, string, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA);
		SetPlayerChatBubble(playerid,"выпал орел",CPURPLE,20.0,10000);
	}
	else
	{
		format(string, sizeof(string), "%s бросил(а) монетку, выпала решка",PLAYER_NAME(playerid));
		SendProximityMessage(5.0, playerid, string, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA, 0x8080C0AA);
		SetPlayerChatBubble(playerid,"выпала решка",CPURPLE,20.0,10000);
	}
	g_FloodDelay[playerid] = gettime() + 5;
	return true;
}

CMD:newdice(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_DiceBetDone[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже кидали кости");
	if(!g_SlotBetDone[playerid]) return SendClientMessage(playerid, CGRADD, "Вы не сделали ставку");
	new dice = random(12)+1;
	format(string, sizeof(string), "{F52075}%s бросил(а) игральные кости на стол, выпало {FFFFFF}%i {F52075}очков из {FFFFFF}12",PLAYER_NAME(playerid),dice);
	SendProximityMessage(5.0, playerid, string, 0xFF0080AA,0xFF0080AA,0xFF0080AA,0xFF0080AA,0xFF0080AA);
	format(string,sizeof(string), "бросил(а) игральные кости на стол, выпало %i очков из 12",dice);
	SetPlayerChatBubble(playerid,string,CPURPLE,20.0,10000);
	ApplyAnimation( playerid, "CASINO", "Roulette_bet", 4.1, false, false, false, false, 0 ,SYNC_ALL);// Бросить кости
	g_DiceBetDone[playerid] = true;
	return true;
}

/*stock AudioMess(id,rad,str[])
{
	new Float:px,Float:py,Float:pz;
	GetPlayerPos(id,px,py,pz);
	new stream[256];
	format(stream,sizeof(stream),"http://translate.google.kg/translate_tts?ie=UTF-8&q=%s&tl=ru&prev=input",str);
	for(new i=0; i != MAX_PLAYERS; i++)
	{
			if(IsPlayerInRangeOfPoint(i,rad,px,py,pz) && GetPlayerVirtualWorld(id) == GetPlayerVirtualWorld(i))
			{
				PlayAudioStreamForPlayer(i,stream);
			}
	}
	return true;
}*/

/*if(clickedid == DiceText[1]) { callcmd::newdice(playerid, ""); }
if(clickedid == DiceText[2])
{
if(g_SlotBetDone[playerid]) return SendMe(playerid, CGRADD, "Вы уже сделали ставку");
Dialog_Open(playerid, Dialog:BetMap,DIALOG_STYLE_INPUT,"{30C3F0}Ставка:", "{FFFFFF}Введите сумму ставки:\n{D94E86}Минимум: $10000, максимум $500000",Ok,Cancel);
}*/
//Public 47
hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_IsLoggedIn[playerid] == false) return true;
#if defined SRL_DEBUG_CALLBACKS // audit perf: per-event console output only in debug builds
	printf("OnPlayerClickTextDraw Name: %s",PLAYER_NAME(playerid));
#endif
	if(clickedid == INVALID_TEXT_DRAW)
	{
		HideSlotMachine(playerid);
	}
	//-------------------------
	if(clickedid == g_SlotMachineTextDraw[7]) //exit
	{
		HideSlotMachine(playerid);
	}
	if(clickedid == g_SlotMachineTextDraw[9])
	{
		if(g_SlotMachineBet[playerid] > 1000) return SendClientMessage(playerid,CGRADD,"Продолжение невозможно! Забирайте деньги: {FFFFFF}EXIT");
		if(g_SlotMachineOpen[playerid] && g_SlotMachineBet[playerid] < 500) return Dialog_Show(playerid, Dialog:BetTextDraw);
		if(g_SlotMachineBet[playerid] >= 500)
		{
			new firstReel = random(5);
			new secondReel = random(5);
			new thirdReel = random(5);
			switch(firstReel)
			{
				case 0:
					{
						TextDrawSetString(g_SlotMachineTextDraw[4], "~b~]");

					}
				case 1:
					{
						TextDrawSetString(g_SlotMachineTextDraw[4], "~g~]");
					}
				case 2:
					{
						TextDrawSetString(g_SlotMachineTextDraw[4], "~p~]");
					}
				case 3:
					{
						TextDrawSetString(g_SlotMachineTextDraw[4], "~y~]");
					}
				case 4:
					{
						TextDrawSetString(g_SlotMachineTextDraw[4], "~r~]");
					}
			}
			switch(secondReel)
			{
				case 0:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~b~]");

					}
				case 1:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~g~]");
					}
				case 2:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~p~]");
					}
				case 3:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~y~]");
					}
				case 4:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~r~]");
					}
			}
			switch(thirdReel)
			{
				case 0:
					{
						TextDrawSetString(g_SlotMachineTextDraw[6], "~b~]");

					}
				case 1:
					{
						TextDrawSetString(g_SlotMachineTextDraw[6], "~g~]");
					}
				case 2:
					{
						TextDrawSetString(g_SlotMachineTextDraw[6], "~p~]");
					}
				case 3:
					{
						TextDrawSetString(g_SlotMachineTextDraw[6], "~y~]");
					}
				case 4:
					{
						TextDrawSetString(g_SlotMachineTextDraw[5], "~r~]");
					}
			}
			if(firstReel == 4 && secondReel == 4 && thirdReel == 4)
			{
				g_SlotMachineBet[playerid] += 2000;
				SendClientMessage(playerid,0x00FF00AA,"Поздравляем с супер выигрышем!");
				SendClientMessage(playerid,0x00FF00AA,"Выигрыш: $%i",g_SlotMachineBet[playerid]);
				PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
				SendClientMessage(playerid,CYELLOW,"Для снятия денег со ставки, нажмите {FFFFFF}'Exit'");
				SetPlayerChatBubble(playerid,"Выиграл(а) cупер приз!",CGREEN,20.0,10000);
				return true;
			}
			if(firstReel == secondReel && secondReel == thirdReel)
			{
				SendClientMessage(playerid,CGRADD,"К сожалению, вы ничего не выиграли!");
				PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
				switch(g_BusinessInfo[4][E_BUSINESS_MAFIA])
				{
					case 6:  g_MafiaBank[1] +=g_SlotMachineBet[playerid];
					case 14:  g_MafiaBank[2] +=g_SlotMachineBet[playerid];
					case 5:  g_MafiaBank[0] +=g_SlotMachineBet[playerid];
				}
				g_SlotMachineBet[playerid] = 0;
				return true;
			}
			if(firstReel != secondReel && secondReel == thirdReel)
			{
				g_SlotMachineBet[playerid] += 1000;
				SendClientMessage(playerid,CBLUEE,"Поздравляем с выигрышем!");
				PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
				SetPlayerChatBubble(playerid,"Выиграл(а)",CGREEN,20.0,10000);
				SendClientMessage(playerid,0x00FF00AA,"Выигрыш: $%i",g_SlotMachineBet[playerid]);
			}
			if(firstReel != secondReel && secondReel != thirdReel)
			{
				SendClientMessage(playerid,CGRADD,"К сожалению, вы ничего не выиграли!");
				PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
				switch(g_BusinessInfo[4][E_BUSINESS_MAFIA])
				{
					case 6:  g_MafiaBank[1] +=g_SlotMachineBet[playerid];
					case 14:  g_MafiaBank[2] +=g_SlotMachineBet[playerid];
					case 5:  g_MafiaBank[0] +=g_SlotMachineBet[playerid];
				}
				g_SlotMachineBet[playerid] = 0;
				return true;
			}
			if(firstReel == secondReel && secondReel != thirdReel)
			{
				g_SlotMachineBet[playerid] += 1000;
				SendClientMessage(playerid,CBLUEE,"Поздравляем с выигрышем!");
				PlayerPlaySound(playerid, 43001, 0.0, 0.0, 0.0);
				SetPlayerChatBubble(playerid,"Выиграл(а) Супер приз!",CGREEN,20.0,10000);
				SendClientMessage(playerid,0x00FF00AA,"Выигрыш: $%i",g_SlotMachineBet[playerid]);
			}
			SendClientMessage(playerid,CYELLOW,"Для снятия денег со ставки, нажмите {FFFFFF}'Exit'");
		}
		return true;
	}
	return true;
}

hook OnSpawnReset(playerid)
{
	HideSlotMachine(playerid);
	return 1;
}

/*stock LoadDiceGame()
{
	DiceText[0] = TextDrawCreate(241.000000, 357.000000, ".");
	TextDrawBackgroundColour(DiceText[0], BLACK_PLUS);
	TextDrawFont(DiceText[0], 1);
	TextDrawLetterSize(DiceText[0], 0.500000, 3.299999);
	TextDrawColour(DiceText[0], 0x00000000);
	TextDrawSetOutline(DiceText[0], 0);
	TextDrawSetProportional(DiceText[0], 1);
	TextDrawUseBox(DiceText[0], 1);
	TextDrawBoxColour(DiceText[0], BLACK_PLUS);
	TextDrawTextSize(DiceText[0], 410.000000, 30.000000);

	DiceText[1] = TextDrawCreate(255.000000, 357.000000, "DICE");
	TextDrawBackgroundColour(DiceText[1], 255);
	TextDrawFont(DiceText[1], 3);
	TextDrawLetterSize(DiceText[1], 1.000000, 3.000000);
	TextDrawColour(DiceText[1], CBLUEE);
	TextDrawSetOutline(DiceText[1], 0);
	TextDrawSetProportional(DiceText[1], 1);
	TextDrawSetShadow(DiceText[1], 1);
	TextDrawSetSelectable(DiceText[1], 1);

	DiceText[2] = TextDrawCreate(340.000000, 357.000000, "BET");
	TextDrawBackgroundColour(DiceText[2], 255);
	TextDrawFont(DiceText[2], 3);
	TextDrawLetterSize(DiceText[2], 1.000000, 3.000000);
	TextDrawColour(DiceText[2], CYELLOW);
	TextDrawSetOutline(DiceText[2], 0);
	TextDrawSetProportional(DiceText[2], 1);
	TextDrawSetShadow(DiceText[2], 1);
	TextDrawSetSelectable(DiceText[2], 1);
	return true;
}*/
stock LoadSlotMachines()
{

	g_MainPickup[50] = CreateDynamicPickup(1239, 23, 1964.4067, 1001.4101, 992.4688, 0); //помощь
	CreateDynamicObject(2640, 1964.651977,998.287902,992.765258, 2.599999,0.000000,-101.600006);
	CreateDynamicObject(2640, 1962.036743,992.134155,992.738769, -0.600000,0.000000,-124.000015);//2
	CreateDynamicObject(2640, 1964.734985,1037.402587,992.622741, 0.099999,-0.600000,-79.799964);//3
	CreateDynamicObject(2640, 1962.027221,1043.450927,992.648132, -0.099999,-0.499999,-56.999996);//4
	//CreateDynamicObject(2640, 1137.613769,-11.350350,1000.489135, 0.000000,0.000000,178.399993);
	//CreateDynamicObject(2818, 1138.048339,-11.104951,999.700012, 0.599999,1.000000,88.799980);

	g_SlotMachineTextDraw[0] = TextDrawCreate(138.000000, 181.000000, ".");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[0], BACKGROUND_COLOR);
	TextDrawFont(g_SlotMachineTextDraw[0], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(g_SlotMachineTextDraw[0], 0.500000, 14.000000);
	TextDrawColour(g_SlotMachineTextDraw[0], 255);
	TextDrawSetOutline(g_SlotMachineTextDraw[0], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[0], true);
	TextDrawUseBox(g_SlotMachineTextDraw[0], true);
	TextDrawBoxColour(g_SlotMachineTextDraw[0], BACKGROUND_COLOR);
	TextDrawTextSize(g_SlotMachineTextDraw[0], 528.000000, 68.000000);

	g_SlotMachineTextDraw[1] = TextDrawCreate(138.000000, 160.000000, "Slot Machine");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[1], BACKGROUND_COLOR);
	TextDrawFont(g_SlotMachineTextDraw[1], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(g_SlotMachineTextDraw[1], 0.549999, 1.700000);
	TextDrawColour(g_SlotMachineTextDraw[1], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[1], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[1], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[1], 1);
	TextDrawUseBox(g_SlotMachineTextDraw[1], true);
	TextDrawBoxColour(g_SlotMachineTextDraw[1], BACKGROUND_COLOR);
	TextDrawTextSize(g_SlotMachineTextDraw[1], 262.000000, 0.000000);

	g_SlotMachineTextDraw[2] = TextDrawCreate(191.000000, 206.000000, ".");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[2], FIELD_BACKGROUND);
	TextDrawFont(g_SlotMachineTextDraw[2], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(g_SlotMachineTextDraw[2], 0.500000, 8.000000);
	TextDrawColour(g_SlotMachineTextDraw[2], FIELD_BACKGROUND);
	TextDrawSetOutline(g_SlotMachineTextDraw[2], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[2], true);
	TextDrawUseBox(g_SlotMachineTextDraw[2], true);
	TextDrawBoxColour(g_SlotMachineTextDraw[2], FIELD_BACKGROUND);
	TextDrawTextSize(g_SlotMachineTextDraw[2], 474.000000, 0.000000);

	g_SlotMachineTextDraw[4] = TextDrawCreate(227.000000, 213.000000, "]");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[4], 255);
	TextDrawFont(g_SlotMachineTextDraw[4], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SlotMachineTextDraw[4], 1.760000, 6.399999);
	TextDrawColour(g_SlotMachineTextDraw[4], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[4], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[4], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[4], 1);

	g_SlotMachineTextDraw[5] = TextDrawCreate(307.000000, 213.000000, "]");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[5], 255);
	TextDrawFont(g_SlotMachineTextDraw[5], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SlotMachineTextDraw[5], 1.760000, 6.399999);
	TextDrawColour(g_SlotMachineTextDraw[5], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[5], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[5], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[5], 1);

	g_SlotMachineTextDraw[6] = TextDrawCreate(397.000000, 213.000000, "]");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[6], 255);
	TextDrawFont(g_SlotMachineTextDraw[6], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SlotMachineTextDraw[6], 1.760000, 6.399999);
	TextDrawColour(g_SlotMachineTextDraw[6], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[6], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[6], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[6], 1);

	g_SlotMachineTextDraw[3] = TextDrawCreate(476.000000, 314.000000, ".");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[3], BACKGROUND_COLOR);
	TextDrawFont(g_SlotMachineTextDraw[3], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(g_SlotMachineTextDraw[3], 0.680000, 2.300001);
	TextDrawColour(g_SlotMachineTextDraw[3], 0x00000000);
	TextDrawSetOutline(g_SlotMachineTextDraw[3], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[3], true);
	TextDrawUseBox(g_SlotMachineTextDraw[3], true);
	TextDrawBoxColour(g_SlotMachineTextDraw[3], BACKGROUND_COLOR);
	TextDrawTextSize(g_SlotMachineTextDraw[3], 528.000000, -40.000000);

	g_SlotMachineTextDraw[7] = TextDrawCreate(486.000000, 317.000000, "EXIT");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[7], 255);
	TextDrawFont(g_SlotMachineTextDraw[7], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(g_SlotMachineTextDraw[7], 0.509999, 1.300000);
	TextDrawColour(g_SlotMachineTextDraw[7], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[7], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[7], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[7], 1);
	TextDrawSetSelectable(g_SlotMachineTextDraw[7], true);

	g_SlotMachineTextDraw[8] = TextDrawCreate(241.000000, 357.000000, ".");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[8], BLACK_PLUS);
	TextDrawFont(g_SlotMachineTextDraw[8], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(g_SlotMachineTextDraw[8], 0.500000, 3.299999);
	TextDrawColour(g_SlotMachineTextDraw[8], 0x00000000);
	TextDrawSetOutline(g_SlotMachineTextDraw[8], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[8], true);
	TextDrawUseBox(g_SlotMachineTextDraw[8], true);
	TextDrawBoxColour(g_SlotMachineTextDraw[8], BLACK_PLUS);
	TextDrawTextSize(g_SlotMachineTextDraw[8], 410.000000, 30.000000);

	g_SlotMachineTextDraw[9] = TextDrawCreate(292.000000, 357.000000, "ROLL");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[9], 255);
	TextDrawFont(g_SlotMachineTextDraw[9], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(g_SlotMachineTextDraw[9], 1.100000, 3.100000);
	TextDrawColour(g_SlotMachineTextDraw[9], -1);
	TextDrawSetOutline(g_SlotMachineTextDraw[9], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[9], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[9], 1);
	TextDrawSetSelectable(g_SlotMachineTextDraw[9], true);

	g_SlotMachineTextDraw[10] = TextDrawCreate(396.000000, 339.000000, "]");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[10], 255);
	TextDrawFont(g_SlotMachineTextDraw[10], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SlotMachineTextDraw[10], 1.010000, 3.399999);
	TextDrawColour(g_SlotMachineTextDraw[10], -16776961);
	TextDrawSetOutline(g_SlotMachineTextDraw[10], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[10], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[10], 1);

	g_SlotMachineTextDraw[11] = TextDrawCreate(220.000000, 339.000000, "]");
	TextDrawBackgroundColour(g_SlotMachineTextDraw[11], 255);
	TextDrawFont(g_SlotMachineTextDraw[11], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SlotMachineTextDraw[11], 1.010000, 3.399999);
	TextDrawColour(g_SlotMachineTextDraw[11], -16776961);
	TextDrawSetOutline(g_SlotMachineTextDraw[11], 0);
	TextDrawSetProportional(g_SlotMachineTextDraw[11], true);
	TextDrawSetShadow(g_SlotMachineTextDraw[11], 1);
	return 1;
}

//------------------------------------------------- ФУНКЦИИ --------------------
/*stock ShowDice(playerid)
{
	if(PlayerDice > 2) return SendMe(playerid, CGRADD,"За данным столом достаточно игроков");
	new string[50];
	if(!g_DiceOpen[playerid])
	{
	    g_SlotBetDone[playerid] = false;
	    g_DiceBetDone[playerid] = false;
	    PlayerDice ++;
	    format(string, sizeof(string), "%s присоеделился к игре", GN(playerid));
		SendProximityMessage(20.0, playerid, string,CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		SendMe(playerid, CBLUEE,"Вы присоеденились к игре");
		SendMe(playerid, CYELLOW,"Для того, чтобы бросить кости, нажмите 'Dice'. Кнопка 'Bet' - установить ставку");
		SendMe(playerid, -1,"Чтобы выйти из игры, нажмите 'ESC'");
		g_DiceOpen[playerid] = true;
		TextDrawShowForPlayer(playerid, DiceText[0]);
		TextDrawShowForPlayer(playerid, DiceText[1]);
		TextDrawShowForPlayer(playerid, DiceText[2]);
		SelectTextDraw(playerid, -1);
	}
	return true;
}
stock HideDice(playerid)
{
    if(g_DiceOpen[playerid])
	{
	    if(PlayerDice == 1 && g_SlotBetDone[playerid])
	    {
	    g_DiceBank = 0;
		Update3DText(g_MiscLabels[82], 0x00FF40AA, "Столик: {FFFFFF}#1\n{D6FF33}Ставка: Не установлена");
		}
		if(PlayerDice > 0) { PlayerDice -=1; }
		TextDrawHideForPlayer(playerid, DiceText[0]);
		TextDrawHideForPlayer(playerid, DiceText[1]);
		TextDrawHideForPlayer(playerid, DiceText[2]);
		CancelSelectTextDraw(playerid);
  		g_SlotBetDone[playerid] = false;
	    g_DiceBetDone[playerid] = false;
	    g_DiceOpen[playerid] = false;
	}
	return true;
}*/
stock ShowSlotMachine(playerid)
{
	new string[50];
	if(!g_SlotMachineOpen[playerid])
	{
		format(string, sizeof(string), "%s начал(а) игру", PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string,CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		new machine = GetNearSlotMachine(playerid);
		if(machine != -1) g_SlotMachineUser[machine] = playerid;
		g_SlotMachineOpen[playerid] = true;
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[0]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[1]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[2]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[3]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[4]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[5]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[6]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[7]); //click
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[8]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[9]); //click
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[10]);
		TextDrawShowForPlayer(playerid, g_SlotMachineTextDraw[11]);
		SelectTextDraw(playerid, 0x00FF00FF);
		g_SlotMachineBet[playerid] = 0;
	}
	return true;
}

stock HideSlotMachine(playerid)
{
	if(g_SlotMachineOpen[playerid])
	{
		if(g_SlotMachineUser[0] == playerid) { g_SlotMachineUser[0] = NO_SLOT_USER; }
		if(g_SlotMachineUser[1] == playerid) { g_SlotMachineUser[1] = NO_SLOT_USER; }
		if(g_SlotMachineUser[2] == playerid) { g_SlotMachineUser[2] = NO_SLOT_USER; }
		if(g_SlotMachineUser[3] == playerid) { g_SlotMachineUser[3] = NO_SLOT_USER; }
		g_SlotMachineOpen[playerid] = false;
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[0]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[1]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[2]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[3]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[4]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[5]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[6]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[7]);//exit
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[8]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[9]);//roll
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[10]);
		TextDrawHideForPlayer(playerid, g_SlotMachineTextDraw[11]);
		CancelSelectTextDraw(playerid);
		if(g_SlotMachineBet[playerid] > 0)
		{
			GivePlayerMoneyAC(playerid, g_SlotMachineBet[playerid]);
			g_SlotMachineBet[playerid] = 0;

		}
	}
	return true;
}
