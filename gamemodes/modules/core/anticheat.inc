/*
	SRL - core/anticheat
	Античит: обёртки, проверки, кики
*/
#if defined _srl_core_anticheat_included
	#endinput
#endif
#define _srl_core_anticheat_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_ShotCount[MAX_PLAYERS];
new Float: g_PlayerHealth[MAX_PLAYERS];
new Float: g_PlayerArmour[MAX_PLAYERS];

forward CheckVehicleRemoved(playerid);
forward OnKickDelayEnd(playerid);

// ----- события -----
// Проверка здоровья раз в 20 секунд
hook OnSecond(hour, minute, second)
{
	static healthTick;
	if(++healthTick < 20) return 1;
	healthTick = 0;
	CheckAllPlayersHealth();
	return 1;
}

public OnEnterExitModShop(playerid, enterexit, interiorid)
{
	printf("OnEnterExitModShop Name: %s",PLAYER_NAME(playerid));
	new string[200];
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(enterexit == 0)
	{
		g_TeleportGraceTime[playerid] = 5;
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_InTuning[playerid])
		{
			if(house != NO_HOUSE && GetPlayerVehicleID(playerid) == g_HouseInfo[house][E_HOUSE_CAR])
			{
				SendClientMessage(playerid, CYELLOW, "Если вы не можете двигаться, нажмите два раза клавишу 'ESC'");
				if(g_TuningShop[playerid] == 1)
				{
					format(string, sizeof(string), "{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",g_WorkshopInfo[0][E_WORKSHOP_TUNING_PRICE]);
					Dialog_Open(playerid, Dialog:TuneSave, DIALOG_STYLE_MSGBOX, "{30C3F0}Сохранение тюнинга:", string, BUTTON_YES, BUTTON_NO);
				}
				if(g_TuningShop[playerid] == 3)
				{
					format(string, sizeof(string), "{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",g_WorkshopInfo[1][E_WORKSHOP_TUNING_PRICE]);
					Dialog_Open(playerid, Dialog:TuneSave, DIALOG_STYLE_MSGBOX, "{30C3F0}Сохранение тюнинга:", string, BUTTON_YES, BUTTON_NO);
				}
				if(g_TuningShop[playerid] == 2)
				{
					format(string, sizeof(string), "{FFFFFF}Вы прокачали своё транспортное средство.\nСтоимость сохранения - $%i\nХотите сохранить тюнинг?\nВнимание! Сохраняется всё, кроме: цвета и граффити",g_WorkshopInfo[2][E_WORKSHOP_TUNING_PRICE]);
					Dialog_Open(playerid, Dialog:TuneSave, DIALOG_STYLE_MSGBOX, "{30C3F0}Сохранение тюнинга:", string, BUTTON_YES, BUTTON_NO);
				}
			}
		}
		g_InTuning[playerid] = false;
		TogglePlayerControllable(playerid, true);
		GameTextForPlayer(playerid, "~g~Good Luck!", 1000, 1);
	}
	if(enterexit == 1)
	{
		g_TeleportGraceTime[playerid] = 5;
		SetPlayerHealthAC(playerid, 100.0);
		if(house != NO_HOUSE && GetPlayerVehicleID(playerid) == g_HouseInfo[house][E_HOUSE_CAR])
		{
			g_TuningShop[playerid] = interiorid;
			Dialog_Show(playerid, Dialog:TuneRemove);
		}
	}
	return true;
}

AntiDeAMX()
{
	new dummy[][] =
	{
		"Unarmed (Fist)",
		"Brass K"
	};
#pragma unused dummy
}

//--------------------------------------------------------------------------------------------------------
/*Античит SRL*/
stock CheckPlayerCheats(playerid)// Античит SRL
{
	new string[128];
	new vehicleId = GetPlayerVehicleID(playerid), model = vehicleId ? GetVehicleModel(vehicleId) : 0;
	//---------------------------------------------------------- Античит на Броню -------------------------------------------
	CheckPlayerArmour(playerid);
	//----------------------------------- Античит на выход из тюрьмы ------------------------------
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0)
	{
		if(!IsPlayerInPrisonZone(playerid))  { RespawnPlayer(playerid); }
	}
	//---------------------------------------------------------- Античит на Танки, Гидры -------------------------------------------
	if(model == 432 || model == 520 || model == 425)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2 && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) { KickPlayerDelayed(playerid); }
	}
	//---------------------------------------------------------- Античит на оружие -------------------------------------------
	if(g_WeaponCheckDelay[playerid] == 0 && g_IsLoggedIn[playerid] == true)
	{
		new weapon = _:GetPlayerWeapon(playerid);
		if(weapon != 0 && !g_AllowedWeapons[playerid][weapon] && weapon != 40)
		{
			new ip[20];
			GetPlayerIp(playerid,ip,sizeof(ip));
			format(string,sizeof(string),"[Античит]: %s[%i] был(а) кикнут(а) 'Чит на оружие'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			format(string,sizeof(string),"- Warns: %i из 3 | LVL: %i | IP: %s",g_PlayerInfo[playerid][E_PLAYER_WARNS],g_PlayerInfo[playerid][E_PLAYER_LEVEL],ip);
			SendAdminMessage(CGRADD,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9007");
			ResetPlayerWeaponsAC(playerid);
			KickPlayerDelayed(playerid);
		}
	}
	//---------------------------------------------------------- Античит на Джет пак -------------------------------------------
	if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
	{
		format(string,sizeof(string),"[Античит] %s[%i] заблокирован за 'Jet Pack'",PLAYER_NAME(playerid),playerid);//имя мы бьем через format
		SendAdminMessage(CORANGE,string,1);
		SendClientMessage(playerid,CORANGE,"Вы были заблокированы за использование чит программ");
		AddBan(playerid, "Античит", 3, "Jet Pack");
		return true;
	}
	//---------------------------------------------------------- Античит на спидхак -------------------------------------------
	if(model != 538 && GetPlayerVehicleSpeed(playerid) >= 150)
	{
		new Float:posX, Float:posY, Float:posZ;
		GetPlayerPos(playerid, posX, posY, posZ);
		if(posZ < 20)
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'СпидХак'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9001");
			KickPlayerDelayed(playerid);
			return true;
		}
	}
	//---------------------------------------------------------- Античит на CJ RUN -------------------------------------------
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return true;
	new animIndex = GetPlayerAnimationIndex(playerid);
	if(!animIndex) return true;
	new animLib[32], animName[32];
	GetAnimationName(animIndex, animLib, sizeof(animLib), animName, sizeof(animName));
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2 && !strcmp(animLib, "PED", true) && !strcmp(animName, "RUN_PLAYER", true)) // cj run
	{
		SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9000");
		KickPlayerDelayed(playerid);
		return true;
	}
	//---------------------------------------------------------- Античит на Fly Hack -------------------------------------------
	if(!strcmp(animLib, "SWIM", true) && !strcmp(animName, "SWIM_crawl", true))//проверяем на анимацию, если все верно то....
	{
		new Float:posX, Float:posY, Float:posZ;
		GetPlayerPos(playerid, posX, posY, posZ);
		if(posZ >= 15 && GetPlayerSpeed(playerid) > 60 && GetPlayerInterior(playerid) == 0)
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'Fly Hack'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			ResetPlayerWeaponsAC(playerid);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9008");
			KickPlayerDelayed(playerid);//кикаем игрока
		}
	}
	return true;
}

// Money Anticheat
stock SyncPlayerMoney(playerid)
{
	new amount = GetPlayerMoney(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] != amount) // audit perf: the two original branches did the same thing
	{
		ResetPlayerMoney(playerid);
		GivePlayerMoney(playerid, g_PlayerInfo[playerid][E_PLAYER_CASH]);
	}
	return true;
}

//Public 39
public CheckVehicleRemoved(playerid)
{
	if(!IsPlayerConnected(playerid)) return true;
	new string[144];
	new vehicleId = GetPlayerVehicleID(playerid);
	if(IsPlane(vehicleId))
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE] == false && g_AfkData[playerid][E_AFK_SECONDS] <= 0)//В авто
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'NOP AntiRemovePlayerFromVehicle'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9009");
			KillTimer(g_VehicleRemoveTimer[playerid]);
			KickPlayerDelayed(playerid);
		}
	}
	else
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_AfkData[playerid][E_AFK_SECONDS] <= 0)//В авто
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'NOP AntiRemovePlayerFromVehicle'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9010");
			KillTimer(g_VehicleRemoveTimer[playerid]);
			KickPlayerDelayed(playerid);
		}
	}
	return true;
}

stock UpdatePlayerAfk(playerid)
{
	if(g_AfkData[playerid][E_AFK_CHECKED_TICK] < g_AfkData[playerid][E_AFK_UPDATE_TICK])
	{
		if(g_AfkData[playerid][E_AFK_ACTIVE] == true)
		{
			g_AfkData[playerid][E_AFK_SECONDS] = 0;
			g_AfkData[playerid][E_AFK_ACTIVE] = false;
		}
	}
	if(g_AfkData[playerid][E_AFK_ACTIVE] == true)
	{
		g_AfkData[playerid][E_AFK_SECONDS]++;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 1)
	{
		if(g_AfkData[playerid][E_AFK_SECONDS] > 1800)
		{
			SendClientMessage(playerid,CORANGE,"Вы были отсоеденены от сервера (AFK)");
			g_AfkData[playerid][E_AFK_SECONDS] = 0;
			KickPlayerDelayed(playerid);
		}
	}
	if(g_AfkData[playerid][E_AFK_SECONDS] > 5)
	{
		if(Iter_Contains(RacePlayer, playerid))
		{
			g_RacePlayerCount -=1;
			g_RacePrize -= 10000;
			Iter_Remove(RacePlayer, playerid);
			SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы. Причина: AFK");
		}
		if(Iter_Contains(PaintballPlayer, playerid))
		{
			Iter_Remove(PaintballPlayer, playerid);
			g_PaintballPlayerCount -= 1;
			SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы. Причина: AFK");
		}
	}
	if(g_AfkData[playerid][E_AFK_SECONDS] > 0)
	{
		new afkText[50];
		format(afkText,sizeof(afkText),"[AFK: %s]",FormatDuration(g_AfkData[playerid][E_AFK_SECONDS]));
		SetPlayerChatBubble(playerid, afkText, CYELLOW, 15.0, 1200);
		GameTextForPlayer(playerid, "~r~AFK: ~w~%s sec", 3000, 3, FormatDuration(g_AfkData[playerid][E_AFK_SECONDS]));
	}
	return true;
}

//------------------------------------------ [ Античит на хп Здоровье ] ------------------
stock CheckAllPlayersHealth()
{
	foreach (new i : Player)
	{
		if(g_IsLoggedIn[i] == true)
		{
			UpdateSatietyBar(i); // audit progress2
		}
		new Float: health;
		GetPlayerHealth(i, health); // Узнаем, сколько у игрока жизней
		if(g_PlayerHealth[i] < health)  { SetPlayerHealth(i, g_PlayerHealth[i]);  }// Если жизни у игрока больше, чем нужно (чит)
		else {  g_PlayerHealth[i] = health; }
	}
	return true;
}

//------------------------------------------ [ Античит на броню ] ------------------
stock CheckPlayerArmour(playerid)
{
	if(!IsPlayerConnected(playerid)) return true;
	new Float:armour;
	GetPlayerArmour(playerid, armour);
	if(g_PlayerArmour[playerid] < armour) // Если жизни у игрока больше, чем нужно (чит)
	{
		SetPlayerArmour(playerid, g_PlayerArmour[playerid]); // Возвращаем ему его настоящую жизни
	}
	else { g_PlayerArmour[playerid] = armour; }
	return true;
}

stock UpdatePlayerGunSkill(playerid, newammo, oldammo)
{
	if(newammo >= oldammo) return true;
	new skill, shots; // сколько выстрелов нужно на 1 процент навыка
	switch(_:GetPlayerWeapon(playerid))
	{
		case 23: skill = 0, shots = 30;
		case 24: skill = 1, shots = 24;
		case 25: skill = 5, shots = 15;
		case 29: skill = 2, shots = 75;
		case 30: skill = 3, shots = 100;
		case 31: skill = 4, shots = 89;
		default: return true;
	}
	g_ShotCount[playerid]++;
	if(g_ShotCount[playerid] < shots || g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][skill] >= 100) return true;
	g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][skill]++;
	g_ShotCount[playerid] = 0;
	SetPlayerSkills(playerid);
	return true;
}

//------------------------------- ЗАГРУЗКИ -------------------------------------
//------------------------------ СТОКИ -----------------------------------------
stock CheckMinerCart(playerid)
{
	if(g_CarryingOre[playerid])
	{
		new animIndex = GetPlayerAnimationIndex(playerid);
		if(!animIndex) return true;
		new animLib[32], animName[32];
		GetAnimationName(animIndex, animLib, sizeof(animLib), animName, sizeof(animName));
		if(!strcmp(animLib, "PED", true) && (!strcmp(animName, "FALL_", true, 5) || !strcmp(animName, "JUMP_", true, 5))) // упал или прыгнул
		{
			g_CarryingOre[playerid] = false;
			PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
			SendClientMessage(playerid, CRED, "Вы сломали телегу");
			if(IsPlayerAttachedObjectSlotUsed(playerid,2)) RemovePlayerAttachedObject(playerid,2);// забираем телегу
			if(IsPlayerAttachedObjectSlotUsed(playerid,3)) RemovePlayerAttachedObject(playerid,3);// забираем камень
			DisablePlayerCP(playerid);
			g_MiningStarted[playerid] = false;
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,SYNC_ALL);
			SetPlayerCP(playerid,-1808.0415,-1649.4071,23.6948,5);
			g_MinerPointActive[playerid] = true;
			SetPlayerAttachedObject( playerid, 1, 18634, 6, 0.078222, 0.000000, 0.110844, 298.897308, 264.126861, 193.350555, 1.000000, 1.000000, 1.000000 );
		}
	}
	return true;
}

stock ResetPlayerCarTuning(playerid)
{
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][0]  = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][1] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][2] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][3] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][4] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][5] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][6] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][7] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][8] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][9] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][10] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][11] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][12] = 0;
	return true;
}

stock PutPlayerInVehicleAC(playerid, vehicleid, ispassenger)
{
	g_TeleportGraceTime[playerid] = 7;
	PutPlayerInVehicle(playerid, vehicleid, ispassenger);
	return true;
}

stock SetPlayerPosAC(playerid,Float:x,Float:y,Float:z)
{
	g_TeleportGraceTime[playerid] = 7;
	SetPlayerPos(playerid,x, y, z);
	SetCameraBehindPlayer(playerid);
	g_SelectedVehicleColors[playerid][1] = 0;
	g_SelectedVehicleColors[playerid][0] = 0;
	//	callcmd::cam(playerid, "");
	return true;
}

stock GivePlayerWeaponAC(playerid,weaponid,ammo)
{
	g_WeaponCheckDelay[playerid] = 7;
	GivePlayerWeapon(playerid, WEAPON:weaponid, ammo);
	g_AllowedWeapons[playerid][weaponid]= 1;
	return true;
}

stock ResetPlayerWeaponsAC(playerid)
{
	g_WeaponCheckDelay[playerid] = 7;
	ResetPlayerWeapons(playerid);
	return true;
}

stock RemovePlayerFromVehicleAC(playerid)
{
	KillTimer(g_SpeedometerTimer[playerid]);
	HideSpeedometer(playerid);
	if(Iter_Contains(RacePlayer, playerid))
	{
		DisablePlayerRaceCP(playerid);
		RemoveVehicle(GetPlayerVehicleID(playerid));
		g_RaceStage[playerid] = 0;
		g_RaceCheckpointCount[playerid] = 0;
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid,831.9918,1.6614,1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);
		Iter_Remove(RacePlayer, playerid);
	}
	TogglePlayerControllable(playerid, true);
	RemovePlayerFromVehicle(playerid);
	g_VehicleRemoveTimer[playerid] = SetTimerEx("CheckVehicleRemoved" , 5800, false, "i", playerid);//
	return true;
}

stock SetPlayerHealthAC(playerid, Float: health)
{
	if(!IsPlayerConnected(playerid)) return true;
	g_PlayerHealth[playerid] = health; // Принимаем массив
	SetPlayerHealth(playerid, health); // Устанавливаем игроку жизни
	g_PlayerInfo[playerid][E_PLAYER_HEALTH] = health;
	new afkText[50];
	if(health < 30)
	{
		format(afkText,sizeof(afkText),"Здоровье: {E01B1B}%.0f",health);
		SetPlayerChatBubble(playerid,afkText,0x00FF40AA,10.0,10000);
	}
	else
	{
		format(afkText,sizeof(afkText),"Здоровье: {FFFF00}%.0f",health);
		SetPlayerChatBubble(playerid,afkText,0x00FF40AA,10.0,10000);
	}
	return true;
}

stock SetPlayerArmourAC(playerid, Float: armour)
{
	if(!IsPlayerConnected(playerid)) return true;
	g_PlayerArmour[playerid] = armour; // Принимаем массив
	SetPlayerArmour(playerid, armour); // Устанавливаем игроку жизни
	return true;
}

// audit anticheat: switches every Nex-AC check on / off for one player (the function returns -1 for a code out of range)
stock SetPlayerACEnabled(playerid, bool:enable)
{
	for(new code = 0; code < 100; code++)
	{
		if(EnableAntiCheatForPlayer(playerid, code, _:enable) == -1) break;
	}
	return 1;
}

stock CheckPlayerConnection(playerid)
{
	new playerIp[32];
	GetPlayerIp(playerid,playerIp,sizeof(playerIp));

	if(g_ConnectChecks{playerid} == 2)
	{
		SendClientMessage(playerid, CORANGE,"Вы были отсоеденены от сервера");
		KickPlayerDelayed(playerid);
		return true;
	}
	g_ConnectChecks{playerid} += 1;

	new ip[2][16];
	GetPlayerIp(playerid,ip[0],16);
	new x;
	foreach (new i : Player)
	{
		if(i == playerid) continue;
		GetPlayerIp(i,ip[1],16);
		if(!strcmp(ip[0], ip[1]))
		{
			x++;
			if(x > 3)
			{
				SendClientMessage(i, CORANGE,"Вы были отсоеденены от сервера. #102");
				KickPlayerDelayed(i);
				return true;
			}
		}
	}
	if(strfind(PLAYER_NAME(playerid), "[", true) != -1 || strfind(PLAYER_NAME(playerid), "]", true) != -1)
	{
		SendClientMessage(playerid, CORANGE,"Ошибка: В вашем имени слишком много недопустимых символов");
		KickPlayerDelayed(playerid);
		return true;
	}
	if(strfind(PLAYER_NAME(playerid), "CM_", true) != -1 || strfind(PLAYER_NAME(playerid), "_CM", true) != -1)
	{
		SendClientMessage(playerid, CORANGE,"Ошибка: В вашем имени используются запрещённые символы");
		KickPlayerDelayed(playerid);
		return true;
	}
	if(ContainsIpAddress(playerid, PLAYER_NAME(playerid)))
	{
		SendClientMessage(playerid, CORANGE,"Ошибка: В вашем имени слишком много цифр.");
		KickPlayerDelayed(playerid);
		return true;
	}
	new playerName[MAX_PLAYER_NAME],count;
	GetPlayerName(playerid,playerName,sizeof(playerName));
	for (new i, textLength = strlen(playerName); i < textLength; i++)
	{
		if (playerName[i] >= '0' && playerName[i] <= '9')
		{
			count++;
			if(count >= 2)
			{
				SendClientMessage(playerid, CUSAGE,"Ошибка: В вашем имени слишком много цифр. Цифры недопустимы в имени");
				KickPlayerDelayed(playerid);
				break;
			}
		}
	}
	if(IsIpAddress(PLAYER_NAME(playerid)) || ContainsWebSite(PLAYER_NAME(playerid)))
	{
		SendClientMessage(playerid, CUSAGE,"Ошибка: В вашем имени слишком много недопустимых символов.");
		KickPlayerDelayed(playerid);
		return true;
	}
	return true;
}

stock KickPlayerDelayed(playerid)
{
	SetTimerEx("OnKickDelayEnd", 200, false, "i", playerid);
	return true;
}

public OnKickDelayEnd(playerid) return Kick(playerid);
