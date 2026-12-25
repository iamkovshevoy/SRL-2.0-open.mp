#if defined _srl_player_register_included
	#endinput
#endif
#define _srl_player_register_included

#include <YSI_Coding\y_hooks>

forward LoadPlayerAccount(playerid, const password[]);
forward OnAccountHashed(playerid, const name[], const column[], hash_id);
forward OnPinLoginCheck(playerid, session_id, bool:success);
forward OnRegisterHashed(playerid, session_id, hash_id);
forward OnLoginPasswordCheck(playerid, session_id, bool:success);



hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if((newkeys & KEY_JUMP))
	{
		if(IsPlayerInRangeOfPoint(playerid, 30, 215.0159, -41.6145, 1002.0234))
		{
			if(!player_info[playerid][pd_tutorial])
				callcmd::viborsdelal(playerid, "");
		}


		DropMinerCart(playerid);
	}

	return 1;
}


public OnPlayerRequestClass(playerid, classid)
{
	new string[150];

	if(is_logged_in[playerid])
	{
		if(player_info[playerid][pd_tutorial])
		{
			ResetPlayerWeaponsAC(playerid);
			SavePlayer(playerid);
			SendClientMessage(playerid, CUSAGE, "Сменить одежду вы можете в магазине одежды");
			KickPlayerDelayed(playerid);

			return 1;
		}
	}


	SetPlayerCameraPos(playerid, -2554.4268, 1519.9972, 147.4171);
	SetPlayerCameraLookAt(playerid, -2576.2820, 1551.5010, 147.4171);


	if(player_temp[playerid][pt_account_exists])
	{
		player_temp[playerid][pt_account_exists] = true;


		format(
			string,
			sizeof string,
			"{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:",
			PlayerName(playerid)
		);
		Dialog_Open(
			playerid,
			Dialog:Login,
			DIALOG_STYLE_PASSWORD,
			"{51FF00}Авторизация",
			string,
			"Войти",
			BUTTON_CANCEL
		);


		login_wait_time[playerid] = 1;


		return 1;
	}
	else
	{
		player_temp[playerid][pt_account_exists] = false;


		Dialog_Open(
			playerid,
			Dialog:RulesPage1,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}[1/5]: Правила сервера 1/2",
			rules_full_text,
			BUTTON_NEXT,
			BUTTON_CANCEL
		);
		SendClientMessage(playerid, -1, " Для успешной регистрации, Вам необходимо пройти пять шагов регистрации");
	}


	return 1;
}


public OnAccountHashed(playerid, const name[], const column[], hash_id)
{
	new hash[BCRYPT_HASH_LENGTH];

	bcrypt_get_hash(hash);

	new account = Account_Open(name);

	if(account == ACC_INVALID)
		return 0;


	Account_SetString(account, column, hash);
	Account_Close(account);


	return 1;
}


public OnPinLoginCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	if(success)
	{
		new
			player_ip[20],
			player_name[MAX_PLAYER_NAME];

		GetPlayerIp(playerid, player_ip, sizeof player_ip);
		GetPlayerName(playerid, player_name, sizeof player_name);

		new account = Account_Open(player_name);

		Account_SetString(account, "last_ip", player_ip);
		Account_Close(account);
		LoadPlayerAccount(playerid, "");

		return 1;
	}


	Dialog_Message(playerid, MSG_ERROR, "{FF6347}Неверный ключ безопасности!\nВведите '/q', чтобы выйти", BUTTON_HIDE);
	KickPlayerDelayed(playerid);


	return 1;
}


public OnRegisterHashed(playerid, session_id, hash_id)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	new
		hash[BCRYPT_HASH_LENGTH],
		player_name[MAX_PLAYER_NAME];

	bcrypt_get_hash(hash);
	GetPlayerName(playerid, player_name, sizeof player_name);
	Account_Insert(player_name);
	RegisterPlayer(playerid, hash);
	Dialog_Open(
		playerid,
		Dialog:RegEmail,
		DIALOG_STYLE_INPUT,
		"{30C3F0}[3/5]: Электронная почта:",
		"{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nC помощью почты можно будет восстановить утерянный пароль:",
		BUTTON_NEXT,
		BUTTON_BACK
	);


	return 1;
}


public OnLoginPasswordCheck(playerid, session_id, bool:success)
{
	if(!IsSameSession(playerid, session_id))
		return 0;


	new string[256];

	if(success)
		return LoadPlayerAccount(playerid, "");


	login_attempts[playerid] += 1;

	if(login_attempts[playerid] >= 3)
	{
		SendClientMessage(playerid, CORANGE, "Вы были кикнуты! Причина: 'Неверный пароль'");


		login_attempts[playerid] = 0;


		KickPlayerDelayed(playerid);


		return 1;
	}


	format(
		string,
		sizeof string,
		"{FF6347}       Пароль неверный! Попыток: %i\n{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:",
		3 - login_attempts[playerid],
		PlayerName(playerid)
	);
	Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, "{51FF00}Авторизация", string, "Войти", BUTTON_CANCEL);


	return 1;
}


public LoadPlayerAccount(playerid, const password[])
{
	if(!IsPlayerConnected(playerid))
		return 1;


	login_wait_time[playerid] = 0;

	new
		last_ip[30],
		car_number[15],
		player_ip[30],
		year,
		month,
		day;

	getdate(year, month, day);

	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);

	new
		register_date[50],
		register_ip[30],
		last_online[30],
		account_email[50];

	GetPlayerIp(playerid, player_ip, sizeof player_ip);


	teleport_grace_time[playerid] = 10;
	weapon_check_delay[playerid] = 7;

	new name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);

	if(Account_Exists(name))
	{
		new account = Account_Open(name);

		Account_GetInt(account, "level", player_info[playerid][pd_level]);
		Account_GetInt(account, "house", player_info[playerid][pd_house]);
		Account_GetInt(account, "business", player_info[playerid][pd_business]);
		Account_GetInt(account, "admin_level", player_info[playerid][pd_admin_level]);
		Account_GetInt(account, "rank_points", player_info[playerid][pd_rank_points]);
		Account_GetInt(account, "mobile_number", player_info[playerid][pd_mobile_number]);
		Account_GetInt(account, "car_fuel", player_info[playerid][pd_car_fuel]);
		Account_GetInt(account, "login_notice", player_info[playerid][pd_login_notice]);
		Account_GetInt(account, "cuffed", player_info[playerid][pd_cuffed]);
		Account_GetFloat(account, "health", player_info[playerid][pd_health]);
		Account_GetInt(account, "email_verified", player_info[playerid][pd_email_verified]);
		Account_GetInt(account, "ip_check", player_info[playerid][pd_ip_check]);
		Account_SetString(account, "last_ip", player_ip);
		Account_GetInt(account, "phone_book", player_info[playerid][pd_phone_book]);
		Account_GetInt(account, "in_hospital", player_info[playerid][pd_in_hospital]);
		Account_GetInt(account, "directory", player_info[playerid][pd_directory]);
		Account_GetString(account, "last_ip", last_ip);
		Account_GetString(account, "register_ip", register_ip);
		Account_GetInt(account, "car", player_info[playerid][pd_car][0]);
		Account_GetInt(account, "donate_total", player_info[playerid][pd_donate_total]);
		Account_GetInt(account, "last_donate", player_info[playerid][pd_last_donate]);
		Account_GetInt(account, "donate_balance", player_info[playerid][pd_donate_balance]);
		Account_GetInt(account, "vip", player_info[playerid][pd_vip]);
		Account_GetInt(account, "registered", player_info[playerid][pd_registered]);
		Account_GetInt(account, "sex", player_info[playerid][pd_sex]);
		Account_GetInt(account, "arrests", player_info[playerid][pd_arrests]);
		Account_GetInt(account, "muted", player_info[playerid][pd_muted]);
		Account_GetInt(account, "crimes", player_info[playerid][pd_crimes]);
		Account_GetInt(account, "exp", player_info[playerid][pd_exp]);
		Account_GetInt(account, "cash", player_info[playerid][pd_cash]);
		Account_GetInt(account, "kills", player_info[playerid][pd_kills]);
		Account_GetInt(account, "deaths", player_info[playerid][pd_deaths]);
		Account_GetInt(account, "job_salary", player_info[playerid][pd_job_salary]);
		Account_GetInt(account, "jailed", player_info[playerid][pd_jailed]);
		Account_GetInt(account, "jail_time", player_info[playerid][pd_jail_time]);
		Account_GetInt(account, "materials", player_info[playerid][pd_materials]);
		Account_GetInt(account, "drugs", player_info[playerid][pd_drugs]);
		Account_GetInt(account, "leader", player_info[playerid][pd_leader]);
		Account_GetInt(account, "faction", player_info[playerid][pd_faction]);
		Account_GetInt(account, "faction_rank", player_info[playerid][pd_rank]);
		Account_GetInt(account, "job", player_info[playerid][pd_job]);
		Account_GetInt(account, "drive_license", player_info[playerid][pd_drive_license]);
		Account_GetInt(account, "business_license", player_info[playerid][pd_business_license]);
		Account_GetInt(account, "fly_license", player_info[playerid][pd_fly_license]);
		Account_GetInt(account, "boat_license", player_info[playerid][pd_boat_license]);
		Account_GetInt(account, "gun_license", player_info[playerid][pd_gun_license]);
		Account_GetInt(account, "skill_deagle", player_info[playerid][pd_gun_skill][1]);
		Account_GetInt(account, "skill_smg", player_info[playerid][pd_gun_skill][2]);
		Account_GetInt(account, "skill_ak47", player_info[playerid][pd_gun_skill][3]);
		Account_GetInt(account, "skill_m4", player_info[playerid][pd_gun_skill][4]);
		Account_GetInt(account, "skill_silenced", player_info[playerid][pd_gun_skill][0]);
		Account_GetInt(account, "skill_shotgun", player_info[playerid][pd_gun_skill][5]);
		Account_GetInt(account, "skin", player_info[playerid][pd_skin][0]);
		Account_GetInt(account, "second_skin", player_info[playerid][pd_skin][1]);
		Account_GetInt(account, "uniform_skin", player_info[playerid][pd_uniform_skin]);
		Account_GetInt(account, "phone_number", player_info[playerid][pd_phone_number]);
		Account_GetInt(account, "tutorial", player_info[playerid][pd_tutorial]);
		Account_GetInt(account, "warns", player_info[playerid][pd_warns]);
		Account_GetInt(account, "warn_expires", player_info[playerid][pd_warn_expires]);
		Account_GetInt(account, "warn_expire_time", player_info[playerid][pd_warn_expire_time]);
		Account_GetInt(account, "married", player_info[playerid][pd_married]);
		Account_GetInt(account, "mute_time", player_info[playerid][pd_mute_time]);
		Account_GetInt(account, "phone_balance", player_info[playerid][pd_phone_balance]);
		Account_GetInt(account, "bank", player_info[playerid][pd_bank]);
		Account_GetInt(account, "skill_box", player_info[playerid][pd_fight_skill][0]);
		Account_GetInt(account, "skill_kongfu", player_info[playerid][pd_fight_skill][1]);
		Account_GetInt(account, "skill_kickbox", player_info[playerid][pd_fight_skill][2]);
		Account_GetInt(account, "lawfulness", player_info[playerid][pd_lawfulness]);
		Account_GetInt(account, "drug_addiction", player_info[playerid][pd_drug_addiction]);
		Account_GetInt(account, "materials", player_info[playerid][pd_materials]);
		Account_GetInt(account, "car_condition", player_info[playerid][pd_car_condition]);
		Account_GetInt(account, "tuning_wheels", player_info[playerid][pd_car_tuning][0]);
		Account_GetInt(account, "tuning_hood", player_info[playerid][pd_car_tuning][1]);
		Account_GetInt(account, "tuning_spoiler", player_info[playerid][pd_car_tuning][2]);
		Account_GetInt(account, "tuning_front_bumper", player_info[playerid][pd_car_tuning][3]);
		Account_GetInt(account, "tuning_rear_bumper", player_info[playerid][pd_car_tuning][4]);
		Account_GetInt(account, "tuning_roof", player_info[playerid][pd_car_tuning][5]);
		Account_GetInt(account, "tuning_side_skirt", player_info[playerid][pd_car_tuning][8]);
		Account_GetInt(account, "tuning_nitro", player_info[playerid][pd_car_tuning][6]);
		Account_GetInt(account, "tuning_hydraulics", player_info[playerid][pd_car_tuning][7]);
		Account_GetInt(account, "tuning_side_skirt", player_info[playerid][pd_car_tuning][8]);
		Account_GetInt(account, "tuning_lamps", player_info[playerid][pd_car_tuning][9]);
		Account_GetInt(account, "tuning_exhaust", player_info[playerid][pd_car_tuning][10]);
		Account_GetInt(account, "tuning_vent_right", player_info[playerid][pd_car_tuning][11]);
		Account_GetInt(account, "tuning_vent_left", player_info[playerid][pd_car_tuning][12]);
		Account_GetInt(account, "car_color1", player_info[playerid][pd_car_tuning][13]);
		Account_GetInt(account, "car_color2", player_info[playerid][pd_car_tuning][14]);
		Account_GetInt(account, "workshop", player_info[playerid][pd_workshop]);
		Account_GetInt(account, "jail_place", player_info[playerid][pd_jail_place]);
		Account_GetInt(account, "house_refund", player_info[playerid][pd_house_refund]);
		Account_GetInt(account, "wanted_level", player_info[playerid][pd_wanted_level]);
		Account_GetInt(account, "lockpicks", player_info[playerid][pd_lockpicks]);
		Account_GetInt(account, "game_time", player_info[playerid][pd_game_time]);
		Account_GetInt(account, "rob_cooldown", player_info[playerid][pd_rob_cooldown]);
		Account_GetInt(account, "hijack_cooldown", player_info[playerid][pd_hijack_cooldown]);
		Account_GetInt(account, "register_number", player_info[playerid][pd_register_number]);
		Account_GetString(account, "car_number", car_number);
		Account_GetInt(account, "trucker_exp", player_info[playerid][pd_trucker_exp]);
		Account_GetInt(account, "trucker_level", player_info[playerid][pd_trucker_level]);
		Account_GetInt(account, "wanted_deaths", player_info[playerid][pd_wanted_deaths]);
		Account_GetInt(account, "vote_cooldown", player_info[playerid][pd_vote_cooldown]);
		Account_GetInt(account, "fight_style", player_info[playerid][pd_fight_style]);
		Account_GetInt(account, "active_skin", player_info[playerid][pd_skin][2]);
		Account_GetInt(account, "taxi_level", player_info[playerid][pd_taxi_level]);
		Account_GetInt(account, "taxi_exp", player_info[playerid][pd_taxi_exp]);
		Account_GetInt(account, "hunger", player_info[playerid][pd_hunger]);
		Account_GetInt(account, "car_panels", player_info[playerid][pd_car_damage][0]);
		Account_GetInt(account, "car_doors", player_info[playerid][pd_car_damage][1]);
		Account_GetInt(account, "car_lights", player_info[playerid][pd_car_damage][2]);
		Account_GetInt(account, "car_tires", player_info[playerid][pd_car_damage][3]);
		Account_GetInt(account, "hotel_room", player_info[playerid][pd_hotel_room]);
		Account_GetString(account, "register_date", register_date);
		Account_GetString(account, "last_online", last_online);
		Account_GetString(account, "email", account_email);
		Account_GetInt(account, "faction_time", player_info[playerid][pd_faction_time]);
		Account_GetInt(account, "cars_stolen", player_info[playerid][pd_cars_stolen]);
		Account_GetInt(account, "spawn_at_house", player_info[playerid][pd_spawn_at_house]);
		Account_GetInt(account, "reprimands", player_info[playerid][pd_reprimands]);
		Account_Close(account);
	}


	format(player_temp[playerid][pt_register_date], 30, register_date);
	format(player_temp[playerid][pt_last_ip], 30, last_ip);
	format(player_temp[playerid][pt_register_ip], 30, register_ip);
	format(player_temp[playerid][pt_last_online], 30, last_online);
	format(player_temp[playerid][pt_email], 30, account_email);
	ResetPlayerMoney(playerid);


	is_logged_in[playerid] = true;


	UpdateAdminMember(playerid);
	UpdateFactionMember(playerid);
	PlayerSync_Init(playerid);


	if(!player_info[playerid][pd_registered])
	{
		SetPlayerHealthAC(playerid, 100.0);
		SetPlayerCameraPos(playerid, -2554.4268, 1519.9972, 147.4171);
		SetPlayerCameraLookAt(playerid, -2576.2820, 1551.5010, 147.4171);
		Dialog_Show(playerid, Dialog:RegGender);
		TogglePlayerControllable(playerid, false);

		return 1;
	}


	UpdateSatietyBar(playerid);
	SetPlayerHealthAC(playerid, player_info[playerid][pd_health]);

	if(player_info[playerid][pd_cash] <= 0)
		player_info[playerid][pd_cash] = 0;


	if(player_info[playerid][pd_faction] <= 0)
		player_info[playerid][pd_rank] = 0;


	if(player_info[playerid][pd_skin][0] == 0)
		player_info[playerid][pd_skin][0] = 230;


	if(player_info[playerid][pd_skin][1] == 0)
		player_info[playerid][pd_skin][0] = 230;


	if(player_info[playerid][pd_workshop] != 255)
		workshop_info[player_info[playerid][pd_workshop]][wd_owner_online] = 1;


	new property = player_info[playerid][pd_business];

	if(property != NO_BUSINESS)
	{
		if(property < 100)
			business_info[property][bd_owner_online] = 1;


		if(property >= 100)
			fuel_station_info[property - 100][fsd_owner_online] = 1;
	}


	if(player_info[playerid][pd_house] != NO_HOUSE)
	{
		house_info[player_info[playerid][pd_house]][hd_owner_online] = 1;


		CreateHouseCar(playerid);
	}


	new
		greeting[40],
		greet_name[20];

	switch(hour)
	{
		case 18..23:
			greeting = "Добрый вечер";

		case 12..17:
			greeting = "Добрый день";

		case 0..4:
			greeting = "Доброй ночи";

		case 5..11:
			greeting = "Доброе утро";
	}


	switch(player_info[playerid][pd_sex])
	{
		case 1:
			greet_name = "уважаемый";

		case 2:
			greet_name = "уважаемая";
	}


	if(player_info[playerid][pd_vip] > 0)
		SendClientMessage(playerid, 0xF47A00AA, " %s, %s %s!", greeting, greet_name, PlayerName(playerid));
	else
		SendClientMessage(playerid, CBLUEE, " %s %s, %s!", greeting, greet_name, PlayerName(playerid));


	GameTextForPlayer(playerid, "~w~WELCOME~n~~b~   %s", 5000, 1, PlayerName(playerid));


	if(!player_info[playerid][pd_email_verified])
	{
		SendClientMessage(playerid, -1, "Внимание! На данном аккаунте не подтверждёна Электронная почта");
		SendClientMessage(
			playerid,
			-1,
			"Пожалуйста, введите /menu далее выберите {6FED3E}Безопасность{FFFFFF}, затем {6FED3E}Подтвердить E-Mail адрес"
		);
	}


	switch(player_info[playerid][pd_fight_style])
	{
		case 1:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);

		case 2:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);

		case 3:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);

		case 4:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
	}


	if(player_info[playerid][pd_cuffed])
	{
		switch(player_info[playerid][pd_wanted_level])
		{
			case 1:
				player_info[playerid][pd_jail_time] = 600;

			case 2:
				player_info[playerid][pd_jail_time] = 1200;

			case 3:
				player_info[playerid][pd_jail_time] = 1800;

			case 4:
				player_info[playerid][pd_jail_time] = 2400;

			case 5:
				player_info[playerid][pd_jail_time] = 3000;

			case 6:
				player_info[playerid][pd_jail_time] = 3600;
		}


		player_info[playerid][pd_wanted_level] = 0;
		player_info[playerid][pd_jailed] = 1;
		player_info[playerid][pd_jail_place] = 1;


		SetPlayerWantedLevel(playerid, 0);


		player_info[playerid][pd_cuffed] = false;


		SetPlayerWantedLevel(playerid, 0);
	}


	if(player_info[playerid][pd_donate_balance] > 0)
	{
		SendClientMessage(playerid, 0x00FF00AA, "Уведомление: На ваш аккаунт поступили денежные средства");
		SendClientMessage(playerid, -1, "Чтобы ими воспользоваться, введите: /menu далее выберите Донат");
		PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
	}


	switch(player_info[playerid][pd_login_notice])
	{
		case 9:
		{
			SendClientMessage(playerid, CYELLOW, "Уведомление: Вы были уволены из организации лидером");
			PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);


			player_info[playerid][pd_login_notice] = 0;
			player_info[playerid][pd_rank_points] = 0;
			player_info[playerid][pd_reprimands] = 0;
		}

		case 3:
		{
			SendClientMessage(playerid, CYELLOW, "Уведомление: Вы получили 100 000$, за приглашённого друга.");
			PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
			GivePlayerMoneyAC(playerid, 100000);


			player_info[playerid][pd_login_notice] = 0;
		}

		case 2:
		{
			SendClientMessage(playerid, CYELLOW, "Уведомление: Ваш бизнес был продан государству за неуплату налогов.");
			PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);


			player_info[playerid][pd_login_notice] = 0;
		}
	}


	if(player_info[playerid][pd_house_refund] > 0)
	{
		SendClientMessage(playerid, CYELLOW, "Уведомление: Ваш дом был продан государству за неуплату налогов.");
		SendClientMessage(playerid, CYELLOW, "Забрать деньги за дом вы можете в любом банке штата.");
		PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);
	}


	if(player_info[playerid][pd_warn_expires])
	{
		if(gettime() >= player_info[playerid][pd_warn_expire_time])
		{
			if(player_info[playerid][pd_warns] > 0)
			{
				SendClientMessage(
					playerid,
					CYELLOW,
					"Уведомление: Поздравляем! С вашего аккаунта было снято одно предупреждение!"
				);
				PlayerPlaySound(playerid, 6401, 0.0, 0.0, 0.0);


				player_info[playerid][pd_warns] -= 1;
				player_info[playerid][pd_warn_expire_time] = 0;
				player_info[playerid][pd_warn_expires] = false;
			}
		}
	}


	teleport_grace_time[playerid] = 30;


	RespawnPlayer(playerid);


	teleport_grace_time[playerid] = 30;
	weapon_check_delay[playerid] = 10;


	SyncLockedDoors(playerid);


	afk_data[playerid][ad_spawned] = true;


	return SavePlayer(playerid);
}



stock Account_SetHash(const name[], const column[], const plain[])
{
	bcrypt_hash(0, "OnAccountHashed", plain, BCRYPT_COST, "ss", name, column);

	return 1;
}


stock Account_VerifyHash(playerid, const name[], const column[], const plain[], const callback[])
{
	new
		hash[BCRYPT_HASH_LENGTH],
		account = Account_Open(name);

	if(account != ACC_INVALID)
	{
		Account_GetString(account, column, hash);
		Account_Close(account);
	}


	bcrypt_verify(playerid, callback, plain, hash, "i", player_session_id[playerid]);


	return 1;
}


stock RegisterPlayer(playerid, const password[])
{
	if(!IsPlayerConnected(playerid))
		return 1;


	registered_player_count += 1;
	player_info[playerid][pd_register_number] = registered_player_count;

	new
		player_ip[25],
		date_text[100],
		year,
		month,
		day;

	getdate(year, month, day);
	GetPlayerIp(playerid, player_ip, sizeof player_ip);

	new name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);

	if(Account_Exists(name))
	{
		new account = Account_Open(name);

		Account_SetString(account, "password_hash", password);
		Account_SetInt(account, "level", player_info[playerid][pd_level]);
		Account_SetInt(account, "house", player_info[playerid][pd_house]);
		Account_SetInt(account, "business", player_info[playerid][pd_business]);
		Account_SetInt(account, "admin_level", player_info[playerid][pd_admin_level]);
		Account_SetInt(account, "rank_points", player_info[playerid][pd_rank_points]);
		Account_SetInt(account, "mobile_number", player_info[playerid][pd_mobile_number]);
		Account_SetInt(account, "car_fuel", player_info[playerid][pd_car_fuel]);
		Account_SetInt(account, "login_notice", player_info[playerid][pd_login_notice]);
		Account_SetInt(account, "cuffed", player_info[playerid][pd_cuffed]);
		Account_SetFloat(account, "health", player_info[playerid][pd_health]);
		Account_SetInt(account, "email_verified", player_info[playerid][pd_email_verified]);
		Account_SetInt(account, "ip_check", player_info[playerid][pd_ip_check]);
		Account_SetInt(account, "phone_book", player_info[playerid][pd_phone_book]);
		Account_SetInt(account, "in_hospital", player_info[playerid][pd_in_hospital]);
		Account_SetInt(account, "directory", player_info[playerid][pd_directory]);
		Account_SetInt(account, "car", player_info[playerid][pd_car][0]);
		Account_SetInt(account, "donate_total", player_info[playerid][pd_donate_total]);
		Account_SetInt(account, "last_donate", player_info[playerid][pd_last_donate]);
		Account_SetInt(account, "donate_balance", player_info[playerid][pd_donate_balance]);
		Account_SetInt(account, "vip", player_info[playerid][pd_vip]);
		Account_SetInt(account, "registered", player_info[playerid][pd_registered]);
		Account_SetInt(account, "sex", player_info[playerid][pd_sex]);
		Account_SetInt(account, "arrests", player_info[playerid][pd_arrests]);
		Account_SetInt(account, "muted", player_info[playerid][pd_muted]);
		Account_SetInt(account, "crimes", player_info[playerid][pd_crimes]);
		Account_SetInt(account, "exp", player_info[playerid][pd_exp]);
		Account_SetInt(account, "cash", player_info[playerid][pd_cash]);
		Account_SetInt(account, "kills", player_info[playerid][pd_kills]);
		Account_SetInt(account, "deaths", player_info[playerid][pd_deaths]);
		Account_SetInt(account, "job_salary", player_info[playerid][pd_job_salary]);
		Account_SetInt(account, "jailed", player_info[playerid][pd_jailed]);
		Account_SetInt(account, "jail_time", player_info[playerid][pd_jail_time]);
		Account_SetInt(account, "materials", player_info[playerid][pd_materials]);
		Account_SetInt(account, "drugs", player_info[playerid][pd_drugs]);
		Account_SetInt(account, "leader", player_info[playerid][pd_leader]);
		Account_SetInt(account, "faction", player_info[playerid][pd_faction]);
		Account_SetInt(account, "faction_rank", player_info[playerid][pd_rank]);
		Account_SetInt(account, "job", player_info[playerid][pd_job]);
		Account_SetInt(account, "drive_license", player_info[playerid][pd_drive_license]);
		Account_SetInt(account, "business_license", player_info[playerid][pd_business_license]);
		Account_SetInt(account, "fly_license", player_info[playerid][pd_fly_license]);
		Account_SetInt(account, "boat_license", player_info[playerid][pd_boat_license]);
		Account_SetInt(account, "gun_license", player_info[playerid][pd_gun_license]);
		Account_SetInt(account, "skill_deagle", player_info[playerid][pd_gun_skill][1]);
		Account_SetInt(account, "skill_smg", player_info[playerid][pd_gun_skill][2]);
		Account_SetInt(account, "skill_ak47", player_info[playerid][pd_gun_skill][3]);
		Account_SetInt(account, "skill_m4", player_info[playerid][pd_gun_skill][4]);
		Account_SetInt(account, "skill_silenced", player_info[playerid][pd_gun_skill][0]);
		Account_SetInt(account, "skill_shotgun", player_info[playerid][pd_gun_skill][5]);
		Account_SetInt(account, "skin", player_info[playerid][pd_skin][0]);
		Account_SetInt(account, "second_skin", player_info[playerid][pd_skin][1]);
		Account_SetInt(account, "uniform_skin", player_info[playerid][pd_uniform_skin]);
		Account_SetInt(account, "phone_number", player_info[playerid][pd_phone_number]);
		Account_SetInt(account, "tutorial", 0);
		Account_SetInt(account, "warns", player_info[playerid][pd_warns]);
		Account_SetInt(account, "warn_expires", player_info[playerid][pd_warn_expires]);
		Account_SetInt(account, "warn_expire_time", player_info[playerid][pd_warn_expire_time]);
		Account_SetInt(account, "married", player_info[playerid][pd_married]);
		Account_SetInt(account, "mute_time", player_info[playerid][pd_mute_time]);
		Account_SetInt(account, "phone_balance", player_info[playerid][pd_phone_balance]);
		Account_SetInt(account, "bank", player_info[playerid][pd_bank]);
		Account_SetInt(account, "skill_box", player_info[playerid][pd_fight_skill][0]);
		Account_SetInt(account, "skill_kongfu", player_info[playerid][pd_fight_skill][1]);
		Account_SetInt(account, "skill_kickbox", player_info[playerid][pd_fight_skill][2]);
		Account_SetInt(account, "lawfulness", player_info[playerid][pd_lawfulness]);
		Account_SetInt(account, "materials", player_info[playerid][pd_materials]);
		Account_SetInt(account, "car_condition", player_info[playerid][pd_car_condition]);
		Account_SetInt(account, "tuning_wheels", player_info[playerid][pd_car_tuning][0]);
		Account_SetInt(account, "tuning_hood", player_info[playerid][pd_car_tuning][1]);
		Account_SetInt(account, "tuning_spoiler", player_info[playerid][pd_car_tuning][2]);
		Account_SetInt(account, "tuning_front_bumper", player_info[playerid][pd_car_tuning][3]);
		Account_SetInt(account, "tuning_rear_bumper", player_info[playerid][pd_car_tuning][4]);
		Account_SetInt(account, "tuning_roof", player_info[playerid][pd_car_tuning][5]);
		Account_SetInt(account, "tuning_side_skirt", player_info[playerid][pd_car_tuning][8]);
		Account_SetInt(account, "tuning_nitro", player_info[playerid][pd_car_tuning][6]);
		Account_SetInt(account, "tuning_hydraulics", player_info[playerid][pd_car_tuning][7]);
		Account_SetInt(account, "tuning_side_skirt", player_info[playerid][pd_car_tuning][8]);
		Account_SetInt(account, "tuning_lamps", player_info[playerid][pd_car_tuning][9]);
		Account_SetInt(account, "tuning_exhaust", player_info[playerid][pd_car_tuning][10]);
		Account_SetInt(account, "tuning_vent_right", player_info[playerid][pd_car_tuning][11]);
		Account_SetInt(account, "tuning_vent_left", player_info[playerid][pd_car_tuning][12]);
		Account_SetInt(account, "car_color1", player_info[playerid][pd_car_tuning][13]);
		Account_SetInt(account, "car_color2", player_info[playerid][pd_car_tuning][14]);
		Account_SetInt(account, "workshop", player_info[playerid][pd_workshop]);
		Account_SetInt(account, "jail_place", player_info[playerid][pd_jail_place]);
		Account_SetInt(account, "wanted_level", player_info[playerid][pd_wanted_level]);
		Account_SetInt(account, "lockpicks", player_info[playerid][pd_lockpicks]);
		Account_SetInt(account, "game_time", player_info[playerid][pd_game_time]);
		Account_SetInt(account, "rob_cooldown", player_info[playerid][pd_rob_cooldown]);
		Account_SetInt(account, "hijack_cooldown", player_info[playerid][pd_hijack_cooldown]);
		Account_SetInt(account, "register_number", player_info[playerid][pd_register_number]);
		Account_SetInt(account, "trucker_exp", player_info[playerid][pd_trucker_exp]);
		Account_SetInt(account, "trucker_level", player_info[playerid][pd_trucker_level]);
		Account_SetString(account, "register_ip", player_ip);
		format(date_text, sizeof date_text, "%i/%i/%i", day, month, year);
		Account_SetString(account, "register_date", date_text);
		Account_SetInt(account, "wanted_deaths", player_info[playerid][pd_wanted_deaths]);
		Account_SetInt(account, "vote_cooldown", player_info[playerid][pd_vote_cooldown]);
		Account_SetInt(account, "fight_style", player_info[playerid][pd_fight_style]);
		Account_SetInt(account, "active_skin", player_info[playerid][pd_skin][2]);
		Account_SetInt(account, "taxi_level", player_info[playerid][pd_taxi_level]);
		Account_SetInt(account, "taxi_exp", player_info[playerid][pd_taxi_exp]);
		Account_SetInt(account, "hunger", player_info[playerid][pd_hunger]);
		Account_SetInt(account, "car_panels", player_info[playerid][pd_car_damage][0]);
		Account_SetInt(account, "car_doors", player_info[playerid][pd_car_damage][1]);
		Account_SetInt(account, "car_lights", player_info[playerid][pd_car_damage][2]);
		Account_SetInt(account, "car_tires", player_info[playerid][pd_car_damage][3]);
		Account_SetInt(account, "hotel_room", player_info[playerid][pd_hotel_room]);
		Account_SetString(account, "old_name", "-");
		Account_SetInt(account, "faction_time", player_info[playerid][pd_faction_time]);
		Account_SetInt(account, "cars_stolen", player_info[playerid][pd_cars_stolen]);
		Account_SetInt(account, "spawn_at_house", player_info[playerid][pd_spawn_at_house]);
		Account_SetInt(account, "reprimands", player_info[playerid][pd_reprimands]);
		Account_Close(account);
	}


	return 1;
}


stock ShowSkinSelect(playerid)
{
	SetPlayerHealthAC(playerid, 100.0);
	SendClientMessage(playerid, -1, "Выберите вид своего персонажа:");
	SendClientMessage(playerid, 0x83F031AA, "Для этого используйте клавиши (стрелки): 'Влево' и 'Вправо'");
	SendClientMessage(
		playerid,
		0x83F031AA,
		"Чтобы подтвердить свой выбор, нажмите клавишу - 'Прыжок' (пробел по умолчанию)"
	);
	SetPlayerPosAC(playerid, 215.0159, -41.6145, 1002.0234);
	SetPlayerFacingAngle(playerid, 87.8030);
	SetPlayerCameraPos(playerid, 211.0830, -41.4686, 1001.8047);
	SetPlayerCameraLookAt(playerid, 215.0159, -41.6145, 1002.0234);
	SetPlayerInterior(playerid, 1);
	TogglePlayerControllable(playerid, false);
	SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);
	SetPlayerVirtualWorld(playerid, 2 + random(100));
	GameTextForPlayer(playerid, "~g~Select your character", 600000, GAME_TEXT_SUBTITLE);

	return 1;
}



DialogCreate:RegGender(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:RegGender,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}[5/5]: Выбор пола",
		"Какого пола будет твой персонаж?\n",
		"Мужчина",
		"Женщина"
	);
}

DialogResponse:RegGender(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	player_info[playerid][pd_level] = 1;
	player_info[playerid][pd_hunger] = 100;
	player_info[playerid][pd_house] = NO_HOUSE;
	player_info[playerid][pd_business] = NO_BUSINESS;
	player_info[playerid][pd_workshop] = 255;
	player_info[playerid][pd_tutorial] = false;
	player_info[playerid][pd_registered] = true;
	player_info[playerid][pd_cash] = 500;
	player_info[playerid][pd_phone_balance] = 100;
	player_info[playerid][pd_skin][0] = 230;
	player_info[playerid][pd_skin][1] = 230;
	player_info[playerid][pd_car][0] = 462;
	player_info[playerid][pd_car_condition] = 100;
	player_info[playerid][pd_hotel_room] = 1 + random(7);
	player_info[playerid][pd_phone_number] = 1000 + random(89999);


	SetPlayerHealthAC(playerid, 100.0);


	is_logged_in[playerid] = true;


	if(response)
	{
		RespawnPlayer(playerid);


		player_info[playerid][pd_sex] = 1;
		player_info[playerid][pd_skin][0] = 200;
		player_info[playerid][pd_uniform_skin] = 200;


		return 1;
	}
	else
	{
		RespawnPlayer(playerid);


		player_info[playerid][pd_sex] = 2;
		player_info[playerid][pd_skin][0] = 90;
		player_info[playerid][pd_uniform_skin] = 90;


		return 1;
	}
}


DialogResponse:RegReferrer(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new pass[50];

	if(response)
	{
		if(isnull(inputtext))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegReferrer,
				DIALOG_STYLE_INPUT,
				"{30C3F0}[4/5]: Кто Вас пригласил?",
				"{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.",
				BUTTON_NEXT,
				"Пропуск"
			);
		}


		if(!strcmp(PlayerName(playerid), inputtext))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegReferrer,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"{FF6347}Извините, но вы не можете указать свой никнейм.\n{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.",
				BUTTON_NEXT,
				"Пропуск"
			);
		}


		if(strlen(inputtext) < 6 || strlen(inputtext) > 20)
		{
			return Dialog_Open(
				playerid,
				Dialog:RegReferrer,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"{FF6347}Никнейм должен быть не менее 6 символов, и не более 20",
				BUTTON_NEXT,
				"Пропуск"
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
						Dialog:RegReferrer,
						DIALOG_STYLE_MSGBOX,
						MSG_ERROR,
						"{FF6347}Никнейм не должен состоять из латиници!",
						"Повтор",
						""
					);
				}
			}
		}


		if(!Account_Exists(inputtext))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegReferrer,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"{FFFFFF}Данный игрок не играет на сервере или вы ошиблись в написание!\nВведите точный никнейм, либо нажмите 'Пропуск'",
				BUTTON_NEXT,
				"Пропуск"
			);
		}


		if(Account_Exists(inputtext))
		{
			new account = Account_Open(PlayerName(playerid));

			Account_SetString(account, "referrer", inputtext);
			Account_Close(account);
		}


		if(Account_Exists(PlayerName(playerid)))
		{
			new referrer_account = Account_Open(PlayerName(playerid));

			Account_GetString(referrer_account, "password_hash", pass);
			Account_Close(referrer_account);
		}


		LoadPlayerAccount(playerid, pass);


		return 1;
	}
	else
	{
		if(Account_Exists(PlayerName(playerid)))
		{
			new target_account = Account_Open(PlayerName(playerid));

			Account_GetString(target_account, "password_hash", pass);
			Account_Close(target_account);
		}


		LoadPlayerAccount(playerid, pass);


		return 1;
	}
}


DialogResponse:RegEmail(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		if(isnull(inputtext))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegEmail,
				DIALOG_STYLE_INPUT,
				"{30C3F0}[3/5]: Электронная почта:",
				"{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nС помощью почты можно будет восстановить утерянный пароль:",
				BUTTON_NEXT,
				BUTTON_BACK
			);
		}


		if((strfind(inputtext, "@", true) == -1) || (strfind(inputtext, ".", true) == -1))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegEmail,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"{FF6347}E-Mail адрес указан неверно!\n{FFFFFF}Пожалуйста введите адрес вашей электронной почты.\nС помощью почты можно будет восстановить утерянный пароль:",
				BUTTON_NEXT,
				BUTTON_BACK
			);
		}


		if(strlen(inputtext) < 6 || strlen(inputtext) > 30)
		{
			return Dialog_Open(
				playerid,
				Dialog:RegEmail,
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
						Dialog:RegEmail,
						DIALOG_STYLE_MSGBOX,
						MSG_ERROR,
						"{FF6347}E-mail не должен состоять из латиници!",
						"Повтор",
						""
					);
				}
			}
		}


		if(Mail_Exists(inputtext))
		{
			return Dialog_Open(
				playerid,
				Dialog:RegEmail,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"Данный E-Mail адрес уже зарегестрирован в базе данных!\nВведите другой адрес вашей электронной почты:",
				BUTTON_NEXT,
				BUTTON_BACK
			);
		}


		if(Account_Exists(PlayerName(playerid)))
		{
			new account = Account_Open(PlayerName(playerid));

			Account_SetString(account, "email", inputtext);
			Account_Close(account);
		}


		Dialog_Open(
			playerid,
			Dialog:RegReferrer,
			DIALOG_STYLE_INPUT,
			"{30C3F0}[4/5]: Кто Вас пригласил?",
			"{FFFFFF}Введите ник игрока, который пригласил вас на сервер.\n{46F06D}После достижения вами 3 уровня, ваш друг получит вознаграждение.",
			BUTTON_NEXT,
			"Пропуск"
		);


		return 1;
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:RegPassword,
			DIALOG_STYLE_INPUT,
			"{30C3F0}[2/5]: Регистрация",
			"{FFFFFF}Вам необходимо придумать пароль.\n{46F06D}Примечания:\n1. Пароль чувствителен к регистру.\n2. Длина пароля от 6 до 15 символов.\n3. Пароль может состоять только из латинских символов.\n{FFFFFF}Введите придуманный пароль в строчку ниже:",
			"Далее",
			BUTTON_BACK
		);

		return 1;
	}
}


DialogResponse:Login(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(response)
	{
		if(isnull(inputtext))
		{
			format(
				string,
				sizeof string,
				"{30C3F0}%s, {FFFFFF}добро пожаловать на сервер {37EB23}"NAME_SERVER"\n{FFFFFF}Данный аккаунт зарегестрирован.\nВведите ваш пароль в строчку ниже:",
				PlayerName(playerid)
			);
			Dialog_Open(
				playerid,
				Dialog:Login,
				DIALOG_STYLE_PASSWORD,
				"{51FF00}Авторизация",
				string,
				"Войти",
				BUTTON_CANCEL
			);

			return 1;
		}


		for(new i = strlen(inputtext); i != 0; --i)
		{
			switch(inputtext[i])
			{
				case 'А'..'Я', 'а'..'я', ' ':
				{
					return Dialog_Open(
						playerid,
						Dialog:Login,
						DIALOG_STYLE_MSGBOX,
						MSG_ERROR,
						"{1BE028}Введёный вами пароль содержит русские буквы!\nСмените раскладку клавиатуры!",
						"Повтор",
						""
					);
				}
			}
		}


		new name[MAX_PLAYER_NAME];

		GetPlayerName(playerid, name, sizeof name);
		Account_VerifyHash(playerid, name, "password_hash", inputtext, "OnLoginPasswordCheck");


		return 1;
	}
	else
		return KickPlayerDelayed(playerid);
}


DialogResponse:RegPassword(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:RulesPage2,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}[2/5]: Правила сервера 2/2",
			rules_short_text,
			BUTTON_NEXT,
			BUTTON_BACK
		);

		return 1;
	}


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:RegPassword,
			DIALOG_STYLE_INPUT,
			"{30C3F0}[2/5]: Регистрация",
			"{FFFFFF}Вам необходимо придумать пароль.\n{46F06D}Примечания:\n1. Пароль чувствителен к регистру.\n2. Длина пароля от 6 до 15 символов.\n3. Пароль может состоять только из латинских символов.\n{FFFFFF}Введите придуманный пароль в строчку ниже:",
			"Далее",
			BUTTON_BACK
		);
	}


	if(strlen(inputtext) < 6 || strlen(inputtext) > 15)
	{
		Dialog_Open(
			playerid,
			Dialog:RegPassword,
			DIALOG_STYLE_MSGBOX,
			MSG_ERROR,
			"{FF6347}Длина пароля должна быть от 6 до 15 символов!",
			"Повтор",
			""
		);

		return 1;
	}


	for(new i = strlen(inputtext); i != 0; --i)
	{
		switch(inputtext[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
			{
				return Dialog_Open(
					playerid,
					Dialog:RegPassword,
					DIALOG_STYLE_MSGBOX,
					MSG_ERROR,
					"{1BE028}Введёный вами пароль содержит кириллицу!",
					"Повтор",
					""
				);
			}
		}
	}


	bcrypt_hash(playerid, "OnRegisterHashed", inputtext, BCRYPT_COST, "i", player_session_id[playerid]);


	return 1;
}


DialogCreate:AccountProtection(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AccountProtection,
		DIALOG_STYLE_PASSWORD,
		"{30C3F0}Защита аккаунта:",
		"{FFFFFF}Внимание! Ваш нынешний IP адрес не совпадает с предыдущим!\nВведите Ваш ключ безопасности в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:AccountProtection(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return KickPlayerDelayed(playerid);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:AccountProtection);


	new player_name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, player_name, sizeof player_name);
	Account_VerifyHash(playerid, player_name, "pin_hash", inputtext, "OnPinLoginCheck");


	return 1;
}



CMD:viborsdelal(playerid, const params[])
{
	SetPlayerVirtualWorld(playerid, 0);


	player_info[playerid][pd_skin][0] = GetPlayerSkin(playerid);

	SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);
	TogglePlayerControllable(playerid, true);


	player_info[playerid][pd_tutorial] = true;
	shop_skin_index[playerid] = 0;


	SendClientMessage(playerid, -1, "Поздравляем! Вы успешно прошли все этапы регистрации");
	SendClientMessage(
		playerid,
		CYELLOW,
		"Подсказка: Направляйтесь в автошколу для получения водительских прав (( Используйте /GPS » [1] Важные места места ))"
	);
	SendClientMessage(
		playerid,
		CYELLOW,
		"Подсказка: До автошколы вы можете доехать на мотороллере, либо бесплатно на такси"
	);
	SendClientMessage(playerid, CYELLOW, "Подсказка: Устроиться на работу, вы можете в мэрии города Лос Сантос");
	SendClientMessage(playerid, CYELLOW, "Подсказка: Вступить в организацию вы сможете со второго уровня");
	SendClientMessage(playerid, -1, "Подсказка: Мы настоятельно рекомендуем вам подтвердить свой E-Mail адрес");
	GTP_ClearGameTextForPlayer(playerid, GAME_TEXT_SUBTITLE);
	GameTextForPlayer(playerid, "~w~Welcome", 5000, 1);
	RespawnPlayer(playerid);
	StopAudioStreamForPlayer(playerid);


	return 1;
}
