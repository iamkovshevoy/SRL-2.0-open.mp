#if defined _srl_activity_martialarts_included
	#endinput
#endif
#define _srl_activity_martialarts_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];

	if(pickupid == gym_pickup[2])
	{
		SetPlayerPosAC(playerid, 2329.4336, -1664.8513, -96.9041);
		SetPlayerFacingAngle(playerid, 354.5814);
		SetPlayerInterior(playerid, 1);

		return 1;
	}

	else if(pickupid == gym_pickup[0])
	{
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 771.4412, -2.7885, 1000.7279);
		SetPlayerFacingAngle(playerid, 21.2131);

		return 1;
	}

	else if(pickupid == gym_pickup[3])
	{
		if(fight_registered[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы записаны на спаринг");


		training_started[playerid] = false;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -2268.0356, -155.5511, 35.3203);
		SetPlayerFacingAngle(playerid, 273.5253);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == gym_pickup[1])
	{
		if(training_started[playerid])
		{
			if(player_info[playerid][pd_faction] == F_NONE)
				SetPlayerActiveSkin(playerid);
			else
				SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
		}


		training_started[playerid] = false;
		box_training[playerid] = false;
		kongfu_training[playerid] = false;
		kickbox_training[playerid] = false;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2227.1162, -1723.1353, 13.5533);
		SetPlayerFacingAngle(playerid, 130.5909);
		SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
	}

	else if(pickupid == misc_pickup[9])
	{
		Dialog_Message(
			playerid,
			"{30C3F0}Подсказка:",
			"\
			{3EB2F0}Информация:\n{FFFFFF}В зале вы можете выучить различные виды боя.\n\
			Каждый урок стоит разную сумму денег.\n\
			{11F020}1. Бокс - 3000$\n2. Конг Фу - 4000$\n3. Кик Бокс - 5000$\n\
			{FFFFFF}Изучать каждый стиль необходимо несколько уроков.\n\
			После того, как вы выучити определённый стиль,\n\
			Вы сможете его активировать с помощью: /menu - Мой аккаунт - Мои навыки борьбы.\n\
			В данном меню щелкните на стиль, который хотите активировать.\n\
			Подойдите к раздевалке, чтобы купить урок.\n",
			BUTTON_OK
		);

		return 1;
	}

	else if(pickupid == fitting_room_pickup)
	{
		if(player_info[playerid][pd_level] < 2)
			return SendClientMessage(playerid, CGRADD, "Учавствовать можно со 2 уровня");


		if(player_info[playerid][pd_warns] >= 1)
		{
			SendClientMessage(playerid, CORANGE, "Вы не можете учавствовать с предупреждением.");
			SendClientMessage(
				playerid,
				CORANGE,
				"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт"
			);

			return 1;
		}


		if(fight_player_count == 1)
		{
			if(fight_registered[playerid])
				return Dialog_Show(playerid, Dialog:PickupRegistration);
		}


		if(fight_player_count >= 2)
			return SendClientMessage(playerid, CGRADD, "Регистрация времнно закрыта. Участники набраны");


		if(fight_registered[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже являетесь участником");


		if(player_info[playerid][pd_cash] < 10000)
			return SendClientMessage(playerid, CGRADD, "Вам необходимо иметь 10000 для участия");


		SendClientMessage(playerid, CBLUEE, "Вы успешно были записаны на бой. Следуйте на ринг");
		format(string, sizeof string, "%s записался на спаринг", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		GivePlayerMoneyAC(playerid, -10000);


		fight_registered[playerid] = true;
		fight_player_count += 1;

		format(string, sizeof string, "{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i", 2 - fight_player_count);
		Update3DText(misc_labels[54], 0x008080FF, string);


		return 1;
	}

	else if(pickupid == misc_pickup[5])
	{
		Dialog_Show(playerid, Dialog:MartialArtsLessons);

		return 1;
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_HANDBRAKE)
	{
		if(newkeys & KEY_SECONDARY_ATTACK)
		{
			new string[150];

			if(IsPlayerInRangeOfPoint(playerid, 3.0, 768.5205, -2.8860, 1000.7214))
			{
				if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightB_1") || IsPlayerPlayingAnimation(playerid, "FightB_2") || IsPlayerPlayingAnimation(playerid, "FightB_3"))
				{
					if(player_info[playerid][pd_fight_skill][0] >= 10000)
						return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);


					if(box_training[playerid])
					{
						if(player_info[playerid][pd_fight_skill][0] >= 5000)
						{
							if(player_info[playerid][pd_fight_skill][0] == 5000)
								SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился");


							if(fight_hit_count[playerid] >= 1000)
							{
								SendClientMessage(
									playerid,
									CGRADD,
									"Урок закончен, чтобы продолжить начните новый урок."
								);
								ApplyAnimation(
									playerid,
									"FAT",
									"IDLE_tired",
									4.0,
									false,
									false,
									false,
									false,
									0,
									SYNC_ALL
								);
								SetPlayerChatBubble(playerid, "Устал(a)", CPURPLE, 20.0, 10000);


								box_training[playerid] = false;


								return Y_HOOKS_BREAK_RETURN_1;
							}


							SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);


							player_info[playerid][pd_fight_skill][0] += 1;
							fight_hit_count[playerid] += 1;


							GameTextForPlayer(
								playerid,
								"BOX = %i Percent",
								1000,
								GAME_TEXT_SUBTITLE,
								player_info[playerid][pd_fight_skill][0] * 100 / 10000
							);
							format(
								string,
								sizeof string,
								"{239153}BOX = %i Percent",
								player_info[playerid][pd_fight_skill][0] * 100 / 10000
							);
							SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);


							return Y_HOOKS_BREAK_RETURN_1;
						}


						player_info[playerid][pd_fight_skill][0] += 1;
						fight_hit_count[playerid] += 1;


						GameTextForPlayer(
							playerid,
							"~w~BOX = %i Percent",
							1000,
							GAME_TEXT_SUBTITLE,
							player_info[playerid][pd_fight_skill][0] * 100 / 10000
						);
						format(
							string,
							sizeof string,
							"{FFFFFF}BOX = %i Percent",
							player_info[playerid][pd_fight_skill][0] * 100 / 10000
						);
						SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);
						SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


						return Y_HOOKS_BREAK_RETURN_1;
					}
					else
					{
						GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
						PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
						ApplyAnimation(playerid, "FAT", "IDLE_tired", 4.0, false, false, false, false, 0, SYNC_ALL);

						return Y_HOOKS_BREAK_RETURN_1;
					}
				}
			}

			else if(IsPlayerInRangeOfPoint(playerid, 3.0, 761.1723, 11.3122, 1001.1639))
			{
				if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightD_1") || IsPlayerPlayingAnimation(playerid, "FightD_2") || IsPlayerPlayingAnimation(playerid, "FightD_3"))
				{
					if(player_info[playerid][pd_fight_skill][2] >= 10000)
						return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);


					if(kickbox_training[playerid])
					{
						if(player_info[playerid][pd_fight_skill][2] >= 5000)
						{
							if(player_info[playerid][pd_fight_skill][2] == 5000)
								SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился");


							if(fight_hit_count[playerid] >= 1000)
							{
								SendClientMessage(
									playerid,
									CGRADD,
									"Урок закончен, чтобы продолжить начните новый урок."
								);
								ApplyAnimation(
									playerid,
									"FAT",
									"IDLE_tired",
									4.0,
									false,
									false,
									false,
									false,
									0,
									SYNC_ALL
								);
								SetPlayerChatBubble(playerid, "Устал(a)", CPURPLE, 20.0, 10000);


								kickbox_training[playerid] = false;


								return Y_HOOKS_BREAK_RETURN_1;
							}


							SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);


							player_info[playerid][pd_fight_skill][2] += 1;
							fight_hit_count[playerid] += 1;


							GameTextForPlayer(
								playerid,
								"KICKBOX = %i Percent",
								1000,
								GAME_TEXT_SUBTITLE,
								player_info[playerid][pd_fight_skill][2] * 100 / 10000
							);
							format(
								string,
								sizeof string,
								"{239153}KICKBOX = %i Percent",
								player_info[playerid][pd_fight_skill][2] * 100 / 10000
							);
							SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);


							return Y_HOOKS_BREAK_RETURN_1;
						}


						player_info[playerid][pd_fight_skill][2] += 1;
						fight_hit_count[playerid] += 1;


						GameTextForPlayer(
							playerid,
							"~w~KICKBOX = %i Percent",
							1000,
							GAME_TEXT_SUBTITLE,
							player_info[playerid][pd_fight_skill][2] * 100 / 10000
						);
						format(
							string,
							sizeof string,
							"{FFFFFF}KICKBOX = %i Percent",
							player_info[playerid][pd_fight_skill][2] * 100 / 10000
						);
						SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);
						SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


						return Y_HOOKS_BREAK_RETURN_1;
					}
					else
					{
						GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
						PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
						ApplyAnimation(playerid, "FAT", "IDLE_tired", 4.0, false, false, false, false, 0, SYNC_ALL);

						return Y_HOOKS_BREAK_RETURN_1;
					}
				}
			}

			else if(IsPlayerInRangeOfPoint(playerid, 3.0, 769.8723, 14.4393, 1000.6978))
			{
				if(IsPlayerPlayingAnimation(playerid, "FightA_1") || IsPlayerPlayingAnimation(playerid, "FightA_2") || IsPlayerPlayingAnimation(playerid, "FightA_3") || IsPlayerPlayingAnimation(playerid, "FightC_1") || IsPlayerPlayingAnimation(playerid, "FightC_2") || IsPlayerPlayingAnimation(playerid, "FightC_3"))
				{
					if(player_info[playerid][pd_fight_skill][1] >= 10000)
						return (SendClientMessage(playerid, CGRADD, "Вы уже владеете данным стилем искусства"), Y_HOOKS_BREAK_RETURN_1);


					if(kongfu_training[playerid])
					{
						if(player_info[playerid][pd_fight_skill][1] >= 5000)
						{
							if(player_info[playerid][pd_fight_skill][1] == 5000)
								SendClientMessage(playerid, CGREEN, "Ваш навык владения техникой стиля повысился");


							if(fight_hit_count[playerid] >= 1000)
							{
								SendClientMessage(
									playerid,
									CGRADD,
									"Урок закончен, чтобы продолжить начните новый урок."
								);
								ApplyAnimation(
									playerid,
									"FAT",
									"IDLE_tired",
									4.0,
									false,
									false,
									false,
									false,
									0,
									SYNC_ALL
								);
								SetPlayerChatBubble(playerid, "Устал(a)", CPURPLE, 20.0, 10000);

								return Y_HOOKS_BREAK_RETURN_1;
							}


							player_info[playerid][pd_fight_skill][1] += 1;
							fight_hit_count[playerid] += 1;


							GameTextForPlayer(
								playerid,
								"KONG FU = %i Percent",
								1000,
								GAME_TEXT_SUBTITLE,
								player_info[playerid][pd_fight_skill][1] * 100 / 10000
							);
							format(
								string,
								sizeof string,
								"{239153}KONG FU = %i Percent",
								player_info[playerid][pd_fight_skill][1] * 100 / 10000
							);
							SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);
							SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);


							kongfu_training[playerid] = false;


							return Y_HOOKS_BREAK_RETURN_1;
						}


						player_info[playerid][pd_fight_skill][1] += 1;
						fight_hit_count[playerid] += 1;


						GameTextForPlayer(
							playerid,
							"~w~KONG FU = %i Percent",
							1000,
							GAME_TEXT_SUBTITLE,
							player_info[playerid][pd_fight_skill][1] * 100 / 10000
						);
						format(
							string,
							sizeof string,
							"{FFFFFF}KONG FU = %i Percent",
							player_info[playerid][pd_fight_skill][1] * 100 / 10000
						);
						SetPlayerChatBubble(playerid, string, CPURPLE, 10.0, 10000);
						SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


						return Y_HOOKS_BREAK_RETURN_1;
					}
					else
					{
						GameTextForPlayer(playerid, "~R~FAIL", 5000, 1);
						PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
						ApplyAnimation(playerid, "FAT", "IDLE_tired", 4.0, false, false, false, false, 0, SYNC_ALL);

						return Y_HOOKS_BREAK_RETURN_1;
					}
				}
			}


			BlockPlayerDm(playerid);
		}
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	new string[144];

	if(killerid != INVALID_PLAYER_ID)
	{
		if(fight_registered[killerid])
		{
			if(fight_registered[playerid])
			{
				format(
					string,
					sizeof string,
					" %s победил(а) в спаринге с %s",
					PlayerName(killerid),
					PlayerName(playerid)
				);
				SendProximityMessage(
					20.0,
					playerid,
					string,
					0xD2D200AA,
					0xD2D200AA,
					0xD2D200AA,
					0xD2D200AA,
					0xD2D200AA
				);


				player_info[killerid][pd_cash] += 20000;


				ShowMoneyChange(killerid, 20000);
				ShowMoneyChange(playerid, -10000);


				fight_registered[playerid] = false;
				fight_registered[killerid] = false;


				Update3DText(misc_labels[54], CWHITE, "Бой не проводится");


				fight_player_count = 0;
			}
		}
	}


	if(fight_registered[playerid])
	{
		fight_registered[playerid] = false;


		if(fight_player_count > 0)
			fight_player_count -= 1;


		format(string, sizeof string, "{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i", 2 - fight_player_count);
		Update3DText(misc_labels[54], 0x008080FF, string);
	}


	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	new string[128];

	if(fight_registered[playerid])
	{
		if(fight_player_count > 0)
			fight_player_count -= 1;


		format(string, sizeof string, "{3CF536}Спаринг 1 vs 1\n{FFFFFF}Свободных мест: %i", 2 - fight_player_count);
		Update3DText(misc_labels[54], 0x008080FF, string);
	}

	return 1;
}


hook OnSpawnForced(playerid)
{
	if(!kickbox_training[playerid])
		return 1;


	SetPlayerSkin(playerid, 80);
	SpawnPlayerAt(playerid, 758.9451, 13.2711, 1001.1639, 228.6183, 5);


	return Y_HOOKS_BREAK_RETURN_0;
}



DialogResponse:FightStyles(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_fight_skill][0] < 10000)
			{
				return SendClientMessage(
					playerid,
					0x8C7447AA,
					"Ваш навык владения данным видом боевого искусства еще низок"
				);
			}


			if(training_started[playerid])
				return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");


			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);
			SendClientMessage(playerid, CBLUEE, "Активирован стиль - Бокс");


			player_info[playerid][pd_fight_style] = 2;
		}

		case 1:
		{
			if(player_info[playerid][pd_fight_skill][1] < 10000)
			{
				return SendClientMessage(
					playerid,
					0x8C7447AA,
					"Ваш навык владения данным видом боевого искусства еще низок"
				);
			}


			if(training_started[playerid])
				return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");


			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);
			SendClientMessage(playerid, CBLUEE, "Активирован стиль - Конг Фу");


			player_info[playerid][pd_fight_style] = 3;


			return 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_fight_skill][2] < 10000)
			{
				return SendClientMessage(
					playerid,
					0x8C7447AA,
					"Ваш навык владения данным видом боевого искусства еще низок"
				);
			}


			if(training_started[playerid])
				return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");


			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
			SendClientMessage(playerid, CBLUEE, "Активирован стиль - Кик Бокс");


			player_info[playerid][pd_fight_style] = 4;


			return 1;
		}

		case 3:
		{
			if(training_started[playerid])
				return SendClientMessage(playerid, CGRADD, "В данный момент вы обучаетесь, активировать стиль нельзя");


			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
			SendClientMessage(playerid, CBLUEE, "Вы активировали стандартный стиль боя");


			player_info[playerid][pd_fight_style] = 1;


			return 1;
		}
	}


	return 1;
}


DialogCreate:MartialArtsLessons(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MartialArtsLessons,
		DIALOG_STYLE_LIST,
		"{30C3F0}Уроки боевых искусств:",
		"- Начать урок: Бокс\n- Начать урок: Конг Фу\n- Начать урок: Кик Бокс\n{FF6347}- Завершить тренеровку",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:MartialArtsLessons(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		pickup_delay[playerid] = gettime() + 3;

		return 1;
	}


	switch(listitem)
	{
		case 0:
		{
			if(box_training[playerid])
				return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


			Dialog_Show(playerid, Dialog:LessonStartB);


			return 1;
		}

		case 1:
		{
			if(kongfu_training[playerid])
				return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


			Dialog_Show(playerid, Dialog:LessonStartC);
		}

		case 2:
		{
			if(kickbox_training[playerid])
				return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


			Dialog_Show(playerid, Dialog:LessonStartA);
		}

		case 3:
		{
			if(!training_started[playerid])
				return SendClientMessage(playerid, CGRADD, "Вы не начинали ни каких уроков");


			if(training_started[playerid])
			{
				if(player_info[playerid][pd_faction] == F_NONE)
					SetPlayerActiveSkin(playerid);
				else
					SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
			}


			box_training[playerid] = false;
			training_started[playerid] = false;
			kongfu_training[playerid] = false;
			kickbox_training[playerid] = false;


			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
			SendClientMessage(playerid, CBLUEE, "Вы завершили урок");
		}
	}


	return 1;
}


DialogCreate:LessonStartA(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:LessonStartA,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Начало урока:",
		"Хотите купить урок по кикбоксу за {33FC0F}5000$?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:LessonStartA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_cash] < 5000)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(kickbox_training[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


	SetPlayerSkin(playerid, 80);


	training_started[playerid] = true;
	box_training[playerid] = false;
	kongfu_training[playerid] = false;
	kickbox_training[playerid] = true;


	SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


	fight_hit_count[playerid] = 0;
	faction_bank[8] += 5000;


	GivePlayerMoneyAC(playerid, -5000);
	SendClientMessage(playerid, CBLUEE, "Вы купили урок по кикбоксу за 5000$");


	return 1;
}


DialogCreate:LessonStartB(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:LessonStartB,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Начало урока:",
		"Хотите купить урок по боксу за {33FC0F}3000$?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:LessonStartB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_cash] < 3000)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(box_training[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


	SetPlayerSkin(playerid, 81);


	training_started[playerid] = true;
	box_training[playerid] = true;
	kongfu_training[playerid] = false;
	kickbox_training[playerid] = false;


	SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


	fight_hit_count[playerid] = 0;


	GivePlayerMoneyAC(playerid, -3000);


	faction_bank[8] += 3000;


	SendClientMessage(playerid, CBLUEE, "Вы купили урок по боксу за 3000$");


	return 1;
}


DialogCreate:LessonStartC(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:LessonStartC,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Начало урока:",
		"Хотите купить урок по конг фу за {33FC0F}4000$?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:LessonStartC(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_cash] < 4000)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(kongfu_training[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы уже начали урок");


	SetPlayerSkin(playerid, 204);


	training_started[playerid] = true;
	box_training[playerid] = false;
	kongfu_training[playerid] = true;
	kickbox_training[playerid] = false;


	SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


	fight_hit_count[playerid] = 0;
	faction_bank[8] += 4000;


	GivePlayerMoneyAC(playerid, -4000);
	SendClientMessage(playerid, CBLUEE, "Вы купили урок по конгфу за 4000$");


	return 1;
}



CMD:mystyles(playerid, const params[])
{
	new
		style[512],
		box_skill,
		kongfu_skill,
		kickbox_skill;

	if(player_info[playerid][pd_fight_skill][0] > 10000)
		player_info[playerid][pd_fight_skill][0] = 10000;


	if(player_info[playerid][pd_fight_skill][1] > 10000)
		player_info[playerid][pd_fight_skill][1] = 10000;


	if(player_info[playerid][pd_fight_skill][2] > 10000)
		player_info[playerid][pd_fight_skill][2] = 10000;


	if(player_info[playerid][pd_fight_skill][0] <= -1)
		player_info[playerid][pd_fight_skill][0] = 0;


	if(player_info[playerid][pd_fight_skill][1] <= -1)
		player_info[playerid][pd_fight_skill][1] = 0;


	if(player_info[playerid][pd_fight_skill][2] <= -1)
		player_info[playerid][pd_fight_skill][2] = 0;


	box_skill = player_info[playerid][pd_fight_skill][0] * 100 / 10000;
	kongfu_skill = player_info[playerid][pd_fight_skill][1] * 100 / 10000;
	kickbox_skill = player_info[playerid][pd_fight_skill][2] * 100 / 10000;

	format(
		style,
		sizeof style,
		"Бокс: {33CCFF}%i процентов\nКонг фу: {33CCFF}%i процентов\nКик Бокс: {33CCFF}%i процентов\n{25E01B}Стандартный: {33CCFF}100 процентов",
		box_skill,
		kongfu_skill,
		kickbox_skill
	);
	Dialog_Open(
		playerid,
		Dialog:FightStyles,
		DIALOG_STYLE_LIST,
		"{30C3F0}Навыки владения стилями боя:",
		style,
		"Выбрать",
		BUTTON_BACK
	);


	return 1;
}
