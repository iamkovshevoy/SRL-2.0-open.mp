/*
	SRL - activity/martialarts
	Спортзал: стили боя и спарринги
*/
#if defined _srl_activity_martialarts_included
	#endinput
#endif
#define _srl_activity_martialarts_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];
	if(pickupid == g_GymPickup[2])
	{
		SetPlayerPosAC(playerid,2329.4336,-1664.8513,-96.9041);
		SetPlayerFacingAngle(playerid, 354.5814);
		SetPlayerInterior(playerid, 1);
		return true;
	}
	else if(pickupid == g_GymPickup[0])
	{
		SetPlayerInterior(playerid,5);
		SetPlayerPosAC(playerid,771.4412,-2.7885,1000.7279);
		SetPlayerFacingAngle(playerid, 21.2131);
		return true;
	}
	else if(pickupid == g_GymPickup[3])
	{
		if(g_FightRegistered[playerid]) return SendClientMessage(playerid,CGRADD,"Вы записаны на спаринг");
		g_TrainingStarted[playerid] = false;
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2268.0356,-155.5511,35.3203);
		SetPlayerFacingAngle(playerid, 273.5253);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_GymPickup[1])
	{
		if(g_TrainingStarted[playerid])
		{
			if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) { SetPlayerActiveSkin(playerid); }
			else SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
		}
		g_TrainingStarted[playerid] = false;
		g_BoxTraining[playerid] = false;
		g_KongfuTraining[playerid] = false;
		g_KickboxTraining[playerid] = false;
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2227.1162,-1723.1353,13.5533);
		SetPlayerFacingAngle(playerid, 130.5909);
		SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
	}
	else if(pickupid == g_MiscPickup[9])
	{
		Dialog_Message(playerid, "{30C3F0}Подсказка:", "\
			{3EB2F0}Информация:\n{FFFFFF}В зале вы можете выучить различные виды боя.\n\
			Каждый урок стоит разную сумму денег.\n\
			{11F020}1. Бокс - 3000$\n2. Конг Фу - 4000$\n3. Кик Бокс - 5000$\n\
			{FFFFFF}Изучать каждый стиль необходимо несколько уроков.\n\
			После того, как вы выучити определённый стиль,\n\
			Вы сможете его активировать с помощью: /menu - Мой аккаунт - Мои навыки борьбы.\n\
			В данном меню щелкните на стиль, который хотите активировать.\n\
			Подойдите к раздевалке, чтобы купить урок.\n",
			BUTTON_OK);
		return true;
	}
	else if(pickupid == g_FittingRoomPickup)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, "Учавствовать можно со 2 уровня");
		if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
		{
			SendClientMessage(playerid,CORANGE,"Вы не можете учавствовать с предупреждением.");
			SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
			return true;
		}
		if(g_FightPlayerCount  == 1)
		{
			if(g_FightRegistered[playerid]) return Dialog_Show(playerid, Dialog:PickupRegistration);
		}
		if(g_FightPlayerCount >=2) return SendClientMessage(playerid, CGRADD, "Регистрация времнно закрыта. Участники набраны");
		if(g_FightRegistered[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже являетесь участником");
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 10000) return SendClientMessage(playerid, CGRADD, "Вам необходимо иметь 10000 для участия");
		SendClientMessage(playerid, CBLUEE, "Вы успешно были записаны на бой. Следуйте на ринг");
		format(string, sizeof(string), "%s записался на спаринг", PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		GivePlayerMoneyAC(playerid,-10000);
		g_FightRegistered[playerid] = true;
		g_FightPlayerCount += 1;
		format(string,sizeof(string),"{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i",2-g_FightPlayerCount);
		Update3DText(g_MiscLabels[54], 0x008080FF, string);
		return true;
	}
	else if(pickupid == g_MiscPickup[5])
	{
		Dialog_Show(playerid, Dialog:MartialArtsLessons);
		return true;
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_HANDBRAKE  && newkeys & KEY_SECONDARY_ATTACK )
	{
		new string[150];
		if(IsPlayerInRangeOfPoint(playerid, 3.0, 768.5205, -2.8860, 1000.7214))
		{
			if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightB_1")|| IsPlayerPlayingAnimation(playerid, "FightB_2") || IsPlayerPlayingAnimation(playerid, "FightB_3"))
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] >= 10000) return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);
				if(g_BoxTraining[playerid])
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] >= 5000)
					{
						if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] == 5000) { SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился"); }
						if(g_FightHitCount[playerid] >= 1000)
						{
							SendClientMessage(playerid, CGRADD, "Урок закончен, чтобы продолжить начните новый урок.");
							ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
							SetPlayerChatBubble(playerid,"Устал(a)",CPURPLE,20.0,10000);
							g_BoxTraining[playerid] = false;
							return Y_HOOKS_BREAK_RETURN_1;
						}
						SetPlayerFightingStyle (playerid, FIGHT_STYLE_BOXING);
						g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] += 1;
						g_FightHitCount[playerid] +=1;
						GameTextForPlayer(playerid, "BOX = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]*100/10000);
						format(string, sizeof(string), "{239153}BOX = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]*100/10000);
						SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
						return Y_HOOKS_BREAK_RETURN_1;
					}
					g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] += 1;
					g_FightHitCount[playerid] +=1;
					GameTextForPlayer(playerid, "~w~BOX = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]*100/10000);
					format(string, sizeof(string), "{FFFFFF}BOX = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]*100/10000);
					SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				else
				{
					GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
					PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
					ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
			}
		}
		else if(IsPlayerInRangeOfPoint(playerid, 3.0, 761.1723, 11.3122, 1001.1639))
		{
			if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightD_1")|| IsPlayerPlayingAnimation(playerid, "FightD_2") || IsPlayerPlayingAnimation(playerid, "FightD_3"))
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] >= 10000) return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);
				if(g_KickboxTraining[playerid])
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] >= 5000)
					{
						if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] == 5000)  { SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился"); }
						if(g_FightHitCount[playerid] >= 1000)
						{
							SendClientMessage(playerid, CGRADD, "Урок закончен, чтобы продолжить начните новый урок.");
							ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
							SetPlayerChatBubble(playerid,"Устал(a)",CPURPLE,20.0,10000);
							g_KickboxTraining[playerid] = false;
							return Y_HOOKS_BREAK_RETURN_1;
						}
						SetPlayerFightingStyle (playerid, FIGHT_STYLE_KNEEHEAD);
						g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] += 1;
						g_FightHitCount[playerid] +=1;
						GameTextForPlayer(playerid, "KICKBOX = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]*100/10000);
						format(string, sizeof(string), "{239153}KICKBOX = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]*100/10000);
						SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
						return Y_HOOKS_BREAK_RETURN_1;
					}
					g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] += 1;
					g_FightHitCount[playerid] +=1;
					GameTextForPlayer(playerid, "~w~KICKBOX = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]*100/10000);
					format(string, sizeof(string), "{FFFFFF}KICKBOX = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]*100/10000);
					SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				else
				{
					GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
					PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
					ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
			}
		}
		else if(IsPlayerInRangeOfPoint(playerid, 3.0, 769.8723, 14.4393, 1000.6978))
		{
			if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightC_1")|| IsPlayerPlayingAnimation(playerid, "FightC_2") || IsPlayerPlayingAnimation(playerid, "FightC_3"))
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] >= 10000) return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);
				if(g_KongfuTraining[playerid])
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] >= 5000)
					{
						if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] == 5000) { SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился"); }
						if(g_FightHitCount[playerid] >= 1000)
						{
							SendClientMessage(playerid, CGRADD, "Урок закончен, чтобы продолжить начните новый урок.");
							ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
							SetPlayerChatBubble(playerid,"Устал(a)",CPURPLE,20.0,10000);
							return Y_HOOKS_BREAK_RETURN_1;
						}
						g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] += 1;
						g_FightHitCount[playerid] +=1;
						GameTextForPlayer(playerid, "KONG FU = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]*100/10000);
						format(string, sizeof(string), "{239153}KONG FU = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]*100/10000);
						SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
						SetPlayerFightingStyle (playerid, FIGHT_STYLE_KUNGFU);
						g_KongfuTraining[playerid] = false;
						return Y_HOOKS_BREAK_RETURN_1;
					}
					g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] += 1;
					g_FightHitCount[playerid] +=1;
					GameTextForPlayer(playerid, "~w~KONG FU = %i Percent", 1000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]*100/10000);
					format(string, sizeof(string), "{FFFFFF}KONG FU = %i Percent", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]*100/10000);
					SetPlayerChatBubble(playerid,string,CPURPLE,10.0,10000);
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				else
				{
					GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
					PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
					ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,SYNC_ALL);
					return Y_HOOKS_BREAK_RETURN_1;
				}
			}
		}
		BlockPlayerDm(playerid);
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	new string[144];
	if(killerid != INVALID_PLAYER_ID && g_FightRegistered[killerid] && g_FightRegistered[playerid])
	{
		format(string,sizeof(string)," %s победил(а) в спаринге с %s",PLAYER_NAME(killerid),PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string, 0xD2D200AA,0xD2D200AA,0xD2D200AA,0xD2D200AA,0xD2D200AA);
		g_PlayerInfo[killerid][E_PLAYER_CASH]+=20000;
		ShowMoneyChange(killerid, 20000);
		ShowMoneyChange(playerid, -10000);
		g_FightRegistered[playerid] = false;
		g_FightRegistered[killerid] = false;
		Update3DText(g_MiscLabels[54], CWHITE, "Бой не проводится");
		g_FightPlayerCount = 0;
	}
	if(g_FightRegistered[playerid])
	{
		g_FightRegistered[playerid] = false;
		if(g_FightPlayerCount > 0) { g_FightPlayerCount -= 1; }
		format(string,sizeof(string),"{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i",2-g_FightPlayerCount);
		Update3DText(g_MiscLabels[54], 0x008080FF, string);
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	new string[128];
	if(g_FightRegistered[playerid])
	{
		if(g_FightPlayerCount > 0) { g_FightPlayerCount -= 1; }
		format(string,sizeof(string),"{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i",2-g_FightPlayerCount);
		Update3DText(g_MiscLabels[54], 0x008080FF, string);
	}
	return 1;
}

hook OnSpawnForced(playerid)
{
	if(!g_KickboxTraining[playerid]) return 1;
	SetPlayerSkin(playerid,80);
	SpawnPlayerAt(playerid, 758.9451,13.2711,1001.1639, 228.6183, 5);
	return Y_HOOKS_BREAK_RETURN_0;
}

DialogResponse:FightStyles(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::menu(playerid, "");
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]< 10000) return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства еще низок");
				if(g_TrainingStarted[playerid]) return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_BOXING);
				SendClientMessage(playerid, CBLUEE, "Активирован стиль - Бокс");
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE] = 2;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] < 10000) return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства еще низок");
				if(g_TrainingStarted[playerid]) return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_KUNGFU);
				SendClientMessage(playerid, CBLUEE, "Активирован стиль - Конг Фу");
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE] = 3;
				return true;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] < 10000) return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства еще низок");
				if(g_TrainingStarted[playerid]) return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_KNEEHEAD);
				SendClientMessage(playerid, CBLUEE, "Активирован стиль - Кик Бокс");
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE] = 4;
				return true;
			}
		case 3:
			{
				if(g_TrainingStarted[playerid]) return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
				SendClientMessage(playerid, CBLUEE, "Вы активировали стандартный стиль боя");
				g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE] = 1;
				return true;
			}
	}
	return true;
}

DialogCreate:MartialArtsLessons(playerid)
{
	return Dialog_Open(playerid, Dialog:MartialArtsLessons, DIALOG_STYLE_LIST, "{30C3F0}Уроки боевых искусств:",
		"- Начать урок: Бокс\n- Начать урок: Конг Фу\n- Начать урок: Кик Бокс\n{FF6347}- Завершить тренеровку",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:MartialArtsLessons(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)  { g_PickupDelay[playerid] = gettime() + 3; return 1; }
	switch(listitem)
	{
		case 0:
			{
				if(g_BoxTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
				Dialog_Show(playerid, Dialog:LessonStartB);
				return true;
			}
		case 1:
			{
				if(g_KongfuTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
				Dialog_Show(playerid, Dialog:LessonStartC);
			}
		case 2:
			{
				if(g_KickboxTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
				Dialog_Show(playerid, Dialog:LessonStartA);
			}
		case 3:
			{
				if(!g_TrainingStarted[playerid]) return SendClientMessage(playerid, CGRADD, "Вы не начинали ни каких уроков");
				if(g_TrainingStarted[playerid])
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) { SetPlayerActiveSkin(playerid); }
					else SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
				}
				g_BoxTraining[playerid] = false;
				g_TrainingStarted[playerid] = false;
				g_KongfuTraining[playerid] = false;
				g_KickboxTraining[playerid] = false;
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
				SendClientMessage(playerid, CBLUEE,"Вы завершили урок");
			}
	}
	return true;
}

DialogCreate:LessonStartA(playerid)
{
	return Dialog_Open(playerid, Dialog:LessonStartA, DIALOG_STYLE_MSGBOX, "{30C3F0}Начало урока:",
		"Хотите купить урок по кикбоксу за {33FC0F}5000$?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:LessonStartA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 5000) return SendClientMessage(playerid, CGRADD,  MSG_NO_MONEY);
	if(g_KickboxTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
	SetPlayerSkin(playerid,80);
	g_TrainingStarted[playerid] = true;
	g_BoxTraining[playerid] = false;
	g_KongfuTraining[playerid] = false;
	g_KickboxTraining[playerid] = true;
	SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
	g_FightHitCount[playerid] = 0;
	g_FactionBank[8]+=5000;
	GivePlayerMoneyAC(playerid,-5000);
	SendClientMessage(playerid, CBLUEE, "Вы купили урок по кикбоксу за 5000$");
	return true;
}

DialogCreate:LessonStartB(playerid)
{
	return Dialog_Open(playerid, Dialog:LessonStartB, DIALOG_STYLE_MSGBOX, "{30C3F0}Начало урока:",
		"Хотите купить урок по боксу за {33FC0F}3000$?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:LessonStartB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 3000) return SendClientMessage(playerid, CGRADD,  MSG_NO_MONEY);
	if(g_BoxTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
	SetPlayerSkin(playerid,81);
	g_TrainingStarted[playerid] = true;
	g_BoxTraining[playerid] = true;
	g_KongfuTraining[playerid] = false;
	g_KickboxTraining[playerid] = false;
	SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
	g_FightHitCount[playerid] = 0;
	GivePlayerMoneyAC(playerid,-3000);
	g_FactionBank[8]+=3000;
	SendClientMessage(playerid, CBLUEE, "Вы купили урок по боксу за 3000$");
	return true;
}

DialogCreate:LessonStartC(playerid)
{
	return Dialog_Open(playerid, Dialog:LessonStartC, DIALOG_STYLE_MSGBOX, "{30C3F0}Начало урока:",
		"Хотите купить урок по конг фу за {33FC0F}4000$?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:LessonStartC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 4000) return SendClientMessage(playerid, CGRADD,  MSG_NO_MONEY);
	if(g_KongfuTraining[playerid]) return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");
	SetPlayerSkin(playerid,204);
	g_TrainingStarted[playerid] = true;
	g_BoxTraining[playerid] = false;
	g_KongfuTraining[playerid] = true;
	g_KickboxTraining[playerid] = false;
	SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
	g_FightHitCount[playerid] = 0;
	g_FactionBank[8]+=4000;
	GivePlayerMoneyAC(playerid,-4000);
	SendClientMessage(playerid, CBLUEE, "Вы купили урок по конгфу за 4000$");
	return true;
}

CMD:mystyles(playerid, const params[]) // audit pawn.cmd
{
	new style[512];
	new boxSkill;
	new kongfuSkill;
	new kickboxSkill;
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]> 10000) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] = 10000;}
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]> 10000) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] = 10000;}
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]> 10000) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] = 10000;}
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]<= -1) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] = 0;}
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]<= -1) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] = 0;}
	if(g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]<= -1) { g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] = 0;}
	boxSkill = g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]*100/10000;
	kongfuSkill = g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]*100/10000;
	kickboxSkill = g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]*100/10000;
	format(style,sizeof(style), "Бокс: {33CCFF}%i процентов\nКонг фу: {33CCFF}%i процентов\nКик Бокс: {33CCFF}%i процентов\n{25E01B}Стандартный: {33CCFF}100 процентов",
		boxSkill,kongfuSkill,kickboxSkill);
	Dialog_Open(playerid, Dialog:FightStyles, DIALOG_STYLE_LIST, "{30C3F0}Навыки владения стилями боя:", style, "Выбрать", BUTTON_BACK);
	return true;
}
