#if defined _srl_player_security_included
	#endinput
#endif
#define _srl_player_security_included

#include <YSI_Coding\y_hooks>

forward OnPinChangeCheck(playerid, session_id, bool:success);
forward OnPinDisableCheck(playerid, session_id, bool:success);
forward OnOldPasswordCheck(playerid, session_id, bool:success);

static email_flood_delay[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	email_flood_delay[playerid] = 0;

	return 1;
}


public OnPinChangeCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	if(success)
	{
		return Dialog_Open(
			playerid,
			Dialog:PinChangeOld,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Cмена ключа безопасности:",
			"Введите новый ключ безопасности в строчку ниже:",
			"Изменить",
			BUTTON_BACK
		);
	}


	return Dialog_Open(
		playerid,
		Dialog:PinChangeNew,
		DIALOG_STYLE_PASSWORD,
		MSG_ERROR,
		"Ключ безопасности неверный!\nВведите свой текущий ключ безопасности в строчку ниже: ",
		BUTTON_OK,
		BUTTON_BACK
	);
}


public OnPinDisableCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	if(success)
	{
		player_info[playerid][pd_ip_check] = false;


		SendClientMessage(playerid, CRED, "Привязка по IP отключена");


		return 1;
	}


	return Dialog_Open(
		playerid,
		Dialog:PinDisable,
		DIALOG_STYLE_PASSWORD,
		MSG_ERROR,
		"Введите свой текущий ключ безопасности в строчку ниже: ",
		BUTTON_OK,
		BUTTON_BACK
	);
}


public OnOldPasswordCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	if(success)
	{
		return Dialog_Open(
			playerid,
			Dialog:PassChangeOld,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Смена пароля:",
			"Введите новый пароль, в строчку ниже",
			"Изменить",
			BUTTON_BACK
		);
	}


	return Dialog_Open(
		playerid,
		Dialog:PassChangeNew,
		DIALOG_STYLE_INPUT,
		MSG_ERROR,
		"Пароль неверный!\nВведите свой текущий пароль в строчку ниже: ",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}



DialogResponse:PassChangeOld(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PassChangeOld,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Смена пароля",
			"Чтобы не подвергнуть аккаунт взлому, рекомедуем придумать трудный пароль.\nСодержащий набор букв и цифр",
			"Изменить",
			BUTTON_BACK
		);
	}


	for(new i = strlen(inputtext); i != 0; --i)
	{
		switch(inputtext[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
			{
				return Dialog_Open(
					playerid,
					Dialog:PassChangeOld,
					DIALOG_STYLE_MSGBOX,
					MSG_ERROR,
					"{1BE028}Введёный вами пароль содержит русские буквы!\nСмените раскладку клавиатуры!",
					"Повтор",
					""
				);
			}
		}
	}


	Account_SetHash(PlayerName(playerid), "password_hash", inputtext);
	SendClientMessage(playerid, CBLUEE, "Ваш новый пароль: {FFFFFF}%s", inputtext);
	SendClientMessage(playerid, CGREEN, "Нажмите клавишу F8, чтобы сделать скриншот");


	return 1;
}


DialogResponse:PassChangeNew(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PassChangeNew,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Смена пароля:",
			" Введите свой текущий пароль в строчку ниже: ",
			BUTTON_NEXT,
			BUTTON_BACK
		);
	}


	Account_VerifyHash(playerid, PlayerName(playerid), "password_hash", inputtext, "OnOldPasswordCheck");


	return 1;
}


DialogResponse:PinDisable(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PinDisable,
			DIALOG_STYLE_PASSWORD,
			"{30C3F0}Ключ безопасности:",
			" Введите свой текущий ключ безопасности в строчку ниже: ",
			BUTTON_OK,
			BUTTON_BACK
		);
	}


	new name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);
	Account_VerifyHash(playerid, name, "pin_hash", inputtext, "OnPinDisableCheck");


	return 1;
}


DialogResponse:PinChangeOld(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PinChangeOld,
			DIALOG_STYLE_PASSWORD,
			"{30C3F0}Ключ безопасности:",
			"Введите новый ключ безопасности в строчку ниже:",
			BUTTON_OK,
			BUTTON_BACK
		);
	}


	if(strlen(inputtext) < 5 || strlen(inputtext) > 15)
	{
		return Dialog_Open(
			playerid,
			Dialog:PinChangeOld,
			DIALOG_STYLE_MSGBOX,
			MSG_ERROR,
			"Длина ключа должна быть от 5 до 15 символов!",
			"Повтор",
			""
		);
	}


	new name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);
	Account_SetHash(name, "pin_hash", inputtext);


	player_info[playerid][pd_ip_check] = true;


	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы привязали свой IP к аккаунту. Ваш новый ключ безопасности: {FFFFFF}%s",
		inputtext
	);
	SendClientMessage(playerid, CGREEN, "Нажмите клавишу F8, чтобы сделать скриншот");


	return 1;
}


DialogResponse:PinChangeNew(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:PinChangeNew,
			DIALOG_STYLE_PASSWORD,
			"{30C3F0}Ключ безопасности:",
			" Введите свой текущий ключ безопасности в строчку ниже: ",
			BUTTON_OK,
			BUTTON_BACK
		);
	}


	Account_VerifyHash(playerid, PlayerName(playerid), "pin_hash", inputtext, "OnPinChangeCheck");


	return 1;
}


DialogCreate:SecurityMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:SecurityMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Безопасность:",
		"{F7972F}- Изменить пароль\n{1BF555}- Подтвердить E-Mail адрес\n{9CB8A3}- Изменить адрес электронной почты\n{2380FA}- Статистика безопасности\n- INFO",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:SecurityMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	if(!response)
		return callcmd::menu(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			if(!player_info[playerid][pd_email_verified])
				return SendClientMessage(playerid, CYELLOW, "У вас не подтвержден E-Mail адрес на данном аккаунте");


			Dialog_Open(
				playerid,
				Dialog:PassChangeNew,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Смена пароля:",
				"Введите свой текущий пароль в строчку ниже: ",
				BUTTON_NEXT,
				BUTTON_BACK
			);


			return 1;
		}

		case 1:
		{
			if(player_info[playerid][pd_email_verified])
				return SendClientMessage(playerid, CYELLOW, "Ваш E-Mail адрес уже подтвержден");


			if(email_flood_delay[playerid] > gettime())
			{
				return SendClientMessage(
					playerid,
					0xFF7979AA,
					"Вы производите слишком частый запрос. Пожалуйста, подождите 10 cекунд"
				);
			}


			new email[50];

			if(Account_Exists(PlayerName(playerid)))
			{
				new account = Account_Open(PlayerName(playerid));

				Account_GetString(account, "email", email);
				Account_Close(account);
			}


			if(Mail_Exists(email))
				return SendClientMessage(playerid, CORANGE, "Данный E-Mail уже зарегестрирован и подтвержден");


			new
				mail_text[280],
				random_index = random(8999) + 1000;

			email_code[playerid] = random_index;


			format(
				mail_text,
				sizeof mail_text,
				"Это письмо отпавлено сервером "NAME_SERVER".\n\nВаш ключ подтверждения: %i\n\nЧтобы подтвердить E-Mail адрес, введите данный ключ в окошко в игре.\n\nАдминистрация SRL.",
				random_index
			);
			SendMail(email, "info@srl.ru", "SRL SERVER", "Activation Key", mail_text);
			Dialog_Open(
				playerid,
				Dialog:EmailConfirm,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Подтверждение почты:",
				"{FFFFFF}На указанный вами E-Mail адрес выслано письмо с активационным ключом.\nВведите ключ в строчку ниже:",
				BUTTON_OK,
				BUTTON_CANCEL
			);


			email_flood_delay[playerid] = gettime() + 10;


			return 1;
		}

		case 2:
		{
			Dialog_Open(
				playerid,
				Dialog:EmailChange,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Изменение почты:",
				"{F04343}Внимание! Внимательно вводите E-Mail адрес, т.к. вам необходимо будет его подтвердить\n{FFFFFF}Введите новый адрес электронной почты:",
				BUTTON_NEXT,
				BUTTON_BACK
			);

			return 1;
		}

		case 3:
		{
			new player_ip[40];

			GetPlayerIp(playerid, player_ip, sizeof player_ip);

			new
				stats_text[512],
				menu_text[30];

			if(!player_info[playerid][pd_email_verified])
				menu_text = "{F51621}Не привязан";
			else
				menu_text = "{22E01B}Привязан";


			format(
				stats_text,
				sizeof stats_text,
				"{FFFFFF}Здесь вы можете увидеть информацию о безопасности вашего аккаунта.\nРекомендуем использовать все настройки.\n\nПоследний вход: %s\n\n{3895F2}Информация о безопасности аккаунта:\n{FFFFFF}Текущий IP адрес: %s\nПоследний IP адрес: %s\nIP на момент регистрации: %s\n\n{3895F2}Настройки безопасности:\n{FFFFFF}E-Mail адрес: %s - %s\n",
				player_temp[playerid][pt_last_online],
				player_ip,
				player_temp[playerid][pt_last_ip],
				player_temp[playerid][pt_register_ip],
				player_temp[playerid][pt_email],
				menu_text
			);
			Dialog_Message(playerid, "{30C3F0}Статистика безопасности:", stats_text, BUTTON_HIDE);


			return 1;
		}

		case 4:
		{
			Dialog_Message(
				playerid,
				"{30C3F0}INFO:",
				"\
					{3DF240}E-Mail привязка {FFFFFF}- необходима для того, чтобы восстановить пароль к аккаунту\n\
					в случае его утери, или если вы его забыли.\nА так же на непривязанный к почте аккаунт наложен ряд ограничений.",
				BUTTON_OK
			);
		}
	}


	return 1;
}


DialogResponse:EmailChange(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:EmailChange,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Изменение почты:",
			"{F04343}Внимание! Внимательно вводите E-Mail адрес, т.к. вам необходимо будет его подтвердить\n{FFFFFF}Введите новый адрес электронной почты:",
			BUTTON_NEXT,
			BUTTON_BACK
		);
	}


	if((strfind(inputtext, "@", true) == -1) || (strfind(inputtext, ".", true) == -1))
	{
		return Dialog_Open(
			playerid,
			Dialog:EmailChange,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"{FF6347}E-Mail адрес указан неверно!\n{F04343}Внимание! Внимательно вводите E-Mail адрес, т.к. вам необходимо будет его подтвердить\n{FFFFFF}Введите новый адрес электронной почты:",
			BUTTON_NEXT,
			BUTTON_BACK
		);
	}


	if(strlen(inputtext) < 6 || strlen(inputtext) > 30)
	{
		return Dialog_Open(
			playerid,
			Dialog:EmailChange,
			DIALOG_STYLE_MSGBOX,
			" ",
			"{FF6347}E-mail не должен состоять из менее 6 и более 30 символов!",
			"Повтор",
			""
		);
	}


	for(new i = strlen(inputtext); i != 0; --i)
	{
		switch(inputtext[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
			{
				return Dialog_Open(
					playerid,
					Dialog:EmailChange,
					DIALOG_STYLE_MSGBOX,
					MSG_ERROR,
					"{FF6347}E-mail не должен состоять из латиници!",
					"Повтор",
					""
				);
			}
		}
	}


	new email[50];

	if(Account_Exists(PlayerName(playerid)))
	{
		new account = Account_Open(PlayerName(playerid));

		Account_GetString(account, "email", email);

		if(Mail_Exists(email))
			Mail_Delete(email);


		Account_SetString(account, "email", inputtext);
		Account_Close(account);
	}


	player_info[playerid][pd_email_verified] = false;


	SendClientMessage(playerid, CYELLOW, "Ваш новый адрес электронной почты: %s. Теперь подтвердите его", inputtext);


	return 1;
}


DialogResponse:EmailConfirm(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:EmailConfirm,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Подтверждение почты:",
			"{FFFFFF}На указанный вами E-Mail адрес выслано письмо с активационным ключом.\nВведите ключ в строчку ниже:",
			BUTTON_NEXT,
			BUTTON_CANCEL
		);
	}


	if(email_code[playerid] == strval(inputtext))
	{
		new email[50];

		if(Account_Exists(PlayerName(playerid)))
		{
			new account = Account_Open(PlayerName(playerid));

			Account_GetString(account, "email", email);
			Account_Close(account);
		}


		if(Mail_Exists(email))
		{
			return SendClientMessage(
				playerid,
				CORANGE,
				"Данный E-Mail уже зарегестрирован и подтвержден. Пожалуйста измените свой E-Mail"
			);
		}


		format(string, sizeof string, "%s", email);
		Mail_Add(string);


		player_info[playerid][pd_email_verified] = true;


		SendClientMessage(playerid, CGREEN, "Отлично! Вы подтвердили свой E-Mail адрес");


		return 1;
	}
	else
	{
		return Dialog_Open(
			playerid,
			Dialog:EmailConfirm,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"Код подтверждения неверный!\nВведите код подтверждения в строчку ниже:",
			BUTTON_NEXT,
			BUTTON_CANCEL
		);
	}
}
