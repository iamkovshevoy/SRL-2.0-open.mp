/*
	SRL - player/register
	Регистрация и авторизация
*/
#if defined _srl_player_register_included
	#endinput
#endif
#define _srl_player_register_included

#include <YSI_Coding\y_hooks>

/* ФОРВАРДЫ */
forward LoadPlayerAccount(playerid, const password[]);
forward OnAccountHashed(playerid, hashId, const name[], const column[]);
forward OnPinLoginCheck(playerid, bool:success);
forward OnRegisterHashed(playerid, hashId);
forward OnLoginPasswordCheck(playerid, bool:success);

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if ((newkeys & KEY_JUMP))//джамп
	{
		if(IsPlayerInRangeOfPoint(playerid,30,215.0159,-41.6145,1002.0234))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == false) { callcmd::viborsdelal(playerid, ""); }
		}
		DropMinerCart(playerid);
	}
	return 1;
}

DialogCreate:RegGender(playerid)
{
	return Dialog_Open(playerid, Dialog:RegGender, DIALOG_STYLE_MSGBOX, "{30C3F0}[5/5]: Выбор пола",
		"Какого пола будет твой персонаж?\n",
		"Мужчина", "Женщина");
}

DialogResponse:RegGender(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	//------------------------------------ [ Парень ] -------------------------------------------------//Язык
	g_PlayerInfo[playerid][E_PLAYER_LEVEL] = 1;
	g_PlayerInfo[playerid][E_PLAYER_HUNGER] = 100;
	g_PlayerInfo[playerid][E_PLAYER_HOUSE] = NO_HOUSE;
	g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = NO_BUSINESS;
	g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] = 255;
	g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] = false;
	g_PlayerInfo[playerid][E_PLAYER_REGISTERED] = true;
	g_PlayerInfo[playerid][E_PLAYER_CASH] = 500;
	g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] = 100;
	g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 230;
	g_PlayerInfo[playerid][E_PLAYER_SKIN][1] = 230;
	g_PlayerInfo[playerid][E_PLAYER_CAR][0] = 462;
	g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 100;
	g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM] = 1+random(7);
	g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER] = 1000 + random(89999);
	SetPlayerHealthAC(playerid, 100.0);
	g_IsLoggedIn[playerid] = true;
	if(response)
	{
		RespawnPlayer(playerid);
		g_PlayerInfo[playerid][E_PLAYER_SEX] = 1;//Парень
		g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 200;
		g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = 200;
		return true;
	}
	else//------------------------------------ [ Девушка ] -------------------------------------------------
	{
		RespawnPlayer(playerid);
		g_PlayerInfo[playerid][E_PLAYER_SEX] = 2;
		g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 90;
		g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = 90;
		return true;
	}
}

DialogResponse:RegReferrer(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new pass[50];
	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_INPUT, "{30C3F0}[4/5]: Кто Вас пригласил?", "{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.", BUTTON_NEXT, "Пропуск");
		if(!strcmp(PLAYER_NAME(playerid), inputtext)) return Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_INPUT, MSG_ERROR, "{FF6347}Извините, но вы не можете указать свой никнейм.\n{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.", BUTTON_NEXT, "Пропуск");
		if(strlen(inputtext) < 6 || strlen(inputtext) > 20) return Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_INPUT, MSG_ERROR, "{FF6347}Никнейм должен быть не менее 6 символов, и не более 20", BUTTON_NEXT, "Пропуск");
		for(new i = strlen(inputtext); i != 0; --i)
			switch(inputtext[i])
			{
				case 'А'..'Я', 'а'..'я', ' ':
					return Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_MSGBOX, MSG_ERROR, "{FF6347}Никнейм не должен состоять из латиници!", "Повтор", "");
			}
		//---------------------------------------
		if(!Account_Exists(inputtext)) return Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_INPUT, MSG_ERROR, "{FFFFFF}Данный игрок не играет на сервере или вы ошиблись в написание!\nВведите точный никнейм, либо нажмите 'Пропуск'", BUTTON_NEXT, "Пропуск");
		if(Account_Exists(inputtext))
		{
			new account = Account_Open(PLAYER_NAME(playerid));
			Account_SetString(account,"referrer",inputtext);
			Account_Close(account);
		}
		if(Account_Exists(PLAYER_NAME(playerid)))
		{
			new referrerAccount = Account_Open(PLAYER_NAME(playerid));
			Account_GetString(referrerAccount,"password_hash",pass);
			Account_Close(referrerAccount);
		}
		LoadPlayerAccount(playerid,pass);
		return true;
	}
	else
	{
		if(Account_Exists(PLAYER_NAME(playerid)))
		{
			new targetAccount = Account_Open(PLAYER_NAME(playerid));
			Account_GetString(targetAccount,"password_hash",pass);
			Account_Close(targetAccount);
		}
		LoadPlayerAccount(playerid,pass);
		return true;
	}
}

DialogResponse:RegEmail(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_INPUT, "{30C3F0}[3/5]: Электронная почта:", "{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nС помощью почты можно будет восстановить утерянный пароль:", BUTTON_NEXT, BUTTON_BACK);
		if((strfind(inputtext,"@",true) == -1) || (strfind(inputtext,".",true) == -1)) return Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_INPUT, MSG_ERROR, "{FF6347}E-Mail адрес указан неверно!\n{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nС помощью почты можно будет восстановить утерянный пароль:", BUTTON_NEXT, BUTTON_BACK);
		if(strlen(inputtext) < 6 || strlen(inputtext) > 30) return Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_MSGBOX, " ", "{FF6347}E-mail не должен состоять из менее 6 и более 30 символов!", "Повтор", "");
		for(new i = strlen(inputtext); i != 0; --i)
			switch(inputtext[i])
			{
				case 'А'..'Я', 'а'..'я', ' ':
					return Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_MSGBOX, MSG_ERROR, "{FF6347}E-mail не должен состоять из латиници!", "Повтор", "");
			}
		if(Mail_Exists(inputtext)) return Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_INPUT, MSG_ERROR, "Данный E-Mail адрес уже зарегестрирован в базе данных!\nВведите другой адрес вашей электронной почты:", BUTTON_NEXT, BUTTON_BACK);
		if(Account_Exists(PLAYER_NAME(playerid)))
		{
			new account = Account_Open(PLAYER_NAME(playerid));
			Account_SetString(account,"email",inputtext);
			Account_Close(account);
		}
		Dialog_Open(playerid, Dialog:RegReferrer, DIALOG_STYLE_INPUT, "{30C3F0}[4/5]: Кто Вас пригласил?", "{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.", BUTTON_NEXT, "Пропуск");
		return true;
	}
	else
	{
		Dialog_Open(playerid, Dialog:RegPassword, DIALOG_STYLE_INPUT, "{30C3F0}[2/5]: Регистрация", "{FFFFFF}Вам необходимо придумать пароль.\n{46F06D}Примечания:\n1. Пароль чувствителен к регистру.\n2. Длина пароля от 6 до 15 символов.\n3. Пароль может состоять только из латинских символов.\n{FFFFFF}Введите придуманный пароль в строчку ниже:", "Далее", BUTTON_BACK);
		return true;
	}
}

DialogResponse:Login(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(response)
	{
		if(!strlen(inputtext))
		{
			format(string, sizeof(string),"{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:", PLAYER_NAME(playerid));
			Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, "{51FF00}Авторизация", string, "Войти", BUTTON_CANCEL);
			return true;
		}
		for(new i = strlen(inputtext); i != 0; --i)
			switch(inputtext[i])
			{
				case 'А'..'Я', 'а'..'я', ' ':
					return Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_MSGBOX, MSG_ERROR, "{1BE028}Введёный вами пароль содержит русские буквы!\nСмените раскладку клавиатуры!", "Повтор", "");
			}
		new name[MAX_PLAYER_NAME];
		GetPlayerName(playerid, name, sizeof(name));
		Account_VerifyHash(playerid, name, "password_hash", inputtext, "OnLoginPasswordCheck"); // audit bcrypt
		return true;
	}
	else return KickPlayerDelayed(playerid);
}

DialogResponse:RegPassword(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)
	{
		Dialog_Open(playerid, Dialog:RulesPage2, DIALOG_STYLE_MSGBOX, "{30C3F0}[2/5]: Правила сервера 2/2", g_RulesShortText, BUTTON_NEXT, BUTTON_BACK);
		return true;
	}
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:RegPassword, DIALOG_STYLE_INPUT, "{30C3F0}[2/5]: Регистрация", "{FFFFFF}Вам необходимо придумать пароль.\n{46F06D}Примечания:\n1. Пароль чувствителен к регистру.\n2. Длина пароля от 6 до 15 символов.\n3. Пароль может состоять только из латинских символов.\n{FFFFFF}Введите придуманный пароль в строчку ниже:", "Далее", BUTTON_BACK);
	if(strlen(inputtext) < 6 || strlen(inputtext) > 15)
	{
		Dialog_Open(playerid, Dialog:RegPassword, DIALOG_STYLE_MSGBOX, MSG_ERROR, "{FF6347}Длина пароля должна быть от 6 до 15 символов!", "Повтор", "");
		return true;
	}
	for(new i = strlen(inputtext); i != 0; --i)
		switch(inputtext[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
				return Dialog_Open(playerid, Dialog:RegPassword, DIALOG_STYLE_MSGBOX, MSG_ERROR, "{1BE028}Введёный вами пароль содержит кириллицу!", "Повтор", "");
		}
	bcrypt_hash(playerid, "OnRegisterHashed", inputtext, BCRYPT_COST); // audit bcrypt
	return true;
}

DialogCreate:AccountProtection(playerid)
{
	return Dialog_Open(playerid, Dialog:AccountProtection, DIALOG_STYLE_PASSWORD, "{30C3F0}Защита аккаунта:",
		"{FFFFFF}Внимание! Ваш нынешний IP адрес не совпадает с предыдущим!\nВведите Ваш ключ безопасности в строчку ниже:",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:AccountProtection(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response)   return KickPlayerDelayed(playerid);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:AccountProtection);
	new playerName[MAX_PLAYER_NAME];
	GetPlayerName(playerid, playerName, sizeof(playerName));
	Account_VerifyHash(playerid, playerName, "pin_hash", inputtext, "OnPinLoginCheck");
	return true;
}

//public 19
public OnPlayerRequestClass(playerid, classid)
{
	new string[150];
	if(g_IsLoggedIn[playerid] == true && g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == true)
	{
		ResetPlayerWeaponsAC(playerid);
		SavePlayer(playerid);
		SendClientMessage(playerid, CUSAGE, "Сменить одежду вы можете в магазине одежды");
		KickPlayerDelayed(playerid);
		return true;
	}
	SetPlayerCameraPos(playerid,-2554.4268,1519.9972,147.4171); // Камера при входе
	SetPlayerCameraLookAt(playerid,-2576.2820,1551.5010,147.4171); // Смотрит камера
	if(g_PlayerTemp[playerid][E_TEMP_ACCOUNT_EXISTS] != false)
	{
		g_PlayerTemp[playerid][E_TEMP_ACCOUNT_EXISTS] = true;
		format(string, sizeof(string),"{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:", PLAYER_NAME(playerid));
		Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, "{51FF00}Авторизация", string, "Войти", BUTTON_CANCEL);
		g_LoginWaitTime[playerid] = 1;
		return true;
	}
	else
	{
		g_PlayerTemp[playerid][E_TEMP_ACCOUNT_EXISTS] = false;
		Dialog_Open(playerid, Dialog:RulesPage1, DIALOG_STYLE_MSGBOX, "{30C3F0}[1/5]: Правила сервера 1/2", g_RulesFullText, BUTTON_NEXT, BUTTON_CANCEL);
		SendClientMessage(playerid, -1, " Для успешной регистрации, Вам необходимо пройти пять шагов регистрации");
	}
	return true;
}

// audit bcrypt: passwords and admin pins are stored as bcrypt hashes in `Key` / `Keyip`
stock Account_SetHash(const name[], const column[], const plain[])
{
	bcrypt_hash(0, "OnAccountHashed", plain, BCRYPT_COST, "ss", name, column);
	return 1;
}

public OnAccountHashed(playerid, hashId, const name[], const column[])
{
	new hash[BCRYPT_HASH_LENGTH];
	bcrypt_get_hash(hash);
	new account = Account_Open(name);
	if(account == ACC_INVALID) return 0;
	Account_SetString(account, column, hash);
	Account_Close(account);
	return 1;
}

stock Account_VerifyHash(playerid, const name[], const column[], const plain[], const callback[])
{
	new hash[BCRYPT_HASH_LENGTH];
	new account = Account_Open(name);
	if(account != ACC_INVALID)
	{
		Account_GetString(account, column, hash);
		Account_Close(account);
	}
	bcrypt_verify(playerid, callback, plain, hash);
	return 1;
}

public OnPinLoginCheck(playerid, bool:success) // audit bcrypt
{
	if(!IsPlayerConnected(playerid)) return 0;
	if(success)
	{
		new playerIp[20], playerName[MAX_PLAYER_NAME];
		GetPlayerIp(playerid, playerIp, sizeof(playerIp));
		GetPlayerName(playerid, playerName, sizeof(playerName));
		new account = Account_Open(playerName);
		Account_SetString(account, "last_ip", playerIp);
		Account_Close(account);
		LoadPlayerAccount(playerid, "");
		return 1;
	}
	Dialog_Message(playerid, MSG_ERROR, "{FF6347}Неверный ключ безопасности!\nВведите '/q', чтобы выйти", BUTTON_HIDE);
	KickPlayerDelayed(playerid);
	return 1;
}

public OnRegisterHashed(playerid, hashId) // audit bcrypt
{
	if(!IsPlayerConnected(playerid)) return 0;
	new hash[BCRYPT_HASH_LENGTH], playerName[MAX_PLAYER_NAME];
	bcrypt_get_hash(hash);
	GetPlayerName(playerid, playerName, sizeof(playerName));
	Account_Insert(playerName);
	RegisterPlayer(playerid, hash);
	Dialog_Open(playerid, Dialog:RegEmail, DIALOG_STYLE_INPUT, "{30C3F0}[3/5]: Электронная почта:", "{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nC помощью почты можно будет восстановить утерянный пароль:", BUTTON_NEXT, BUTTON_BACK);
	return 1;
}

public OnLoginPasswordCheck(playerid, bool:success) // audit bcrypt
{
	if(!IsPlayerConnected(playerid)) return 0;
	new string[256];
	if(success) return LoadPlayerAccount(playerid, "");
	g_LoginAttempts[playerid] += 1;
	if(g_LoginAttempts[playerid] >=3)
	{
		SendClientMessage(playerid, CORANGE, "Вы были кикнуты! Причина: 'Неверный пароль'");
		g_LoginAttempts[playerid]  = 0;
		KickPlayerDelayed(playerid);
		return true;
	}
	format(string, sizeof(string),"{FF6347}       Пароль неверный! Попыток: %i\n{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:", 3-g_LoginAttempts[playerid],PLAYER_NAME(playerid));
	Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, "{51FF00}Авторизация", string, "Войти", BUTTON_CANCEL);
	return 1;
}

stock RegisterPlayer(playerid, const password[])
{
	if(!IsPlayerConnected(playerid)) return true;
	g_RegisteredPlayerCount +=1;
	g_PlayerInfo[playerid][E_PLAYER_REGISTER_NUMBER] = g_RegisteredPlayerCount;
	new playerIp[25],dateText[100];
	new year, month,day;
	getdate(year, month, day);
	GetPlayerIp(playerid,playerIp,sizeof(playerIp));
	new name[MAX_PLAYER_NAME];
	GetPlayerName(playerid, name, sizeof(name));
	if(Account_Exists(name))
	{
		new account = Account_Open(name);
		Account_SetString(account,"password_hash",password);
		Account_SetInt(account,"level",g_PlayerInfo[playerid][E_PLAYER_LEVEL]);
		Account_SetInt(account,"house",g_PlayerInfo[playerid][E_PLAYER_HOUSE]);
		Account_SetInt(account,"business",g_PlayerInfo[playerid][E_PLAYER_BUSINESS]);
		Account_SetInt(account,"admin_level",g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]);
		Account_SetInt(account,"rank_points",g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS]);
		Account_SetInt(account,"mobile_number",g_PlayerInfo[playerid][E_PLAYER_MOBILE_NUMBER]);
		Account_SetInt(account,"car_fuel",g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL]);
		Account_SetInt(account,"login_notice",g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE]);
		Account_SetInt(account,"cuffed",g_PlayerInfo[playerid][E_PLAYER_CUFFED]);
		Account_SetFloat(account,"health",g_PlayerInfo[playerid][E_PLAYER_HEALTH]);
		Account_SetInt(account,"email_verified",g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED]);
		Account_SetInt(account,"ip_check",g_PlayerInfo[playerid][E_PLAYER_IP_CHECK]);
		Account_SetInt(account,"phone_book",g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK]);
		Account_SetInt(account,"in_hospital",g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL]);
		Account_SetInt(account,"directory",g_PlayerInfo[playerid][E_PLAYER_DIRECTORY]);
		Account_SetInt(account,"car",g_PlayerInfo[playerid][E_PLAYER_CAR][0]);
		Account_SetInt(account,"donate_total",g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL]);
		Account_SetInt(account,"last_donate",g_PlayerInfo[playerid][E_PLAYER_LAST_DONATE]);
		Account_SetInt(account,"donate_balance",g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE]);
		Account_SetInt(account,"vip",g_PlayerInfo[playerid][E_PLAYER_VIP]);
		Account_SetInt(account,"registered",g_PlayerInfo[playerid][E_PLAYER_REGISTERED]);
		Account_SetInt(account,"sex",g_PlayerInfo[playerid][E_PLAYER_SEX]);
		Account_SetInt(account,"arrests",g_PlayerInfo[playerid][E_PLAYER_ARRESTS]);
		Account_SetInt(account,"muted",g_PlayerInfo[playerid][E_PLAYER_MUTED]);
		Account_SetInt(account,"crimes",g_PlayerInfo[playerid][E_PLAYER_CRIMES]);
		Account_SetInt(account,"exp",g_PlayerInfo[playerid][E_PLAYER_EXP]);
		Account_SetInt(account,"cash",g_PlayerInfo[playerid][E_PLAYER_CASH]);
		Account_SetInt(account,"kills",g_PlayerInfo[playerid][E_PLAYER_KILLS]);
		Account_SetInt(account,"deaths",g_PlayerInfo[playerid][E_PLAYER_DEATHS]);
		Account_SetInt(account,"job_salary",g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY]);
		Account_SetInt(account,"jailed",g_PlayerInfo[playerid][E_PLAYER_JAILED]);
		Account_SetInt(account,"jail_time",g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME]);
		Account_SetInt(account,"materials",g_PlayerInfo[playerid][E_PLAYER_MATERIALS]);
		Account_SetInt(account,"drugs",g_PlayerInfo[playerid][E_PLAYER_DRUGS]);
		Account_SetInt(account,"leader",g_PlayerInfo[playerid][E_PLAYER_LEADER]);
		Account_SetInt(account,"faction",g_PlayerInfo[playerid][E_PLAYER_FACTION]);
		Account_SetInt(account,"faction_rank",g_PlayerInfo[playerid][E_PLAYER_RANK]);
		Account_SetInt(account,"job",g_PlayerInfo[playerid][E_PLAYER_JOB]);
		Account_SetInt(account,"drive_license",g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE]);
		Account_SetInt(account,"business_license",g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE]);
		Account_SetInt(account,"fly_license",g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE]);
		Account_SetInt(account,"boat_license",g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE]);
		Account_SetInt(account,"gun_license",g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE]);
		Account_SetInt(account,"skill_deagle",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1]);
		Account_SetInt(account,"skill_smg",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2]);
		Account_SetInt(account,"skill_ak47",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3]);
		Account_SetInt(account,"skill_m4",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4]);
		Account_SetInt(account,"skill_silenced",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0]);
		Account_SetInt(account,"skill_shotgun",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5]);
		Account_SetInt(account,"skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
		Account_SetInt(account,"second_skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][1]);
		Account_SetInt(account,"uniform_skin",g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
		Account_SetInt(account,"phone_number",g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER]);
		Account_SetInt(account,"tutorial",0);
		Account_SetInt(account,"warns",g_PlayerInfo[playerid][E_PLAYER_WARNS]);
		Account_SetInt(account,"warn_expires",g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES]);
		Account_SetInt(account,"warn_expire_time",g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME]);
		Account_SetInt(account,"married",g_PlayerInfo[playerid][E_PLAYER_MARRIED]);
		Account_SetInt(account,"mute_time",g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME]);
		Account_SetInt(account,"phone_balance",g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE]);
		Account_SetInt(account,"bank",g_PlayerInfo[playerid][E_PLAYER_BANK]);
		Account_SetInt(account,"skill_box",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]);
		Account_SetInt(account,"skill_kongfu",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]);
		Account_SetInt(account,"skill_kickbox",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]);
		Account_SetInt(account,"lawfulness",g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS]);
		Account_SetInt(account,"materials",g_PlayerInfo[playerid][E_PLAYER_MATERIALS]);
		Account_SetInt(account,"car_condition",g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION]);
		Account_SetInt(account,"tuning_wheels",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0]);
		Account_SetInt(account,"tuning_hood",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1]);
		Account_SetInt(account,"tuning_spoiler",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2]);
		Account_SetInt(account,"tuning_front_bumper",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3]);
		Account_SetInt(account,"tuning_rear_bumper",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4]);
		Account_SetInt(account,"tuning_roof",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5]);
		Account_SetInt(account,"tuning_side_skirt",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8]);
		Account_SetInt(account,"tuning_nitro",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6]);
		Account_SetInt(account,"tuning_hydraulics",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7]);
		Account_SetInt(account,"tuning_side_skirt",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8]);
		Account_SetInt(account,"tuning_lamps",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9]);
		Account_SetInt(account,"tuning_exhaust",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10]);
		Account_SetInt(account,"tuning_vent_right",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11]);
		Account_SetInt(account,"tuning_vent_left",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12]);
		Account_SetInt(account,"car_color1",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13]);
		Account_SetInt(account,"car_color2",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14]);
		Account_SetInt(account,"workshop",g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]);
		Account_SetInt(account,"jail_place",g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE]);
		Account_SetInt(account,"wanted_level",g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
		Account_SetInt(account,"lockpicks",g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS]);
		Account_SetInt(account,"game_time",g_PlayerInfo[playerid][E_PLAYER_GAME_TIME]);
		Account_SetInt(account,"rob_cooldown",g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN]);
		Account_SetInt(account,"hijack_cooldown",g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN]);
		Account_SetInt(account,"register_number",g_PlayerInfo[playerid][E_PLAYER_REGISTER_NUMBER]);
		Account_SetInt(account,"trucker_exp",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP]);
		Account_SetInt(account,"trucker_level",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]);
		Account_SetString(account,"register_ip",playerIp);
		format(dateText,sizeof(dateText),"%i/%i/%i",day,month,year);
		Account_SetString(account,"register_date",dateText);
		Account_SetInt(account,"wanted_deaths",g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS]);
		Account_SetInt(account,"vote_cooldown",g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN]);
		Account_SetInt(account,"fight_style",g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE]);
		Account_SetInt(account,"active_skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][2]);
		Account_SetInt(account,"taxi_level",g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL]);
		Account_SetInt(account,"taxi_exp",g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP]);
		Account_SetInt(account,"hunger",g_PlayerInfo[playerid][E_PLAYER_HUNGER]);
		Account_SetInt(account,"car_panels",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0]);
		Account_SetInt(account,"car_doors",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1]);
		Account_SetInt(account,"car_lights",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2]);
		Account_SetInt(account,"car_tires",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3]);
		Account_SetInt(account,"hotel_room",g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM]);
		Account_SetString(account,"old_name","-");
		Account_SetInt(account,"faction_time",g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME]);
		Account_SetInt(account,"cars_stolen",g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN]);
		Account_SetInt(account,"spawn_at_house",g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE]);
		Account_SetInt(account,"reprimands",g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS]);
		Account_Close(account);
	}
	return true;
}

//Public 26
public LoadPlayerAccount(playerid, const password[])
{
	if(!IsPlayerConnected(playerid)) return true;
	g_LoginWaitTime[playerid] = 0;
	new lastIp[30],carNumber[15],playerIp[30];
	new year, month,day;
	getdate(year, month, day);
	new hour, minute, second;
	gettime(hour, minute, second);
	new registerDate[50],registerIp[30],lastOnline[30],accountEmail[50];
	GetPlayerIp(playerid,playerIp,sizeof(playerIp));
	g_TeleportGraceTime[playerid] = 10;
	g_WeaponCheckDelay[playerid] = 7;
	new name[MAX_PLAYER_NAME];
	GetPlayerName(playerid, name, sizeof(name));
	if(Account_Exists(name))
	{
		new account = Account_Open(name);
		Account_GetInt(account,"level",g_PlayerInfo[playerid][E_PLAYER_LEVEL]);
		Account_GetInt(account,"house",g_PlayerInfo[playerid][E_PLAYER_HOUSE]);
		Account_GetInt(account,"business",g_PlayerInfo[playerid][E_PLAYER_BUSINESS]);
		Account_GetInt(account,"admin_level",g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]);
		Account_GetInt(account,"rank_points",g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS]);
		Account_GetInt(account,"mobile_number",g_PlayerInfo[playerid][E_PLAYER_MOBILE_NUMBER]);
		Account_GetInt(account,"car_fuel",g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL]);
		Account_GetInt(account,"login_notice",g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE]);
		Account_GetInt(account,"cuffed",g_PlayerInfo[playerid][E_PLAYER_CUFFED]);
		Account_GetFloat(account,"health",g_PlayerInfo[playerid][E_PLAYER_HEALTH]);
		Account_GetInt(account,"email_verified",g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED]);
		Account_GetInt(account,"ip_check",g_PlayerInfo[playerid][E_PLAYER_IP_CHECK]);
		Account_SetString(account,"last_ip",playerIp);
		Account_GetInt(account,"phone_book",g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK]);
		Account_GetInt(account,"in_hospital",g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL]);
		Account_GetInt(account,"directory",g_PlayerInfo[playerid][E_PLAYER_DIRECTORY]);
		Account_GetString(account,"last_ip",lastIp);
		Account_GetString(account,"register_ip",registerIp);
		Account_GetInt(account,"car",g_PlayerInfo[playerid][E_PLAYER_CAR][0]);
		Account_GetInt(account,"donate_total",g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL]);
		Account_GetInt(account,"last_donate",g_PlayerInfo[playerid][E_PLAYER_LAST_DONATE]);
		Account_GetInt(account,"donate_balance",g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE]);
		Account_GetInt(account,"vip",g_PlayerInfo[playerid][E_PLAYER_VIP]);
		Account_GetInt(account,"registered",g_PlayerInfo[playerid][E_PLAYER_REGISTERED]);
		Account_GetInt(account,"sex",g_PlayerInfo[playerid][E_PLAYER_SEX]);
		Account_GetInt(account,"arrests",g_PlayerInfo[playerid][E_PLAYER_ARRESTS]);
		Account_GetInt(account,"muted",g_PlayerInfo[playerid][E_PLAYER_MUTED]);
		Account_GetInt(account,"crimes",g_PlayerInfo[playerid][E_PLAYER_CRIMES]);
		Account_GetInt(account,"exp",g_PlayerInfo[playerid][E_PLAYER_EXP]);
		Account_GetInt(account,"cash",g_PlayerInfo[playerid][E_PLAYER_CASH]);
		Account_GetInt(account,"kills",g_PlayerInfo[playerid][E_PLAYER_KILLS]);
		Account_GetInt(account,"deaths",g_PlayerInfo[playerid][E_PLAYER_DEATHS]);
		Account_GetInt(account,"job_salary",g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY]);
		Account_GetInt(account,"jailed",g_PlayerInfo[playerid][E_PLAYER_JAILED]);
		Account_GetInt(account,"jail_time",g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME]);
		Account_GetInt(account,"materials",g_PlayerInfo[playerid][E_PLAYER_MATERIALS]);
		Account_GetInt(account,"drugs",g_PlayerInfo[playerid][E_PLAYER_DRUGS]);
		Account_GetInt(account,"leader",g_PlayerInfo[playerid][E_PLAYER_LEADER]);
		Account_GetInt(account,"faction",g_PlayerInfo[playerid][E_PLAYER_FACTION]);
		Account_GetInt(account,"faction_rank",g_PlayerInfo[playerid][E_PLAYER_RANK]);
		Account_GetInt(account,"job",g_PlayerInfo[playerid][E_PLAYER_JOB]);
		Account_GetInt(account,"drive_license",g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE]);
		Account_GetInt(account,"business_license",g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE]);
		Account_GetInt(account,"fly_license",g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE]);
		Account_GetInt(account,"boat_license",g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE]);
		Account_GetInt(account,"gun_license",g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE]);
		Account_GetInt(account,"skill_deagle",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1]);
		Account_GetInt(account,"skill_smg",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2]);
		Account_GetInt(account,"skill_ak47",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3]);
		Account_GetInt(account,"skill_m4",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4]);
		Account_GetInt(account,"skill_silenced",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0]);
		Account_GetInt(account,"skill_shotgun",g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5]);
		Account_GetInt(account,"skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
		Account_GetInt(account,"second_skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][1]);
		Account_GetInt(account,"uniform_skin",g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
		Account_GetInt(account,"phone_number",g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER]);
		Account_GetInt(account,"tutorial",g_PlayerInfo[playerid][E_PLAYER_TUTORIAL]);
		Account_GetInt(account,"warns",g_PlayerInfo[playerid][E_PLAYER_WARNS]);
		Account_GetInt(account,"warn_expires",g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES]);
		Account_GetInt(account,"warn_expire_time",g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME]);
		Account_GetInt(account,"married",g_PlayerInfo[playerid][E_PLAYER_MARRIED]);
		Account_GetInt(account,"mute_time",g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME]);
		Account_GetInt(account,"phone_balance",g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE]);
		Account_GetInt(account,"bank",g_PlayerInfo[playerid][E_PLAYER_BANK]);
		Account_GetInt(account,"skill_box",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0]);
		Account_GetInt(account,"skill_kongfu",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1]);
		Account_GetInt(account,"skill_kickbox",g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2]);
		Account_GetInt(account,"lawfulness",g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS]);
		Account_GetInt(account,"drug_addiction",g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION]);
		Account_GetInt(account,"materials",g_PlayerInfo[playerid][E_PLAYER_MATERIALS]);
		Account_GetInt(account,"car_condition",g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION]);
		Account_GetInt(account,"tuning_wheels",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0]);
		Account_GetInt(account,"tuning_hood",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1]);
		Account_GetInt(account,"tuning_spoiler",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2]);
		Account_GetInt(account,"tuning_front_bumper",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3]);
		Account_GetInt(account,"tuning_rear_bumper",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4]);
		Account_GetInt(account,"tuning_roof",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5]);
		Account_GetInt(account,"tuning_side_skirt",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8]);
		Account_GetInt(account,"tuning_nitro",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6]);
		Account_GetInt(account,"tuning_hydraulics",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7]);
		Account_GetInt(account,"tuning_side_skirt",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8]);
		Account_GetInt(account,"tuning_lamps",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9]);
		Account_GetInt(account,"tuning_exhaust",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10]);
		Account_GetInt(account,"tuning_vent_right",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11]);
		Account_GetInt(account,"tuning_vent_left",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12]);
		Account_GetInt(account,"car_color1",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13]);
		Account_GetInt(account,"car_color2",g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14]);
		Account_GetInt(account,"workshop",g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]);
		Account_GetInt(account,"jail_place",g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE]);
		Account_GetInt(account,"house_refund",g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND]);
		Account_GetInt(account,"wanted_level",g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
		Account_GetInt(account,"lockpicks",g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS]);
		Account_GetInt(account,"game_time",g_PlayerInfo[playerid][E_PLAYER_GAME_TIME]);
		Account_GetInt(account,"rob_cooldown",g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN]);
		Account_GetInt(account,"hijack_cooldown",g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN]);
		Account_GetInt(account,"register_number",g_PlayerInfo[playerid][E_PLAYER_REGISTER_NUMBER]);
		Account_GetString(account,"car_number",carNumber);
		Account_GetInt(account,"trucker_exp",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP]);
		Account_GetInt(account,"trucker_level",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]);
		Account_GetInt(account,"wanted_deaths",g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS]);
		Account_GetInt(account,"vote_cooldown",g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN]);
		Account_GetInt(account,"fight_style",g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE]);
		Account_GetInt(account,"active_skin",g_PlayerInfo[playerid][E_PLAYER_SKIN][2]);
		Account_GetInt(account,"taxi_level",g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL]);
		Account_GetInt(account,"taxi_exp",g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP]);
		Account_GetInt(account,"hunger",g_PlayerInfo[playerid][E_PLAYER_HUNGER]);
		Account_GetInt(account,"car_panels",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0]);
		Account_GetInt(account,"car_doors",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1]);
		Account_GetInt(account,"car_lights",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2]);
		Account_GetInt(account,"car_tires",g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3]);
		Account_GetInt(account,"hotel_room",g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM]);
		Account_GetString(account,"register_date",registerDate);
		Account_GetString(account,"last_online",lastOnline);
		Account_GetString(account,"email",accountEmail);
		Account_GetInt(account,"faction_time",g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME]);
		Account_GetInt(account,"cars_stolen",g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN]);
		Account_GetInt(account,"spawn_at_house",g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE]);
		Account_GetInt(account,"reprimands",g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS]);
		Account_Close(account);
	}
	format(g_PlayerTemp[playerid][E_TEMP_REGISTER_DATE],30,registerDate);
	format(g_PlayerTemp[playerid][E_TEMP_LAST_IP],30,lastIp);
	format(g_PlayerTemp[playerid][E_TEMP_REGISTER_IP],30,registerIp);
	format(g_PlayerTemp[playerid][E_TEMP_LAST_ONLINE],30,lastOnline);
	format(g_PlayerTemp[playerid][E_TEMP_EMAIL],30,accountEmail);
	ResetPlayerMoney(playerid);
	g_IsLoggedIn[playerid] = true;
	UpdateAdminMember(playerid);
	UpdateFactionMember(playerid);
	PlayerSync_Init(playerid); // audit save: loaded values are already in the database
	if(g_PlayerInfo[playerid][E_PLAYER_REGISTERED] == false)
	{
		SetPlayerHealthAC(playerid, 100.0);
		SetPlayerCameraPos(playerid,-2554.4268,1519.9972,147.4171);
		SetPlayerCameraLookAt(playerid,-2576.2820,1551.5010,147.4171);
		Dialog_Show(playerid, Dialog:RegGender);
		TogglePlayerControllable(playerid, false);
		return true;
	}
	/*if(g_PlayerInfo[playerid][E_PLAYER_IP_CHECK] == true)
	{
		new currentip[30];
		GetPlayerIp(playerid, currentip, sizeof(currentip));
		if(strcmp(currentip, aypi))
		{
			Dialog_Open(playerid, Dialog:AccountProtection,DIALOG_STYLE_PASSWORD,"{30C3F0}Защита аккаунта:","{FFFFFF}Внимание! Ваш нынешний IP адрес не совпадает с предыдущим!\nВведите Ваш ключ безопасности в строчку ниже:",Next,Cancel);
			g_IsLoggedIn[playerid] = false;
			return true;
		}
	}*/
	UpdateSatietyBar(playerid); // audit progress2
	SetPlayerHealthAC(playerid, g_PlayerInfo[playerid][E_PLAYER_HEALTH]);
	//if(g_PlayerInfo[playerid][E_PLAYER_IP_CHECK] == true) { g_IsLoggedIn[playerid] = true;}
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] <= 0) { g_PlayerInfo[playerid][E_PLAYER_CASH] = 0;}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] <= 0) { g_PlayerInfo[playerid][E_PLAYER_RANK] = 0;}
	if(g_PlayerInfo[playerid][E_PLAYER_SKIN][0] == 0) { g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 230; }
	if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] == 0) { g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 230; }
	if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] !=255) { g_WorkshopInfo[g_PlayerInfo[playerid][E_PLAYER_WORKSHOP]][E_WORKSHOP_OWNER_ONLINE] = 1; }
	new property = g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	if(property != NO_BUSINESS)
	{
		if(property < 100) { g_BusinessInfo[property][E_BUSINESS_OWNER_ONLINE] = 1; }
		if(property >=100) { g_FuelStationInfo[property-100][E_FUEL_OWNER_ONLINE] = 1; }
	}
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] != NO_HOUSE)
	{
		g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_OWNER_ONLINE] = 1;
		CreateHouseCar(playerid);
	}
	//--------------------------------------------------------------------------
	new greeting[40],greetName[20];
	switch(hour)
	{
		case 18..23: { greeting = "Добрый вечер";}
		case 12..17: { greeting = "Добрый день";}
		case 0..4: { greeting = "Доброй ночи";}
		case 5..11: { greeting = "Доброе утро";}
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_SEX])
	{
		case 1: { greetName = "уважаемый";}
		case 2: { greetName = "уважаемая";}
	}
	if(g_PlayerInfo[playerid][E_PLAYER_VIP] > 0)
	{
		SendClientMessage(playerid, 0xF47A00AA," %s, %s %s!", greeting,greetName,PLAYER_NAME(playerid));
	}
	else { SendClientMessage(playerid, CBLUEE," %s %s, %s!", greeting,greetName,PLAYER_NAME(playerid)); }
	GameTextForPlayer(playerid, "~w~WELCOME~n~~b~   %s", 5000, 1, PLAYER_NAME(playerid));
	if(g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED] == false)
	{
		SendClientMessage(playerid, -1,"Внимание! На данном аккаунте не подтверждёна Электронная почта");
		SendClientMessage(playerid, -1,"Пожалуйста, введите /menu далее выберите {6FED3E}Безопасность{FFFFFF}, затем {6FED3E}Подтвердить E-Mail адрес");
	}
	//--------------------------------------------------------------------------
	switch(g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE])
	{
		case 1: SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
		case 2: SetPlayerFightingStyle (playerid, FIGHT_STYLE_BOXING);
		case 3: SetPlayerFightingStyle (playerid, FIGHT_STYLE_KUNGFU);
		case 4: SetPlayerFightingStyle (playerid, FIGHT_STYLE_KNEEHEAD);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true)
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL])
		{
			case 1: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 600;
			case 2: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 1200;
			case 3: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 1800;
			case 4: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 2400;
			case 5: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 3000;
			case 6: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 3600;
		}
		g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
		g_PlayerInfo[playerid][E_PLAYER_JAILED] = 1;
		g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 1;
		SetPlayerWantedLevel(playerid, 0);
		g_PlayerInfo[playerid][E_PLAYER_CUFFED] = false;
		SetPlayerWantedLevel(playerid, 0);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] > 0)
	{
		SendClientMessage(playerid, 0x00FF00AA,"Уведомление: На ваш аккаунт поступили денежные средства");
		SendClientMessage(playerid, -1,"Чтобы ими воспользоваться, введите: /menu далее выберите Донат");
		PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE])
	{
		case 9:
			{
				SendClientMessage(playerid, CYELLOW,"Уведомление: Вы были уволены из организации лидером");
				PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
				g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE] = 0;
				g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
				g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS] = 0;
			}
		case 3:
			{
				SendClientMessage(playerid, CYELLOW,"Уведомление: Вы получили 100 000$, за приглашённого друга.");
				PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
				GivePlayerMoneyAC(playerid,100000);
				g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE] = 0;
			}
		case 2:
			{
				SendClientMessage(playerid, CYELLOW,"Уведомление: Ваш бизнес был продан государству за неуплату налогов.");
				PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
				g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE] = 0;
			}
	}
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND] > 0)
	{
		SendClientMessage(playerid, CYELLOW,"Уведомление: Ваш дом был продан государству за неуплату налогов.");
		SendClientMessage(playerid, CYELLOW,"Забрать деньги за дом вы можете в любом банке штата.");
		PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
	}
	//------------------------
	if(g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES] == true)
	{
		if(gettime() >= g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME] && g_PlayerInfo[playerid][E_PLAYER_WARNS] > 0)
		{
			SendClientMessage(playerid,CYELLOW,"Уведомление: Поздравляем! С вашего аккаунта было снято одно предупреждение!");//разварн
			PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
			g_PlayerInfo[playerid][E_PLAYER_WARNS] -=1;
			g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME] = 0;
			g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES] = false;
		}
	}
	g_TeleportGraceTime[playerid] = 30;
	RespawnPlayer(playerid);
	g_TeleportGraceTime[playerid] = 30;
	g_WeaponCheckDelay[playerid] = 10;
	SyncLockedDoors(playerid);
	g_AfkData[playerid][E_AFK_SPAWNED] = true;
	return SavePlayer(playerid);
}

CMD:viborsdelal(playerid, const params[]) // audit pawn.cmd
{
	SetPlayerVirtualWorld(playerid,0);
	g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = GetPlayerSkin(playerid);
	SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
	TogglePlayerControllable(playerid, true);
	g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] = true;
	g_ShopSkinIndex[playerid]=0;
	SendClientMessage(playerid, -1, "Поздравляем! Вы успешно прошли все этапы регистрации");
	SendClientMessage(playerid, CYELLOW, "Подсказка: Направляйтесь в автошколу для получения водительских прав (( Используйте /GPS » [1] Важные места места ))");
	SendClientMessage(playerid, CYELLOW, "Подсказка: До автошколы вы можете доехать на мотороллере, либо бесплатно на такси");
	SendClientMessage(playerid, CYELLOW, "Подсказка: Устроиться на работу, вы можете в мэрии города Лос Сантос");
	SendClientMessage(playerid, CYELLOW, "Подсказка: Вступить в организацию вы сможете со второго уровня");
	SendClientMessage(playerid, -1, "Подсказка: Мы настоятельно рекомендуем вам подтвердить свой E-Mail адрес");
	GTP_ClearGameTextForPlayer(playerid, GAME_TEXT_SUBTITLE); // "Select your character" висит 10 минут
	GameTextForPlayer(playerid, "~w~Welcome", 5000, 1);
	RespawnPlayer(playerid);
	StopAudioStreamForPlayer(playerid);
	return true;
}

// Первый вход: игрок выбирает внешность
stock ShowSkinSelect(playerid)
{
	SetPlayerHealthAC(playerid, 100.0);
	SendClientMessage(playerid, -1, "Выберите вид своего персонажа:");
	SendClientMessage(playerid, 0x83F031AA, "Для этого используйте клавиши (стрелки): 'Влево' и 'Вправо'");
	SendClientMessage(playerid, 0x83F031AA, "Чтобы подтвердить свой выбор, нажмите клавишу - 'Прыжок' (пробел по умолчанию)");
	SetPlayerPosAC(playerid, 215.0159,-41.6145,1002.0234);
	SetPlayerFacingAngle(playerid, 87.8030);
	SetPlayerCameraPos(playerid,211.0830,-41.4686,1001.8047);
	SetPlayerCameraLookAt(playerid,215.0159,-41.6145,1002.0234);
	SetPlayerInterior(playerid,1);
	TogglePlayerControllable(playerid, false);
	SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
	SetPlayerVirtualWorld(playerid, 2 + random(100));
	GameTextForPlayer(playerid, "~g~Select your character", 600000, GAME_TEXT_SUBTITLE);
	return true;
}
