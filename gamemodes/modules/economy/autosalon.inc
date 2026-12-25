#if defined _srl_economy_autosalon_included
	#endinput
#endif
#define _srl_economy_autosalon_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == car_shop_pickup[0])
	{
		if(!player_info[playerid][pd_drive_license])
			return SendClientMessage(playerid, CGRADD, "У вас нет водительских прав");


		if(player_info[playerid][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		if(raw_materials[0] < 1000)
			return SendClientMessage(playerid, CGRADD, "Извините, в автосалоне нет машин");


		if(player_info[playerid][pd_car][0] != 462)
			return Dialog_Show(playerid, Dialog:BuyVehicleA);


		player_worlds[playerid][0] = 1 + random(50);

		new shop_vehicle[MAX_PLAYERS];

		is_vehicle_locked[shop_vehicle[playerid]] = false;


		UnlockCar(shop_vehicle[playerid]);


		shop_vehicle[playerid] = AddStaticVehicle(400, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
		is_vehicle_locked[shop_vehicle[playerid]] = false;


		UnlockCar(shop_vehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
		SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
		SetPlayerVirtualWorld(playerid, player_worlds[playerid][0]);
		GameTextForPlayer(playerid, "~b~Name: ~w~LANDSTALKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(car_shop_menu, playerid);
		HideSpeedometer(playerid);


		return 1;
	}

	else if(pickupid == car_shop_pickup[1])
	{
		if(!player_info[playerid][pd_drive_license])
			return SendClientMessage(playerid, CGRADD, "У вас нет водительских прав");


		if(player_info[playerid][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		if(raw_materials[0] < 1000)
			return SendClientMessage(playerid, CGRADD, "Извините, в автосалоне нет машин");


		if(player_info[playerid][pd_car][0] != 462)
			return Dialog_Show(playerid, Dialog:BuyVehicleB);


		player_worlds[playerid][1] = 1 + random(50);

		new shop_vehicle[MAX_PLAYERS];

		shop_vehicle[playerid] = AddStaticVehicle(419, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
		is_vehicle_locked[shop_vehicle[playerid]] = false;


		UnlockCar(shop_vehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
		SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
		SetPlayerVirtualWorld(playerid, player_worlds[playerid][1]);
		GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(car_shop_menu, playerid);
		HideSpeedometer(playerid);


		return 1;
	}

	else if(pickupid == car_shop_pickup[2])
	{
		if(!player_info[playerid][pd_drive_license])
			return SendClientMessage(playerid, CGRADD, "У вас нет водительских прав");


		if(player_info[playerid][pd_house] == NO_HOUSE)
			return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


		if(raw_materials[0] < 1000)
			return SendClientMessage(playerid, CGRADD, "Извините, в автосалоне нет машин");


		if(player_info[playerid][pd_car][0] != 462)
			return Dialog_Show(playerid, Dialog:BuyVehicleC);


		player_worlds[playerid][2] = 1 + random(50);

		new shop_vehicle[MAX_PLAYERS];

		shop_vehicle[playerid] = AddStaticVehicle(402, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
		is_vehicle_locked[shop_vehicle[playerid]] = false;


		UnlockCar(shop_vehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
		SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
		SetPlayerVirtualWorld(playerid, player_worlds[playerid][2]);
		GameTextForPlayer(playerid, "~b~Name: ~w~bUFFALO~n~~g~COST:~w~ $4800000", 10000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(car_shop_menu, playerid);
		HideSpeedometer(playerid);


		return 1;
	}

	else if(pickupid == driving_school_pickup[3])
	{
		SetPlayerInterior(playerid, 3);
		SetPlayerVirtualWorld(playerid, 1);
		SetPlayerPosAC(playerid, -2029.9407, -105.9314, 1035.1719);
		SetPlayerFacingAngle(playerid, 183.1738);

		return 1;
	}

	else if(pickupid == driving_school_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerVirtualWorld(playerid, 1);
		SetPlayerPosAC(playerid, -2029.7194, -118.0359, 1035.1719);
		SetPlayerFacingAngle(playerid, 359.7984);
	}

	else if(pickupid == driving_school_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, -2029.9843, -123.2148, 35.2010);
		SetPlayerFacingAngle(playerid, 178.4111);

		return 1;
	}

	else if(pickupid == driving_school_pickup[2])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, -2026.9436, -99.6266, 35.1641);
		SetPlayerFacingAngle(playerid, 355.8038);
	}

	return 1;
}


hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);

	if(menu == car_shop_menu)
	{
		switch(row)
		{
			case 1:
			{
				ShowMenuForPlayer(car_shop_menu, playerid);
				callcmd::nextcar(playerid, "");
			}

			case 2:
			{
				selected_vehicle_colors[playerid][0] += 1;

				ChangeVehicleColours(
					GetPlayerVehicleID(playerid),
					selected_vehicle_colors[playerid][0],
					player_info[playerid][pd_car_tuning][13]
				);


				player_info[playerid][pd_car_tuning][13] = selected_vehicle_colors[playerid][0];


				ShowMenuForPlayer(car_shop_menu, playerid);
			}

			case 3:
			{
				selected_vehicle_colors[playerid][1] += 1;

				ChangeVehicleColours(
					GetPlayerVehicleID(playerid),
					player_info[playerid][pd_car_tuning][14],
					selected_vehicle_colors[playerid][1]
				);


				player_info[playerid][pd_car_tuning][14] = selected_vehicle_colors[playerid][1];


				ShowMenuForPlayer(car_shop_menu, playerid);
			}

			case 4:
			{
				if(IsPlayerInRangeOfPoint(playerid, 30, -1655.9785, 1209.4010, 20.9879))
				{
					if(GetPlayerVirtualWorld(playerid) == 0)
						return 1;


					if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][0])
						return Dialog_Show(playerid, Dialog:BuyVehicleD);


					if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][1])
						return Dialog_Show(playerid, Dialog:BuyVehicleE);


					if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][2])
						return Dialog_Show(playerid, Dialog:BuyVehicleF);
				}
			}

			case 5:
			{
				if(IsPlayerInRangeOfPoint(playerid, 10, -1655.9785, 1209.4010, 20.9879))
				{
					if(GetPlayerVirtualWorld(playerid) != 0)
					{
						if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][0])
							return Dialog_Show(playerid, Dialog:FinishPurchaseA);


						if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][1])
							return Dialog_Show(playerid, Dialog:FinishPurchaseB);


						if(GetPlayerVirtualWorld(playerid) == player_worlds[playerid][2])
							return Dialog_Show(playerid, Dialog:FinishPurchaseC);
					}
				}
			}
		}

		return 1;
	}

	return 1;
}



DialogCreate:BuyVehicleA(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleA,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	player_worlds[playerid][0] = 0;
	player_worlds[playerid][1] = 0;
	player_worlds[playerid][2] = 0;
	player_worlds[playerid][0] = 1 + random(123);

	new shop_vehicle[MAX_PLAYERS];

	shop_vehicle[playerid] = AddStaticVehicle(400, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
	vehicle_fuel[shop_vehicle[playerid]] = 100;
	is_vehicle_locked[shop_vehicle[playerid]] = false;


	PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
	TogglePlayerControllable(playerid, false);
	SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
	SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
	SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
	SetPlayerVirtualWorld(playerid, player_worlds[playerid][0]);
	GameTextForPlayer(playerid, "~b~Name: ~w~LANDSTALKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);
	ShowMenuForPlayer(car_shop_menu, playerid);
	HideSpeedometer(playerid);


	return 1;
}


DialogCreate:BuyVehicleB(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleB,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	{
		if(!response)
			return 1;


		player_worlds[playerid][0] = 0;
		player_worlds[playerid][1] = 0;
		player_worlds[playerid][2] = 0;
		player_worlds[playerid][1] = 1 + random(123);

		new shop_vehicle[MAX_PLAYERS];

		shop_vehicle[playerid] = AddStaticVehicle(419, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
		vehicle_fuel[shop_vehicle[playerid]] = 100;
		is_vehicle_locked[shop_vehicle[playerid]] = false;


		PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
		SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
		SetPlayerVirtualWorld(playerid, player_worlds[playerid][1]);
		GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(car_shop_menu, playerid);
		HideSpeedometer(playerid);


		return 1;
	}
}


DialogCreate:BuyVehicleC(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleC,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleC(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	player_worlds[playerid][0] = 0;
	player_worlds[playerid][1] = 0;
	player_worlds[playerid][2] = 0;
	player_worlds[playerid][2] = 1 + random(123);

	new shop_vehicle[MAX_PLAYERS];

	shop_vehicle[playerid] = AddStaticVehicle(541, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);
	vehicle_fuel[shop_vehicle[playerid]] = 100;
	is_vehicle_locked[shop_vehicle[playerid]] = false;


	PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
	TogglePlayerControllable(playerid, false);
	SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
	SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
	SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
	SetPlayerVirtualWorld(playerid, player_worlds[playerid][2]);
	GameTextForPlayer(playerid, "~b~Name: ~w~BULLET~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);
	ShowMenuForPlayer(car_shop_menu, playerid);
	HideSpeedometer(playerid);


	return 1;
}


DialogCreate:BuyVehicleD(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleD,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleD(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		new
			vehicle_id = GetPlayerVehicleID(playerid),
			car_model = GetVehicleModel(vehicle_id);

		ShowMenuForPlayer(car_shop_menu, playerid);


		switch(car_model)
		{
			case 400:
			{
				if(player_info[playerid][pd_cash] < 130000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -130000);
			}

			case 404:
			{
				if(player_info[playerid][pd_cash] < 320000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -320000);
			}

			case 436:
			{
				if(player_info[playerid][pd_cash] < 100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100000);
			}

			case 439:
			{
				if(player_info[playerid][pd_cash] < 150000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -150000);
			}

			case 458:
			{
				if(player_info[playerid][pd_cash] < 120000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -120000);
			}

			case 466:
			{
				if(player_info[playerid][pd_cash] < 100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100000);
			}

			case 475:
			{
				if(player_info[playerid][pd_cash] < 190000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -190000);
			}

			case 478:
			{
				if(player_info[playerid][pd_cash] < 100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100000);
			}

			case 479:
			{
				if(player_info[playerid][pd_cash] < 110000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -110000);
			}

			case 492:
			{
				if(player_info[playerid][pd_cash] < 140000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -140000);
			}

			case 516:
			{
				if(player_info[playerid][pd_cash] < 140000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -140000);
			}

			case 517:
			{
				if(player_info[playerid][pd_cash] < 150000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -150000);
			}

			case 518:
			{
				if(player_info[playerid][pd_cash] < 170000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -170000);
			}

			case 526:
			{
				if(player_info[playerid][pd_cash] < 110000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -110000);
			}

			case 527:
			{
				if(player_info[playerid][pd_cash] < 100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100000);
			}

			case 542:
			{
				if(player_info[playerid][pd_cash] < 120000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -120000);
			}

			case 543:
			{
				if(player_info[playerid][pd_cash] < 100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100000);
			}

			case 546:
			{
				if(player_info[playerid][pd_cash] < 140000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -140000);
			}

			case 547:
			{
				if(player_info[playerid][pd_cash] < 110000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -110000);
			}

			case 549:
			{
				if(player_info[playerid][pd_cash] < 120000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -120000);
			}

			case 567:
			{
				if(player_info[playerid][pd_cash] < 200000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -200000);
			}

			default:
			{
				SendClientMessage(playerid, CGRADD, "Ошибка!");

				return 1;
			}
		}


		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, 0xFF8040AA, "Поздравляем! Вы приобрели новый вид транспорта");


		teleport_grace_time[playerid] = 7;
		player_info[playerid][pd_car][0] = car_model;
		player_info[playerid][pd_car_condition] = 100;


		RemoveVehicle(vehicle_id);
		SetPlayerPosAC(playerid, 561.7575, -1287.4320, 17.2482);
		SetPlayerFacingAngle(playerid, 13.2154);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid, 0);
		ResetPlayerCarTuning(playerid);
		ResetPlayerCarDamage(playerid);


		if(house_info[player_info[playerid][pd_house]][hd_car] != NO_CAR)
			vehicle_fuel[house_info[player_info[playerid][pd_house]][hd_car]] = 100;


		player_info[playerid][pd_car_fuel] = 100;


		if(raw_materials[0] >= 1000)
			raw_materials[0] -= 1000;


		HideMenuForPlayer(car_shop_menu, playerid);
	}
	else
		return ShowMenuForPlayer(car_shop_menu, playerid);

	return 1;
}


DialogCreate:BuyVehicleE(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleE,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleE(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		new
			vehicle_id = GetPlayerVehicleID(playerid),
			car_model = GetVehicleModel(vehicle_id);

		ShowMenuForPlayer(car_shop_menu, playerid);


		switch(car_model)
		{
			case 419:
			{
				if(player_info[playerid][pd_cash] < 800000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 800000;
			}

			case 421:
			{
				if(player_info[playerid][pd_cash] < 830000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 830000;
			}

			case 445:
			{
				if(player_info[playerid][pd_cash] < 810000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 810000;
			}

			case 489:
			{
				if(player_info[playerid][pd_cash] < 880000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 880000;
			}

			case 491:
			{
				if(player_info[playerid][pd_cash] < 800000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 800000;
			}

			case 533:
			{
				if(player_info[playerid][pd_cash] < 920000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 920000;
			}

			case 534:
			{
				if(player_info[playerid][pd_cash] < 760000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 760000;
			}

			case 554:
			{
				if(player_info[playerid][pd_cash] < 840000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 840000;
			}

			case 555:
			{
				if(player_info[playerid][pd_cash] < 940000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 940000;
			}

			case 561:
			{
				if(player_info[playerid][pd_cash] < 910000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 910000;
			}

			case 579:
			{
				if(player_info[playerid][pd_cash] < 940000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 940000;
			}

			case 580:
			{
				if(player_info[playerid][pd_cash] < 1000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1000000;
			}

			case 589:
			{
				if(player_info[playerid][pd_cash] < 770000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 770000;
			}

			case 603:
			{
				if(player_info[playerid][pd_cash] < 750000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 750000;
			}

			case 418:
			{
				if(player_info[playerid][pd_cash] < 700000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 700000;
			}

			case 461:
			{
				if(player_info[playerid][pd_cash] < 1000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1000000;
			}

			case 581:
			{
				if(player_info[playerid][pd_cash] < 1000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1000000;
			}

			case 586:
			{
				if(player_info[playerid][pd_cash] < 800000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 800000;
			}

			case 401:
			{
				if(player_info[playerid][pd_cash] < 340000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 340000;
			}

			case 405:
			{
				if(player_info[playerid][pd_cash] < 400000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 400000;
			}

			case 412:
			{
				if(player_info[playerid][pd_cash] < 390000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 390000;
			}

			case 422:
			{
				if(player_info[playerid][pd_cash] < 310000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 310000;
			}

			case 426:
			{
				if(player_info[playerid][pd_cash] < 420000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 420000;
			}

			case 467:
			{
				if(player_info[playerid][pd_cash] < 390000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 390000;
			}

			case 474:
			{
				if(player_info[playerid][pd_cash] < 370000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 370000;
			}

			case 496:
			{
				if(player_info[playerid][pd_cash] < 480000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 480000;
			}

			case 507:
			{
				if(player_info[playerid][pd_cash] < 450000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 450000;
			}

			case 529:
			{
				if(player_info[playerid][pd_cash] < 440000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 440000;
			}

			case 536:
			{
				if(player_info[playerid][pd_cash] < 400000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 400000;
			}

			case 540:
			{
				if(player_info[playerid][pd_cash] < 330000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 330000;
			}

			case 550:
			{
				if(player_info[playerid][pd_cash] < 480000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 480000;
			}

			case 551:
			{
				if(player_info[playerid][pd_cash] < 480000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 480000;
			}

			case 566:
			{
				if(player_info[playerid][pd_cash] < 340000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 340000;
			}

			case 575:
			{
				if(player_info[playerid][pd_cash] < 460000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 460000;
			}

			case 576:
			{
				if(player_info[playerid][pd_cash] < 350000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 350000;
			}

			case 585:
			{
				if(player_info[playerid][pd_cash] < 360000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 360000;
			}

			case 600:
			{
				if(player_info[playerid][pd_cash] < 420000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 420000;
			}

			default:
			{
				SendClientMessage(playerid, CGRADD, "Ошибка!");

				return 1;
			}
		}


		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, 0xFF8040AA, "Поздравляем! Вы приобрели новый вид транспорта");


		teleport_grace_time[playerid] = 7;
		player_info[playerid][pd_car][0] = car_model;


		ResetPlayerCarDamage(playerid);


		player_info[playerid][pd_car_condition] = 100;


		RemoveVehicle(vehicle_id);
		SetPlayerPosAC(playerid, -1955.2683, 296.5081, 35.4688);
		SetPlayerFacingAngle(playerid, 103.0512);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid, 0);
		ResetPlayerCarTuning(playerid);


		if(house_info[player_info[playerid][pd_house]][hd_car] != NO_CAR)
			vehicle_fuel[house_info[player_info[playerid][pd_house]][hd_car]] = 100;


		player_info[playerid][pd_car_fuel] = 100;


		if(raw_materials[0] >= 1000)
			raw_materials[0] -= 1000;


		HideMenuForPlayer(car_shop_menu, playerid);
	}
	else
		return ShowMenuForPlayer(car_shop_menu, playerid);

	return 1;
}


DialogCreate:BuyVehicleF(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyVehicleF,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:BuyVehicleF(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		new
			vehicle_id = GetPlayerVehicleID(playerid),
			car_model = GetVehicleModel(vehicle_id);

		ShowMenuForPlayer(car_shop_menu, playerid);


		switch(car_model)
		{
			case 402:
			{
				if(player_info[playerid][pd_cash] < 4800000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 4800000;
			}

			case 411:
			{
				if(player_info[playerid][pd_cash] < 6000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 6000000;
			}

			case 415:
			{
				if(player_info[playerid][pd_cash] < 5600000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 5600000;
			}

			case 429:
			{
				if(player_info[playerid][pd_cash] < 3600000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 3600000;
			}

			case 451:
			{
				if(player_info[playerid][pd_cash] < 6000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 6000000;
			}

			case 506:
			{
				if(player_info[playerid][pd_cash] < 5100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 5100000;
			}

			case 541:
			{
				if(player_info[playerid][pd_cash] < 6000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 6000000;
			}

			case 522:
			{
				if(player_info[playerid][pd_cash] < 4600000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 4600000;
			}

			case 434:
			{
				if(player_info[playerid][pd_cash] < 4800000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 4800000;
			}

			case 477:
			{
				if(player_info[playerid][pd_cash] < 1900000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1900000;
			}

			case 480:
			{
				if(player_info[playerid][pd_cash] < 2400000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2400000;
			}

			case 535:
			{
				if(player_info[playerid][pd_cash] < 2000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2000000;
			}

			case 545:
			{
				if(player_info[playerid][pd_cash] < 1900000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1900000;
			}

			case 558:
			{
				if(player_info[playerid][pd_cash] < 2100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2100000;
			}

			case 559:
			{
				if(player_info[playerid][pd_cash] < 2200000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2200000;
			}

			case 560:
			{
				if(player_info[playerid][pd_cash] < 2250000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2250000;
			}

			case 562:
			{
				if(player_info[playerid][pd_cash] < 2200000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2200000;
			}

			case 565:
			{
				if(player_info[playerid][pd_cash] < 2100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2100000;
			}

			case 587:
			{
				if(player_info[playerid][pd_cash] < 2100000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2100000;
			}

			case 602:
			{
				if(player_info[playerid][pd_cash] < 2000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2000000;
			}

			case 521:
			{
				if(player_info[playerid][pd_cash] < 1900000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1900000;
			}

			case 463:
			{
				if(player_info[playerid][pd_cash] < 2000000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 2000000;
			}

			case 468:
			{
				if(player_info[playerid][pd_cash] < 1900000)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				player_info[playerid][pd_cash] -= 1900000;
			}

			default:
			{
				SendClientMessage(playerid, CGRADD, "Ошибка!");

				return 1;
			}
		}


		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid, 0xFF8040AA, "Поздравляем! Вы приобрели новый вид транспорта");


		teleport_grace_time[playerid] = 7;
		player_info[playerid][pd_car][0] = car_model;
		player_info[playerid][pd_car_condition] = 100;


		RemoveVehicle(vehicle_id);
		SetPlayerPosAC(playerid, -1641.4141, 1203.1854, 7.2452);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid, 0);
		ResetPlayerCarTuning(playerid);


		if(house_info[player_info[playerid][pd_house]][hd_car] != NO_CAR)
			vehicle_fuel[house_info[player_info[playerid][pd_house]][hd_car]] = 100;


		ResetPlayerCarDamage(playerid);


		player_info[playerid][pd_car_fuel] = 100;


		if(raw_materials[0] >= 1000)
			raw_materials[0] -= 1000;


		HideMenuForPlayer(car_shop_menu, playerid);
	}
	else
		return ShowMenuForPlayer(car_shop_menu, playerid);

	return 1;
}



CMD:nextcar(playerid, const params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 30, -1655.9785, 1209.4010, 20.9879))
	{
		new
			shop_vehicle[MAX_PLAYERS],
			vehicle_id = GetPlayerVehicleID(playerid),
			vehicle_model = GetVehicleModel(vehicle_id);

		vehicle_fuel[vehicle_id] = 100;


		HideSpeedometer(playerid);


		is_vehicle_locked[shop_vehicle[playerid]] = false;


		UnlockCar(shop_vehicle[playerid]);


		if(vehicle_model == 400)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(404, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PERRENIEL~n~~g~COST:~w~ $320000", 10000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 404)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(436, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PREVION~n~~g~COST:~w~ $100000", 10000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 436)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(439, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STALLION~n~~g~COST:~w~ $150000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 439)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(458, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SOLAIR~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 458)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(466, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~GLENDALE~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 466)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(475, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SABRE~n~~g~COST:~w~ $190000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 475)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(478, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WALTON~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 478)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(479, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~REGINA~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 479)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(492, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~GREENWOOD~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 492)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(516, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~NEBULA~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 516)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(517, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MAJESTIC~n~~g~COST:~w~ $150000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 517)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(518, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BUCCANEER~n~~g~COST:~w~ $170000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 518)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(526, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FORTUNE~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 526)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(527, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CARDONA~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 527)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(542, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CLOVER~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 542)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(543, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SADLER~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 543)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(546, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~Intruder~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 546)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(547, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~Primo~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 547)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(549, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TAMPA~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 549)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(567, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SAVANNA~n~~g~COST:~w~ $200000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 567)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(400, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~LANDSLAKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 419)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(421, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WASHINGTON~n~~g~COST:~w~ $830000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 421)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(445, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ADMIRAL~n~~g~COST:~w~ $810000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 445)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(489, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~RANCHER~n~~g~COST:~w~ $880000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 489)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(491, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VIRGO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 491)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(533, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FELTZER~n~~g~COST:~w~ $920000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 533)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(534, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~REMINGTON~n~~g~COST:~w~ $760000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 534)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(554, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~YOSEMITE~n~~g~COST:~w~ $840000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 554)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(555, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WINDSOR~n~~g~COST:~w~ $940000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 555)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(561, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STRATUM~n~~g~COST:~w~ $910000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 561)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(579, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HUNTLEY~n~~g~COST:~w~ $940000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 579)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(580, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STAFFORD~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 580)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(589, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CLUB~n~~g~COST:~w~ $770000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 589)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(603, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PHOENIX~n~~g~COST:~w~ $750000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 603)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(418, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MOONBEAN~n~~g~COST:~w~ $700000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 418)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(461, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PCJ-600~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 461)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(581, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BF-400~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 581)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(586, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WAYFARER~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 586)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(401, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BRAVURA~n~~g~COST:~w~ $340000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 401)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(405, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SENTINEL~n~~g~COST:~w~ $400000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 405)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(412, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VOODOO~n~~g~COST:~w~ $390000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 412)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(422, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BOBCAT~n~~g~COST:~w~ $310000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 422)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(426, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PREMIER~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 426)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(467, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~OCEANIC~n~~g~COST:~w~ $390000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 467)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(474, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HERMES~n~~g~COST:~w~ $370000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 474)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(496, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BLISTA COMPACT~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 496)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(507, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ELEGANT~n~~g~COST:~w~ $450000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 507)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(529, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WILLARD~n~~g~COST:~w~ $440000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 529)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(536, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BLADE~n~~g~COST:~w~ $400000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 536)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(540, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VINCENT~n~~g~COST:~w~ $330000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 540)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(550, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SUNRISE~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 550)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(551, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MERIT~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 551)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(566, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TAHOMA~n~~g~COST:~w~ $340000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 566)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(575, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BROADWAY~n~~g~COST:~w~ $460000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 575)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(576, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TORNADO~n~~g~COST:~w~ $350000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 576)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(585, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~EMPEROR~n~~g~COST:~w~ $360000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 585)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(600, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PICADOR~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 600)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(419, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 402)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(411, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~INFERNUS~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 411)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(415, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CHEETAH~n~~g~COST:~w~ $5600000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 415)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(429, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BANSHEE~n~~g~COST:~w~ $5400000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 429)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(451, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TURISMO~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 451)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(506, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SUPER GT~n~~g~COST:~w~ $5100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 506)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(541, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BULLET~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 541)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(522, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~NRG-500~n~~g~COST:~w~ $4600000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 522)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(434, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HOTKNIFE~n~~g~COST:~w~ $4800000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 434)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(477, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ZR-350~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 477)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(480, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~COMET~n~~g~COST:~w~ $2400000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 480)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(535, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SLAMVAN~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 535)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(545, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HUSTLER~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 545)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(558, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~URANUS~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 558)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(559, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TOYOTA SUPRA~n~~g~COST:~w~ $2200000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 559)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(560, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SULTAN~n~~g~COST:~w~ $2250000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 560)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(562, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ELEGY~n~~g~COST:~w~ $2200000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 562)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(565, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FLASH~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 565)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(587, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~EUROS~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 587)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(602, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ALPHA~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 602)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(521, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FCR-900~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 521)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(463, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FREEWAY~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 463)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(468, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SANCHEZ~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		if(vehicle_model == 468)
		{
			RemoveVehicle(vehicle_id);


			shop_vehicle[playerid] = AddStaticVehicle(402, -1655.9785, 1209.4010, 20.9879, 227.2012, -1, -1);

			SetVehicleVirtualWorld(shop_vehicle[playerid], player_worlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shop_vehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785, 1209.4010, 20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~bUFFALO~n~~g~COST:~w~ $4800000", 5000, GAME_TEXT_SUBTITLE);


			return 1;
		}


		return 1;
	}

	return 1;
}
