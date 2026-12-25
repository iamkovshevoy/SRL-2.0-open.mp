#if defined _srl_job_loader_included
	#endinput
#endif
#define _srl_job_loader_included

#include <YSI_Coding\y_hooks>

static bag_delay[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	bag_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == main_pickup[42])
	{
		Dialog_Message(
			playerid,
			"{30C3F0}Информация о работе:",
			"\
			{3EB2F0}Информация:\n{FFFFFF}Здесь вы можете подработать грузчиком\n\n\
			В здании напротив вы найдете раздевалку,\n\
			А так же кассу, где вы будете получать деньги за работу.\n\
			Чтобы начать работу, необходимо переодеться в рабочую форму.\n\
			Далее, берите в вагоне мешок, и несите его на склад.\n\n\
			{11F020}- За один мешок вам будут платить 50$.\n- Работая на прораба - 100$.\n\
			{FFFFFF}Как только вы захотите завершить рабочий день,\n\
			Пройдите к кассе.\n",
			BUTTON_OK
		);

		return 1;
	}

	else if(pickupid == misc_pickup[6])
	{
		if(player_info[playerid][pd_job] == JOB_FOREMAN)
		{
			if(player_info[playerid][pd_faction] == F_NONE)
			{
				if(loader_job[playerid])
				{
					return SendClientMessage(
						playerid,
						0x00D900C8,
						"Подсказка:{FFFFFF} Получить прибыль с рабочего /getpayday [ID]"
					);
				}
			}
		}


		if(!loader_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы еще не устроились");


		if(loader_bag_count[playerid] == 0)
			return SendClientMessage(playerid, CGRADD, "Вы еще ничего не заработали.");


		GivePlayerMoneyAC(playerid, loader_bag_count[playerid] * 50);
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
		SendClientMessage(playerid, CYELLOW, "Вы заработали: $%i", loader_bag_count[playerid] * 50);


		job_foreman[playerid] = NO_TARGET;


		RemovePlayerAttachedObjects(playerid);
		SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");


		loader_job[playerid] = false;
		loader_bag_count[playerid] = 0;
		job_checkpoint[playerid] = 0;


		SetPlayerActiveSkin(playerid);
		DisablePlayerCP(playerid);


		return 1;
	}

	else if(pickupid == misc_pickup[7])
		return Dialog_Show(playerid, Dialog:JobHireB);

	return 1;
}


hook OnWorkPoint(playerid)
{
	if(loader_job[playerid])
	{
		if(job_checkpoint[playerid] == 1)
		{
			if(IsPlayerInRangeOfPoint(playerid, 2.0, 2230.3528, -2286.1353, 14.3751))
			{
				if(!IsPlayerInAnyVehicle(playerid))
				{
					bag_delay[playerid] = gettime() + 6;


					DisablePlayerCP(playerid);
					SetPlayerCP(playerid, 2172.4146, -2255.5405, 13.3041, 1.5);
					SetPlayerAttachedObject(playerid, 1, 2060, 1, 0.11, 0.36, 0.0, 0.0, 90.0);
					SetPlayerSpecialAction(playerid, SPECIAL_ACTION:25);


					job_checkpoint[playerid] = 2;
				}
			}
		}
	}


	if(job_checkpoint[playerid] == 2)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.0, 2172.4146, -2255.5405, 13.3041))
		{
			if(bag_delay[playerid] > gettime())
				return KickPlayerDelayed(playerid);


			if(!IsPlayerInAnyVehicle(playerid))
			{
				loader_bag_count[playerid]++;
				raw_materials[1] += 100;


				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				SendClientMessage(
					playerid,
					CGREEN,
					"{20E37E}Вы принесли {FFFFFF}1 {20E37E}мешок. Всего перенесено {ffffff}%i {20E37E}мешков",
					loader_bag_count[playerid]
				);
				DisablePlayerCP(playerid);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);


				if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
					RemovePlayerAttachedObject(playerid, 1);


				SetPlayerCP(playerid, 2230.3528, -2286.1353, 14.3751, 1.5);


				job_checkpoint[playerid] = 1;
			}
		}
	}


	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	DropLoaderBox(playerid);

	return 1;
}


hook OnSpawnReset(playerid)
{
	job_checkpoint[playerid] = 0;

	return 1;
}



stock DropLoaderBox(playerid)
{
	if(IsPlayerInGang(playerid))
	{
		if(carrying_materials[playerid])
		{
			if(player_info[playerid][pd_materials] >= 250)
				player_info[playerid][pd_materials] -= 250;


			RemovePlayerAttachedObject(playerid, 0);
			GameTextForPlayer(playerid, "~r~ Fail", 5000, 1);


			carrying_materials[playerid] = false;


			PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);


			return 1;
		}
	}

	return 1;
}



DialogCreate:JobHireB(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:JobHireB,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Устройство на работу:",
		"Вы хотите начать или завершить работу?",
		"Начать",
		"Закончить"
	);
}

DialogResponse:JobHireB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		if(player_info[playerid][pd_faction] != F_NONE)
			return SendClientMessage(playerid, CGRADD, "Вы состоите во фракции");


		if(loader_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже устроились");


		if(miner_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы работаете шахётром. Неоходимо уволиться");


		loader_job[playerid] = true;
		loader_bag_count[playerid] = 0;
		job_foreman[playerid] = NO_TARGET;
		job_checkpoint[playerid] = 1;


		if(player_info[playerid][pd_job] == JOB_FOREMAN)
		{
			SendClientMessage(
				playerid,
				0x00D900C8,
				"Нанимайте рабочих (( команда /gcontract [ID], и платите им за работу командой /getpayday [ID]"
			);
			SetPlayerSkin(playerid, 27);

			return 1;
		}


		SetPlayerCP(playerid, 2230.3528, -2286.1353, 14.3751, 1.5);

		new skin = random(2);

		if(skin == 1)
			SetPlayerSkin(playerid, 260);
		else
			SetPlayerSkin(playerid, 16);


		SendClientMessage(
			playerid,
			CBLUEE,
			"Рабочий день начат. Идите на красный маркер на радаре, чтобы начать работу."
		);
		SendClientMessage(playerid, 0x00D900C8, "За каждый перетащенный мешок, вы получаете 50$");
		SendClientMessage(
			playerid,
			0x00D900C8,
			"Работая по контракту на прораба, стоимость одного мешка будет составлять 100$"
		);


		pickup_checkpoint[playerid] = 0;


		return 1;
	}
	else
	{
		if(!loader_job[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы не устроены на работу");


		if(loader_bag_count[playerid] != 0)
			return SendClientMessage(playerid, CGRADD, "Вы должны получить зарплату в офисе");


		SendClientMessage(playerid, CBLUE, "Рабочий день завершен.");


		loader_job[playerid] = false;
		loader_bag_count[playerid] = 0;
		job_foreman[playerid] = NO_TARGET;
		job_checkpoint[playerid] = 0;


		SetPlayerActiveSkin(playerid);
		DisablePlayerCP(playerid);


		pickup_checkpoint[playerid] = 0;


		return 1;
	}
}



CMD:getpayday(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_job] != JOB_FOREMAN)
		return 1;


	if(!loader_job[playerid])
		return SendClientMessage(playerid, CGRADD, "Вы не вышли на работу.");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 2127.5701, -2275.1938, 20.6719))
		return SendClientMessage(playerid, CGRADD, "Зарплату выдавать можно только в офисе.");


	if(sscanf(params, "i", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} {FFFFFF}/getpayday [id игрока].");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(job_foreman[target_id] != playerid)
		return SendClientMessage(playerid, CGRADD, "Этот игрок не работает на Вас");


	if(!loader_job[target_id])
		return SendClientMessage(playerid, CGRADD, "Этот игрок не на работе.");


	if(loader_bag_count[target_id] == 0)
		return SendClientMessage(playerid, CGRADD, "Этот игрок не перенес ни одного мешка.");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(5.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	GivePlayerMoneyAC(target_id, loader_bag_count[target_id] * 100);
	SendClientMessage(
		target_id,
		-1,
		"Прораб: Вы получили {228B22}$%i {FFFFFF} за работу",
		loader_bag_count[target_id] * 100
	);
	GivePlayerMoneyAC(playerid, loader_bag_count[target_id] * 50);
	SendClientMessage(
		playerid,
		-1,
		" Ты получил {228B22}$%i{FFFFFF} от работы %s.",
		loader_bag_count[target_id] * 50,
		PlayerName(target_id)
	);


	loader_bag_count[playerid] = 0;
	loader_bag_count[target_id] = 0;


	return 1;
}
