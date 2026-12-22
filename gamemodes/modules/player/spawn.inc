/*
	SRL - player/spawn
	Спавн игрока
*/
#if defined _srl_player_spawn_included
	#endinput
#endif
#define _srl_player_spawn_included

//Public 30
forward StandPlayerUp(playerid);

/*
	Комнаты гостиницы: появляется игрок без дома и без организации.
	0 - общий холл, 1..8 - g_PlayerInfo[][E_PLAYER_HOTEL_ROOM]
*/
new const Float:g_HotelSpawns[9][4] = {
	{2224.1470,-1143.2106,1025.7969,173.4964},
	{2247.0261,-1160.7744,1029.7969,75.9786},
	{2235.3003,-1159.0364,1029.7969,268.3437},
	{2235.4351,-1169.5148,1029.8043,255.4736},
	{2226.9497,-1182.7941,1029.8043,161.1359},
	{2208.5496,-1194.2272,1029.7969,337.5443},
	{2198.3506,-1174.2113,1029.8043,75.2818},
	{2187.7400,-1156.1675,1029.7969,257.6201},
	{2198.6572,-1158.2930,1029.7969,67.7384}
};

//Public 5
public OnPlayerSpawn(playerid)
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_IsLoggedIn[playerid] == false)
	{
		SendClientMessage(playerid, 0xFF7979AA, "Пожалуйста авторизуйтесь или зарегистрируйтесь");
		KickPlayerDelayed(playerid);
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] <= 0) return KickPlayerDelayed(playerid);
	DisablePlayerCP(playerid);
	g_CheckpointActive[playerid] = false;
	g_DeathHandled[playerid] = false;
	g_TeleportGraceTime[playerid] = 7;
	g_WeaponCheckDelay[playerid] = 7;
	CallLocalFunction("OnSpawnReset", "i", playerid); // audit modules: every module clears its own flags
	SetPlayerFactionColor(playerid);
	SetCameraBehindPlayer(playerid);
	SetPlayerScore(playerid, g_PlayerInfo[playerid][E_PLAYER_LEVEL]);
	SetPlayerSkills(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == false) return ShowSkinSelect(playerid);
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_YAKUZA: SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);
		case F_RUSSIAN_MAFIA: SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);
		case F_LCN: SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
	}
	SetPlayerWeapons(playerid);
	StopAudioStreamForPlayer(playerid);
	SetPlayerWantedLevel(playerid,g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
	SetPlayerHealthAC(playerid, g_PlayerInfo[playerid][E_PLAYER_HEALTH]);
	if(g_PlayerInfo[playerid][E_PLAYER_HEALTH] > 100) { SetPlayerHealthAC(playerid,100.0); }
	SetSpawnSkin(playerid);
	// audit modules: 0 = a module has already placed the player
	if(!CallLocalFunction("OnSpawnForced", "i", playerid)) return true; // admin recon, paintball, jail, hospital, lesson
	if(!CallLocalFunction("OnSpawnPlace", "i", playerid)) return true; // own house, then the faction base
	new room = (g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) ? g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM] : 0;
	if(room < 0 || room >= sizeof(g_HotelSpawns)) room = 0;
	SpawnPlayerAt(playerid, g_HotelSpawns[room][0], g_HotelSpawns[room][1], g_HotelSpawns[room][2], g_HotelSpawns[room][3], 15, 0);
	return true;
}

// Ставит игрока на точку спавна. world = -1: виртуальный мир не менять
stock SpawnPlayerAt(playerid, Float:x, Float:y, Float:z, Float:angle, interior, world = -1)
{
	SetPlayerInterior(playerid, interior);
	SetPlayerPosAC(playerid, x, y, z);
	SetPlayerFacingAngle(playerid, angle);
	if(world != -1) { SetPlayerVirtualWorld(playerid, world); }
	return true;
}

// Скин: своя одежда или форма организации
stock SetSpawnSkin(playerid)
{
	new bool:ownSkin = false;
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_NONE:
			{
				ownSkin = true;
				g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME] = 0;
			}
		case F_ARMY_SF,F_ARMY_LV,F_INSTRUCTORS,F_GOVERNMENT,F_MEDICS,F_SF_NEWS,F_LSPD,F_FBI: ownSkin = (!g_OnDuty[playerid]);
	}
	if(ownSkin) SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][(g_PlayerInfo[playerid][E_PLAYER_SKIN][2] == 2) ? 1 : 0]);
	else SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
	return true;
}

public StandPlayerUp(playerid)
{
	ApplyAnimation(playerid, "PED", "getup_front",4.1,false,true,true,false,0,SYNC_ALL);
	g_AntiDmButton[playerid] = false;
	return true;
}

stock SetPlayerActiveSkin(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_SKIN][2] == 1) { SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][0]); }
	if(g_PlayerInfo[playerid][E_PLAYER_SKIN][2] == 2) { SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][1]); }
	else { SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][0]); }
	return true;
}

stock SetPlayerWeapons(playerid)
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] == 1) return true;
	ResetPlayerWeaponsAC(playerid);
	if(IsPlayerInPoliceOrFbi(playerid))
	{
		GivePlayerWeaponAC(playerid, 0, 1); //Дубинка
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 5: GivePlayerWeaponAC(playerid, 2, 1);
		case 6: GivePlayerWeaponAC(playerid, 8, 1);
		case 9,16,20: GivePlayerWeaponAC(playerid, 43, 30);
		case 11: GivePlayerWeaponAC(playerid, 0, 34);
		case 14: GivePlayerWeaponAC(playerid, 1, 1);
		case 15,17,18,13,12: GivePlayerWeaponAC(playerid, 5, 1);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT && g_PlayerInfo[playerid][E_PLAYER_RANK] == 3)
	{
		GivePlayerWeaponAC(playerid, 24, 100);
		SetPlayerArmourAC(playerid, 100);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT && g_PlayerInfo[playerid][E_PLAYER_RANK] == 4)
	{
		GivePlayerWeaponAC(playerid, 24, 100);
		SetPlayerArmourAC(playerid, 100);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_CASINO && g_PlayerInfo[playerid][E_PLAYER_RANK] == 2)
	{
		GivePlayerWeaponAC(playerid, 24, 100);
		SetPlayerArmourAC(playerid, 100);
	}
	g_WeaponCheckDelay[playerid] = 7;
	return true;
}

stock RespawnPlayer(playerid)
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		new Float:posX, Float:posY, Float:posZ;
		GetPlayerPos(playerid, posX, posY, posZ);
		SetPlayerPosAC(playerid, posX, posY, posZ+5);
	}
	SpawnPlayer(playerid);
	g_TeleportGraceTime[playerid] = 0;
	g_WeaponCheckDelay[playerid] = 0;
}
