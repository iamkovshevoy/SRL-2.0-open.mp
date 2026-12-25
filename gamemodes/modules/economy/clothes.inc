#if defined _srl_economy_clothes_included
	#endinput
#endif
#define _srl_economy_clothes_included

#include <YSI_Coding\y_hooks>

new shop_skins_male[50][2] =
{
	{
		66, 1000
	},
	{
		143, 1000
	},
	{
		50, 1000
	},
	{
		79, 1000
	},
	{
		96, 1000
	},
	{
		239, 1000
	},
	{
		135, 1000
	},
	{
		15, 2000
	},
	{
		160, 2000
	},
	{
		155, 2000
	},
	{
		24, 50000
	},
	{
		94, 50000
	},
	{
		23, 300000
	},
	{
		259, 500000
	},
	{
		73, 500000
	},
	{
		185, 1000000
	},
	{
		184, 1000000
	},
	{
		22, 1500000
	},
	{
		21, 1500000
	},
	{
		101, 1500000
	},
	{
		4, 1500000
	},
	{
		5, 1600000
	},
	{
		29, 1700000
	},
	{
		28, 1800000
	},
	{
		20, 1900000
	},
	{
		19, 1900000
	},
	{
		18, 1900000
	},
	{
		17, 1900000
	},
	{
		254, 2000000
	},
	{
		67, 2000000
	},
	{
		6, 2000000
	},
	{
		289, 2000000
	},
	{
		248, 2000000
	},
	{
		100, 2000000
	},
	{
		247, 2000000
	},
	{
		228, 2000000
	},
	{
		249, 2500000
	},
	{
		82, 2500000
	},
	{
		83, 2500000
	},
	{
		84, 2500000
	},
	{
		293, 2500000
	},
	{
		242, 3000000
	},
	{
		122, 3000000
	},
	{
		121, 3000000
	},
	{
		126, 4000000
	},
	{
		295, 4000000
	},
	{
		46, 5000000
	},
	{
		294, 5000000
	},
	{
		292, 6000000
	},
	{
		3, 7000000
	}
};

new shop_skins_female[13][2] =
{
	{
		192, 100000
	},
	{
		216, 100000
	},
	{
		11, 500000
	},
	{
		219, 1000000
	},
	{
		93, 2000000
	},
	{
		211, 2000000
	},
	{
		233, 2000000
	},
	{
		148, 3000000
	},
	{
		169, 4000000
	},
	{
		141, 5000000
	},
	{
		76, 5000000
	},
	{
		150, 5000000
	},
	{
		214, 5000000
	}
};



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == main_pickup[46])
	{
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 418.4599, -82.3533, 1001.8047);
		SetPlayerFacingAngle(playerid, 356.7376);

		return 1;
	}

	else if(pickupid == main_pickup[47])
	{
		new skin = 2 + random(100);

		SetPlayerVirtualWorld(playerid, skin);
		SetPlayerPos(playerid, 418.4803, -74.5501, 1001.8047);
		SetPlayerCameraPos(playerid, 418.4803 + 3.0, -74.5501, 1001.8047);
		SetPlayerCameraLookAt(playerid, 418.4803, -74.5501, 1001.8047);
		TogglePlayerControllable(playerid, false);
		ShowMenuForPlayer(clothes_shop_menu[0], playerid);


		clothes_menu_open[playerid] = true;


		return 1;
	}

	else if(pickupid == binco_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerInterior(playerid, 15);
		SetPlayerPosAC(playerid, 207.5585, -109.0255, 1005.1328);
		SetPlayerFacingAngle(playerid, 355.6600);

		return 1;
	}

	else if(pickupid == binco_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
		SetPlayerFacingAngle(playerid, 348.2888);

		return 1;
	}

	else if(pickupid == victim_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 225.2378, -8.0487, 1002.2109);
		SetPlayerFacingAngle(playerid, 89.5070);

		return 1;
	}

	else if(pickupid == victim_pickup[1])
	{
		if(player_info[playerid][pd_faction] == F_NONE)
			SetPlayerActiveSkin(playerid);


		SetPlayerVirtualWorld(playerid, 0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
		SetPlayerFacingAngle(playerid, 101.4322);


		return 1;
	}

	else if(pickupid == skin_shop_pickup[0])
	{
		if(player_info[playerid][pd_sex] != 1)
			return SendClientMessage(playerid, CBLUEE, "Вы ошиблись кабинкой");


		if(player_info[playerid][pd_faction] != F_NONE)
			return Dialog_Show(playerid, Dialog:SkinActions);


		if(player_info[playerid][pd_faction] == F_NONE)
			return callcmd::buyodezhda(playerid, "");
	}

	else if(pickupid == skin_shop_pickup[2])
	{
		if(player_info[playerid][pd_faction] != F_NONE)
			return Dialog_Show(playerid, Dialog:SkinActions);


		if(player_info[playerid][pd_faction] == F_NONE)
			return callcmd::buyodezhda(playerid, "");
	}

	else if(pickupid == skin_shop_pickup[1])
	{
		if(player_info[playerid][pd_sex] != 2)
			return SendClientMessage(playerid, CBLUEE, "Вы ошиблись кабинкой");


		if(player_info[playerid][pd_faction] != F_NONE)
			return Dialog_Show(playerid, Dialog:SkinActions);


		if(player_info[playerid][pd_faction] == F_NONE)
			return callcmd::buyodezhda(playerid, "");
	}

	return 1;
}


hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);

	if(menu == buy_clothes_menu)
	{
		if(GetPlayerVirtualWorld(playerid) == 0)
			return HideMenuForPlayer(buy_clothes_menu, playerid);


		if(GetPlayerInterior(playerid) == 5 || GetPlayerInterior(playerid) == 15)
		{
			switch(row)
			{
				case 0:
					return 1;

				case 1:
				{
					if(player_info[playerid][pd_sex] == 1)
					{
						shop_skin_index[playerid]++;

						if(shop_skin_index[playerid] >= 50)
							shop_skin_index[playerid] = 0;


						SetPlayerSkin(playerid, shop_skins_male[shop_skin_index[playerid]][0]);
						GameTextForPlayer(
							playerid,
							"~g~COST: ~w~$%i",
							9999,
							GAME_TEXT_SUBTITLE,
							shop_skins_male[shop_skin_index[playerid]][1]
						);
					}
					else
					{
						shop_skin_index[playerid]++;

						if(shop_skin_index[playerid] >= 13)
							shop_skin_index[playerid] = 0;


						SetPlayerSkin(playerid, shop_skins_female[shop_skin_index[playerid]][0]);
						GameTextForPlayer(
							playerid,
							"~g~COST: ~w~$%i",
							9999,
							GAME_TEXT_SUBTITLE,
							shop_skins_female[shop_skin_index[playerid]][1]
						);
					}


					ShowMenuForPlayer(buy_clothes_menu, playerid);
				}

				case 2:
				{
					if(player_info[playerid][pd_sex] == 1)
					{
						new cost;

						cost = shop_skins_male[shop_skin_index[playerid]][1];

						if(player_info[playerid][pd_cash] >= cost)
						{
							if(player_info[playerid][pd_house] != NO_HOUSE)
							{
								SetPlayerSkin(playerid, GetPlayerSkin(playerid));
								GivePlayerMoneyAC(playerid, -cost);


								shop_skin_index[playerid] = 0;


								Dialog_Show(playerid, Dialog:ShelfSelect);


								return 1;
							}
							else
							{
								player_info[playerid][pd_skin][0] = GetPlayerSkin(playerid);


								SetPlayerSkin(playerid, GetPlayerSkin(playerid));
								TogglePlayerControllable(playerid, true);
								SetPlayerVirtualWorld(playerid, 0);
								SetCameraBehindPlayer(playerid);
								SetPlayerInterior(playerid, 0);


								if(GetPlayerInterior(playerid) == 15)
								{
									SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
									SetPlayerFacingAngle(playerid, 348.2888);
								}
								else
								{
									SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
									SetPlayerFacingAngle(playerid, 101.4322);
								}


								GivePlayerMoneyAC(playerid, -cost);


								shop_skin_index[playerid] = 0;
								buying_clothes[playerid] = false;


								return 1;
							}
						}
						else
						{
							SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							ShowMenuForPlayer(buy_clothes_menu, playerid);
						}
					}
					else
					{
						new goods_price;

						goods_price = shop_skins_female[shop_skin_index[playerid]][1];

						if(player_info[playerid][pd_cash] >= goods_price)
						{
							if(player_info[playerid][pd_house] != NO_HOUSE)
							{
								SetPlayerSkin(playerid, GetPlayerSkin(playerid));
								GivePlayerMoneyAC(playerid, -goods_price);


								shop_skin_index[playerid] = 0;


								Dialog_Show(playerid, Dialog:ShelfSelect);


								return 1;
							}
							else
							{
								player_info[playerid][pd_skin][0] = GetPlayerSkin(playerid);


								SetPlayerSkin(playerid, GetPlayerSkin(playerid));
								TogglePlayerControllable(playerid, true);
								SetPlayerVirtualWorld(playerid, 0);
								SetCameraBehindPlayer(playerid);
								SetPlayerInterior(playerid, 0);


								if(GetPlayerInterior(playerid) == 15)
								{
									SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
									SetPlayerFacingAngle(playerid, 348.2888);
								}
								else
								{
									SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
									SetPlayerFacingAngle(playerid, 101.4322);
								}


								GivePlayerMoneyAC(playerid, -goods_price);


								shop_skin_index[playerid] = 0;
								buying_clothes[playerid] = false;


								return 1;
							}
						}
						else
						{
							SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							ShowMenuForPlayer(buy_clothes_menu, playerid);
						}
					}
				}

				case 3:
				{
					if(GetPlayerInterior(playerid) == 15)
					{
						SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
						SetPlayerFacingAngle(playerid, 348.2888);
					}
					else
					{
						SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
						SetPlayerFacingAngle(playerid, 101.4322);
					}


					SetPlayerActiveSkin(playerid);
					TogglePlayerControllable(playerid, true);
					SetPlayerVirtualWorld(playerid, 0);
					SetCameraBehindPlayer(playerid);
					SetPlayerInterior(playerid, 0);
					SetCameraBehindPlayer(playerid);
					SetPlayerVirtualWorld(playerid, 0);


					shop_skin_index[playerid] = 0;


					HideMenuForPlayer(buy_clothes_menu, playerid);


					buying_clothes[playerid] = false;
				}
			}
		}
	}

	else if(menu == wardrobe_menu)
	{
		switch(row)
		{
			case 1:
			{
				switch(player_info[playerid][pd_sex])
				{
					case 1:
					{
						if(player_info[playerid][pd_skin][1] == 230)
						{
							if(player_info[playerid][pd_skin][0] == 230)
							{
								ShowMenuForPlayer(wardrobe_menu, playerid);
								GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE);

								return 1;
							}
						}
					}

					case 2:
					{
						if(player_info[playerid][pd_skin][1] == 90)
						{
							if(player_info[playerid][pd_skin][0] == 90)
							{
								ShowMenuForPlayer(wardrobe_menu, playerid);
								GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE);

								return 1;
							}
						}
					}
				}


				SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);
				ShowMenuForPlayer(wardrobe_menu, playerid);
				GameTextForPlayer(playerid, "~w~Shelf ~g~1", 1000, GAME_TEXT_SUBTITLE);
				ApplyAnimation(playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0, SYNC_ALL);
			}

			case 2:
			{
				switch(player_info[playerid][pd_sex])
				{
					case 1:
					{
						if(player_info[playerid][pd_skin][1] == 230)
						{
							if(player_info[playerid][pd_skin][0] == 230)
							{
								ShowMenuForPlayer(wardrobe_menu, playerid);
								GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE);

								return 1;
							}
						}
					}

					case 2:
					{
						if(player_info[playerid][pd_skin][1] == 90)
						{
							if(player_info[playerid][pd_skin][0] == 90)
							{
								ShowMenuForPlayer(wardrobe_menu, playerid);
								GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE);

								return 1;
							}
						}
					}
				}


				SetPlayerSkin(playerid, player_info[playerid][pd_skin][1]);
				ShowMenuForPlayer(wardrobe_menu, playerid);
				GameTextForPlayer(playerid, "~w~Shelf ~g~2", 1000, GAME_TEXT_SUBTITLE);
				ApplyAnimation(playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0, SYNC_ALL);
			}

			case 3:
				callcmd::exit(playerid, "");
		}
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	if(shop_skin_index[playerid] != 0)
		HideMenuForPlayer(buy_clothes_menu, playerid);


	buying_clothes[playerid] = false;


	return 1;
}



DialogCreate:SkinActions(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:SkinActions,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Действия:",
		"{FFFFFF}Вы хотите переодеться или купить одежду?",
		"Переодеть",
		"Купить"
	);
}

DialogResponse:SkinActions(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");


		buying_clothes[playerid] = false;


		ShowMenuForPlayer(skin_select_menu[0], playerid);

		new world = random(123);

		SetPlayerVirtualWorld(playerid, world);
		TogglePlayerControllable(playerid, false);


		skin_select_index[playerid] = 2;


		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerInterior(playerid, 15);
			SetPlayerPosAC(playerid, 217.6159, -100.2821, 1005.2578);
			SetPlayerFacingAngle(playerid, 89.6608);
			SetPlayerCameraPos(playerid, 212.8830, -100.2558, 1005.2578);
			SetPlayerCameraLookAt(playerid, 217.6159, -100.2821, 1005.2578);
		}
		else
		{
			SetPlayerInterior(playerid, 5);
			SetPlayerPosAC(playerid, 222.3489, -8.5845, 1002.2109);
			SetPlayerFacingAngle(playerid, 266.7302);
			SetPlayerCameraPos(playerid, 222.3489 + 3, -8.5845, 1002.2109);
			SetPlayerCameraLookAt(playerid, 222.3489, -8.5845, 1002.2109);
		}


		switch(player_info[playerid][pd_faction])
		{
			case 1, 10, 21:
				invite_skin[playerid] = 283;

			case 2:
				invite_skin[playerid] = 286;

			case 3, 19:
				invite_skin[playerid] = 287;

			case 4:
				invite_skin[playerid] = 100;

			case 5:
				invite_skin[playerid] = 223;

			case 6:
				invite_skin[playerid] = 120;

			case 7:
				invite_skin[playerid] = 57;

			case 8:
				invite_skin[playerid] = 171;

			case 9:
				invite_skin[playerid] = 250;

			case 11:
				invite_skin[playerid] = 59;

			case 12:
				invite_skin[playerid] = 102;

			case 13:
				invite_skin[playerid] = 108;

			case 14:
				invite_skin[playerid] = 111;

			case 15:
				invite_skin[playerid] = 106;

			case 16:
				invite_skin[playerid] = 250;

			case 17:
				invite_skin[playerid] = 114;

			case 18:
				invite_skin[playerid] = 173;

			case 20:
				invite_skin[playerid] = 250;

			case F_MEDICS:
				invite_skin[playerid] = 70;
		}


		skin_select_faction[playerid] = player_info[playerid][pd_faction];
		player_info[playerid][pd_uniform_skin] = invite_skin[playerid];


		return 1;
	}
	else
	{
		if(buying_clothes[playerid])
			return KickPlayerDelayed(playerid);


		if(!IsPlayerInWorkdayFaction(playerid))
			return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


		if(on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, "Для начала завершите рабочий день");


		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");


		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerInterior(playerid, 15);
			SetPlayerPosAC(playerid, 217.6159, -100.2821, 1005.2578);
			SetPlayerFacingAngle(playerid, 89.6608);
			SetPlayerCameraPos(playerid, 212.8830, -100.2558, 1005.2578);
			SetPlayerCameraLookAt(playerid, 217.6159, -100.2821, 1005.2578);
		}
		else
		{
			SetPlayerInterior(playerid, 5);
			SetPlayerPosAC(playerid, 222.3489, -8.5845, 1002.2109);
			SetPlayerFacingAngle(playerid, 266.7302);
			SetPlayerCameraPos(playerid, 222.3489 + 3, -8.5845, 1002.2109);
			SetPlayerCameraLookAt(playerid, 222.3489, -8.5845, 1002.2109);
		}


		ShowMenuForPlayer(buy_clothes_menu, playerid);
		TogglePlayerControllable(playerid, false);


		shop_skin_index[playerid] = 0;

		new skin = 2 + random(100);

		SetPlayerVirtualWorld(playerid, skin);


		buying_clothes[playerid] = true;


		return 1;
	}
}


DialogCreate:FinishPurchaseA(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FinishPurchaseA,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:FinishPurchaseA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return ShowMenuForPlayer(car_shop_menu, playerid);


	Iter_Remove(RacePlayer, playerid);

	new vehicle_id = GetPlayerVehicleID(playerid);

	RemoveVehicle(vehicle_id);
	SetPlayerPosAC(playerid, 561.7575, -1287.4320, 17.2482);
	SetPlayerFacingAngle(playerid, 13.2154);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid, 0);
	HideMenuForPlayer(car_shop_menu, playerid);


	return 1;
}


DialogCreate:FinishPurchaseB(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FinishPurchaseB,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:FinishPurchaseB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return ShowMenuForPlayer(car_shop_menu, playerid);


	new vehicle_id = GetPlayerVehicleID(playerid);

	RemoveVehicle(vehicle_id);
	SetPlayerPosAC(playerid, -1955.2683, 296.5081, 35.4688);
	SetPlayerFacingAngle(playerid, 103.0512);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid, 0);
	HideMenuForPlayer(car_shop_menu, playerid);


	return 1;
}


DialogCreate:FinishPurchaseC(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FinishPurchaseC,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:FinishPurchaseC(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return ShowMenuForPlayer(car_shop_menu, playerid);


	new vehicle_id = GetPlayerVehicleID(playerid);

	RemoveVehicle(vehicle_id);
	SetPlayerPosAC(playerid, -1641.4141, 1203.1854, 7.2452);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid, 0);
	HideMenuForPlayer(car_shop_menu, playerid);


	return 1;
}



CMD:buyodezhda(playerid, const params[])
{
	if(buying_clothes[playerid])
		return KickPlayerDelayed(playerid);


	if(player_info[playerid][pd_faction] != F_NONE)
		return 1;


	if(player_info[playerid][pd_level] < 2)
		return SendClientMessage(playerid, CGRADD, "Вам нужен второй уровень");


	SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
	SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
	ShowMenuForPlayer(buy_clothes_menu, playerid);
	SetPlayerActiveSkin(playerid);


	if(GetPlayerInterior(playerid) == 15)
	{
		SetPlayerInterior(playerid, 15);
		SetPlayerPosAC(playerid, 217.6159, -100.2821, 1005.2578);
		SetPlayerFacingAngle(playerid, 89.6608);
		SetPlayerCameraPos(playerid, 212.8830, -100.2558, 1005.2578);
		SetPlayerCameraLookAt(playerid, 217.6159, -100.2821, 1005.2578);
	}
	else
	{
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 222.3489, -8.5845, 1002.2109);
		SetPlayerFacingAngle(playerid, 266.7302);
		SetPlayerCameraPos(playerid, 222.3489 + 3, -8.5845, 1002.2109);
		SetPlayerCameraLookAt(playerid, 222.3489, -8.5845, 1002.2109);
	}


	TogglePlayerControllable(playerid, false);


	shop_skin_index[playerid] = 0;

	new skin = 2 + random(100);

	SetPlayerVirtualWorld(playerid, skin);


	buying_clothes[playerid] = true;


	return 1;
}
