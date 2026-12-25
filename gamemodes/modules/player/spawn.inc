#if defined _srl_player_spawn_included
	#endinput
#endif
#define _srl_player_spawn_included

forward StandPlayerUp(playerid);

new const Float:hotel_spawns[9][4] =
{
	{
		2224.1470, -1143.2106, 1025.7969,
		173.4964
	},
	{
		2247.0261, -1160.7744, 1029.7969,
		75.9786
	},
	{
		2235.3003, -1159.0364, 1029.7969,
		268.3437
	},
	{
		2235.4351, -1169.5148, 1029.8043,
		255.4736
	},
	{
		2226.9497, -1182.7941, 1029.8043,
		161.1359
	},
	{
		2208.5496, -1194.2272, 1029.7969,
		337.5443
	},
	{
		2198.3506, -1174.2113, 1029.8043,
		75.2818
	},
	{
		2187.7400, -1156.1675, 1029.7969,
		257.6201
	},
	{
		2198.6572, -1158.2930, 1029.7969,
		67.7384
	}
};



public OnPlayerSpawn(playerid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(!is_logged_in[playerid])
	{
		SendClientMessage(playerid, 0xFF7979AA, "Пожалуйста авторизуйтесь или зарегистрируйтесь");
		KickPlayerDelayed(playerid);

		return 1;
	}


	if(player_info[playerid][pd_level] <= 0)
		return KickPlayerDelayed(playerid);


	DisablePlayerCP(playerid);


	checkpoint_active[playerid] = false;
	death_handled[playerid] = false;
	teleport_grace_time[playerid] = 7;
	weapon_check_delay[playerid] = 7;


	CallLocalFunction("OnSpawnReset", "i", playerid);
	SetPlayerFactionColor(playerid);
	SetCameraBehindPlayer(playerid);
	SetPlayerScore(playerid, player_info[playerid][pd_level]);
	SetPlayerSkills(playerid);


	if(!player_info[playerid][pd_tutorial])
		return ShowSkinSelect(playerid);


	switch(player_info[playerid][pd_faction])
	{
		case F_YAKUZA:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);

		case F_RUSSIAN_MAFIA:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);

		case F_LCN:
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
	}


	SetPlayerWeapons(playerid);
	StopAudioStreamForPlayer(playerid);
	SetPlayerWantedLevel(playerid, player_info[playerid][pd_wanted_level]);
	SetPlayerHealthAC(playerid, player_info[playerid][pd_health]);

	if(player_info[playerid][pd_health] > 100)
		SetPlayerHealthAC(playerid, 100.0);


	SetSpawnSkin(playerid);


	if(!CallLocalFunction("OnSpawnForced", "i", playerid))
		return 1;


	if(!CallLocalFunction("OnSpawnPlace", "i", playerid))
		return 1;


	new room = (player_info[playerid][pd_house] == NO_HOUSE) ? player_info[playerid][pd_hotel_room] : 0;

	if(room < 0 || room >= sizeof hotel_spawns)
		room = 0;


	SpawnPlayerAt(
		playerid,
		hotel_spawns[room][0],
		hotel_spawns[room][1],
		hotel_spawns[room][2],
		hotel_spawns[room][3],
		15,
		0
	);


	return 1;
}


public StandPlayerUp(playerid)
{
	ApplyAnimation(playerid, "PED", "getup_front", 4.1, false, true, true, false, 0, SYNC_ALL);


	anti_dm_button[playerid] = false;


	return 1;
}



stock SpawnPlayerAt(playerid, Float:x, Float:y, Float:z, Float:angle, interior, world = -1)
{
	SetPlayerInterior(playerid, interior);
	SetPlayerPosAC(playerid, x, y, z);
	SetPlayerFacingAngle(playerid, angle);


	if(world != -1)
		SetPlayerVirtualWorld(playerid, world);


	return 1;
}


stock SetSpawnSkin(playerid)
{
	new bool:own_skin = false;

	switch(player_info[playerid][pd_faction])
	{
		case F_NONE:
		{
			own_skin = true;
			player_info[playerid][pd_faction_time] = 0;
		}

		case F_ARMY_SF, F_ARMY_LV, F_INSTRUCTORS, F_GOVERNMENT, F_MEDICS, F_SF_NEWS, F_LSPD, F_FBI:
			own_skin = (!on_duty[playerid]);
	}


	if(own_skin)
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][(player_info[playerid][pd_skin][2] == 2) ? 1 : 0]);
	else
		SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);


	return 1;
}


stock SetPlayerActiveSkin(playerid)
{
	if(player_info[playerid][pd_skin][2] == 1)
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);


	if(player_info[playerid][pd_skin][2] == 2)
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][1]);
	else
		SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);


	return 1;
}


stock SetPlayerWeapons(playerid)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(player_info[playerid][pd_jailed] == 1)
		return 1;


	ResetPlayerWeaponsAC(playerid);


	if(IsPlayerInPoliceOrFbi(playerid))
		GivePlayerWeaponAC(playerid, 0, 1);


	switch(player_info[playerid][pd_faction])
	{
		case 5:
			GivePlayerWeaponAC(playerid, 2, 1);

		case 6:
			GivePlayerWeaponAC(playerid, 8, 1);

		case 9, 16, 20:
			GivePlayerWeaponAC(playerid, 43, 30);

		case 11:
			GivePlayerWeaponAC(playerid, 0, 34);

		case 14:
			GivePlayerWeaponAC(playerid, 1, 1);

		case 15, 17, 18, 13, 12:
			GivePlayerWeaponAC(playerid, 5, 1);
	}


	if(player_info[playerid][pd_faction] == F_GOVERNMENT)
	{
		if(player_info[playerid][pd_rank] == 3)
		{
			GivePlayerWeaponAC(playerid, 24, 100);
			SetPlayerArmourAC(playerid, 100);
		}
	}


	if(player_info[playerid][pd_faction] == F_GOVERNMENT)
	{
		if(player_info[playerid][pd_rank] == 4)
		{
			GivePlayerWeaponAC(playerid, 24, 100);
			SetPlayerArmourAC(playerid, 100);
		}
	}


	if(player_info[playerid][pd_faction] == F_CASINO)
	{
		if(player_info[playerid][pd_rank] == 2)
		{
			GivePlayerWeaponAC(playerid, 24, 100);
			SetPlayerArmourAC(playerid, 100);
		}
	}


	weapon_check_delay[playerid] = 7;


	return 1;
}


stock RespawnPlayer(playerid)
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		new
			Float:pos_x,
			Float:pos_y,
			Float:pos_z;

		GetPlayerPos(playerid, pos_x, pos_y, pos_z);
		SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);
	}


	SpawnPlayer(playerid);


	teleport_grace_time[playerid] = 0;
	weapon_check_delay[playerid] = 0;
}
