#if defined _srl_player_antidm_included
	#endinput
#endif
#define _srl_player_antidm_included

#include <YSI_Coding\y_hooks>



hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys & 9)
	{
		if(_:newkeys & 4)
		{
			if(_:newkeys & 128)
			{
				if(!IsPlayerInAnyVehicle(playerid))
				{
					if(IsPlayerPlayingAnimation(playerid, "GunMove_BWD") || IsPlayerPlayingAnimation(playerid, "GunMove_L") || IsPlayerPlayingAnimation(playerid, "GunMove_R"))
					{
						new Float:health;

						GetPlayerHealth(playerid, health);
						SetPlayerHealthAC(playerid, health - 20.0);
					}
				}
			}
		}
	}


	if(newkeys & KEY_SPRINT)
	{
		if(newkeys & KEY_JUMP)
		{
			if(anti_dm_button[playerid])
				return Y_HOOKS_BREAK_RETURN_1;


			if(!IsPlayerInAnyVehicle(playerid))
			{
				if(IsPlayerPlayingAnimation(playerid, "getup_front"))
					return Y_HOOKS_BREAK_RETURN_1;


				anti_dm_button[playerid] = true;
			}
		}
	}


	if(newkeys & KEY_FIRE || (newkeys & KEY_SPRINT && newkeys & KEY_FIRE))
		BlockPlayerDm(playerid);


	if(newkeys & KEY_HANDBRAKE)
	{
		if(newkeys & KEY_ACTION)
			BlockPlayerDm(playerid);
	}


	if(newkeys & KEY_SPRINT)
	{
		if(newkeys & KEY_SECONDARY_ATTACK)
			BlockPlayerDm(playerid);
	}


	return 1;
}



stock CheckPlayerBunnyHop(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return 1;


	if(!anti_dm_button[playerid])
		return 1;


	new
		anim_lib[32],
		anim_name[32];

	GetAnimationName(GetPlayerAnimationIndex(playerid), anim_lib, sizeof anim_lib, anim_name, sizeof anim_name);

	if(strcmp(anim_lib, "PED", true) == 0)
	{
		if(strcmp(anim_name, "JUMP_LAND", true) == 0)
		{
			if(anti_dm_button[playerid])
			{
				ClearAnimations(playerid, SYNC_ALL);
				ApplyAnimation(playerid, "PED", "KO_shot_front", 4.1, false, true, true, false, 0, SYNC_ALL);
				SetTimerEx("StandPlayerUp", 500, false, "%i", playerid);
			}
		}
	}


	return 1;
}


stock BlockPlayerDm(playerid)
{
	if(player_info[playerid][pd_level] == 1)
	{
		if(player_info[playerid][pd_faction] == F_NONE)
		{
			if(IsPlayerInAnyVehicle(playerid))
				return 1;


			ApplyAnimation(playerid, "ped", "handscower", 4.0, false, true, false, false, 0, SYNC_ALL);
			SetPlayerArmedWeapon(playerid, WEAPON:0);


			return 1;
		}
	}


	if(IsPlayerInNoDmZone(playerid))
	{
		if(IsPlayerPlayingAnimation(playerid, "handscower"))
			return 1;


		if(IsPlayerInAnyVehicle(playerid))
			return 1;


		if(fight_registered[playerid])
			return 1;


		if(training_started[playerid])
			return 1;


		if(IsPlayerInPoliceOrFbi(playerid))
			return 1;


		ApplyAnimation(playerid, "ped", "handscower", 4.0, false, true, false, false, 0, SYNC_ALL);
		SetPlayerArmedWeapon(playerid, WEAPON:0);


		return 1;
	}


	return 1;
}
