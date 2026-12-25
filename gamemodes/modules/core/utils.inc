#if defined _srl_core_utils_included
	#endinput
#endif
#define _srl_core_utils_included

forward AfkTimer();

forward StopMusic();
forward ClearPlayerAnimation(playerid);



public AfkTimer()
{
	foreach(new x : Player)
	{
		if(afk_data[x][ad_checked_tick] == afk_data[x][ad_update_tick])
		{
			if(afk_data[x][ad_spawned])
				afk_data[x][ad_active] = true;
		}


		afk_data[x][ad_checked_tick] = afk_data[x][ad_update_tick];
	}

	return 1;
}


public StopMusic()
{
	foreach(new i : Player)
		PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);

	return 1;
}


public ClearPlayerAnimation(playerid)
{
	return ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, SYNC_ALL);
}



stock IsSameSession(playerid, session_id)
{
	return IsPlayerConnected(playerid) && player_session_id[playerid] == session_id;
}


stock PlayDialogSound(playerid, response)
{
	if(is_logged_in[playerid])
	{
		if(response)
			PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
		else
			PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
	}

	return 1;
}



FormatDuration(number)
{
	new
		hours = 0,
		minutes = 0,
		seconds = 0,
		string[100];

	hours = floatround(number / 3600);
	minutes = floatround((number / 60) - (hours * 60));
	seconds = floatround(number - ((hours * 3600) + (minutes * 60)));


	if(hours > 0)
		format(string, 100, "%i:%02dм:%02dс", hours, minutes, seconds);
	else
		format(string, 100, "%i:%02d", minutes, seconds);


	return string;
}



stock IsSafeFileName(const name[])
{
	new len = strlen(name);

	if(len < 1 || len > 40)
		return 0;


	for(new i = 0; i < len; i++)
	{
		new symbol = name[i];

		if((symbol >= 'a' && symbol <= 'z'))
			continue;


		if((symbol >= 'A' && symbol <= 'Z'))
			continue;


		if((symbol >= '0' && symbol <= '9'))
			continue;


		if(symbol == '_')
			continue;


		if(symbol == '-')
			continue;


		return 0;
	}


	return 1;
}



WriteLog(const filename[], const string[])
{
	new
		year,
		month,
		day,
		hour,
		minute,
		second,
		log_path[100],
		line[320];

	gettime(hour, minute, second);
	getdate(year, month, day);
	format(log_path, sizeof log_path, "Files/Logs/%s.log", filename);

	new File:account = fopen(log_path, io_append);

	if(!account)
		return;


	format(line, sizeof line, "[LOG]: %s [%i/%i/%i][%i:%i:%i]\r\n", string, day, month, year, hour, minute, second);

	for(new char_index = 0, text_length = strlen(line); char_index < text_length; char_index++)
		fputchar(account, line[char_index], false);


	fclose(account);
}



stock SplitString(const source[], destination[][], delimiter)
{
	new
		i,
		part_start,
		part_index,
		len;

	while(i <= strlen(source))
	{
		if(source[i] == delimiter || i == strlen(source))
		{
			len = strmid(destination[part_index], source, part_start, i, 128);
			destination[part_index][len] = 0;
			part_start = i + 1;
			part_index++;
		}


		i++;
	}

	return 1;
}


stock IsPlayerInPrisonZone(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 50.0, 264.5192, 77.5142, 1001.0391) || IsPlayerInRangeOfPoint(playerid, 40.0, 219.2903, 110.4449, 999.0156) || IsPlayerInRangeOfPoint(playerid, 40.0, 198.5827, 162.2299, 1003.0300) || IsPlayerInRangeOfPoint(playerid, 60.0, 5508.0195, 1245.3512, 23.1886))
		return 1;

	return 0;
}


stock IsPlayerInNoDmZone(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 40.0, -1968.7635, 117.8891, 27.6875) || IsPlayerInRangeOfPoint(playerid, 40.0, 1727.6703, -1629.5129, 20.2137) || IsPlayerInRangeOfPoint(playerid, 40.0, 2397.0969, -1635.5596, 858.9211) || IsPlayerInRangeOfPoint(playerid, 20.0, 1774.6963, -1303.9036, 120.2586) || IsPlayerInRangeOfPoint(playerid, 20.0, 1079.9117, -3562.1565, 1439.4207) || IsPlayerInRangeOfPoint(playerid, 20.0, 1170.1366, 1354.4613, 10.9219) || IsPlayerInRangeOfPoint(playerid, 20.0, 2317.1843, -1642.5031, -96.0260) || IsPlayerInRangeOfPoint(playerid, 70.0, 1955.4968, 1019.8976, 992.4688) || IsPlayerInRangeOfPoint(playerid, 30.0, 1185.9353, -1324.4043, 13.5592) || IsPlayerInRangeOfPoint(playerid, 30.0, 768.7019, -36.7051, 1000.6865) || IsPlayerInRangeOfPoint(playerid, 20.0, 219.3920, 113.1877, 999.0156) || IsPlayerInRangeOfPoint(playerid, 20.0, 198.1325, 159.5397, 1003.0234) || IsPlayerInRangeOfPoint(playerid, 30.0, 366.5458, 173.7046, 1008.3828) || IsPlayerInRangeOfPoint(playerid, 30.0, 307.6095, -135.5201, 999.6016) || IsPlayerInRangeOfPoint(playerid, 30.0, 1001.6965, 1002.4363, 1999.7999) || IsPlayerInRangeOfPoint(playerid, 30.0, 1416.2052, -1702.8870, 13.5395) || IsPlayerInRangeOfPoint(playerid, 15.0, 2311.4485, -8.9980, 26.7422) || IsPlayerInRangeOfPoint(playerid, 50.0, 2189.1860, -2265.6208, 13.5018) || IsPlayerInRangeOfPoint(playerid, 30.0, 264.2419, 77.8722, 1001.0391) || IsPlayerInRangeOfPoint(playerid, 40.0, 829.0444, 5.0235, 1004.1870) || IsPlayerInRangeOfPoint(playerid, 40.0, -1819.8044, -1647.8030, 21.7500) || IsPlayerInRangeOfPoint(playerid, 40.0, 2220.6558, -1149.8075, 1025.7969) || IsPlayerInRangeOfPoint(playerid, 50.0, 1480.9207, -1747.6909, 15.3086) | IsPlayerInRangeOfPoint(playerid, 50.0, -2047.5869, -88.4401, 35.1641) || IsPlayerInRangeOfPoint(playerid, 10.0, -2031.7778, -117.3789, 1035.1719))
		return 1;

	return 0;
}


stock GetMiniMapCoords(Float:x, Float:y, &Float:map_x, &Float:map_y, &Float:map_z)
{
	map_x = x / 2000;
	map_z = y / 2000;
	map_y = POS_Y;
	map_x += POS_X;
	map_z += POS_Z;
}


stock GetClosestPlayer(playerid)
{
	new
		Float:x,
		Float:y,
		Float:z,
		Float:distance,
		Float:nearest_distance = 99999.99,
		closest_id = -1;

	if(!GetPlayerPos(playerid, x, y, z))
		return -1;


	foreach(new i : Player)
	{
		if(i == playerid)
			continue;


		distance = GetPlayerDistanceFromPoint(i, x, y, z);

		if(distance < nearest_distance)
		{
			nearest_distance = distance;
			closest_id = i;
		}
	}


	return closest_id;
}


stock PlayMusicForPlayer(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		SetTimer("StopMusic", 5000, false);
		PlayerPlaySound(playerid, 1068, 0.0, 0.0, 0.0);
	}

	return 1;
}


stock SendProximityMessage(Float:radius, playerid, const string[], color1, color2, color3, color4, color5)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[playerid] != INVALID_PLAYER_ID)
			return 1;
	}


	new
		Float:x,
		Float:y,
		Float:z,
		Float:pos_x,
		Float:pos_y,
		Float:pos_z,
		Float:distance,
		world = GetPlayerVirtualWorld(playerid);

	GetPlayerPos(playerid, x, y, z);


	foreach(new i : Player)
	{
		if(admin_hears_all[i])
		{
			SendClientMessage(i, color1, string);

			continue;
		}


		if(GetPlayerVirtualWorld(i) != world)
			continue;


		GetPlayerPos(i, pos_x, pos_y, pos_z);


		distance = floatabs(x - pos_x);

		if(floatabs(y - pos_y) > distance)
			distance = floatabs(y - pos_y);


		if(floatabs(z - pos_z) > distance)
			distance = floatabs(z - pos_z);


		if(distance >= radius)
			continue;


		if(distance < radius / 16)
			SendClientMessage(i, color1, string);

		else if(distance < radius / 8)
			SendClientMessage(i, color2, string);

		else if(distance < radius / 4)
			SendClientMessage(i, color3, string);

		else if(distance < radius / 2)
			SendClientMessage(i, color4, string);

		else
			SendClientMessage(i, color5, string);
	}


	return 1;
}


stock IsPlayerPlayingAnimation(playerid, const animation[])
{
	if(!GetPlayerAnimationIndex(playerid))
		return 0;
	else
	{
		new
			anim_lib[32],
			anim_name[32];

		GetAnimationName(GetPlayerAnimationIndex(playerid), anim_lib, sizeof anim_lib, anim_name, sizeof anim_name);

		if(!strcmp(anim_name, animation, true))
			return 1;
	}

	return 0;
}


stock IsPlayerNearPlayer(Float:radius, playerid, targetid)
{
	new
		Float:x,
		Float:y,
		Float:z;

	if(!GetPlayerPos(targetid, x, y, z))
		return 0;

	return IsPlayerInRangeOfPoint(playerid, radius, x, y, z);
}


stock GivePlayerLawfulness(playerid, amount)
{
	player_info[playerid][pd_lawfulness] += amount;

	if(player_info[playerid][pd_lawfulness] <= -100)
		player_info[playerid][pd_lawfulness] = -100;


	if(player_info[playerid][pd_lawfulness] > 100)
		player_info[playerid][pd_lawfulness] = 100;


	return 1;
}


stock GivePlayerSatiety(playerid, amount)
{
	UpdateSatietyBar(playerid);


	player_info[playerid][pd_hunger] += amount;

	if(player_info[playerid][pd_hunger] > 100)
		player_info[playerid][pd_hunger] = 100;


	SendClientMessage(playerid, CBLUEE, "”ровень голода: {FFFFFF}%i из 100", player_info[playerid][pd_hunger]);


	return 1;
}


stock ShowMoneyChange(playerid, amount)
{
	if(amount < 0)
		return GameTextForPlayer(playerid, "~n~~r~-$%i", 3000, GAME_TEXT_MONEY, -amount);


	if(amount > 0)
		return GameTextForPlayer(playerid, "~n~~g~+$%i", 3000, GAME_TEXT_MONEY, amount);


	return 1;
}


stock GivePlayerMoneyAC(playerid, amount)
{
	player_info[playerid][pd_cash] += amount;


	ShowMoneyChange(playerid, amount);


	return 1;
}


stock IsPlayerInSquare(playerid, Float:min_x, Float:min_y, Float:max_x, Float:max_y)
{
	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(playerid, pos_x, pos_y, pos_z);

	if(pos_x <= max_x && pos_x >= min_x)
	{
		if(pos_y <= max_y && pos_y >= min_y)
			return 1;
	}

	return 0;
}


stock IsCaptureFaction(faction)
{
	for(new i = 0; i < sizeof capture_factions; i++)
	{
		if(faction == capture_factions[i])
			return 1;
	}

	return 0;
}


stock GetXYBehindPlayer(const playerid, &Float:x, &Float:y, const Float:distance)
{
	new Float:angle;

	GetPlayerPos(playerid, x, y, angle);
	GetPlayerFacingAngle(playerid, angle);


	if(IsPlayerInAnyVehicle(playerid))
	{
		new vehicle_id = GetPlayerVehicleID(playerid);

		if(vehicle_id > 0)
		{
			if(vehicle_id <= MAX_VEHICLES)
				GetVehicleZAngle(vehicle_id, angle);
		}
	}


	x -= (distance * floatsin(-angle, degrees));
	y -= (distance * floatcos(-angle, degrees));
}



DialogResponse:Message(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	return 1;
}
