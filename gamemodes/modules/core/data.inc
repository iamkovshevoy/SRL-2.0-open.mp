#if defined _srl_core_data_included
	#endinput
#endif
#define _srl_core_data_included

new vehicle_engine;
new vehicle_lights;
new vehicle_alarm;
new vehicle_doors;
new vehicle_bonnet;
new vehicle_boot;
new vehicle_objective;
new saved_values[MAX_PLAYERS][PS_COUNT];
new bool:saved_values_ready[MAX_PLAYERS];

new player_session_id[MAX_PLAYERS];
new bool:mode_loaded;

new Iterator:Admin<MAX_PLAYERS>;
new Iterator:FactionMember[MAX_FACTIONS]<MAX_PLAYERS>;
new Iterator:RacePlayer<MAX_PLAYERS>;
new Iterator:RaceVehicle<MAX_VEHICLES>;
new Iterator:PaintballPlayer<MAX_PLAYERS>;
new connect_checks[MAX_PLAYERS char];
new minimap_objects[22];
new fight_player_count = 0;
new edited_property[MAX_PLAYERS];
new minimap_timer;
new rc_vehicle[MAX_PLAYERS];
new current_hour;
new selected_vehicle_colors[MAX_PLAYERS][2];
new admin_login_attempts[MAX_PLAYERS];
new restart_time = 0;

new countdown_timer;
new hospital_heal_time[MAX_PLAYERS];
new piss_time[MAX_PLAYERS];
new email_code[MAX_PLAYERS];
new next_nickname[256];
new vehicle_remove_timer[MAX_PLAYERS];
new taxi_driver[MAX_PLAYERS];
new rated_taxi_driver[MAX_PLAYERS];
new taxi_client_count[MAX_PLAYERS];
new mafia_bank_withdrawn[3];
new medicine_count[MAX_PLAYERS];
new gang_zone_count[5];
new bool:mafia_war_blocked = false;
new bool:election_active = false;
new mafia_diplomacy[3];
new miner_pickup[2];
new miner_ore_amount[MAX_PLAYERS];
new wanted_time[MAX_PLAYERS];
new ore_delivered_total[MAX_PLAYERS];
new login_attempts[MAX_PLAYERS];
new processor_timer;
new factory_prices[12];
new gang_zone_timer;
new capture_timer;

new misc_labels[87];
new cargo_labels[8];
new job_labels[MAX_PLAYERS][3];
new robbed_vehicle_label[MAX_VEHICLES];
new Text:speedometer_text_draw[200][8];
new Text:logo_text_draw;
new vehicle_fuel[MAX_VEHICLES];
new fuel_tick[MAX_PLAYERS];
new speedometer_timer[MAX_PLAYERS];

new bool:is_house_vehicle[MAX_VEHICLES];
new bool:is_stolen_vehicle[MAX_VEHICLES];
new paintball_timer;
new race_timer;
new bool:capture_blocked[20];
new login_wait_time[MAX_PLAYERS];

new barriers[4];
new captured_business;
new advert_cost[MAX_PLAYERS];
new patrol_offer[MAX_PLAYERS];
new allowed_weapons[MAX_PLAYERS][47];
new bool:sfnews_line_busy;
new bool:in_news_call[MAX_PLAYERS];
new faction_menu_target[MAX_PLAYERS];
new edited_account_name[MAX_PLAYERS];
new offline_dismiss_name[MAX_PLAYERS];
new vehicle_hit_count[MAX_PLAYERS];
new truck_hit_count[MAX_PLAYERS];
new weapon_check_delay[MAX_PLAYERS];
new teleport_grace_time[MAX_PLAYERS];

new spectate_target[MAX_PLAYERS];
new Float:spectate_return_pos[MAX_PLAYERS][3];

new zone_seller_gang[MAX_PLAYERS];
new drugs_timer[MAX_PLAYERS];
new bool:is_server_vehicle[MAX_VEHICLES];
new bool:is_robbed_vehicle[MAX_VEHICLES];
new vehicle_gang_materials[MAX_VEHICLES];
new vehicle_army_materials[MAX_VEHICLES];
new helicopter_materials[MAX_VEHICLES];
new fuel_truck_load[MAX_VEHICLES];
new product_vehicle_load[MAX_VEHICLES];
new propose_offer[MAX_PLAYERS];

new foreman_offer[MAX_PLAYERS];
new army_materials_pickup[10];
new army_sf_materials_pickup[3];
new sfnews_advert_price = 10;
new ticket_offer[MAX_PLAYERS];
new ticket_amount[MAX_PLAYERS];
new fight_hit_count[MAX_PLAYERS];
new spectate_id[MAX_PLAYERS];

new race_checkpoint_count[MAX_PLAYERS];
new event_register_pickup[2];
new race_player_count = 0;
new race_prize = 0;
new event_place_number[MAX_PLAYERS];

new paintball_player_count = 0;

new car_shop_pickup[3];
new paintball_gun_pickup[10];
new player_worlds[MAX_PLAYERS][3];

new gun_sale_data[5];
new on_air_state[MAX_PLAYERS];
new requested_nickname[MAX_PLAYERS][MAX_PLAYER_NAME];
new invite_offer[MAX_PLAYERS];
new hospital_price = 300;
new drugs_price = 35;
new sfnews_call_price = 50;
new sfnews_call_state = 0;
new fuel_station_contract[MAX_PLAYERS];
new hotdog_contract[MAX_PLAYERS];
new hotdog_seller_price[MAX_PLAYERS];
new drugs_offer[MAX_PLAYERS];
new drugs_offer_price[MAX_PLAYERS];
new drugs_offer_amount[MAX_PLAYERS];

new lockpicks_offer[MAX_PLAYERS];
new lockpicks_offer_price[MAX_PLAYERS];
new lockpicks_offer_amount[MAX_PLAYERS];

new hotdog_offer[MAX_PLAYERS];
new zone_offer[MAX_PLAYERS];
new zone_offer_price[MAX_PLAYERS];
new hotdog_offer_price[MAX_PLAYERS];
new free_offer[MAX_PLAYERS];
new free_offer_method[MAX_PLAYERS];
new free_offer_price[MAX_PLAYERS];

new Menu:skin_select_menu[2];
new Menu:clothes_shop_menu[3];
new Menu:spectate_menu;
new Menu:wardrobe_menu;
new Menu:car_shop_menu;

new clear_anim_time[MAX_PLAYERS];
new selected_player[MAX_PLAYERS];
new bool:vehicle_lock_indicator[MAX_VEHICLES];
new miner_checkpoint_state[MAX_PLAYERS];
new loader_bag_count[MAX_PLAYERS];
new job_foreman[MAX_PLAYERS];
new previous_skin[MAX_PLAYERS];


enum E_AFK_DATA
{
	ad_update_tick,
	ad_checked_tick,
	ad_seconds,
	bool:ad_spawned,
	bool:ad_active
}

new slot_machine_bet[MAX_PLAYERS];
new slot_machine_user[4];

new afk_data[MAX_PLAYERS][E_AFK_DATA];

new army_lv_zone;
new army_sf_zone;
new grove_zone;
new ballas_zone;
new vagos_zone;
new aztecas_zone;
new rifa_zone;
new marry_witness[MAX_PLAYERS];
new marry_witness_offer[MAX_PLAYERS];
new stoned_level[MAX_PLAYERS];
new medic_caller = NO_TARGET;
new police_caller = NO_TARGET;
new mechanic_caller = NO_TARGET;
new fbi_caller = NO_TARGET;
new taxi_caller = NO_TARGET;
new tied_state[MAX_PLAYERS];
new cuffed_time[MAX_PLAYERS];
new interview_offer[MAX_PLAYERS][3];
new interview_state[MAX_PLAYERS];
new skin_select_faction[MAX_PLAYERS];
new skin_select_index[MAX_PLAYERS];
new invite_skin[MAX_PLAYERS];
new race_stage[MAX_PLAYERS];
new repair_offer[MAX_PLAYERS];
new repair_offer_price[MAX_PLAYERS];
new refill_offer[MAX_PLAYERS];
new refill_offer_price[MAX_PLAYERS];
new repair_vehicle[MAX_PLAYERS];
new house_offer[MAX_PLAYERS];
new car_offer[MAX_PLAYERS];
new car_offer_price[MAX_PLAYERS];
new house_offer_price[MAX_PLAYERS];
new bool:is_logged_in[MAX_PLAYERS];
new bool:faction_chat_disabled[MAX_PLAYERS];
new admin_hears_all[MAX_PLAYERS];
new call_time[MAX_PLAYERS];
new sfnews_call_time[MAX_PLAYERS];
new phone_partner[MAX_PLAYERS];
new call_cost[MAX_PLAYERS];
new bool:is_vehicle_locked[MAX_VEHICLES];
new bool:ooc_disabled = true;
new real_time_enabled = 1;
new world_time = 15;
new level_exp = 4;

new trucker_cargo_type[MAX_PLAYERS];
new trucker_cargo_weight[MAX_PLAYERS];
new trucker_trailer[MAX_PLAYERS];
new trucker_cargo_cost[MAX_PLAYERS];
new trucker_cargo_income[MAX_PLAYERS];
new raw_materials[2];
new tax_rate;
new materials_storage[15];
new registered_player_count;

new fuel_truck_vehicles[10];
new product_vehicles[9];
new lvpd_vehicles[19];
new gang_materials_vehicles[5];
new school_vehicles[11];
new hotdog_vehicles[7];
new taxi_vehicles[62];
new mechanic_vehicles[13];
new rent_vehicles_sf_lv[16];
new rent_vehicles_ls[6];
new medic_vehicles[11];
new lspd_vehicles[27];
new trucker_vehicles[9];
new biker_vehicles[17];
new fbi_vehicles[14];
new sfnews_vehicles[6];
new sfpd_vehicles[29];
new army_sf_vehicles[32];
new yakuza_vehicles[8];
new russian_mafia_vehicles[12];
new government_vehicles[4];
new lcn_vehicles[9];
new army_lv_vehicles[37];
new army_materials_vehicles[3];
new grove_vehicles[6];
new ballas_vehicles[6];
new aztecas_vehicles[6];
new vagos_vehicles[5];
new rifa_vehicles[6];
new bus_vehicles[22];

new main_pickup[53];
new duty_pickup[8];
new fitting_room_pickup;
new biker_gun_pickup[2];
new sfnews_pickup[2];
new medics_pickup[2];
new shop_pickup[4];
new binco_pickup[2];
new victim_pickup[2];
new gym_pickup[4];
new race_pickup[2];
new paintball_pickup[2];
new ammunation_pickup[6];
new russian_mafia_pickup[2];
new drugs_pickup[2];
new lcn_pickup[2];
new police_gun_pickup[4];
new yakuza_pickup[2];
new fbi_pickup[4];
new driving_school_pickup[4];
new lvpd_pickup[7];
new sfpd_pickup[4];
new lspd_pickup[6];
new government_pickup[4];
new aztecas_pickup[2];
new vagos_pickup[2];
new ballas_pickup[2];
new grove_pickup[2];
new rifa_pickup[2];
new recruit_office_pickup[4];
new area69_pickup[2];
new army_gun_pickup[2];
new skin_shop_pickup[3];
new skyscraper_pickup[3];
new misc_pickup[14];
new business_war_timer;
new biker_zone[2];

new mafia_bank[3];
new faction_bank[9];


enum E_PLAYER_TEMP
{
	pt_session_time,
	pt_tax,
	pt_last_ip[30],
	pt_register_date[30],
	pt_register_ip[30],
	pt_email[30],
	pt_last_online[30],
	pt_pass_faction,
	bool:pt_account_exists
}

new player_temp[MAX_PLAYERS][E_PLAYER_TEMP];


enum E_BUSINESS_DATA
{
	bd_owned,
	bd_owner[64],
	bd_name[50],
	bd_extortion[MAX_PLAYER_NAME],
	Float:bd_entrance_x,
	Float:bd_entrance_y,
	Float:bd_entrance_z,
	Float:bd_exit_x,
	Float:bd_exit_y,
	Float:bd_exit_z,
	Float:bd_angle,
	bd_price,
	bd_entrance_cost,
	bd_balance,
	bd_locked,
	bd_interior,
	bd_products,
	bd_clients,
	bd_product_price,
	bd_label,
	bd_income,
	bd_goods_price,
	Float:bd_bar_x,
	Float:bd_bar_y,
	Float:bd_bar_z,
	bd_mafia,
	bd_under_attack,
	bd_world,
	bd_closed_hours,
	bd_electricity,
	bd_license,
	bd_order_cost,
	bd_order_paid,
	bd_owner_online
}

new business_info[BUSINESS_COUNT][E_BUSINESS_DATA];


enum E_FUEL_STATION_DATA
{
	fsd_owned,
	fsd_owner[64],
	fsd_name[128],
	Float:fsd_entrance_x,
	Float:fsd_entrance_y,
	Float:fsd_entrance_z,
	fsd_level_needed,
	fsd_price,
	fsd_entrance_cost,
	fsd_balance,
	fsd_income,
	fsd_locked,
	fsd_map_icon,
	fsd_stock,
	fsd_mafia,
	fsd_liter_price,
	fsd_label,
	fsd_closed_hours,
	fsd_electricity,
	fsd_order_cost,
	fsd_order_paid,
	fsd_license,
	fsd_owner_online
}

new fuel_station_info[FUEL_STATION_COUNT][E_FUEL_STATION_DATA];


enum E_WORKSHOP_DATA
{
	wd_owned,
	wd_owner[64],
	wd_name[128],
	Float:wd_entrance_x,
	Float:wd_entrance_y,
	Float:wd_entrance_z,
	Float:wd_exit_x,
	Float:wd_exit_y,
	Float:wd_exit_z,
	wd_price,
	wd_world,
	wd_locked,
	wd_clients,
	wd_tuning_price,
	wd_rent,
	wd_balance,
	wd_label,
	wd_owner_online,
	wd_mafia
}

new workshop_info[3][E_WORKSHOP_DATA];


enum E_PLAYER_DATA
{
	pd_name[MAX_PLAYER_NAME],
	pd_level,
	pd_admin_level,
	pd_mobile_number,
	pd_jail_place,
	pd_house_refund,
	bool:pd_ip_check,
	bool:pd_email_verified,
	pd_login_notice,
	bool:pd_cuffed,
	Float:pd_health,
	pd_car[2],
	pd_car_fuel,
	pd_car_condition,
	pd_vip,
	pd_donate_balance,
	bool:pd_registered,
	pd_materials,
	pd_sex,
	pd_arrests,
	bool:pd_muted,
	pd_crimes,
	pd_exp,
	pd_cash,
	pd_kills,
	pd_deaths,
	pd_wanted_deaths,
	pd_paycheck,
	pd_job_salary,
	pd_jailed,
	pd_register_number,
	pd_jail_time,
	pd_drugs,
	pd_leader,
	pd_faction,
	pd_rank,
	pd_skin[3],
	pd_job,
	pd_uniform_skin,
	pd_phone_number,
	bool:pd_phone_book,
	bool:pd_directory,
	bool:pd_drive_license,
	bool:pd_fly_license,
	bool:pd_boat_license,
	bool:pd_gun_license,
	bool:pd_business_license,
	pd_house,
	pd_business,
	pd_workshop,
	pd_lawfulness,
	pd_drug_addiction,
	pd_gun_skill[6],
	bool:pd_tutorial,
	pd_warns,
	bool:pd_warn_expires,
	pd_warn_expire_time,
	pd_married,
	pd_mute_time,
	pd_bank,
	pd_donate_total,
	pd_last_donate,
	pd_phone_balance,
	pd_wanted_level,
	pd_fight_skill[3],
	pd_car_tuning[15],
	pd_lockpicks,
	pd_rob_cooldown,
	pd_trucker_level,
	pd_trucker_exp,
	pd_vote_cooldown,
	pd_fight_style,
	pd_taxi_level,
	pd_taxi_exp,
	pd_hunger,
	pd_car_damage[4],
	pd_hotel_room,
	pd_rank_points,
	pd_hijack_cooldown,
	pd_faction_time,
	bool:pd_in_hospital,
	pd_cars_stolen,
	bool:pd_spawn_at_house,
	pd_reprimands,
	pd_game_time
}

new player_info[MAX_PLAYERS][E_PLAYER_DATA];


enum E_HOUSE_DATA
{
	Float:hd_entrance[3],
	Float:hd_exit[3],
	Float:hd_car_pos[4],
	hd_owner[MAX_PLAYER_NAME],
	hd_price,
	hd_heal_upgrade,
	hd_interior,
	hd_locked,
	hd_owned,
	hd_account,
	hd_class,
	hd_owner_online,
	hd_drugs,
	hd_robbed,
	hd_pickup,
	hd_map_icon,
	hd_safe,
	hd_car,
	hd_owner_id,
	hd_gun[5],
	hd_gun_ammo[5]
}

new house_info[667][E_HOUSE_DATA];
new Iterator:HouseCar<sizeof house_info>;


enum E_CRIME_DATA
{
	cd_victim[32],
	cd_reason[100]
}

new player_crime[MAX_PLAYERS][E_CRIME_DATA];

new Menu:buy_clothes_menu;
new shop_skin_index[MAX_PLAYERS];
new starter_skin_index[MAX_PLAYERS];

new const rules_full_text[] = "\
	{37C2F0}1. Игровой процесс\n\
	{F20C32}Запрещено:\n\
	{FFFFFF}Использование любых программ скриптов читов и т.п. дающие нечестное преимущество в игре.\n\
	Использование багов (Ошибок, Неисправностей мода).\n\
	Использовать ESC в целях ухода от погони/смерти.\n\
	Убивать игроков на спавне (Место возрождения, базы организаций).\n\
	Убивать игроков при помощи транспорта (Давить, Стрелять с водительского места).\n\
	Убийство/нанесение физического вреда игрокам без причины (ДМ - Death Match).\n\
	Злоупотребление игровыми возможностями для создания неудобств игрокам.\n\n\
	{37C2F0}2. Ник в игре\n\
	{FFFFFF}Ник должен состоять из Имени_Фамилии с заглавных букв.\n\
	Запрещено использовать чужие (уже кем-то занятые ники).\n\
	Запрещено использовать ники, содержащие оскорбительные и/или нецензурные слова.\n\n\
	{37C2F0}3. Чат\n\
	{F20C32}Запрещено:\n\
	{FFFFFF}Ругательство, оскорбления или нецензурная речь.\n\
	Угрозы игрокам (Не относящиеся к игровому процессу).\n\
	Писать сообщения в верхнем регистре (Caps Lock).\n\
	Писать в чат объявлений сообщения не относящихся к Role Play.\n\
	Использование OOC информации в IC (Mеtagаming).\n\
	Писать одно и тоже сообщение слишком часто.\n\
	Обсуждать, критиковать действия администрации.\n\
	Реклама сторонних ресурсов.\n\n";
new const rules_short_text[] = "\
	{37C2F0}4. Администрация сервера\n\
	{FFFFFF}Запрещено препятствовать администрации в работе.\n\
	Необходимо сообщать администрации о каких либо нарушениях из данных правил (/menu  > Report).\n\
	Администрация самостоятельно выбирает штрафные санкции для каждого из случаев.\n\
	Решение администрации является окончательным и не подлежит обсуждению.\n\
	Штрафные санкции могут применяться как непосредственно после нарушения, так и через некоторое время.\n\
	Незнание правил не освобождает вас от ответственности!\n\n\
	{37C2F0}5. Внутриигровая торговля.\n\
	{FFFFFF}Запрещены любые денежные махинации.\n\
	Запрещена продажа / покупка чего либо, за реальные деньги.\n\
	Запрещен обмен внеигровых предметов в любой форме, на игровые.\n\
	Запрещен обмен чего либо между игровыми серверами.\n\
	Запрещена продажа / передача аккаунтов.";

new business_war_time;
new business_war_attacker;

new capture_factions[] =
{
	12, 13, 15, 17, 18
};


enum E_GANGZONE_DATA
{
	gd_id,
	Float:gd_coords[4],
	gd_owner,
	gd_attacker
}

new gang_zone_info[86][E_GANGZONE_DATA];

new bool:admin_access[MAX_PLAYERS];
new bool:anim_active[MAX_PLAYERS];
new bool:anti_dm_button[MAX_PLAYERS];
new army_materials_loading[MAX_PLAYERS];
new bool:army_uniform[MAX_PLAYERS];
new bool:ballot_taken[MAX_PLAYERS];
new bool:box_training[MAX_PLAYERS];
new bus_earnings[MAX_PLAYERS];
new bus_job_state[MAX_PLAYERS];
new bool:business_entered[MAX_PLAYERS];
new bool:buying_clothes[MAX_PLAYERS];
new call_state[MAX_PLAYERS];
new called_service[MAX_PLAYERS];
new bool:carrying_ore[MAX_PLAYERS];
new bool:checkpoint_active[MAX_PLAYERS];
new bool:clothes_menu_open[MAX_PLAYERS];
new command_flood_delay[MAX_PLAYERS];
new bool:tazed[MAX_PLAYERS];
new bool:dice_bet_done[MAX_PLAYERS];
new bool:dice_open[MAX_PLAYERS];
new bool:drug_withdrawal[MAX_PLAYERS];
new bool:death_handled[MAX_PLAYERS];
new bool:fight_registered[MAX_PLAYERS];
new flood_delay[MAX_PLAYERS];
new bool:fuel_contract[MAX_PLAYERS];
new bool:gagged[MAX_PLAYERS];
new gun_take_delay[MAX_PLAYERS];
new helicopter_mission_stage[MAX_PLAYERS];
new bool:hijack_mission[MAX_PLAYERS];
new bool:hospital_queue[MAX_PLAYERS];
new bool:has_hotdog_contract[MAX_PLAYERS];
new bool:hotdog_duty[MAX_PLAYERS];
new house_pickup_delay[MAX_PLAYERS];
new bool:in_tuning[MAX_PLAYERS];
new bool:invite_spawn[MAX_PLAYERS];
new bool:jerrycan[MAX_PLAYERS];
new job_checkpoint[MAX_PLAYERS];
new bool:keep_checkpoint[MAX_PLAYERS];
new bool:kickbox_training[MAX_PLAYERS];
new bool:kongfu_training[MAX_PLAYERS];
new bool:lesson_car[MAX_PLAYERS];
new bool:loader_job[MAX_PLAYERS];
new bool:map_point_set[MAX_PLAYERS];
new bool:miner_job[MAX_PLAYERS];
new bool:mining_started[MAX_PLAYERS];
new offer_type[MAX_PLAYERS];
new bool:on_duty[MAX_PLAYERS];
new bool:on_patrol[MAX_PLAYERS];
new bool:patrol_accepted[MAX_PLAYERS];
new pickup_checkpoint[MAX_PLAYERS];
new pickup_delay[MAX_PLAYERS];
new bool:miner_point_active[MAX_PLAYERS];
new rented_vehicle[MAX_PLAYERS];
new report_flood_delay[MAX_PLAYERS];
new bool:seatbelt[MAX_PLAYERS];
new bool:slot_bet_done[MAX_PLAYERS];
new bool:slot_machine_open[MAX_PLAYERS];
new bool:spray_can[MAX_PLAYERS];
new bool:taking_lesson[MAX_PLAYERS];
new bool:training_started[MAX_PLAYERS];
new transport_duty[MAX_PLAYERS];
new tuning_shop[MAX_PLAYERS];
new bool:uniform_on[MAX_PLAYERS];
new bool:carrying_materials[MAX_PLAYERS];



stock ResetPlayerState(playerid)
{
	Dialog_Close(playerid, "", false);


	admin_access[playerid] = false;
	anim_active[playerid] = false;
	anti_dm_button[playerid] = false;
	army_materials_loading[playerid] = 0;
	army_uniform[playerid] = false;
	ballot_taken[playerid] = false;
	box_training[playerid] = false;
	bus_earnings[playerid] = 0;
	bus_job_state[playerid] = 0;
	business_entered[playerid] = false;
	buying_clothes[playerid] = false;
	call_state[playerid] = 0;
	called_service[playerid] = 0;
	carrying_ore[playerid] = false;
	checkpoint_active[playerid] = false;
	clothes_menu_open[playerid] = false;
	command_flood_delay[playerid] = 0;
	tazed[playerid] = false;
	dice_bet_done[playerid] = false;
	dice_open[playerid] = false;
	drug_withdrawal[playerid] = false;
	death_handled[playerid] = false;
	fight_registered[playerid] = false;
	flood_delay[playerid] = 0;
	fuel_contract[playerid] = false;
	gagged[playerid] = false;
	gun_take_delay[playerid] = 0;
	helicopter_mission_stage[playerid] = 0;
	hijack_mission[playerid] = false;
	hospital_queue[playerid] = false;
	has_hotdog_contract[playerid] = false;
	hotdog_duty[playerid] = false;
	house_pickup_delay[playerid] = 0;


	Iter_Remove(RacePlayer, playerid);


	in_tuning[playerid] = false;
	invite_spawn[playerid] = false;
	jerrycan[playerid] = false;
	job_checkpoint[playerid] = 0;
	keep_checkpoint[playerid] = false;
	kickbox_training[playerid] = false;
	kongfu_training[playerid] = false;
	lesson_car[playerid] = false;
	loader_job[playerid] = false;
	map_point_set[playerid] = false;
	miner_job[playerid] = false;
	mining_started[playerid] = false;
	offer_type[playerid] = 0;
	on_duty[playerid] = false;
	on_patrol[playerid] = false;
	patrol_accepted[playerid] = false;
	pickup_checkpoint[playerid] = 0;
	pickup_delay[playerid] = 0;
	miner_point_active[playerid] = false;
	rented_vehicle[playerid] = 0;
	report_flood_delay[playerid] = 0;
	seatbelt[playerid] = false;
	slot_bet_done[playerid] = false;
	slot_machine_open[playerid] = false;
	spray_can[playerid] = false;
	taking_lesson[playerid] = false;
	training_started[playerid] = false;
	transport_duty[playerid] = 0;
	tuning_shop[playerid] = 0;
	uniform_on[playerid] = false;
	carrying_materials[playerid] = false;


	return 1;
}
