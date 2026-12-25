#if defined _srl_core_checks_included
	#endinput
#endif
#define _srl_core_checks_included

#include <YSI_Coding\y_hooks>

DEFINE_HOOK_REPLACEMENT__(DynamicRaceCP, DynRaceCP);



public OnPlayerText(playerid, text[])
{
	return AC_OnPlayerText(playerid, text);
}



#undef OnPlayerText
#define OnPlayerText(%0) CHAIN_PUBLIC:AC_OnPlayerText(%0)
CHAIN_FORWARD:AC_OnPlayerText(playerid, text[]) = 1;



public OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	return AC_OnPlayerKeyStateChange(playerid, newkeys, oldkeys);
}



#undef OnPlayerKeyStateChange
#define OnPlayerKeyStateChange(%0) CHAIN_PUBLIC:AC_OnPlayerKeyStateChange(%0)
CHAIN_FORWARD:AC_OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys) = 1;



public OnPlayerSelectedMenuRow(playerid, row)
{
	return AC_OnPlayerSelectedMenuRow(playerid, row);
}



#undef OnPlayerSelectedMenuRow
#define OnPlayerSelectedMenuRow(%0) CHAIN_PUBLIC:AC_OnPlayerSelectedMenuRow(%0)
CHAIN_FORWARD:AC_OnPlayerSelectedMenuRow(playerid, row) = 1;



hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(!is_logged_in[playerid])
		return Y_HOOKS_BREAK_RETURN_1;


	if(!IsPlayerConnected(playerid))
		return Y_HOOKS_BREAK_RETURN_1;


	printf("OnPlayerDeath Name: %s. Reason: %i", PlayerName(playerid), reason);
	GameTextForPlayer(playerid, "~r~YOU DIED", 3000, 0);

	new string[144];

	if(call_state[playerid] == 9)
		callcmd::hangup(playerid, "");


	if(skin_select_faction[playerid] != 0)
	{
		HideMenuForPlayer(skin_select_menu[0], playerid);
		HideMenuForPlayer(skin_select_menu[1], playerid);
	}


	if(shop_skin_index[playerid] != 0)
		HideMenuForPlayer(buy_clothes_menu, playerid);


	if(clothes_menu_open[playerid])
	{
		clothes_menu_open[playerid] = false;


		CancelEdit(playerid);
		HideMenuForPlayer(clothes_shop_menu[0], playerid);
		HideMenuForPlayer(clothes_shop_menu[1], playerid);
		HideMenuForPlayer(clothes_shop_menu[2], playerid);
	}


	if(in_news_call[playerid])
		sfnews_line_busy = false;


	if(death_handled[playerid])
	{
		SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9002");
		KickPlayerDelayed(playerid);

		return Y_HOOKS_BREAK_RETURN_1;
	}


	if(_:reason == 38)
	{
		if(IsPlayerConnected(killerid))
		{
			if(GetPlayerState(killerid) == PLAYER_STATE_PASSENGER)
			{
				format(
					string,
					sizeof string,
					"[Античит] %s[%i] убил с минигана %s[%i]",
					PlayerName(killerid),
					killerid,
					PlayerName(playerid),
					playerid
				);
				SendAdminMessage(CORANGE, string, 1);
				RemovePlayerFromVehicleAC(killerid);

				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}


	if(GetPlayerVehicleID(playerid) == rc_vehicle[playerid])
	{
		RemoveVehicle(GetPlayerVehicleID(playerid));


		rc_vehicle[playerid] = INVALID_VEHICLE_ID;
	}


	HideSlotMachine(playerid);


	invite_offer[playerid] = NO_TARGET;
	death_handled[playerid] = true;


	HideSpeedometer(playerid);
	ResetPlayerWeaponsAC(playerid);
	DisablePlayerCP(playerid);
	RemovePlayerAttachedObjects(playerid);
	DropLoaderBox(playerid);
	SetPlayerHealthAC(playerid, 100.0);


	if(!kickbox_training[playerid])
		training_started[playerid] = false;


	if(IsPlayerInGang(playerid))
		player_info[playerid][pd_in_hospital] = true;


	if(player_info[playerid][pd_faction] == F_NONE)
	{
		if(player_info[playerid][pd_level] > 1)
			player_info[playerid][pd_in_hospital] = true;
	}


	business_entered[playerid] = false;
	hospital_queue[playerid] = false;
	keep_checkpoint[playerid] = false;
	anim_active[playerid] = false;
	spray_can[playerid] = false;
	pickup_checkpoint[playerid] = 0;
	box_training[playerid] = false;
	kongfu_training[playerid] = false;
	anti_dm_button[playerid] = false;
	army_uniform[playerid] = false;
	map_point_set[playerid] = false;
	loader_job[playerid] = false;
	uniform_on[playerid] = false;
	patrol_accepted[playerid] = false;
	on_patrol[playerid] = false;
	gun_take_delay[playerid] = 0;
	patrol_offer[playerid] = NO_TARGET;
	player_info[playerid][pd_lockpicks] = 0;
	taxi_driver[playerid] = NO_TARGET;
	hospital_heal_time[playerid] = 0;
	medicine_count[playerid] = 0;
	afk_data[playerid][ad_spawned] = false;
	interview_offer[playerid][0] = NO_TARGET;
	interview_state[playerid] = NO_TARGET;
	spectate_target[playerid] = NO_TARGET;
	starter_skin_index[playerid] = 0;
	job_foreman[playerid] = NO_TARGET;
	weapon_check_delay[playerid] = 10;
	teleport_grace_time[playerid] = 7;
	race_stage[playerid] = 0;
	race_checkpoint_count[playerid] = 0;
	player_info[playerid][pd_deaths] += 1;


	if(IsPlayerConnected(killerid))
		player_info[killerid][pd_kills] += 1;


	skin_select_faction[playerid] = 0;
	invite_skin[playerid] = 0;
	skin_select_index[playerid] = 0;


	return 1;
}


hook OnPlayerText(playerid, text[])
{
	if(!is_logged_in[playerid])
		return Y_HOOKS_BREAK_RETURN_0;


	if(!IsPlayerConnected(playerid))
		return Y_HOOKS_BREAK_RETURN_0;


	if(!player_info[playerid][pd_tutorial])
		return Y_HOOKS_BREAK_RETURN_0;


	if(player_info[playerid][pd_admin_level] >= 1)
	{
		if(!admin_access[playerid])
		{
			ShowAdminLogin(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[playerid] != INVALID_PLAYER_ID)
			return Y_HOOKS_BREAK_RETURN_0;
	}


	if(player_info[playerid][pd_muted])
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);

		return Y_HOOKS_BREAK_RETURN_0;
	}


	CensorText(text);

	if(IsIpAddress(text) || ContainsWebSite(text))
	{
		if(!IsPlayerInGang(playerid))
			MutePlayerForAdvert(playerid);

		return Y_HOOKS_BREAK_RETURN_0;
	}


	if(!IsPlayerInGang(playerid))
	{
		if(ContainsIpAddress(playerid, text))
		{
			MutePlayerForAdvert(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(!is_logged_in[playerid])
		return Y_HOOKS_BREAK_RETURN_1;


	if(!IsPlayerConnected(playerid))
		return Y_HOOKS_BREAK_RETURN_1;


	if(gagged[playerid])
	{
		if(player_info[playerid][pd_muted])
			SetPlayerChatBubble(playerid, "[Кляп во рту]", 0x00D900C8, 15.0, 2000);
	}


	if(player_info[playerid][pd_mute_time] != 0)
	{
		if(player_info[playerid][pd_muted])
			SetPlayerChatBubble(playerid, "(Чат заблокирован)", 0x00D900C8, 15.0, 2000);
	}


	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
	{
		if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		{
			if(GetPlayerState(playerid) != PLAYER_STATE_PASSENGER)
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
				{
					if(spectate_id[playerid] != INVALID_PLAYER_ID)
					{
						if(player_info[playerid][pd_admin_level] > 0)
							return Y_HOOKS_BREAK_RETURN_1;


						if(player_info[playerid][pd_level] > 2)
							return Y_HOOKS_BREAK_RETURN_1;


						new string[150];

						format(
							string,
							sizeof string,
							"[Античит] %s[%i] возможно использует 'Инвиз'",
							PlayerName(playerid),
							playerid
						);
						SendAdminMessage(CORANGE, string, 1);


						return Y_HOOKS_BREAK_RETURN_1;
					}
				}
			}
		}
	}


	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(!player_info[playerid][pd_tutorial])
		return Y_HOOKS_BREAK_RETURN_1;


	if(player_info[playerid][pd_admin_level] >= 1)
	{
		if(!admin_access[playerid])
			return (callcmd::alogin(playerid, ""), Y_HOOKS_BREAK_RETURN_1);
	}


	HandlePropertyPickup(playerid, pickupid);

	new
		Float:pickup_x,
		Float:pickup_y,
		Float:pickup_z;

	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_X, pickup_x);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Y, pickup_y);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Z, pickup_z);

	if(!IsPlayerInRangeOfPoint(playerid, 7.0, pickup_x, pickup_y, pickup_z))
		return Y_HOOKS_BREAK_RETURN_1;


	if(pickup_delay[playerid] > gettime())
		return Y_HOOKS_BREAK_RETURN_1;
	#if defined SRL_DEBUG_CALLBACKS
		printf("Pickupid ID %i | Name: %s", pickupid, PlayerName(playerid));
	#endif
	teleport_grace_time[playerid] = 5;


	return 1;
}


hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	if(!is_logged_in[playerid])
		return Y_HOOKS_BREAK_RETURN_1;


	if(!IsPlayerConnected(playerid))
		return Y_HOOKS_BREAK_RETURN_1;


	if(player_info[playerid][pd_admin_level] >= 1)
	{
		if(!admin_access[playerid])
			return (callcmd::alogin(playerid, ""), Y_HOOKS_BREAK_RETURN_1);
	}


	if(checkpoint_active[playerid])
	{
		GameTextForPlayer(playerid, "~r~Point is reached", 3000, 1);


		checkpoint_active[playerid] = false;


		DisablePlayerCP(playerid);
		TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][6]);
	}


	DisablePlayerRaceCP(playerid);


	return 1;
}
