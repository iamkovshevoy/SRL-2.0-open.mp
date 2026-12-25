#if defined _srl_job_miner_included
	#endinput
#endif
#define _srl_job_miner_included

#include <YSI_Coding\y_hooks>

forward MinerTimer(playerid);

static mine_delay[MAX_PLAYERS];

new miner_old_skin[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	mine_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == miner_pickup[0])
	{
		if(player_info[playerid][pd_faction] != F_NONE)
			return SendClientMessage(playerid, CGRADD, "Вы состоите в организации");


		if(loader_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже работаете грузчиком");


		if(miner_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже устроились");


		Dialog_Show(playerid, Dialog:JobHireA);


		return 1;
	}

	else if(pickupid == miner_pickup[1])
	{
		if(!miner_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы не устроены на работу.");


		carrying_ore[playerid] = false;
		miner_job[playerid] = false;
		mining_started[playerid] = false;


		SetPlayerSkin(playerid, miner_old_skin[playerid]);
		GivePlayerMoneyAC(playerid, ore_delivered_total[playerid] * 3);
		RemovePlayerAttachedObjects(playerid);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Рабочий день завершен. Ваш заработок: $%i",
			ore_delivered_total[playerid] * 3
		);


		miner_ore_amount[playerid] = 0;
		ore_delivered_total[playerid] = 0;


		DisablePlayerCP(playerid);


		miner_point_active[playerid] = false;


		if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
			RemovePlayerAttachedObject(playerid, 3);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 4))
			RemovePlayerAttachedObject(playerid, 4);


		return 1;
	}

	else if(pickupid == misc_pickup[12])
	{
		Dialog_Message(
			playerid,
			"{30C3F0}INFO:",
			"\
			{FFFFFF}Здесь вы можеет подработать шахтёром:\n\
			Для начала работы - переоденьтесь в рабочую форму.\n\n\
			За 1 кг добытой руды, вам заплатят: {3FF51B}3$\n\n\
			{FFFFFF}Добытая руда идёт на производство деталей для автомобилей\n\
			Если на складе нет руды, вы не сможете купить автомобиль в салоне",
			BUTTON_OK
		);

		return 1;
	}

	return 1;
}


hook OnMissionPoint(playerid)
{
	if(miner_point_active[playerid])
	{
		if(!IsPlayerInAnyVehicle(playerid))
		{
			if(miner_job[playerid])
			{
				if(!mining_started[playerid])
				{
					DisablePlayerCP(playerid);


					miner_point_active[playerid] = false;


					StartMining(playerid);


					return Y_HOOKS_BREAK_RETURN_0;
				}
			}
		}
	}


	if(mining_started[playerid])
	{
		if(mine_delay[playerid] > gettime())
			return (KickPlayerDelayed(playerid), Y_HOOKS_BREAK_RETURN_0);


		if(IsPlayerInAnyVehicle(playerid))
			return Y_HOOKS_BREAK_RETURN_0;


		DisablePlayerCP(playerid);


		miner_ore_amount[playerid] = 1 + random(60);
		ore_delivered_total[playerid] = ore_delivered_total[playerid] + miner_ore_amount[playerid];


		SendClientMessage(playerid, 0x00CC33AA, "Вы доставили в кузницу %i кг. руды", miner_ore_amount[playerid]);


		raw_materials[0] += miner_ore_amount[playerid];
		miner_ore_amount[playerid] = 0;
		carrying_ore[playerid] = false;
		mining_started[playerid] = false;


		ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
		SetPlayerCP(playerid, -1808.0415, -1649.4071, 23.6948, 5);


		miner_point_active[playerid] = true;


		if(IsPlayerAttachedObjectSlotUsed(playerid, 2))
			RemovePlayerAttachedObject(playerid, 2);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
			RemovePlayerAttachedObject(playerid, 3);


		SetPlayerAttachedObject(
			playerid,
			1,
			18634,
			6,
			0.078222,
			0.000000,
			0.110844,
			298.897308,
			264.126861,
			193.350555,
			1.000000,
			1.000000,
			1.000000
		);


		return Y_HOOKS_BREAK_RETURN_0;
	}


	return 1;
}


hook OnWorkPoint(playerid)
{
	if(miner_checkpoint_state[playerid] == 1)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.0, 600.4599, 868.0458, -42.9609))
		{
			DisablePlayerCP(playerid);
			ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, true, false, false, true, 1, SYNC_ALL);
			SetPlayerAttachedObject(playerid, 1, 2358, 1, 0.11, 0.36, 0.0, 0.0, 90.0);
			ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, true, false, false, true, 1, SYNC_ALL);
		}
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_SPRINT)
	{
		if(newkeys & KEY_JUMP)
			DropMinerCart(playerid);
	}


	if(newkeys & KEY_JUMP)
	{
		if(!(oldkeys & KEY_JUMP))
			DropMinerCart(playerid);
	}


	if(newkeys & KEY_SECONDARY_ATTACK || (newkeys & KEY_SUBMISSION && newkeys & KEY_SECONDARY_ATTACK))
		DropMinerCart(playerid);


	if(newkeys & KEY_FIRE)
		DropMinerCart(playerid);


	if(newkeys & KEY_SPRINT)
	{
		if(newkeys & KEY_JUMP)
			DropMinerCart(playerid);
	}


	if(newkeys == KEY_FIRE)
		DropMinerCart(playerid);


	if(newkeys & KEY_SECONDARY_ATTACK || (newkeys & KEY_SUBMISSION && newkeys & KEY_SECONDARY_ATTACK))
		DropMinerCart(playerid);


	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(miner_job[playerid])
	{
		SendClientMessage(
			playerid,
			CBLUE,
			"Рабочий день завершен. Вы заработали: $%i",
			ore_delivered_total[playerid] * 3
		);


		carrying_ore[playerid] = false;
		miner_job[playerid] = false;
		mining_started[playerid] = false;


		DisablePlayerCP(playerid);
		RemovePlayerAttachedObjects(playerid);
		GivePlayerMoneyAC(playerid, ore_delivered_total[playerid] * 3);


		miner_ore_amount[playerid] = 0;
		ore_delivered_total[playerid] = 0;
	}

	return 1;
}


public MinerTimer(playerid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	if(mining_started[playerid])
	{
		mine_delay[playerid] = gettime() + 6;


		TogglePlayerControllable(playerid, true);
		ApplyAnimation(playerid, "PED", "IDLE_chat", 4.1, false, false, false, true, 5150);


		carrying_ore[playerid] = true;


		if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			RemovePlayerAttachedObject(playerid, 1);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 2))
			RemovePlayerAttachedObject(playerid, 2);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
			RemovePlayerAttachedObject(playerid, 3);


		SetPlayerAttachedObject(
			playerid,
			2,
			1458,
			1,
			-1.034844,
			1.116571,
			-0.065124,
			76.480148,
			75.781570,
			280.952545,
			0.575599,
			0.604554,
			0.624122
		);
		SetPlayerAttachedObject(
			playerid,
			3,
			905,
			1,
			-0.275758,
			1.305280,
			0.000000,
			0.000000,
			0.000000,
			0.000000,
			1.000000,
			1.000000,
			1.000000
		);
		SetPlayerCP(playerid, -1867.5873, -1619.0695, 21.8362, 2.0);
	}


	return 1;
}



stock StartMining(playerid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	if(IsPlayerInRangeOfPoint(playerid, 25, -1803.2098, -1650.4337, 25.6140))
	{
		TogglePlayerControllable(playerid, false);
		ApplyAnimation(playerid, "SWORD", "sword_4", 4.1, true, true, true, false, 0);


		mining_started[playerid] = true;


		SetTimerEx("MinerTimer", 5000, false, "%i", playerid);


		return 1;
	}


	return 1;
}


stock DropMinerCart(playerid)
{
	if(carrying_ore[playerid])
	{
		carrying_ore[playerid] = false;


		SendClientMessage(playerid, CRED, "Вы сломали телегу");


		if(IsPlayerAttachedObjectSlotUsed(playerid, 2))
			RemovePlayerAttachedObject(playerid, 2);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 3))
			RemovePlayerAttachedObject(playerid, 3);


		DisablePlayerCP(playerid);


		mining_started[playerid] = false;


		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 1, SYNC_ALL);
		SetPlayerCP(playerid, -1808.0415, -1649.4071, 23.6948, 5);


		miner_point_active[playerid] = true;


		SetPlayerAttachedObject(
			playerid,
			1,
			18634,
			6,
			0.078222,
			0.000000,
			0.110844,
			298.897308,
			264.126861,
			193.350555,
			1.000000,
			1.000000,
			1.000000
		);
	}

	return 1;
}



DialogCreate:JobHireA(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:JobHireA,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Устройство на работу:",
		"Вы хотите устроиться шахтёром на шахту?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:JobHireA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_job] != JOB_NONE)
		return SendClientMessage(playerid, CGRADD, "Вы уже где-то работаете, уволиться с работы вы можете в мэрии");


	miner_job[playerid] = true;
	mining_started[playerid] = false;
	miner_old_skin[playerid] = GetPlayerSkin(playerid);


	SetPlayerSkin(playerid, 16);
	SetPlayerAttachedObject(
		playerid,
		1,
		18634,
		6,
		0.078222,
		0.000000,
		0.110844,
		298.897308,
		264.126861,
		193.350555,
		1.000000,
		1.000000,
		1.000000
	);
	SendClientMessage(playerid, CBLUEE, "Вы успешно устроились на работу шахтёра.");
	SendClientMessage(playerid, -1, "Для начала работы, идите на красный маркер на радаре");
	SetPlayerCP(playerid, -1802.3470, -1650.3729, 26.1166, 5);


	miner_point_active[playerid] = true;


	return 1;
}
