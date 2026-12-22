/*
	SRL - job/hotdog
	Продавец хот-догов
*/
#if defined _srl_job_hotdog_included
	#endinput
#endif
#define _srl_job_hotdog_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Хотдоги машины ] ---------------------------------------------
	if(enteredVehicle >= g_HotdogVehicles[0] && enteredVehicle <= g_HotdogVehicles[6])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_HOTDOG && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
		{
			if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
			{
				TogglePlayerControllable(playerid, false);
				Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины:", "{FFFFFF}Стоимость аренды машины {27F535}500$", "Снять", BUTTON_CANCEL);
			}
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не работаете продавцом, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_HasHotdogContract[playerid])
	{
		g_HotdogSellerPrice[playerid] = 0;
		g_HasHotdogContract[playerid] = false;
		g_HotdogDuty[playerid] = false;
		g_HotdogContract[playerid] = NO_TARGET;
	}
	return 1;
}

CMD:sellhotdog(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_HOTDOG) return SendClientMessage(playerid, CGRADD, "Вы не работаете продавцом");
	if(!g_HasHotdogContract[playerid]) return SendClientMessage(playerid, CGRADD, "Нельзя работать без контракта");
	if(!g_HotdogDuty[playerid] ) return  SendClientMessage(playerid, CGRADD, "Вам нужно начать рабочий день: /duty.");
	if(g_BusinessInfo[g_HotdogContract[playerid]][E_BUSINESS_PRODUCTS] < 5) return SendClientMessage(playerid, CGRADD, "У вашего партнёра закончились продукты.");
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellhotdog [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_HotdogOffer[targetId] != NO_TARGET) return SendClientMessage(playerid, CGRADD, "Данном игроку уже предложено купить хотдог.");
	if(IsPlayerNearHotDogStand(playerid) || GetVehicleModel(GetPlayerVehicleID(playerid)) == 588)
	{
		SendClientMessage(playerid, CBLUEE,"Вы предложили %s хотдог за $%i",PLAYER_NAME(targetId),g_HotdogSellerPrice[playerid]);
		SendClientMessage(targetId, CBLUEE, "%s предлагает вам хотдог за $%i. Чтобы купить введите: {FFFFFF}/use hotdog",PLAYER_NAME(playerid),g_HotdogSellerPrice[playerid]);
		g_HotdogOffer[targetId] = playerid;
		g_HotdogOfferPrice[targetId] = g_HotdogSellerPrice[playerid];
		format(string, sizeof(string), "%s предлагает %s купить хот-дог",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Вы не у киоска / в машине продажи хотдогов.");
}

CMD:hcontract(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_HOTDOG) return SendClientMessage(playerid,CGRADD,"Вы не продавец хотдогов.");
	if(g_HasHotdogContract[playerid])
	{
		g_HotdogSellerPrice[playerid] = 0;
		g_HasHotdogContract[playerid] = false;
		SendClientMessage(playerid,CRED,"Вы разорвали контракт с {FFFFFF}%s",g_BusinessInfo[g_HotdogContract[playerid]][E_BUSINESS_NAME]);
		g_HotdogContract[playerid] = NO_TARGET;
		return true;
	}
	for(new b = 0; b < sizeof(g_BusinessInfo); b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[b][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Z]))
		{
			switch(b)
			{
				case 7,8,18,21,22,25,30,31,32,16,11,17,19,20,24,26,27,29,33,9,10:
					{
						if(g_BusinessInfo[b][E_BUSINESS_OWNER] == 0) return SendClientMessage(playerid,CGRADD,"У закусочной нет владельца");
						if(g_BusinessInfo[b][E_BUSINESS_PRODUCTS] <=0) return SendClientMessage(playerid,CGRADD,"У закусоной нет продуктов");
						g_HasHotdogContract[playerid] = true;
						g_HotdogSellerPrice[playerid] = g_BusinessInfo[b][E_BUSINESS_GOODS_PRICE];
						SendClientMessage(playerid,CGREEN,"Вы подписали контракт с закусочной {FFFFFF}%s", g_BusinessInfo[b][E_BUSINESS_NAME]);
						SendClientMessage(playerid,-1,"Цена продажи хотдога: {FFFFFF}$%i", g_HotdogSellerPrice[playerid]);
						SendClientMessage(playerid,-1,"Половина суммы вашего заработка, будет уходить закусочной, с которой у вас контракт");
						SendClientMessage(playerid,CGREEN,"Деньги за работу будут начислены по время зарплаты");
						g_HotdogContract[playerid]= b;
						return true;
					}
				default: SendClientMessage(playerid,CGRADD,"Вы не у закусочной");
			}
		}
	}
	return true;
}
