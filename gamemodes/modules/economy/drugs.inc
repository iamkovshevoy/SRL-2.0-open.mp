#if defined _srl_economy_drugs_included
	#endinput
#endif
#define _srl_economy_drugs_included

#include <YSI_Coding\y_hooks>

static drugs_use_delay[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	drugs_use_delay[playerid] = 0;

	return 1;
}



CMD:selldrugs(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_rank] < 3)
	{
		SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);

		return 1;
	}


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211))
	{
		if(GetPlayerVirtualWorld(playerid) == 1)
			return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	}


	new
		needed,
		amount;

	if(sscanf(params, "uii", target_id, needed, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /selldrugs [ID] [Число] [Цена]");


	if(needed < 1 || needed > 50)
	{
		SendClientMessage(playerid, CGRADD, "Вес не может быть меньше 1 и больше 50.");

		return 1;
	}


	if(amount < 1 || amount > 5000)
	{
		SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 1 и больше $5000.");

		return 1;
	}


	if(needed > player_info[playerid][pd_drugs])
	{
		SendClientMessage(playerid, CGRADD, "У вас нету столько наркотиков.");

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы предложили %s купить %i грамм наркоты за $%i",
		PlayerName(target_id),
		needed,
		amount
	);
	SendClientMessage(
		target_id,
		CBLUEE,
		"Бандит: %s предложил(а) вам купить %i грамм наркоты за $%i",
		PlayerName(playerid),
		needed,
		amount
	);
	SendClientMessage(target_id, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");


	drugs_offer[target_id] = playerid;
	drugs_offer_price[target_id] = amount;
	drugs_offer_amount[target_id] = needed;
	offer_type[target_id] = 2;


	format(string, sizeof string, "%s предлагает %s купить наркотики", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:drugsprice(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_leader] == 0)
		return SendClientMessage(playerid, CGRADD, "Вы не лидер банды");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, 330.6324, 1122.9980, 1083.8828))
		return SendClientMessage(playerid, CGRADD, "Вы не в притоне");


	if(gang_zone_info[33][gd_owner] != player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Притон не принадлежит вашей банде");


	new ammo;

	if(sscanf(params, "i", ammo))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /drugsprice [сумма]");


	if(ammo > 100 || ammo < 20)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 20 - 100$");


	drugs_price = ammo;

	SendClientMessage(playerid, CBLUEE, "Вы установили цену за 1 грамм наркотиков в размере $%i", drugs_price);


	return 1;
}


CMD:buydrugs(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 330.6324, 1122.9980, 1083.8828))
		return SendClientMessage(playerid, CGRADD, "Вы не у места покупки");


	new ammo;

	if(sscanf(params, "i", ammo))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /buydrugs [количество]");
		SendClientMessage(playerid, CBLUEE, "Цена за 1 грамм наркотиков составляет $%i", drugs_price);

		return 1;
	}


	if(player_info[playerid][pd_cash] < ammo * drugs_price)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(player_info[playerid][pd_drugs] + ammo > 1000)
		return SendClientMessage(playerid, CGRADD, "Нельзя купить больше 1000 грамм");


	if(ammo > 1000 || ammo < 1)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	switch(gang_zone_info[33][gd_owner])
	{
		case 12:
			faction_bank[3] += ammo * drugs_price;

		case 13:
			faction_bank[4] += ammo * drugs_price;

		case 15:
			faction_bank[5] += ammo * drugs_price;

		case 17:
			faction_bank[6] += ammo * drugs_price;

		case 18:
			faction_bank[7] += ammo * drugs_price;
	}


	player_info[playerid][pd_drugs] += ammo;
	player_info[playerid][pd_cash] -= ammo * drugs_price;


	SendClientMessage(playerid, CBLUEE, "Вы купили %i грамм наркотиков за $%i", ammo, ammo * drugs_price);
	ApplyAnimation(playerid, "INT_SHOP", "shop_pay", 4.1, false, false, false, false, 0, SYNC_ALL);


	return 1;
}


CMD:dropdrugs(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_drugs] <= 0)
		return SendClientMessage(playerid, CGRADD, "У вас нет наркотиков.");


	format(string, sizeof string, "%s выбросил(a) все свои наркотики", PlayerName(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	player_info[playerid][pd_drugs] = 0;


	return 1;
}


CMD:dropmats(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_materials] <= 0)
		return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


	format(string, sizeof string, "%s выбросил(a) все свои материалы", PlayerName(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	player_info[playerid][pd_materials] = 0;


	if(carrying_materials[playerid])
	{
		army_materials_loading[playerid] = 0;


		RemovePlayerAttachedObject(playerid, 1);


		carrying_materials[playerid] = false;


		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
	}


	return 1;
}


CMD:usedrugs(playerid, const params[])
{
	new string[160];

	if(Iter_Contains(PaintballPlayer, playerid))
		return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211))
	{
		if(GetPlayerVirtualWorld(playerid) == 1)
			return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	}


	if(drugs_use_delay[playerid] > gettime())
		return SendClientMessage(playerid, CGRADD, "Вы слишком часто употребляете, подождите 10 секунд.");


	new ammo;

	if(sscanf(params, "i", ammo))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /usedrugs [количество]");


	if(player_info[playerid][pd_drugs] < ammo)
		return SendClientMessage(playerid, CGRADD, "У вас нет столько наркотиков");


	if(ammo > 12 || ammo < 1)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 12");


	SendClientMessage(playerid, -1, "Вы употребили %i грамм(а) наркотиков", ammo);

	new Float:health;

	GetPlayerHealth(playerid, health);


	player_info[playerid][pd_drugs] -= ammo;


	if(health <= 160)
	{
		SetPlayerHealthAC(playerid, health + ammo * 10);
		GameTextForPlayer(playerid, "~g~ +%i HP", 1000, 1, ammo * 10);
	}


	if(player_info[playerid][pd_drug_addiction] < 2000)
	{
		if(health > 120)
			SetPlayerHealthAC(playerid, 120.0);
	}

	else if(player_info[playerid][pd_drug_addiction] < 3000)
	{
		if(health > 130)
			SetPlayerHealthAC(playerid, 130.0);
	}

	else if(player_info[playerid][pd_drug_addiction] < 4000)
	{
		if(health > 140)
			SetPlayerHealthAC(playerid, 140.0);
	}

	else if(player_info[playerid][pd_drug_addiction] < 5000)
	{
		if(health > 150)
			SetPlayerHealthAC(playerid, 150.0);
	}

	else if(player_info[playerid][pd_drug_addiction] > 5000)
	{
		if(health > 160)
			SetPlayerHealthAC(playerid, 160.0);
	}


	SetPlayerDrunkLevel(playerid, ammo * 500);


	if(drug_withdrawal[playerid])
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
			ApplyAnimation(playerid, "SMOKING", "M_smk_drag", 4.1, false, true, true, false, 0, SYNC_ALL);


		drug_withdrawal[playerid] = false;
		stoned_level[playerid] = 0;
	}


	if(player_info[playerid][pd_drug_addiction] < 3000)
	{
		SetPlayerTime(playerid, 12, 0);
		SetPlayerWeather(playerid, -68);
	}


	stoned_level[playerid] += ammo;

	if(stoned_level[playerid] >= 25)
	{
		SendClientMessage(playerid, CREDD, "Вы приняли слишком много наркотиков! Передозировка");
		SendClientMessage(playerid, CYELLOW, "Примите наркотик или вызовите медика");


		drug_withdrawal[playerid] = true;
	}


	KillTimer(drugs_timer[playerid]);


	drugs_timer[playerid] = SetTimerEx("EndDrugsEffect", 120000, false, "i", playerid);


	SetPlayerChatBubble(playerid, "употребил(a) наркотики", CPURPLE, 20.0, 10000);
	format(string, sizeof string, "%s употребил(а) наркотики", PlayerName(playerid));
	SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	player_info[playerid][pd_drug_addiction] += ammo;
	drugs_use_delay[playerid] = gettime() + 10;


	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		ApplyAnimation(playerid, "SMOKING", "M_smk_drag", 4.1, false, false, false, false, 0, SYNC_ALL);


	return 1;
}
