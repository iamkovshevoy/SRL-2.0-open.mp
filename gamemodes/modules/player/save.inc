/*
	SRL - player/save
	Сохранение и сброс данных игрока
*/
#if defined _srl_player_save_included
	#endinput
#endif
#define _srl_player_save_included

#include <YSI_Coding\y_hooks>

forward SavePlayer(playerid);

// ----- события -----
hook OnSecond(hour, minute, second)
{
	static saveTick;
	PlayerSync_SaveAll(); // audit save
	if(++saveTick >= 600) // полное сохранение раз в 10 минут
	{
		saveTick = 0;
		SaveAll();
	}
	return 1;
}

stock PlayerSync_Flush(playerid, set[])
{
	if(set[0] == '\0') return 0;
	new query[420];
	mysql_format(g_SqlHandle, query, sizeof(query), "UPDATE `accounts` SET %s WHERE `name` = '%e'", set, g_PlayerInfo[playerid][E_PLAYER_NAME]);
	mysql_tquery(g_SqlHandle, query);
	set[0] = '\0';
	return 1;
}

stock PlayerSync_Add(playerid, set[], const column[], value)
{
	new fieldText[48];
	format(fieldText, sizeof(fieldText), "%s`%s`=%i", set[0] ? "," : "", column, value);
	strcat(set, fieldText, 320);
	if(strlen(set) > 260) PlayerSync_Flush(playerid, set);
	return 1;
}

stock PlayerSync_Init(playerid)
{
	g_SavedValues[playerid][0] = _:g_PlayerInfo[playerid][E_PLAYER_LEVEL];
	g_SavedValues[playerid][1] = _:g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	g_SavedValues[playerid][2] = _:g_PlayerInfo[playerid][E_PLAYER_BUSINESS];
	g_SavedValues[playerid][3] = _:g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL];
	g_SavedValues[playerid][4] = _:g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS];
	g_SavedValues[playerid][5] = _:g_PlayerInfo[playerid][E_PLAYER_MOBILE_NUMBER];
	g_SavedValues[playerid][6] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL];
	g_SavedValues[playerid][7] = _:g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE];
	g_SavedValues[playerid][8] = _:g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND];
	g_SavedValues[playerid][9] = _:g_PlayerInfo[playerid][E_PLAYER_CUFFED];
	g_SavedValues[playerid][10] = _:g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED];
	g_SavedValues[playerid][11] = _:g_PlayerInfo[playerid][E_PLAYER_IP_CHECK];
	g_SavedValues[playerid][12] = _:g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK];
	g_SavedValues[playerid][13] = _:g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL];
	g_SavedValues[playerid][14] = _:g_PlayerInfo[playerid][E_PLAYER_DIRECTORY];
	g_SavedValues[playerid][15] = _:g_PlayerInfo[playerid][E_PLAYER_CAR][0];
	g_SavedValues[playerid][16] = _:g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL];
	g_SavedValues[playerid][17] = _:g_PlayerInfo[playerid][E_PLAYER_LAST_DONATE];
	g_SavedValues[playerid][18] = _:g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE];
	g_SavedValues[playerid][19] = _:g_PlayerInfo[playerid][E_PLAYER_VIP];
	g_SavedValues[playerid][20] = _:g_PlayerInfo[playerid][E_PLAYER_REGISTERED];
	g_SavedValues[playerid][21] = _:g_PlayerInfo[playerid][E_PLAYER_SEX];
	g_SavedValues[playerid][22] = _:g_PlayerInfo[playerid][E_PLAYER_ARRESTS];
	g_SavedValues[playerid][23] = _:g_PlayerInfo[playerid][E_PLAYER_MUTED];
	g_SavedValues[playerid][24] = _:g_PlayerInfo[playerid][E_PLAYER_CRIMES];
	g_SavedValues[playerid][25] = _:g_PlayerInfo[playerid][E_PLAYER_EXP];
	g_SavedValues[playerid][26] = _:g_PlayerInfo[playerid][E_PLAYER_CASH];
	g_SavedValues[playerid][27] = _:g_PlayerInfo[playerid][E_PLAYER_KILLS];
	g_SavedValues[playerid][28] = _:g_PlayerInfo[playerid][E_PLAYER_DEATHS];
	g_SavedValues[playerid][29] = _:g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY];
	g_SavedValues[playerid][30] = _:g_PlayerInfo[playerid][E_PLAYER_JAILED];
	g_SavedValues[playerid][31] = _:g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME];
	g_SavedValues[playerid][32] = _:g_PlayerInfo[playerid][E_PLAYER_MATERIALS];
	g_SavedValues[playerid][33] = _:g_PlayerInfo[playerid][E_PLAYER_DRUGS];
	g_SavedValues[playerid][34] = _:g_PlayerInfo[playerid][E_PLAYER_LEADER];
	g_SavedValues[playerid][35] = _:g_PlayerInfo[playerid][E_PLAYER_FACTION];
	g_SavedValues[playerid][36] = _:g_PlayerInfo[playerid][E_PLAYER_RANK];
	g_SavedValues[playerid][37] = _:g_PlayerInfo[playerid][E_PLAYER_JOB];
	g_SavedValues[playerid][38] = _:g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE];
	g_SavedValues[playerid][39] = _:g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE];
	g_SavedValues[playerid][40] = _:g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE];
	g_SavedValues[playerid][41] = _:g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE];
	g_SavedValues[playerid][42] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE];
	g_SavedValues[playerid][43] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1];
	g_SavedValues[playerid][44] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2];
	g_SavedValues[playerid][45] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3];
	g_SavedValues[playerid][46] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4];
	g_SavedValues[playerid][47] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0];
	g_SavedValues[playerid][48] = _:g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5];
	g_SavedValues[playerid][49] = _:g_PlayerInfo[playerid][E_PLAYER_SKIN][0];
	g_SavedValues[playerid][50] = _:g_PlayerInfo[playerid][E_PLAYER_SKIN][1];
	g_SavedValues[playerid][51] = _:g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN];
	g_SavedValues[playerid][52] = _:g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER];
	g_SavedValues[playerid][53] = _:g_PlayerInfo[playerid][E_PLAYER_TUTORIAL];
	g_SavedValues[playerid][54] = _:g_PlayerInfo[playerid][E_PLAYER_WARNS];
	g_SavedValues[playerid][55] = _:g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES];
	g_SavedValues[playerid][56] = _:g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME];
	g_SavedValues[playerid][57] = _:g_PlayerInfo[playerid][E_PLAYER_MARRIED];
	g_SavedValues[playerid][58] = _:g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME];
	g_SavedValues[playerid][59] = _:g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE];
	g_SavedValues[playerid][60] = _:g_PlayerInfo[playerid][E_PLAYER_BANK];
	g_SavedValues[playerid][61] = _:g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0];
	g_SavedValues[playerid][62] = _:g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1];
	g_SavedValues[playerid][63] = _:g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2];
	g_SavedValues[playerid][64] = _:g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS];
	g_SavedValues[playerid][65] = _:g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION];
	g_SavedValues[playerid][66] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION];
	g_SavedValues[playerid][67] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0];
	g_SavedValues[playerid][68] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1];
	g_SavedValues[playerid][69] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2];
	g_SavedValues[playerid][70] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3];
	g_SavedValues[playerid][71] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4];
	g_SavedValues[playerid][72] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5];
	g_SavedValues[playerid][73] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8];
	g_SavedValues[playerid][74] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6];
	g_SavedValues[playerid][75] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7];
	g_SavedValues[playerid][76] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9];
	g_SavedValues[playerid][77] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10];
	g_SavedValues[playerid][78] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11];
	g_SavedValues[playerid][79] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12];
	g_SavedValues[playerid][80] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13];
	g_SavedValues[playerid][81] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14];
	g_SavedValues[playerid][82] = _:g_PlayerInfo[playerid][E_PLAYER_WORKSHOP];
	g_SavedValues[playerid][83] = _:g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE];
	g_SavedValues[playerid][84] = _:g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL];
	g_SavedValues[playerid][85] = _:g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS];
	g_SavedValues[playerid][86] = _:g_PlayerInfo[playerid][E_PLAYER_GAME_TIME];
	g_SavedValues[playerid][87] = _:g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN];
	g_SavedValues[playerid][88] = _:g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN];
	g_SavedValues[playerid][89] = _:g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP];
	g_SavedValues[playerid][90] = _:g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL];
	g_SavedValues[playerid][91] = _:g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS];
	g_SavedValues[playerid][92] = _:g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN];
	g_SavedValues[playerid][93] = _:g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE];
	g_SavedValues[playerid][94] = _:g_PlayerInfo[playerid][E_PLAYER_SKIN][2];
	g_SavedValues[playerid][95] = _:g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL];
	g_SavedValues[playerid][96] = _:g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP];
	g_SavedValues[playerid][97] = _:g_PlayerInfo[playerid][E_PLAYER_HUNGER];
	g_SavedValues[playerid][98] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0];
	g_SavedValues[playerid][99] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1];
	g_SavedValues[playerid][100] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2];
	g_SavedValues[playerid][101] = _:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3];
	g_SavedValues[playerid][102] = _:g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM];
	g_SavedValues[playerid][103] = _:g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME];
	g_SavedValues[playerid][104] = _:g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN];
	g_SavedValues[playerid][105] = _:g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE];
	g_SavedValues[playerid][106] = _:g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS];
	g_SavedValuesReady[playerid] = true;
	return 1;
}

stock PlayerSync_Save(playerid, bool:force = false)
{
	if(!IsPlayerConnected(playerid) || g_IsLoggedIn[playerid] != true || g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] != true) return 0;
	new set[320];
	PS_INT(0, "level", g_PlayerInfo[playerid][E_PLAYER_LEVEL])
	PS_INT(1, "house", g_PlayerInfo[playerid][E_PLAYER_HOUSE])
	PS_INT(2, "business", g_PlayerInfo[playerid][E_PLAYER_BUSINESS])
	PS_INT(3, "admin_level", g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL])
	PS_INT(4, "rank_points", g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS])
	PS_INT(5, "mobile_number", g_PlayerInfo[playerid][E_PLAYER_MOBILE_NUMBER])
	PS_INT(6, "car_fuel", g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL])
	PS_INT(7, "login_notice", g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE])
	PS_INT(8, "house_refund", g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND])
	PS_INT(9, "cuffed", g_PlayerInfo[playerid][E_PLAYER_CUFFED])
	PS_INT(10, "email_verified", g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED])
	PS_INT(11, "ip_check", g_PlayerInfo[playerid][E_PLAYER_IP_CHECK])
	PS_INT(12, "phone_book", g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK])
	PS_INT(13, "in_hospital", g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL])
	PS_INT(14, "directory", g_PlayerInfo[playerid][E_PLAYER_DIRECTORY])
	PS_INT(15, "car", g_PlayerInfo[playerid][E_PLAYER_CAR][0])
	PS_INT(16, "donate_total", g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL])
	PS_INT(17, "last_donate", g_PlayerInfo[playerid][E_PLAYER_LAST_DONATE])
	PS_INT(18, "donate_balance", g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE])
	PS_INT(19, "vip", g_PlayerInfo[playerid][E_PLAYER_VIP])
	PS_INT(20, "registered", g_PlayerInfo[playerid][E_PLAYER_REGISTERED])
	PS_INT(21, "sex", g_PlayerInfo[playerid][E_PLAYER_SEX])
	PS_INT(22, "arrests", g_PlayerInfo[playerid][E_PLAYER_ARRESTS])
	PS_INT(23, "muted", g_PlayerInfo[playerid][E_PLAYER_MUTED])
	PS_INT(24, "crimes", g_PlayerInfo[playerid][E_PLAYER_CRIMES])
	PS_INT(25, "exp", g_PlayerInfo[playerid][E_PLAYER_EXP])
	PS_INT(26, "cash", g_PlayerInfo[playerid][E_PLAYER_CASH])
	PS_INT(27, "kills", g_PlayerInfo[playerid][E_PLAYER_KILLS])
	PS_INT(28, "deaths", g_PlayerInfo[playerid][E_PLAYER_DEATHS])
	PS_INT(29, "job_salary", g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY])
	PS_INT(30, "jailed", g_PlayerInfo[playerid][E_PLAYER_JAILED])
	PS_TICK(31, "jail_time", g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME])
	PS_INT(32, "materials", g_PlayerInfo[playerid][E_PLAYER_MATERIALS])
	PS_INT(33, "drugs", g_PlayerInfo[playerid][E_PLAYER_DRUGS])
	PS_INT(34, "leader", g_PlayerInfo[playerid][E_PLAYER_LEADER])
	PS_INT(35, "faction", g_PlayerInfo[playerid][E_PLAYER_FACTION])
	PS_INT(36, "faction_rank", g_PlayerInfo[playerid][E_PLAYER_RANK])
	PS_INT(37, "job", g_PlayerInfo[playerid][E_PLAYER_JOB])
	PS_INT(38, "drive_license", g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE])
	PS_INT(39, "business_license", g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE])
	PS_INT(40, "fly_license", g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE])
	PS_INT(41, "boat_license", g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE])
	PS_INT(42, "gun_license", g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE])
	PS_INT(43, "skill_deagle", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1])
	PS_INT(44, "skill_smg", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2])
	PS_INT(45, "skill_ak47", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3])
	PS_INT(46, "skill_m4", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4])
	PS_INT(47, "skill_silenced", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0])
	PS_INT(48, "skill_shotgun", g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5])
	PS_INT(49, "skin", g_PlayerInfo[playerid][E_PLAYER_SKIN][0])
	PS_INT(50, "second_skin", g_PlayerInfo[playerid][E_PLAYER_SKIN][1])
	PS_INT(51, "uniform_skin", g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN])
	PS_INT(52, "phone_number", g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER])
	PS_INT(53, "tutorial", g_PlayerInfo[playerid][E_PLAYER_TUTORIAL])
	PS_INT(54, "warns", g_PlayerInfo[playerid][E_PLAYER_WARNS])
	PS_INT(55, "warn_expires", g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRES])
	PS_INT(56, "warn_expire_time", g_PlayerInfo[playerid][E_PLAYER_WARN_EXPIRE_TIME])
	PS_INT(57, "married", g_PlayerInfo[playerid][E_PLAYER_MARRIED])
	PS_TICK(58, "mute_time", g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME])
	PS_INT(59, "phone_balance", g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE])
	PS_INT(60, "bank", g_PlayerInfo[playerid][E_PLAYER_BANK])
	PS_INT(61, "skill_box", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0])
	PS_INT(62, "skill_kongfu", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1])
	PS_INT(63, "skill_kickbox", g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2])
	PS_INT(64, "lawfulness", g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS])
	PS_INT(65, "drug_addiction", g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION])
	PS_INT(66, "car_condition", g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION])
	PS_INT(67, "tuning_wheels", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0])
	PS_INT(68, "tuning_hood", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1])
	PS_INT(69, "tuning_spoiler", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2])
	PS_INT(70, "tuning_front_bumper", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3])
	PS_INT(71, "tuning_rear_bumper", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4])
	PS_INT(72, "tuning_roof", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5])
	PS_INT(73, "tuning_side_skirt", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8])
	PS_INT(74, "tuning_nitro", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6])
	PS_INT(75, "tuning_hydraulics", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7])
	PS_INT(76, "tuning_lamps", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9])
	PS_INT(77, "tuning_exhaust", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10])
	PS_INT(78, "tuning_vent_right", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11])
	PS_INT(79, "tuning_vent_left", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12])
	PS_INT(80, "car_color1", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13])
	PS_INT(81, "car_color2", g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14])
	PS_INT(82, "workshop", g_PlayerInfo[playerid][E_PLAYER_WORKSHOP])
	PS_INT(83, "jail_place", g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE])
	PS_INT(84, "wanted_level", g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL])
	PS_INT(85, "lockpicks", g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS]) // audit bug: was saved to `Keys` but loaded from `pKeys`
	PS_TICK(86, "game_time", g_PlayerInfo[playerid][E_PLAYER_GAME_TIME])
	PS_INT(87, "rob_cooldown", g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN])
	PS_INT(88, "hijack_cooldown", g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN])
	PS_INT(89, "trucker_exp", g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP])
	PS_INT(90, "trucker_level", g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL])
	PS_INT(91, "wanted_deaths", g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS])
	PS_INT(92, "vote_cooldown", g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN])
	PS_INT(93, "fight_style", g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE])
	PS_INT(94, "active_skin", g_PlayerInfo[playerid][E_PLAYER_SKIN][2])
	PS_INT(95, "taxi_level", g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL])
	PS_INT(96, "taxi_exp", g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP])
	PS_INT(97, "hunger", g_PlayerInfo[playerid][E_PLAYER_HUNGER])
	PS_INT(98, "car_panels", g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0])
	PS_INT(99, "car_doors", g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1])
	PS_INT(100, "car_lights", g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2])
	PS_INT(101, "car_tires", g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3])
	PS_INT(102, "hotel_room", g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM])
	PS_TICK(103, "faction_time", g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME])
	PS_INT(104, "cars_stolen", g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN])
	PS_INT(105, "spawn_at_house", g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE])
	PS_INT(106, "reprimands", g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS])
	if(force)
	{
		new Float:health, dateText[40], year, month, day, hour, minute, second, extraFields[96];
		GetPlayerHealth(playerid, health);
		getdate(year, month, day);
		gettime(hour, minute, second);
		format(dateText, sizeof(dateText), "%i/%i/%i в %i:%i:%i", day, month, year, hour, minute, second);
		format(extraFields, sizeof(extraFields), "%s`health`=%f,`last_online`='%s'", set[0] ? "," : "", health, dateText);
		strcat(set, extraFields, sizeof(set));
	}
	g_SavedValuesReady[playerid] = true;
	PlayerSync_Flush(playerid, set);
	return 1;
}

stock PlayerSync_SaveAll()
{
	foreach (new i : Player) PlayerSync_Save(i);
}

public SavePlayer(playerid)
{
	return PlayerSync_Save(playerid, true);
}

// audit mysql: Rezerv_Home_Sbizz_Bizz_Avto removed, backups are made on the database side
stock SaveAll()
{
	foreach (new i : Player)  { SavePlayer(i); }
	SaveMaterials();
	SaveSettings();
	SaveGangZones();
	SaveProperties();
	SaveFactionBanks();
	return true;
}

// Вызывать после любого изменения E_PLAYER_ADMIN_LEVEL
stock UpdateAdminMember(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] > 0) Iter_Add(Admin, playerid);
	else Iter_Remove(Admin, playerid);
	return true;
}

// Вызывать после любого изменения E_PLAYER_FACTION или E_PLAYER_LEADER
stock UpdateFactionMember(playerid)
{
	new faction = g_PlayerInfo[playerid][E_PLAYER_FACTION], leader = g_PlayerInfo[playerid][E_PLAYER_LEADER];
	for(new i = 1; i < MAX_FACTIONS; i++)
	{
		if(i == faction || i == leader) Iter_Add(FactionMember[i], playerid);
		else Iter_Remove(FactionMember[i], playerid);
	}
	return true;
}

stock ResetPlayerData(playerid)
{
	CancelSelectTextDraw(playerid);
	g_SlotMachineOpen[playerid] = false;
	g_DiceOpen[playerid] = false;
	g_SlotBetDone[playerid] = false;
	g_DiceBetDone[playerid] = false;
	g_SlotMachineBet[playerid] = 0;
	g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE] = true;
	g_BuyingClothes[playerid] = false;
	for(new i=0;i<47;i++) g_AllowedWeapons[playerid][i] = 0;
	strcopy(g_PlayerCrime[playerid][E_CRIME_REASON], "********", 100);
	strcopy(g_PlayerCrime[playerid][E_CRIME_VICTIM], "********", 32);
	format(g_RequestedNickname[playerid],MAX_PLAYER_NAME,"");
	format(g_PlayerTemp[playerid][E_TEMP_REGISTER_DATE],30,"");
	format(g_PlayerTemp[playerid][E_TEMP_LAST_IP],30,"");
	format(g_PlayerTemp[playerid][E_TEMP_REGISTER_IP],30,"");
	format(g_PlayerTemp[playerid][E_TEMP_EMAIL],30,"");
	format(g_PlayerTemp[playerid][E_TEMP_LAST_ONLINE],30,"");
	g_TeleportGraceTime[playerid] = 100;
	g_WeaponCheckDelay[playerid] = 100;
	g_RcVehicle[playerid] = INVALID_VEHICLE_ID;
	g_AdminLoginAttempts[playerid] = 0;
	g_FuelTick[playerid] = 0;
	g_SpectateReturnPos[playerid][0] =0;
	g_SpectateReturnPos[playerid][1] =0;
	g_SpectateReturnPos[playerid][2] =0;
	g_SelectedVehicleColors[playerid][0] = 0;
	g_SelectedVehicleColors[playerid][1] = 0;
	g_HospitalHealTime[playerid] = 0;
	g_PissTime[playerid] = 0;
	g_EmailCode[playerid] = 0;
	g_TaxiClientCount[playerid] = 0;
	g_TaxiDriver[playerid] = NO_TARGET;
	g_RatedTaxiDriver[playerid] = NO_TARGET;
	g_CallTime[playerid] = 0;
	g_NewsCallTime[playerid] = 0;
	g_FuelStationContract[playerid]= NO_TARGET;
	g_MedicineCount[playerid]= 0;
	g_PlayerTemp[playerid][E_TEMP_TAX] = 0;
	g_EventPlaceNumber[playerid] = 0;
	g_AfkData[playerid][E_AFK_SECONDS] = 0;
	Iter_Remove(PaintballPlayer, playerid);
	g_AfkData[playerid][E_AFK_ACTIVE] = false;
	g_WantedTime[playerid] = 0;
	g_MinerOreAmount[playerid] = 0;
	g_OreDeliveredTotal[playerid] = 0;
	g_ClearAnimTime[playerid] = 0;
	g_PlayerTemp[playerid][E_TEMP_PASS_FACTION] = 0;
	g_TruckerTrailer[playerid] = NO_TARGET;
	g_TruckerCargoType[playerid] = 0;
	g_TruckerCargoCost[playerid] = 0;
	g_TruckerCargoIncome[playerid] = 0;
	g_TruckerCargoWeight[playerid] = 0;
	g_PlayerTemp[playerid][E_TEMP_SESSION_TIME] = 0;
	g_FactionMenuTarget[playerid] = NO_TARGET;
	g_PatrolOffer[playerid] = NO_TARGET;
	g_AdvertCost[playerid] = 0;
	g_OfflineDismissName[playerid] = 0;
	g_VehicleHitCount[playerid] = 0; g_TruckHitCount[playerid] = 0;
	g_ShopSkinIndex[playerid] = 0; g_ForemanOffer[playerid] = NO_TARGET;
	g_StarterSkinIndex[playerid] = 0; g_SpectateTarget[playerid] = NO_TARGET;
	g_ZoneOffer[playerid] = NO_TARGET; g_ZoneOfferPrice[playerid] = 0;
	g_HotdogOffer[playerid] = NO_TARGET; g_HotdogOfferPrice[playerid] = 999;
	g_DrugsOffer[playerid] = NO_TARGET;	g_DrugsOfferPrice[playerid]= 999;
	g_DrugsOfferAmount[playerid]= 999; g_ZoneOffer[playerid]= NO_TARGET; g_ZoneOfferPrice[playerid]= 999; g_FreeOffer[playerid]= NO_TARGET; 	g_AfkData[playerid][E_AFK_SPAWNED] = false;
	g_TicketOffer[playerid] = NO_TARGET; g_TicketAmount[playerid] = 0;
	g_ProposeOffer[playerid] = NO_TARGET; g_MarryWitness[playerid] = NO_TARGET; g_MarryWitnessOffer[playerid] = NO_TARGET; g_InviteOffer[playerid] = NO_TARGET;
	g_FightHitCount[playerid] = 0;
	g_InNewsCall[playerid] = false;
	g_SkinSelectFaction[playerid] = 0; g_InviteSkin[playerid] = 0; g_SkinSelectIndex[playerid] = 0;
	g_OnAirState[playerid] = 255;
	g_RaceStage[playerid] = 0; g_RaceCheckpointCount[playerid] = 0;
	g_MinerCheckpointState[playerid] = 0; g_LoaderBagCount[playerid] = 0; g_JobForeman[playerid] = NO_TARGET;
	g_InterviewState[playerid] = NO_TARGET;  g_InterviewOffer[playerid][0] = NO_TARGET;
	g_RepairOffer[playerid] = NO_TARGET; g_RepairOfferPrice[playerid] = 0; g_HouseOffer[playerid] = NO_TARGET; g_HouseOfferPrice[playerid] = 0;g_CarOffer[playerid] = NO_TARGET; g_CarOfferPrice[playerid] = 0;g_RepairVehicle[playerid] = 0;
	g_RefillOffer[playerid] = NO_TARGET; g_RefillOfferPrice[playerid] = 0; g_CuffedTime[playerid] = 0;
	g_DrugsOfferAmount[playerid] = 0; g_TiedState[playerid] = 0; g_PhonePartner[playerid] = NO_CALL;
	g_AdminHearsAll[playerid] = 0; g_FactionChatDisabled[playerid] = false; g_IsLoggedIn[playerid] = false;  g_StonedLevel[playerid] = 0;
	g_MarryWitness[playerid] = NO_TARGET; g_MarryWitnessOffer[playerid] = NO_TARGET;  SetPlayerArmourAC(playerid,0); SetPlayerHealthAC(playerid, 100.0);
	g_LoginAttempts[playerid] = 0;
	g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] = 0;
	g_PlayerInfo[playerid][E_PLAYER_LEVEL] = 0;
	g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME] = 0;
	g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] = 0;
	UpdateAdminMember(playerid);
	g_PlayerInfo[playerid][E_PLAYER_REPRIMANDS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] = false;
	g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FIGHT_STYLE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HUNGER] = 0;
	g_PlayerInfo[playerid][E_PLAYER_SKIN][2] = 0;
	g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
	g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND] = 0;
	g_PlayerInfo[playerid][E_PLAYER_RANK] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FACTION] = F_NONE;
	g_PlayerInfo[playerid][E_PLAYER_DONATE_BALANCE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM] = 0;
	g_PlayerInfo[playerid][E_PLAYER_EMAIL_VERIFIED] = false;
	g_PlayerInfo[playerid][E_PLAYER_IP_CHECK] = false;
	g_PlayerInfo[playerid][E_PLAYER_DIRECTORY] = false;
	g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK] = false;
	g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
	g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] = false;
	g_PlayerInfo[playerid][E_PLAYER_BUSINESS_LICENSE] = false;
	g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE] = false;
	g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE] = false;
	g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE] = false;
	g_PlayerInfo[playerid][E_PLAYER_MATERIALS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_WARNS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HOUSE] = NO_HOUSE;
	g_PlayerInfo[playerid][E_PLAYER_BUSINESS] = NO_BUSINESS;
	g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] = 255;
	g_PlayerInfo[playerid][E_PLAYER_KILLS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_VIP] = 0;
	g_PlayerInfo[playerid][E_PLAYER_REGISTERED] = false;
	g_PlayerInfo[playerid][E_PLAYER_SEX] = 0;
	g_PreviousSkin[playerid] = GetPlayerSkin(playerid);
	g_InviteSkin[playerid] = g_PreviousSkin[playerid];
	g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = 230;
	g_PlayerInfo[playerid][E_PLAYER_SKIN][1] = 230;
	g_PlayerInfo[playerid][E_PLAYER_ARRESTS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_EXP] = 1;
	g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][1] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][5] = 0;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][0] = 0;
	g_PlayerInfo[playerid][E_PLAYER_DEATHS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CARS_STOLEN] = 0;
	g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
	g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY] = 0;
	g_PlayerInfo[playerid][E_PLAYER_JAILED] = 0;
	g_PlayerInfo[playerid][E_PLAYER_REGISTER_NUMBER] = 0;
	g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] = 0;
	g_PlayerInfo[playerid][E_PLAYER_LEADER] = 0;
	UpdateFactionMember(playerid);
	g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = 230;
	g_PlayerInfo[playerid][E_PLAYER_BANK] = 0;
	g_PlayerInfo[playerid][E_PLAYER_LAST_DONATE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_DONATE_TOTAL] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][0] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][1] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FIGHT_SKILL][2] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR][0] = 0;
	g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] = 0;
	g_PlayerInfo[playerid][E_PLAYER_PHONE_BALANCE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL] = 0;
	g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] = false;
	g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP] = 0;
	g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HUNGER] = 0;
	g_PlayerInfo[playerid][E_PLAYER_HIJACK_COOLDOWN] =0;
	g_PlayerInfo[playerid][E_PLAYER_LOGIN_NOTICE] =0;
	g_PlayerInfo[playerid][E_PLAYER_CUFFED] =false;
	g_PlayerInfo[playerid][E_PLAYER_HEALTH] = 0;
	return true;
}
