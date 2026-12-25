#if defined _srl_faction_gangzones_included
	#endinput
#endif
#define _srl_faction_gangzones_included

forward CaptureTimer();

forward GangZoneTimer();

new war_attacker_count;
new war_defender_count;
new bool:gang_war_active = false;
new flashing_zone[20];
new bool:is_capturing_zone[19] = false;

new Float:default_gang_zones[86][4] =
{
	{
		1755.295166, -2176.507812, 1885.295166,
		-2036.507812
	},
	{
		1885.295166, -2176.507812, 2015.295166,
		-2036.507812
	},
	{
		2015.295166, -2176.507812, 2145.295166,
		-2036.507812
	},
	{
		2145.295166, -2176.507812, 2275.295166,
		-2036.507812
	},
	{
		2275.295166, -2176.507812, 2405.295166,
		-2036.507812
	},
	{
		2405.295166, -2176.507812, 2535.295166,
		-2036.507812
	},
	{
		2535.295166, -2176.507812, 2665.295166,
		-2036.507812
	},
	{
		2665.295166, -2176.507812, 2795.295166,
		-2036.507812
	},
	{
		2795.295166, -2176.507812, 2925.295166,
		-2036.507812
	},
	{
		1625.295166, -2036.507812, 1755.295166,
		-1896.507812
	},
	{
		1755.295166, -2036.507812, 1885.295166,
		-1896.507812
	},
	{
		1885.295166, -2036.507812, 2015.295166,
		-1896.507812
	},
	{
		2015.295166, -2036.507812, 2145.295166,
		-1896.507812
	},
	{
		2145.295166, -2036.507812, 2275.295166,
		-1896.507812
	},
	{
		2275.295166, -2036.507812, 2405.295166,
		-1896.507812
	},
	{
		2405.295166, -2036.507812, 2535.295166,
		-1896.507812
	},
	{
		2535.295166, -2036.507812, 2665.295166,
		-1896.507812
	},
	{
		2665.295166, -2036.507812, 2795.295166,
		-1896.507812
	},
	{
		2795.295166, -2036.507812, 2925.295166,
		-1896.507812
	},
	{
		1625.295166, -1896.507812, 1755.295166,
		-1756.507812
	},
	{
		1755.295166, -1896.507812, 1885.295166,
		-1756.507812
	},
	{
		1885.295166, -1896.507812, 2015.295166,
		-1756.507812
	},
	{
		2015.295166, -1896.507812, 2145.295166,
		-1756.507812
	},
	{
		2275.295166, -1896.507812, 2405.295166,
		-1756.507812
	},
	{
		2405.295166, -1896.507812, 2535.295166,
		-1756.507812
	},
	{
		2535.295166, -1896.507812, 2665.295166,
		-1756.507812
	},
	{
		2665.295166, -1896.507812, 2795.295166,
		-1756.507812
	},
	{
		2795.295166, -1896.507812, 2925.295166,
		-1756.507812
	},
	{
		1625.295166, -1756.507812, 1755.295166,
		-1616.507812
	},
	{
		1755.295166, -1756.507812, 1885.295166,
		-1616.507812
	},
	{
		1885.295166, -1756.507812, 2015.295166,
		-1616.507812
	},
	{
		2015.295166, -1756.507812, 2145.295166,
		-1616.507812
	},
	{
		2145.295166, -1756.507812, 2275.295166,
		-1616.507812
	},
	{
		2275.295166, -1756.507812, 2405.295166,
		-1616.507812
	},
	{
		2535.295166, -1756.507812, 2665.295166,
		-1616.507812
	},
	{
		2665.295166, -1756.507812, 2795.295166,
		-1616.507812
	},
	{
		2795.295166, -1756.507812, 2925.295166,
		-1616.507812
	},
	{
		1625.295166, -1616.507812, 1755.295166,
		-1476.507812
	},
	{
		1755.295166, -1616.507812, 1885.295166,
		-1476.507812
	},
	{
		1885.295166, -1616.507812, 2015.295166,
		-1476.507812
	},
	{
		2015.295166, -1616.507812, 2145.295166,
		-1476.507812
	},
	{
		2145.295166, -1616.507812, 2275.295166,
		-1476.507812
	},
	{
		2275.295166, -1616.507812, 2405.295166,
		-1476.507812
	},
	{
		2405.295166, -1616.507812, 2535.295166,
		-1476.507812
	},
	{
		2535.295166, -1616.507812, 2665.295166,
		-1476.507812
	},
	{
		2665.295166, -1616.507812, 2795.295166,
		-1476.507812
	},
	{
		2795.295166, -1616.507812, 2925.295166,
		-1476.507812
	},
	{
		1625.295166, -1476.507812, 1755.295166,
		-1336.507812
	},
	{
		1755.295166, -1476.507812, 1885.295166,
		-1336.507812
	},
	{
		1885.295166, -1476.507812, 2015.295166,
		-1336.507812
	},
	{
		2015.295166, -1476.507812, 2145.295166,
		-1336.507812
	},
	{
		2145.295166, -1476.507812, 2275.295166,
		-1336.507812
	},
	{
		2275.295166, -1476.507812, 2405.295166,
		-1336.507812
	},
	{
		2405.295166, -1476.507812, 2535.295166,
		-1336.507812
	},
	{
		2535.295166, -1476.507812, 2665.295166,
		-1336.507812
	},
	{
		2665.295166, -1476.507812, 2795.295166,
		-1336.507812
	},
	{
		2795.295166, -1476.507812, 2925.295166,
		-1336.507812
	},
	{
		1625.295166, -1336.507812, 1755.295166,
		-1196.507812
	},
	{
		1755.295166, -1336.507812, 1885.295166,
		-1196.507812
	},
	{
		1885.295166, -1336.507812, 2015.295166,
		-1196.507812
	},
	{
		2015.295166, -1336.507812, 2145.295166,
		-1196.507812
	},
	{
		2145.295166, -1336.507812, 2275.295166,
		-1196.507812
	},
	{
		2275.295166, -1336.507812, 2405.295166,
		-1196.507812
	},
	{
		2405.295166, -1336.507812, 2535.295166,
		-1196.507812
	},
	{
		2535.295166, -1336.507812, 2665.295166,
		-1196.507812
	},
	{
		2665.295166, -1336.507812, 2795.295166,
		-1196.507812
	},
	{
		2795.295166, -1336.507812, 2925.295166,
		-1196.507812
	},
	{
		1625.295166, -1196.507812, 1755.295166,
		-1056.507812
	},
	{
		1755.295166, -1196.507812, 1885.295166,
		-1056.507812
	},
	{
		1885.295166, -1196.507812, 2015.295166,
		-1056.507812
	},
	{
		2145.295166, -1196.507812, 2275.295166,
		-1056.507812
	},
	{
		2275.295166, -1196.507812, 2405.295166,
		-1056.507812
	},
	{
		2405.295166, -1196.507812, 2535.295166,
		-1056.507812
	},
	{
		2535.295166, -1196.507812, 2665.295166,
		-1056.507812
	},
	{
		2665.295166, -1196.507812, 2795.295166,
		-1056.507812
	},
	{
		2795.295166, -1196.507812, 2925.295166,
		-1056.507812
	},
	{
		1625.295166, -1056.507812, 1755.295166,
		-916.507812
	},
	{
		1755.295166, -1056.507812, 1885.295166,
		-916.507812
	},
	{
		1885.295166, -1056.507812, 2015.295166,
		-916.507812
	},
	{
		2015.295166, -1056.507812, 2145.295166,
		-916.507812
	},
	{
		2275.295166, -1056.507812, 2405.295166,
		-916.507812
	},
	{
		2405.295166, -1056.507812, 2535.295166,
		-916.507812
	},
	{
		2535.295166, -1056.507812, 2665.295166,
		-916.507812
	},
	{
		2665.295166, -1056.507812, 2795.295166,
		-916.507812
	},
	{
		2795.295166, -1056.507812, 2925.295166,
		-916.507812
	},
	{
		2795.295166, -916.507812, 2925.295166,
		-776.507812
	}
};

new capture_zone = NO_ZONE;
new zone_income_time;
new zone_war_time;



public CaptureTimer()
{
	new
		string[300],
		text[50],
		text2[50],
		b = capture_zone;

	if(b == NO_ZONE || zone_war_time <= 0)
		return 1;


	GangZoneFlashForAll(flashing_zone[gang_zone_info[b][gd_attacker]], CREDD);


	zone_war_time--;


	switch(gang_zone_info[b][gd_attacker])
	{
		case 12:
			text = "Ballas";

		case 13:
			text = "Vagos";

		case 15:
			text = "Grove";

		case 17:
			text = "Aztecas";

		case 18:
			text = "Rifa";
	}


	switch(gang_zone_info[b][gd_owner])
	{
		case 12:
			text2 = "Ballas";

		case 13:
			text2 = "Vagos";

		case 15:
			text2 = "Grove";

		case 17:
			text2 = "Aztecas";

		case 18:
			text2 = "Rifa";
	}


	if(zone_war_time >= 1)
	{
		format(
			string,
			sizeof string,
			"{FF2424}Война за территорию:\n{FFFFFF}%s (%i) против %s (%i)\n{18F21C}До конца войны:\n{FFFFFF}%s",
			text,
			war_defender_count,
			text2,
			war_attacker_count,
			FormatDuration(zone_war_time)
		);
		Update3DText(misc_labels[85], 0x008080FF, string);
	}


	if(zone_war_time == 300)
	{
		SendFactionMessage(
			gang_zone_info[b][gd_owner],
			TEAM_GROVE_COLOR,
			"Внимание! Территория будет мигать 5 минут. Победит банда, которая останется последней"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_owner],
			-1,
			"Территория будет мигать до тех пор, пока на ней не останется одна банда"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_attacker],
			TEAM_GROVE_COLOR,
			"Внимание! Территория будет мигать 5 минут. Победит банда, которая останется последней"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_attacker],
			-1,
			"Территория будет мигать до тех пор, пока на ней не останется одна банда"
		);
	}


	if(zone_war_time == 120)
	{
		SendFactionMessage(
			gang_zone_info[b][gd_owner],
			TEAM_GROVE_COLOR,
			"Внимание! Территория будет мигать 2 минуты. Победит банда, которая останется последней"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_owner],
			-1,
			"Территория будет мигать до тех пор, пока на ней не останется одна банда"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_attacker],
			TEAM_GROVE_COLOR,
			"Внимание! Территория будет мигать 2 минуты. Победит банда, которая останется последней"
		);
		SendFactionMessage(
			gang_zone_info[b][gd_attacker],
			-1,
			"Территория будет мигать до тех пор, пока на ней не останется одна банда"
		);
	}


	return 1;
}


public GangZoneTimer()
{
	new
		string[144],
		i = capture_zone;

	if(i == NO_ZONE || zone_war_time != 0)
		return 1;


	new player_count[MAX_FACTIONS];

	zone_income_time -= 5;

	if(zone_income_time <= 0)
	{
		SendGangMessage(0xB30000AA, "Внимание! Время на захват территории вышло.");
		Delete3DText(misc_labels[85]);


		capture_zone = NO_ZONE;


		KillTimer(capture_timer);
		KillTimer(gang_zone_timer);


		gang_war_active = false;


		GangZoneStopFlashForAll(gang_zone_info[i][gd_id]);
		SaveGangZones();


		is_capturing_zone[15] = false;
		is_capturing_zone[12] = false;
		is_capturing_zone[13] = false;
		is_capturing_zone[17] = false;
		is_capturing_zone[18] = false;
	}


	foreach(new x : Player)
	{
		if(!IsPlayerInSquare(x, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
			continue;


		if(!IsPlayerInGang(x))
			continue;


		if(GetPlayerVirtualWorld(x) == 0)
		{
			new faction;

			if(player_info[x][pd_leader] != 0)
				faction = player_info[x][pd_leader];
			else
				faction = player_info[x][pd_faction];


			player_count[faction]++;
		}
	}


	new active_zones;

	for(new x = 0; x < MAX_FACTIONS; x++)
	{
		if(player_count[x] <= 0)
			continue;


		if(!IsCaptureFaction(x))
			continue;


		active_zones++;
	}


	if(active_zones == 1)
	{
		for(new x = 0; x < MAX_FACTIONS; x++)
		{
			if(player_count[x] > 0)
			{
				new
					zone_color,
					zone_id;

				zone_color = x;
				zone_id = i;


				if(gang_zone_info[i][gd_owner] == x)
				{
					format(
						string,
						sizeof string,
						"Внимание! Банда %s отстояла свою территорию",
						GetGangName(zone_color)
					);
					Delete3DText(misc_labels[85]);
					SendGangMessage(GetGangZoneColor(x), string);
					GangZoneStopFlashForAll(gang_zone_info[zone_id][gd_id]);


					is_capturing_zone[15] = false;
					is_capturing_zone[12] = false;
					is_capturing_zone[13] = false;
					is_capturing_zone[17] = false;
					is_capturing_zone[18] = false;
					capture_zone = NO_ZONE;
					gang_war_active = false;


					KillTimer(capture_timer);
					KillTimer(gang_zone_timer);
				}
				else
				{
					capture_zone = NO_ZONE;


					Delete3DText(misc_labels[85]);


					gang_zone_info[zone_id][gd_attacker] = 0;
					gang_zone_info[zone_id][gd_owner] = zone_color;

					GangZoneStopFlashForAll(gang_zone_info[zone_id][gd_id]);
					GangZoneHideForAll(gang_zone_info[zone_id][gd_id]);
					GangZoneShowForAll(gang_zone_info[zone_id][gd_id], GetGangZoneColor(zone_id));
					format(
						string,
						sizeof string,
						"Внимание! Банда %s выигрывает войну за территорию",
						GetGangName(zone_color)
					);
					SendGangMessage(GetGangZoneColor(zone_color), string);
				}


				SaveGangZones();


				gang_war_active = false;


				KillTimer(capture_timer);
				KillTimer(gang_zone_timer);


				is_capturing_zone[15] = false;
				is_capturing_zone[12] = false;
				is_capturing_zone[13] = false;
				is_capturing_zone[17] = false;
				is_capturing_zone[18] = false;


				break;
			}
		}
	}


	return 1;
}



stock SaveGangZones()
{
	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		new query[256];

		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"REPLACE INTO `gangzones` (`idx`,`x1`,`y1`,`x2`,`y2`,`owner`) VALUES (%i,%f,%f,%f,%f,%i)",
			i,
			gang_zone_info[i][gd_coords][0],
			gang_zone_info[i][gd_coords][1],
			gang_zone_info[i][gd_coords][2],
			gang_zone_info[i][gd_coords][3],
			gang_zone_info[i][gd_owner]
		);
		mysql_tquery(sql_handle, query);
	}
}


stock LoadGangZones()
{
	biker_zone[0] = GangZoneCreate(-355.925811, 1258.665893, -259.925811, 1346.665893);
	biker_zone[1] = GangZoneCreate(-131.885192, 1321.168823, -43.885185, 1417.168823);
	army_lv_zone = GangZoneCreate(-49.979476, 1695.982177, 414.020507, 2175.982177);
	army_sf_zone = GangZoneCreate(-1523.021118, 275.312866, -1211.021118, 539.312866);
	grove_zone = GangZoneCreate(2405.295166, -1756.506958, 2535.295166, -1616.507202);
	ballas_zone = GangZoneCreate(2015.295166, -1196.506958, 2145.295166, -1056.507202);
	aztecas_zone = GangZoneCreate(1625.295166, -2176.507080, 1755.295043, -2036.507202);
	vagos_zone = GangZoneCreate(2145.295166, -1056.507812, 2275.295166, -916.507812);
	rifa_zone = GangZoneCreate(2145.295166, -1896.506958, 2275.295166, -1756.507202);

	new
		time = GetTickCount(),
		query[160],
		rows,
		zone_owner,
		zone_count = 0;

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		zone_count++;


		mysql_format(
			sql_handle,
			query,
			sizeof query,
			"SELECT `x1`,`y1`,`x2`,`y2`,`owner` FROM `gangzones` WHERE `idx` = %i",
			i
		);

		new Cache:zone_cache = mysql_query(sql_handle, query);

		cache_get_row_count(rows);


		zone_owner = 0;


		if(rows < 1)
		{
			gang_zone_info[i][gd_coords][0] = default_gang_zones[i][0];
			gang_zone_info[i][gd_coords][1] = default_gang_zones[i][1];
			gang_zone_info[i][gd_coords][2] = default_gang_zones[i][2];
			gang_zone_info[i][gd_coords][3] = default_gang_zones[i][3];
		}
		else
		{
			cache_get_value_name_float(0, "x1", gang_zone_info[i][gd_coords][0]);
			cache_get_value_name_float(0, "y1", gang_zone_info[i][gd_coords][1]);
			cache_get_value_name_float(0, "x2", gang_zone_info[i][gd_coords][2]);
			cache_get_value_name_float(0, "y2", gang_zone_info[i][gd_coords][3]);
			cache_get_value_name_int(0, "owner", zone_owner);
		}


		cache_delete(zone_cache);


		gang_zone_info[i][gd_owner] = zone_owner;

		if(gang_zone_info[i][gd_owner] == 0)
			gang_zone_info[i][gd_owner] = capture_factions[random(sizeof capture_factions)];


		gang_zone_info[i][gd_id] = GangZoneCreate(
			gang_zone_info[i][gd_coords][0],
			gang_zone_info[i][gd_coords][1],
			gang_zone_info[i][gd_coords][2],
			gang_zone_info[i][gd_coords][3]
		);
	}


	printf("- %i GangZone загружено за %i (ms)", zone_count, GetTickCount() - time);
}


stock IsPlayerInGangTerritory(playerid)
{
	if(IsPlayerInSquare(playerid, 2405.295166, -1756.506958, 2535.295166, -1616.507202) || IsPlayerInSquare(playerid, 2015.295166, -1196.506958, 2145.295166, -1056.507202) || IsPlayerInSquare(playerid, 1625.295166, -2176.507080, 1755.295043, -2036.507202) || IsPlayerInSquare(playerid, 2145.295166, -1056.507812, 2275.295166, -916.507812) || IsPlayerInSquare(playerid, 2145.295166, -1896.506958, 2275.295166, -1756.507202) || IsPlayerInRangeOfPoint(playerid, 30.0, -69.0254, 1361.1454, 1080.2109) || IsPlayerInRangeOfPoint(playerid, 30.0, 301.5627, 303.5082, 999.1484) || IsPlayerInRangeOfPoint(playerid, 30.0, 2496.0125, -1708.4578, 1014.7422) || IsPlayerInRangeOfPoint(playerid, 30.0, -50.4165, 1400.4911, 1084.4297) || IsPlayerInRangeOfPoint(playerid, 30.0, 2807.7693, -1167.2642, 1025.5703))
		return 1;

	return 0;
}


stock GetGangZoneColor(zone_id)
{
	new zone_color;

	switch(gang_zone_info[zone_id][gd_owner])
	{
		case 12:
			zone_color = 0xC044C7AA;

		case 13:
			zone_color = 0xB9B900AA;

		case 15:
			zone_color = 0x009F00AA;

		case 17:
			zone_color = 0x02B9AFAA;

		case 18:
			zone_color = 0x0076AEAA;

		default:
			zone_color = 0xFEFEFEFF;
	}

	return zone_color;
}



CMD:capture(playerid, const params[])
{
	new string[256];

	if(GetPlayerVirtualWorld(playerid) != 0)
		return 1;


	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не можете захватить территорию");


	if(player_info[playerid][pd_rank] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");


	if(is_capturing_zone[player_info[playerid][pd_faction]])
		return SendClientMessage(playerid, CGRADD, "В данный момент вы уже воюете.");


	if(gang_war_active)
		return SendClientMessage(playerid, CGRADD, "В данный момент уже идёт война.");


	command_flood_delay[playerid] = gettime() + 3;


	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(!IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
			continue;


		if(gang_zone_info[i][gd_owner] == player_info[playerid][pd_faction])
			continue;


		if(i == capture_zone)
			continue;


		if(capture_blocked[player_info[playerid][pd_faction]])
			return SendClientMessage(playerid, CGRADD, "Нельзя начать войну в этом часу");


		if(capture_blocked[gang_zone_info[i][gd_owner]])
			return SendClientMessage(playerid, CGRADD, "Данная банда уже воевала в этом часу.");


		if(is_capturing_zone[gang_zone_info[i][gd_owner]])
			return SendClientMessage(playerid, CGRADD, "В данный момент банда уже воюет.");


		format(
			string,
			sizeof string,
			"%s спровоцировал войну за территорию против банды %s",
			PlayerName(playerid),
			GetGangName(gang_zone_info[i][gd_owner])
		);
		SendFactionMessage(player_info[playerid][pd_faction], GetGangZoneColor(i), string);


		war_attacker_count = 0;
		war_defender_count = 0;


		foreach(new s : Player)
		{
			if(player_info[s][pd_faction] == gang_zone_info[i][gd_owner])
				war_attacker_count++;


			if(player_info[s][pd_faction] == player_info[playerid][pd_faction])
				war_defender_count++;
		}


		format(
			string,
			sizeof string,
			"Внимание! На вашу территорию напала банда %s из %i человек(a)",
			GetGangName(player_info[playerid][pd_faction]),
			war_attacker_count
		);
		SendFactionMessage(gang_zone_info[i][gd_owner], GetGangZoneColor(player_info[playerid][pd_faction]), string);
		SendFactionMessage(
			gang_zone_info[i][gd_owner],
			-1,
			"Территория будет мигать 10 минут. Победит банда, которая останется последней"
		);
		SendFactionMessage(
			gang_zone_info[i][gd_owner],
			-1,
			"Территория будет мигать до тех пор, пока на ней не останется 1 банда"
		);
		GangZoneFlashForAll(gang_zone_info[i][gd_id], CREDD);


		flashing_zone[player_info[playerid][pd_faction]] = gang_zone_info[i][gd_id];

		new Float:player_pos[3];

		GetPlayerPos(playerid, player_pos[0], player_pos[1], player_pos[2]);
		format(
			string,
			sizeof string,
			"{FF2424}Война за территорию:\n{FFFFFF}%s (%i) против %s (%i)\n{18F21C}До конца войны:\n{FFFFFF}%s",
			GetGangName(gang_zone_info[i][gd_owner]),
			war_defender_count,
			GetGangName(player_info[playerid][pd_faction]),
			war_attacker_count,
			FormatDuration(zone_war_time)
		);


		misc_labels[85] = Create3DText(
			string,
			CYELLOW,
			player_pos[0],
			player_pos[1],
			player_pos[2] + 15,
			200.0,
			0,
			false
		);
		zone_war_time = 600;
		gang_zone_info[i][gd_attacker] = player_info[playerid][pd_faction];
		zone_income_time = 600;
		capture_zone = i;
		is_capturing_zone[player_info[playerid][pd_faction]] = true;
		capture_blocked[player_info[playerid][pd_faction]] = true;
		capture_blocked[gang_zone_info[i][gd_owner]] = true;
		is_capturing_zone[gang_zone_info[i][gd_owner]] = true;


		KillTimer(capture_timer);


		capture_timer = SetTimer("CaptureTimer", 1000, true);
		gang_war_active = true;
		gang_zone_timer = SetTimer("GangZoneTimer", 5000, true);


		break;
	}


	return 1;
}


CMD:sellzone(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
		{
			if(player_info[playerid][pd_leader] != gang_zone_info[i][gd_owner])
				return SendClientMessage(playerid, CGRADD, "Вы не на своей зоне.");


			new amount;

			if(sscanf(params, "uI(0)", target_id, amount))
				return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellzoneID [ID] [Цена]");


			if(amount < 1000 || amount > 50000)
			{
				SendClientMessage(playerid, CGRADD, "Цена должна быть: от 1000 до 50000.");

				return 1;
			}


			if(!IsPlayerConnected(target_id))
				return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


			if(!IsPlayerNearPlayer(8.0, playerid, target_id))
				return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


			if(!IsPlayerInGang(target_id))
				return SendClientMessage(playerid, CGRADD, "Данный игрок не состоит в банде.");


			if(target_id == playerid)
			{
				SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

				return 1;
			}


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы предложили %s купить территорию за $%i",
				PlayerName(target_id),
				amount
			);
			SendClientMessage(
				target_id,
				CBLUEE,
				"%s предлагает Вам купить территорию за $%i . Чтобы купить введите: {FFFFFF}/use zone",
				PlayerName(playerid),
				amount
			);


			zone_offer[target_id] = playerid;
			zone_seller_gang[target_id] = player_info[playerid][pd_faction];
			zone_offer_price[target_id] = amount;


			format(
				string,
				sizeof string,
				"%s предлагает %s купить территорию",
				PlayerName(playerid),
				PlayerName(target_id)
			);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		}
	}


	return 1;
}


CMD:setgz(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] < 7)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new faction;

	sscanf(params, "I(0)", faction);

	if(!IsCaptureFaction(faction))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /setgz [банда]");


	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
		{
			gang_zone_info[i][gd_owner] = faction;

			GangZoneStopFlashForAll(gang_zone_info[i][gd_id]);
			GangZoneHideForAll(gang_zone_info[i][gd_id]);
			GangZoneShowForAll(gang_zone_info[i][gd_id], GetGangZoneColor(i));
			SaveGangZones();
			SendClientMessage(playerid, -1, "Зоны ID: %i", gang_zone_info[i][gd_id]);

			return 1;
		}
	}


	return 1;
}
