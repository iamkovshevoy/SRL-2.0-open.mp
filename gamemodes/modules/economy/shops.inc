#if defined _srl_economy_shops_included
	#endinput
#endif
#define _srl_economy_shops_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);


	if(pickupid == shop_pickup[2])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -1673.5123, 431.4032, 7.1797);
		SetPlayerFacingAngle(playerid, 257.8152);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == shop_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1931.2080, -1775.9785, 13.5469);
		SetPlayerFacingAngle(playerid, 263.9579);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == shop_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -81.1964, -1168.3134, 2.2146);
		SetPlayerFacingAngle(playerid, 58.5935);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == shop_pickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1351.8037, -1756.4531, 13.5078);
		SetPlayerFacingAngle(playerid, 356.4463);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == ammunation_pickup[4])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 7);
		SetPlayerPosAC(playerid, 313.7110, -140.3784, 999.6016);
		SetPlayerFacingAngle(playerid, 334.2157);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == ammunation_pickup[5])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2156.1997, 943.3864, 10.8203);
		SetPlayerFacingAngle(playerid, 81.7582);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == ammunation_pickup[2])
	{
		if(hour < 8 || hour > 23)
			return SendClientMessage(playerid, CGRADD, "Магазин закрыт, приходите позже");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 4);
		SetPlayerPosAC(playerid, 286.8773, -83.5809, 1001.5156);
		SetPlayerFacingAngle(playerid, 334.2157);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == ammunation_pickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -2626.6384, 210.3960, 4.5971);
		SetPlayerFacingAngle(playerid, 13.1113);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == ammunation_pickup[0])
	{
		if(hour < 9 || hour > 23)
			return SendClientMessage(playerid, CGRADD, "Магазин закрыт, приходите позже");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 1);
		SetPlayerPosAC(playerid, 286.9145, -38.6596, 1001.5156);
		SetPlayerFacingAngle(playerid, 329.0564);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == ammunation_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1366.5776, -1279.5397, 13.5469);
		SetPlayerFacingAngle(playerid, 89.7301);
		SetPlayerVirtualWorld(playerid, 0);
	}


	return 1;
}


hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);

	if(menu == clothes_shop_menu[2])
	{
		ShowMenuForPlayer(clothes_shop_menu[2], playerid);


		switch(row)
		{
			case 0:
			{
				if(player_info[playerid][pd_cash] < 500)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -500);
				RemovePlayerAttachedObject(playerid, 3);
				SetPlayerAttachedObject(playerid, 3, 18915, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
				EditAttachedObject(playerid, 3);
			}

			case 1:
			{
				if(player_info[playerid][pd_cash] < 500)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -500);
				RemovePlayerAttachedObject(playerid, 3);
				SetPlayerAttachedObject(playerid, 3, 18916, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
				EditAttachedObject(playerid, 3);
			}

			case 2:
			{
				if(player_info[playerid][pd_cash] < 500)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -500);
				RemovePlayerAttachedObject(playerid, 3);
				SetPlayerAttachedObject(playerid, 3, 18917, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
				EditAttachedObject(playerid, 3);
			}

			case 3:
			{
				if(player_info[playerid][pd_cash] < 500)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -500);
				RemovePlayerAttachedObject(playerid, 3);
				SetPlayerAttachedObject(playerid, 3, 18918, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
				EditAttachedObject(playerid, 3);
			}

			case 4:
			{
				if(player_info[playerid][pd_cash] < 500)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -500);
				RemovePlayerAttachedObject(playerid, 3);
				SetPlayerAttachedObject(playerid, 3, 18912, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
				EditAttachedObject(playerid, 3);
			}

			case 5:
			{
				CancelEdit(playerid);
				HideMenuForPlayer(clothes_shop_menu[1], playerid);
				HideMenuForPlayer(clothes_shop_menu[2], playerid);
				ShowMenuForPlayer(clothes_shop_menu[0], playerid);
			}
		}


		return 1;
	}

	else if(menu == clothes_shop_menu[1])
	{
		ShowMenuForPlayer(clothes_shop_menu[1], playerid);


		switch(row)
		{
			case 0:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19006, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 1:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19007, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 2:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19008, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 3:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19009, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 4:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19010, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 5:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19011, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 6:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19012, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 7:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19013, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 8:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19014, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 9:
			{
				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerMoneyAC(playerid, -100);
				RemovePlayerAttachedObject(playerid, 1);
				SetPlayerAttachedObject(playerid, 1, 19015, 2, 0.1, 0.04, 0.0, 60.0, 85.0, 25.0, 1.0, 1.0, 1.0);
				EditAttachedObject(playerid, 1);
			}

			case 10:
			{
				CancelEdit(playerid);
				HideMenuForPlayer(clothes_shop_menu[1], playerid);
				ShowMenuForPlayer(clothes_shop_menu[0], playerid);
			}
		}


		return 1;
	}

	else if(menu == clothes_shop_menu[0])
	{
		switch(row)
		{
			case 0:
			{
				RemovePlayerAttachedObject(playerid, 1);
				HideMenuForPlayer(clothes_shop_menu[0], playerid);
				ShowMenuForPlayer(clothes_shop_menu[1], playerid);

				return 1;
			}

			case 1:
			{
				ShowMenuForPlayer(clothes_shop_menu[0], playerid);


				if(player_info[playerid][pd_cash] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				RemovePlayerAttachedObject(playerid, 2);
				SetPlayerAttachedObject(
					playerid,
					2,
					18639,
					2,
					0.156000,
					0.000000,
					0.004000,
					178.299987,
					-172.400070,
					-172.099975,
					1.200000,
					1.448999,
					1.169999
				);
				EditAttachedObject(playerid, 2);
				GivePlayerMoneyAC(playerid, -100);


				return 1;
			}

			case 2:
			{
				RemovePlayerAttachedObject(playerid, 3);
				HideMenuForPlayer(clothes_shop_menu[0], playerid);
				HideMenuForPlayer(clothes_shop_menu[1], playerid);
				ShowMenuForPlayer(clothes_shop_menu[2], playerid);

				return 1;
			}

			case 3:
			{
				ShowMenuForPlayer(clothes_shop_menu[0], playerid);


				if(player_info[playerid][pd_cash] < 200)
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				RemovePlayerAttachedObject(playerid, 2);
				SetPlayerAttachedObject(
					playerid,
					2,
					19520,
					2,
					0.156000,
					0.000000,
					0.004000,
					178.299987,
					-172.400070,
					-172.099975,
					1.200000,
					1.448999,
					1.169999
				);
				EditAttachedObject(playerid, 2);
				GivePlayerMoneyAC(playerid, -200);
			}

			case 4:
			{
				CancelEdit(playerid);
				SetPlayerVirtualWorld(playerid, 0);
				SetPlayerPosAC(playerid, 419.0425, -82.2377, 1001.8047);
				SetPlayerFacingAngle(playerid, 168.1091);
				HideMenuForPlayer(clothes_shop_menu[0], playerid);
				HideMenuForPlayer(clothes_shop_menu[1], playerid);
				TogglePlayerControllable(playerid, true);


				clothes_menu_open[playerid] = false;


				return 1;
			}
		}

		return 1;
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 16)
	{
		if(GetPlayerVehicleID(playerid) == rc_vehicle[playerid])
		{
			new
				Float:vehicle_x,
				Float:vehicle_y,
				Float:vehicle_z;

			GetVehiclePos(GetPlayerVehicleID(playerid), vehicle_x, vehicle_y, vehicle_z);
			SetPlayerPosAC(playerid, vehicle_x, vehicle_y, vehicle_z + 5);
			RemoveVehicle(GetPlayerVehicleID(playerid));


			rc_vehicle[playerid] = INVALID_VEHICLE_ID;
		}
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(GetPlayerVehicleID(playerid) == rc_vehicle[playerid])
	{
		RemoveVehicle(GetPlayerVehicleID(playerid));


		rc_vehicle[playerid] = INVALID_VEHICLE_ID;
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	if(clothes_menu_open[playerid])
	{
		clothes_menu_open[playerid] = false;


		CancelEdit(playerid);


		for(new i = 0; i < 3; i++)
			HideMenuForPlayer(clothes_shop_menu[i], playerid);
	}

	return 1;
}



stock IsPlayerNearHotDogStand(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 3.0, 1471.0443, -1674.0376, 14.0469) || IsPlayerInRangeOfPoint(playerid, 3.0, 1477.1445, -1674.9852, 14.0469) || IsPlayerInRangeOfPoint(playerid, 3.0, 1731.17, -1613.27, 13.67) || IsPlayerInRangeOfPoint(playerid, 3.0, 1713.11, -1613.27, 13.67) || IsPlayerInRangeOfPoint(playerid, 3.0, 2181.1267, -2268.9629, 13.4554))
		return 1;

	return 0;
}



DialogCreate:ToyShop(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ToyShop,
		DIALOG_STYLE_LIST,
		"{30C3F0}Магазин игрушек:",
		"- RC Bandit\t{4FFC15}2800${FFFFFF}\n- RC Raider\t{4FFC15}2500${FFFFFF}\n- RC Goblin\t{4FFC15}2600${FFFFFF}\n- RC Tiger\t{4FFC15}6200${FFFFFF}\n- RC Cam\t{4FFC15}800${FFFFFF}",
		"Купить",
		BUTTON_CANCEL
	);
}

DialogResponse:ToyShop(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_cash] < 2800)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SetPlayerPosAC(playerid, 1094.8605, -1274.5646, 13.5469);
			SetPlayerFacingAngle(playerid, 180);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			rc_vehicle[playerid] = CreateVehicle(441, 1094.8605, -1274.5646, 13.5469, 0.0, 0, 0, 12000);

			PutPlayerInVehicle(playerid, rc_vehicle[playerid], 0);


			player_info[playerid][pd_cash] -= 2800;


			GameTextForPlayer(
				playerid,
				"~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport",
				3000,
				GAME_TEXT_SUBTITLE
			);


			is_vehicle_locked[rc_vehicle[playerid]] = false;
		}

		case 1:
		{
			if(player_info[playerid][pd_cash] < 2500)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SetPlayerPosAC(playerid, 1094.8605, -1274.5646, 13.5469);
			SetPlayerFacingAngle(playerid, 180);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			rc_vehicle[playerid] = CreateVehicle(465, 1094.8605, -1274.5646, 13.5469, 0.0, 0, 0, 12000);

			PutPlayerInVehicle(playerid, rc_vehicle[playerid], 0);


			player_info[playerid][pd_cash] -= 2500;


			GameTextForPlayer(
				playerid,
				"~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport",
				3000,
				GAME_TEXT_SUBTITLE
			);


			is_vehicle_locked[rc_vehicle[playerid]] = false;
		}

		case 2:
		{
			if(player_info[playerid][pd_cash] < 2600)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SetPlayerPosAC(playerid, 1094.8605, -1274.5646, 13.5469);
			SetPlayerFacingAngle(playerid, 180);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			rc_vehicle[playerid] = CreateVehicle(501, 1094.8605, -1274.5646, 13.5469, 0.0, 0, 0, 12000);

			PutPlayerInVehicle(playerid, rc_vehicle[playerid], 0);


			player_info[playerid][pd_cash] -= 2600;


			GameTextForPlayer(
				playerid,
				"~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport",
				3000,
				GAME_TEXT_SUBTITLE
			);


			is_vehicle_locked[rc_vehicle[playerid]] = false;
		}

		case 3:
		{
			if(player_info[playerid][pd_cash] < 6200)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SetPlayerPosAC(playerid, 1094.8605, -1274.5646, 13.5469);
			SetPlayerFacingAngle(playerid, 180);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			rc_vehicle[playerid] = CreateVehicle(564, 1094.8605, -1274.5646, 13.5469, 0.0, 0, 0, 12000);

			PutPlayerInVehicle(playerid, rc_vehicle[playerid], 0);


			player_info[playerid][pd_cash] -= 6200;


			GameTextForPlayer(
				playerid,
				"~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport",
				3000,
				GAME_TEXT_SUBTITLE
			);


			is_vehicle_locked[rc_vehicle[playerid]] = false;
		}

		case 4:
		{
			if(player_info[playerid][pd_cash] < 800)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			SetPlayerPosAC(playerid, 1094.8605, -1274.5646, 13.5469);
			SetPlayerFacingAngle(playerid, 180);
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			rc_vehicle[playerid] = CreateVehicle(594, 1094.8605, -1274.5646, 13.5469, 0.0, 0, 0, 12000);

			PutPlayerInVehicle(playerid, rc_vehicle[playerid], 0);


			player_info[playerid][pd_cash] -= 800;


			GameTextForPlayer(
				playerid,
				"~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport",
				3000,
				GAME_TEXT_SUBTITLE
			);


			is_vehicle_locked[rc_vehicle[playerid]] = false;
		}
	}


	return 1;
}


DialogResponse:BarMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new Float:health;

	GetPlayerHealth(playerid, health);


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[h][bd_bar_x], business_info[h][bd_bar_y], business_info[h][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[h][bd_world])
			continue;


		new goods_price[12];

		goods_price[0] = business_info[h][bd_goods_price];
		goods_price[1] = business_info[h][bd_goods_price] * 2;
		goods_price[2] = business_info[h][bd_goods_price] * 3;
		goods_price[3] = business_info[h][bd_goods_price] * 4;
		goods_price[4] = business_info[h][bd_goods_price] * 5;
		goods_price[5] = business_info[h][bd_goods_price] * 6;
		goods_price[6] = business_info[h][bd_goods_price] * 7;
		goods_price[7] = business_info[h][bd_goods_price] * 8;
		goods_price[8] = business_info[h][bd_goods_price] * 9;
		goods_price[9] = business_info[h][bd_goods_price] * 10;
		goods_price[10] = business_info[h][bd_goods_price] * 11;
		goods_price[11] = business_info[h][bd_goods_price] * 12;


		switch(listitem)
		{
			case 0:
			{
				if(business_info[h][bd_products] < 5)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[0])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_clients] += 1;


				GivePlayerSatiety(playerid, 5);


				business_info[h][bd_income] += goods_price[0];
				business_info[h][bd_products] -= 5;


				SendClientMessage(playerid, CBLUEE, "Вы выпили капучино");
				GivePlayerMoneyAC(playerid, -goods_price[0]);
				SetPlayerChatBubble(playerid, "выпил(а) капучино", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 1:
			{
				if(business_info[h][bd_products] < 10)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[1])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 5);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[1];
				business_info[h][bd_products] -= 10;


				GivePlayerMoneyAC(playerid, -goods_price[1]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили джин");
				SetPlayerChatBubble(playerid, "выпил(а) джин", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 2:
			{
				if(player_info[playerid][pd_cash] < goods_price[2])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(business_info[h][bd_products] < 10)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				business_info[h][bd_income] += goods_price[2];


				GivePlayerSatiety(playerid, 5);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_products] -= 10;


				GivePlayerMoneyAC(playerid, -goods_price[2]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили пиво");
				SetPlayerChatBubble(playerid, "выпил(а) пиво", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 3:
			{
				if(business_info[h][bd_products] < 10)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[3])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);


				GivePlayerSatiety(playerid, 10);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[3];
				business_info[h][bd_products] -= 10;


				GivePlayerMoneyAC(playerid, -goods_price[3]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили саке");
				SetPlayerChatBubble(playerid, "выпил(а) саке", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 4:
			{
				if(business_info[h][bd_products] < 15)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[4])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);


				GivePlayerSatiety(playerid, 10);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[4];
				business_info[h][bd_products] -= 15;


				GivePlayerMoneyAC(playerid, -goods_price[4]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили стакан водки");
				SetPlayerChatBubble(playerid, "выпил(а) водку", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 5:
			{
				if(business_info[h][bd_products] < 30)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[5])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[5];


				GivePlayerSatiety(playerid, 10);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_products] -= 30;


				GivePlayerMoneyAC(playerid, -goods_price[5]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили бокал шампанского");
				SetPlayerChatBubble(playerid, "выпил(а) шампанское", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 6:
			{
				if(business_info[h][bd_products] < 20)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[6])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 20);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[6];
				business_info[h][bd_products] -= 20;


				GivePlayerMoneyAC(playerid, -goods_price[6]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили текилу");
				SetPlayerChatBubble(playerid, "выпил(а) текилу", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 7:
			{
				if(business_info[h][bd_products] < 20)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[7])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 20);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[7];
				business_info[h][bd_products] -= 20;


				GivePlayerMoneyAC(playerid, -goods_price[7]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили виски");
				SetPlayerChatBubble(playerid, "выпил(а) виски", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 8:
			{
				if(business_info[h][bd_products] < 20)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[8])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 20);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[8];
				business_info[h][bd_products] -= 20;


				GivePlayerMoneyAC(playerid, -goods_price[8]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили коньяк");
				SetPlayerChatBubble(playerid, "выпил(а) коньяк", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 5000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 9:
			{
				if(business_info[h][bd_products] < 30)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[9])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 30);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[9];
				business_info[h][bd_products] -= 30;


				GivePlayerMoneyAC(playerid, -goods_price[9]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили ликер");
				SetPlayerChatBubble(playerid, "выпил(а) ликёр", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 5000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 10:
			{
				if(business_info[h][bd_products] < 30)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[10])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 30);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[10];
				business_info[h][bd_products] -= 30;


				GivePlayerMoneyAC(playerid, -goods_price[10]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили ром");
				SetPlayerChatBubble(playerid, "выпил(а) ром", CPURPLE, 20.0, 10000);


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 5000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}

			case 11:
			{
				if(business_info[h][bd_products] < 30)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[11])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 30);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[11];
				business_info[h][bd_products] -= 30;


				GivePlayerMoneyAC(playerid, -goods_price[11]);
				SendClientMessage(playerid, CBLUEE, "Вы выпили абсент");


				if(GetPlayerDrunkLevel(playerid) < 20000)
					SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 5000);


				SetPlayerChatBubble(playerid, "выпил(а) абсент", CPURPLE, 20.0, 10000);


				if(player_info[playerid][pd_sex] == 1)
					ApplyAnimation(playerid, "VENDING", "VEND_Drink_P", 4.1, false, false, false, false, 0, SYNC_ALL);
				else
					ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, SYNC_ALL);


				return 1;
			}
		}
	}


	return 1;
}


DialogResponse:DinerMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_hunger] >= 100)
	{
		ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0, SYNC_ALL);
		SetPlayerChatBubble(playerid, "блюёт", CPURPLE, 20.0, 10000);

		return 1;
	}


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[h][bd_bar_x], business_info[h][bd_bar_y], business_info[h][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[h][bd_world])
			continue;


		new goods_price[6];

		goods_price[0] = business_info[h][bd_goods_price];
		goods_price[1] = business_info[h][bd_goods_price] * 2;
		goods_price[2] = business_info[h][bd_goods_price] * 3;
		goods_price[3] = business_info[h][bd_goods_price] * 4;
		goods_price[4] = business_info[h][bd_goods_price] * 5;
		goods_price[5] = business_info[h][bd_goods_price] * 6;


		switch(listitem)
		{
			case 0:
			{
				if(business_info[h][bd_products] < 5)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[0])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 5);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[0];
				business_info[h][bd_products] -= 5;


				GivePlayerMoneyAC(playerid, -goods_price[0]);
				SetPlayerChatBubble(playerid, "съел(а) бургер", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0, SYNC_ALL);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}

			case 1:
			{
				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[1])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 10);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[1];
				business_info[h][bd_products] -= 50;


				GivePlayerMoneyAC(playerid, -goods_price[1]);
				SetPlayerChatBubble(playerid, "съел(а) рыбный суп", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0, SYNC_ALL);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}

			case 2:
			{
				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[2])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[2];


				GivePlayerSatiety(playerid, 15);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_products] -= 50;


				SetPlayerChatBubble(playerid, "съел(а) большой бургер", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0, SYNC_ALL);
				GivePlayerMoneyAC(playerid, -goods_price[2]);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}

			case 3:
			{
				if(business_info[h][bd_products] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[3])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 20);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[3];
				business_info[h][bd_products] -= 100;


				SetPlayerChatBubble(playerid, "съела(а) котлеты", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0, SYNC_ALL);
				GivePlayerMoneyAC(playerid, -goods_price[3]);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}

			case 4:
			{
				if(business_info[h][bd_products] < 100)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[4])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				GivePlayerSatiety(playerid, 25);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_income] += goods_price[4];
				business_info[h][bd_products] -= 100;


				SetPlayerChatBubble(playerid, "съела(а) пельмени", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0, SYNC_ALL);
				GivePlayerMoneyAC(playerid, -goods_price[4]);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}

			case 5:
			{
				if(business_info[h][bd_products] < 150)
					return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


				if(player_info[playerid][pd_cash] < goods_price[5])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[5];


				GivePlayerSatiety(playerid, 30);


				business_info[h][bd_clients] += 1;
				business_info[h][bd_products] -= 150;


				SetPlayerChatBubble(playerid, "съела(а) гамбургер", CPURPLE, 20.0, 10000);
				ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0, SYNC_ALL);
				GivePlayerMoneyAC(playerid, -goods_price[5]);
				PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			}
		}
	}


	return 1;
}


DialogResponse:PizzeriaMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new Float:health;

	GetPlayerHealth(playerid, health);


	if(player_info[playerid][pd_hunger] >= 100)
	{
		ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0, SYNC_ALL);
		SendClientMessage(playerid, CREDD, "Вас тошнит, хватит есть!");
		SetPlayerChatBubble(playerid, "блюёт", CPURPLE, 20.0, 10000);

		return 1;
	}


	for(new h = 0; h < sizeof business_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, business_info[h][bd_bar_x], business_info[h][bd_bar_y], business_info[h][bd_bar_z]))
		{
			if(GetPlayerVirtualWorld(playerid) == business_info[h][bd_world])
			{
				new goods_price[6];

				goods_price[0] = business_info[h][bd_goods_price];
				goods_price[1] = business_info[h][bd_goods_price] * 2;
				goods_price[2] = business_info[h][bd_goods_price] * 3;
				goods_price[3] = business_info[h][bd_goods_price] * 4;
				goods_price[4] = business_info[h][bd_goods_price] * 5;
				goods_price[5] = business_info[h][bd_goods_price] * 6;


				switch(listitem)
				{
					case 0:
					{
						if(business_info[h][bd_products] < 50)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[0])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						GivePlayerSatiety(playerid, 5);


						business_info[h][bd_income] += goods_price[0];
						business_info[h][bd_products] -= 50;


						GivePlayerMoneyAC(playerid, -goods_price[0]);


						business_info[h][bd_clients] += 1;


						SetPlayerChatBubble(playerid, "съела(а) маленькую пиццу", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}

					case 1:
					{
						if(business_info[h][bd_products] < 50)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[1])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						GivePlayerSatiety(playerid, 10);


						business_info[h][bd_income] += goods_price[1];
						business_info[h][bd_clients] += 1;
						business_info[h][bd_products] -= 50;


						GivePlayerMoneyAC(playerid, -goods_price[1]);
						SetPlayerChatBubble(playerid, "съела(а) пиццу с грибами", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}

					case 2:
					{
						if(business_info[h][bd_products] < 50)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[2])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						business_info[h][bd_income] += goods_price[2];
						business_info[h][bd_clients] += 1;


						GivePlayerSatiety(playerid, 15);


						business_info[h][bd_products] -= 50;


						GivePlayerMoneyAC(playerid, -goods_price[2]);
						SetPlayerChatBubble(playerid, "съела(а) пиццу с сыром", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}

					case 3:
					{
						if(business_info[h][bd_products] < 50)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[3])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						GivePlayerSatiety(playerid, 20);


						business_info[h][bd_income] += goods_price[3];
						business_info[h][bd_clients] += 1;
						business_info[h][bd_products] -= 50;


						GivePlayerMoneyAC(playerid, -goods_price[3]);
						SetPlayerChatBubble(playerid, "съела(а) большую пиццу", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}

					case 4:
					{
						if(business_info[h][bd_products] < 100)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[4])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						GivePlayerSatiety(playerid, 25);


						business_info[h][bd_income] += goods_price[4];
						business_info[h][bd_products] -= 100;


						GivePlayerMoneyAC(playerid, -goods_price[4]);


						business_info[h][bd_clients] += 1;


						SetPlayerChatBubble(playerid, "съела(а) пиццу с ветчиной", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}

					case 5:
					{
						if(business_info[h][bd_products] < 150)
							return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);


						if(player_info[playerid][pd_cash] < goods_price[5])
							return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


						business_info[h][bd_income] += goods_price[5];


						GivePlayerSatiety(playerid, 30);


						business_info[h][bd_clients] += 1;
						business_info[h][bd_products] -= 150;


						GivePlayerMoneyAC(playerid, -goods_price[5]);
						SetPlayerChatBubble(playerid, "съела(а) пиццу с мясом", CPURPLE, 20.0, 10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0, SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);


						return 1;
					}
				}
			}
		}
	}


	return 1;
}


DialogResponse:BuyProduct(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new goods_price[7];

	for(new h = 0; h < sizeof business_info; h++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[h][bd_bar_x], business_info[h][bd_bar_y], business_info[h][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[h][bd_world])
			continue;


		goods_price[0] = business_info[h][bd_goods_price];
		goods_price[1] = business_info[h][bd_goods_price] * 2;
		goods_price[2] = business_info[h][bd_goods_price] * 3;
		goods_price[3] = business_info[h][bd_goods_price] * 4;
		goods_price[4] = business_info[h][bd_goods_price] * 5;
		goods_price[5] = business_info[h][bd_goods_price] * 6;
		goods_price[6] = business_info[h][bd_goods_price] * 7;


		switch(listitem)
		{
			case 2:
			{
				if(business_info[h][bd_products] < 5)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[2])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[2];
				business_info[h][bd_products] -= 5;


				GivePlayerMoneyAC(playerid, -goods_price[2]);

				new next_number = 1000 + random(89999);

				player_info[playerid][pd_phone_number] = next_number;


				SendClientMessage(playerid, CBLUEE, "Вы купили новый номер телефона. Ваш новый номер: %i", next_number);


				return 1;
			}

			case 1:
			{
				if(player_info[playerid][pd_phone_book])
					return SendClientMessage(playerid, CGRADD, "У вас уже есть данная вещь");


				if(business_info[h][bd_products] < 10)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[1])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[1];
				business_info[h][bd_products] -= 10;


				GivePlayerMoneyAC(playerid, -goods_price[1]);


				player_info[playerid][pd_phone_book] = true;


				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы купили телефонную книгу. Теперь вы можете узнать номер любого игрока."
				);
				SendClientMessage(
					playerid,
					-1,
					"Узнать телефон игрока можно кликнув в меню 'Tab' по его нику, или команой /number"
				);


				return 1;
			}

			case 0:
			{
				if(player_info[playerid][pd_directory])
					return SendClientMessage(playerid, CGRADD, "У вас уже есть данная вещь");


				if(business_info[h][bd_products] < 20)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[0])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[0];
				business_info[h][bd_products] -= 20;


				GivePlayerMoneyAC(playerid, -goods_price[0]);
				SendClientMessage(playerid, CBLUEE, "Вы купили справочник: (/dir)ectory.");


				player_info[playerid][pd_directory] = true;


				return 1;
			}

			case 3:
			{
				if(player_info[playerid][pd_house] == NO_HOUSE)
					return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[3])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				house_info[player_info[playerid][pd_house]][hd_heal_upgrade] += 10;
				business_info[h][bd_income] += goods_price[3];
				business_info[h][bd_products] -= 100;


				GivePlayerMoneyAC(playerid, -goods_price[3]);
				SendClientMessage(playerid, CBLUEE, "Вы купили в свой дом 10 аптечек");


				return 1;
			}

			case 4:
			{
				if(business_info[h][bd_products] < 10)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[4])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[4];
				business_info[h][bd_products] -= 10;


				GivePlayerMoneyAC(playerid, -goods_price[4]);
				GivePlayerWeaponAC(playerid, 43, 10);
				SendClientMessage(playerid, CBLUEE, "Вы купили фотоаппарат (10 снимков)");


				return 1;
			}

			case 6:
			{
				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[0])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[0];
				business_info[h][bd_products] -= 50;


				GivePlayerMoneyAC(playerid, -goods_price[0]);


				spray_can[playerid] = true;


				SendClientMessage(playerid, CBLUEE, "Вы купили перцовый балончик");
				SendClientMessage(playerid, -1, "Теперь вам не страшны маньяки.");


				return 1;
			}

			case 5:
			{
				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[6])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[6];
				business_info[h][bd_products] -= 50;


				GivePlayerWeaponAC(playerid, 14, 1);
				SendClientMessage(playerid, CBLUEE, "Вы купили цветы");
				GivePlayerMoneyAC(playerid, -goods_price[6]);


				return 1;
			}

			case 7:
			{
				if(business_info[h][bd_products] < 100)
					return SendClientMessage(playerid, CGRADD, "В магазине нет парашютов");


				if(player_info[playerid][pd_cash] < goods_price[6])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				business_info[h][bd_income] += goods_price[6];
				business_info[h][bd_products] -= 100;


				GivePlayerMoneyAC(playerid, -goods_price[6]);
				SendClientMessage(playerid, CBLUEE, "Вы купили парашют");
				GivePlayerWeaponAC(playerid, 46, 1);


				return 1;
			}

			case 8:
			{
				if(player_info[playerid][pd_house] == NO_HOUSE)
					return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


				if(business_info[h][bd_products] < 50)
					return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);


				if(player_info[playerid][pd_cash] < goods_price[3])
					return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


				if(house_info[player_info[playerid][pd_house]][hd_safe] == 1)
					return SendClientMessage(playerid, CGRADD, "В вашем доме уже есть сейф");


				house_info[player_info[playerid][pd_house]][hd_safe] = 1;
				business_info[h][bd_income] += goods_price[3];
				business_info[h][bd_products] -= 50;


				GivePlayerMoneyAC(playerid, -goods_price[3]);
				SendClientMessage(playerid, CBLUEE, "Вы купили в свой дом сейф");


				return 1;
			}
		}
	}


	return 1;
}


DialogCreate:BuyGunList(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunList,
		DIALOG_STYLE_LIST,
		"{30C3F0}Доступное оружие",
		"Desert Eagle\t\t[$500]\nSilenced 9mm\t\t[$300]\nCountry Rifle\t\t[$750]\nShotgun\t\t[$500]\nSMG\t\t\t[$250]\nM4\t\t\t[$500]\nAK-47\t\t\t[$500]\nTear Gas\t\t[$1000]\n \nGolf Club\t\t[$1200]\nBaseball Bat\t\t[$1000]\nShovel\t\t\t[$1200]\nPool Cue\t\t[$1300]\nKatana\t\t\t[$2500]\nPurple Dildo\t\t[$1500]\nFlowers\t\t[$3000]",
		BUTTON_NEXT,
		"Выйти"
	);
}

DialogResponse:BuyGunList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:BuyGunAmmo7);

		case 1:
			Dialog_Show(playerid, Dialog:BuyGunAmmo2);

		case 2:
			Dialog_Show(playerid, Dialog:BuyGunAmmo8);

		case 3:
			Dialog_Show(playerid, Dialog:BuyGunAmmo6);

		case 4:
			Dialog_Show(playerid, Dialog:BuyGunAmmo5);

		case 5:
			Dialog_Show(playerid, Dialog:BuyGunAmmo4);

		case 6:
			Dialog_Show(playerid, Dialog:BuyGunAmmo3);

		case 7:
			Dialog_Show(playerid, Dialog:BuyGunAmmo1);

		case 9:
		{
			if(player_info[playerid][pd_cash] < 1200)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 2, 1);
			GivePlayerMoneyAC(playerid, -1200);
			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1200$");


			return 1;
		}

		case 10:
		{
			if(player_info[playerid][pd_cash] < 1000)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 5, 1);
			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $1000");
			GivePlayerMoneyAC(playerid, -1000);


			return 1;
		}

		case 11:
		{
			if(player_info[playerid][pd_cash] < 1200)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 6, 1);
			GivePlayerMoneyAC(playerid, -1200);
			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1200$");


			return 1;
		}

		case 12:
		{
			if(player_info[playerid][pd_cash] < 1300)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 7, 1);


			player_info[playerid][pd_cash] -= 1300;


			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1300$");
			ShowMoneyChange(playerid, -1300);


			return 1;
		}

		case 13:
		{
			if(player_info[playerid][pd_cash] < 2500)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 8, 1);


			player_info[playerid][pd_cash] -= 2500;


			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 2500$");
			ShowMoneyChange(playerid, -2500);


			return 1;
		}

		case 14:
		{
			if(player_info[playerid][pd_cash] < 1500)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 10, 1);


			player_info[playerid][pd_cash] -= 1500;


			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1500$");
			ShowMoneyChange(playerid, -1500);


			return 1;
		}

		case 15:
		{
			if(player_info[playerid][pd_cash] < 3000)
				return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


			GivePlayerWeaponAC(playerid, 14, 1);


			player_info[playerid][pd_cash] -= 3000;


			SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 3000$");
			ShowMoneyChange(playerid, -3000);


			return 1;
		}
	}


	return 1;
}


DialogCreate:BuyGunAmmo1(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo1,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo1(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo4);


	if(ammo_amount < 1 || ammo_amount > 10)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 10");


	if(player_info[playerid][pd_cash] < ammo_amount * 1000)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 17, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 1000;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 1000);
	ShowMoneyChange(playerid, -ammo_amount * 1000);


	return 1;
}


DialogCreate:BuyGunAmmo2(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo2,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo2(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo2);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 300)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 23, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 300;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 300);
	ShowMoneyChange(playerid, -ammo_amount * 300);


	return 1;
}


DialogCreate:BuyGunAmmo3(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo3,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo3(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo4);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 500)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 30, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 500;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 500);
	ShowMoneyChange(playerid, -ammo_amount * 500);


	return 1;
}


DialogCreate:BuyGunAmmo4(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo4,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo4(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo4);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 500)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 31, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 500;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 500);
	ShowMoneyChange(playerid, -ammo_amount * 500);


	return 1;
}


DialogCreate:BuyGunAmmo5(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo5,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo5(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo5);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 250)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 29, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 250;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 250);
	ShowMoneyChange(playerid, -ammo_amount * 250);


	return 1;
}


DialogCreate:BuyGunAmmo6(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo6,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo6(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo6);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 500)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 25, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 500;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 500);
	ShowMoneyChange(playerid, -ammo_amount * 500);


	return 1;
}


DialogCreate:BuyGunAmmo7(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo7,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo7(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo7);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 500)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 24, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 500;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 500);
	ShowMoneyChange(playerid, -ammo_amount * 500);


	return 1;
}


DialogCreate:BuyGunAmmo8(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BuyGunAmmo8,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:BuyGunAmmo8(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::buygun(playerid, "");


	new ammo_amount;

	ammo_amount = strval(inputtext);


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:BuyGunAmmo8);


	if(ammo_amount < 1 || ammo_amount > 1000)
		return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");


	if(player_info[playerid][pd_cash] < ammo_amount * 750)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	GivePlayerWeaponAC(playerid, 33, ammo_amount);


	player_info[playerid][pd_cash] -= ammo_amount * 750;


	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i", ammo_amount * 750);
	ShowMoneyChange(playerid, -ammo_amount * 750);


	return 1;
}


DialogResponse:BuyWeapon(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return SendClientMessage(playerid, CBLUEE, "Вы отказались от покупки оружия");


	if(player_info[playerid][pd_cash] < gun_sale_data[3])
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	SendClientMessage(
		gun_sale_data[4],
		CBLUEE,
		"Вы собрали оружие из %i матов, и продали его %s'у за $%i",
		2 * gun_sale_data[1],
		PlayerName(playerid),
		gun_sale_data[3]
	);
	SendClientMessage(playerid, CBLUEE, "Вы купили оружие у %s за $%i", PlayerName(gun_sale_data[4]), gun_sale_data[3]);
	GivePlayerMoneyAC(playerid, -gun_sale_data[3]);
	GivePlayerWeaponAC(playerid, gun_sale_data[2], gun_sale_data[1]);


	player_info[gun_sale_data[4]][pd_materials] -= (2 * gun_sale_data[1]);


	GivePlayerMoneyAC(gun_sale_data[4], gun_sale_data[3]);
	format(
		string,
		sizeof string,
		"%s сделал(а) оружие из материалов и передал(а) в руки %s",
		PlayerName(gun_sale_data[4]),
		PlayerName(playerid)
	);
	SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	if(!IsPlayerInGang(playerid))
		GivePlayerLawfulness(playerid, -10);


	return 1;
}



CMD:number(playerid, const params[])
{
	new target_id;

	if(!player_info[playerid][pd_phone_book])
		return SendClientMessage(playerid, CGRADD, "У вас нет телефонной книги.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /number [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SendClientMessage(
		playerid,
		0x4A9595AA,
		"- %s [тел: %i]",
		PlayerName(target_id),
		player_info[target_id][pd_phone_number]
	);


	return 1;
}


CMD:eat(playerid, const params[])
{
	new
		menu_text[400],
		goods_price[6];

	for(new i = 0; i < sizeof business_info; i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_bar_x], business_info[i][bd_bar_y], business_info[i][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[i][bd_world])
			continue;


		goods_price[0] = business_info[i][bd_goods_price];
		goods_price[1] = business_info[i][bd_goods_price] * 2;
		goods_price[2] = business_info[i][bd_goods_price] * 3;
		goods_price[3] = business_info[i][bd_goods_price] * 4;
		goods_price[4] = business_info[i][bd_goods_price] * 5;
		goods_price[5] = business_info[i][bd_goods_price] * 6;


		switch(i)
		{
			case 7, 8, 18, 21, 22, 25, 30, 31, 32:
			{
				format(
					menu_text,
					sizeof menu_text,
					"Бургер \t\t\t{4EF048} $%i\nРыбный суп \t\t{4EF048} $%i\nБольшой бургер \t{4EF048} $%i\nКотлеты \t\t{4EF048} $%i\nПельмени \t\t{4EF048} $%i\nГамбургер \t\t{4EF048} $%i",
					goods_price[0],
					goods_price[1],
					goods_price[2],
					goods_price[3],
					goods_price[4],
					goods_price[5]
				);
				Dialog_Open(
					playerid,
					Dialog:DinerMenu,
					DIALOG_STYLE_LIST,
					"{30C3F0}Закусочная",
					menu_text,
					"Заказать",
					BUTTON_CANCEL
				);

				return 1;
			}

			case 16, 11, 17, 19, 20, 24, 26, 27, 29, 33, 9, 10:
			{
				format(
					menu_text,
					sizeof menu_text,
					"Пицца маленькая \t\t{4EF048} $%i\nПицца с грибами \t\t{4EF048} $%i\nПицца с сыром \t\t{4EF048} $%i\nПицца большая \t\t{4EF048} $%i\nПицца с ветчиной \t\t{4EF048} $%i\nПицца с куринным мясом \t{4EF048} $%i",
					goods_price[0],
					goods_price[1],
					goods_price[2],
					goods_price[3],
					goods_price[4],
					goods_price[5]
				);
				Dialog_Open(
					playerid,
					Dialog:PizzeriaMenu,
					DIALOG_STYLE_LIST,
					"{30C3F0}Пиццерия",
					menu_text,
					"Заказать",
					BUTTON_CANCEL
				);

				return 1;
			}
		}
	}

	return 1;
}


CMD:buy(playerid, const params[])
{
	new
		menu_text[460],
		goods_price[7];

	for(new i = 0; i < sizeof business_info; i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_bar_x], business_info[i][bd_bar_y], business_info[i][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[i][bd_world])
			continue;


		switch(i)
		{
			case 12, 13, 14, 15:
			{
				goods_price[0] = business_info[i][bd_goods_price];
				goods_price[1] = business_info[i][bd_goods_price] * 2;
				goods_price[2] = business_info[i][bd_goods_price] * 3;
				goods_price[3] = business_info[i][bd_goods_price] * 4;
				goods_price[4] = business_info[i][bd_goods_price] * 5;
				goods_price[5] = business_info[i][bd_goods_price] * 7;
				goods_price[6] = business_info[i][bd_goods_price] * 8;

				format(
					menu_text,
					sizeof menu_text,
					"- Справочник \t\t\t{4EF048} $%i\n- Телефонная книга \t\t{4EF048} $%i\n- Изменить номер телефона \t{4EF048} $%i\n- Аптечки \t\t\t{4EF048} $%i\n- Фотоаппарат (10 снимков)\t{4EF048} $%i\n- Букет цветов \t\t\t{4EF048} $%i\n- Перцовый балончик \t\t{4EF048} $%i\n- Парашют \t\t\t{4EF048} $%i\n- Сейф \t\t\t{4EF048} $%i",
					goods_price[0],
					goods_price[1],
					goods_price[2],
					goods_price[3],
					goods_price[4],
					goods_price[5],
					goods_price[0],
					goods_price[5],
					goods_price[3]
				);
				Dialog_Open(
					playerid,
					Dialog:BuyProduct,
					DIALOG_STYLE_LIST,
					"{30C3F0}Выберите продукт:",
					menu_text,
					"Купить",
					BUTTON_CANCEL
				);
			}
		}
	}

	return 1;
}


CMD:drink(playerid, const params[])
{
	new
		menu_text[400],
		goods_price[12];

	for(new i = 0; i < sizeof business_info; i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 3.0, business_info[i][bd_bar_x], business_info[i][bd_bar_y], business_info[i][bd_bar_z]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != business_info[i][bd_world])
			continue;


		goods_price[0] = business_info[i][bd_goods_price];
		goods_price[1] = business_info[i][bd_goods_price] * 2;
		goods_price[2] = business_info[i][bd_goods_price] * 3;
		goods_price[3] = business_info[i][bd_goods_price] * 4;
		goods_price[4] = business_info[i][bd_goods_price] * 5;
		goods_price[5] = business_info[i][bd_goods_price] * 6;
		goods_price[6] = business_info[i][bd_goods_price] * 7;
		goods_price[7] = business_info[i][bd_goods_price] * 8;
		goods_price[8] = business_info[i][bd_goods_price] * 9;
		goods_price[9] = business_info[i][bd_goods_price] * 10;
		goods_price[10] = business_info[i][bd_goods_price] * 11;
		goods_price[11] = business_info[i][bd_goods_price] * 12;


		switch(i)
		{
			case 0, 1, 2, 3, 4, 23, 5, 34, 35, 28, 6, 36:
			{
				format(
					menu_text,
					sizeof menu_text,
					"Капучино \t{4EF048} $%i\nДжин \t\t{4EF048} $%i\nПиво \t\t{4EF048} $%i\nСаке \t\t{4EF048} $%i\nВодка \t\t{4EF048} $%i\nШампанское \t{4EF048} $%i\nТекила \t{4EF048} $%i\nВиски \t\t{4EF048} $%i\nКоньяк \t{4EF048} $%i\nЛикёр \t\t{4EF048} $%i\nРом \t\t{4EF048} $%i\nАбсент \t\t{4EF048} $%i",
					goods_price[0],
					goods_price[1],
					goods_price[2],
					goods_price[3],
					goods_price[4],
					goods_price[5],
					goods_price[6],
					goods_price[7],
					goods_price[8],
					goods_price[9],
					goods_price[10],
					goods_price[11]
				);
				Dialog_Open(
					playerid,
					Dialog:BarMenu,
					DIALOG_STYLE_LIST,
					"{30C3F0}Меню барной стойки:",
					menu_text,
					"Выпить",
					BUTTON_CANCEL
				);
			}
		}
	}

	return 1;
}


CMD:buygam(playerid, const params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, -2236.9150, 130.1768, 1035.4141))
		return 1;


	Dialog_Show(playerid, Dialog:ToyShop);


	return 1;
}


CMD:buygun(playerid, const params[])
{
	if(GetPlayerVirtualWorld(playerid) != 0)
		return 1;


	if(!player_info[playerid][pd_gun_license])
		return SendClientMessage(playerid, CGRADD, "У вас нет лицензии на оружие! (/GPS » Важные места » Автошкола)");


	if(IsPlayerInRangeOfPoint(playerid, 10.0, 286.9145, -38.6596, 1001.5156) || IsPlayerInRangeOfPoint(playerid, 10.0, 285.9187, -86.7644, 1001.5229) || IsPlayerInRangeOfPoint(playerid, 10.0, 313.7110, -140.3784, 999.6016))
	{
		Dialog_Show(playerid, Dialog:BuyGunList);

		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не в магазине оружия.");
}
