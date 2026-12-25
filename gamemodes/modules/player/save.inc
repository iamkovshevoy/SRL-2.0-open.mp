#if defined _srl_player_save_included
	#endinput
#endif
#define _srl_player_save_included

#include <YSI_Coding\y_hooks>

forward SavePlayer(playerid);



hook OnSecond(hour, minute, second)
{
	static save_tick;

	PlayerSync_SaveAll();


	if(++save_tick >= 600)
	{
		save_tick = 0;


		SaveAll();
	}


	return 1;
}


public SavePlayer(playerid)
{
	return PlayerSync_Save(playerid, true);
}



stock PlayerSync_Flush(playerid, set[])
{
	if(set[0] == '\0')
		return 0;


	new query[420];

	mysql_format(
		sql_handle,
		query,
		sizeof query,
		"UPDATE `accounts` SET %s WHERE `name` = '%e'",
		set,
		player_info[playerid][pd_name]
	);
	mysql_tquery(sql_handle, query);


	set[0] = '\0';


	return 1;
}


stock PlayerSync_Add(playerid, set[], const column[], value)
{
	new field_text[48];

	format(field_text, sizeof field_text, "%s`%s`=%i", set[0] ? "," : "", column, value);
	strcat(set, field_text, 320);

	if(strlen(set) > 260)
		PlayerSync_Flush(playerid, set);

	return 1;
}


stock PlayerSync_Init(playerid)
{
	saved_values[playerid][0] = _:player_info[playerid][pd_level];
	saved_values[playerid][1] = _:player_info[playerid][pd_house];
	saved_values[playerid][2] = _:player_info[playerid][pd_business];
	saved_values[playerid][3] = _:player_info[playerid][pd_admin_level];
	saved_values[playerid][4] = _:player_info[playerid][pd_rank_points];
	saved_values[playerid][5] = _:player_info[playerid][pd_mobile_number];
	saved_values[playerid][6] = _:player_info[playerid][pd_car_fuel];
	saved_values[playerid][7] = _:player_info[playerid][pd_login_notice];
	saved_values[playerid][8] = _:player_info[playerid][pd_house_refund];
	saved_values[playerid][9] = _:player_info[playerid][pd_cuffed];
	saved_values[playerid][10] = _:player_info[playerid][pd_email_verified];
	saved_values[playerid][11] = _:player_info[playerid][pd_ip_check];
	saved_values[playerid][12] = _:player_info[playerid][pd_phone_book];
	saved_values[playerid][13] = _:player_info[playerid][pd_in_hospital];
	saved_values[playerid][14] = _:player_info[playerid][pd_directory];
	saved_values[playerid][15] = _:player_info[playerid][pd_car][0];
	saved_values[playerid][16] = _:player_info[playerid][pd_donate_total];
	saved_values[playerid][17] = _:player_info[playerid][pd_last_donate];
	saved_values[playerid][18] = _:player_info[playerid][pd_donate_balance];
	saved_values[playerid][19] = _:player_info[playerid][pd_vip];
	saved_values[playerid][20] = _:player_info[playerid][pd_registered];
	saved_values[playerid][21] = _:player_info[playerid][pd_sex];
	saved_values[playerid][22] = _:player_info[playerid][pd_arrests];
	saved_values[playerid][23] = _:player_info[playerid][pd_muted];
	saved_values[playerid][24] = _:player_info[playerid][pd_crimes];
	saved_values[playerid][25] = _:player_info[playerid][pd_exp];
	saved_values[playerid][26] = _:player_info[playerid][pd_cash];
	saved_values[playerid][27] = _:player_info[playerid][pd_kills];
	saved_values[playerid][28] = _:player_info[playerid][pd_deaths];
	saved_values[playerid][29] = _:player_info[playerid][pd_job_salary];
	saved_values[playerid][30] = _:player_info[playerid][pd_jailed];
	saved_values[playerid][31] = _:player_info[playerid][pd_jail_time];
	saved_values[playerid][32] = _:player_info[playerid][pd_materials];
	saved_values[playerid][33] = _:player_info[playerid][pd_drugs];
	saved_values[playerid][34] = _:player_info[playerid][pd_leader];
	saved_values[playerid][35] = _:player_info[playerid][pd_faction];
	saved_values[playerid][36] = _:player_info[playerid][pd_rank];
	saved_values[playerid][37] = _:player_info[playerid][pd_job];
	saved_values[playerid][38] = _:player_info[playerid][pd_drive_license];
	saved_values[playerid][39] = _:player_info[playerid][pd_business_license];
	saved_values[playerid][40] = _:player_info[playerid][pd_fly_license];
	saved_values[playerid][41] = _:player_info[playerid][pd_boat_license];
	saved_values[playerid][42] = _:player_info[playerid][pd_gun_license];
	saved_values[playerid][43] = _:player_info[playerid][pd_gun_skill][1];
	saved_values[playerid][44] = _:player_info[playerid][pd_gun_skill][2];
	saved_values[playerid][45] = _:player_info[playerid][pd_gun_skill][3];
	saved_values[playerid][46] = _:player_info[playerid][pd_gun_skill][4];
	saved_values[playerid][47] = _:player_info[playerid][pd_gun_skill][0];
	saved_values[playerid][48] = _:player_info[playerid][pd_gun_skill][5];
	saved_values[playerid][49] = _:player_info[playerid][pd_skin][0];
	saved_values[playerid][50] = _:player_info[playerid][pd_skin][1];
	saved_values[playerid][51] = _:player_info[playerid][pd_uniform_skin];
	saved_values[playerid][52] = _:player_info[playerid][pd_phone_number];
	saved_values[playerid][53] = _:player_info[playerid][pd_tutorial];
	saved_values[playerid][54] = _:player_info[playerid][pd_warns];
	saved_values[playerid][55] = _:player_info[playerid][pd_warn_expires];
	saved_values[playerid][56] = _:player_info[playerid][pd_warn_expire_time];
	saved_values[playerid][57] = _:player_info[playerid][pd_married];
	saved_values[playerid][58] = _:player_info[playerid][pd_mute_time];
	saved_values[playerid][59] = _:player_info[playerid][pd_phone_balance];
	saved_values[playerid][60] = _:player_info[playerid][pd_bank];
	saved_values[playerid][61] = _:player_info[playerid][pd_fight_skill][0];
	saved_values[playerid][62] = _:player_info[playerid][pd_fight_skill][1];
	saved_values[playerid][63] = _:player_info[playerid][pd_fight_skill][2];
	saved_values[playerid][64] = _:player_info[playerid][pd_lawfulness];
	saved_values[playerid][65] = _:player_info[playerid][pd_drug_addiction];
	saved_values[playerid][66] = _:player_info[playerid][pd_car_condition];
	saved_values[playerid][67] = _:player_info[playerid][pd_car_tuning][0];
	saved_values[playerid][68] = _:player_info[playerid][pd_car_tuning][1];
	saved_values[playerid][69] = _:player_info[playerid][pd_car_tuning][2];
	saved_values[playerid][70] = _:player_info[playerid][pd_car_tuning][3];
	saved_values[playerid][71] = _:player_info[playerid][pd_car_tuning][4];
	saved_values[playerid][72] = _:player_info[playerid][pd_car_tuning][5];
	saved_values[playerid][73] = _:player_info[playerid][pd_car_tuning][8];
	saved_values[playerid][74] = _:player_info[playerid][pd_car_tuning][6];
	saved_values[playerid][75] = _:player_info[playerid][pd_car_tuning][7];
	saved_values[playerid][76] = _:player_info[playerid][pd_car_tuning][9];
	saved_values[playerid][77] = _:player_info[playerid][pd_car_tuning][10];
	saved_values[playerid][78] = _:player_info[playerid][pd_car_tuning][11];
	saved_values[playerid][79] = _:player_info[playerid][pd_car_tuning][12];
	saved_values[playerid][80] = _:player_info[playerid][pd_car_tuning][13];
	saved_values[playerid][81] = _:player_info[playerid][pd_car_tuning][14];
	saved_values[playerid][82] = _:player_info[playerid][pd_workshop];
	saved_values[playerid][83] = _:player_info[playerid][pd_jail_place];
	saved_values[playerid][84] = _:player_info[playerid][pd_wanted_level];
	saved_values[playerid][85] = _:player_info[playerid][pd_lockpicks];
	saved_values[playerid][86] = _:player_info[playerid][pd_game_time];
	saved_values[playerid][87] = _:player_info[playerid][pd_rob_cooldown];
	saved_values[playerid][88] = _:player_info[playerid][pd_hijack_cooldown];
	saved_values[playerid][89] = _:player_info[playerid][pd_trucker_exp];
	saved_values[playerid][90] = _:player_info[playerid][pd_trucker_level];
	saved_values[playerid][91] = _:player_info[playerid][pd_wanted_deaths];
	saved_values[playerid][92] = _:player_info[playerid][pd_vote_cooldown];
	saved_values[playerid][93] = _:player_info[playerid][pd_fight_style];
	saved_values[playerid][94] = _:player_info[playerid][pd_skin][2];
	saved_values[playerid][95] = _:player_info[playerid][pd_taxi_level];
	saved_values[playerid][96] = _:player_info[playerid][pd_taxi_exp];
	saved_values[playerid][97] = _:player_info[playerid][pd_hunger];
	saved_values[playerid][98] = _:player_info[playerid][pd_car_damage][0];
	saved_values[playerid][99] = _:player_info[playerid][pd_car_damage][1];
	saved_values[playerid][100] = _:player_info[playerid][pd_car_damage][2];
	saved_values[playerid][101] = _:player_info[playerid][pd_car_damage][3];
	saved_values[playerid][102] = _:player_info[playerid][pd_hotel_room];
	saved_values[playerid][103] = _:player_info[playerid][pd_faction_time];
	saved_values[playerid][104] = _:player_info[playerid][pd_cars_stolen];
	saved_values[playerid][105] = _:player_info[playerid][pd_spawn_at_house];
	saved_values[playerid][106] = _:player_info[playerid][pd_reprimands];
	saved_values_ready[playerid] = true;

	return 1;
}


stock PlayerSync_Save(playerid, bool:force = false)
{
	if(!IsPlayerConnected(playerid) || !is_logged_in[playerid] || !player_info[playerid][pd_tutorial])
		return 0;


	new set[320];

	SyncInt(0, "level", player_info[playerid][pd_level])
	SyncInt(1, "house", player_info[playerid][pd_house])
	SyncInt(2, "business", player_info[playerid][pd_business])
	SyncInt(3, "admin_level", player_info[playerid][pd_admin_level])
	SyncInt(4, "rank_points", player_info[playerid][pd_rank_points])
	SyncInt(5, "mobile_number", player_info[playerid][pd_mobile_number])
	SyncInt(6, "car_fuel", player_info[playerid][pd_car_fuel])
	SyncInt(7, "login_notice", player_info[playerid][pd_login_notice])
	SyncInt(8, "house_refund", player_info[playerid][pd_house_refund])
	SyncInt(9, "cuffed", player_info[playerid][pd_cuffed])
	SyncInt(10, "email_verified", player_info[playerid][pd_email_verified])
	SyncInt(11, "ip_check", player_info[playerid][pd_ip_check])
	SyncInt(12, "phone_book", player_info[playerid][pd_phone_book])
	SyncInt(13, "in_hospital", player_info[playerid][pd_in_hospital])
	SyncInt(14, "directory", player_info[playerid][pd_directory])
	SyncInt(15, "car", player_info[playerid][pd_car][0])
	SyncInt(16, "donate_total", player_info[playerid][pd_donate_total])
	SyncInt(17, "last_donate", player_info[playerid][pd_last_donate])
	SyncInt(18, "donate_balance", player_info[playerid][pd_donate_balance])
	SyncInt(19, "vip", player_info[playerid][pd_vip])
	SyncInt(20, "registered", player_info[playerid][pd_registered])
	SyncInt(21, "sex", player_info[playerid][pd_sex])
	SyncInt(22, "arrests", player_info[playerid][pd_arrests])
	SyncInt(23, "muted", player_info[playerid][pd_muted])
	SyncInt(24, "crimes", player_info[playerid][pd_crimes])
	SyncInt(25, "exp", player_info[playerid][pd_exp])
	SyncInt(26, "cash", player_info[playerid][pd_cash])
	SyncInt(27, "kills", player_info[playerid][pd_kills])
	SyncInt(28, "deaths", player_info[playerid][pd_deaths])
	SyncInt(29, "job_salary", player_info[playerid][pd_job_salary])
	SyncInt(30, "jailed", player_info[playerid][pd_jailed])
	SyncTick(31, "jail_time", player_info[playerid][pd_jail_time])
	SyncInt(32, "materials", player_info[playerid][pd_materials])
	SyncInt(33, "drugs", player_info[playerid][pd_drugs])
	SyncInt(34, "leader", player_info[playerid][pd_leader])
	SyncInt(35, "faction", player_info[playerid][pd_faction])
	SyncInt(36, "faction_rank", player_info[playerid][pd_rank])
	SyncInt(37, "job", player_info[playerid][pd_job])
	SyncInt(38, "drive_license", player_info[playerid][pd_drive_license])
	SyncInt(39, "business_license", player_info[playerid][pd_business_license])
	SyncInt(40, "fly_license", player_info[playerid][pd_fly_license])
	SyncInt(41, "boat_license", player_info[playerid][pd_boat_license])
	SyncInt(42, "gun_license", player_info[playerid][pd_gun_license])
	SyncInt(43, "skill_deagle", player_info[playerid][pd_gun_skill][1])
	SyncInt(44, "skill_smg", player_info[playerid][pd_gun_skill][2])
	SyncInt(45, "skill_ak47", player_info[playerid][pd_gun_skill][3])
	SyncInt(46, "skill_m4", player_info[playerid][pd_gun_skill][4])
	SyncInt(47, "skill_silenced", player_info[playerid][pd_gun_skill][0])
	SyncInt(48, "skill_shotgun", player_info[playerid][pd_gun_skill][5])
	SyncInt(49, "skin", player_info[playerid][pd_skin][0])
	SyncInt(50, "second_skin", player_info[playerid][pd_skin][1])
	SyncInt(51, "uniform_skin", player_info[playerid][pd_uniform_skin])
	SyncInt(52, "phone_number", player_info[playerid][pd_phone_number])
	SyncInt(53, "tutorial", player_info[playerid][pd_tutorial])
	SyncInt(54, "warns", player_info[playerid][pd_warns])
	SyncInt(55, "warn_expires", player_info[playerid][pd_warn_expires])
	SyncInt(56, "warn_expire_time", player_info[playerid][pd_warn_expire_time])
	SyncInt(57, "married", player_info[playerid][pd_married])
	SyncTick(58, "mute_time", player_info[playerid][pd_mute_time])
	SyncInt(59, "phone_balance", player_info[playerid][pd_phone_balance])
	SyncInt(60, "bank", player_info[playerid][pd_bank])
	SyncInt(61, "skill_box", player_info[playerid][pd_fight_skill][0])
	SyncInt(62, "skill_kongfu", player_info[playerid][pd_fight_skill][1])
	SyncInt(63, "skill_kickbox", player_info[playerid][pd_fight_skill][2])
	SyncInt(64, "lawfulness", player_info[playerid][pd_lawfulness])
	SyncInt(65, "drug_addiction", player_info[playerid][pd_drug_addiction])
	SyncInt(66, "car_condition", player_info[playerid][pd_car_condition])
	SyncInt(67, "tuning_wheels", player_info[playerid][pd_car_tuning][0])
	SyncInt(68, "tuning_hood", player_info[playerid][pd_car_tuning][1])
	SyncInt(69, "tuning_spoiler", player_info[playerid][pd_car_tuning][2])
	SyncInt(70, "tuning_front_bumper", player_info[playerid][pd_car_tuning][3])
	SyncInt(71, "tuning_rear_bumper", player_info[playerid][pd_car_tuning][4])
	SyncInt(72, "tuning_roof", player_info[playerid][pd_car_tuning][5])
	SyncInt(73, "tuning_side_skirt", player_info[playerid][pd_car_tuning][8])
	SyncInt(74, "tuning_nitro", player_info[playerid][pd_car_tuning][6])
	SyncInt(75, "tuning_hydraulics", player_info[playerid][pd_car_tuning][7])
	SyncInt(76, "tuning_lamps", player_info[playerid][pd_car_tuning][9])
	SyncInt(77, "tuning_exhaust", player_info[playerid][pd_car_tuning][10])
	SyncInt(78, "tuning_vent_right", player_info[playerid][pd_car_tuning][11])
	SyncInt(79, "tuning_vent_left", player_info[playerid][pd_car_tuning][12])
	SyncInt(80, "car_color1", player_info[playerid][pd_car_tuning][13])
	SyncInt(81, "car_color2", player_info[playerid][pd_car_tuning][14])
	SyncInt(82, "workshop", player_info[playerid][pd_workshop])
	SyncInt(83, "jail_place", player_info[playerid][pd_jail_place])
	SyncInt(84, "wanted_level", player_info[playerid][pd_wanted_level])
	SyncInt(85, "lockpicks", player_info[playerid][pd_lockpicks])
	SyncTick(86, "game_time", player_info[playerid][pd_game_time])
	SyncInt(87, "rob_cooldown", player_info[playerid][pd_rob_cooldown])
	SyncInt(88, "hijack_cooldown", player_info[playerid][pd_hijack_cooldown])
	SyncInt(89, "trucker_exp", player_info[playerid][pd_trucker_exp])
	SyncInt(90, "trucker_level", player_info[playerid][pd_trucker_level])
	SyncInt(91, "wanted_deaths", player_info[playerid][pd_wanted_deaths])
	SyncInt(92, "vote_cooldown", player_info[playerid][pd_vote_cooldown])
	SyncInt(93, "fight_style", player_info[playerid][pd_fight_style])
	SyncInt(94, "active_skin", player_info[playerid][pd_skin][2])
	SyncInt(95, "taxi_level", player_info[playerid][pd_taxi_level])
	SyncInt(96, "taxi_exp", player_info[playerid][pd_taxi_exp])
	SyncInt(97, "hunger", player_info[playerid][pd_hunger])
	SyncInt(98, "car_panels", player_info[playerid][pd_car_damage][0])
	SyncInt(99, "car_doors", player_info[playerid][pd_car_damage][1])
	SyncInt(100, "car_lights", player_info[playerid][pd_car_damage][2])
	SyncInt(101, "car_tires", player_info[playerid][pd_car_damage][3])
	SyncInt(102, "hotel_room", player_info[playerid][pd_hotel_room])
	SyncTick(103, "faction_time", player_info[playerid][pd_faction_time])
	SyncInt(104, "cars_stolen", player_info[playerid][pd_cars_stolen])
	SyncInt(105, "spawn_at_house", player_info[playerid][pd_spawn_at_house])
	SyncInt(106, "reprimands", player_info[playerid][pd_reprimands])


	if(force)
	{
		new
			Float:health,
			date_text[40],
			year,
			month,
			day,
			hour,
			minute,
			second,
			extra_fields[96];

		GetPlayerHealth(playerid, health);
		getdate(year, month, day);
		gettime(hour, minute, second);
		format(date_text, sizeof date_text, "%i/%i/%i â %i:%i:%i", day, month, year, hour, minute, second);
		format(
			extra_fields,
			sizeof extra_fields,
			"%s`health`=%f,`last_online`='%s'",
			set[0] ? "," : "",
			health,
			date_text
		);
		strcat(set, extra_fields, sizeof set);
	}


	saved_values_ready[playerid] = true;


	PlayerSync_Flush(playerid, set);


	return 1;
}


stock PlayerSync_SaveAll()
{
	foreach(new i : Player)
		PlayerSync_Save(i);
}


stock SaveAll()
{
	foreach(new i : Player)
		SavePlayer(i);


	SaveMaterials();
	SaveSettings();
	SaveGangZones();
	SaveProperties();
	SaveFactionBanks();


	return 1;
}


stock UpdateAdminMember(playerid)
{
	if(player_info[playerid][pd_admin_level] > 0)
		Iter_Add(Admin, playerid);
	else
		Iter_Remove(Admin, playerid);

	return 1;
}


stock UpdateFactionMember(playerid)
{
	new
		faction = player_info[playerid][pd_faction],
		leader = player_info[playerid][pd_leader];

	for(new i = 1; i < MAX_FACTIONS; i++)
	{
		if(i == faction || i == leader)
			Iter_Add(FactionMember[i], playerid);
		else
			Iter_Remove(FactionMember[i], playerid);
	}

	return 1;
}


stock ResetPlayerData(playerid)
{
	CancelSelectTextDraw(playerid);


	slot_machine_open[playerid] = false;
	dice_open[playerid] = false;
	slot_bet_done[playerid] = false;
	dice_bet_done[playerid] = false;
	slot_machine_bet[playerid] = 0;
	player_info[playerid][pd_spawn_at_house] = true;
	buying_clothes[playerid] = false;


	for(new i = 0; i < 47; i++)
		allowed_weapons[playerid][i] = 0;


	strcopy(player_crime[playerid][cd_reason], "********", 100);
	strcopy(player_crime[playerid][cd_victim], "********", 32);
	format(requested_nickname[playerid], MAX_PLAYER_NAME, "");
	format(player_temp[playerid][pt_register_date], 30, "");
	format(player_temp[playerid][pt_last_ip], 30, "");
	format(player_temp[playerid][pt_register_ip], 30, "");
	format(player_temp[playerid][pt_email], 30, "");
	format(player_temp[playerid][pt_last_online], 30, "");


	teleport_grace_time[playerid] = 100;
	weapon_check_delay[playerid] = 100;
	rc_vehicle[playerid] = INVALID_VEHICLE_ID;
	admin_login_attempts[playerid] = 0;
	fuel_tick[playerid] = 0;
	spectate_return_pos[playerid][0] = 0;
	spectate_return_pos[playerid][1] = 0;
	spectate_return_pos[playerid][2] = 0;
	selected_vehicle_colors[playerid][0] = 0;
	selected_vehicle_colors[playerid][1] = 0;
	hospital_heal_time[playerid] = 0;
	piss_time[playerid] = 0;
	email_code[playerid] = 0;
	taxi_client_count[playerid] = 0;
	taxi_driver[playerid] = NO_TARGET;
	rated_taxi_driver[playerid] = NO_TARGET;
	call_time[playerid] = 0;
	sfnews_call_time[playerid] = 0;
	fuel_station_contract[playerid] = NO_TARGET;
	medicine_count[playerid] = 0;
	player_temp[playerid][pt_tax] = 0;
	event_place_number[playerid] = 0;
	afk_data[playerid][ad_seconds] = 0;


	Iter_Remove(PaintballPlayer, playerid);


	afk_data[playerid][ad_active] = false;
	wanted_time[playerid] = 0;
	miner_ore_amount[playerid] = 0;
	ore_delivered_total[playerid] = 0;
	clear_anim_time[playerid] = 0;
	player_temp[playerid][pt_pass_faction] = 0;
	trucker_trailer[playerid] = NO_TARGET;
	trucker_cargo_type[playerid] = 0;
	trucker_cargo_cost[playerid] = 0;
	trucker_cargo_income[playerid] = 0;
	trucker_cargo_weight[playerid] = 0;
	player_temp[playerid][pt_session_time] = 0;
	faction_menu_target[playerid] = NO_TARGET;
	patrol_offer[playerid] = NO_TARGET;
	advert_cost[playerid] = 0;
	offline_dismiss_name[playerid] = 0;
	vehicle_hit_count[playerid] = 0;
	truck_hit_count[playerid] = 0;
	shop_skin_index[playerid] = 0;
	foreman_offer[playerid] = NO_TARGET;
	starter_skin_index[playerid] = 0;
	spectate_target[playerid] = NO_TARGET;
	zone_offer[playerid] = NO_TARGET;
	zone_offer_price[playerid] = 0;
	hotdog_offer[playerid] = NO_TARGET;
	hotdog_offer_price[playerid] = 999;
	drugs_offer[playerid] = NO_TARGET;
	drugs_offer_price[playerid] = 999;
	drugs_offer_amount[playerid] = 999;
	zone_offer[playerid] = NO_TARGET;
	zone_offer_price[playerid] = 999;
	free_offer[playerid] = NO_TARGET;
	afk_data[playerid][ad_spawned] = false;
	ticket_offer[playerid] = NO_TARGET;
	ticket_amount[playerid] = 0;
	propose_offer[playerid] = NO_TARGET;
	marry_witness[playerid] = NO_TARGET;
	marry_witness_offer[playerid] = NO_TARGET;
	invite_offer[playerid] = NO_TARGET;
	fight_hit_count[playerid] = 0;
	in_news_call[playerid] = false;
	skin_select_faction[playerid] = 0;
	invite_skin[playerid] = 0;
	skin_select_index[playerid] = 0;
	on_air_state[playerid] = 255;
	race_stage[playerid] = 0;
	race_checkpoint_count[playerid] = 0;
	miner_checkpoint_state[playerid] = 0;
	loader_bag_count[playerid] = 0;
	job_foreman[playerid] = NO_TARGET;
	interview_state[playerid] = NO_TARGET;
	interview_offer[playerid][0] = NO_TARGET;
	repair_offer[playerid] = NO_TARGET;
	repair_offer_price[playerid] = 0;
	house_offer[playerid] = NO_TARGET;
	house_offer_price[playerid] = 0;
	car_offer[playerid] = NO_TARGET;
	car_offer_price[playerid] = 0;
	repair_vehicle[playerid] = 0;
	refill_offer[playerid] = NO_TARGET;
	refill_offer_price[playerid] = 0;
	cuffed_time[playerid] = 0;
	drugs_offer_amount[playerid] = 0;
	tied_state[playerid] = 0;
	phone_partner[playerid] = NO_CALL;
	admin_hears_all[playerid] = 0;
	faction_chat_disabled[playerid] = false;
	is_logged_in[playerid] = false;
	stoned_level[playerid] = 0;
	marry_witness[playerid] = NO_TARGET;
	marry_witness_offer[playerid] = NO_TARGET;


	SetPlayerArmourAC(playerid, 0);
	SetPlayerHealthAC(playerid, 100.0);


	login_attempts[playerid] = 0;
	player_info[playerid][pd_drug_addiction] = 0;
	player_info[playerid][pd_level] = 0;
	player_info[playerid][pd_jail_place] = 0;
	player_info[playerid][pd_faction_time] = 0;
	player_info[playerid][pd_admin_level] = 0;


	UpdateAdminMember(playerid);


	player_info[playerid][pd_reprimands] = 0;
	player_info[playerid][pd_in_hospital] = false;
	player_info[playerid][pd_rank_points] = 0;
	player_info[playerid][pd_fight_style] = 0;
	player_info[playerid][pd_hunger] = 0;
	player_info[playerid][pd_skin][2] = 0;
	player_info[playerid][pd_wanted_level] = 0;
	player_info[playerid][pd_vote_cooldown] = 0;
	player_info[playerid][pd_house_refund] = 0;
	player_info[playerid][pd_rank] = 0;
	player_info[playerid][pd_faction] = F_NONE;
	player_info[playerid][pd_donate_balance] = 0;
	player_info[playerid][pd_hotel_room] = 0;
	player_info[playerid][pd_email_verified] = false;
	player_info[playerid][pd_ip_check] = false;
	player_info[playerid][pd_directory] = false;
	player_info[playerid][pd_phone_book] = false;
	player_info[playerid][pd_job] = JOB_NONE;
	player_info[playerid][pd_drive_license] = false;
	player_info[playerid][pd_business_license] = false;
	player_info[playerid][pd_fly_license] = false;
	player_info[playerid][pd_boat_license] = false;
	player_info[playerid][pd_gun_license] = false;
	player_info[playerid][pd_materials] = 0;
	player_info[playerid][pd_warns] = 0;
	player_info[playerid][pd_house] = NO_HOUSE;
	player_info[playerid][pd_business] = NO_BUSINESS;
	player_info[playerid][pd_workshop] = 255;
	player_info[playerid][pd_kills] = 0;
	player_info[playerid][pd_vip] = 0;
	player_info[playerid][pd_registered] = false;
	player_info[playerid][pd_sex] = 0;
	previous_skin[playerid] = GetPlayerSkin(playerid);
	invite_skin[playerid] = previous_skin[playerid];
	player_info[playerid][pd_skin][0] = 230;
	player_info[playerid][pd_skin][1] = 230;
	player_info[playerid][pd_arrests] = 0;
	player_info[playerid][pd_exp] = 1;
	player_info[playerid][pd_lawfulness] = 0;
	player_info[playerid][pd_gun_skill][1] = 0;
	player_info[playerid][pd_gun_skill][2] = 0;
	player_info[playerid][pd_gun_skill][3] = 0;
	player_info[playerid][pd_gun_skill][4] = 0;
	player_info[playerid][pd_gun_skill][5] = 0;
	player_info[playerid][pd_gun_skill][0] = 0;
	player_info[playerid][pd_deaths] = 0;
	player_info[playerid][pd_wanted_deaths] = 0;
	player_info[playerid][pd_cars_stolen] = 0;
	player_info[playerid][pd_paycheck] = 0;
	player_info[playerid][pd_job_salary] = 0;
	player_info[playerid][pd_jailed] = 0;
	player_info[playerid][pd_register_number] = 0;
	player_info[playerid][pd_jail_time] = 0;
	player_info[playerid][pd_drugs] = 0;
	player_info[playerid][pd_leader] = 0;


	UpdateFactionMember(playerid);


	player_info[playerid][pd_uniform_skin] = 230;
	player_info[playerid][pd_bank] = 0;
	player_info[playerid][pd_last_donate] = 0;
	player_info[playerid][pd_donate_total] = 0;
	player_info[playerid][pd_fight_skill][0] = 0;
	player_info[playerid][pd_fight_skill][1] = 0;
	player_info[playerid][pd_fight_skill][2] = 0;
	player_info[playerid][pd_car][0] = 0;
	player_info[playerid][pd_mute_time] = 0;
	player_info[playerid][pd_phone_balance] = 0;
	player_info[playerid][pd_taxi_level] = 0;
	player_info[playerid][pd_in_hospital] = false;
	player_info[playerid][pd_taxi_exp] = 0;
	player_info[playerid][pd_faction_time] = 0;
	player_info[playerid][pd_hunger] = 0;
	player_info[playerid][pd_hijack_cooldown] = 0;
	player_info[playerid][pd_login_notice] = 0;
	player_info[playerid][pd_cuffed] = false;
	player_info[playerid][pd_health] = 0;


	return 1;
}
