/*
	SRL - job/loader
	Грузчик
*/
#if defined _srl_job_loader_included
	#endinput
#endif
#define _srl_job_loader_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_BagDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_BagDelay[playerid] = 0;
	return 1;
}

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MainPickup[42])
	{
		Dialog_Message(playerid, "{30C3F0}Информация о работе:", "\
			{3EB2F0}Информация:\n{FFFFFF}Здесь вы можете подработать грузчиком\n\n\
			В здании напротив вы найдете раздевалку,\n\
			А так же кассу, где вы будете получать деньги за работу.\n\
			Чтобы начать работу, необходимо переодеться в рабочую форму.\n\
			Далее, берите в вагоне мешок, и несите его на склад.\n\n\
			{11F020}- За один мешок вам будут платить 50$.\n- Работая на прораба - 100$.\n\
			{FFFFFF}Как только вы захотите завершить рабочий день,\n\
			Пройдите к кассе.\n",
			BUTTON_OK);
		return true;
	}
	else if(pickupid == g_MiscPickup[6])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_FOREMAN && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_LoaderJob[playerid]) return SendClientMessage(playerid,0x00D900C8,"Подсказка:{FFFFFF} Получить прибыль с рабочего /getpayday [ID]");
		if(!g_LoaderJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы еще не устроились");
		if(g_LoaderBagCount[playerid] == 0) return SendClientMessage(playerid,CGRADD,"Вы еще ничего не заработали.");
		GivePlayerMoneyAC(playerid, g_LoaderBagCount[playerid]*50);
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0);
		SendClientMessage(playerid,CYELLOW,"Вы заработали: $%i",g_LoaderBagCount[playerid]*50);
		g_JobForeman[playerid] = NO_TARGET;
		RemovePlayerAttachedObjects(playerid);
		SendClientMessage(playerid,CBLUE,"Рабочий день завершен.");
		g_LoaderJob[playerid] = false; g_LoaderBagCount[playerid] = 0; g_JobCheckpoint[playerid] = 0;
		SetPlayerActiveSkin(playerid);
		DisablePlayerCP(playerid);
		return true;
	}
	else if(pickupid == g_MiscPickup[7]) return Dialog_Show(playerid, Dialog:JobHireB);
	return 1;
}

hook OnWorkPoint(playerid)
{
	if(g_LoaderJob[playerid])
	{
		if(g_JobCheckpoint[playerid] == 1 && IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				s_BagDelay[playerid] = gettime() + 6;
				DisablePlayerCP(playerid);
				SetPlayerCP(playerid,2172.4146,-2255.5405,13.3041,1.5);
				SetPlayerAttachedObject(playerid, 1 , 2060, 1,0.11,0.36,0.0,0.0,90.0);
				SetPlayerSpecialAction(playerid,SPECIAL_ACTION:25);
				g_JobCheckpoint[playerid] = 2;
			}
		}
	}
	if(g_JobCheckpoint[playerid] == 2  && IsPlayerInRangeOfPoint(playerid,2.0,2172.4146,-2255.5405,13.3041))
	{
		if(s_BagDelay[playerid] > gettime() ) return KickPlayerDelayed(playerid);
		if(!IsPlayerInAnyVehicle(playerid))
		{
			g_LoaderBagCount[playerid] ++;
			g_RawMaterials[1] +=100;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0);
			SendClientMessage(playerid,CGREEN,"{20E37E}Вы принесли {FFFFFF}1 {20E37E}мешок. Всего перенесено {ffffff}%i {20E37E}мешков",g_LoaderBagCount[playerid]);
			DisablePlayerCP(playerid);
			ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0,SYNC_ALL); // опустить ящик
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			SetPlayerCP(playerid,2230.3528,-2286.1353,14.3751,1.5);
			g_JobCheckpoint[playerid] = 1;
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
	g_JobCheckpoint[playerid] = 0;
	return 1;
}

DialogCreate:JobHireB(playerid)
{
	return Dialog_Open(playerid, Dialog:JobHireB, DIALOG_STYLE_MSGBOX, "{30C3F0}Устройство на работу:",
		"Вы хотите начать или завершить работу?",
		"Начать", "Закончить");
}

DialogResponse:JobHireB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return SendClientMessage(playerid,CGRADD,"Вы состоите во фракции");
		if(g_LoaderJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы уже устроились");
		if(g_MinerJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы работаете шахётром. Неоходимо уволиться");
		g_LoaderJob[playerid] = true; g_LoaderBagCount[playerid] = 0; g_JobForeman[playerid] = NO_TARGET; g_JobCheckpoint[playerid] = 1;
		if(g_PlayerInfo[playerid][E_PLAYER_JOB]==JOB_FOREMAN)
		{
			SendClientMessage(playerid,0x00D900C8,"Нанимайте рабочих (( команда /gcontract [ID], и платите им за работу командой /getpayday [ID]");
			SetPlayerSkin(playerid,27);
			return true;
		}
		SetPlayerCP(playerid,2230.3528,-2286.1353,14.3751,1.5);
		new skin = random(2);
		if(skin == 1) SetPlayerSkin(playerid,260);
		else SetPlayerSkin(playerid,16);
		SendClientMessage(playerid,CBLUEE,"Рабочий день начат. Идите на красный маркер на радаре, чтобы начать работу.");
		SendClientMessage(playerid,0x00D900C8,"За каждый перетащенный мешок, вы получаете 50$");
		SendClientMessage(playerid,0x00D900C8,"Работая по контракту на прораба, стоимость одного мешка будет составлять 100$");
		g_PickupCheckpoint[playerid] = 0;
		return true;
	}
	else
	{
		if(!g_LoaderJob[playerid]) return SendClientMessage(playerid,CGRADD,"Вы не устроены на работу");
		if(g_LoaderBagCount[playerid] != 0) return SendClientMessage(playerid,CGRADD,"Вы должны получить зарплату в офисе");
		SendClientMessage(playerid,CBLUE,"Рабочий день завершен.");
		g_LoaderJob[playerid] = false; g_LoaderBagCount[playerid] = 0; g_JobForeman[playerid] = NO_TARGET; g_JobCheckpoint[playerid] = 0;
		SetPlayerActiveSkin(playerid);
		DisablePlayerCP(playerid);
		g_PickupCheckpoint[playerid] = 0;
		return true;
	}
}

CMD:getpayday(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB]!=JOB_FOREMAN) return true;
	if(!g_LoaderJob[playerid])  return SendClientMessage(playerid,CGRADD, "Вы не вышли на работу.");
	if(!IsPlayerInRangeOfPoint(playerid,10.0,2127.5701,-2275.1938,20.6719))return SendClientMessage(playerid,CGRADD,"Зарплату выдавать можно только в офисе.");
	if(sscanf(params, "i", targetId)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} {FFFFFF}/getpayday [id игрока].");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid,CGRADD, MSG_PLAYER_NOT_FOUND); // audit bug: the id is typed by the player, it was used as an array index first
	if(g_JobForeman[targetId] != playerid) return SendClientMessage(playerid,CGRADD, "Этот игрок не работает на Вас");
	if(!g_LoaderJob[targetId]) return SendClientMessage(playerid,CGRADD, "Этот игрок не на работе.");
	if(g_LoaderBagCount[targetId] == 0) return SendClientMessage(playerid,CGRADD, "Этот игрок не перенес ни одного мешка.");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid,CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(5.0, playerid, targetId)) return SendClientMessage(playerid,CGRADD, MSG_TOO_FAR);
	GivePlayerMoneyAC(targetId, g_LoaderBagCount[targetId]*100); // audit bug: was g_LoaderBagCount[playerid] (the boss) and bypassed the money sync
	SendClientMessage(targetId,-1,"Прораб: Вы получили {228B22}$%i {FFFFFF} за работу",g_LoaderBagCount[targetId]*100);
	GivePlayerMoneyAC(playerid, g_LoaderBagCount[targetId]*50);
	SendClientMessage(playerid,-1," Ты получил {228B22}$%i{FFFFFF} от работы %s.",g_LoaderBagCount[targetId]*50, PLAYER_NAME(targetId));
	g_LoaderBagCount[playerid] = 0;
	g_LoaderBagCount[targetId] = 0;
	return true;
}

stock DropLoaderBox(playerid)
{
	if(IsPlayerInGang(playerid))
	{
		if(g_CarryingMaterials[playerid])
		{
			if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] >=250){ g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 250;}
			RemovePlayerAttachedObject(playerid,0);
			GameTextForPlayer(playerid, "~r~ Fail", 5000, 1);
			g_CarryingMaterials[playerid] = false;
			PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0);
			return true;
		}
	}
	return true;
}
