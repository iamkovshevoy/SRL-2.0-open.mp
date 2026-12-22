/*
	SRL - job/miner
	Шахта
*/
#if defined _srl_job_miner_included
	#endinput
#endif
#define _srl_job_miner_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_MineDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_MineDelay[playerid] = 0;
	return 1;
}

// ----- данные модуля -----
new g_MinerOldSkin[MAX_PLAYERS];

//Public 45
forward MinerTimer(playerid);

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MinerPickup[0])
	{
		//if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return SendMe(playerid,CGRADD,"Вам нужен 2 уровень");
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_NONE) return SendClientMessage(playerid,CGRADD,"Вы состоите в организации");
		if(g_LoaderJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы уже работаете грузчиком");
		if(g_MinerJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы уже устроились");
		Dialog_Show(playerid, Dialog:JobHireA);
		return true;
	}
	else if(pickupid == g_MinerPickup[1])
	{
		if(!g_MinerJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы не устроены на работу.");
		g_CarryingOre[playerid] = false;
		g_MinerJob[playerid] = false;
		g_MiningStarted[playerid] = false;
		SetPlayerSkin(playerid, g_MinerOldSkin[playerid]);
		GivePlayerMoneyAC(playerid, g_OreDeliveredTotal[playerid]*3);
		RemovePlayerAttachedObjects(playerid);
		SendClientMessage(playerid,CBLUEE,"Рабочий день завершен. Ваш заработок: $%i",g_OreDeliveredTotal[playerid]*3);
		g_MinerOreAmount[playerid] = 0;
		g_OreDeliveredTotal[playerid] = 0;
		DisablePlayerCP(playerid);
		g_MinerPointActive[playerid] = false;
		if(IsPlayerAttachedObjectSlotUsed(playerid, 3)) RemovePlayerAttachedObject(playerid, 3);
		if(IsPlayerAttachedObjectSlotUsed(playerid, 4)) RemovePlayerAttachedObject(playerid, 4);
		return true;
	}
	else if(pickupid == g_MiscPickup[12])
	{
		Dialog_Message(playerid, "{30C3F0}INFO:", "\
			{FFFFFF}Здесь вы можеет подработать шахтёром:\n\
			Для начала работы - переоденьтесь в рабочую форму.\n\n\
			За 1 кг добытой руды, вам заплатят: {3FF51B}3$\n\n\
			{FFFFFF}Добытая руда идёт на производство деталей для автомобилей\n\
			Если на складе нет руды, вы не сможете купить автомобиль в салоне", BUTTON_OK);
		return true;
	}
	return 1;
}

hook OnMissionPoint(playerid)
{
	//--------------
	if(g_MinerPointActive[playerid])
	{
		if(!IsPlayerInAnyVehicle(playerid))
		{
			if(g_MinerJob[playerid] && !g_MiningStarted[playerid])
			{
				DisablePlayerCP(playerid);
				g_MinerPointActive[playerid] = false;
				StartMining(playerid);
				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}
	if(g_MiningStarted[playerid])
	{
		if(s_MineDelay[playerid] > gettime() ) return (KickPlayerDelayed(playerid), Y_HOOKS_BREAK_RETURN_0);
		if(IsPlayerInAnyVehicle(playerid)) return Y_HOOKS_BREAK_RETURN_0;
		DisablePlayerCP(playerid);
		g_MinerOreAmount[playerid] = 1+random(60);
		g_OreDeliveredTotal[playerid] = g_OreDeliveredTotal[playerid] + g_MinerOreAmount[playerid];
		SendClientMessage(playerid,0x00CC33AA,"Вы доставили в кузницу %i кг. руды",g_MinerOreAmount[playerid]);
		g_RawMaterials[0] += g_MinerOreAmount[playerid];
		g_MinerOreAmount[playerid] = 0;
		g_CarryingOre[playerid] = false;
		g_MiningStarted[playerid] = false;
		ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); // опустить ящик
		SetPlayerCP(playerid,-1808.0415,-1649.4071,23.6948,5);
		g_MinerPointActive[playerid] = true;
		if(IsPlayerAttachedObjectSlotUsed(playerid, 2)) RemovePlayerAttachedObject(playerid, 2);
		if(IsPlayerAttachedObjectSlotUsed(playerid, 3)) RemovePlayerAttachedObject(playerid, 3);
		SetPlayerAttachedObject( playerid, 1, 18634, 6, 0.078222, 0.000000, 0.110844, 298.897308, 264.126861, 193.350555, 1.000000, 1.000000, 1.000000 );
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

hook OnWorkPoint(playerid)
{
	if(g_MinerCheckpointState[playerid] == 1 && IsPlayerInRangeOfPoint(playerid, 2.0, 600.4599, 868.0458, -42.9609))
	{
		DisablePlayerCP(playerid);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,SYNC_ALL);
		SetPlayerAttachedObject(playerid, 1 , 2358, 1,0.11,0.36,0.0,0.0,90.0);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,SYNC_ALL);
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if((newkeys & KEY_SPRINT && newkeys & KEY_JUMP))
	{
		DropMinerCart(playerid);
	}
	if ((newkeys & KEY_JUMP) && !(oldkeys & KEY_JUMP))//джамп
	{
		DropMinerCart(playerid);
	}
	if(newkeys & KEY_SECONDARY_ATTACK  || (newkeys & KEY_SUBMISSION  && newkeys & KEY_SECONDARY_ATTACK ))
	{
		DropMinerCart(playerid);
	}
	if(newkeys & KEY_FIRE)
	{
		DropMinerCart(playerid);
	}
	//----------------------------------------------[ Ящики ]-------------------------
	if(newkeys & KEY_SPRINT && newkeys & KEY_JUMP)
	{
		DropMinerCart(playerid);
	}
	if(newkeys == KEY_FIRE)
	{
		DropMinerCart(playerid);
	}
	if(newkeys & KEY_SECONDARY_ATTACK  || (newkeys & KEY_SUBMISSION  && newkeys & KEY_SECONDARY_ATTACK ))
	{
		DropMinerCart(playerid);
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_MinerJob[playerid])
	{
		SendClientMessage(playerid,CBLUE,"Рабочий день завершен. Вы заработали: $%i",g_OreDeliveredTotal[playerid]*3);
		g_CarryingOre[playerid] = false;
		g_MinerJob[playerid] = false;
		g_MiningStarted[playerid] = false;
		DisablePlayerCP(playerid);
		RemovePlayerAttachedObjects(playerid);
		GivePlayerMoneyAC(playerid,g_OreDeliveredTotal[playerid]*3);
		g_MinerOreAmount[playerid] = 0;
		g_OreDeliveredTotal[playerid] = 0;
	}
	return 1;
}

DialogCreate:JobHireA(playerid)
{
	return Dialog_Open(playerid, Dialog:JobHireA, DIALOG_STYLE_MSGBOX, "{30C3F0}Устройство на работу:",
		"Вы хотите устроиться шахтёром на шахту?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:JobHireA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_NONE) return SendClientMessage(playerid, CGRADD, "Вы уже где-то работаете, уволиться с работы вы можете в мэрии");
	g_MinerJob[playerid] = true;
	g_MiningStarted[playerid] = false;
	g_MinerOldSkin[playerid] = GetPlayerSkin(playerid);
	SetPlayerSkin(playerid, 16);
	SetPlayerAttachedObject( playerid, 1, 18634, 6, 0.078222, 0.000000, 0.110844, 298.897308, 264.126861, 193.350555, 1.000000, 1.000000, 1.000000 );
	SendClientMessage(playerid,CBLUEE,"Вы успешно устроились на работу шахтёра.");
	SendClientMessage(playerid,-1,"Для начала работы, идите на красный маркер на радаре");
	SetPlayerCP(playerid,-1802.3470,-1650.3729,26.1166,5);
	g_MinerPointActive[playerid] = true;
	return true;
}

public MinerTimer(playerid)
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	if(g_MiningStarted[playerid])
	{
		s_MineDelay[playerid] = gettime() + 6;
		TogglePlayerControllable(playerid, true);
		ApplyAnimation(playerid,"PED","IDLE_chat",4.1,false,false,false,true,5150);
		g_CarryingOre[playerid] = true;
		if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);// забираем кирку
		if(IsPlayerAttachedObjectSlotUsed(playerid,2)) RemovePlayerAttachedObject(playerid,2);// забираем кирку и забираем обекты
		if(IsPlayerAttachedObjectSlotUsed(playerid,3)) RemovePlayerAttachedObject(playerid,3);// забираем кирку и забираем обекты
		SetPlayerAttachedObject(playerid,2, 1458, 1, -1.034844, 1.116571, -0.065124, 76.480148, 75.781570, 280.952545, 0.575599, 0.604554, 0.624122);// Дали телегу с камнем
		SetPlayerAttachedObject(playerid,3, 905, 1, -0.275758, 1.305280, 0.000000, 0.000000, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000);// Дали камень
		SetPlayerCP(playerid, -1867.5873,-1619.0695,21.8362, 2.0);
	}
	return true;
}

stock StartMining(playerid)
{
	if(g_IsLoggedIn[playerid] != true) return true;// Добыча металла
	if(!IsPlayerConnected(playerid)) return true;
	if(IsPlayerInRangeOfPoint(playerid, 25, -1803.2098,-1650.4337,25.6140))
	{
		TogglePlayerControllable(playerid, false);
		ApplyAnimation(playerid,"SWORD","sword_4",4.1,true,true,true,false,0);
		g_MiningStarted[playerid] = true;
		SetTimerEx("MinerTimer",5000,false,"%i",playerid);
		return true;
	}
	return true;
}

stock DropMinerCart(playerid)
{
	if(g_CarryingOre[playerid])
	{
		g_CarryingOre[playerid] = false;
		SendClientMessage(playerid, CRED, "Вы сломали телегу");
		if(IsPlayerAttachedObjectSlotUsed(playerid,2)) RemovePlayerAttachedObject(playerid,2);// забираем телегу
		if(IsPlayerAttachedObjectSlotUsed(playerid,3)) RemovePlayerAttachedObject(playerid,3);// забираем камень
		DisablePlayerCP(playerid);
		g_MiningStarted[playerid] = false;
		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,SYNC_ALL);
		SetPlayerCP(playerid,-1808.0415,-1649.4071,23.6948,5);
		g_MinerPointActive[playerid] = true;
		SetPlayerAttachedObject( playerid, 1, 18634, 6, 0.078222, 0.000000, 0.110844, 298.897308, 264.126861, 193.350555, 1.000000, 1.000000, 1.000000 );
	}
	return true;
}
