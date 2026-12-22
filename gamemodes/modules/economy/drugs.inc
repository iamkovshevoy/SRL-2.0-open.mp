/*
	SRL - economy/drugs
	Наркотики
*/
#if defined _srl_economy_drugs_included
	#endinput
#endif
#define _srl_economy_drugs_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_DrugsUseDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_DrugsUseDelay[playerid] = 0;
	return 1;
}

CMD:selldrugs(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (!IsPlayerInGang(playerid)) return    SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) { SendClientMessage(playerid, CGRADD, MSG_BAD_RANK); return true; }
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211) && GetPlayerVirtualWorld(playerid) ==1) return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	new needed;
	new amount;
	if(sscanf(params, "uii", targetId, needed, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /selldrugs [ID] [Число] [Цена]");
	if(needed < 1 || needed > 50) { SendClientMessage(playerid, CGRADD, "Вес не может быть меньше 1 и больше 50."); return true; }
	if(amount < 1 || amount > 5000) { SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 1 и больше $5000."); return true; }
	if(needed > g_PlayerInfo[playerid][E_PLAYER_DRUGS]) { SendClientMessage(playerid, CGRADD, "У вас нету столько наркотиков."); return true; }
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	SendClientMessage(playerid, CBLUEE, "Вы предложили %s купить %i грамм наркоты за $%i", PLAYER_NAME(targetId), needed, amount);
	SendClientMessage(targetId, CBLUEE, "Бандит: %s предложил(а) вам купить %i грамм наркоты за $%i",PLAYER_NAME(playerid), needed, amount);
	SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	g_DrugsOffer[targetId] = playerid;
	g_DrugsOfferPrice[targetId] = amount;
	g_DrugsOfferAmount[targetId] = needed;
	g_OfferType[targetId] = 2;
	format(string, sizeof(string), "%s предлагает %s купить наркотики",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:drugsprice(playerid, const params[]) // audit pawn.cmd
{
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == 0) return SendClientMessage(playerid, CGRADD, "Вы не лидер банды");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 330.6324, 1122.9980, 1083.8828)) return SendClientMessage(playerid, CGRADD, "Вы не в притоне");
	if(g_GangZoneInfo[33][E_GANGZONE_OWNER] !=g_PlayerInfo[playerid][E_PLAYER_FACTION])return SendClientMessage(playerid, CGRADD, "Притон не принадлежит вашей банде");
	new ammo;
	if(sscanf(params, "i", ammo)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /drugsprice [сумма]");
	if(ammo > 100 || ammo < 20) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 20 - 100$");
	g_DrugsPrice = ammo;
	SendClientMessage(playerid, CBLUEE, "Вы установили цену за 1 грамм наркотиков в размере $%i", g_DrugsPrice);
	return true;
}

CMD:buydrugs(playerid, const params[]) // audit pawn.cmd
{
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 330.6324, 1122.9980, 1083.8828)) return SendClientMessage(playerid, CGRADD, "Вы не у места покупки");
	new ammo;
	if(sscanf(params, "i", ammo)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /buydrugs [количество]");
		SendClientMessage(playerid, CBLUEE,  "Цена за 1 грамм наркотиков составляет $%i",g_DrugsPrice);
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammo*g_DrugsPrice)  return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
	if(g_PlayerInfo[playerid][E_PLAYER_DRUGS]+ammo > 1000) return SendClientMessage(playerid, CGRADD, "Нельзя купить больше 1000 грамм");
	if(ammo > 1000 || ammo < 1) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	switch(g_GangZoneInfo[33][E_GANGZONE_OWNER])
	{
		case 12: g_FactionBank[3] +=ammo*g_DrugsPrice;
		case 13: g_FactionBank[4] +=ammo*g_DrugsPrice;
		case 15: g_FactionBank[5] +=ammo*g_DrugsPrice;
		case 17: g_FactionBank[6] +=ammo*g_DrugsPrice;
		case 18: g_FactionBank[7] +=ammo*g_DrugsPrice;
	}
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] += ammo;
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammo*g_DrugsPrice;
	SendClientMessage(playerid, CBLUEE, "Вы купили %i грамм наркотиков за $%i", ammo,ammo*g_DrugsPrice);
	ApplyAnimation(playerid, "INT_SHOP", "shop_pay", 4.1, false, false, false, false,0,SYNC_ALL);
	return true;
}

CMD:dropdrugs(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_DRUGS]<=0) return SendClientMessage(playerid, CGRADD, "У вас нет наркотиков.");
	format(string,sizeof(string), "%s выбросил(a) все свои наркотики",PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] = 0;
	return true;
}

CMD:dropmats(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS]<=0) return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);
	format(string,sizeof(string), "%s выбросил(a) все свои материалы",PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_PlayerInfo[playerid][E_PLAYER_MATERIALS] = 0;
	if(g_CarryingMaterials[playerid])
	{
		g_ArmyMaterialsLoading[playerid] = 0;
		RemovePlayerAttachedObject(playerid,1);
		g_CarryingMaterials[playerid] = false;
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:0);
	}
	return true;
}

CMD:usedrugs(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211) && GetPlayerVirtualWorld(playerid) ==1) return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	if(s_DrugsUseDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Вы слишком часто употребляете, подождите 10 секунд.");
	new ammo;
	if(sscanf(params, "i", ammo)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /usedrugs [количество]");
	if(g_PlayerInfo[playerid][E_PLAYER_DRUGS] < ammo)  return SendClientMessage(playerid,CGRADD,"У вас нет столько наркотиков");
	if(ammo > 12 || ammo < 1) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 12");
	SendClientMessage(playerid,-1,"Вы употребили %i грамм(а) наркотиков",ammo);
	new Float:health;
	GetPlayerHealth(playerid, health);
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] -= ammo;
	if(health <= 160)
	{
		SetPlayerHealthAC(playerid, health + ammo*10);
		GameTextForPlayer(playerid, "~g~ +%i HP", 1000, 1, ammo*10);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 2000)
	{
		if(health > 120)
		{
			SetPlayerHealthAC(playerid, 120.0);
		}
	}
	else if (g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 3000)
	{
		if(health > 130)
		{
			SetPlayerHealthAC(playerid, 130.0);
		}
	}
	else if (g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 4000)
	{
		if(health > 140)
		{
			SetPlayerHealthAC(playerid, 140.0);
		}
	}
	else if (g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 5000)
	{
		if(health > 150)
		{
			SetPlayerHealthAC(playerid, 150.0);
		}
	}
	else if (g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] > 5000)
	{
		if(health > 160)
		{
			SetPlayerHealthAC(playerid, 160.0);
		}
	}
	SetPlayerDrunkLevel (playerid, ammo*500);
	if(g_DrugWithdrawal[playerid])
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid,"SMOKING","M_smk_drag",4.1,false,true,true,false,0,SYNC_ALL); }
		g_DrugWithdrawal[playerid] = false;
		g_StonedLevel[playerid] = 0;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 3000)
	{
		SetPlayerTime(playerid,12,0); //noon
		SetPlayerWeather(playerid, -68);
	}
	g_StonedLevel[playerid] += ammo;
	if(g_StonedLevel[playerid] >=25)
	{
		SendClientMessage(playerid, CREDD, "Вы приняли слишком много наркотиков! Передозировка");
		SendClientMessage(playerid, CYELLOW, "Примите наркотик или вызовите медика");
		g_DrugWithdrawal[playerid] = true;
	}
	KillTimer(g_DrugsTimer[playerid]);
	g_DrugsTimer[playerid] =  SetTimerEx("EndDrugsEffect" , 120000, false, "i", playerid);//
	SetPlayerChatBubble(playerid,"употребил(a) наркотики",CPURPLE,20.0,10000);
	format(string, sizeof(string), "%s употребил(а) наркотики",PLAYER_NAME(playerid));
	SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] += ammo;
	s_DrugsUseDelay[playerid] = gettime() + 10;
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) { ApplyAnimation(playerid,"SMOKING","M_smk_drag",4.1,false,false,false,false,0,SYNC_ALL); }
	return true;
}
