#if defined _srl_job_hotdog_included
	#endinput
#endif
#define _srl_job_hotdog_included

#include <YSI_Coding\y_hooks>



hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= hotdog_vehicles[0])
	{
		if(entered_vehicle <= hotdog_vehicles[6])
		{
			if(player_info[playerid][pd_job] == JOB_HOTDOG && player_info[playerid][pd_faction] == F_NONE)
			{
				if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
				{
					TogglePlayerControllable(playerid, false);
					Dialog_Open(
						playerid,
						Dialog:RentCar,
						DIALOG_STYLE_MSGBOX,
						"{30C3F0}Аренда машины:",
						"{FFFFFF}Стоимость аренды машины {27F535}500$",
						"Снять",
						BUTTON_CANCEL
					);
				}
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не работаете продавцом, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(has_hotdog_contract[playerid])
	{
		hotdog_seller_price[playerid] = 0;
		has_hotdog_contract[playerid] = false;
		hotdog_duty[playerid] = false;
		hotdog_contract[playerid] = NO_TARGET;
	}

	return 1;
}



CMD:sellhotdog(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_job] != JOB_HOTDOG)
		return SendClientMessage(playerid, CGRADD, "Вы не работаете продавцом");


	if(!has_hotdog_contract[playerid])
		return SendClientMessage(playerid, CGRADD, "Нельзя работать без контракта");


	if(!hotdog_duty[playerid])
		return SendClientMessage(playerid, CGRADD, "Вам нужно начать рабочий день: /duty.");


	if(business_info[hotdog_contract[playerid]][bd_products] < 5)
		return SendClientMessage(playerid, CGRADD, "У вашего партнёра закончились продукты.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellhotdog [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(hotdog_offer[target_id] != NO_TARGET)
		return SendClientMessage(playerid, CGRADD, "Данном игроку уже предложено купить хотдог.");


	if(IsPlayerNearHotDogStand(playerid) || GetVehicleModel(GetPlayerVehicleID(playerid)) == 588)
	{
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы предложили %s хотдог за $%i",
			PlayerName(target_id),
			hotdog_seller_price[playerid]
		);
		SendClientMessage(
			target_id,
			CBLUEE,
			"%s предлагает вам хотдог за $%i. Чтобы купить введите: {FFFFFF}/use hotdog",
			PlayerName(playerid),
			hotdog_seller_price[playerid]
		);


		hotdog_offer[target_id] = playerid;
		hotdog_offer_price[target_id] = hotdog_seller_price[playerid];


		format(string, sizeof string, "%s предлагает %s купить хот-дог", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не у киоска / в машине продажи хотдогов.");
}


CMD:hcontract(playerid, const params[])
{
	if(player_info[playerid][pd_job] != JOB_HOTDOG)
		return SendClientMessage(playerid, CGRADD, "Вы не продавец хотдогов.");


	if(has_hotdog_contract[playerid])
	{
		hotdog_seller_price[playerid] = 0;
		has_hotdog_contract[playerid] = false;


		SendClientMessage(
			playerid,
			CRED,
			"Вы разорвали контракт с {FFFFFF}%s",
			business_info[hotdog_contract[playerid]][bd_name]
		);


		hotdog_contract[playerid] = NO_TARGET;


		return 1;
	}


	for(new b = 0; b < sizeof business_info; b++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, business_info[b][bd_entrance_x], business_info[b][bd_entrance_y], business_info[b][bd_entrance_z]))
		{
			switch(b)
			{
				case 7, 8, 18, 21, 22, 25, 30, 31, 32, 16, 11, 17, 19, 20, 24, 26, 27, 29, 33, 9, 10:
				{
					if(business_info[b][bd_owner] == 0)
						return SendClientMessage(playerid, CGRADD, "У закусочной нет владельца");


					if(business_info[b][bd_products] <= 0)
						return SendClientMessage(playerid, CGRADD, "У закусоной нет продуктов");


					has_hotdog_contract[playerid] = true;
					hotdog_seller_price[playerid] = business_info[b][bd_goods_price];


					SendClientMessage(
						playerid,
						CGREEN,
						"Вы подписали контракт с закусочной {FFFFFF}%s",
						business_info[b][bd_name]
					);
					SendClientMessage(playerid, -1, "Цена продажи хотдога: {FFFFFF}$%i", hotdog_seller_price[playerid]);
					SendClientMessage(
						playerid,
						-1,
						"Половина суммы вашего заработка, будет уходить закусочной, с которой у вас контракт"
					);
					SendClientMessage(playerid, CGREEN, "Деньги за работу будут начислены по время зарплаты");


					hotdog_contract[playerid] = b;


					return 1;
				}

				default:
					SendClientMessage(playerid, CGRADD, "Вы не у закусочной");
			}
		}
	}


	return 1;
}
