#if defined _srl_faction_news_included
	#endinput
#endif
#define _srl_faction_news_included

#include <YSI_Coding\y_hooks>

static advert_id[MAX_PLAYERS];

new advert_delay = 0;
new advert_count;


static enum E_ADVERT_DATA
{
	ad_phone,
	ad_text[128],
	ad_name[MAX_PLAYER_NAME]
}

new advert_info[30][E_ADVERT_DATA];



hook OnPlayerReset(playerid)
{
	advert_id[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == sfnews_pickup[0])
	{
		SetPlayerVirtualWorld(playerid, 1);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1000.7120, 1000.7621, 1999.7999);
		SetPlayerFacingAngle(playerid, 273.4565);

		return 1;
	}

	else if(pickupid == sfnews_pickup[1])
	{
		if(on_air_state[playerid] != 255)
		{
			SendClientMessage(playerid, CBLUEE, "Вы вышли из прямого эфира");


			on_air_state[playerid] = 255;
		}


		if(interview_state[playerid] != NO_TARGET)
		{
			SendClientMessage(playerid, CBLUEE, "Интервъю завершено");


			interview_state[playerid] = NO_TARGET;
		}


		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 644.8732, -1361.3556, 13.5920);
		SetPlayerFacingAngle(playerid, 92.7808);


		return 1;
	}

	return 1;
}


hook OnPlayerOnFoot(playerid)
{
	if(interview_state[playerid] == 2)
	{
		SendClientMessage(playerid, CBLUEE, "Прямой эфир завершен.");
		SendClientMessage(interview_state[playerid], CBLUEE, "Прямой эфир завершен.");
		TogglePlayerControllable(playerid, true);
		TogglePlayerControllable(interview_state[playerid], true);


		interview_state[interview_state[playerid]] = NO_TARGET;
		interview_state[playerid] = NO_TARGET;


		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= sfnews_vehicles[0])
	{
		if(entered_vehicle <= sfnews_vehicles[5])
		{
			if(player_info[playerid][pd_faction] == F_SF_NEWS)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в SA News, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(in_news_call[playerid])
		sfnews_line_busy = false;

	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(player_info[playerid][pd_faction] != F_SF_NEWS)
		return 1;


	SpawnPlayerAt(playerid, 997.5317, 1005.2097, 1999.7999, 269.7198, 0, 1);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerText(playerid, text[])
{
	new string[156];

	if(interview_state[playerid] == 1)
	{
		format(string, sizeof string, "< Новости > Тел. %s: %s", PlayerName(playerid), text);
		SendOocMessage(0x00B000AA, string);
		format(string, sizeof string, "[Телефон] - %s: %s", PlayerName(playerid), text);
		SendProximityMessage(20.0, playerid, string, CFADE1, CFADE2, CFADE3, CFADE4, CFADE5);

		return Y_HOOKS_BREAK_RETURN_0;
	}


	if(interview_state[playerid] == 2)
	{
		if(player_info[playerid][pd_level] < 3)
		{
			if(HasManyDigits(text))
				return Y_HOOKS_BREAK_RETURN_0;
		}


		if(player_info[playerid][pd_faction] == F_SF_NEWS)
			format(string, sizeof string, "< Новости > Ведущий %s: %s", PlayerName(playerid), text);
		else
			format(string, sizeof string, "< Новости > Гость %s: %s", PlayerName(playerid), text);
	}

	else if(on_air_state[playerid] != 255 && !IsPlayerConnected(phone_partner[playerid]))
		format(string, sizeof string, "< Новости > %s: %s", PlayerName(playerid), text);

	else
		return 1;


	SendOocMessage(0x00B000AA, string);
	SetPlayerChatBubble(playerid, "[В эфире новостей]", CYELLOW, 15.0, 1200);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerSecond(playerid)
{
	if(sfnews_call_time[playerid] < 1)
		return 1;


	sfnews_call_time[playerid]++;

	if(sfnews_call_time[playerid] == 60)
	{
		if(in_news_call[playerid])
		{
			faction_bank[1] += sfnews_call_price;
			call_cost[playerid] += sfnews_call_price;
		}


		sfnews_call_time[playerid] = 1;
	}


	return 1;
}


hook OnSecond(hour, minute, second)
{
	static advert_tick;

	if(advert_delay > 0)
		advert_delay -= 1;


	if(++advert_tick >= 600)
	{
		advert_tick = 0;


		SendServerTips();
	}


	return 1;
}



stock SendServerTips()
{
	SendClientMessageToAll(
		CLIGHTGREEN,
		"~ Для связи с администрацией используйте: /menu, затем выберите - Сообщение администрации"
	);
	SendClientMessageToAll(
		CLIGHTGREEN,
		"~ При приглашении друга, который укажет ваш ник при регистрации, вы получите денежный бонус"
	);

	return 1;
}


stock ShowAdvertList(playerid)
{
	new line[60];
	static advert_list[30 * 60];

	advert_list[0] = '\0';


	for(new i = 1; i <= advert_count; i++)
	{
		format(line, sizeof line, "№%i - Прислал: %s\n", i, advert_info[i][ad_name]);
		strcat(advert_list, line);
	}


	if(advert_count == 0)
		return Dialog_Message(playerid, "{30C3F0}Стол заказов:", "{FFFFFF}Нет новых объявлений", BUTTON_HIDE);


	Dialog_Open(
		playerid,
		Dialog:AdvertDesk,
		DIALOG_STYLE_LIST,
		"{30C3F0}Стол заказов:",
		advert_list,
		BUTTON_OK,
		BUTTON_CANCEL
	);


	return 1;
}



DialogResponse:NewsAdPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NewsAdPrice,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Установить цену:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 300)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 300");


	SendClientMessage(playerid, CBLUEE, "Вы установили стоимость символа в объявлениях, в размере $%i", amount);


	sfnews_advert_price = amount;


	return 1;
}


DialogResponse:InterviewStart(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:InterviewStart,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Начать интервъю:",
			MSG_ENTER_PLAYER_ID,
			BUTTON_NEXT,
			BUTTON_HIDE
		);
	}


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(player_info[target_id][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerInRangeOfPoint(target_id, 10.0, 1003.0444, 1003.2960, 1999.7999))
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в студии");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
		return SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, "Вы не можете брать интервъю у себя.");

		return 1;
	}


	if(interview_state[target_id] == 2)
		return SendClientMessage(playerid, CGRADD, "Данный игрок уже даёт интервъю");


	SendClientMessage(playerid, CBLUEE, "Вы предложили %s дать интервъю", PlayerName(target_id));
	SendClientMessage(target_id, CBLUEE, "%s предлагает вам дать интервъю", PlayerName(playerid));
	Dialog_Show(target_id, Dialog:InterviewInfo);


	interview_offer[target_id][0] = playerid;


	return 1;
}


DialogCreate:InterviewStop(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:InterviewStop,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Прекратить интервъю:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_NEXT,
		BUTTON_HIDE
	);
}

DialogResponse:InterviewStop(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:InterviewStop);


	new target_id = strval(inputtext);

	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
		return SendClientMessage(playerid, CGRADD, "Вы находитесь не в студии.");


	if(interview_state[target_id] == NO_TARGET)
		return SendClientMessage(playerid, CGRADD, "Данный игрок не даёт интервъю в данный момент");


	SendClientMessage(playerid, CBLUEE, "Вы завершили интервъю с %s", PlayerName(target_id));
	SendClientMessage(target_id, CBLUEE, "Репортёр %s завершил с вами интервъю", PlayerName(playerid));


	interview_offer[target_id][0] = NO_TARGET;
	interview_state[target_id] = NO_TARGET;
	interview_state[playerid] = NO_TARGET;
	interview_offer[playerid][0] = NO_TARGET;


	return 1;
}


DialogCreate:InterviewInfo(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:InterviewInfo,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Интервъю:",
		"{FFFFFF}Репортёр хочет взять у вас интервъю.\nВы согласны дать интервъю?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:InterviewInfo(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return interview_offer[playerid][0] = NO_TARGET;


	callcmd::use(playerid, "livesf");


	return 1;
}


DialogResponse:NewsMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[400],
		vehicle_id = GetPlayerVehicleID(playerid);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 1:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(sfnews_call_state == 0)
				return SendClientMessage(playerid, CGRADD, "Приём не начинался");


			switch(player_info[playerid][pd_sex])
			{
				case 1:
				{
					format(
						string,
						sizeof string,
						"[SA News]: %s завершил приём звонков от слушателей",
						PlayerName(playerid)
					);
				}

				case 2:
				{
					format(
						string,
						sizeof string,
						"[SA News]: %s завершила приём звонков от слушателей",
						PlayerName(playerid)
					);
				}
			}


			SendFactionMessage(9, CBLUEE, string);


			sfnews_call_state = 0;


			return 1;
		}

		case 0:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(sfnews_call_state == 1)
				return SendClientMessage(playerid, CGRADD, "Приём уже начат");


			switch(player_info[playerid][pd_sex])
			{
				case 1:
				{
					format(
						string,
						sizeof string,
						"[SA News]: %s начал приём звонков от слушателей",
						PlayerName(playerid)
					);
				}

				case 2:
				{
					format(
						string,
						sizeof string,
						"[SA News]: %s начала приём звонков от слушателей",
						PlayerName(playerid)
					);
				}
			}


			SendFactionMessage(9, CBLUEE, string);


			sfnews_call_state = 1;


			return 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(vehicle_id >= sfnews_vehicles[0] && vehicle_id <= sfnews_vehicles[5] || IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
			{
				if(on_air_state[playerid] != NO_TARGET)
				{
					on_air_state[playerid] = NO_TARGET;


					format(string, sizeof string, "[SA News]: %s вошёл в прямой эфир", PlayerName(playerid));
					SendFactionMessage(9, CBLUEE, string);


					return 1;
				}
				else
					return SendClientMessage(playerid, CGRADD, "Вы уже в эфире.");
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не в машине / студии.");
		}

		case 3:
		{
			if(on_air_state[playerid] != 255)
			{
				on_air_state[playerid] = 255;


				format(string, sizeof string, "[SA News]: %s вышел из прямого эфира", PlayerName(playerid));
				SendFactionMessage(9, CBLUEE, string);


				return 1;
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не в эфире");
		}

		case 4:
		{
			if(player_info[playerid][pd_leader] != F_SF_NEWS)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);


			Dialog_Show(playerid, Dialog:NewsPriceMenu);
		}

		case 5:
		{
			if(player_info[playerid][pd_muted])
			{
				SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

				return 1;
			}


			if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
				return SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");


			Dialog_Open(
				playerid,
				Dialog:InterviewStart,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Взять интервъю у игрока:",
				MSG_ENTER_PLAYER_ID,
				BUTTON_NEXT,
				BUTTON_HIDE
			);
		}

		case 6:
		{
			if(player_info[playerid][pd_muted])
			{
				SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

				return 1;
			}


			if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
				return SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");


			Dialog_Show(playerid, Dialog:InterviewStop);
		}

		case 7:
			ShowAdvertList(playerid);

		case 8:
		{
			format(
				string,
				sizeof string,
				"{FFFFFF}Информация:\n{FFFFFF}Цена за звонки и СМС: {27F21F}$%i.\n{FFFFFF}Цена за символ в объявлениях: {27F21F}$%i\n\nРасчёт:\n{FFFFFF}- Стоимость звонка в студию составляет {27F21F}$%i\n{FFFFFF}за одну минуту разговора\n{FFFFFF}- За один символ в СМС вы заплатите {27F21F}$%i",
				sfnews_call_price,
				sfnews_advert_price,
				sfnews_call_price,
				sfnews_call_price
			);
			Dialog_Message(playerid, "{30C3F0}INFO:", string, BUTTON_OK);
		}
	}


	return 1;
}


DialogCreate:NewsPriceMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:NewsPriceMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Новостное меню:",
		" [ 0 ] Установить цену за звонки / смс\n [ 1 ] Установить цену за объявления\n [ 2 ] Проверить банк новостей\n [ 3 ] Снять деньги с банка новостей",
		"Enter",
		BUTTON_BACK
	);
}

DialogResponse:NewsPriceMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			Dialog_Open(
				playerid,
				Dialog:NewsCallPrice,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Установить цену:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:NewsAdPrice,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Установить цену:",
				MSG_ENTER_SUM,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 2:
			SendClientMessage(playerid, CBLUEE, "В банке SA News: $%i", faction_bank[1]);

		case 3:
		{
			if(player_info[playerid][pd_rank] < 9)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			Dialog_Show(playerid, Dialog:NewsTakeMoney);
		}
	}


	return 1;
}


DialogResponse:NewsCallPrice(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NewsCallPrice,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Установить цену:",
			MSG_ENTER_SUM,
			BUTTON_OK,
			BUTTON_CANCEL
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 2000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 2000");


	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы установили стоимость за символ СМС и минуту разговора в размере $%i",
		amount
	);


	sfnews_call_price = amount;


	return 1;
}


DialogCreate:NewsTakeMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:NewsTakeMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Снять деньги:",
		MSG_ENTER_SUM,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:NewsTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::n(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:NewsTakeMoney);


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	if(faction_bank[1] < amount)
		return SendClientMessage(playerid, CGRADD, "В банке новостей нет столько денег");


	SendClientMessage(playerid, CBLUEE, "Вы взяли из банка новостей: $%i", amount);


	faction_bank[1] -= amount;


	GivePlayerMoneyAC(playerid, amount);


	return 1;
}


DialogResponse:AdvertDesk(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	advert_id[playerid] = 0;
	advert_id[playerid] = listitem + 1;


	Dialog_Show(playerid, Dialog:AdvertList);


	return 1;
}


DialogCreate:AdvertList(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdvertList,
		DIALOG_STYLE_LIST,
		"Объявления",
		"- Прочитать объявление\n- Редактировать объявление\n- Удалить объявление\n- Отправить объявление\n- Отправить администрации",
		"Принять",
		"Назад"
	);
}

DialogResponse:AdvertList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
	{
		advert_id[playerid] = 0;

		return ShowAdvertList(playerid);
	}


	switch(listitem)
	{
		case 0:
		{
			format(
				string,
				128,
				"Текст: %s - Прислал: %s",
				advert_info[advert_id[playerid]][ad_text],
				advert_info[advert_id[playerid]][ad_name]
			);
			Dialog_Open(
				playerid,
				Dialog:AdvertView,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Объявления:",
				string,
				BUTTON_BACK,
				""
			);
		}

		case 1:
		{
			format(
				string,
				128,
				"Текст: %s - Прислал: %s",
				advert_info[advert_id[playerid]][ad_text],
				advert_info[advert_id[playerid]][ad_name]
			);
			Dialog_Open(
				playerid,
				Dialog:AdvertAction,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Объявления:",
				string,
				BUTTON_OK,
				BUTTON_BACK
			);
		}

		case 2:
		{
			for(new i = advert_id[playerid]; i <= advert_count - 1; i++)
				advert_info[i] = advert_info[i + 1];


			advert_count--;


			SendClientMessage(playerid, CWHITE, "Объявление было удалено");


			advert_id[playerid] = 0;


			ShowAdvertList(playerid);
		}

		case 3:
		{
			SendClientMessageToAll(
				TEAM_GROVE_COLOR,
				"- Обьявление: %.80s. Прислал(а): %s. Тел: %i",
				advert_info[advert_id[playerid]][ad_text],
				advert_info[advert_id[playerid]][ad_name],
				advert_info[advert_id[playerid]][ad_phone]
			);
			SendClientMessageToAll(CLIGHTGREEN, "        Отправил сотрудник новостей: %s ", PlayerName(playerid));


			for(new i = advert_id[playerid]; i <= advert_count - 1; i++)
				advert_info[i] = advert_info[i + 1];


			advert_count--;
			advert_id[playerid] = 0;


			ShowAdvertList(playerid);
		}

		case 4:
		{
			format(
				string,
				128,
				"[A] Обьявление: %s. Прислал: %s (Отправил: %s)",
				advert_info[advert_id[playerid]][ad_text],
				advert_info[advert_id[playerid]][ad_name],
				PlayerName(playerid)
			);
			SendAdminMessage(CORANGE, string, 1);


			for(new i = advert_id[playerid]; i <= advert_count - 1; i++)
				advert_info[i] = advert_info[i + 1];


			advert_count--;


			SendClientMessage(playerid, CWHITE, "Объявление отправлено администрации сервера");


			advert_id[playerid] = 0;


			ShowAdvertList(playerid);
		}
	}


	return 1;
}


DialogResponse:AdvertView(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);
	ShowAdvertList(playerid);

	return 1;
}


DialogResponse:AdvertAction(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return ShowAdvertList(playerid);


	if(isnull(inputtext))
	{
		format(
			string,
			128,
			"Текст: %s - Прислал: %s",
			advert_info[advert_id[playerid]][ad_text],
			advert_info[advert_id[playerid]][ad_name]
		);

		return Dialog_Open(playerid, Dialog:AdvertAction, DIALOG_STYLE_INPUT, "Объявления", string, "Принять", "Назад");
	}


	strmid(advert_info[advert_id[playerid]][ad_text], inputtext, 0, 128, 128);
	SendClientMessage(playerid, CYELLOW, "Объявление отредактировано и сохранено");
	ShowAdvertList(playerid);


	return 1;
}


DialogResponse:AdvertCheck(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return 1;


	if(advert_count >= sizeof advert_info - 1)
		return SendClientMessage(playerid, CGRADD, "Очередь объявлений заполнена, попробуйте позже.");


	if(player_info[playerid][pd_cash] < advert_cost[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	new advert_text[100];

	if(Account_Exists(PlayerName(playerid)))
	{
		new account = Account_Open(PlayerName(playerid));

		Account_GetString(account, "advert", advert_text);
		Account_Close(account);
	}


	advert_delay = 10;


	GivePlayerMoneyAC(playerid, -advert_cost[playerid]);


	faction_bank[1] += advert_cost[playerid];


	SendClientMessage(playerid, -1, "Ваше объявление было отправлено в студию новостей, ждите одобрения.");


	advert_count++;


	format(string, sizeof string, "[SA NEWS]: %s прислал(а): %s", PlayerName(playerid), advert_text);
	SendFactionMessage(9, CBLUEE, string);


	advert_info[advert_count][ad_phone] = player_info[playerid][pd_phone_number];

	strmid(advert_info[advert_count][ad_text], advert_text, 0, 128, 128);
	strmid(advert_info[advert_count][ad_name], PlayerName(playerid), 0, MAX_PLAYER_NAME, MAX_PLAYER_NAME);


	return 1;
}



CMD:n(playerid, const params[])
{
	new string[400];

	if(player_info[playerid][pd_faction] != F_SF_NEWS)
		return 1;


	new vehicle_id = GetPlayerVehicleID(playerid);

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(vehicle_id >= sfnews_vehicles[0] && vehicle_id <= sfnews_vehicles[5] || IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999) || IsPlayerInRangeOfPoint(playerid, 10.0, 1778.9059, -1306.2983, 120.2656))
	{
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не в репортёрской машине / студии.");


	format(
		string,
		sizeof string,
		" [ 1 ] Начать принимать звонки / смс\n [ 2 ] Завершить принимать звонки / смс\n [ 3 ] Войти в прямой эфир\n [ 4 ] Выйти из прямого эфира\n [ 5 ] Раздел лидера\n [ 6 ] Взять интервъю\n [ 7 ] Прекратить интервъю\n{A9F538} [ 8 ] Объявления [ Новых: %i ]\n [ 9 ] INFO",
		advert_count
	);
	Dialog_Open(playerid, Dialog:NewsMenu, DIALOG_STYLE_LIST, "{30C3F0}Новостное меню:", string, "Enter", BUTTON_HIDE);


	return 1;
}


CMD:reklama(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] >= 5)
		SendServerTips();

	return 1;
}


CMD:ether(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_faction] != F_SF_NEWS)
		return SendClientMessage(playerid, CGRADD, "Вы не сотрудник новостей");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
		return SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ether [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(in_news_call[target_id])
		return SendClientMessage(playerid, CGRADD, "Игрок уже говорит по телефону");


	if(call_state[target_id] != 9)
		return SendClientMessage(playerid, CGRADD, "Этот человек не звонил в студию");


	SendClientMessage(playerid, CBLUEE, "Вы приняли звонок от %s", PlayerName(target_id));


	sfnews_call_time[target_id] = 1;
	interview_state[target_id] = 1;
	player_info[target_id][pd_phone_balance] -= sfnews_call_price;
	faction_bank[1] += sfnews_call_price;
	sfnews_line_busy = true;


	SendClientMessage(target_id, -1, "Вы попали в прямой эфир студии SA News, говорите...");


	in_news_call[target_id] = true;


	return 1;
}


CMD:etheroff(playerid, const params[])
{
	new target_id;

	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_faction] != F_SF_NEWS)
		return SendClientMessage(playerid, CGRADD, "Вы не сотрудник новостей");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1003.0444, 1003.2960, 1999.7999))
		return SendClientMessage(playerid, CGRADD, "Вы должны находиться в студии");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /etheroff [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(call_state[target_id] != 9)
		return SendClientMessage(playerid, CGRADD, "Этот человек не звонил в студию.");


	SendClientMessage(playerid, CBLUEE, "Вы завершили звонок с %s", PlayerName(target_id));
	SendClientMessage(target_id, CYELLOW, "Репортёр %s завершил с вами звонок", PlayerName(playerid));
	callcmd::hangup(target_id, "");


	return 1;
}


alias:advertise("ad")
CMD:advertise(playerid, const params[])
{
	new string[512];

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Доступно с 3 Level.");


	if(advert_delay > 0)
		return SendClientMessage(playerid, CGRADD, "~ Объявление можно подать через %i секунд(ы)", advert_delay);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/ad)vertise [текст]");


	new text_length = strlen(result);

	if(text_length < 10)
		return SendClientMessage(playerid, CGRADD, "В вашем объявление должно быть не менее 10 символов.");


	new account = Account_Open(PlayerName(playerid));

	if(Account_Exists(PlayerName(playerid)))
		Account_SetString(account, "advert", result);


	Account_Close(account);


	advert_cost[playerid] = sfnews_advert_price * text_length;

	format(
		string,
		sizeof string,
		"{D8E0D7}Вы собираетесь отправить объявление:\n                           {76DE68}%s\n\n{D8E0D7}Цена за символ: {76DE68}$%i\n{D8E0D7}Символов: {76DE68}%i\n{D8E0D7}{D8E0D7}Общая стоимость: {76DE68}$%i\n\n{4E9AF2}Объявление будет подано после проверки!\nСпасибо, что воспользовались услугами SA News",
		result,
		sfnews_advert_price,
		text_length,
		advert_cost[playerid]
	);
	Dialog_Open(
		playerid,
		Dialog:AdvertCheck,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Проверка",
		string,
		"Отправить",
		BUTTON_CANCEL
	);


	return 1;
}
