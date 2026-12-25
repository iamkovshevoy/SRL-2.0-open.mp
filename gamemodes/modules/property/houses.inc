#if defined _srl_property_houses_included
	#endinput
#endif
#define _srl_property_houses_included

#include <YSI_Coding\y_hooks>

static medkit_delay[MAX_PLAYERS];

new vehicle_names[212][] =
{
	"Landstalker",
	"Bravura",
	"Buffalo",
	"Linerunner",
	"Pereniel",
	"Sentinel",
	"Dumper",
	"Firetruck",
	"Trashmaster",
	"Stretch",
	"Manana",
	"Infernus",
	"Voodoo",
	"Pony",
	"Mule",
	"Cheetah",
	"Ambulance",
	"Leviathan",
	"Moonbeam",
	"Esperanto",
	"Taxi",
	"Washinon",
	"Bobcat",
	"Mr Whoopee",
	"BF Injection",
	"Hunter",
	"Premier",
	"Enforcer",
	"Securicar",
	"Banshee",
	"Predator",
	"Bus",
	"Rhino",
	"Barracks",
	"Hotknife",
	"Trailer",
	"Previon",
	"Coach",
	"Cabbie",
	"Stallion",
	"Rumpo",
	"RC Bandit",
	"Romero",
	"Packer",
	"Monster",
	"Admiral",
	"Squalo",
	"Seasparrow",
	"Pizzaboy",
	"Tram",
	"Trailer",
	"Turismo",
	"Speeder",
	"Reefer",
	"Tropic",
	"Flatbed",
	"Yankee",
	"Caddy",
	"Solair",
	"Berkley's RC Van",
	"Skimmer",
	"PCJ-600",
	"Faggio",
	"Freeway",
	"RC Baron",
	"RC Raider",
	"Glendale",
	"Oceanic",
	"Sanchez",
	"Sparrow",
	"Patriot",
	"Quad",
	"Coastguard",
	"Dinghy",
	"Hermes",
	"Sabre",
	"Rustler",
	"ZR3 50",
	"Walton",
	"Regina",
	"Comet",
	"BMX",
	"Burrito",
	"Camper",
	"Marquis",
	"Baggage",
	"Dozer",
	"Maverick",
	"News Chopper",
	"Rancher",
	"FBI Rancher",
	"Virgo",
	"Greenwood",
	"Jetmax",
	"Hotring",
	"Sandking",
	"Blista Compact",
	"Police Maverick",
	"Boxville",
	"Benson",
	"Mesa",
	"RC Goblin",
	"Hotring A",
	"Hotring B",
	"Bloodring Banger",
	"Rancher",
	"Super GT",
	"Elegant",
	"Journey",
	"Bike",
	"Mountain Bike",
	"Beagle",
	"Cropdust",
	"Stunt",
	"Tanker",
	"RoadTrain",
	"Nebula",
	"Majestic",
	"Buccaneer",
	"Shamal",
	"Hydra",
	"FCR-900",
	"NRG-500",
	"HPV1000",
	"Cement Truck",
	"Tow Truck",
	"Fortune",
	"Cadrona",
	"FBI Truck",
	"Willard",
	"Forklift",
	"Tractor",
	"Combine",
	"Feltzer",
	"Remington",
	"Slamvan",
	"Blade",
	"Freight",
	"Streak",
	"Vortex",
	"Vincent",
	"Bullet",
	"Clover",
	"Sadler",
	"Firetruck",
	"Hustler",
	"Intruder",
	"Primo",
	"Cargobob",
	"Tampa",
	"Sunrise",
	"Merit",
	"Utility",
	"Nevada",
	"Yosemite",
	"Windsor",
	"Monster A",
	"Monster B",
	"Uranus",
	"Jester",
	"Sultan",
	"Stratum",
	"Elegy",
	"Raindance",
	"RC Tiger",
	"Flash",
	"Tahoma",
	"Savanna",
	"Bandito",
	"Freight",
	"Trailer",
	"Kart",
	"Mower",
	"Duneride",
	"Sweeper",
	"Broadway",
	"Tornado",
	"AT-400",
	"DFT-30",
	"Huntley",
	"Stafford",
	"BF-400",
	"Newsvan",
	"Tug",
	"Trailer A",
	"Emperor",
	"Wayfarer",
	"Euros",
	"Hotdog",
	"Club",
	"Trailer B",
	"Trailer C",
	"Andromada",
	"Dodo",
	"RC Cam",
	"Launch",
	"Police Car",
	"Police Car",
	"Police Car",
	"Police Ranger",
	"Picador",
	"S.W.A.T.",
	"Alpha",
	"Phoenix",
	"Glendale",
	"Sadler",
	"L Trailer A",
	"L Trailer B",
	"Stair Trailer",
	"Boxville",
	"Farm Plow",
	"U Trailer"
};



hook OnPlayerReset(playerid)
{
	medkit_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == main_pickup[49])
	{
		if(player_info[playerid][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		if(player_info[playerid][pd_cash] < 5000)
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		new house = player_info[playerid][pd_house];

		if(house_info[house][hd_car] == NO_CAR || !is_stolen_vehicle[house_info[house][hd_car]])
			return SendClientMessage(playerid, CGRADD, "Вашу машину никто не угонял");


		is_stolen_vehicle[house_info[house][hd_car]] = false;


		SendClientMessage(playerid, 0xFF8000AA, "Вы выкупили свою машину. Теперь вы можете её забрать");
		GivePlayerMoneyAC(playerid, -5000);


		return 1;
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 2)
	{
		for(new i = GetPlayerVirtualWorld(playerid) - 50, once = true; once && i >= 0 && i < sizeof house_info; once = false)
		{
			if(IsPlayerInRangeOfPoint(playerid, 10.0, 300.0169, 2917.0835, 41.2269))
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
				{
					SetVehiclePos(
						GetPlayerVehicleID(playerid),
						house_info[i][hd_car_pos][0],
						house_info[i][hd_car_pos][1],
						house_info[i][hd_car_pos][2]
					);
					SetVehicleZAngle(GetPlayerVehicleID(playerid), house_info[i][hd_car_pos][3]);
					PutPlayerInVehicleAC(playerid, GetPlayerVehicleID(playerid), 0);
					SetCameraBehindPlayer(playerid);
					SetPlayerInterior(playerid, 0);
					LinkVehicleToInterior(GetPlayerVehicleID(playerid), 0);
					SetPlayerVirtualWorld(playerid, 0);
					SetVehicleVirtualWorld(house_info[i][hd_car], 0);
				}
			}
		}
	}


	if(_:newkeys == 1024)
	{
		for(new i = GetPlayerVirtualWorld(playerid) - 50, once = true; once && i >= 0 && i < sizeof house_info; once = false)
		{
			if(IsPlayerInRangeOfPoint(playerid, 3.0, 306.1868, 2911.1567, 42.3500))
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				SetPlayerPosAC(
					playerid,
					house_info[i][hd_entrance][0],
					house_info[i][hd_entrance][1],
					house_info[i][hd_entrance][2]
				);
			}


			if(!IsPlayerInRangeOfPoint(playerid, 2.0, house_info[i][hd_exit][0], house_info[i][hd_exit][1], house_info[i][hd_exit][2]))
				continue;


			if(GetPlayerVirtualWorld(playerid) != i + 50)
				continue;


			Dialog_Show(playerid, Dialog:ExitBuilding);
		}
	}


	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(player_info[playerid][pd_house] != NO_HOUSE)
	{
		house_info[player_info[playerid][pd_house]][hd_owner_online] = 0;


		SaveHouseCarState(playerid);
		RemoveHouseCar(player_info[playerid][pd_house]);
	}

	return 1;
}


hook OnSpawnPlace(playerid)
{
	new house = player_info[playerid][pd_house];

	if(house == NO_HOUSE)
		return 1;


	house_info[house][hd_owner_id] = playerid;


	if(!player_info[playerid][pd_spawn_at_house])
		return 1;


	if(house_info[house][hd_account] < 0)
	{
		SendClientMessage(playerid, CYELLOW, "Внимание! На вашем домашнем счету $%i", house_info[house][hd_account]);
		SendClientMessage(playerid, CYELLOW, "Срочно оплатите задолжность, иначе вы будете выселены государством!");
	}


	SetPlayerInterior(playerid, house_info[house][hd_interior]);
	SetPlayerPosAC(
		playerid,
		house_info[house][hd_exit][0],
		house_info[house][hd_exit][1],
		house_info[house][hd_exit][2]
	);
	SetPlayerVirtualWorld(playerid, house + 50);


	return Y_HOOKS_BREAK_RETURN_0;
}



stock SaveProperties()
{
	new index;

	while(index < sizeof house_info)
	{
		new query[1024];

		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"REPLACE INTO `houses` (`idx`,`entrance_0`,`entrance_1`,`entrance_2`,`exit_0`,`exit_1`,`exit_2`,`owner`,`price`,`heal_upgrade`,`interior`,`locked`,`owned`,`account`,`owner_online`,`drugs`,`robbed`,`class`,`safe`,`car_pos_0`,`car_pos_1`,`car_pos_2`,`car_pos_3`,`car`,`owner_id`,`gun_0`,`gun_1`,`gun_2`,`gun_3`,`gun_4`,`gun_ammo_0`,`gun_ammo_1`,`gun_ammo_2`,`gun_ammo_3`,`gun_ammo_4`) VALUES (%i,%f,%f,%f,%f,%f,%f,'%e',%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i)",
			index,
			house_info[index][hd_entrance][0],
			house_info[index][hd_entrance][1],
			house_info[index][hd_entrance][2],
			house_info[index][hd_exit][0],
			house_info[index][hd_exit][1],
			house_info[index][hd_exit][2],
			house_info[index][hd_owner],
			house_info[index][hd_price],
			house_info[index][hd_heal_upgrade],
			house_info[index][hd_interior],
			house_info[index][hd_locked],
			house_info[index][hd_owned],
			house_info[index][hd_account],
			house_info[index][hd_owner_online],
			house_info[index][hd_drugs],
			house_info[index][hd_robbed],
			house_info[index][hd_class],
			house_info[index][hd_safe],
			house_info[index][hd_car_pos][0],
			house_info[index][hd_car_pos][1],
			house_info[index][hd_car_pos][2],
			house_info[index][hd_car_pos][3],
			house_info[index][hd_car],
			house_info[index][hd_owner_id],
			house_info[index][hd_gun][0],
			house_info[index][hd_gun][1],
			house_info[index][hd_gun][2],
			house_info[index][hd_gun][3],
			house_info[index][hd_gun][4],
			house_info[index][hd_gun_ammo][0],
			house_info[index][hd_gun_ammo][1],
			house_info[index][hd_gun_ammo][2],
			house_info[index][hd_gun_ammo][3],
			house_info[index][hd_gun_ammo][4]
		);
		mysql_tquery(sql_handle, query);


		index++;
	}


	index = 0;

	while(index < sizeof workshop_info)
	{
		new query[1024];

		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"REPLACE INTO `garages` (`idx`,`owned`,`owner`,`name`,`entrance_x`,`entrance_y`,`entrance_z`,`exit_x`,`exit_y`,`exit_z`,`price`,`world`,`locked`,`clients`,`tuning_price`,`rent`,`balance`,`owner_online`,`mafia`) VALUES (%i,%i,'%e','%e',%f,%f,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i)",
			index,
			workshop_info[index][wd_owned],
			workshop_info[index][wd_owner],
			workshop_info[index][wd_name],
			workshop_info[index][wd_entrance_x],
			workshop_info[index][wd_entrance_y],
			workshop_info[index][wd_entrance_z],
			workshop_info[index][wd_exit_x],
			workshop_info[index][wd_exit_y],
			workshop_info[index][wd_exit_z],
			workshop_info[index][wd_price],
			workshop_info[index][wd_world],
			workshop_info[index][wd_locked],
			workshop_info[index][wd_clients],
			workshop_info[index][wd_tuning_price],
			workshop_info[index][wd_rent],
			workshop_info[index][wd_balance],
			workshop_info[index][wd_owner_online],
			workshop_info[index][wd_mafia]
		);
		mysql_tquery(sql_handle, query);


		index++;
	}


	index = 0;

	while(index < sizeof fuel_station_info)
	{
		new query[1024];

		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"REPLACE INTO `fillings` (`idx`,`owned`,`owner`,`name`,`entrance_x`,`entrance_y`,`entrance_z`,`level_needed`,`price`,`entrance_cost`,`balance`,`locked`,`map_icon`,`stock`,`liter_price`,`income`,`mafia`,`closed_hours`,`electricity`,`order_cost`,`order_paid`,`license`,`owner_online`) VALUES (%i,%i,'%e','%e',%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i)",
			index,
			fuel_station_info[index][fsd_owned],
			fuel_station_info[index][fsd_owner],
			fuel_station_info[index][fsd_name],
			fuel_station_info[index][fsd_entrance_x],
			fuel_station_info[index][fsd_entrance_y],
			fuel_station_info[index][fsd_entrance_z],
			fuel_station_info[index][fsd_level_needed],
			fuel_station_info[index][fsd_price],
			fuel_station_info[index][fsd_entrance_cost],
			fuel_station_info[index][fsd_balance],
			fuel_station_info[index][fsd_locked],
			fuel_station_info[index][fsd_map_icon],
			fuel_station_info[index][fsd_stock],
			fuel_station_info[index][fsd_liter_price],
			fuel_station_info[index][fsd_income],
			fuel_station_info[index][fsd_mafia],
			fuel_station_info[index][fsd_closed_hours],
			fuel_station_info[index][fsd_electricity],
			fuel_station_info[index][fsd_order_cost],
			fuel_station_info[index][fsd_order_paid],
			fuel_station_info[index][fsd_license],
			fuel_station_info[index][fsd_owner_online]
		);
		mysql_tquery(sql_handle, query);


		index++;
	}


	index = 0;

	while(index < sizeof business_info)
	{
		new query[1024];

		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"REPLACE INTO `businesses` (`idx`,`owned`,`owner`,`name`,`extortion`,`entrance_x`,`entrance_y`,`entrance_z`,`exit_x`,`exit_y`,`exit_z`,`price`,`entrance_cost`,`balance`,`locked`,`interior`,`products`,`clients`,`product_price`,`income`,`goods_price`,`bar_x`,`bar_y`,`bar_z`,`mafia`,`world`,`closed_hours`,`electricity`,`license`,`order_cost`,`order_paid`,`angle`,`owner_online`) VALUES (%i,%i,'%e','%e','%e',%f,%f,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%f,%i)",
			index,
			business_info[index][bd_owned],
			business_info[index][bd_owner],
			business_info[index][bd_name],
			business_info[index][bd_extortion],
			business_info[index][bd_entrance_x],
			business_info[index][bd_entrance_y],
			business_info[index][bd_entrance_z],
			business_info[index][bd_exit_x],
			business_info[index][bd_exit_y],
			business_info[index][bd_exit_z],
			business_info[index][bd_price],
			business_info[index][bd_entrance_cost],
			business_info[index][bd_balance],
			business_info[index][bd_locked],
			business_info[index][bd_interior],
			business_info[index][bd_products],
			business_info[index][bd_clients],
			business_info[index][bd_product_price],
			business_info[index][bd_income],
			business_info[index][bd_goods_price],
			business_info[index][bd_bar_x],
			business_info[index][bd_bar_y],
			business_info[index][bd_bar_z],
			business_info[index][bd_mafia],
			business_info[index][bd_world],
			business_info[index][bd_closed_hours],
			business_info[index][bd_electricity],
			business_info[index][bd_license],
			business_info[index][bd_order_cost],
			business_info[index][bd_order_paid],
			business_info[index][bd_angle],
			business_info[index][bd_owner_online]
		);
		mysql_tquery(sql_handle, query);


		index++;
	}


	return 1;
}


stock ProcessHouseBills()
{
	for(new h = 0; h < sizeof house_info; h++)
	{
		if(house_info[h][hd_owned] != 1)
			continue;


		if(house_info[h][hd_owner_online] != 0)
			continue;


		switch(house_info[h][hd_class])
		{
			case 0:
				house_info[h][hd_account] -= 50;

			case 1:
				house_info[h][hd_account] -= 100;

			case 2:
				house_info[h][hd_account] -= 150;

			case 3:
				house_info[h][hd_account] -= 100;

			case 4:
				house_info[h][hd_account] -= 50;
		}
	}

	return 1;
}


stock SetHouseCar(house, vehicleid)
{
	house_info[house][hd_car] = vehicleid;


	if(vehicleid == NO_CAR)
		Iter_Remove(HouseCar, house);
	else
		Iter_Add(HouseCar, house);


	return 1;
}


stock CreateHouseCar(playerid)
{
	new house = player_info[playerid][pd_house];

	if(house == NO_HOUSE)
		return 0;


	if(player_info[playerid][pd_car][0] == 0)
		player_info[playerid][pd_car][0] = 462;


	new vehicle_id = AddStaticVehicleEx(
		player_info[playerid][pd_car][0],
		300.0169,
		2917.0835,
		41.2269,
		89.9105,
		player_info[playerid][pd_car_tuning][13],
		player_info[playerid][pd_car_tuning][14],
		18000
	);

	SetHouseCar(house, vehicle_id);
	LockCar(vehicle_id);


	vehicle_lock_indicator[vehicle_id] = true;
	is_house_vehicle[vehicle_id] = true;
	is_stolen_vehicle[vehicle_id] = false;
	vehicle_fuel[vehicle_id] = player_info[playerid][pd_car_fuel];


	RepairHouseCar(vehicle_id);
	LinkVehicleToInterior(vehicle_id, 1);
	SetVehicleVirtualWorld(vehicle_id, house + 50);
	UpdateVehicleDamageStatus(
		vehicle_id,
		VEHICLE_PANEL_STATUS:player_info[playerid][pd_car_damage][0],
		VEHICLE_DOOR_STATUS:player_info[playerid][pd_car_damage][1],
		VEHICLE_LIGHT_STATUS:player_info[playerid][pd_car_damage][2],
		VEHICLE_TYRE_STATUS:player_info[playerid][pd_car_damage][3]
	);


	return 1;
}


stock RemoveHouseCar(house)
{
	if(house_info[house][hd_car] == NO_CAR)
		return 0;


	RemoveVehicle(house_info[house][hd_car]);
	SetHouseCar(house, NO_CAR);


	return 1;
}


stock SaveHouseCarState(playerid)
{
	new house = player_info[playerid][pd_house];

	if(house == NO_HOUSE || house_info[house][hd_car] == NO_CAR)
		return 0;


	new
		panel_damage,
		door_damage,
		light_damage,
		tire_damage;

	GetVehicleDamageStatus(
		house_info[house][hd_car],
		VEHICLE_PANEL_STATUS:panel_damage,
		VEHICLE_DOOR_STATUS:door_damage,
		VEHICLE_LIGHT_STATUS:light_damage,
		VEHICLE_TYRE_STATUS:tire_damage
	);


	player_info[playerid][pd_car_fuel] = vehicle_fuel[house_info[house][hd_car]];
	player_info[playerid][pd_car_damage][0] = panel_damage;
	player_info[playerid][pd_car_damage][1] = door_damage;
	player_info[playerid][pd_car_damage][2] = light_damage;
	player_info[playerid][pd_car_damage][3] = tire_damage;


	return 1;
}


stock bool:IsHouseCar(vehicleid)
{
	foreach(new i : HouseCar)
	{
		if(house_info[i][hd_car] == vehicleid)
			return true;
	}

	return false;
}


stock RepairHouseCar(vehicleid)
{
	foreach(new i : Player)
	{
		if(player_info[i][pd_house] != NO_HOUSE)
		{
			if(vehicleid == house_info[player_info[i][pd_house]][hd_car])
			{
				SetVehicleNumberPlate(vehicleid, NAME_SERVER);


				if(player_info[i][pd_car_tuning][0] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][0]);


				if(player_info[i][pd_car_tuning][1] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][1]);


				if(player_info[i][pd_car_tuning][2] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][2]);


				if(player_info[i][pd_car_tuning][3] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][3]);


				if(player_info[i][pd_car_tuning][4] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][4]);


				if(player_info[i][pd_car_tuning][5] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][5]);


				if(player_info[i][pd_car_tuning][6] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][6]);


				if(player_info[i][pd_car_tuning][7] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][7]);


				if(player_info[i][pd_car_tuning][8] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][8]);


				if(player_info[i][pd_car_tuning][9] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][9]);


				if(player_info[i][pd_car_tuning][10] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][10]);


				if(player_info[i][pd_car_tuning][11] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][11]);


				if(player_info[i][pd_car_tuning][12] != 0)
					AddVehicleComponent(vehicleid, player_info[i][pd_car_tuning][12]);


				ChangeVehicleColours(vehicleid, player_info[i][pd_car_tuning][13], player_info[i][pd_car_tuning][14]);
			}
		}
	}

	return 1;
}


stock LoadHouses()
{
	new
		rows,
		tmp[256],
		Cache:cached_rows = mysql_query(sql_handle, "SELECT * FROM `houses` ORDER BY `idx`");

	cache_get_row_count(rows);

	for(new index = 0; index < rows && index < sizeof house_info; index++)
	{
		cache_get_value_name_float(index, "entrance_0", house_info[index][hd_entrance][0]);
		cache_get_value_name_float(index, "entrance_1", house_info[index][hd_entrance][1]);
		cache_get_value_name_float(index, "entrance_2", house_info[index][hd_entrance][2]);
		cache_get_value_name_float(index, "exit_0", house_info[index][hd_exit][0]);
		cache_get_value_name_float(index, "exit_1", house_info[index][hd_exit][1]);
		cache_get_value_name_float(index, "exit_2", house_info[index][hd_exit][2]);
		cache_get_value_name(index, "owner", tmp, sizeof tmp);
		strmid(house_info[index][hd_owner], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_int(index, "price", house_info[index][hd_price]);
		cache_get_value_name_int(index, "heal_upgrade", house_info[index][hd_heal_upgrade]);
		cache_get_value_name_int(index, "interior", house_info[index][hd_interior]);
		cache_get_value_name_int(index, "locked", house_info[index][hd_locked]);
		cache_get_value_name_int(index, "owned", house_info[index][hd_owned]);
		cache_get_value_name_int(index, "account", house_info[index][hd_account]);
		cache_get_value_name_int(index, "owner_online", house_info[index][hd_owner_online]);
		cache_get_value_name_int(index, "drugs", house_info[index][hd_drugs]);
		cache_get_value_name_int(index, "robbed", house_info[index][hd_robbed]);
		cache_get_value_name_int(index, "class", house_info[index][hd_class]);
		cache_get_value_name_int(index, "safe", house_info[index][hd_safe]);
		cache_get_value_name_float(index, "car_pos_0", house_info[index][hd_car_pos][0]);
		cache_get_value_name_float(index, "car_pos_1", house_info[index][hd_car_pos][1]);
		cache_get_value_name_float(index, "car_pos_2", house_info[index][hd_car_pos][2]);
		cache_get_value_name_float(index, "car_pos_3", house_info[index][hd_car_pos][3]);


		house_info[index][hd_car] = NO_CAR;

		cache_get_value_name_int(index, "owner_id", house_info[index][hd_owner_id]);
		cache_get_value_name_int(index, "gun_0", house_info[index][hd_gun][0]);
		cache_get_value_name_int(index, "gun_1", house_info[index][hd_gun][1]);
		cache_get_value_name_int(index, "gun_2", house_info[index][hd_gun][2]);
		cache_get_value_name_int(index, "gun_3", house_info[index][hd_gun][3]);
		cache_get_value_name_int(index, "gun_4", house_info[index][hd_gun][4]);
		cache_get_value_name_int(index, "gun_ammo_0", house_info[index][hd_gun_ammo][0]);
		cache_get_value_name_int(index, "gun_ammo_1", house_info[index][hd_gun_ammo][1]);
		cache_get_value_name_int(index, "gun_ammo_2", house_info[index][hd_gun_ammo][2]);
		cache_get_value_name_int(index, "gun_ammo_3", house_info[index][hd_gun_ammo][3]);
		cache_get_value_name_int(index, "gun_ammo_4", house_info[index][hd_gun_ammo][4]);
	}


	cache_delete(cached_rows);
	printf("- houses loaded: %i", rows);


	for(new h = 0; h < sizeof house_info; h++)
	{
		Create3DText(
			"{20FA0C}Покинуть гараж в машине\n{EAFF00}Клавиша сиглана: {FFFFFF}'H'\n{20FA0C}Выйти из гаража\n{EAFF00}Нажмите: {FFFFFF}ALT",
			CYELLOW,
			306.1854,
			2911.2314,
			42.3498 + 0.8,
			9.0,
			h + 50,
			false
		);


		house_info[h][hd_owner_online] = 0;

		if(house_info[h][hd_owned] == 0)
		{
			house_info[h][hd_account] = 100;
			house_info[h][hd_drugs] = 0;
			house_info[h][hd_locked] = 1;
			house_info[h][hd_heal_upgrade] = 0;
			house_info[h][hd_pickup] = CreateDynamicPickup(
				1273,
				23,
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				-1
			);
			house_info[h][hd_map_icon] = CreateDynamicMapIcon(
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				31,
				-1,
				0,
				-1,
				-1,
				100.0
			);
		}


		if(house_info[h][hd_owned] == 1)
		{
			house_info[h][hd_pickup] = CreateDynamicPickup(
				1272,
				23,
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				-1
			);
			house_info[h][hd_map_icon] = CreateDynamicMapIcon(
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				32,
				-1,
				0,
				-1,
				-1,
				100.0
			);
		}
	}


	return 1;
}


stock ShowHouseStats(playerid, targetid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	new menu_text[400];

	format(
		menu_text,
		sizeof menu_text,
		"Номер: %i\nНа счету дома: $%i\t\tАптечек: %i\nЦена: $%i\nОткрыт/закрыт: %i\nКласс: %i",
		targetid,
		house_info[targetid][hd_account],
		house_info[targetid][hd_heal_upgrade],
		house_info[targetid][hd_price],
		house_info[targetid][hd_locked],
		house_info[targetid][hd_class]
	);
	Dialog_Message(playerid, "{30C3F0}Cостояние дома", menu_text, "$");


	return 1;
}


stock UpdateHouses()
{
	for(new h = 0; h < sizeof house_info; h++)
	{
		if(house_info[h][hd_owned] == 0)
		{
			house_info[h][hd_owner_online] = 0;

			DestroyDynamicMapIcon(house_info[h][hd_map_icon]);
			DestroyDynamicPickup(house_info[h][hd_pickup]);


			house_info[h][hd_pickup] = CreateDynamicPickup(
				1273,
				23,
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2]
			);
			house_info[h][hd_map_icon] = CreateDynamicMapIcon(
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				31,
				-1,
				0,
				-1,
				-1,
				100.0
			);
		}


		if(house_info[h][hd_owned] == 1)
		{
			DestroyDynamicMapIcon(house_info[h][hd_map_icon]);
			DestroyDynamicPickup(house_info[h][hd_pickup]);


			house_info[h][hd_pickup] = CreateDynamicPickup(
				1272,
				23,
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2]
			);
			house_info[h][hd_map_icon] = CreateDynamicMapIcon(
				house_info[h][hd_entrance][0],
				house_info[h][hd_entrance][1],
				house_info[h][hd_entrance][2],
				32,
				-1,
				0,
				-1,
				-1,
				100.0
			);
		}
	}

	return 1;
}


stock IsPlayerTaxFree(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_VAGOS, F_GROVE, F_BALLAS, F_AZTECAS, F_RIFA, F_LCN, F_YAKUZA, F_RUSSIAN_MAFIA, F_BIKER:
			return 1;
	}


	if(player_info[playerid][pd_faction] == F_NONE)
	{
		if(player_info[playerid][pd_job] == JOB_NONE)
			return 1;
	}


	return 0;
}



DialogCreate:ExitBuilding(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ExitBuilding,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Выход:",
		"{FFFFFF}Выберите место, куда вы хотите выйти:",
		"Улица",
		"Гараж"
	);
}

DialogResponse:ExitBuilding(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
		return callcmd::exit(playerid, "");
	else
	{
		new house = player_info[playerid][pd_house];

		if(!IsPlayerInRangeOfPoint(playerid, 20.0, house_info[house][hd_exit][0], house_info[house][hd_exit][1], house_info[house][hd_exit][2]))
			return SendClientMessage(playerid, CGRADD, "Необходимо находиться в своём доме.");


		SetPlayerInterior(playerid, 1);
		SetPlayerPosAC(playerid, 304.3291, 2911.0247, 42.3355);
		SetPlayerVirtualWorld(playerid, house + 50);


		return 1;
	}
}


DialogCreate:HouseInteriorList(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseInteriorList,
		DIALOG_STYLE_LIST,
		"Интеръер:",
		"Деревянный\nМрамор\nДворец\nЧетыре комнаты\nБелое дерево\nЧетыре комнаты с белыми обоями\nКрасное деверо\nТри тёмные комнаты\nДве комнаты с красной кроватью\nДвухэтажный с тремя диванами\nКомната Кетти\nОдна комната GTA",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:HouseInteriorList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:HouseIntWood);

		case 1:
			Dialog_Show(playerid, Dialog:HouseIntMarble);

		case 2:
			Dialog_Show(playerid, Dialog:HouseIntPalace);

		case 3:
			Dialog_Show(playerid, Dialog:HouseIntFourRooms);

		case 4:
			Dialog_Show(playerid, Dialog:HouseIntWhiteWood);

		case 5:
			Dialog_Show(playerid, Dialog:HouseIntFourRoomsWhite);

		case 6:
			Dialog_Show(playerid, Dialog:HouseIntRedWood);

		case 7:
			Dialog_Show(playerid, Dialog:HouseIntThreeDark);

		case 8:
			Dialog_Show(playerid, Dialog:HouseIntRedBed);

		case 9:
			Dialog_Show(playerid, Dialog:HouseIntThreeSofas);

		case 10:
			Dialog_Show(playerid, Dialog:HouseIntKatie);

		case 11:
			Dialog_Show(playerid, Dialog:HouseIntOneRoom);
	}


	return 1;
}


DialogCreate:HouseIntWood(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntWood,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Деревянный стиль",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntWood(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 4;
	house_info[house][hd_exit][0] = -261.9759;
	house_info[house][hd_exit][1] = 1456.8844;
	house_info[house][hd_exit][2] = 1084.3672;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен деревянный интеръер", house);


	return 1;
}


DialogCreate:HouseIntMarble(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntMarble,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Мрамор",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntMarble(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_exit][0] = 234.1571;
	house_info[house][hd_exit][1] = 1064.9569;
	house_info[house][hd_exit][2] = 1084.2104;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntPalace(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntPalace,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Дворец",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntPalace(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 5;
	house_info[house][hd_exit][0] = 140.9131;
	house_info[house][hd_exit][1] = 1367.9713;
	house_info[house][hd_exit][2] = 1083.8621;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntFourRooms(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntFourRooms,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Четыре комнаты",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntFourRooms(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 5;
	house_info[house][hd_exit][0] = 22.7783;
	house_info[house][hd_exit][1] = 1404.9600;
	house_info[house][hd_exit][2] = 1084.4297;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntWhiteWood(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntWhiteWood,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Белое дерево",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntWhiteWood(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 10;
	house_info[house][hd_exit][0] = 23.8334;
	house_info[house][hd_exit][1] = 1340.4812;
	house_info[house][hd_exit][2] = 1084.3750;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntFourRoomsWhite(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntFourRoomsWhite,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Четыре комнаты с белыми обоями",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntFourRoomsWhite(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 4;
	house_info[house][hd_exit][0] = 261.0654;
	house_info[house][hd_exit][1] = 1284.2991;
	house_info[house][hd_exit][2] = 1080.2578;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntRedWood(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntRedWood,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Красное дерево",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntRedWood(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 2;
	house_info[house][hd_exit][0] = 491.0190;
	house_info[house][hd_exit][1] = 1399.0691;
	house_info[house][hd_exit][2] = 1080.2578;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntThreeDark(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntThreeDark,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Три тёмные комнаты",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntThreeDark(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 2;
	house_info[house][hd_exit][0] = 225.9761;
	house_info[house][hd_exit][1] = 1239.9126;
	house_info[house][hd_exit][2] = 1082.1406;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntRedBed(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntRedBed,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Красная кровать",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntRedBed(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 10;
	house_info[house][hd_exit][0] = 2261.3103;
	house_info[house][hd_exit][1] = -1136.4467;
	house_info[house][hd_exit][2] = 1050.6328;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntThreeSofas(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntThreeSofas,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Три дивана",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntThreeSofas(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 12;
	house_info[house][hd_exit][0] = 2324.5422;
	house_info[house][hd_exit][1] = -1149.0509;
	house_info[house][hd_exit][2] = 1050.7101;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntKatie(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntKatie,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кэтти",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntKatie(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 2;
	house_info[house][hd_exit][0] = 266.7121;
	house_info[house][hd_exit][1] = 304.8470;
	house_info[house][hd_exit][2] = 999.1484;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:HouseIntOneRoom(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HouseIntOneRoom,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Одна комната",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HouseIntOneRoom(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new house = strval(inputtext);

	if(isnull(inputtext))
		return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");


	house_info[house][hd_interior] = 1;
	house_info[house][hd_exit][0] = 244.0408;
	house_info[house][hd_exit][1] = 305.0399;
	house_info[house][hd_exit][2] = 999.1484;


	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер", house);


	return 1;
}


DialogCreate:ShelfSelect(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ShelfSelect,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Выберите полку:",
		"{FFFFFF}Вы купили новую одежду в свой гардероб\nТеперь выберите полку для сохранения:",
		"Первая",
		"Вторая"
	);
}

DialogResponse:ShelfSelect(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		player_info[playerid][pd_skin][0] = GetPlayerSkin(playerid);


		TogglePlayerControllable(playerid, true);
		SendClientMessage(playerid, CYELLOW, "Ваша одежда была сохранена на первой полке.");
		SetPlayerVirtualWorld(playerid, 0);


		player_info[playerid][pd_skin][2] = 1;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);


		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
			SetPlayerFacingAngle(playerid, 348.2888);
		}


		if(GetPlayerInterior(playerid) == 5)
		{
			SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
			SetPlayerFacingAngle(playerid, 101.4322);
		}


		buying_clothes[playerid] = false;
	}
	else
	{
		player_info[playerid][pd_skin][1] = GetPlayerSkin(playerid);


		TogglePlayerControllable(playerid, true);
		SendClientMessage(playerid, CYELLOW, "Ваша одежда была сохранена на второй полке.");
		SetPlayerVirtualWorld(playerid, 0);


		player_info[playerid][pd_skin][2] = 2;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][1]);


		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
			SetPlayerFacingAngle(playerid, 348.2888);
		}


		if(GetPlayerInterior(playerid) == 5)
		{
			SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
			SetPlayerFacingAngle(playerid, 101.4322);
		}


		buying_clothes[playerid] = false;
	}

	return 1;
}


DialogCreate:SellCarConfirm(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:SellCarConfirm,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Продажа автомобиля",
		"{FFFFFF}Внимание! Вы собираетесь продать своё транспортное средство.\nВы уверены, что хотите это сделать?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:SellCarConfirm(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(response)
		return callcmd::sellcarhouse(playerid, "");
	else
		callcmd::hpanel(playerid, "");


	return 1;
}


DialogCreate:SellHouseConfirm(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:SellHouseConfirm,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Продажа дома:",
		"{FFFFFF}Внимание! Вы собираетесь продать дом.\nВы уверены, что хотите продать дом?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:SellHouseConfirm(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	new house = player_info[playerid][pd_house];

	if(!response)
		return callcmd::hpanel(playerid, "");


	if(faction_bank[8] < house_info[house][hd_price])
	{
		return SendClientMessage(
			playerid,
			CGRADD,
			"В казне мерии недостаточно денег. Продать дом невозможно  в данный момент"
		);
	}


	house_info[house][hd_heal_upgrade] = 0;
	house_info[house][hd_locked] = 1;
	house_info[house][hd_owned] = 0;
	faction_bank[8] -= house_info[house][hd_price];


	RemoveVehicle(house_info[house][hd_car]);
	SetHouseCar(player_info[playerid][pd_house], NO_CAR);
	strmid(house_info[house][hd_owner], "The State", 0, strlen("The State"), 255);


	player_info[playerid][pd_bank] += house_info[house][hd_price] + house_info[house][hd_account];


	SendClientMessage(
		playerid,
		CYELLOW,
		"Вы успешно продали свой дом за $%i, деньги переведены в банк",
		house_info[house][hd_price] + house_info[house][hd_account]
	);


	house_info[house][hd_account] = 0;
	house_info[house][hd_owner_id] = NO_TARGET;


	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerPosAC(
		playerid,
		house_info[house][hd_entrance][0],
		house_info[house][hd_entrance][1],
		house_info[house][hd_entrance][2]
	);


	player_info[playerid][pd_house] = NO_HOUSE;


	UpdateHouses();


	return 1;
}


DialogResponse:TowTruck(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(!response)
		return 1;


	new house = player_info[playerid][pd_house];

	if(player_info[playerid][pd_cash] < 3000)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	foreach(new i : Player)
	{
		if(GetPlayerVehicleID(i) == house_info[house][hd_car])
			return SendClientMessage(playerid, CGRADD, "Ваша машина используется.");
	}


	if(house_info[house][hd_car] != NO_CAR)
	{
		if(is_stolen_vehicle[house_info[house][hd_car]])
			return SendClientMessage(playerid, CGRADD, "Ваша машина была угнана. Заберите её");
	}


	SaveHouseCarState(playerid);
	RemoveHouseCar(house);
	CreateHouseCar(playerid);
	GivePlayerMoneyAC(playerid, -3000);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);


	return 1;
}


DialogCreate:HomeSettings(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HomeSettings,
		DIALOG_STYLE_LIST,
		"{30C3F0}Настройки дома:",
		"- {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} дом\n- Использовать аптечку\n- Гардероб\n- Продажа\n- Сейф дома",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:HomeSettings(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(!response)
		return 1;


	new house = player_info[playerid][pd_house];

	switch(listitem)
	{
		case 0:
		{
			if(house_info[house][hd_locked] == 1)
			{
				house_info[house][hd_locked] = 0;


				GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				callcmd::hpanel(playerid, "");


				return 1;
			}


			if(house_info[house][hd_locked] == 0)
			{
				house_info[house][hd_locked] = 1;


				GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				callcmd::hpanel(playerid, "");


				return 1;
			}
		}

		case 3:
			Dialog_Show(playerid, Dialog:HomeSell);

		case 1:
		{
			callcmd::healme(playerid, "");
			callcmd::hpanel(playerid, "");
		}

		case 4:
		{
			if(house_info[house][hd_safe] == 0)
				return SendClientMessage(playerid, CGRADD, "В доме нет сейфа. Купить его можно в магазине 24/7");


			new
				safe_info[400],
				pistol_text[50],
				shotgun_text[50],
				ak_text[20],
				m4_text[20],
				mp5_text[20];

			if(house_info[house][hd_gun][0] == 24 && house_info[house][hd_gun_ammo][0] > 0)
				pistol_text = "{2BE01B}Пистолет";
			else
				pistol_text = "{F23030}Пистолет";


			if(house_info[house][hd_gun][1] == 25 && house_info[house][hd_gun_ammo][1] > 0)
				shotgun_text = "{2BE01B}Shotgun";
			else
				shotgun_text = "{F23030}Shotgun";


			if(house_info[house][hd_gun][2] == 30 && house_info[house][hd_gun_ammo][2] > 0)
				ak_text = "{2BE01B}AK - 47";
			else
				ak_text = "{F23030}AK - 47";


			if(house_info[house][hd_gun][4] == 31 && house_info[house][hd_gun_ammo][4] > 0)
				m4_text = "{2BE01B}M4";
			else
				m4_text = "{F23030}M4";


			if(house_info[house][hd_gun][3] == 29 && house_info[house][hd_gun_ammo][3] > 0)
				mp5_text = "{2BE01B}MP5";
			else
				mp5_text = "{F23030}MP5";


			format(
				safe_info,
				sizeof safe_info,
				"{EDDD2D}- Наркотики \t\t[ %i гр. ]\n- %s \t\t[ %i п. ]\n- %s \t\t[ %i п. ]\n- %s \t\t[ %i п. ]\n- %s \t\t\t[ %i п. ]\n- %s \t\t\t[ %i п. ]\n{918F76}Положить всё оружие в сейф",
				house_info[house][hd_drugs],
				pistol_text,
				house_info[house][hd_gun_ammo][0],
				shotgun_text,
				house_info[house][hd_gun_ammo][1],
				ak_text,
				house_info[house][hd_gun_ammo][2],
				m4_text,
				house_info[house][hd_gun_ammo][4],
				mp5_text,
				house_info[house][hd_gun_ammo][3]
			);
			Dialog_Open(
				playerid,
				Dialog:HomeSafe,
				DIALOG_STYLE_LIST,
				"{30C3F0}Сейф:",
				safe_info,
				BUTTON_NEXT,
				BUTTON_BACK
			);


			return 1;
		}

		case 2:
		{
			if(IsPlayerInWorkdayFaction(playerid))
			{
				if(on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, "Для начала завершите рабочий день");
			}


			if(player_info[playerid][pd_skin][1] <= 0)
				return SendClientMessage(playerid, CGRADD, "В вашей гардеробной комнате больше нет вещей.");


			if(player_info[playerid][pd_faction] == F_NONE || IsPlayerInWorkdayFaction(playerid))
			{
				SendClientMessage(playerid, -1, "Выберите вид своего персонажа:");
				SendClientMessage(
					playerid,
					0xFFFF53AA,
					"Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)"
				);
				SendClientMessage(
					playerid,
					0xFFFF53AA,
					"Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)"
				);


				teleport_grace_time[playerid] = 7;


				SetPlayerPosAC(playerid, 257.8893, -42.1294, 1002.0234);
				SetPlayerFacingAngle(playerid, 52.6419);
				SetPlayerCameraPos(playerid, 255.4695, -40.2420, 1002.0234);
				SetPlayerCameraLookAt(playerid, 257.9226, -42.1147, 1002.0234);
				SetPlayerVirtualWorld(playerid, house + 50);
				SetPlayerInterior(playerid, 14);
				ShowMenuForPlayer(wardrobe_menu, playerid);
				TogglePlayerControllable(playerid, false);
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы состоите в организации. Гардероб вам недоступен");
		}
	}


	return 1;
}


DialogResponse:HomeStats(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	callcmd::homeedit(playerid, "");


	return 1;
}


DialogResponse:HomeDrugs(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(response)
		return Dialog_Show(playerid, Dialog:HomeDrugsTake);
	else
		return Dialog_Show(playerid, Dialog:HomeDrugsPut);
}


DialogCreate:HomeDrugsTake(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HomeDrugsTake,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Взять наркотики",
		"Введите количество наркотиков, в строчку ниже:",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:HomeDrugsTake(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	new amount;

	amount = strval(inputtext);


	if(!response)
		return callcmd::hpanel(playerid, "");


	if(amount < 1 || amount > 100)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 100");


	if(house_info[player_info[playerid][pd_house]][hd_drugs] < amount)
		return SendClientMessage(playerid, CGRADD, "Нет столько наркотиков в доме.");


	if(player_info[playerid][pd_drugs] >= 1000)
		return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


	SendClientMessage(playerid, CBLUEE, "Вы взяли: %i грамм(а) наркотиков", amount);


	player_info[playerid][pd_drugs] += amount;
	house_info[player_info[playerid][pd_house]][hd_drugs] -= amount;


	return 1;
}


DialogCreate:HomeDrugsPut(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HomeDrugsPut,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Положить наркотики",
		"Введите количество наркотиков, в строчку ниже:",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:HomeDrugsPut(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	new amount;

	amount = strval(inputtext);


	if(!response)
		return callcmd::hpanel(playerid, "");


	if(amount < 1 || amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_drugs] < amount)
		return SendClientMessage(playerid, CGRADD, "У вас недостаточно наркотиков");


	if(house_info[player_info[playerid][pd_house]][hd_drugs] >= 150)
		return SendClientMessage(playerid, CGRADD, "Вы не можете положить больше.");


	SendClientMessage(playerid, CBLUEE, "Вы положили: %i грамм(а) наркотиков", amount);


	player_info[playerid][pd_drugs] -= amount;
	house_info[player_info[playerid][pd_house]][hd_drugs] += amount;


	return 1;
}


DialogResponse:HomeSafe(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	new string[160];

	if(!response)
		return callcmd::hpanel(playerid, "");


	new house = player_info[playerid][pd_house];

	switch(listitem)
	{
		case 0:
		{
			format(
				string,
				sizeof string,
				"{FFFFFF}Наркотиков в доме: %i гр.\n\nВы хотите взять или положить наркотики?",
				house_info[house][hd_drugs]
			);
			Dialog_Open(
				playerid,
				Dialog:HomeDrugs,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Наркотики:",
				string,
				"Взять",
				"Положить"
			);

			return 1;
		}

		case 1:
		{
			if(house_info[house][hd_gun][0] == 0)
				return SendClientMessage(playerid, CGRADD, "В вашем доме нет пистолетов");


			GivePlayerWeaponAC(playerid, house_info[house][hd_gun][0], house_info[house][hd_gun_ammo][0]);


			house_info[house][hd_gun][0] = 0;
			house_info[house][hd_gun_ammo][0] = 0;


			callcmd::hpanel(playerid, "");
		}

		case 2:
		{
			if(house_info[house][hd_gun][1] == 0)
				return SendClientMessage(playerid, CGRADD, "В вашем доме нет дробовиков");


			GivePlayerWeaponAC(playerid, house_info[house][hd_gun][1], house_info[house][hd_gun_ammo][1]);


			house_info[house][hd_gun][1] = 0;
			house_info[house][hd_gun_ammo][1] = 0;


			callcmd::hpanel(playerid, "");
		}

		case 3:
		{
			if(house_info[house][hd_gun][2] == 0)
				return SendClientMessage(playerid, CGRADD, "В вашем доме нет AK47");


			GivePlayerWeaponAC(playerid, house_info[house][hd_gun][2], house_info[house][hd_gun_ammo][2]);


			house_info[house][hd_gun][2] = 0;
			house_info[house][hd_gun_ammo][2] = 0;


			callcmd::hpanel(playerid, "");
		}

		case 4:
		{
			if(house_info[house][hd_gun][4] == 0)
				return SendClientMessage(playerid, CGRADD, "В вашем доме нет M4");


			GivePlayerWeaponAC(playerid, house_info[house][hd_gun][4], house_info[house][hd_gun_ammo][4]);


			house_info[house][hd_gun][4] = 0;
			house_info[house][hd_gun_ammo][4] = 0;


			callcmd::hpanel(playerid, "");
		}

		case 5:
		{
			if(house_info[house][hd_gun][3] == 0)
				return SendClientMessage(playerid, CGRADD, "В вашем доме нет MP5");


			GivePlayerWeaponAC(playerid, house_info[house][hd_gun][3], house_info[house][hd_gun_ammo][3]);


			house_info[house][hd_gun][3] = 0;
			house_info[house][hd_gun_ammo][3] = 0;


			callcmd::hpanel(playerid, "");
		}

		case 6:
		{
			new weapon_data[8];

			GetPlayerWeaponData(playerid, WEAPON_SLOT:2, WEAPON:weapon_data[0], weapon_data[1]);
			GetPlayerWeaponData(playerid, WEAPON_SLOT:3, WEAPON:weapon_data[2], weapon_data[3]);
			GetPlayerWeaponData(playerid, WEAPON_SLOT:5, WEAPON:weapon_data[4], weapon_data[5]);
			GetPlayerWeaponData(playerid, WEAPON_SLOT:4, WEAPON:weapon_data[6], weapon_data[7]);

			if(weapon_data[0] != 0)
			{
				house_info[house][hd_gun][0] = weapon_data[0];
				house_info[house][hd_gun_ammo][0] += weapon_data[1];


				SendClientMessage(playerid, CBLUEE, "Вы положили пистолет в сейф");
			}


			if(weapon_data[2] == 25)
			{
				house_info[house][hd_gun][1] = weapon_data[2];
				house_info[house][hd_gun_ammo][1] += weapon_data[3];


				SendClientMessage(playerid, CBLUEE, "Вы положили дробовик в сейф");
			}


			if(weapon_data[4] == 30)
			{
				house_info[house][hd_gun][2] = weapon_data[4];
				house_info[house][hd_gun_ammo][2] += weapon_data[5];


				SendClientMessage(playerid, CBLUEE, "Вы положили AK47 в сейф");
			}


			if(weapon_data[4] == 31)
			{
				house_info[house][hd_gun][4] = weapon_data[4];
				house_info[house][hd_gun_ammo][4] += weapon_data[5];


				SendClientMessage(playerid, CBLUEE, "Вы положили M4 в сейф");
			}


			if(weapon_data[6] == 29)
			{
				house_info[house][hd_gun][3] = weapon_data[6];
				house_info[house][hd_gun_ammo][3] += weapon_data[7];


				SendClientMessage(playerid, CBLUEE, "Вы положили MP5 в сейф");
			}


			ResetPlayerWeaponsAC(playerid);
			callcmd::hpanel(playerid, "");
		}
	}


	return 1;
}


DialogCreate:HomeSell(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HomeSell,
		DIALOG_STYLE_LIST,
		"{30C3F0}Продажа:",
		"- Продать дом\n- Продать транспорт",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:HomeSell(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::hpanel(playerid, "");


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:SellHouseConfirm);

		case 1:
		{
			if(player_info[playerid][pd_house] == NO_HOUSE)
				return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


			if(player_info[playerid][pd_car][0] == 462)
				return SendClientMessage(playerid, CGRADD, "Вы не можете продать мопед");


			Dialog_Show(playerid, Dialog:SellCarConfirm);
		}
	}


	return 1;
}


DialogResponse:HomeAccount(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(!response)
		return callcmd::atm(playerid, "");


	new property = player_info[playerid][pd_house];

	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:HomeAccount,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Домашний счёт:",
			"Введите сумму, которую вы хотите положить на счёт дома",
			"Перевести",
			BUTTON_BACK
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 23300)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 23300");


	if(house_info[property][hd_account] >= 23300)
		return SendClientMessage(playerid, CGRADD, "Ваш баланс более 23300$, платёж невозможен.");


	if(player_info[playerid][pd_bank] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


	player_info[playerid][pd_bank] -= amount;
	house_info[property][hd_account] += amount;

	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы внесли на счёт вашего дома $%i. Домашний счёт: $%i",
		amount,
		house_info[property][hd_account]
	);


	return 1;
}


DialogResponse:HomeAccountDeposit(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У вас нет дома.");


	if(!response)
		return 1;


	new
		property = player_info[playerid][pd_house],
		sum;

	switch(house_info[property][hd_class])
	{
		case 0:
			sum = 50;

		case 1:
			sum = 100;

		case 2:
			sum = 150;

		case 3:
			sum = 100;

		case 4:
			sum = 50;
	}


	switch(listitem)
	{
		case 0:
		{
			Dialog_Open(
				playerid,
				Dialog:HomeAccount,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Домашний счёт:",
				"Введите сумму, которую вы хотите положить на счёт дома:",
				"Перевести",
				BUTTON_CANCEL
			);
		}

		case 2:
		{
			if(player_info[playerid][pd_bank] < 5 * sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= 5 * sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= 5 * sum;
			house_info[property][hd_account] += 5 * sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на 5 часов.");
		}

		case 1:
		{
			if(player_info[playerid][pd_bank] < sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= sum;
			house_info[property][hd_account] += sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на час.");
		}

		case 3:
		{
			if(player_info[playerid][pd_bank] < 24 * sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= 24 * sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= 24 * sum;
			house_info[property][hd_account] += 24 * sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на сутки.");
		}

		case 4:
		{
			if(player_info[playerid][pd_bank] < 72 * sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= 72 * sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= 72 * sum;
			house_info[property][hd_account] += 72 * sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на 3 суток.");
		}

		case 5:
		{
			if(player_info[playerid][pd_bank] < 168 * sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= 168 * sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= 168 * sum;
			house_info[property][hd_account] += 168 * sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на неделю.");
		}

		case 6:
		{
			if(player_info[playerid][pd_bank] < 672 * sum)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


			if(house_info[property][hd_account] >= 672 * sum)
				return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");


			player_info[playerid][pd_bank] -= 672 * sum;
			house_info[property][hd_account] += 672 * sum;


			SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на месяц.");
		}
	}


	return 1;
}


DialogResponse:HouseForSale(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		house_pickup_delay[playerid] = gettime() + 3;

		return 1;
	}


	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");


	if(player_info[playerid][pd_warns] >= 1)
	{
		SendClientMessage(playerid, CORANGE, "На ваш аккаунт наложены ограничения.");
		SendClientMessage(
			playerid,
			CORANGE,
			"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт"
		);

		return 1;
	}


	if(player_info[playerid][pd_house_refund] > 0)
		return SendClientMessage(playerid, CGRADD, "Заберите деньги за ваш предыдущий дом в банке.");


	new
		Float:old_x,
		Float:old_y,
		Float:old_z;

	GetPlayerPos(playerid, old_x, old_y, old_z);


	for(new h = 0; h < sizeof house_info; h++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 2.0, house_info[h][hd_entrance][0], house_info[h][hd_entrance][1], house_info[h][hd_entrance][2]))
			continue;


		if(house_info[h][hd_owned] != 0)
			continue;


		if(player_info[playerid][pd_house] != NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, "У вас уже есть дом, продайте его для покупки нового.");


		if(player_info[playerid][pd_bank] < house_info[h][hd_price])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);


		player_info[playerid][pd_house] = h;
		player_info[playerid][pd_hotel_room] = 0;
		house_info[h][hd_owned] = 1;
		house_info[h][hd_heal_upgrade] = 0;
		house_info[h][hd_account] = 0;
		house_info[h][hd_safe] = 0;

		strmid(house_info[h][hd_owner], PlayerName(playerid), 0, strlen(PlayerName(playerid)), 255);


		player_info[playerid][pd_bank] -= house_info[h][hd_price];
		faction_bank[8] += house_info[h][hd_price];


		SetPlayerInterior(playerid, house_info[h][hd_interior]);
		SetPlayerPosAC(playerid, house_info[h][hd_exit][0], house_info[h][hd_exit][1], house_info[h][hd_exit][2]);
		SetPlayerVirtualWorld(playerid, h + 50);

		new text[30];

		switch(house_info[h][hd_class])
		{
			case 0, 4:
				text = "50";

			case 1, 3:
				text = "100";

			case 2:
				text = "150";
		}


		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);


		house_info[h][hd_owner_id] = playerid;


		SendClientMessage(playerid, -1, "Поздравляем с покупкой дома!");
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Внимание! Теперь каждый час со счёта вашего дома будут снимать коммунальные платежи в размере %s$",
			text
		);
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Если на счету менее -2000$, вас выселят. Выселение происходит и во время оффлайн статуса"
		);
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Пополнить домашний счёт можно через банкомат (( Помощь: /menu » Команды сервера » Дом ))"
		);
		SendClientMessage(playerid, -1, "Меню управления домом: /home");


		house_info[player_info[playerid][pd_house]][hd_owner_online] = 1;


		if(player_info[playerid][pd_car][0] == 0)
			player_info[playerid][pd_car][0] = 462;


		new house = player_info[playerid][pd_house];

		SetHouseCar(
			house,
			AddStaticVehicleEx(
				player_info[playerid][pd_car][0],
				300.0169,
				2917.0835,
				41.2269,
				89.9105,
				player_info[playerid][pd_car_tuning][13],
				player_info[playerid][pd_car_tuning][14],
				18000
			)
		);
		LockCar(house_info[house][hd_car]);
		RepairHouseCar(house_info[house][hd_car]);


		is_house_vehicle[house_info[house][hd_car]] = true;


		LinkVehicleToInterior(house_info[house][hd_car], 1);
		SetVehicleVirtualWorld(house_info[house][hd_car], house + 50);
		UpdateHouses();


		return 1;
	}


	return 1;
}


DialogResponse:HouseOccupied(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		house_pickup_delay[playerid] = gettime() + 3;

		return 1;
	}


	for(new i = 0; i < sizeof house_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, house_info[i][hd_entrance][0], house_info[i][hd_entrance][1], house_info[i][hd_entrance][2]))
		{
			if(player_info[playerid][pd_house] == i || house_info[i][hd_locked] == 0)
			{
				SetPlayerInterior(playerid, house_info[i][hd_interior]);
				SetPlayerVirtualWorld(playerid, i + 50);
				SetPlayerPosAC(
					playerid,
					house_info[i][hd_exit][0],
					house_info[i][hd_exit][1],
					house_info[i][hd_exit][2]
				);

				return 1;
			}
			else
				return GameTextForPlayer(playerid, "~w~House ~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}


	return 1;
}



CMD:open(playerid, const params[])
{
	new property = player_info[playerid][pd_house];

	if(property != NO_HOUSE && strcmp(PlayerName(playerid), house_info[player_info[playerid][pd_house]][hd_owner], true) == 0)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, house_info[property][hd_entrance][0], house_info[property][hd_entrance][1], house_info[property][hd_entrance][2]))
		{
			if(house_info[property][hd_locked] == 1)
			{
				house_info[property][hd_locked] = 0;


				GameTextForPlayer(playerid, "~w~House ~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}


			if(house_info[property][hd_locked] == 0)
			{
				house_info[property][hd_locked] = 1;


				GameTextForPlayer(playerid, "~w~House ~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


				return 1;
			}
		}
		else
			return SendClientMessage(playerid, CGRADD, "Вы не у своего дома.");
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);

	return 1;
}


alias:hpanel("hm", "home")
CMD:hpanel(playerid, const params[])
{
	new
		string[650],
		property = player_info[playerid][pd_house];

	if(property == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	if(GetPlayerInterior(playerid) == 0)
	{
		SendClientMessage(playerid, -1, "Ваш дом отмечен на карте красной меткой");


		checkpoint_active[playerid] = true;


		SetPlayerCP(
			playerid,
			house_info[property][hd_entrance][0],
			house_info[property][hd_entrance][1],
			house_info[property][hd_entrance][2],
			5
		);


		return 1;
	}


	if(!IsPlayerInRangeOfPoint(playerid, 20.0, house_info[property][hd_exit][0], house_info[property][hd_exit][1], house_info[property][hd_exit][2]))
		return SendClientMessage(playerid, CGRADD, "Необходимо находиться в своём доме.");


	new
		house_class[3],
		lock_text[30],
		safe_text[30];

	switch(house_info[property][hd_class])
	{
		case 0:
			house_class = "N";

		case 1:
			house_class = "D";

		case 2:
			house_class = "C";

		case 3:
			house_class = "B";

		default:
			house_class = "A";
	}


	if(house_info[property][hd_locked] == 1)
		lock_text = "{F52222}Закрыт";
	else
		lock_text = "{13F022}Открыт";


	if(house_info[property][hd_safe] == 0)
		safe_text = "{F52222}Нет";
	else
		safe_text = "{13F022}Есть";


	format(
		string,
		sizeof string,
		"{FFFFFF}- Гос. цена: {DEFF05}$%i\n{FFFFFF}- Номер: {DEFF05}%i\n{FFFFFF}- Жилец: {1BF51B}%s\n{FFFFFF}- Класс: {DEFF05}%s\n{FFFFFF}- Состояние: %s\n{FFFFFF}- Аптечки: {DEFF05}%i ш\n{FFFFFF}- Домашний счёт: {DEFF05}$%i\n{FFFFFF}- Машина: {DEFF05}%s\n{FFFFFF}- Наркотики: {DEFF05}%i гр.\n\n{47AEED}Улучшения:\n{FFFFFF}- Гардероб: Есть\n- Сейф: %s\n\n{26F026}Нажмите 'Изменить', чтобы войти в настройки дома",
		house_info[property][hd_price],
		property,
		house_info[property][hd_owner],
		house_class,
		lock_text,
		house_info[property][hd_heal_upgrade],
		house_info[property][hd_account],
		vehicle_names[GetVehicleModel(house_info[property][hd_car]) - 400],
		house_info[property][hd_drugs],
		safe_text
	);
	Dialog_Open(
		playerid,
		Dialog:HomeStats,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Статистика дома:",
		string,
		"Изменить",
		BUTTON_CANCEL
	);


	return 1;
}


CMD:homeedit(playerid, const params[])
{
	new property = player_info[playerid][pd_house];

	if(property == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	if(!IsPlayerInRangeOfPoint(playerid, 20.0, house_info[property][hd_exit][0], house_info[property][hd_exit][1], house_info[property][hd_exit][2]))
		return SendClientMessage(playerid, CGRADD, "Необходимо находиться в своём доме.");


	Dialog_Show(playerid, Dialog:HomeSettings);


	return 1;
}


CMD:healme(playerid, const params[])
{
	new
		string[160],
		Float:health;

	GetPlayerHealth(playerid, health);

	if(health >= 100)
		return SendClientMessage(playerid, CGRADD, "Вы не нуждаетесь в лечение");


	for(new i = 0; i < sizeof house_info; i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 50.0, house_info[i][hd_exit][0], house_info[i][hd_exit][1], house_info[i][hd_exit][2]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != i + 50)
			continue;


		if(medkit_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Использовать аптечку можно раз в 5 минут");


		if(house_info[i][hd_heal_upgrade] < 1)
			return SendClientMessage(playerid, CGRADD, "В данном доме нет аптечек");


		SetPlayerChatBubble(playerid, "использовал(а) аптечку", CPURPLE, 30.0, 10000);
		format(string, sizeof string, "%s использовал(а) аптечку", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SendClientMessage(playerid, -1, "Вы были вылечены до 100 процентов");


		house_info[i][hd_heal_upgrade] -= 1;


		SetPlayerHealthAC(playerid, 100.0);
		SendClientMessage(playerid, CBLUEE, "Осталось %i аптечек", house_info[i][hd_heal_upgrade]);


		medkit_delay[playerid] = gettime() + 300;


		return 1;
	}


	return 1;
}


CMD:moveout(playerid, const params[])
{
	if(player_info[playerid][pd_faction] != F_GOVERNMENT)
		return SendClientMessage(playerid, CGRADD, "Вы не сотрудник мэрии");


	if(player_info[playerid][pd_rank] != 5)
		return SendClientMessage(playerid, CGRADD, "Вы не член ФССП");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	for(new h = 0; h < sizeof house_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 8.0, house_info[h][hd_entrance][0], house_info[h][hd_entrance][1], house_info[h][hd_entrance][2]))
		{
			if(house_info[h][hd_owned] == 0)
				return SendClientMessage(playerid, CGRADD, "Дом выставлен на продажу");


			if(house_info[h][hd_owner_online] == 1)
				return SendClientMessage(playerid, CGRADD, "Владелец дома в сети. Выселение невозможно");


			if(house_info[h][hd_account] > -2000)
				return SendClientMessage(playerid, CGRADD, "Выселение возможно при задолжности в -2000$.");


			SendClientMessage(playerid, CGREEN, "Вы выселили должника и заработали $1000 к своей зарплате.");


			player_info[playerid][pd_paycheck] += 400;

			new house_cash = house_info[h][hd_price] - house_info[h][hd_account];

			if(Account_Exists(house_info[h][hd_owner]))
			{
				new account = Account_Open(house_info[h][hd_owner]);

				Account_SetInt(account, "house", NO_HOUSE);
				Account_SetInt(account, "house_refund", house_cash);
				Account_Close(account);
			}


			house_info[h][hd_heal_upgrade] = 0;
			house_info[h][hd_locked] = 1;
			house_info[h][hd_owned] = 0;
			house_info[h][hd_owner_online] = 0;

			strmid(house_info[h][hd_owner], "The State", 0, strlen("The State"), 255);
			UpdateHouses();


			return 1;
		}
	}


	return 1;
}


CMD:robhouse(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_rob_cooldown] > gettime())
		return SendClientMessage(playerid, CGRADD, "Грабить можно раз в 30 минут");


	new in_gang_zone = IsPlayerInGangTerritory(playerid);

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
		{
			for(new h = 0; h < sizeof house_info; h++)
			{
				if(IsPlayerInRangeOfPoint(playerid, 8.0, house_info[h][hd_entrance][0], house_info[h][hd_entrance][1], house_info[h][hd_entrance][2]))
				{
					if(house_info[h][hd_robbed] == 1)
						return SendClientMessage(playerid, CGRADD, "Этот дом уже грабили в этом часу");


					if(house_info[h][hd_owned] == 0)
						return SendClientMessage(playerid, CGRADD, "Дом на продаже");


					if(house_info[h][hd_owner_online] == 0)
						return SendClientMessage(playerid, CGRADD, "Владелец дома не в сети");


					if(h == player_info[playerid][pd_house])
						return SendClientMessage(playerid, CGRADD, "Вы не можете ограбить собственный дом.");


					if(house_info[h][hd_account] < 500)
						return SendClientMessage(playerid, CGRADD, "В доме нечего уже грабить.");


					if(player_info[playerid][pd_faction] == player_info[house_info[h][hd_owner_id]][pd_faction])
						return SendClientMessage(playerid, CGRADD, "Нельзя ограбить члена своей банды.");


					if(player_info[playerid][pd_wanted_level] < 6)
						player_info[playerid][pd_wanted_level] += 3;


					AddPlayerCrime(playerid, "Неизвестный", "Ограбление дома");
					GivePlayerMoneyAC(playerid, 500);


					player_info[playerid][pd_rob_cooldown] = gettime() + 1800;
					house_info[h][hd_robbed] = 1;

					SendClientMessage(
						house_info[h][hd_owner_id],
						CREDD,
						"Внимание! Ваш дом был ограблен, деньги спишутся за ремонт во время зп"
					);
					GivePlayerRankPoint(playerid);


					return 1;
				}
			}
		}
	}


	return 1;
}


CMD:fixcar(playerid, const params[])
{
	new string[256];

	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 300.0169, 2917.0835, 41.2269))
		return SendClientMessage(playerid, CGRADD, "Вы не в гараже");


	new text[30];

	if(house_info[player_info[playerid][pd_house]][hd_car] != NO_CAR && is_stolen_vehicle[house_info[player_info[playerid][pd_house]][hd_car]])
		text = "{FF0000}Угнана";
	else
		text = "{C8FF00}Не угнана";


	format(
		string,
		sizeof string,
		"{FFFFFF}Желаете отбуксировать машину к дому?\nЦена: {11F511}3000$\n{FFFFFF}Статус: %s",
		text
	);
	Dialog_Open(playerid, Dialog:TowTruck, DIALOG_STYLE_MSGBOX, "Буксир:", string, BUTTON_YES, BUTTON_NO);


	return 1;
}


CMD:showcarpass(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");


	new house = player_info[playerid][pd_house];

	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	if(GetPlayerVehicleID(playerid) != house_info[house][hd_car])
		return SendClientMessage(playerid, CGRADD, "Вы не в своей машине");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /showcarpass [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, "Данный игрок не рядом.");


	SendClientMessage(target_id, CTWHITE, "Документы на машину:");
	SendClientMessage(
		target_id,
		0xC0E1EEFF,
		"Модель: %s",
		vehicle_names[GetVehicleModel(GetPlayerVehicleID(playerid)) - 400]
	);
	SendClientMessage(target_id, 0xC0E1EEFF, "Владелец: %s", house_info[house][hd_owner]);
	SendClientMessage(target_id, 0xC0E1EEFF, "Состояние: %i процентов", player_info[playerid][pd_car_condition]);
	format(
		string,
		sizeof string,
		"%s достал(a) документы и показал(a) их %s",
		PlayerName(playerid),
		PlayerName(target_id)
	);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:carpass(playerid, const params[])
{
	new string[160];

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	new house = player_info[playerid][pd_house];

	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(player_info[playerid][pd_car_condition] > 100)
		player_info[playerid][pd_car_condition] = 100;


	if(GetPlayerVehicleID(playerid) != house_info[house][hd_car])
		return SendClientMessage(playerid, CGRADD, "Вы не в своей машине");


	SendClientMessage(playerid, CTWHITE, "Документы на машину:");
	SendClientMessage(
		playerid,
		0xC0E1EEFF,
		"Модель: %s",
		vehicle_names[GetVehicleModel(GetPlayerVehicleID(playerid)) - 400]
	);
	SendClientMessage(playerid, 0xC0E1EEFF, "Владелец: %s", house_info[house][hd_owner]);
	SendClientMessage(playerid, 0xC0E1EEFF, "Состояние: %i процентов", player_info[playerid][pd_car_condition]);
	SetPlayerChatBubble(playerid, "достал(a) документы из бардачка", CPURPLE, 20.0, 10000);
	format(string, sizeof string, "%s достал(a) документы из бардачка", PlayerName(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:sellcarhouse(playerid, const params[])
{
	new car_model = player_info[playerid][pd_car][0];

	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	if(player_info[playerid][pd_car][0] == 462)
		return SendClientMessage(playerid, CGRADD, "Вы не можете продать мопед");


	if(car_model == 462)
		return SendClientMessage(playerid, CGRADD, "Вы не можете продать мопед");


	new bank = player_info[playerid][pd_bank];

	switch(player_info[playerid][pd_car][0])
	{
		case 400:
			player_info[playerid][pd_bank] += 65000;

		case 404:
			player_info[playerid][pd_bank] += 50000;

		case 436:
			player_info[playerid][pd_bank] += 50000;

		case 439:
			player_info[playerid][pd_bank] += 75000;

		case 458:
			player_info[playerid][pd_bank] += 60000;

		case 466:
			player_info[playerid][pd_bank] += 55000;

		case 475:
			player_info[playerid][pd_bank] += 95000;

		case 478:
			player_info[playerid][pd_bank] += 50000;

		case 479:
			player_info[playerid][pd_bank] += 55000;

		case 492:
			player_info[playerid][pd_bank] += 70000;

		case 516:
			player_info[playerid][pd_bank] += 70000;

		case 517:
			player_info[playerid][pd_bank] += 75000;

		case 518:
			player_info[playerid][pd_bank] += 85000;

		case 526:
			player_info[playerid][pd_bank] += 55000;

		case 527:
			player_info[playerid][pd_bank] += 50000;

		case 542:
			player_info[playerid][pd_bank] += 60000;

		case 543:
			player_info[playerid][pd_bank] += 50000;

		case 546:
			player_info[playerid][pd_bank] += 70000;

		case 547:
			player_info[playerid][pd_bank] += 55000;

		case 549:
			player_info[playerid][pd_bank] += 60000;

		case 567:
			player_info[playerid][pd_bank] += 100000;

		case 419:
			player_info[playerid][pd_bank] += 400000;

		case 421:
			player_info[playerid][pd_bank] += 415000;

		case 445:
			player_info[playerid][pd_bank] += 405000;

		case 489:
			player_info[playerid][pd_bank] += 440000;

		case 491:
			player_info[playerid][pd_bank] += 400000;

		case 533:
			player_info[playerid][pd_bank] += 410000;

		case 534:
			player_info[playerid][pd_bank] += 360000;

		case 554:
			player_info[playerid][pd_bank] += 420000;

		case 555:
			player_info[playerid][pd_bank] += 500000;

		case 561:
			player_info[playerid][pd_bank] += 405000;

		case 579:
			player_info[playerid][pd_bank] += 465000;

		case 580:
			player_info[playerid][pd_bank] += 500000;

		case 589:
			player_info[playerid][pd_bank] += 350000;

		case 603:
			player_info[playerid][pd_bank] += 400000;

		case 418:
			player_info[playerid][pd_bank] += 350000;

		case 461:
			player_info[playerid][pd_bank] += 500000;

		case 581:
			player_info[playerid][pd_bank] += 500000;

		case 586:
			player_info[playerid][pd_bank] += 400000;

		case 401:
			player_info[playerid][pd_bank] += 170000;

		case 405:
			player_info[playerid][pd_bank] += 200000;

		case 412:
			player_info[playerid][pd_bank] += 175000;

		case 422:
			player_info[playerid][pd_bank] += 155000;

		case 426:
			player_info[playerid][pd_bank] += 210000;

		case 467:
			player_info[playerid][pd_bank] += 185000;

		case 474:
			player_info[playerid][pd_bank] += 185000;

		case 496:
			player_info[playerid][pd_bank] += 240000;

		case 507:
			player_info[playerid][pd_bank] += 225000;

		case 529:
			player_info[playerid][pd_bank] += 220000;

		case 536:
			player_info[playerid][pd_bank] += 200000;

		case 540:
			player_info[playerid][pd_bank] += 165000;

		case 550:
			player_info[playerid][pd_bank] += 240000;

		case 551:
			player_info[playerid][pd_bank] += 240000;

		case 566:
			player_info[playerid][pd_bank] += 175000;

		case 575:
			player_info[playerid][pd_bank] += 230000;

		case 576:
			player_info[playerid][pd_bank] += 175000;

		case 585:
			player_info[playerid][pd_bank] += 175000;

		case 600:
			player_info[playerid][pd_bank] += 210000;

		case 402:
			player_info[playerid][pd_bank] += 2400000;

		case 411:
			player_info[playerid][pd_bank] += 3000000;

		case 415:
			player_info[playerid][pd_bank] += 2800000;

		case 429:
			player_info[playerid][pd_bank] += 2700000;

		case 451:
			player_info[playerid][pd_bank] += 3000000;

		case 506:
			player_info[playerid][pd_bank] += 2550000;

		case 541:
			player_info[playerid][pd_bank] += 3000000;

		case 522:
			player_info[playerid][pd_bank] += 2300000;

		case 434:
			player_info[playerid][pd_bank] += 2400000;

		case 477:
			player_info[playerid][pd_bank] += 950000;

		case 480:
			player_info[playerid][pd_bank] += 1200000;

		case 535:
			player_info[playerid][pd_bank] += 1000000;

		case 545:
			player_info[playerid][pd_bank] += 950000;

		case 558:
			player_info[playerid][pd_bank] += 1050000;

		case 559:
			player_info[playerid][pd_bank] += 1100000;

		case 560:
			player_info[playerid][pd_bank] += 1125000;

		case 562:
			player_info[playerid][pd_bank] += 1100000;

		case 565:
			player_info[playerid][pd_bank] += 1050000;

		case 587:
			player_info[playerid][pd_bank] += 1050000;

		case 602:
			player_info[playerid][pd_bank] += 1000000;

		case 521:
			player_info[playerid][pd_bank] += 950000;

		case 463:
			player_info[playerid][pd_bank] += 1000000;

		case 468:
			player_info[playerid][pd_bank] += 950000;

		default:
			player_info[playerid][pd_bank] += 0;
	}


	SendClientMessage(
		playerid,
		CYELLOW,
		"Вы продали транспортное средство за $%i, деньги переведены в банк",
		player_info[playerid][pd_bank] - bank
	);
	ShowMoneyChange(playerid, player_info[playerid][pd_bank] - bank);

	new house = player_info[playerid][pd_house];

	ResetPlayerCarTuning(playerid);
	ResetPlayerCarDamage(playerid);


	player_info[playerid][pd_car][0] = 462;


	RemoveHouseCar(house);
	CreateHouseCar(playerid);


	return 1;
}


CMD:changehouse(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /changehouse [ID] [Цена]");


	if(amount < 50000 || amount > 25000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 50000 - 25000000");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(player_info[target_id][pd_house] == NO_HOUSE)
	{
		SendClientMessage(playerid, CGRADD, "У игрока нет дома");

		return 1;
	}


	SendClientMessage(playerid, CBLUEE, "Вы предложили %s купить ваш дом за $%i", PlayerName(target_id), amount);
	SendClientMessage(
		target_id,
		CBLUEE,
		"%s предлагает вам купить его дом за $%i. Гос. цена: $%i",
		PlayerName(playerid),
		amount,
		house_info[player_info[playerid][pd_house]][hd_price]
	);
	SendClientMessage(target_id, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(string, sizeof string, "%s предложил(а) %s обменяться домами", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	house_offer[target_id] = playerid;
	house_offer_price[target_id] = amount;
	offer_type[target_id] = 5;


	return 1;
}


CMD:changecar(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");


	if(player_info[playerid][pd_car][0] == 462)
		return SendClientMessage(playerid, CGRADD, "Вы не можете обменять свой мопед.");


	if(player_info[playerid][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /changecar [ID] [Цена]");


	if(amount < 1000 || amount > 6000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1000 - 6000000");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_house] == NO_HOUSE)
		return SendClientMessage(playerid, CGRADD, "У данного игрока нет дома");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	SendClientMessage(playerid, CBLUEE, "Вы предложили %s обменяться машинами за $%i", PlayerName(target_id), amount);
	SendClientMessage(
		playerid,
		0xC0E1EEFF,
		"- Информация о машине %s: Название %s, Состояние: %i процентов",
		PlayerName(target_id),
		vehicle_names[player_info[target_id][pd_car][0] - 400],
		player_info[target_id][pd_car_condition]
	);
	SendClientMessage(target_id, CBLUEE, "%s предлагает вам обменяться машинами за $%i", PlayerName(playerid), amount);
	SendClientMessage(
		target_id,
		0xC0E1EEFF,
		"- Информация о машине %s: Название: %s, Состояние: %i процентов",
		PlayerName(playerid),
		vehicle_names[player_info[playerid][pd_car][0] - 400],
		player_info[playerid][pd_car_condition]
	);
	SendClientMessage(target_id, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(
		string,
		sizeof string,
		"%s предложил(а) обменяться машинами %s'у",
		PlayerName(playerid),
		PlayerName(target_id)
	);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	car_offer[target_id] = playerid;
	car_offer_price[target_id] = amount;
	offer_type[target_id] = 4;


	return 1;
}
