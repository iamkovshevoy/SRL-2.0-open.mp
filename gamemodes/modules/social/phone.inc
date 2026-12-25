#if defined _srl_social_phone_included
	#endinput
#endif
#define _srl_social_phone_included

#include <YSI_Coding\y_hooks>

static bool:phone_disabled[MAX_PLAYERS];

new call_tariff = 2;



hook OnPlayerReset(playerid)
{
	phone_disabled[playerid] = false;

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(phone_partner[playerid] != NO_CALL)
	{
		if(phone_partner[playerid] != NO_CALL)
		{
			SendClientMessage(phone_partner[playerid], CGRADD, "Разговор завершен. Произошёл обрыв связи.");


			call_time[phone_partner[playerid]] = 0;
			call_time[playerid] = 0;


			StopPhoneAnimation(playerid);
			StopPhoneAnimation(phone_partner[playerid]);


			phone_partner[phone_partner[playerid]] = NO_CALL;
		}


		phone_partner[playerid] = NO_CALL;
		call_time[playerid] = 0;
	}

	return 1;
}


hook OnPlayerText(playerid, text[])
{
	new partner_id = phone_partner[playerid];

	if(partner_id == NO_CALL)
		return 1;


	if(flood_delay[playerid] > gettime())
		return (SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD), Y_HOOKS_BREAK_RETURN_0);


	new string[156];

	format(string, sizeof string, "[Телефон] - %s: %s", PlayerName(playerid), text);
	SendProximityMessage(20.0, playerid, string, CFADE1, CFADE2, CFADE3, CFADE4, CFADE5);


	flood_delay[playerid] = gettime() + 3;


	if(!IsPlayerConnected(partner_id))
		return 1;


	if(phone_partner[partner_id] == playerid)
		SendClientMessage(partner_id, CYELLOW, string);
	else
		SendClientMessage(playerid, CGRADD, "На второй линии ни кого нет");


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerSecond(playerid)
{
	if(call_time[playerid] <= 0)
		return 1;


	call_time[playerid]++;

	new partner_id = phone_partner[playerid];

	if(partner_id == NO_CALL)
		return 1;


	if(phone_partner[partner_id] == playerid)
		call_cost[playerid] += call_tariff;

	else if(phone_partner[partner_id] == NO_CALL)
	{
		if(call_time[playerid] == 10)
		{
			call_time[playerid] = 1;


			if(!IsPlayerConnected(partner_id))
				return 1;


			new string[60];

			PlayerPlaySound(partner_id, 20600, 0.0, 0.0, 0.0);
			format(string, sizeof string, "У %s звонит мобильник", PlayerName(partner_id));
			SendProximityMessage(20.0, partner_id, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		}
	}


	return 1;
}



stock StartPhoneAnimation(playerid)
{
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_USECELLPHONE);
	SetPlayerAttachedObject(playerid, 4, 330, 6);

	return 1;
}


stock StopPhoneAnimation(playerid)
{
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObject(playerid, 4);

	return 1;
}



CMD:togphone(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] >= 1 || player_info[playerid][pd_leader] >= 1 || player_info[playerid][pd_vip] >= 1)
	{
		if(!phone_disabled[playerid])
		{
			phone_disabled[playerid] = true;


			SetPlayerChatBubble(playerid, "выключил(a) телефон", CPURPLE, 20.0, 10000);
			SendClientMessage(playerid, CBLUEE, "Вы выключили свой телефон");
		}
		else
		{
			phone_disabled[playerid] = false;


			SetPlayerChatBubble(playerid, "включил(a) телефон", CPURPLE, 20.0, 10000);
			SendClientMessage(playerid, CBLUEE, "Вы включили свой телефон");
		}
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не админ / лидер / VIP");

	return 1;
}


alias:sms("txt")
CMD:sms(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(phone_partner[playerid] != NO_CALL)
		return SendClientMessage(playerid, CGRADD, "Вы говорите по телефону. Невозможно отправить смс");


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sms [тел. номер / ID] [текст]");


	if(phone_disabled[playerid])
		return SendClientMessage(playerid, CGRADD, "Ваш телефон выключен, включите его.");


	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	if(player_info[playerid][pd_level] < 3)
	{
		new count;

		for(new i, text_length = strlen(result); i < text_length; i++)
		{
			if(result[i] < '0')
				continue;


			if(result[i] > '9')
				continue;


			count++;

			if(count > 5)
				return 1;
		}
	}


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sms [тел. номер / ID] [текст]");


	new phone_number;

	if(sscanf(params, "i{s[128]}", phone_number))
		phone_number = 0;


	if(phone_number == 11555)
	{
		if(sfnews_call_state == 0)
			return SendClientMessage(playerid, CGRADD, "Приём звонков / СМС отключен");


		new text_length = strlen(result);

		if(player_info[playerid][pd_phone_balance] < sfnews_call_price * text_length)
		{
			return SendClientMessage(
				playerid,
				CGRADD,
				"На счету вашего телефона недостаточно средств для отправки СМС"
			);
		}


		format(string, sizeof string, "[SA News]: » SMS: %s. От: %s[%i]", (result), PlayerName(playerid), playerid);
		SendFactionMessage(9, 0x00C161AA, string);
		SendClientMessage(playerid, CYELLOW, "« SMS: %s. Получатель: SA News", (result));


		player_info[playerid][pd_phone_balance] -= sfnews_call_price * text_length;
		faction_bank[1] += sfnews_call_price * text_length;


		ShowMoneyChange(playerid, -sfnews_call_price * text_length);
		format(string, sizeof string, "%s отправляет смс сообщение", PlayerName(playerid));
		SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}


	foreach(new i : Player)
	{
		if(phone_number == 0)
			continue;


		if(player_info[i][pd_phone_number] != phone_number)
			continue;


		if(!is_logged_in[i])
			return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


		if(phone_disabled[i])
			return SendClientMessage(playerid, CGRADD, "Телефон абонента выключен");


		format(string, sizeof string, "%s получил(а) смс сообщение", PlayerName(i));
		SendProximityMessage(5.0, i, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SendClientMessage(
			i,
			CYELLOW,
			"» SMS от %s: %s Тел. номер: %i",
			PlayerName(playerid),
			(result),
			player_info[playerid][pd_phone_number]
		);
		format(string, sizeof string, "%s отправляет смс сообщение", PlayerName(playerid));
		SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SendClientMessage(
			playerid,
			CYELLOW,
			"« SMS: %s. Получатель: %s Тел. номер: %i",
			(result),
			PlayerName(i),
			player_info[i][pd_phone_number]
		);
		PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, -1, "Сообщение доставлено");


		flood_delay[playerid] = gettime() + 2;


		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, "Извините, номер не существует или игрок не в сети.");


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(phone_disabled[target_id])
		return SendClientMessage(playerid, CGRADD, "Телефон абонента выключен");


	if(player_info[playerid][pd_phone_balance] <= 0)
		return SendClientMessage(playerid, CGRADD, "На счету вашего телефона недостаточно средств для отправки СМС");


	SendClientMessage(playerid, CYELLOW2, "ЛС к %s[%i]: (( %s ))", PlayerName(target_id), target_id, (result));
	SendClientMessage(target_id, CYELLOW2, "ЛС от %s[%i]: (( %s ))", PlayerName(playerid), playerid, (result));


	flood_delay[playerid] = gettime() + 2;
	player_info[playerid][pd_phone_balance] -= 50;


	return 1;
}


CMD:call(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	if(player_info[playerid][pd_phone_balance] <= 0)
		return SendClientMessage(playerid, CGRADD, "Сумма на вашем счету недостаточна для совершения звонка");


	if(interview_state[playerid] != NO_TARGET)
		return SendClientMessage(playerid, CGRADD, "Вы в прямом эфире, звонок невозможен");


	if(on_air_state[playerid] != 255)
		return SendClientMessage(playerid, CGRADD, "Вы в прямом эфире, звонок невозможен");


	new phone_number;

	if(sscanf(params, "i", phone_number))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /call [номер]");


	format(string, sizeof string, "%s достаёт мобильник", PlayerName(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	if(phone_number == player_info[playerid][pd_phone_number])
	{
		SendClientMessage(playerid, CGRADD, "Вы попытались позвонить на свой номер");
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:13);

		return 1;
	}


	if(phone_number == 11555)
	{
		if(player_info[playerid][pd_phone_balance] < sfnews_call_price)
			return SendClientMessage(playerid, CGRADD, "Сумма на вашем счету недостаточна для совершения звонка");


		if(player_info[playerid][pd_level] < 2)
			return SendClientMessage(playerid, CGRADD, "Приём звонков принимается со 2 уровня");


		if(call_state[playerid] == 9)
			return SendClientMessage(playerid, CGRADD, "Вы уже звоните в студию");


		if(sfnews_line_busy)
			return SendClientMessage(playerid, CGRADD, "Извините, линия занята");


		if(sfnews_call_state == 0)
			return SendClientMessage(playerid, CGRADD, "Приём звонков и SMS отключен");


		format(
			string,
			sizeof string,
			"[SA News]: Входящий вызов от %s. Чтобы принять звонок введите: {FFFFFF}: /ether [%i]",
			PlayerName(playerid),
			playerid
		);
		SendFactionMessage(9, 0x00C161AA, string);
		SendClientMessage(playerid, CYELLOW, "Исходящий вызов: SA News");
		SendClientMessage(playerid, CBLUEE, "- Чтобы завершить звонок, введите: {FFFFFF}/h.");
		StartPhoneAnimation(playerid);


		call_state[playerid] = 9;


		PlayerPlaySound(playerid, 3600, 0.0, 0.0, 0.0);


		return 1;
	}


	if(phone_partner[playerid] != NO_CALL)
		return SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону ");


	foreach(new i : Player)
	{
		if(player_info[i][pd_phone_number] != phone_number)
			continue;


		if(phone_number == 0)
			continue;


		target_id = i;

		if(GetPlayerState(target_id) != PLAYER_STATE_ONFOOT)
		{
			if(GetPlayerState(target_id) != PLAYER_STATE_DRIVER)
			{
				if(GetPlayerState(target_id) != PLAYER_STATE_PASSENGER)
					return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
			}
		}


		if(phone_disabled[target_id])
		{
			return SendClientMessage(
				playerid,
				CGRADD,
				"Телефон абонента выключен, или находится вне зоны доступа сети"
			);
		}


		phone_partner[playerid] = target_id;


		if(IsPlayerConnected(target_id))
		{
			if(target_id != INVALID_PLAYER_ID)
			{
				if(phone_partner[target_id] == NO_CALL)
				{
					format(string, sizeof string, "У %s звонит мобильник", PlayerName(target_id));
					SendProximityMessage(30.0, i, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
					SendClientMessage(
						target_id,
						CYELLOW,
						"Входящий вызов от: %s. Тел. номер: %i",
						PlayerName(playerid),
						player_info[playerid][pd_phone_number]
					);
					SendClientMessage(target_id, CBLUEE, "- Чтобы ответить на звонок, введите: {FFFFFF}/p.");
					PlayerPlaySound(target_id, 20600, 0.0, 0.0, 0.0);
					SendClientMessage(
						playerid,
						CYELLOW,
						"Исходящий вызов: %s. Тел. номер: %i",
						PlayerName(target_id),
						player_info[target_id][pd_phone_number]
					);
					SendClientMessage(playerid, CBLUEE, "- Чтобы завершить звонок, введите: {FFFFFF}/h.");
					StartPhoneAnimation(playerid);


					call_time[playerid] = 1;
					call_time[target_id] = 1;


					return 1;
				}
			}
		}
	}


	phone_partner[playerid] = NO_CALL;


	SendClientMessage(playerid, CGRADD, "Извините, номер не существует или набран не правильно.");
	StopPhoneAnimation(playerid);


	return 1;
}


alias:pickup("p")
CMD:pickup(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	if(phone_partner[playerid] != NO_CALL)
		return SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону.");


	if(interview_state[playerid] == 1)
		return SendClientMessage(playerid, CGRADD, "Вы уже разговариваете по телефону.");


	foreach(new i : Player)
	{
		if(phone_partner[i] == playerid)
		{
			phone_partner[playerid] = i;


			SendClientMessage(i, CBLUEE, "%s поднял(а) трубку телефона", PlayerName(playerid));
			StartPhoneAnimation(playerid);
			format(string, sizeof string, "%s ответил(а) на звонок", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
			PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
		}
	}


	return 1;
}


alias:hangup("h")
CMD:hangup(playerid, const params[])
{
	new string[160];

	if(interview_state[playerid] == 1)
	{
		StopPhoneAnimation(playerid);
		format(string, sizeof string, "[SA News]: %s повесил(а) трубку", PlayerName(playerid));
		SendFactionMessage(9, 0x00C161AA, string);


		sfnews_line_busy = false;
		interview_state[playerid] = NO_TARGET;
		call_state[playerid] = 0;
		in_news_call[playerid] = false;


		if(sfnews_call_time[playerid] != 0)
		{
			sfnews_call_time[playerid] = 0;


			ShowMoneyChange(playerid, -call_cost[playerid]);
		}


		return 1;
	}


	if(call_state[playerid] == 9)
	{
		call_state[playerid] = 0;


		StopPhoneAnimation(playerid);


		return 1;
	}


	new caller = phone_partner[playerid];

	if(caller == NO_TARGET)
		return SendClientMessage(playerid, CGRADD, "Вам никто не звонил");


	SendClientMessage(caller, CBLUEE, "%s положил(а) трубку", PlayerName(playerid));
	StopPhoneAnimation(caller);
	StopPhoneAnimation(playerid);
	ShowMoneyChange(caller, -call_cost[caller]);
	ShowMoneyChange(playerid, -call_cost[playerid]);


	phone_partner[playerid] = NO_CALL;
	phone_partner[caller] = NO_CALL;
	call_time[playerid] = 0;
	call_time[caller] = 0;


	return 1;
}
