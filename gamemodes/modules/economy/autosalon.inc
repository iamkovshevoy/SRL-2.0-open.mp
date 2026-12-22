/*
	SRL - economy/autosalon
	Автосалоны
*/
#if defined _srl_economy_autosalon_included
	#endinput
#endif
#define _srl_economy_autosalon_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_CarShopPickup[0])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] != true) return SendClientMessage(playerid,CGRADD,"У вас нет водительских прав");
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
		if(g_RawMaterials[0] < 1000) return SendClientMessage(playerid,CGRADD,"Извините, в автосалоне нет машин");
		if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] != 462) return Dialog_Show(playerid, Dialog:BuyVehicleA);
		g_PlayerWorlds[playerid][0] = 1+random(50);
		new shopVehicle[MAX_PLAYERS];
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		UnlockCar(shopVehicle[playerid]);
		shopVehicle[playerid] = AddStaticVehicle(400,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		UnlockCar(shopVehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(shopVehicle[playerid],g_PlayerWorlds[playerid][0]);
		SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][0]);
		GameTextForPlayer(playerid, "~b~Name: ~w~LANDSTALKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		HideSpeedometer(playerid);
		return true;
	}
	else if(pickupid == g_CarShopPickup[1])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] != true) return SendClientMessage(playerid,CGRADD,"У вас нет водительских прав");
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid,CGRADD, MSG_NO_HOUSE);
		if(g_RawMaterials[0] < 1000) return SendClientMessage(playerid,CGRADD,"Извините, в автосалоне нет машин");
		if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] != 462) return Dialog_Show(playerid, Dialog:BuyVehicleB);
		g_PlayerWorlds[playerid][1] = 1+random(50);
		new shopVehicle[MAX_PLAYERS];
		shopVehicle[playerid] = AddStaticVehicle(419,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		UnlockCar(shopVehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
		SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][1]);
		GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		HideSpeedometer(playerid);
		return true;
	}
	else if(pickupid == g_CarShopPickup[2])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] != true) return SendClientMessage(playerid,CGRADD,"У вас нет водительских прав");
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid,CGRADD, MSG_NO_HOUSE);
		if(g_RawMaterials[0] < 1000) return SendClientMessage(playerid,CGRADD,"Извините, в автосалоне нет машин");
		if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] != 462) return Dialog_Show(playerid, Dialog:BuyVehicleC);
		g_PlayerWorlds[playerid][2] = 1+random(50);
		new shopVehicle[MAX_PLAYERS];
		shopVehicle[playerid] = AddStaticVehicle(402,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		UnlockCar(shopVehicle[playerid]);
		PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
		SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][2]);
		GameTextForPlayer(playerid, "~b~Name: ~w~bUFFALO~n~~g~COST:~w~ $4800000", 10000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		HideSpeedometer(playerid);
		return true;
	}
	else if(pickupid == g_DrivingSchoolPickup[3])//автошкола вход1
	{
		SetPlayerInterior(playerid,3);
		SetPlayerVirtualWorld(playerid, 1);
		SetPlayerPosAC(playerid,-2029.9407,-105.9314,1035.1719);
		SetPlayerFacingAngle(playerid, 183.1738);
		return true;
	}
	else if(pickupid == g_DrivingSchoolPickup[0])//чёрный вход
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerVirtualWorld(playerid, 1);
		SetPlayerPosAC(playerid,-2029.7194,-118.0359,1035.1719);
		SetPlayerFacingAngle(playerid, 359.7984);
	}
	else if(pickupid == g_DrivingSchoolPickup[1])//чёрный вход
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,-2029.9843,-123.2148,35.2010);
		SetPlayerFacingAngle(playerid,178.4111);
		return true;
	}
	else if(pickupid == g_DrivingSchoolPickup[2])//автошкола выход1
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,-2026.9436,-99.6266,35.1641);
		SetPlayerFacingAngle(playerid, 355.8038);
	}
	return 1;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	if(menu == g_CarShopMenu)
	{
		switch(row)
		{
			case 1: { ShowMenuForPlayer(g_CarShopMenu,playerid); callcmd::nextcar(playerid, ""); }
			case 2:
				{
					g_SelectedVehicleColors[playerid][0] +=1;
					ChangeVehicleColours(GetPlayerVehicleID(playerid), 	g_SelectedVehicleColors[playerid][0], g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13]);
					g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13] = 	g_SelectedVehicleColors[playerid][0];
					ShowMenuForPlayer(g_CarShopMenu,playerid);
				}
			case 3:
				{
					g_SelectedVehicleColors[playerid][1] +=1;
					ChangeVehicleColours(GetPlayerVehicleID(playerid), g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14], 	g_SelectedVehicleColors[playerid][1]);
					g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14] = 	g_SelectedVehicleColors[playerid][1];
					ShowMenuForPlayer(g_CarShopMenu,playerid);
				}
			case 4:
				{
					if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
					{
						if(GetPlayerVirtualWorld(playerid) == 0)
						{
							return true;
						}
						if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][0]) return  Dialog_Show(playerid, Dialog:BuyVehicleD);//салон 1
						if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][1]) return  Dialog_Show(playerid, Dialog:BuyVehicleE);//салон 2
						if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][2]) return  Dialog_Show(playerid, Dialog:BuyVehicleF);//салон 3
					}
				}
			case 5:
				{
					if(IsPlayerInRangeOfPoint(playerid,10,-1655.9785,1209.4010,20.9879))
					{
						if(GetPlayerVirtualWorld(playerid) != 0)
						{
							if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][0]) return     Dialog_Show(playerid, Dialog:FinishPurchaseA);//Автосалон 1
							if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][1]) return     Dialog_Show(playerid, Dialog:FinishPurchaseB);//Автосалон 2
							if(GetPlayerVirtualWorld(playerid) == g_PlayerWorlds[playerid][2]) return     Dialog_Show(playerid, Dialog:FinishPurchaseC);//Автосалон 3
						}
					}
				}
		}
		return true;
	}
	return 1;
}

DialogCreate:BuyVehicleA(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleA, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	g_PlayerWorlds[playerid][0] = 0;
	g_PlayerWorlds[playerid][1] = 0;
	g_PlayerWorlds[playerid][2] = 0;
	g_PlayerWorlds[playerid][0] = 1+random(123);
	new shopVehicle[MAX_PLAYERS];
	shopVehicle[playerid] = AddStaticVehicle(400,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
	g_VehicleFuel[shopVehicle[playerid]] = 100;
	g_IsVehicleLocked[shopVehicle[playerid]] = false;
	PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
	TogglePlayerControllable(playerid, false);
	SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
	SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
	SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
	SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][0]);
	GameTextForPlayer(playerid, "~b~Name: ~w~LANDSTALKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);
	ShowMenuForPlayer(g_CarShopMenu,playerid);
	HideSpeedometer(playerid);
	return true;
}

DialogCreate:BuyVehicleB(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleB, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	{/*» «*/
		if(!response) return true;
		g_PlayerWorlds[playerid][0] = 0;
		g_PlayerWorlds[playerid][1] = 0;
		g_PlayerWorlds[playerid][2] = 0;
		g_PlayerWorlds[playerid][1] = 1+random(123);
		new shopVehicle[MAX_PLAYERS];
		shopVehicle[playerid] = AddStaticVehicle(419,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
		g_VehicleFuel[shopVehicle[playerid]] = 100;
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
		SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][1]);
		GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		HideSpeedometer(playerid);
		return true;
	}
}

DialogCreate:BuyVehicleC(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleC, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы действительно хотите купить новый транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	g_PlayerWorlds[playerid][0] = 0;
	g_PlayerWorlds[playerid][1] = 0;
	g_PlayerWorlds[playerid][2] = 0;
	g_PlayerWorlds[playerid][2] = 1+random(123);
	new shopVehicle[MAX_PLAYERS];
	shopVehicle[playerid] = AddStaticVehicle(541,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
	g_VehicleFuel[shopVehicle[playerid]] = 100;
	g_IsVehicleLocked[shopVehicle[playerid]] = false;
	PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
	TogglePlayerControllable(playerid, false);
	SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
	SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
	SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
	SetPlayerVirtualWorld(playerid,g_PlayerWorlds[playerid][2]);
	GameTextForPlayer(playerid, "~b~Name: ~w~BULLET~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);
	ShowMenuForPlayer(g_CarShopMenu,playerid);
	HideSpeedometer(playerid);
	return true;
}

DialogCreate:BuyVehicleD(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleD, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleD(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		new vehicleId = GetPlayerVehicleID(playerid);
		new carModel = GetVehicleModel(vehicleId);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		switch(carModel)
		{
			case 400:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 130000) return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-130000);
				}
			case 404:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 320000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-320000);

				}
			case 436:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-100000);
				}
			case 439:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 150000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-150000);

				}
			case 458:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 120000) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-120000);
				}
			case 466:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-100000);
				}
			case 475:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 190000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-190000);
				}
			case 478:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-100000);
				}
			case 479:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 110000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-110000);
				}
			case 492:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 140000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-140000);
				}
			case 516:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 140000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-140000);
				}
			case 517:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 150000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-150000);
				}
			case 518:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 170000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-170000);
				}
			case 526:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 110000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-110000);
				}
			case 527:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-100000);
				}
			case 542:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 120000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-120000);
				}
			case 543:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-100000);
				}
			case 546:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 140000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-140000);
				}
			case 547:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 110000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-110000);
				}
			case 549:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 120000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-120000);
				}
			case 567:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 200000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					GivePlayerMoneyAC(playerid,-200000);
				}
			default: { SendClientMessage(playerid,CGRADD,"Ошибка!"); return true; }
		}
		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid,0xFF8040AA,"Поздравляем! Вы приобрели новый вид транспорта");
		g_TeleportGraceTime[playerid] = 7;
		g_PlayerInfo[playerid][E_PLAYER_CAR][0] = carModel;
		g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 100;
		RemoveVehicle(vehicleId);
		SetPlayerPosAC(playerid,561.7575,-1287.4320,17.2482);
		SetPlayerFacingAngle(playerid, 13.2154);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		ResetPlayerCarTuning(playerid);
		ResetPlayerCarDamage(playerid);
		if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR] != NO_CAR) g_VehicleFuel[g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]] = 100;
		g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = 100;
		if(g_RawMaterials[0] >=1000) { g_RawMaterials[0] -=1000; }
		HideMenuForPlayer(g_CarShopMenu, playerid);
	}
	else return ShowMenuForPlayer(g_CarShopMenu,playerid);
	return 1;
}

DialogCreate:BuyVehicleE(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleE, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleE(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		new vehicleId = GetPlayerVehicleID(playerid);
		new carModel = GetVehicleModel(vehicleId);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		switch(carModel)
		{
			case 419:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 800000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=800000;
				}
			case 421:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 830000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=830000;
				}
			case 445:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 810000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=810000;
				}
			case 489:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 880000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=880000;
				}
			case 491:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 800000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=800000;
				}
			case 533:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 920000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=920000;
				}
			case 534:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 760000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=760000;
				}
			case 554:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 840000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=840000;
				}
			case 555:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 940000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=940000;
				}
			case 561:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 910000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=910000;
				}
			case 579:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 940000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=940000;
				}
			case 580:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1000000;
				}
			case 589:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 770000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=770000;
				}
			case 603:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 750000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=750000;
				}
			case 418:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 700000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=700000;
				}
			case 461:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1000000;
				}
			case 581:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1000000;
				}
			case 586:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 800000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=800000;
				}
			case 401:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 340000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=340000;
				}
			case 405:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 400000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=400000;
				}
			case 412:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 390000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=390000;
				}
			case 422:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 310000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=310000;
				}
			case 426:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 420000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=420000;
				}
			case 467:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 390000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=390000;
				}
			case 474:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 370000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=370000;
				}
			case 496:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 480000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=480000;
				}
			case 507:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 450000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=450000;
				}
			case 529:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 440000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=440000;
				}
			case 536:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 400000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=400000;
				}
			case 540:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 330000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=330000;
				}
			case 550:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 480000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=480000;
				}
			case 551:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 480000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=480000;
				}
			case 566:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 340000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=340000;
				}
			case 575:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 460000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=460000;
				}
			case 576:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 350000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=350000;
				}
			case 585:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 360000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=360000;
				}
			case 600:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 420000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=420000;
				}
			default: { SendClientMessage(playerid,CGRADD,"Ошибка!"); return true; }
		}
		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid,0xFF8040AA,"Поздравляем! Вы приобрели новый вид транспорта");
		g_TeleportGraceTime[playerid] = 7;
		g_PlayerInfo[playerid][E_PLAYER_CAR][0] = carModel;
		ResetPlayerCarDamage(playerid);
		g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 100;
		RemoveVehicle(vehicleId);
		SetPlayerPosAC(playerid,-1955.2683,296.5081,35.4688);
		SetPlayerFacingAngle(playerid, 103.0512);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		ResetPlayerCarTuning(playerid);
		if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR] != NO_CAR) g_VehicleFuel[g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]] = 100;
		g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = 100;
		if(g_RawMaterials[0] >=1000)  { g_RawMaterials[0] -=1000; }
		HideMenuForPlayer(g_CarShopMenu, playerid);
	}
	else return ShowMenuForPlayer(g_CarShopMenu,playerid);
	return 1;
}

DialogCreate:BuyVehicleF(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyVehicleF, DIALOG_STYLE_MSGBOX, "{30C3F0}Покупка транспорта:",
		"{FFFFFF}Вы уверены, что хотите купить этот транспорт?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:BuyVehicleF(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		new vehicleId = GetPlayerVehicleID(playerid);
		new carModel = GetVehicleModel(vehicleId);
		ShowMenuForPlayer(g_CarShopMenu,playerid);
		switch(carModel)
		{
			case 402:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 4800000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=4800000;
				}
			case 411:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 6000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=6000000;
				}
			case 415:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 5600000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=5600000;
				}
			case 429:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 3600000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=3600000;
				}
			case 451:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 6000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=6000000;
				}
			case 506:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 5100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=5100000;
				}
			case 541:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 6000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=6000000;
				}
			case 522:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 4600000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=4600000;
				}
			case 434:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 4800000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=4800000;
				}
			case 477:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1900000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1900000;
				}
			case 480:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2400000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2400000;
				}
			case 535:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2000000) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2000000;
				}
			case 545:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1900000) return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1900000;
				}
			case 558:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2100000) return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2100000;
				}
			case 559:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2200000) return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2200000;
				}
			case 560:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2250000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2250000;
				}
			case 562:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2200000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2200000;
				}
			case 565:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2100000;
				}
			case 587:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2100000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2100000;
				}
			case 602:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2000000;
				}
			case 521:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1900000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1900000;
				}
			case 463:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 2000000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=2000000;
				}
			case 468:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH]< 1900000)return 	SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
					g_PlayerInfo[playerid][E_PLAYER_CASH]-=1900000;
				}
			default: { SendClientMessage(playerid,CGRADD,"Ошибка!"); return true; }
		}
		PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
		SendClientMessage(playerid,0xFF8040AA,"Поздравляем! Вы приобрели новый вид транспорта");
		g_TeleportGraceTime[playerid] = 7;
		g_PlayerInfo[playerid][E_PLAYER_CAR][0] = carModel;
		g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 100;
		RemoveVehicle(vehicleId);
		SetPlayerPosAC(playerid,-1641.4141,1203.1854,7.2452);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		ResetPlayerCarTuning(playerid);
		if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR] != NO_CAR) g_VehicleFuel[g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]] = 100;
		ResetPlayerCarDamage(playerid);
		g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = 100;
		if(g_RawMaterials[0] >=1000)  { g_RawMaterials[0] -=1000; }
		HideMenuForPlayer(g_CarShopMenu, playerid);
	}
	else return ShowMenuForPlayer(g_CarShopMenu,playerid);
	return 1;
}

CMD:nextcar(playerid, const params[]) // audit pawn.cmd
{
	if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
	{
		new shopVehicle[MAX_PLAYERS];
		new vehicleId = GetPlayerVehicleID(playerid);
		new vehicleModel = GetVehicleModel(vehicleId);
		g_VehicleFuel[vehicleId] = 100;
		HideSpeedometer(playerid);
		g_IsVehicleLocked[shopVehicle[playerid]] = false;
		UnlockCar(shopVehicle[playerid]);
		if(vehicleModel == 400)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(404,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PERRENIEL~n~~g~COST:~w~ $320000", 10000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 404)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(436,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PREVION~n~~g~COST:~w~ $100000", 10000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 436)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(439,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STALLION~n~~g~COST:~w~ $150000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 439)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(458,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SOLAIR~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 458)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(466,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~GLENDALE~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 466)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(475,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SABRE~n~~g~COST:~w~ $190000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 475)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(478,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WALTON~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 478)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(479,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~REGINA~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 479)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(492,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~GREENWOOD~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 492)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(516,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~NEBULA~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 516)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(517,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MAJESTIC~n~~g~COST:~w~ $150000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 517)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(518,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BUCCANEER~n~~g~COST:~w~ $170000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 518)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(526,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FORTUNE~n~~g~COST:~w~ $110000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 526)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(527,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CARDONA~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 527)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(542,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CLOVER~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 542)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(543,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SADLER~n~~g~COST:~w~ $100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 543)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(546,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~Intruder~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 546)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(547,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~Primo~n~~g~COST:~w~ $140000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 547)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(549,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TAMPA~n~~g~COST:~w~ $120000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 549)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(567,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SAVANNA~n~~g~COST:~w~ $200000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 567)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(400,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][0]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~LANDSLAKER~n~~g~COST:~w~ $130000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 419)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(421,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WASHINGTON~n~~g~COST:~w~ $830000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 421)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(445,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ADMIRAL~n~~g~COST:~w~ $810000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 445)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(489,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~RANCHER~n~~g~COST:~w~ $880000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 489)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(491,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VIRGO~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 491)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(533,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FELTZER~n~~g~COST:~w~ $920000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 533)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(534,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~REMINGTON~n~~g~COST:~w~ $760000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 534)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(554,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~YOSEMITE~n~~g~COST:~w~ $840000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 554)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(555,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WINDSOR~n~~g~COST:~w~ $940000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 555)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(561,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STRATUM~n~~g~COST:~w~ $910000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 561)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(579,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HUNTLEY~n~~g~COST:~w~ $940000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 579)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(580,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~STAFFORD~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 580)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(589,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CLUB~n~~g~COST:~w~ $770000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 589)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(603,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PHOENIX~n~~g~COST:~w~ $750000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 603)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(418,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MOONBEAN~n~~g~COST:~w~ $700000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 418)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(461,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PCJ-600~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 461)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(581,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BF-400~n~~g~COST:~w~ $1000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 581)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(586,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WAYFARER~n~~g~COST:~w~ $800000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 586)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(401,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BRAVURA~n~~g~COST:~w~ $340000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 401)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(405,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SENTINEL~n~~g~COST:~w~ $400000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 405)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(412,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VOODOO~n~~g~COST:~w~ $390000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 412)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(422,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BOBCAT~n~~g~COST:~w~ $310000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 422)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(426,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PREMIER~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 426)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(467,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~OCEANIC~n~~g~COST:~w~ $390000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 467)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(474,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HERMES~n~~g~COST:~w~ $370000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 474)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(496,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BLISTA COMPACT~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 496)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(507,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ELEGANT~n~~g~COST:~w~ $450000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 507)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(529,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~WILLARD~n~~g~COST:~w~ $440000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 529)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(536,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BLADE~n~~g~COST:~w~ $400000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 536)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(540,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~VINCENT~n~~g~COST:~w~ $330000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 540)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(550,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SUNRISE~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 550)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(551,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~MERIT~n~~g~COST:~w~ $480000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 551)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(566,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TAHOMA~n~~g~COST:~w~ $340000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 566)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(575,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BROADWAY~n~~g~COST:~w~ $460000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 575)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(576,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TORNADO~n~~g~COST:~w~ $350000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 576)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(585,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~EMPEROR~n~~g~COST:~w~ $360000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 585)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(600,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~PICADOR~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 600)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(419,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][1]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ESPERANTO~n~~g~COST:~w~ $420000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 402)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(411,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~INFERNUS~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 411)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(415,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~CHEETAH~n~~g~COST:~w~ $5600000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 415)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(429,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BANSHEE~n~~g~COST:~w~ $5400000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 429)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(451,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TURISMO~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 451)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(506,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SUPER GT~n~~g~COST:~w~ $5100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 506)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(541,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~BULLET~n~~g~COST:~w~ $6000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 541)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(522,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~NRG-500~n~~g~COST:~w~ $4600000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}if(vehicleModel == 522)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(434,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HOTKNIFE~n~~g~COST:~w~ $4800000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 434)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(477,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ZR-350~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 477)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(480,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~COMET~n~~g~COST:~w~ $2400000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 480)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(535,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SLAMVAN~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 535)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(545,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~HUSTLER~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 545)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(558,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~URANUS~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 558)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(559,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~TOYOTA SUPRA~n~~g~COST:~w~ $2200000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 559)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(560,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SULTAN~n~~g~COST:~w~ $2250000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 560)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(562,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ELEGY~n~~g~COST:~w~ $2200000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 562)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(565,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FLASH~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 565)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(587,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~EUROS~n~~g~COST:~w~ $2100000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 587)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(602,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~ALPHA~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 602)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(521,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FCR-900~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 521)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(463,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~FREEWAY~n~~g~COST:~w~ $2000000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 463)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(468,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~SANCHEZ~n~~g~COST:~w~ $1900000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		if(vehicleModel == 468)
		{
			RemoveVehicle(vehicleId);
			shopVehicle[playerid] = AddStaticVehicle(402,-1655.9785,1209.4010,20.9879,227.2012,-1,-1);
			SetVehicleVirtualWorld(shopVehicle[playerid], g_PlayerWorlds[playerid][2]);
			PutPlayerInVehicleAC(playerid, shopVehicle[playerid], 0);
			SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
			SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
			GameTextForPlayer(playerid, "~b~Name: ~w~bUFFALO~n~~g~COST:~w~ $4800000", 5000, GAME_TEXT_SUBTITLE);
			return true;
		}
		return true;
	}
	return 1;
}
