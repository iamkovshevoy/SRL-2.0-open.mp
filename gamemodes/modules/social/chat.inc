#if defined _srl_social_chat_included
	#endinput
#endif
#define _srl_social_chat_included

#include <YSI_Coding\y_hooks>

forward ContainsIpAddress(playerid, const string[]);

new department_chat_delay;
new last_chat_text[MAX_PLAYERS][145];
new bool:chat_enabled = true;

new non_rp_words[35][30] =
{
	"lvl",
	"лвл",
	"спавн",
	"скайп",
	"skype",
	"админ",
	"warn",
	"варн",
	"администратор",
	"читер",
	"читак",
	"читы",
	"собейт",
	"скрипт",
	"репорт",
	"донат",
	"яндекс",
	"сайт",
	"форум",
	"скиллы",
	"nonrp",
	"нонрп",
	"вконтакте",
	"эрпэ",
	"vk",
	"скрин",
	"офф",
	"афк",
	"afk",
	"тп",
	"samp",
	"самп",
	"rp",
	"role play",
	"payday"
};

new swear_words[32][32] =
{
	"хуй",
	"сука",
	"суки",
	"ебаные",
	"пизда",
	"тварь",
	"пидор",
	"пидар",
	"пидорас",
	"блять",
	"блядь",
	"долбаёб",
	"долбаеб",
	"гандон",
	"уёбок",
	"уебок",
	"пиздец",
	"ебало",
	"пидарас",
	"еблан",
	"ебать",
	"охуеть",
	"ебаться",
	"чмошник",
	"сучара",
	"казлина",
	".ru",
	"ебал",
	"даун",
	"пнх",
	"пидорасы",
	"пидр"
};

new web_sites[][] =
{
	".ws",
	".ru",
	".tk",
	".com",
	"www.",
	".org",
	".net",
	".cc",
	".рф",
	".by",
	".biz",
	".su",
	".info"
};

new ip_delimiters[] =
{
	'.',
	' ',
	',',
	'*',
	'/',
	';',
	'\\',
	'|'
};



hook OnSecond(hour, minute, second)
{
	if(department_chat_delay > 0)
		department_chat_delay -= 1;

	return 1;
}


hook OnPlayerSecond(playerid)
{
	if(!player_info[playerid][pd_muted])
		return 1;


	player_info[playerid][pd_mute_time] -= 1;

	if(player_info[playerid][pd_mute_time] <= 0)
	{
		player_info[playerid][pd_muted] = false;
		player_info[playerid][pd_mute_time] = 0;


		SendClientMessage(playerid, -1, "Вам включили чат. Пожалуйста больше не нарушайте правила");
	}


	return 1;
}


public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	if(!IsPlayerConnected(playerid))
		return 0;


	if(!is_logged_in[playerid])
	{
		SendClientMessage(playerid, 0xFF7979AA, "Пожалуйста авторизуйтесь или зарегистрируйтесь");

		return 0;
	}


	if(player_info[playerid][pd_admin_level] >= 1)
	{
		if(!admin_access[playerid])
		{
			ShowAdminLogin(playerid);

			return 0;
		}
	}


	if(command_flood_delay[playerid] > gettime())
	{
		SendClientMessage(playerid, CGRADD, "Нельзя использовать команду так быстро!");

		return 0;
	}


	if(Dialog_IsOpen(playerid))
	{
		GameTextForPlayer(playerid, "~r~Error", 3000, 1);

		return 0;
	}


	printf("CMD: %s: /%s", PlayerName(playerid), cmd);


	return 1;
}


public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
	return 1;
}


public OnPlayerText(playerid, text[])
{
	new word = GetGreeting(text);

	if(word != GREET_NONE)
	{
		if(word != GREET_SALUTE)
		{
			if(flood_delay[playerid] > gettime())
			{
				SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);

				return 0;
			}


			if(ShakeHands(playerid))
				return 0;
		}


		if(!CallLocalFunction("OnPlayerGreet", "ii", playerid, word))
			return 0;
	}


	if(TextEmote(playerid, text))
		return 0;


	if(!chat_enabled)
		return 1;


	SayText(playerid, text);


	return 0;
}


public OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)
{
	if(!IsPlayerConnected(playerid))
		return 1;
	#if defined SRL_DEBUG_CALLBACKS
		printf("OnPlayerClickPlayer Name: %s.", PlayerName(playerid));
	#endif
	if(!is_logged_in[playerid])
		return 1;


	if(!is_logged_in[clickedplayerid])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	new string[50];

	if(player_info[playerid][pd_faction] == F_INSTRUCTORS)
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, "Вам нужно начать рабочий день в автошколе");


		Dialog_Show(playerid, Dialog:InstructorMenu);


		selected_player[playerid] = clickedplayerid;
	}


	if(player_info[playerid][pd_admin_level] >= 2)
	{
		if(player_info[playerid][pd_faction] == F_NONE)
		{
			format(string, sizeof string, "/getstats %i", clickedplayerid);
			PC_EmulateCommand(playerid, string);
		}
	}


	if(player_info[playerid][pd_phone_book])
	{
		format(string, sizeof string, "/number %i", clickedplayerid);
		PC_EmulateCommand(playerid, string);
	}


	return 1;
}


public ContainsIpAddress(playerid, const string[])
{
	new
		is_in_number = false,
		string_begin,
		ip_digits = 0;

	for(new i = 0, text_length = strlen(string); i < text_length; i++)
	{
		if(string[i] <= '9' && string[i] >= '0')
		{
			if(!is_in_number)
			{
				is_in_number = true;
				string_begin = i;


				if(i == strlen(string) - 1)
				{
					ip_digits++;

					if(ip_digits > 3)
						return 1;
				}
			}

			else if(i == strlen(string) - 1)
			{
				new
					number_text[256],
					number;

				for(new j = string_begin; j < i + 1; j++)
					number_text[j - string_begin] = string[j];


				number_text[i - string_begin + 1] = 0;
				number = strval(number_text);

				if(number >= 0)
				{
					if(number < 256)
					{
						ip_digits++;

						if(ip_digits > 3)
							return 1;
					}
				}
			}
		}

		else if(is_in_number)
		{
			is_in_number = false;

			new
				number_text[256],
				number;

			for(new j = string_begin; j < i; j++)
				number_text[j - string_begin] = string[j];


			number_text[i - string_begin] = 0;
			number = strval(number_text);

			if(number >= 0 && number < 256)
			{
				ip_digits++;

				if(ip_digits > 3)
					return 1;
			}
			else
				ip_digits = 0;
		}
	}

	return 0;
}



stock CensorText(text[])
{
	for(new s; s < sizeof swear_words; s++)
	{
		new pos;

		while((pos = strfind(text, swear_words[s], true)) != -1)
		{
			for(new i = pos, j = pos + strlen(swear_words[s]); i < j; i++)
				text[i] = '*';
		}
	}
}


stock HasManyDigits(const text[])
{
	new count;

	for(new i, text_length = strlen(text); i < text_length; i++)
	{
		if(text[i] < '0')
			continue;


		if(text[i] > '9')
			continue;


		if(++count <= 5)
			continue;


		return 1;
	}

	return 0;
}


stock GetGreeting(const text[])
{
	if(strcmp(text, "привет", true) == 0)
		return GREET_HELLO;


	if(strcmp(text, "здравия", true) == 0)
		return GREET_SALUTE;


	if(strcmp(text, "ку", true) == 0 || strcmp(text, "хай", true) == 0 || strcmp(text, "q", true) == 0)
		return GREET_OTHER;


	return GREET_NONE;
}


stock ShakeHands(playerid)
{
	new suspect = GetClosestPlayer(playerid);

	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || GetPlayerState(suspect) != PLAYER_STATE_ONFOOT)
		return 0;


	if(!IsPlayerNearPlayer(3.0, playerid, suspect) || player_info[playerid][pd_faction] != player_info[suspect][pd_faction])
		return 0;


	new string[80];

	format(string, sizeof string, "%s пожал(а) руку %s'у", PlayerName(playerid), PlayerName(suspect));
	SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	ApplyAnimation(playerid, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, SYNC_ALL);
	ApplyAnimation(suspect, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, SYNC_ALL);


	flood_delay[playerid] = gettime() + 5;


	return 1;
}


stock PlayerEmote(playerid, const action[], Float:distance = 20.0)
{
	new string[100];

	format(string, sizeof string, "%s %s", PlayerName(playerid), action);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	SetPlayerChatBubble(playerid, action, CPURPLE, distance, 10000);

	return 1;
}


stock TextEmote(playerid, const text[])
{
	new bool:woman = (player_info[playerid][pd_sex] == 2);

	if(strcmp(text, "(", true) == 0)
		return (PlayerEmote(playerid, woman ? "расстроилась" : "расстроился"), true);


	if(strcmp(text, "((", true) == 0)
		return (PlayerEmote(playerid, woman ? "сильно расстроилась" : "сильно расстроился"), true);


	new smile_text;

	if(strcmp(text, "xd", true) == 0 || strcmp(text, ":в", true) == 0)
		smile_text = 1;

	else if(strcmp(text, "чВ", true) == 0 || strcmp(text, "хд", true) == 0 || strcmp(text, "xDD", true) == 0)
		smile_text = 2;

	else if(strcmp(text, ")", true) == 0 || strcmp(text, "))", true) == 0)
		smile_text = 3;

	else if(strcmp(text, ":D", true) == 0)
		smile_text = 4;

	else
		return 0;


	if(flood_delay[playerid] > gettime())
	{
		SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);

		return 1;
	}


	flood_delay[playerid] = gettime() + 3;


	switch(smile_text)
	{
		case 1:
			PlayerEmote(playerid, "смеётся", 30.0);

		case 2:
		{
			PlayerEmote(playerid, "валяется от смеха");


			if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || IsPlayerPlayingAnimation(playerid, "handscower"))
				return 1;


			ApplyAnimation(playerid, "FINALE", "FIN_Land_Die", 4.1, false, true, true, true, 1, SYNC_ALL);
			SetTimerEx("StandPlayerUp", 800, false, "%i", playerid);
		}

		case 3:
			PlayerEmote(playerid, "улыбается");

		case 4:
			PlayerEmote(playerid, "хохочет во весь голос");
	}


	return 1;
}


stock SayText(playerid, const text[])
{
	new string[156];

	if(gagged[playerid])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid, "Мычит", CPURPLE, 20.0, 10000);

		return 0;
	}


	if(player_info[playerid][pd_level] <= 2)
	{
		new same_chars;

		for(new i, text_length = strlen(text); i < text_length; i++)
		{
			if(last_chat_text[playerid][i] == text[i])
				same_chars++;
		}


		if(same_chars == strlen(text))
		{
			SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);

			return 0;
		}
	}


	for(new s; s < sizeof non_rp_words; s++)
	{
		if(strfind(text, non_rp_words[s], true) == -1)
			continue;


		format(string, sizeof string, "/b %s", text);
		PC_EmulateCommand(playerid, string);


		return 0;
	}


	if(player_info[playerid][pd_level] < 3)
	{
		if(HasManyDigits(text))
			return 0;
	}


	strmid(last_chat_text[playerid], text, 0, 144, 145);
	format(string, sizeof string, "- %s: %s", PlayerName(playerid), text);
	SetPlayerChatBubble(playerid, text, CBLUEE, 20.0, 10000);
	SendProximityMessage(20.0, playerid, string, CFADE1, CFADE2, CFADE3, CFADE4, CFADE5);


	flood_delay[playerid] = gettime() + 3;


	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(IsPlayerPlayingAnimation(playerid, "handscower"))
			return 0;


		if(IsPlayerPlayingAnimation(playerid, "crry_prtial"))
			return 0;


		if(drug_withdrawal[playerid])
			return 0;


		if(anim_active[playerid])
			return 0;


		if(carrying_ore[playerid])
			return 0;


		switch(player_info[playerid][pd_faction])
		{
			case 12:
				ApplyAnimation(playerid, "GANGS", "prtial_gngtlkH", 4.1, false, true, true, true, 1, SYNC_ALL);

			case 15:
				ApplyAnimation(playerid, "GANGS", "prtial_gngtlkG", 4.1, false, true, true, true, 1, SYNC_ALL);

			case 17:
				ApplyAnimation(playerid, "GANGS", "prtial_gngtlkB", 4.1, false, true, true, true, 1, SYNC_ALL);

			case 18, 13:
				ApplyAnimation(playerid, "GANGS", "prtial_gngtlkF", 4.1, false, true, true, true, 1, SYNC_ALL);

			default:
				ApplyAnimation(playerid, "PED", "IDLE_CHAT", 4.1, false, true, true, true, 1, SYNC_ALL);
		}


		new anim_seconds = strlen(text);

		SetTimerEx("ClearPlayerAnimation", 130 * anim_seconds, false, "i", playerid);
	}


	return 1;
}


stock ContainsWebSite(const string[])
{
	for(new i = 0; i < sizeof web_sites; i++)
	{
		if(strfind(string, web_sites[i], true) != -1)
			return 1;
	}

	return 0;
}


stock IsIpAddress(const line[])
{
	for(new ip_parts[4]; ip_parts[0] != strlen(line) + 1; ip_parts[0]++)
	{
		switch(line[ip_parts[0]])
		{
			case '.', ' ', ':', ',', '*', '/', ';', '\\', '|':
				continue;

			case '0'..'9':
				ip_parts[1]++;
		}


		if(ip_parts[1] == 1)
			ip_parts[2] = ip_parts[0];


		if(ip_parts[1] >= 8)
		{
			new
				ip_text[16],
				octets[4][4];

			ip_parts[3] = ip_parts[0] + 8;

			strmid(ip_text, line, ip_parts[2], ip_parts[3], 16);

			for(new i = strlen(ip_text); i > 8; i--)
			{
				switch(ip_text[i])
				{
					case '0'..'9', '.', ' ', ':', ',', '*', '/', ';', '\\', '|':
						continue;

					default:
						ip_text[i] = 0;
				}
			}


			for(new i = 0; i < sizeof ip_delimiters; i++)
			{
				SplitString(ip_text, octets, ip_delimiters[i]);

				if(strlen(octets[0]) == 1 || strlen(octets[1]) == 1 || strlen(octets[2]) == 1 || strlen(octets[3]) == 1)
					continue;


				if(strlen(octets[0]) > 3 || strlen(octets[1]) > 3 || strlen(octets[2]) > 3)
					continue;
				else
					return 1;
			}
		}
	}

	return 0;
}


stock MutePlayerForAdvert(playerid)
{
	if(player_info[playerid][pd_level] > 2)
		return SendClientMessage(playerid, CORANGE, "Ваше сообщение похоже на рекламу, отправка невозможна");


	new string[50];

	format(string, sizeof string, "%s[%i] получил(а) бан чата на 3 часа", PlayerName(playerid), playerid);
	SendAdminMessage(CORANGE, string, 1);


	player_info[playerid][pd_mute_time] = 10800;
	player_info[playerid][pd_muted] = true;


	SendClientMessage(playerid, CORANGE, "Вы получили бан чата на 3 часа.");
	SendClientMessage(
		playerid,
		CORANGE,
		"Если вы считаете, что получили его ошибочно, свяжитесь с администрацией /menu - Сообщение администрации."
	);


	return 1;
}


stock SendOocMessage(color, const string[])
{
	foreach(new i : Player)
	{
		if(!is_logged_in[i])
			continue;


		SendClientMessage(i, color, string);
	}

	return 1;
}



alias:ooc("o")
CMD:ooc(playerid, const params[])
{
	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");


	if(ooc_disabled)
	{
		if(player_info[playerid][pd_admin_level] < 3)
			return SendClientMessage(playerid, CGRADD, "Общий чат выключен администратором.");
	}


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/o)oc [текст]");


	SendClientMessageToAll(COOC, "(( %s[%i]: %s ))", PlayerName(playerid), playerid, result);


	flood_delay[playerid] = gettime() + 5;


	return 1;
}


CMD:me(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_level] < 5)
	{
		if(flood_delay[playerid] > gettime())
			return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
	}


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /me [действие]");


	if(player_info[playerid][pd_level] < 3)
	{
		new count;

		for(new i, text_length = strlen(params); i < text_length; i++)
		{
			if(params[i] < '0')
				continue;


			if(params[i] > '9')
				continue;


			count++;

			if(count > 5)
				return 1;
		}
	}


	if(IsIpAddress(result) || ContainsWebSite(result))
		return MutePlayerForAdvert(playerid);


	format(string, sizeof string, "%s %s", PlayerName(playerid), result);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	SetPlayerChatBubble(playerid, result, CPURPLE, 20.0, 10000);


	flood_delay[playerid] = gettime() + 3;


	return 1;
}


alias:shout("s")
CMD:shout(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_faction] == F_NONE)
	{
		if(player_info[playerid][pd_level] < 3)
			return SendClientMessage(playerid, CGRADD, "Чтобы крикнуть, вам необходим 3 уровень");
	}


	if(gagged[playerid])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid, "Мычит", CPURPLE, 20.0, 10000);

		return 1;
	}


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(IsIpAddress(result) || ContainsWebSite(result))
		return MutePlayerForAdvert(playerid);


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/s)hout [текст]");


	new player_name[MAX_PLAYER_NAME + 1];

	GetPlayerName(playerid, player_name, MAX_PLAYER_NAME);

	new pos;

	while((pos = strfind(player_name, "_", true)) != -1)
	{
		for(new i = pos, j = pos + strlen("_"); i < j; i++)
			player_name[i] = ' ';
	}


	format(string, sizeof string, "- %s крикнул(а): %s!", player_name, result);
	SendProximityMessage(40.0, playerid, string, -1, -1, -1, CFADE1, CFADE2);
	SetPlayerChatBubble(playerid, result, CYELLOW, 30.0, 10000);


	flood_delay[playerid] = gettime() + 3;


	if(IsPlayerPlayingAnimation(playerid, "handscower"))
		return 1;


	if(IsPlayerPlayingAnimation(playerid, "crry_prtial"))
		return 1;


	if(drug_withdrawal[playerid])
		return 1;


	if(anim_active[playerid])
		return 1;


	if(carrying_ore[playerid])
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		ApplyAnimation(playerid, "ON_LOOKERS", "shout_01", 6000.9, false, false, false, false, 0, SYNC_ALL);


	return 1;
}


alias:megaphone("m")
CMD:megaphone(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(player_info[playerid][pd_faction] == F_LSPD || player_info[playerid][pd_faction] == F_FBI || player_info[playerid][pd_faction] == F_ARMY_SF || player_info[playerid][pd_faction] == F_ARMY_LV || player_info[playerid][pd_faction] == F_LVPD || player_info[playerid][pd_faction] == F_SFPD)
	{
		new result[64];

		sscanf(params, "S()[64]", result);

		new vehicle_id = GetPlayerVehicleID(playerid);

		if(isnull(result))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/m)egaphone [текст]");


		switch(player_info[playerid][pd_faction])
		{
			case 2:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(vehicle_id >= fbi_vehicles[0])
				{
					if(vehicle_id <= fbi_vehicles[13])
					{
						format(string, sizeof string, "Мегафон: Агент FBI %s: %s", PlayerName(playerid), result);
						SendProximityMessage(50.0, playerid, string, CYELLOW, CYELLOW, CYELLOW, CYELLOW, CYELLOW);
					}
				}
			}

			case 21, 10, 1:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(vehicle_id >= lvpd_vehicles[0] && vehicle_id <= lvpd_vehicles[18] || vehicle_id >= sfpd_vehicles[0] && vehicle_id <= sfpd_vehicles[28] || vehicle_id >= lspd_vehicles[0] && vehicle_id <= lspd_vehicles[26])
				{
					format(string, sizeof string, "Мегафон: Полицейский %s: %s", PlayerName(playerid), result);
					SendProximityMessage(50.0, playerid, string, CYELLOW, CYELLOW, CYELLOW, CYELLOW, CYELLOW);
				}
			}

			case 19, 3:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(vehicle_id >= army_lv_vehicles[0] && vehicle_id <= army_lv_vehicles[36] || vehicle_id >= army_sf_vehicles[0] && vehicle_id <= army_sf_vehicles[31])
				{
					format(string, sizeof string, "Мегафон: Солдат %s: %s", PlayerName(playerid), result);
					SendProximityMessage(50.0, playerid, string, CYELLOW, CYELLOW, CYELLOW, CYELLOW, CYELLOW);
				}
			}

			default:
				SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
		}
	}
	else
		return 1;


	return 1;
}


alias:family("f")
CMD:family(playerid, const params[])
{
	new string[160];

	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(gagged[playerid])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/f)amily [текст]");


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


	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	switch(player_info[playerid][pd_faction])
	{
		case 5:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Дон %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Консильери %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Младший Босс %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Капо %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Сотто-Капо %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Боец %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Солдато %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Сомбаттенте %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Ассосиатоёр %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Новицио %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 8:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 5:
					format(string, sizeof string, "[F]: Директор %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Зам. директора %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Крупье %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Охранник %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Чипер %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 6:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Кумитё %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Оябун-кобун %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Cайко комон %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Оядзи %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Камбу %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Со-хобунтё %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Вакагасира %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Сятейгасира %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Кёдай %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Вакасю %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 9, 16, 20:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Ген. Директор %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Программный Директор %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Технический Директор %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Главный Редактор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Редактор %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Менеджер %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Ведущий %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Репортёр %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Звукооператор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Стажер %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 11:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 8:
					format(string, sizeof string, "[F]: Управляющий %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Директор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Старший менеджер %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Мл. менеджер %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Координатор %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Инструктор %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Экзаменатор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Стажёр %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 12:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Биг Вилли %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Райч Нига %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Фолкс %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Федерал Блок %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Гангстер %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Ап Бро %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Гун брo %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Крэкер  %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Младший Нига %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Блайд %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 15:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Мэд Дог %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Легенда %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Де Кинг %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Мобста %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: О.Г. %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Гангста %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Юонг %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Килла %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Хастла %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Плэйя %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 14:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Авторитет %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Вор в законе %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Вор %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Браток %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Свояк %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Блатной %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Барыга %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Бык %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Фраер %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Шнырь %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 4:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 9:
					format(string, sizeof string, "[F]: Президент %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Вице-президент %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Treasurer %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Sergeant At Arms %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Road Captain %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Member %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Prospect %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Hang around %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Support %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 17:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Падре %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Нестро %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Тесосеро %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Инвасор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Сабио %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Мирандо %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Лас Геррас %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Геттор %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Тирадор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Перро %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 18:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Падре %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Аджунто %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Ауторидад %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Бандидо %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: Эрмано %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Джуниор %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Мачo %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Амиго  %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Новато %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Ладрон %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 13:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[F]: Падре %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[F]: Падрино %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[F]: Лидер VEG %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[F]: Ассосиато %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[F]: VEG %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[F]: Амиго %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[F]: Верификадо %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[F]: Локал %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[F]: Криминаль %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[F]: Новато %s: %s", PlayerName(playerid), result);
			}


			SendFactionMessage(player_info[playerid][pd_faction], 0x00BBBBAA, string);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		default:
			SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}


	return 1;
}


CMD:rb(playerid, const params[])
{
	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(gagged[playerid])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid, "Мычит", CPURPLE, 20.0, 10000);

		return 1;
	}


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /rb [текст]");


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


	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	new chat_command[150];

	format(chat_command, sizeof chat_command, "/r (( %s ))", result);
	PC_EmulateCommand(playerid, chat_command);


	return 1;
}


CMD:fb(playerid, const params[])
{
	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(gagged[playerid])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid, "Мычит", CPURPLE, 20.0, 10000);

		return 1;
	}


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /fb [текст]");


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


	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	new chat_command[150];

	format(chat_command, sizeof chat_command, "/f (( %s ))", result);
	PC_EmulateCommand(playerid, chat_command);


	return 1;
}


alias:radio("r")
CMD:radio(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(gagged[playerid])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У вас кляп во рту, вы не можете говорить");
		SetPlayerChatBubble(playerid, "Мычит", CPURPLE, 20.0, 10000);

		return 1;
	}


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/r)adio [текст]");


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


	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	switch(player_info[playerid][pd_faction])
	{
		case 1, 10, 21:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 15:
					format(string, sizeof string, "[R]: Шериф %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[R]: Полковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[R]: Подполковник %s: %s.", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[R]: Майор %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[R]: Капитан %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[R]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[R]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[R]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[R]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[R]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[R]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[R]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[R]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[R]: Офицер %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[R]: Кадет %s: %s", PlayerName(playerid), result);
			}


			SendRadioMessage(player_info[playerid][pd_faction], TEAM_BLUE_COLOR, string);
			SetPlayerChatBubble(playerid, "достал(а) рацию", CPURPLE, 20.0, 10000);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 7:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 7:
					format(string, sizeof string, "[R]: Губернатор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[R]: Заместитель %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[R]: Член ФССП %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[R]: Начальник охраны %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[R]: Охранник %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[R]: Адвокат %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[R]: Секретарь %s: %s", PlayerName(playerid), result);
			}


			SendRadioMessage(7, TEAM_BLUE_COLOR, string);
			SetPlayerChatBubble(playerid, "достал(а) рацию", CPURPLE, 20.0, 10000);


			return 1;
		}

		case 2:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[R]: Директор FBI %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[R]: Зам.Директора FBI %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[R]: Инспектор %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[R]: Глава отдела CID %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[R]: Глава отдела GNC %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[R]: Агент отдела CID %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[R]: Агент отдела GNC %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[R]: Мл. Агент %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[R]: Дежурный %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[R]: Стажёр %s: %s", PlayerName(playerid), result);
			}


			SendRadioMessage(2, TEAM_BLUE_COLOR, string);
			SetPlayerChatBubble(playerid, "достал(а) рацию", CPURPLE, 20.0, 10000);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case 3, 19:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 16:
					format(string, sizeof string, "[R]: Генерал %s: %s", PlayerName(playerid), result);

				case 15:
					format(string, sizeof string, "[R]: Полковник %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[R]: Подполковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[R]: Майор %s: %s", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[R]: Капитан %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[R]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[R]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[R]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[R]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[R]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[R]: Старшина %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[R]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[R]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[R]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[R]: Ефрейтор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[R]: Рядовой %s: %s", PlayerName(playerid), result);
			}


			SendRadioMessage(player_info[playerid][pd_faction], TEAM_BLUE_COLOR, string);
			SetPlayerChatBubble(playerid, "достал(а) рацию", CPURPLE, 20.0, 10000);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		case F_MEDICS:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 9:
					format(string, sizeof string, "[R]: Глав. Врач %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[R]: Зам.глав врача %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[R]: Хирург %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[R]: Психолог %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[R]: Доктор %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[R]: Спасатель %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[R]: Мед.брат %s: %s. ", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[R]: Санитар %s: %s. ", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[R]: Интерн %s: %s", PlayerName(playerid), result);
			}


			SendRadioMessage(player_info[playerid][pd_faction], TEAM_BLUE_COLOR, string);
			SetPlayerChatBubble(playerid, "достал(а) рацию", CPURPLE, 20.0, 10000);


			flood_delay[playerid] = gettime() + 3;


			return 1;
		}

		default:
			SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}


	return 1;
}


alias:departments("d")
CMD:departments(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, "Вы не уполномочены писать в департамент.");


	if(department_chat_delay > 0)
	{
		return SendClientMessage(
			playerid,
			CGRADD,
			"Сообщение можно отправить через %i секунд(ы)",
			department_chat_delay
		);
	}


	new result[64];

	sscanf(params, "S()[64]", result);

	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/d)epartments [текст]");


	switch(player_info[playerid][pd_faction])
	{
		case 11:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 8:
					format(string, sizeof string, "[Автошкола]: Управляющий %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[Автошкола]: Директор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[Автошкола]: Старший менеджер %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[Автошкола]: Мл. менеджер %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[Автошкола]: Координатор %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[Автошкола]: Инструктор %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[Автошкола]: Экзаменатор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[Автошкола]: Стажёр %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 1:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 15:
					format(string, sizeof string, "[LSPD]: Шериф %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[LSPD]: Полковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[LSPD]: Подполковник %s: %s.", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[LSPD]: Майор %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[LSPD]: Капитан %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[LSPD]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[LSPD]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[LSPD]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[LSPD]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[LSPD]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[LSPD]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[LSPD]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[LSPD]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[LSPD]: Офицер %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[LSPD]: Кадет %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 10:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 15:
					format(string, sizeof string, "[SFPD]: Шериф %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[SFPD]: Полковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[SFPD]: Подполковник %s: %s.", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[SFPD]: Майор %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[SFPD]: Капитан %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[SFPD]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[SFPD]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[SFPD]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[SFPD]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[SFPD]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[SFPD]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[SFPD]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[SFPD]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[SFPD]: Офицер %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[SFPD]: Кадет %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case F_MEDICS:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 9:
					format(string, sizeof string, "[МЧС]: Глав. Врач %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[МЧС]: Зам.глав врача %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[МЧС]: Хирург %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[МЧС]: Психолог %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[МЧС]: Доктор %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[МЧС]: Спасатель %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[МЧС]: Мед.брат %s: %s. ", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[МЧС]: Санитар %s: %s. ", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[МЧС]: Интерн %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 21:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 15:
					format(string, sizeof string, "[LVPD]: Шериф %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[LVPD]: Полковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[LVPD]: Подполковник %s: %s.", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[LVPD]: Майор %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[LVPD]: Капитан %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[LVPD]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[LVPD]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[LVPD]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[LVPD]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[LVPD]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[LVPD]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[LVPD]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[LVPD]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[LVPD]: Офицер %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[LVPD]: Кадет %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 2:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 10:
					format(string, sizeof string, "[ФБР]: Директор %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[ФБР]: Зам.Директора %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[ФБР]: Инспектор %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[ФБР]: Глава отдела CID %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[ФБР]: Глава отдела GNC %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[ФБР]: Агент отдела CID %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[ФБР]: Агент отдела GNC %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[ФБР]: Мл. Агент %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[ФБР]: Дежурный %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[ФБР]: Стажёр %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 3:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 16:
					format(string, sizeof string, "[ВМФ]: Генерал %s: %s", PlayerName(playerid), result);

				case 15:
					format(string, sizeof string, "[ВМФ]: Полковник %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[ВМФ]: Подполковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[ВМФ]: Майор %s: %s", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[ВМФ]: Капитан %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[ВМФ]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[ВМФ]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[ВМФ]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[ВМФ]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[ВМФ]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[ВМФ]: Старшина %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[ВМФ]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[ВМФ]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[ВМФ]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[ВМФ]: Ефрейтор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[ВМФ]: Рядовой %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 19:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 16:
					format(string, sizeof string, "[Армия ЛВ]: Генерал %s: %s", PlayerName(playerid), result);

				case 15:
					format(string, sizeof string, "[Армия ЛВ]: Полковник %s: %s", PlayerName(playerid), result);

				case 14:
					format(string, sizeof string, "[Армия ЛВ]: Подполковник %s: %s", PlayerName(playerid), result);

				case 13:
					format(string, sizeof string, "[Армия ЛВ]: Майор %s: %s", PlayerName(playerid), result);

				case 12:
					format(string, sizeof string, "[Армия ЛВ]: Капитан %s: %s", PlayerName(playerid), result);

				case 11:
					format(string, sizeof string, "[Армия ЛВ]: Ст. Лейтенант %s: %s", PlayerName(playerid), result);

				case 10:
					format(string, sizeof string, "[Армия ЛВ]: Лейтенант %s: %s", PlayerName(playerid), result);

				case 9:
					format(string, sizeof string, "[Армия ЛВ]: Мл. Лейтенант %s: %s", PlayerName(playerid), result);

				case 8:
					format(string, sizeof string, "[Армия ЛВ]: Ст. Прапорщик %s: %s", PlayerName(playerid), result);

				case 7:
					format(string, sizeof string, "[Армия ЛВ]: Прапорщик %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[Армия ЛВ]: Старшина %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[Армия ЛВ]: Ст. Сержант %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[Армия ЛВ]: Сержант %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[Армия ЛВ]: Мл. Сержант %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[Армия ЛВ]: Ефрейтор %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[Армия ЛВ]: Рядовой %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		case 7:
		{
			if(!on_duty[playerid])
				return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


			switch(player_info[playerid][pd_rank])
			{
				case 7:
					format(string, sizeof string, "[Мэрия]: Губернатор %s: %s", PlayerName(playerid), result);

				case 6:
					format(string, sizeof string, "[Мэрия]: Заместитель %s: %s", PlayerName(playerid), result);

				case 5:
					format(string, sizeof string, "[Мэрия]: Член ФССП %s: %s", PlayerName(playerid), result);

				case 4:
					format(string, sizeof string, "[Мэрия]: Начальник Охраны %s: %s", PlayerName(playerid), result);

				case 3:
					format(string, sizeof string, "[Мэрия]: Охранник %s: %s", PlayerName(playerid), result);

				case 2:
					format(string, sizeof string, "[Мэрия]: Адвокат %s: %s", PlayerName(playerid), result);

				case 1:
					format(string, sizeof string, "[Мэрия]: Секретарь %s: %s", PlayerName(playerid), result);
			}


			SendTeamMessage(CALLDEPT, string);


			return department_chat_delay = 30;
		}

		default:
			SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат");
	}


	return 1;
}


CMD:chat(playerid, const params[])
{
	if(!(player_info[playerid][pd_admin_level] >= 2))
		return 0;


	if(!admin_hears_all[playerid])
	{
		admin_hears_all[playerid] = 1;


		SendClientMessage(playerid, CGRADD, "Вы можете видеть чат");
	}

	else if(admin_hears_all[playerid])
	{
		(admin_hears_all[playerid] = 0);
		SendClientMessage(playerid, CGRADD, "Вы не можете видеть чат");
	}


	return 1;
}


CMD:id(playerid, const params[])
{
	new
		tmp[128],
		text[30];

	if(sscanf(params, "s[128]", tmp))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /id [Ник / Часть ника]");


	SendClientMessage(playerid, -1, "Результаты поиска: %.100s", tmp);


	foreach(new i : Player)
	{
		if(strfind(PlayerName(i), tmp, true) != -1)
		{
			if(afk_data[i][ad_seconds] > 1)
				text = "[AFK]";
			else
				text = " ";


			SendClientMessage(playerid, -1, "{24F04D}[%i] {FFFFFF}%s %s{FFFFFF}", i, PlayerName(i), text);
		}
	}


	return 1;
}


CMD:b(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	new result[64];

	sscanf(params, "S()[64]", result);

	if(IsIpAddress(params) || ContainsWebSite(params))
		return MutePlayerForAdvert(playerid);


	if(player_info[playerid][pd_level] < 3)
	{
		new count;

		for(new i, text_length = strlen(params); i < text_length; i++)
		{
			if(params[i] < '0')
				continue;


			if(params[i] > '9')
				continue;


			count++;

			if(count > 5)
				return 1;
		}
	}


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /b [текст]");


	new player_name[MAX_PLAYER_NAME + 1];

	GetPlayerName(playerid, player_name, MAX_PLAYER_NAME);

	new pos;

	while((pos = strfind(player_name, "_", true)) != -1)
	{
		for(new i = pos, j = pos + strlen("_"); i < j; i++)
			player_name[i] = ' ';
	}


	format(string, sizeof string, "%s[%i]: {FFFFFF}(( {C9BFC3}%s {FFFFFF}))", player_name, playerid, result);
	SendProximityMessage(10.0, playerid, string, -1, -1, -1, -1, -1);


	flood_delay[playerid] = gettime() + 3;


	return 1;
}


CMD:do(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	new result[64];

	sscanf(params, "S()[64]", result);

	if(IsIpAddress(result) || ContainsWebSite(result))
		return MutePlayerForAdvert(playerid);


	if(player_info[playerid][pd_level] < 3)
	{
		new count;

		for(new i, text_length = strlen(params); i < text_length; i++)
		{
			if(params[i] < '0')
				continue;


			if(params[i] > '9')
				continue;


			count++;

			if(count > 5)
				return 1;
		}
	}


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /do [действие]");


	format(string, sizeof string, "%s (( %s ))", result, PlayerName(playerid));
	SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:try(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return 1;
	}


	new result[64];

	sscanf(params, "S()[64]", result);

	if(IsIpAddress(result) || ContainsWebSite(result))
		return MutePlayerForAdvert(playerid);


	if(player_info[playerid][pd_level] < 3)
	{
		new count;

		for(new i, text_length = strlen(params); i < text_length; i++)
		{
			if(params[i] < '0')
				continue;


			if(params[i] > '9')
				continue;


			count++;

			if(count > 5)
				return 1;
		}
	}


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /try [действие]");


	new chance = random(50);

	if(chance < 25)
	{
		format(string, sizeof string, "%s попытался(ась) %s | {F71414}Неудачно", PlayerName(playerid), result);
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	}

	else if(chance >= 25)
	{
		format(string, sizeof string, "%s попытался(ась) %s | {54F714}Удачно", PlayerName(playerid), result);
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	}


	return 1;
}
