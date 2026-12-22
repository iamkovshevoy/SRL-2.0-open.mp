/*
	SRL - core/checks
*/

#if defined _srl_core_checks_included
	#endinput
#endif
#define _srl_core_checks_included

#include <YSI_Coding\y_hooks>

/*
	Общие проверки игрока. Файл подключён раньше остальных модулей, поэтому эти хуки идут первыми.
	Порядок: rakcheat, затем проверки отсюда, затем hook в модулях, затем public в core/events и social/chat.
	Проверка не прошла: return Y_HOOKS_BREAK_RETURN_..., и до модулей событие не доходит.
*/

// Имя OnPlayerEnterDynamicRaceCP слишком длинное для хука, в модулях пишется OnPlayerEnterDynRaceCP
DEFINE_HOOK_REPLACEMENT__(DynamicRaceCP, DynRaceCP);

// ----- rakcheat раньше хуков -----
// Смерть и пикапы rakcheat передаёт через y_prehook сам, для этих трёх событий делаем то же здесь.
// Без этого hook сработал бы раньше античита.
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

// ----- проверки -----
hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_IsLoggedIn[playerid] != true) return Y_HOOKS_BREAK_RETURN_1;
	if(!IsPlayerConnected(playerid)) return Y_HOOKS_BREAK_RETURN_1;
	printf("OnPlayerDeath Name: %s. Reason: %i",PLAYER_NAME(playerid),reason);
	GameTextForPlayer(playerid, "~r~YOU DIED", 3000, 0);
	new string[144];
	if(g_CallState[playerid] == 9) { callcmd::hangup(playerid, ""); }
	if(g_SkinSelectFaction[playerid] != 0) { HideMenuForPlayer(g_SkinSelectMenu[0], playerid);  HideMenuForPlayer(g_SkinSelectMenu[1], playerid);}
	if(g_ShopSkinIndex[playerid]!=0) { HideMenuForPlayer(g_BuyClothesMenu, playerid); }
	if(g_ClothesMenuOpen[playerid]) { g_ClothesMenuOpen[playerid] = false;CancelEdit(playerid);  HideMenuForPlayer(g_ClothesShopMenu[0], playerid); HideMenuForPlayer(g_ClothesShopMenu[1], playerid);  HideMenuForPlayer(g_ClothesShopMenu[2], playerid);}
	if(g_InNewsCall[playerid] == true) { g_NewsLineBusy = false; }
	if(g_DeathHandled[playerid])
	{
		SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9002");
		KickPlayerDelayed(playerid);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	if(_:reason == 38 && IsPlayerConnected(killerid) && GetPlayerState(killerid) == PLAYER_STATE_PASSENGER)
	{
		format(string, sizeof(string), "[Античит] %s[%i] убил с минигана %s[%i]",PLAYER_NAME(killerid),killerid,PLAYER_NAME(playerid),playerid);
		SendAdminMessage(CORANGE,string,1);
		RemovePlayerFromVehicleAC(killerid);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	if(GetPlayerVehicleID(playerid) == g_RcVehicle[playerid]){ RemoveVehicle(GetPlayerVehicleID(playerid)); g_RcVehicle[playerid] = INVALID_VEHICLE_ID;}
	HideSlotMachine(playerid);
	//HideDice(playerid);
	g_InviteOffer[playerid] = NO_TARGET;
	g_DeathHandled[playerid] = true;
	HideSpeedometer(playerid);
	ResetPlayerWeaponsAC(playerid);
	DisablePlayerCP(playerid);
	RemovePlayerAttachedObjects(playerid);
	DropLoaderBox(playerid);
	SetPlayerHealthAC(playerid, 100.0);
	if(!g_KickboxTraining[playerid]) { g_TrainingStarted[playerid] = false; }
	if(IsPlayerInGang(playerid)) { g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] = true; }
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_LEVEL] > 1) { g_PlayerInfo[playerid][E_PLAYER_IN_HOSPITAL] = true; }
	g_BusinessEntered[playerid] = false;
	g_HospitalQueue[playerid] = false;
	g_KeepCheckpoint[playerid] = false;
	g_AnimActive[playerid] = false;
	g_SprayCan[playerid] = false;
	g_PickupCheckpoint[playerid] = 0;
	g_BoxTraining[playerid] = false;
	g_KongfuTraining[playerid] = false;
	g_AntiDmButton[playerid] = false;
	g_ArmyUniform[playerid] = false;
	g_MapPointSet[playerid] = false;
	g_LoaderJob[playerid] = false;
	g_UniformOn[playerid] = false;
	g_PatrolAccepted[playerid] = false;
	g_OnPatrol[playerid] = false;
	g_GunTakeDelay[playerid] = 0;
	g_PatrolOffer[playerid] = NO_TARGET;
	g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] = 0;
	g_TaxiDriver[playerid] = NO_TARGET;
	g_HospitalHealTime[playerid] = 0;
	g_MedicineCount[playerid]= 0;
	g_AfkData[playerid][E_AFK_SPAWNED] = false;
	g_InterviewOffer[playerid][0] = NO_TARGET;
	g_InterviewState[playerid] = NO_TARGET;
	g_SpectateTarget[playerid] = NO_TARGET;
	g_StarterSkinIndex[playerid] = 0;
	g_JobForeman[playerid] = NO_TARGET;
	g_WeaponCheckDelay[playerid] = 10;
	g_TeleportGraceTime[playerid] = 7;
	g_RaceStage[playerid] = 0;
	g_RaceCheckpointCount[playerid] = 0;
	g_PlayerInfo[playerid][E_PLAYER_DEATHS]+=1;
	if(IsPlayerConnected(killerid)) g_PlayerInfo[killerid][E_PLAYER_KILLS]+=1;
	g_SkinSelectFaction[playerid] = 0; g_InviteSkin[playerid] = 0; g_SkinSelectIndex[playerid] = 0;
	return 1;
}

hook OnPlayerText(playerid, text[])
{
	if(g_IsLoggedIn[playerid] == false) return Y_HOOKS_BREAK_RETURN_0;
	if(!IsPlayerConnected(playerid)) return Y_HOOKS_BREAK_RETURN_0;
	if(g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == false) return Y_HOOKS_BREAK_RETURN_0;
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 &&  !g_AdminAccess[playerid])
	{
		ShowAdminLogin(playerid);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID) return Y_HOOKS_BREAK_RETURN_0;
	if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED); return Y_HOOKS_BREAK_RETURN_0; }
	CensorText(text);
	if(IsIpAddress(text) || ContainsWebSite(text))
	{
		if(!IsPlayerInGang(playerid)) { MutePlayerForAdvert(playerid); }
		return Y_HOOKS_BREAK_RETURN_0;
	}
	if(!IsPlayerInGang(playerid) && ContainsIpAddress(playerid, text))
	{
		MutePlayerForAdvert(playerid);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(g_IsLoggedIn[playerid] != true) return Y_HOOKS_BREAK_RETURN_1;
	if(!IsPlayerConnected(playerid)) return Y_HOOKS_BREAK_RETURN_1;
	if(g_Gagged[playerid] && g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SetPlayerChatBubble(playerid, "[Кляп во рту]", 0x00D900C8, 15.0, 2000); }
	if(g_PlayerInfo[playerid][E_PLAYER_MUTE_TIME] != 0 && g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) { SetPlayerChatBubble(playerid, "(Чат заблокирован)", 0x00D900C8, 15.0, 2000); }
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT && GetPlayerState(playerid) != PLAYER_STATE_DRIVER && GetPlayerState(playerid) != PLAYER_STATE_PASSENGER)
		if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID)
		{
			if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] > 0) return Y_HOOKS_BREAK_RETURN_1;
			if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] > 2) return Y_HOOKS_BREAK_RETURN_1;
			new string[150];
			format(string, sizeof(string), "[Античит] %s[%i] возможно использует 'Инвиз'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	return 1;
}

hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == false) return Y_HOOKS_BREAK_RETURN_1;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 && !g_AdminAccess[playerid]) return (callcmd::alogin(playerid, ""), Y_HOOKS_BREAK_RETURN_1);
	HandlePropertyPickup(playerid, pickupid);
	new Float:pickupX, Float:pickupY, Float:pickupZ;
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_X, pickupX);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Y, pickupY);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Z, pickupZ);
	if(!IsPlayerInRangeOfPoint(playerid, 7.0, pickupX, pickupY, pickupZ)) return Y_HOOKS_BREAK_RETURN_1;
	if(g_PickupDelay[playerid] > gettime() ) return Y_HOOKS_BREAK_RETURN_1;
	#if defined SRL_DEBUG_CALLBACKS
	printf("Pickupid ID %i | Name: %s",pickupid,PLAYER_NAME(playerid));
	#endif
	g_TeleportGraceTime[playerid] = 5;
	return 1;
}

hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	if(g_IsLoggedIn[playerid] != true) return Y_HOOKS_BREAK_RETURN_1;
	if(!IsPlayerConnected(playerid)) return Y_HOOKS_BREAK_RETURN_1;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 && !g_AdminAccess[playerid]) return (callcmd::alogin(playerid, ""), Y_HOOKS_BREAK_RETURN_1);
	if(g_CheckpointActive[playerid]) { GameTextForPlayer(playerid, "~r~Point is reached", 3000, 1); g_CheckpointActive[playerid] = false; DisablePlayerCP(playerid); TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]);}
	DisablePlayerRaceCP(playerid);
	return 1;
}
