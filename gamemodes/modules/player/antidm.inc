/*
	SRL - player/antidm
	Анти-DM и анти-баннихоп
*/
#if defined _srl_player_antidm_included
	#endinput
#endif
#define _srl_player_antidm_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if((_:newkeys & 9 && _:newkeys & 4 && _:newkeys & 128))
	{
		if(!IsPlayerInAnyVehicle(playerid))
		{
			if(IsPlayerPlayingAnimation(playerid, "GunMove_BWD") || IsPlayerPlayingAnimation(playerid, "GunMove_L") || IsPlayerPlayingAnimation(playerid, "GunMove_R"))
			{
				new Float:health;
				GetPlayerHealth(playerid,health);
				SetPlayerHealthAC(playerid, health - 20.0);
			}
		}
	}
	//--------------------------------------------- [ Антибаннихоп by Rich ] ----------------------
	if((newkeys & KEY_SPRINT && newkeys & KEY_JUMP))
	{
		if(g_AntiDmButton[playerid]) return Y_HOOKS_BREAK_RETURN_1;
		if(!IsPlayerInAnyVehicle(playerid))
		{
			if(IsPlayerPlayingAnimation(playerid, "getup_front")) return Y_HOOKS_BREAK_RETURN_1;
			g_AntiDmButton[playerid] = true;
		}
	}
	//--------------------------------------------- [ Антибаннихоп конец ] ----------------------
	if(newkeys & KEY_FIRE  || (newkeys & KEY_SPRINT && newkeys & KEY_FIRE ))
	{
		BlockPlayerDm(playerid);
	}
	if(newkeys & KEY_HANDBRAKE  && newkeys & KEY_ACTION)
	{
		BlockPlayerDm(playerid);
	}
	if(newkeys & KEY_SPRINT && newkeys & KEY_SECONDARY_ATTACK)
	{
		BlockPlayerDm(playerid);
	}
	return 1;
}

stock CheckPlayerBunnyHop(playerid)
{
	// audit perf: cheap checks first, the animation name is looked up only when it can matter
	if(GetPlayerState(playerid)!=PLAYER_STATE_ONFOOT) return true;
	if(!g_AntiDmButton[playerid]) return true;
	new animLib[32];
	new animName[32];
	GetAnimationName(GetPlayerAnimationIndex(playerid), animLib, sizeof(animLib), animName, sizeof(animName));
	if(strcmp(animLib, "PED", true) == 0 && strcmp(animName, "JUMP_LAND", true) == 0 )
	{
		if(g_AntiDmButton[playerid])
		{
			ClearAnimations(playerid, SYNC_ALL);
			ApplyAnimation(playerid,"PED","KO_shot_front",4.1,false,true,true,false,0,SYNC_ALL);
			SetTimerEx("StandPlayerUp",500,false,"%i",playerid);
		}
	}
	return true;
}

stock BlockPlayerDm(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] == 1 && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
	{
		if(IsPlayerInAnyVehicle(playerid)) return true;
		ApplyAnimation(playerid,"ped","handscower",4.0,false,true,false,false,0,SYNC_ALL);
		SetPlayerArmedWeapon(playerid, WEAPON:0);
		return true;
	}
	if(IsPlayerInNoDmZone(playerid))
	{
		if(IsPlayerPlayingAnimation(playerid, "handscower")) return true;
		if(IsPlayerInAnyVehicle(playerid)) return true;
		if(g_FightRegistered[playerid]) return true;
		if(g_TrainingStarted[playerid]) return true;
		if(IsPlayerInPoliceOrFbi(playerid)) return true;
		ApplyAnimation(playerid,"ped","handscower",4.0,false,true,false,false,0,SYNC_ALL);
		SetPlayerArmedWeapon(playerid, WEAPON:0);
		return true;
	}
	return true;
}
