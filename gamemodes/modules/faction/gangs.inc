#if defined _srl_faction_gangs_included
	#endinput
#endif
#define _srl_faction_gangs_included

#include <YSI_Coding\y_hooks>

static materials_delay[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	materials_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new string[100];

	if(pickupid == drugs_pickup[1])
	{
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 318.2598, 1118.8209, 1083.8828);
		SetPlayerFacingAngle(playerid, 2.7967);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == drugs_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2168.0977, -1673.5548, 15.0826);
		SetPlayerFacingAngle(playerid, 217.7220);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid >= army_materials_pickup[0] && pickupid <= army_materials_pickup[9])
	{
		if(!IsPlayerInGang(playerid))
			return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


		if(materials_storage[13] < 100)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		if(materials_delay[playerid] > gettime())
		{
			format(string, sizeof string, "[Античит] %s[%i] кикнут 'Cleo Mаты'", PlayerName(playerid), playerid);
			SendAdminMessage(CORANGE, string, 1);
			SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #900");
			KickPlayerDelayed(playerid);

			return 1;
		}


		if(player_info[playerid][pd_materials] + 100 > 1000)
			return SendClientMessage(playerid, CGRADD, "Вы не можете унести больше");


		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");


		materials_storage[13] -= 100;
		player_info[playerid][pd_materials] += 100;
		materials_delay[playerid] = gettime() + 3;


		return 1;
	}

	else if(pickupid >= army_sf_materials_pickup[0] && pickupid <= army_sf_materials_pickup[2])
	{
		if(!IsPlayerInGang(playerid))
			return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


		if(materials_storage[0] < 100)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		if(materials_delay[playerid] > gettime())
		{
			format(string, sizeof string, "[Античит] %s[%i] кикнут 'Cleo Mаты'", PlayerName(playerid), playerid);
			SendAdminMessage(CORANGE, string, 1);
			SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9003");
			KickPlayerDelayed(playerid);

			return 1;
		}


		if(player_info[playerid][pd_materials] + 100 > 1000)
			return SendClientMessage(playerid, CGRADD, "Вы не можете унести больше");


		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");


		materials_storage[0] -= 100;
		player_info[playerid][pd_materials] += 100;
		materials_delay[playerid] = gettime() + 3;


		return 1;
	}

	else if(pickupid == vagos_pickup[0])
	{
		SetPlayerCP(playerid, 300.4796, 305.7785, 1003.5391, 1.0);


		keep_checkpoint[playerid] = true;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 4);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 302.3452, 310.3325, 1003.3047);
		SetPlayerFacingAngle(playerid, 260.9478);


		return 1;
	}

	else if(pickupid == vagos_pickup[1])
	{
		DisablePlayerCP(playerid);


		keep_checkpoint[playerid] = false;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 2260.7598, -1021.0800, 59.2799);
		SetPlayerFacingAngle(playerid, 173.2245);


		return 1;
	}

	else if(pickupid == rifa_pickup[0])
	{
		keep_checkpoint[playerid] = true;


		SetPlayerCP(playerid, 2818.5454, -1173.1067, 1025.5703, 1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 8);
		SetPlayerPosAC(playerid, 2807.6326, -1171.4982, 1025.5703);
		SetPlayerFacingAngle(playerid, 1.9501);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == rifa_pickup[1])
	{
		DisablePlayerCP(playerid);


		keep_checkpoint[playerid] = false;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2185.2607, -1811.8113, 13.5469);
		SetPlayerFacingAngle(playerid, 3.2586);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == grove_pickup[1])
	{
		keep_checkpoint[playerid] = true;


		SetPlayerCP(playerid, 2492.0986, -1710.9407, 1014.7422, 1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 2496.1580, -1694.5743, 1014.7422);
		SetPlayerFacingAngle(playerid, 177.8856);
		SetPlayerVirtualWorld(playerid, 1);


		return 1;
	}

	else if(pickupid == grove_pickup[0])
	{
		DisablePlayerCP(playerid);


		keep_checkpoint[playerid] = false;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2495.1199, -1688.3727, 13.7653);
		SetPlayerFacingAngle(playerid, 4.2929);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == aztecas_pickup[0])
	{
		keep_checkpoint[playerid] = true;


		SetPlayerCP(playerid, -45.9193, 1401.2159, 1084.4370, 1.0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 8);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, -42.7200, 1408.0604, 1084.4297);
		SetPlayerFacingAngle(playerid, 359.3785);


		return 1;
	}

	else if(pickupid == aztecas_pickup[1])
	{
		DisablePlayerCP(playerid);


		keep_checkpoint[playerid] = false;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 1667.7374, -2109.9124, 13.5469);
		SetPlayerFacingAngle(playerid, 212.4983);


		return 1;
	}

	else if(pickupid == ballas_pickup[0])
	{
		DisablePlayerCP(playerid);


		keep_checkpoint[playerid] = false;


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 2087.3442, -1166.4790, 25.4412);
		SetPlayerFacingAngle(playerid, 93.1451);


		return 1;
	}

	else if(pickupid == ballas_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, -68.6755, 1353.7490, 1080.2109);
		SetPlayerFacingAngle(playerid, 359.2102);
		SetPlayerCP(playerid, -71.5424, 1366.1405, 1080.2185, 1.0);


		keep_checkpoint[playerid] = true;


		return 1;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle == gang_materials_vehicles[4])
	{
		if(player_info[playerid][pd_faction] == F_BALLAS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(
				playerid,
				0xD2D200AA,
				"- Всего: %i м.",
				vehicle_gang_materials[GetPlayerVehicleID(playerid)]
			);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");

			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Ballas Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle == gang_materials_vehicles[1])
	{
		if(player_info[playerid][pd_faction] == F_GROVE)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(
				playerid,
				0xD2D200AA,
				"- Всего: %i м.",
				vehicle_gang_materials[GetPlayerVehicleID(playerid)]
			);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");

			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Grove Street Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle == gang_materials_vehicles[2])
	{
		if(player_info[playerid][pd_faction] == F_AZTECAS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(
				playerid,
				0xD2D200AA,
				"- Всего: %i м.",
				vehicle_gang_materials[GetPlayerVehicleID(playerid)]
			);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");

			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(
				playerid,
				CGRADD,
				"Вы не состоите в Varios Los Aztecas Gang, данный транспорт вам недоступен"
			);
			RemovePlayerFromVehicleAC(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle == gang_materials_vehicles[0])
	{
		if(player_info[playerid][pd_faction] == F_VAGOS)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(
				playerid,
				0xD2D200AA,
				"- Всего: %i м.",
				vehicle_gang_materials[GetPlayerVehicleID(playerid)]
			);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");

			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(
				playerid,
				CGRADD,
				"Вы не состоите в Los Santos Vagos Gang, данный транспорт вам недоступен"
			);
			RemovePlayerFromVehicleAC(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle == gang_materials_vehicles[3])
	{
		if(player_info[playerid][pd_faction] == F_RIFA)
		{
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(
				playerid,
				0xD2D200AA,
				"- Всего: %i м.",
				vehicle_gang_materials[GetPlayerVehicleID(playerid)]
			);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");

			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в The Rifa Gang, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle >= ballas_vehicles[0])
	{
		if(entered_vehicle <= ballas_vehicles[5])
		{
			if(player_info[playerid][pd_faction] != F_BALLAS)
			{
				SendClientMessage(
					playerid,
					CGRADD,
					"Вы не состоите в The Ballas Gang, данный транспорт вам недоступен"
				);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= grove_vehicles[0])
	{
		if(entered_vehicle <= grove_vehicles[5])
		{
			if(player_info[playerid][pd_faction] != F_GROVE)
			{
				SendClientMessage(
					playerid,
					CGRADD,
					"Вы не состоите в Grove Street Gang, данный транспорт вам недоступен"
				);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= aztecas_vehicles[0])
	{
		if(entered_vehicle <= aztecas_vehicles[5])
		{
			if(player_info[playerid][pd_faction] != F_AZTECAS)
			{
				SendClientMessage(
					playerid,
					CGRADD,
					"Вы не состоите в Varios Los Aztecas Gang, данный транспорт вам недоступен"
				);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= vagos_vehicles[0])
	{
		if(entered_vehicle <= vagos_vehicles[4])
		{
			if(player_info[playerid][pd_faction] != F_VAGOS)
			{
				SendClientMessage(
					playerid,
					CGRADD,
					"Вы не состоите в Los Santos Vagos Gang, данный транспорт вам недоступен"
				);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= rifa_vehicles[0])
	{
		if(entered_vehicle <= rifa_vehicles[5])
		{
			if(player_info[playerid][pd_faction] != F_RIFA)
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в The Rifa Gang, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}


hook OnPlayerKill(playerid, killerid)
{
	if(IsPlayerInGang(killerid))
	{
		if(IsPlayerInArmy(playerid))
		{
			if(GetPlayerSkin(playerid) == 287)
			{
				new in_gang_zone = IsPlayerInGangTerritory(playerid);

				for(new i = 1; i < sizeof gang_zone_info; i++)
				{
					if(in_gang_zone || IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
					{
						army_uniform[killerid] = true;
						player_info[playerid][pd_uniform_skin] = 252;


						SendClientMessage(
							playerid,
							CYELLOW,
							"Вы потеряли армейскую форму! Посетите магазин одежды, чтобы переодеться."
						);
						SendClientMessage(
							killerid,
							CBLUEE,
							"Вы получили армейскую форму. Введите: /switchskin, чтобы переодеться."
						);
						GivePlayerRankPoint(killerid);


						return Y_HOOKS_BREAK_RETURN_0;
					}
				}
			}
		}
	}


	if(IsPlayerInGang(killerid))
	{
		if(IsPlayerInPoliceOrFbi(playerid))
		{
			new in_gang_zone = IsPlayerInGangTerritory(playerid);

			for(new i = 1; i < sizeof gang_zone_info; i++)
			{
				if(in_gang_zone || IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]))
				{
					if(on_duty[playerid])
					{
						player_info[killerid][pd_lockpicks] += 1;


						SendClientMessage(playerid, CYELLOW, "Вы потеряли ключ от камеры.");
						SendClientMessage(
							killerid,
							CYELLOW,
							"Вы забрали у полицейского ключ от камеры. Используйте: /escape, когда будете в тюрьме / наручниках."
						);
						GivePlayerRankPoint(killerid);


						return Y_HOOKS_BREAK_RETURN_0;
					}
				}
			}
		}
	}


	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(!IsPlayerInGang(playerid))
		return 1;


	keep_checkpoint[playerid] = true;


	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS:
		{
			SetPlayerCP(playerid, -71.5424, 1366.1405, 1080.2185, 1.0);
			SpawnPlayerAt(playerid, -60.0011, 1364.6802, 1080.2109, 89.0332, 6, 0);
		}

		case F_VAGOS:
		{
			SetPlayerCP(playerid, 300.4796, 305.7785, 1003.5391, 1.0);
			SpawnPlayerAt(playerid, 301.5627, 303.5082, 999.1484, 0.7062, 4, 0);
		}

		case F_GROVE:
		{
			SetPlayerCP(playerid, 2492.0986, -1710.9407, 1014.7422, 1.0);
			SpawnPlayerAt(playerid, 2496.012939, -1708.923217, 1014.742187, 0.191693, 3, 1);
		}

		case F_AZTECAS:
		{
			SetPlayerCP(playerid, -45.9193, 1401.2159, 1084.4370, 1.0);
			SpawnPlayerAt(playerid, -50.4165, 1400.4911, 1084.4297, 357.4684, 8, 0);
		}

		case F_RIFA:
		{
			SetPlayerCP(playerid, 2818.5454, -1173.1067, 1025.5703, 1.0);
			SpawnPlayerAt(playerid, 2807.7693, -1167.2642, 1025.5703, 180.2151, 8, 0);
		}
	}


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerGreet(playerid, word)
{
	if(word == GREET_SALUTE)
		return 1;


	new string[64];

	switch(player_info[playerid][pd_faction])
	{
		case F_VAGOS:
			string = "показал(a) распальцовку Los Santos Vagos Gang";

		case F_GROVE:
			string = "показал(a) распальцовку Grove Street Gang";

		case F_AZTECAS:
			string = "показал(a) распальцовку Varios Los Aztecas Gang";

		case F_BALLAS:
			string = "показал(a) распальцовку The Ballas Gang";

		case F_RIFA:
			string = "показал(a) распальцовку The Rifa Gang";

		default:
			return 1;
	}


	PlayerEmote(playerid, string);


	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		if(!IsPlayerPlayingAnimation(playerid, "handscower"))
			ApplyAnimation(playerid, "GHANDS", "gsign1LH", 4.0, false, false, false, false, 0, SYNC_ALL);
	}


	return Y_HOOKS_BREAK_RETURN_0;
}



stock IsPlayerInGang(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS, F_VAGOS, F_GROVE, F_AZTECAS, F_RIFA:
			return 1;
	}

	return 0;
}


stock SendGangMessage(color, const string[])
{
	foreach(new i : Player)
	{
		if(!is_logged_in[i])
			continue;


		if(IsPlayerInGang(i))
		{
			if(!faction_chat_disabled[i])
				SendClientMessage(i, color, string);
		}
	}

	return 1;
}


stock GetGangName(faction)
{
	new string[30];

	switch(faction)
	{
		case 15:
			format(string, sizeof string, "Grove Street Gang");

		case 17:
			format(string, sizeof string, "Los Aztecas Gang");

		case 12:
			format(string, sizeof string, "The Ballas Gang");

		case 18:
			format(string, sizeof string, "The Rifa Gang");

		case 13:
			format(string, sizeof string, "Los Santos Vagos Gang");
	}

	return string;
}



DialogCreate:MaterialsToGangs(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MaterialsToGangs,
		DIALOG_STYLE_LIST,
		"{30C3F0}Бандам:",
		"1. Разгрузка The Ballas Gang\n2. Разгрузка The Vagos Gang\n3. Разгрузка The Grove Gang\n4. Разгрузка The Aztecas Gang\n5. Разгрузка The Rifa Gang",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:MaterialsToGangs(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_faction] == F_ARMY_LV || uniform_on[playerid])
	{
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433)
			return SendClientMessage(playerid, CGRADD, "Вы не в матовозе.");


		switch(listitem)
		{
			case 0:
			{
				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 2077.8159, -1170.4154, 23.8370, 6.0);


				army_materials_loading[playerid] = 100;


				return 1;
			}

			case 1:
			{
				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 2263.0493, -1040.5831, 51.9073, 6.0);


				army_materials_loading[playerid] = 101;


				return 1;
			}

			case 2:
			{
				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 2489.2656, -1670.0692, 13.3359, 6.0);


				army_materials_loading[playerid] = 102;


				return 1;
			}

			case 3:
			{
				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 1715.4744, -2112.1699, 13.3828, 6.0);


				army_materials_loading[playerid] = 103;


				return 1;
			}

			case 4:
			{
				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 2176.5503, -1803.5483, 13.3692, 6.0);


				army_materials_loading[playerid] = 104;


				return 1;
			}
		}
	}


	return 1;
}


DialogCreate:GangTakeMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:GangTakeMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Взять деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:GangTakeMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::gangmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 50000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 50000");


	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS:
		{
			if(faction_bank[3] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке банды нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей банды: $%i", amount);


			faction_bank[3] -= amount;


			GivePlayerMoneyAC(playerid, amount);
			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}

		case F_VAGOS:
		{
			if(faction_bank[4] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке банды нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей банды: $%i", amount);


			faction_bank[4] -= amount;


			GivePlayerMoneyAC(playerid, amount);
			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}

		case F_GROVE:
		{
			if(faction_bank[5] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке банды нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей банды: $%i", amount);


			faction_bank[5] -= amount;


			GivePlayerMoneyAC(playerid, amount);
			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}

		case F_AZTECAS:
		{
			if(faction_bank[6] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке банды нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей банды: $%i", amount);


			faction_bank[6] -= amount;


			GivePlayerMoneyAC(playerid, amount);
			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}

		case F_RIFA:
		{
			if(faction_bank[7] < amount)
				return SendClientMessage(playerid, CGRADD, "В банке банды нет столько денег");


			SendClientMessage(playerid, CBLUEE, "Вы взяли из банка своей банды: $%i", amount);


			faction_bank[7] -= amount;


			GivePlayerMoneyAC(playerid, amount);
			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}
	}


	return 1;
}


DialogCreate:GangPutMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:GangPutMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Положить деньги:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:GangPutMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::gangmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000000");


	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей банды: $%i", amount);


			faction_bank[3] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_VAGOS:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей банды: $%i", amount);


			faction_bank[4] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_GROVE:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей банды: $%i", amount);


			faction_bank[5] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_AZTECAS:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей банды: $%i", amount);


			faction_bank[6] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}

		case F_RIFA:
		{
			if(player_info[playerid][pd_cash] < amount)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SendClientMessage(playerid, CBLUEE, "Вы положили в банк своей банды: $%i", amount);


			faction_bank[7] += amount;


			GivePlayerMoneyAC(playerid, -amount);


			return 1;
		}
	}


	return 1;
}


DialogCreate:GangTakeMaterials(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:GangTakeMaterials,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Взять материалы:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:GangTakeMaterials(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return callcmd::gangmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 500)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 500");


	switch(player_info[playerid][pd_faction])
	{
		case 12:
		{
			if(materials_storage[9] < amount)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет столько материалов.");


			if(player_info[playerid][pd_materials] + amount > 1000)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли со склада своей банды: %i материалов", amount);
			format(string, sizeof string, "%s взял(а) со склада банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[9] -= amount;
			player_info[playerid][pd_materials] += amount;


			format(string, sizeof string, "%s взял(а) со склада банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 13:
		{
			if(materials_storage[11] < amount)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет столько материалов.");


			if(player_info[playerid][pd_materials] + amount > 1000)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли со склада своей банды: %i материалов", amount);
			format(string, sizeof string, "%s взял(а) со склада банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[11] -= amount;
			player_info[playerid][pd_materials] += amount;


			format(string, sizeof string, "%s взял(а) со склада банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 15:
		{
			if(materials_storage[10] < amount)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет столько материалов.");


			if(player_info[playerid][pd_materials] + amount > 1000)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли со склада своей банды: %i материалов", amount);
			format(string, sizeof string, "%s взял(а) со склада банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[10] -= amount;
			player_info[playerid][pd_materials] += amount;


			format(string, sizeof string, "%s взял(а) со склада банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 17:
		{
			if(materials_storage[12] < amount)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет столько материалов.");


			if(player_info[playerid][pd_materials] + amount > 1000)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли со склада своей банды: %i материалов", amount);
			format(string, sizeof string, "%s взял(а) со склада банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[12] -= amount;
			player_info[playerid][pd_materials] += amount;


			format(string, sizeof string, "%s взял(а) со склада банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 18:
		{
			if(materials_storage[8] < amount)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет столько материалов.");


			if(player_info[playerid][pd_materials] + amount > 1000)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли со склада своей банды: %i материалов", amount);
			format(string, sizeof string, "%s взял(а) со склада банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[8] -= amount;
			player_info[playerid][pd_materials] += amount;


			format(string, sizeof string, "%s взял(а) со склада банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}
	}


	return 1;
}


DialogCreate:GangPutMaterials(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:GangPutMaterials,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Положить материалы:",
		MSG_ENTER_AMOUNT,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:GangPutMaterials(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return callcmd::gangmenu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS:
		{
			if(materials_storage[9] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад заполнен.");


			if(player_info[playerid][pd_materials] < amount)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			SendClientMessage(playerid, CBLUEE, "Вы положили на склад своей банды: %i материалов", amount);
			format(string, sizeof string, "%s положил(а) на склад банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[9] += amount;
			player_info[playerid][pd_materials] -= amount;


			format(string, sizeof string, "%s положил(а) на склад банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case F_VAGOS:
		{
			if(materials_storage[11] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад заполнен.");


			if(player_info[playerid][pd_materials] < amount)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			SendClientMessage(playerid, CBLUEE, "Вы положили на склад своей банды: %i материалов", amount);
			format(string, sizeof string, "%s положил(а) на склад банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[11] += amount;
			player_info[playerid][pd_materials] -= amount;


			format(string, sizeof string, "%s положил(а) на склад банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case F_GROVE:
		{
			if(materials_storage[10] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад заполнен.");


			if(player_info[playerid][pd_materials] < amount)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			SendClientMessage(playerid, CBLUEE, "Вы положили на склад своей банды: %i материалов", amount);
			format(string, sizeof string, "%s положил(а) на склад банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[10] += amount;
			player_info[playerid][pd_materials] -= amount;


			format(string, sizeof string, "%s положил(а) на склад банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case F_AZTECAS:
		{
			if(materials_storage[12] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад заполнен.");


			if(player_info[playerid][pd_materials] < amount)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			SendClientMessage(playerid, CBLUEE, "Вы положили на склад своей банды: %i материалов", amount);
			format(string, sizeof string, "%s положил(а) на склад банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[12] += amount;
			player_info[playerid][pd_materials] -= amount;


			format(string, sizeof string, "%s положил(а) на склад банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case F_RIFA:
		{
			if(materials_storage[8] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад заполнен.");


			if(player_info[playerid][pd_materials] < amount)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			SendClientMessage(playerid, CBLUEE, "Вы положили на склад своей банды: %i материалов", amount);
			format(string, sizeof string, "%s положил(а) на склад банды %i материалов", PlayerName(playerid), amount);
			SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);


			materials_storage[8] += amount;
			player_info[playerid][pd_materials] -= amount;


			format(string, sizeof string, "%s положил(а) на склад банды материалы", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}
	}


	return 1;
}


DialogCreate:GangMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:GangMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Меню банды:",
		"{1C93E8}[ 1 ] {FFFFFF}Положить материалы\n{1C93E8}[ 2 ] {FFFFFF}Взять материалы\n{1C93E8}[ 3 ] {FFFFFF}Положить деньги в банк\n{1C93E8}[ 4 ] {FFFFFF}Снять деньги с банка\n{1C93E8}[ 5 ] {FFFFFF}Статистика",
		BUTTON_OK,
		BUTTON_HIDE
	);
}

DialogResponse:GangMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:GangPutMaterials);

		case 1:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, "Вам нужен 3 ранг");


			Dialog_Show(playerid, Dialog:GangTakeMaterials);
		}

		case 2:
			Dialog_Show(playerid, Dialog:GangPutMoney);

		case 3:
		{
			if(player_info[playerid][pd_leader] == 0)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);


			Dialog_Show(playerid, Dialog:GangTakeMoney);


			return 1;
		}

		case 4:
		{
			for(new i = 0; i < sizeof gang_zone_count; i++)
				gang_zone_count[i] = 0;


			for(new i = 1; i < sizeof gang_zone_info; i++)
			{
				switch(gang_zone_info[i][gd_owner])
				{
					case 12:
						gang_zone_count[0] += 1;

					case 13:
						gang_zone_count[1] += 1;

					case 15:
						gang_zone_count[2] += 1;

					case 17:
						gang_zone_count[3] += 1;

					case 18:
						gang_zone_count[4] += 1;
				}
			}


			switch(player_info[playerid][pd_faction])
			{
				case 12:
				{
					format(
						string,
						sizeof string,
						"{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",
						gang_zone_count[0],
						300 * gang_zone_count[0],
						materials_storage[9],
						faction_bank[3]
					);
				}

				case 13:
				{
					format(
						string,
						sizeof string,
						"{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",
						gang_zone_count[1],
						300 * gang_zone_count[1],
						materials_storage[11],
						faction_bank[4]
					);
				}

				case 17:
				{
					format(
						string,
						sizeof string,
						"{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",
						gang_zone_count[3],
						300 * gang_zone_count[3],
						materials_storage[12],
						faction_bank[6]
					);
				}

				case 18:
				{
					format(
						string,
						sizeof string,
						"{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",
						gang_zone_count[4],
						300 * gang_zone_count[4],
						materials_storage[8],
						faction_bank[7]
					);
				}

				case 15:
				{
					format(
						string,
						sizeof string,
						"{FFFFFF}Территории под контролем: %i\nВ час банда зарабатывает: {37F222}$%i\n\n{FFFFFF}На складе: %i м.\nВ банке банды: {37F222}$%i",
						gang_zone_count[2],
						300 * gang_zone_count[2],
						materials_storage[10],
						faction_bank[5]
					);
				}
			}


			Dialog_Message(playerid, "{30C3F0}Статистика:", string, BUTTON_OK);


			return 1;
		}
	}


	return 1;
}



CMD:sellkeys(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(player_info[playerid][pd_rank] < 2)
	{
		SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);

		return 1;
	}


	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211))
	{
		if(GetPlayerVirtualWorld(playerid) == 1)
			return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	}


	new in_gang_zone = IsPlayerInGangTerritory(playerid);

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
		{
			new
				needed,
				amount;

			if(sscanf(params, "uii", target_id, needed, amount))
			{
				return SendClientMessage(
					playerid,
					0x00D900C8,
					"- Подсказка:{FFFFFF} /sellkeys [ID] [Количество] [Цена]"
				);
			}


			if(needed < 1 || needed > 5)
				return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 5");


			if(amount < 100 || amount > 100000)
			{
				SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 100 и больше $100000.");

				return 1;
			}


			if(needed > player_info[playerid][pd_lockpicks])
			{
				SendClientMessage(playerid, CGRADD, "У вас нет столько ключей.");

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


			if(IsPlayerInPoliceOrFbi(target_id))
				return SendClientMessage(playerid, CGRADD, "Ключи нельзя продать законнику.");


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы предложили %s купить %i ключей за $%i",
				PlayerName(target_id),
				needed,
				amount
			);
			SendClientMessage(
				target_id,
				CBLUEE,
				"Бандит: %s предлагает вам купить %i ключей за $%i",
				PlayerName(playerid),
				needed,
				amount
			);
			SendClientMessage(
				target_id,
				-1,
				"Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет"
			);


			lockpicks_offer[target_id] = playerid;
			lockpicks_offer_price[target_id] = amount;
			lockpicks_offer_amount[target_id] = needed;


			format(string, sizeof string, "%s предлагает %s купить ключи", PlayerName(playerid), PlayerName(target_id));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			offer_type[target_id] = 7;
		}
	}


	return 1;
}


CMD:gangmenu(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	Dialog_Show(playerid, Dialog:GangMenu);


	return 1;
}


CMD:putmats(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	new vehicle_id = GetNearestVehicle(playerid);

	if(GetVehicleModel(vehicle_id) != 482)
		return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона");


	if(player_info[playerid][pd_materials] < 250)
		return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона");


	switch(player_info[playerid][pd_faction])
	{
		case 12:
		{
			if(vehicle_id != gang_materials_vehicles[4])
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона своей банды");


			if(vehicle_gang_materials[vehicle_id] >= 3000)
				return SendClientMessage(playerid, CGRADD, "Фургон уже заполнен материалами");


			SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");


			vehicle_gang_materials[vehicle_id] += 250;
			player_info[playerid][pd_materials] -= 250;
			carrying_materials[playerid] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			{
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				RemovePlayerAttachedObject(playerid, 1);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
			}


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", vehicle_gang_materials[vehicle_id]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");


			return 1;
		}

		case 13:
		{
			if(vehicle_id != gang_materials_vehicles[0])
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона своей банды");


			if(vehicle_gang_materials[vehicle_id] >= 3000)
				return SendClientMessage(playerid, CGRADD, "Фургон уже заполнен материалами");


			SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");


			vehicle_gang_materials[vehicle_id] += 250;
			player_info[playerid][pd_materials] -= 250;
			carrying_materials[playerid] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			{
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				RemovePlayerAttachedObject(playerid, 1);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
			}


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", vehicle_gang_materials[vehicle_id]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");


			return 1;
		}

		case 15:
		{
			if(vehicle_id != gang_materials_vehicles[1])
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона своей банды");


			if(vehicle_gang_materials[vehicle_id] >= 3000)
				return SendClientMessage(playerid, CGRADD, "Фургон уже заполнен материалами");


			SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");


			vehicle_gang_materials[vehicle_id] += 250;
			player_info[playerid][pd_materials] -= 250;
			carrying_materials[playerid] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 01))
			{
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				RemovePlayerAttachedObject(playerid, 1);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
			}


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", vehicle_gang_materials[vehicle_id]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");


			return 1;
		}

		case 17:
		{
			if(vehicle_id != gang_materials_vehicles[2])
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона своей банды");


			if(vehicle_gang_materials[vehicle_id] >= 3000)
				return SendClientMessage(playerid, CGRADD, "Фургон уже заполнен материалами");


			SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");


			vehicle_gang_materials[vehicle_id] += 250;
			player_info[playerid][pd_materials] -= 250;
			carrying_materials[playerid] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			{
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				RemovePlayerAttachedObject(playerid, 1);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
			}


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", vehicle_gang_materials[vehicle_id]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");


			return 1;
		}

		case 18:
		{
			if(vehicle_id != gang_materials_vehicles[3])
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у фургона своей банды");


			if(vehicle_gang_materials[vehicle_id] >= 3000)
				return SendClientMessage(playerid, CGRADD, "Фургон уже заполнен материалами");


			SendClientMessage(playerid, CBLUEE, "Вы положили материалы в фургон");


			vehicle_gang_materials[vehicle_id] += 250;
			player_info[playerid][pd_materials] -= 250;
			carrying_materials[playerid] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 1))
			{
				SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
				RemovePlayerAttachedObject(playerid, 1);
				ApplyAnimation(playerid, "CARRY", "putdwn", 4.1, false, false, false, false, 0, SYNC_ALL);
			}


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фургоне:");
			SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i м.", vehicle_gang_materials[vehicle_id]);
			SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 3000 м.");


			return 1;
		}
	}


	return 1;
}


CMD:sellgun(playerid, const params[])
{
	new target_id;

	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(player_info[playerid][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(IsPlayerInRangeOfPoint(playerid, 40.0, 2398.0242, -1632.5675, 858.9211))
	{
		if(GetPlayerVirtualWorld(playerid) == 1)
			return SendClientMessage(playerid, CGRADD, "Команда недоступна на территори больницы");
	}


	new in_gang_zone = IsPlayerInGangTerritory(playerid);

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
		{
			new
				buyer_id,
				gun_id;

			if(sscanf(params, "ii", buyer_id, gun_id))
			{
				SendClientMessage(
					playerid,
					0x00D900C8,
					"- Подсказка:{FFFFFF} /sellgun [ID] [ID оружия] [Патроны] [Цена]"
				);
				SendClientMessage(
					playerid,
					CYELLOW,
					"ID оружия: [Deagle - 24] <> [Shot - 25] <>  [MP5 - 29] <> [SDPistol - 23] <>  [AK47 - 30] <>  [M4 -31]"
				);

				return 1;
			}


			if(!IsPlayerConnected(buyer_id))
				return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


			if(!is_logged_in[buyer_id])
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


			if(buyer_id == playerid)
				return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


			if(!IsPlayerNearPlayer(5.0, playerid, buyer_id))
				return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


			if(gun_id == 24 || gun_id == 25 || gun_id == 29 || gun_id == 23 || gun_id == 30 || gun_id == 31)
			{
				new
					ammo,
					price;

				if(sscanf(params, "{ii}ii", ammo, price))
				{
					SendClientMessage(
						playerid,
						0x00D900C8,
						"- Подсказка:{FFFFFF} /sellgun [ID] [ID оружия] [Патроны] [Цена]"
					);
					SendClientMessage(
						playerid,
						CYELLOW,
						"ID оружия: [Deagle - 24] <> [Shot - 25] <>  [MP5 - 29] <> [SDPistol - 23] <>  [AK47 - 30] <>  [M4 -31]"
					);

					return 1;
				}


				if(ammo < 1 || ammo > 999)
				{
					return SendClientMessage(
						playerid,
						0x00D900C8,
						"Подсказка: {FFFFFF}Допустимые значения патронов: 1 - 999"
					);
				}


				if(price < 1 || price > 10000)
				{
					return SendClientMessage(
						playerid,
						0x00D900C8,
						"Подсказка: {FFFFFF}Допустимые значения цены: 1 - 10000"
					);
				}


				if(player_info[playerid][pd_materials] < (2 * ammo))
					return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


				new
					sale_info[512],
					gun_name[30];

				switch(gun_id)
				{
					case 24:
						gun_name = "Deagle";

					case 25:
						gun_name = "ShotGun";

					case 29:
						gun_name = "SMG";

					case 23:
						gun_name = "SDPistol";

					case 30:
						gun_name = "AK47";

					case 31:
						gun_name = "M4";

					case 33:
						gun_name = "Riffle";
				}


				gun_sale_data[4] = playerid;
				gun_sale_data[0] = target_id;
				gun_sale_data[2] = gun_id;
				gun_sale_data[1] = ammo;
				gun_sale_data[3] = price;


				format(
					sale_info,
					sizeof sale_info,
					"{457BF7}Информация о покупке:{FFFFFF}\n- Оружие: {0DDE1F}%s\n{FFFFFF}- Стоимость: {0DDE1F}$%i\n{FFFFFF}- Патроны: {0DDE1F}%i",
					gun_name,
					price,
					ammo
				);
				Dialog_Open(
					buyer_id,
					Dialog:BuyWeapon,
					DIALOG_STYLE_MSGBOX,
					"{30C3F0}Покупка оружия",
					sale_info,
					"Купить",
					BUTTON_CANCEL
				);
				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы предложили купить оружие %s, за $%i",
					PlayerName(buyer_id),
					price
				);


				return 1;
			}
			else
				return SendClientMessage(playerid, CGRADD, "Ошибка: Неверный ID оружия");
		}
	}


	return 1;
}


CMD:unloading(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 482)
		return SendClientMessage(playerid, CGRADD, "Вы не в фургоне.");


	if(vehicle_gang_materials[GetPlayerVehicleID(playerid)] <= 0)
		return SendClientMessage(playerid, 0xBB0000AA, "Недостаточно материалов, для разгрузки");


	if(IsPlayerInRangeOfPoint(playerid, 6.0, 1127.7521, -2053.7283, 69.0078))
	{
		if(materials_storage[7] >= 50000)
			return SendClientMessage(playerid, CGRADD, "Склад мафии полностью заполнен");


		materials_storage[7] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
		vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);


		return 1;
	}

	else if(IsPlayerInRangeOfPoint(playerid, 6.0, 966.9163, 1683.7914, 8.8516))
	{
		if(materials_storage[6] >= 50000)
			return SendClientMessage(playerid, CGRADD, "Склад мафии полностью заполнен");


		materials_storage[6] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
		vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);


		return 1;
	}

	else if(IsPlayerInRangeOfPoint(playerid, 6.0, 685.7549, -1291.4976, 13.5860))
	{
		if(materials_storage[5] >= 50000)
			return SendClientMessage(playerid, CGRADD, "Склад мафии полностью заполнен");


		materials_storage[5] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
		vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад мафии");
		GivePlayerRankPoint(playerid);


		return 1;
	}


	switch(player_info[playerid][pd_faction])
	{
		case F_BALLAS:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2086.7251, -1168.3009, 25.1506))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");


			if(materials_storage[9] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад вашей банды полностью заполнен");


			materials_storage[9] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
			vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад вашей банды");
		}

		case F_VAGOS:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2261.8552, -1039.4525, 52.2382))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");


			if(materials_storage[11] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад вашей банды полностью заполнен");


			materials_storage[11] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
			vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад вашей банды");
		}

		case F_GROVE:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2491.8423, -1670.2268, 13.3359))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");


			if(materials_storage[10] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад вашей банды полностью заполнен");


			materials_storage[10] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
			vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад вашей банды");
		}

		case F_AZTECAS:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 1678.1079, -2110.2742, 13.5469))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");


			if(materials_storage[12] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад вашей банды полностью заполнен");


			materials_storage[12] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
			vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад вашей банды");
		}

		case F_RIFA:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2181.9238, -1803.5293, 13.3692))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться на базе вашей банды");


			if(materials_storage[8] >= 50000)
				return SendClientMessage(playerid, CGRADD, "Склад вашей банды полностью заполнен");


			materials_storage[8] += vehicle_gang_materials[GetPlayerVehicleID(playerid)];
			vehicle_gang_materials[GetPlayerVehicleID(playerid)] = 0;


			SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно разгружены на склад вашей банды");
		}
	}


	return 1;
}


CMD:getmats(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(IsPlayerInRangeOfPoint(playerid, 10.0, -1290.9072, 501.4489, 11.1953))
	{
		if(materials_storage[0] < 250)
			return SendClientMessage(playerid, CGRADD, "Склад армии пуст");


		if(player_info[playerid][pd_materials] >= 250)
			return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


		SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");


		player_info[playerid][pd_materials] += 250;


		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:25);
		SetPlayerAttachedObject(playerid, 1, 2358, 1, 0.11, 0.36, 0.0, 0.0, 90.0);


		carrying_materials[playerid] = true;
		materials_storage[0] -= 250;


		return 1;
	}

	else if(IsPlayerInRangeOfPoint(playerid, 10.0, 316.8127, -167.5395, 999.5938))
	{
		if(GetPlayerVirtualWorld(playerid) == 0)
		{
			if(materials_storage[13] < 250)
				return SendClientMessage(playerid, CGRADD, "Склад армии пуст");


			if(player_info[playerid][pd_materials] >= 250)
				return SendClientMessage(playerid, CGRADD, "Вы не можете взять больше");


			SendClientMessage(playerid, CBLUEE, "Вы взяли несколько комплектов");


			player_info[playerid][pd_materials] += 250;


			SetPlayerSpecialAction(playerid, SPECIAL_ACTION:25);
			SetPlayerAttachedObject(playerid, 1, 2358, 1, 0.11, 0.36, 0.0, 0.0, 90.0);


			carrying_materials[playerid] = true;
			materials_storage[13] -= 250;


			return 1;
		}
	}


	return 1;
}
