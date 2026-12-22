/*
	SRL - economy/shops
	Магазины, закусочные, оружие
*/
#if defined _srl_economy_shops_included
	#endinput
#endif
#define _srl_economy_shops_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	new hour, minute, second;
	gettime(hour, minute, second);
	if(pickupid == g_ShopPickup[2])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1673.5123,431.4032,7.1797);
		SetPlayerFacingAngle(playerid, 257.8152);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_ShopPickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1931.2080,-1775.9785,13.5469);
		SetPlayerFacingAngle(playerid, 263.9579);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_ShopPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-81.1964,-1168.3134,2.2146);
		SetPlayerFacingAngle(playerid, 58.5935);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_ShopPickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1351.8037,-1756.4531,13.5078);
		SetPlayerFacingAngle(playerid, 356.4463);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[4]) //Аммо ЛВ
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,7);
		SetPlayerPosAC(playerid,313.7110,-140.3784,999.6016);
		SetPlayerFacingAngle(playerid, 334.2157);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[5]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2156.1997,943.3864,10.8203);
		SetPlayerFacingAngle(playerid, 81.7582);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[2]) //Аммо СФ
	{
		if(hour < 8 || hour > 23) return SendClientMessage(playerid, CGRADD,"Магазин закрыт, приходите позже");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,4);
		SetPlayerPosAC(playerid,286.8773,-83.5809,1001.5156);
		SetPlayerFacingAngle(playerid, 334.2157);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[3]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2626.6384,210.3960,4.5971);
		SetPlayerFacingAngle(playerid, 13.1113);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[0]) //Аммо лс
	{
		if(hour < 9 || hour > 23) return SendClientMessage(playerid, CGRADD,"Магазин закрыт, приходите позже");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,1);
		SetPlayerPosAC(playerid,286.9145,-38.6596,1001.5156);
		SetPlayerFacingAngle(playerid, 329.0564);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_AmmunationPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1366.5776,-1279.5397,13.5469);
		SetPlayerFacingAngle(playerid, 89.7301);
		SetPlayerVirtualWorld(playerid,0);
	}
	return 1;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	if(menu == g_ClothesShopMenu[2])
	{
		ShowMenuForPlayer(g_ClothesShopMenu[2],playerid);
		switch(row)
		{
			case 0: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -500); RemovePlayerAttachedObject(playerid,3); SetPlayerAttachedObject(playerid, 3, 18915, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0); EditAttachedObject(playerid, 3); }
			case 1: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -500); RemovePlayerAttachedObject(playerid,3); SetPlayerAttachedObject(playerid, 3, 18916, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0); EditAttachedObject(playerid, 3); }
			case 2: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -500); RemovePlayerAttachedObject(playerid,3); SetPlayerAttachedObject(playerid, 3, 18917, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0); EditAttachedObject(playerid, 3); }
			case 3: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -500); RemovePlayerAttachedObject(playerid,3); SetPlayerAttachedObject(playerid, 3, 18918, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0); EditAttachedObject(playerid, 3); }
			case 4: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -500); RemovePlayerAttachedObject(playerid,3); SetPlayerAttachedObject(playerid, 3, 18912, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0); EditAttachedObject(playerid, 3); }
			case 5:
				{
					CancelEdit(playerid);
					HideMenuForPlayer(g_ClothesShopMenu[1], playerid);
					HideMenuForPlayer(g_ClothesShopMenu[2], playerid);
					ShowMenuForPlayer(g_ClothesShopMenu[0],playerid);
				}
		}
		return true;
	}
	else if(menu == g_ClothesShopMenu[1])
	{
		ShowMenuForPlayer(g_ClothesShopMenu[1],playerid);
		switch(row)
		{
			case 0: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19006,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 1: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19007,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 2: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19008,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 3: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19009,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 4: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19010,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 5: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19011,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 6: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19012,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 7: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19013,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 8: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19014,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 9: { if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY); GivePlayerMoneyAC(playerid, -100); RemovePlayerAttachedObject(playerid,1); SetPlayerAttachedObject(playerid,1,19015,2,0.1,0.04,0.0,60.0,85.0,25.0,1.0,1.0,1.0); EditAttachedObject(playerid, 1); }
			case 10:
				{
					CancelEdit(playerid);
					HideMenuForPlayer(g_ClothesShopMenu[1], playerid);
					ShowMenuForPlayer(g_ClothesShopMenu[0],playerid);
				}
		}
		return true;
	}
	else if(menu == g_ClothesShopMenu[0])
	{
		switch(row)
		{
			case 0:
				{
					RemovePlayerAttachedObject(playerid,1);
					HideMenuForPlayer(g_ClothesShopMenu[0], playerid);
					ShowMenuForPlayer(g_ClothesShopMenu[1],playerid);
					return true;
				}
			case 1:
				{
					ShowMenuForPlayer(g_ClothesShopMenu[0],playerid);
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 100) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerAttachedObject(playerid,2);
					SetPlayerAttachedObject(playerid,2,18639,2, 0.156000,0.000000,0.004000, 178.299987,-172.400070,-172.099975, 1.200000,1.448999,1.169999);
					EditAttachedObject(playerid, 2);
					GivePlayerMoneyAC(playerid, -100);
					return true;
				}
			case 2:
				{
					RemovePlayerAttachedObject(playerid,3);
					HideMenuForPlayer(g_ClothesShopMenu[0], playerid);
					HideMenuForPlayer(g_ClothesShopMenu[1], playerid);
					ShowMenuForPlayer(g_ClothesShopMenu[2], playerid);
					return true;
				}
			case 3:
				{
					ShowMenuForPlayer(g_ClothesShopMenu[0],playerid);
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 200) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerAttachedObject(playerid,2);
					SetPlayerAttachedObject(playerid,2,19520,2, 0.156000,0.000000,0.004000, 178.299987,-172.400070,-172.099975, 1.200000,1.448999,1.169999);
					EditAttachedObject(playerid, 2);
					GivePlayerMoneyAC(playerid, -200);
				}
			case 4:
				{
					CancelEdit(playerid);
					SetPlayerVirtualWorld(playerid,0);
					SetPlayerPosAC(playerid,419.0425,-82.2377,1001.8047);
					SetPlayerFacingAngle(playerid,168.1091);
					HideMenuForPlayer(g_ClothesShopMenu[0], playerid);
					HideMenuForPlayer(g_ClothesShopMenu[1], playerid);
					TogglePlayerControllable(playerid, true);
					g_ClothesMenuOpen[playerid] = false;
					return true;
				}
		}
		return true;
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 16)
	{
		if(GetPlayerVehicleID(playerid) == g_RcVehicle[playerid])
		{
			new Float:vehicleX, Float:vehicleY, Float:vehicleZ;
			GetVehiclePos(GetPlayerVehicleID(playerid), vehicleX, vehicleY, vehicleZ);
			SetPlayerPosAC(playerid,vehicleX,vehicleY,vehicleZ+5);
			RemoveVehicle(GetPlayerVehicleID(playerid)); g_RcVehicle[playerid] = INVALID_VEHICLE_ID;
		}
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(GetPlayerVehicleID(playerid) == g_RcVehicle[playerid]){ RemoveVehicle(GetPlayerVehicleID(playerid)); g_RcVehicle[playerid] = INVALID_VEHICLE_ID;}
	return 1;
}

hook OnSpawnReset(playerid)
{
	if(g_ClothesMenuOpen[playerid])
	{
		g_ClothesMenuOpen[playerid] = false;
		CancelEdit(playerid);
		for(new i = 0; i < 3; i++) { HideMenuForPlayer(g_ClothesShopMenu[i], playerid); }
	}
	return 1;
}

DialogCreate:ToyShop(playerid)
{
	return Dialog_Open(playerid, Dialog:ToyShop, DIALOG_STYLE_LIST, "{30C3F0}Магазин игрушек:",
		"- RC Bandit\t{4FFC15}2800${FFFFFF}\n- RC Raider\t{4FFC15}2500${FFFFFF}\n- RC Goblin\t{4FFC15}2600${FFFFFF}\n- RC Tiger\t{4FFC15}6200${FFFFFF}\n- RC Cam\t{4FFC15}800${FFFFFF}",
		"Купить", BUTTON_CANCEL);
}

DialogResponse:ToyShop(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 2800) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SetPlayerPosAC(playerid,1094.8605,-1274.5646,13.5469);
				SetPlayerFacingAngle(playerid,180);
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid, 0);
				g_RcVehicle[playerid] = CreateVehicle(441, 1094.8605,-1274.5646,13.5469, 0.0, 0, 0, 12000);
				PutPlayerInVehicle(playerid, g_RcVehicle[playerid], 0);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -= 2800;
				GameTextForPlayer(playerid, "~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport", 3000, GAME_TEXT_SUBTITLE);
				g_IsVehicleLocked[g_RcVehicle[playerid]]  = false;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 2500) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SetPlayerPosAC(playerid,1094.8605,-1274.5646,13.5469);
				SetPlayerFacingAngle(playerid,180);
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid, 0);
				g_RcVehicle[playerid] = CreateVehicle(465, 1094.8605,-1274.5646,13.5469, 0.0, 0, 0, 12000);
				PutPlayerInVehicle(playerid, g_RcVehicle[playerid], 0);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -= 2500;
				GameTextForPlayer(playerid, "~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport", 3000, GAME_TEXT_SUBTITLE);
				g_IsVehicleLocked[g_RcVehicle[playerid]]  = false;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 2600) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SetPlayerPosAC(playerid,1094.8605,-1274.5646,13.5469);
				SetPlayerFacingAngle(playerid,180);
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid, 0);
				g_RcVehicle[playerid] = CreateVehicle(501, 1094.8605,-1274.5646,13.5469, 0.0, 0, 0, 12000);
				PutPlayerInVehicle(playerid, g_RcVehicle[playerid], 0);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -= 2600;
				GameTextForPlayer(playerid, "~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport", 3000, GAME_TEXT_SUBTITLE);
				g_IsVehicleLocked[g_RcVehicle[playerid]]  = false;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 6200) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SetPlayerPosAC(playerid,1094.8605,-1274.5646,13.5469);
				SetPlayerFacingAngle(playerid,180);
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid, 0);
				g_RcVehicle[playerid] = CreateVehicle(564, 1094.8605,-1274.5646,13.5469, 0.0, 0, 0, 12000);
				PutPlayerInVehicle(playerid, g_RcVehicle[playerid], 0);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -= 6200;
				GameTextForPlayer(playerid, "~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport", 3000, GAME_TEXT_SUBTITLE);
				g_IsVehicleLocked[g_RcVehicle[playerid]]  = false;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 800) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				SetPlayerPosAC(playerid,1094.8605,-1274.5646,13.5469);
				SetPlayerFacingAngle(playerid,180);
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid, 0);
				g_RcVehicle[playerid] = CreateVehicle(594, 1094.8605,-1274.5646,13.5469, 0.0, 0, 0, 12000);
				PutPlayerInVehicle(playerid, g_RcVehicle[playerid], 0);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -= 800;
				GameTextForPlayer(playerid, "~g~Press ~w~~k~~VEHICLE_ENTER_EXIT~~n~~g~to leave the transport", 3000, GAME_TEXT_SUBTITLE);
				g_IsVehicleLocked[g_RcVehicle[playerid]]  = false;
			}
	}
	return true;
}

DialogResponse:BarMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new Float:health;
	GetPlayerHealth(playerid,health);
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[h][E_BUSINESS_BAR_X], g_BusinessInfo[h][E_BUSINESS_BAR_Y], g_BusinessInfo[h][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[h][E_BUSINESS_WORLD])
		{
			new goodsPrice[12];
			goodsPrice[0] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE];
			goodsPrice[1] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 2;
			goodsPrice[2] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 3;
			goodsPrice[3] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 4;
			goodsPrice[4] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 5;
			goodsPrice[5] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 6;
			goodsPrice[6] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 7;
			goodsPrice[7] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 8;
			goodsPrice[8] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 9;
			goodsPrice[9] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 10;
			goodsPrice[10] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 11;
			goodsPrice[11] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 12;
			switch(listitem)
			{
				case 0:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 5)return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[0]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						GivePlayerSatiety(playerid, 5);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[0];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=5;
						SendClientMessage(playerid, CBLUEE, "Вы выпили капучино");
						GivePlayerMoneyAC(playerid,-goodsPrice[0]);
						SetPlayerChatBubble(playerid,"выпил(а) капучино",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 1:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 10) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[1]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 5);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[1];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=10;
						GivePlayerMoneyAC(playerid,-goodsPrice[1]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили джин");
						SetPlayerChatBubble(playerid, "выпил(а) джин",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 2:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[2]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 10)return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[2];
						GivePlayerSatiety(playerid, 5);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=10;
						GivePlayerMoneyAC(playerid,-goodsPrice[2]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили пиво");
						SetPlayerChatBubble(playerid,"выпил(а) пиво",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 3:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 10) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[3]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+2000);
						GivePlayerSatiety(playerid, 10);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[3];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=10;
						GivePlayerMoneyAC(playerid,-goodsPrice[3]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили саке");
						SetPlayerChatBubble(playerid,"выпил(а) саке",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 4:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 15) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[4]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+2000);
						GivePlayerSatiety(playerid, 10);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[4];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=15;
						GivePlayerMoneyAC(playerid,-goodsPrice[4]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили стакан водки");
						SetPlayerChatBubble(playerid,"выпил(а) водку",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 5:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 30) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[5]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[5];
						GivePlayerSatiety(playerid, 10);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=30;
						GivePlayerMoneyAC(playerid,-goodsPrice[5]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили бокал шампанского");
						SetPlayerChatBubble(playerid,"выпил(а) шампанское",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+2000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 6:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 20) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[6]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 20);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[6];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=20;
						GivePlayerMoneyAC(playerid,-goodsPrice[6]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили текилу");
						SetPlayerChatBubble(playerid,"выпил(а) текилу",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+2000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 7:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 20) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[7]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 20);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[7];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=20;
						GivePlayerMoneyAC(playerid,-goodsPrice[7]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили виски");
						SetPlayerChatBubble(playerid,"выпил(а) виски",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+2000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 8:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 20) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[8]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 20);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[8];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=20;
						GivePlayerMoneyAC(playerid,-goodsPrice[8]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили коньяк");
						SetPlayerChatBubble(playerid,"выпил(а) коньяк",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+5000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 9:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 30) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[9]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 30);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[9];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=30;
						GivePlayerMoneyAC(playerid,-goodsPrice[9]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили ликер");
						SetPlayerChatBubble(playerid,"выпил(а) ликёр",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+5000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 10:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 30) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[10]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 30);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[10];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=30;
						GivePlayerMoneyAC(playerid,-goodsPrice[10]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили ром");
						SetPlayerChatBubble(playerid,"выпил(а) ром",CPURPLE,20.0,10000);
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+5000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
				case 11:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 30) return SendClientMessage(playerid, CGRADD, MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[11]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 30);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[11];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=30;
						GivePlayerMoneyAC(playerid,-goodsPrice[11]);
						SendClientMessage(playerid, CBLUEE, "Вы выпили абсент");
						if(GetPlayerDrunkLevel(playerid) < 20000) SetPlayerDrunkLevel(playerid,GetPlayerDrunkLevel(playerid)+5000);
						SetPlayerChatBubble(playerid,"выпил(а) абсент",CPURPLE,20.0,10000);
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1) { ApplyAnimation(playerid,"VENDING","VEND_Drink_P",4.1,false,false,false,false,0,SYNC_ALL); }
						else { ApplyAnimation(playerid,"BAR","dnk_stndF_loop",4.1,false,false,false,false,0,SYNC_ALL); }
						return true;
					}
			}
		}
	}
	return 1;
}

DialogResponse:DinerMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] >=100)
	{
		ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0,SYNC_ALL);
		SetPlayerChatBubble(playerid,"блюёт",CPURPLE,20.0,10000);
		return true;
	}
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid,3.0,g_BusinessInfo[h][E_BUSINESS_BAR_X],g_BusinessInfo[h][E_BUSINESS_BAR_Y],g_BusinessInfo[h][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[h][E_BUSINESS_WORLD])
		{
			new goodsPrice[6];
			goodsPrice[0] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE];
			goodsPrice[1] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 2;
			goodsPrice[2] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 3;
			goodsPrice[3] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 4;
			goodsPrice[4] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 5;
			goodsPrice[5] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 6;
			switch(listitem)
			{
				case 0:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 5) return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[0]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 5);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] +=goodsPrice[0];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=5;
						GivePlayerMoneyAC(playerid,-goodsPrice[0]);
						SetPlayerChatBubble(playerid,"съел(а) бургер",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
				case 1:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50) return	SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[1]) return     SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 10);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[1];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
						GivePlayerMoneyAC(playerid,-goodsPrice[1]);
						SetPlayerChatBubble(playerid,"съел(а) рыбный суп",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0,SYNC_ALL);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
				case 2:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50) return	SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[2]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[2];
						GivePlayerSatiety(playerid, 15);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
						SetPlayerChatBubble(playerid,"съел(а) большой бургер",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0,SYNC_ALL);
						GivePlayerMoneyAC(playerid,-goodsPrice[2]);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
				case 3:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 100) return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[3]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 20);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[3];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=100;
						SetPlayerChatBubble(playerid,"съела(а) котлеты",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,SYNC_ALL);
						GivePlayerMoneyAC(playerid,-goodsPrice[3]);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
				case 4:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 100)return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[4]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						GivePlayerSatiety(playerid, 25);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[4];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=100;
						SetPlayerChatBubble(playerid,"съела(а) пельмени",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,SYNC_ALL);
						GivePlayerMoneyAC(playerid,-goodsPrice[4]);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
				case 5:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 150)return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[5]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[5];
						GivePlayerSatiety(playerid, 30);
						g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=150;
						SetPlayerChatBubble(playerid, "съела(а) гамбургер",CPURPLE,20.0,10000);
						ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,SYNC_ALL);
						GivePlayerMoneyAC(playerid,-goodsPrice[5]);
						PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
					}
			}
		}
	}
	return true;
}

DialogResponse:PizzeriaMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new Float:health;
	GetPlayerHealth(playerid,health);
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] >=100)
	{
		ApplyAnimation(playerid, "FOOD", "EAT_Vomit_P", 4.1, false, false, false, false, 0,SYNC_ALL);
		SendClientMessage(playerid, CREDD, "Вас тошнит, хватит есть!");
		SetPlayerChatBubble(playerid,"блюёт",CPURPLE,20.0,10000);
		return true;
	}
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[h][E_BUSINESS_BAR_X], g_BusinessInfo[h][E_BUSINESS_BAR_Y], g_BusinessInfo[h][E_BUSINESS_BAR_Z]))
		{
			if(GetPlayerVirtualWorld(playerid) == g_BusinessInfo[h][E_BUSINESS_WORLD])
			{
				new goodsPrice[6];
				goodsPrice[0] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE];
				goodsPrice[1] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 2;
				goodsPrice[2] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 3;
				goodsPrice[3] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 4;
				goodsPrice[4] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 5;
				goodsPrice[5] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 6;
				switch(listitem)
				{
					case 0:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50) return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[0]) return     SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							GivePlayerSatiety(playerid, 5);
							g_BusinessInfo[h][E_BUSINESS_INCOME] +=goodsPrice[0];
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
							GivePlayerMoneyAC(playerid,-goodsPrice[0]);
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							SetPlayerChatBubble(playerid,"съела(а) маленькую пиццу",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
					case 1:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50) return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[1]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							GivePlayerSatiety(playerid, 10);
							g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[1];
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
							GivePlayerMoneyAC(playerid,-goodsPrice[1]);
							SetPlayerChatBubble(playerid,"съела(а) пиццу с грибами",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
					case 2:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50) return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[2]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[2];
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							GivePlayerSatiety(playerid, 15);
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
							GivePlayerMoneyAC(playerid,-goodsPrice[2]);
							SetPlayerChatBubble(playerid,"съела(а) пиццу с сыром",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
					case 3:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50)return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[3])return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							GivePlayerSatiety(playerid, 20);
							g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[3];
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
							GivePlayerMoneyAC(playerid,-goodsPrice[3]);
							SetPlayerChatBubble(playerid,"съела(а) большую пиццу",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
					case 4:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 100)return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[4]) return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							GivePlayerSatiety(playerid, 25);
							g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[4];
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=100;
							GivePlayerMoneyAC(playerid,-goodsPrice[4]);
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							SetPlayerChatBubble(playerid,"съела(а) пиццу с ветчиной",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
					case 5:
						{
							if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 150)return SendClientMessage(playerid, CGRADD,MSG_NO_PRODUCTS);
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[5]) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
							g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[5];
							GivePlayerSatiety(playerid, 30);
							g_BusinessInfo[h][E_BUSINESS_CLIENTS] += 1;
							g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=150;
							GivePlayerMoneyAC(playerid,-goodsPrice[5]);
							SetPlayerChatBubble(playerid, "съела(а) пиццу с мясом",CPURPLE,20.0,10000);
							ApplyAnimation(playerid, "FOOD", "EAT_Pizza", 4.0, false, false, false, false, 0,SYNC_ALL);
							PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
							return true;
						}
				}
			}
		}
	}
	return true;
}

DialogResponse:BuyProduct(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new goodsPrice[7];
	for(new h = 0; h < sizeof(g_BusinessInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid,3.0,g_BusinessInfo[h][E_BUSINESS_BAR_X],g_BusinessInfo[h][E_BUSINESS_BAR_Y],g_BusinessInfo[h][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[h][E_BUSINESS_WORLD] )
		{
			goodsPrice[0] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE];
			goodsPrice[1] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 2;
			goodsPrice[2] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 3;
			goodsPrice[3] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 4;
			goodsPrice[4] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 5;
			goodsPrice[5] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 6;
			goodsPrice[6] = g_BusinessInfo[h][E_BUSINESS_GOODS_PRICE] * 7;
			switch(listitem)
			{
				case 2:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 5) return SendClientMessage(playerid, CGRADD,MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[2]) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] +=goodsPrice[2];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=5;
						GivePlayerMoneyAC(playerid,-goodsPrice[2]);
						new newNumber = 1000 + random(89999);
						g_PlayerInfo[playerid][E_PLAYER_PHONE_NUMBER] = newNumber;
						SendClientMessage(playerid, CBLUEE, "Вы купили новый номер телефона. Ваш новый номер: %i", newNumber);
						return true;
					}
				case 1:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK] == true) return SendClientMessage(playerid, CGRADD, "У вас уже есть данная вещь");
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 10) return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[1]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[1];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=10;
						GivePlayerMoneyAC(playerid,-goodsPrice[1]);
						g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK] = true;
						SendClientMessage(playerid, CBLUEE,"Вы купили телефонную книгу. Теперь вы можете узнать номер любого игрока.");
						SendClientMessage(playerid, -1, "Узнать телефон игрока можно кликнув в меню 'Tab' по его нику, или команой /number");
						return true;
					}
				case 0:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_DIRECTORY] == true) return SendClientMessage(playerid, CGRADD, "У вас уже есть данная вещь");
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 20) return  SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[0])  return   SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[0];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=20;
						GivePlayerMoneyAC(playerid,-goodsPrice[0]);
						SendClientMessage(playerid, CBLUEE, "Вы купили справочник: (/dir)ectory.");
						g_PlayerInfo[playerid][E_PLAYER_DIRECTORY] = true;
						return true;
					}
				case 3:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50)return	SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[3]) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_HEAL_UPGRADE] +=10;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[3];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=100;
						GivePlayerMoneyAC(playerid,-goodsPrice[3]);
						SendClientMessage(playerid, CBLUEE, "Вы купили в свой дом 10 аптечек");
						return true;
					}
				case 4:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 10)return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[4]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[4];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=10;
						GivePlayerMoneyAC(playerid,-goodsPrice[4]);
						GivePlayerWeaponAC(playerid, 43, 10);
						SendClientMessage(playerid, CBLUEE, "Вы купили фотоаппарат (10 снимков)");
						return true;
					}
				case 6:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50)return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[0]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[0];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
						GivePlayerMoneyAC(playerid,-goodsPrice[0]);
						g_SprayCan[playerid] = true;
						SendClientMessage(playerid, CBLUEE, "Вы купили перцовый балончик");
						SendClientMessage(playerid, -1, "Теперь вам не страшны маньяки.");
						return true;
					}
				case 5:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50)return SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[6]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[6];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
						GivePlayerWeaponAC(playerid, 14, 1);
						SendClientMessage(playerid, CBLUEE, "Вы купили цветы");
						GivePlayerMoneyAC(playerid,-goodsPrice[6]);
						return true;
					}
				case 7:
					{
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 100)return SendClientMessage(playerid, CGRADD, "В магазине нет парашютов");
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[6]) return    SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[6];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=100;
						GivePlayerMoneyAC(playerid,-goodsPrice[6]);
						SendClientMessage(playerid, CBLUEE, "Вы купили парашют");
						GivePlayerWeaponAC(playerid, 46, 1);
						return true;
					}
				case 8:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
						if(g_BusinessInfo[h][E_BUSINESS_PRODUCTS] < 50)return	SendClientMessage(playerid, CGRADD, MSG_NO_GOODS);
						if(g_PlayerInfo[playerid][E_PLAYER_CASH] < goodsPrice[3]) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_SAFE] == 1) return SendClientMessage(playerid, CGRADD, "В вашем доме уже есть сейф");
						g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_SAFE] = 1;
						g_BusinessInfo[h][E_BUSINESS_INCOME] += goodsPrice[3];
						g_BusinessInfo[h][E_BUSINESS_PRODUCTS]-=50;
						GivePlayerMoneyAC(playerid,-goodsPrice[3]);
						SendClientMessage(playerid, CBLUEE, "Вы купили в свой дом сейф");
						return true;
					}
			}
		}
	}
	return true;
}

DialogCreate:BuyGunList(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunList, DIALOG_STYLE_LIST, "{30C3F0}Доступное оружие",
		"Desert Eagle\t\t[$500]\nSilenced 9mm\t\t[$300]\nCountry Rifle\t\t[$750]\nShotgun\t\t[$500]\nSMG\t\t\t[$250]\nM4\t\t\t[$500]\nAK-47\t\t\t[$500]\nTear Gas\t\t[$1000]\n \nGolf Club\t\t[$1200]\nBaseball Bat\t\t[$1000]\nShovel\t\t\t[$1200]\nPool Cue\t\t[$1300]\nKatana\t\t\t[$2500]\nPurple Dildo\t\t[$1500]\nFlowers\t\t[$3000]",
		BUTTON_NEXT, "Выйти");
}

DialogResponse:BuyGunList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:BuyGunAmmo7);
		case 1: Dialog_Show(playerid, Dialog:BuyGunAmmo2);
		case 2: Dialog_Show(playerid, Dialog:BuyGunAmmo8);
		case 3: Dialog_Show(playerid, Dialog:BuyGunAmmo6);
		case 4: Dialog_Show(playerid, Dialog:BuyGunAmmo5);
		case 5: Dialog_Show(playerid, Dialog:BuyGunAmmo4);
		case 6: Dialog_Show(playerid, Dialog:BuyGunAmmo3);
		case 7: Dialog_Show(playerid, Dialog:BuyGunAmmo1);
		case 9:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1200) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 2, 1);
				GivePlayerMoneyAC(playerid,-1200);
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1200$");
				return true;
			}
		case 10:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1000) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 5, 1);
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $1000");
				GivePlayerMoneyAC(playerid,-1000);
				return true;
			}
		case 11:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1200) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 6, 1);
				GivePlayerMoneyAC(playerid, -1200);
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1200$");
				return true;
			}
		case 12:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1300) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 7, 1);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=1300;
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1300$");
				ShowMoneyChange(playerid, -1300);
				return true;
			}
		case 13:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 2500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 8, 1);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=2500;
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 2500$");
				ShowMoneyChange(playerid, -2500);
				return true;
			}
		case 14:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 10, 1);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=1500;
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 1500$");
				ShowMoneyChange(playerid, -1500);
				return true;
			}
		case 15:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 3000) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
				GivePlayerWeaponAC(playerid, 14, 1);
				g_PlayerInfo[playerid][E_PLAYER_CASH] -=3000;
				SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: 3000$");
				ShowMoneyChange(playerid, -3000);
				return true;
			}
	}
	return true;
}

DialogCreate:BuyGunAmmo1(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo1, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo1(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo4);
	if(ammoAmount < 1 || ammoAmount > 10) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 10");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*1000) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 17, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*1000;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*1000);
	ShowMoneyChange(playerid, -ammoAmount*1000);
	return true;
}

DialogCreate:BuyGunAmmo2(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo2, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo2(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo2);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*300) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 23, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*300;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*300);
	ShowMoneyChange(playerid, -ammoAmount*300);
	return true;
}

DialogCreate:BuyGunAmmo3(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo3, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo3(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo4);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 30, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*500;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*500);
	ShowMoneyChange(playerid, -ammoAmount*500);
	return true;
}

DialogCreate:BuyGunAmmo4(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo4, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo4(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo4);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 31, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*500;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*500);
	ShowMoneyChange(playerid, -ammoAmount*500);
	return true;
}

DialogCreate:BuyGunAmmo5(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo5, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo5(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo5);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*250) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 29, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*250;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*250);
	ShowMoneyChange(playerid, -ammoAmount*250);
	return true;
}

DialogCreate:BuyGunAmmo6(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo6, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo6(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo6);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 25, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*500;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*500);
	ShowMoneyChange(playerid, -ammoAmount*500);
	return true;
}

DialogCreate:BuyGunAmmo7(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo7, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo7(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo7);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*500) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 24, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*500;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*500);
	ShowMoneyChange(playerid, -ammoAmount*500);
	return true;
}

DialogCreate:BuyGunAmmo8(playerid)
{
	return Dialog_Open(playerid, Dialog:BuyGunAmmo8, DIALOG_STYLE_INPUT, "{30C3F0}Количество патронов:",
		"Введите количество патронов в строчку ниже:",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:BuyGunAmmo8(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::buygun(playerid, "");
	new ammoAmount;
	ammoAmount = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:BuyGunAmmo8);
	if(ammoAmount < 1 || ammoAmount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < ammoAmount*750) return  SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	GivePlayerWeaponAC(playerid, 33, ammoAmount);
	g_PlayerInfo[playerid][E_PLAYER_CASH] -=ammoAmount*750;
	SendClientMessage(playerid, CGREEN, "Спасибо за покупку! Цена: $%i",ammoAmount*750);
	ShowMoneyChange(playerid, -ammoAmount*750);
	return true;
}

DialogResponse:BuyWeapon(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return SendClientMessage(playerid,CBLUEE,"Вы отказались от покупки оружия");
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_GunSaleData[3]) return SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
	SendClientMessage(g_GunSaleData[4],CBLUEE,"Вы собрали оружие из %i матов, и продали его %s'у за $%i",2*g_GunSaleData[1],PLAYER_NAME(playerid),g_GunSaleData[3]);
	SendClientMessage(playerid,CBLUEE,"Вы купили оружие у %s за $%i",PLAYER_NAME(g_GunSaleData[4]),g_GunSaleData[3]);
	GivePlayerMoneyAC(playerid,-g_GunSaleData[3]);
	GivePlayerWeaponAC(playerid,g_GunSaleData[2],g_GunSaleData[1]);
	g_PlayerInfo[g_GunSaleData[4]][E_PLAYER_MATERIALS] -= (2*g_GunSaleData[1]);
	GivePlayerMoneyAC(g_GunSaleData[4],g_GunSaleData[3]);
	format(string, sizeof(string), "%s сделал(а) оружие из материалов и передал(а) в руки %s",PLAYER_NAME(g_GunSaleData[4]),PLAYER_NAME(playerid));
	SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	if(!IsPlayerInGang(playerid)){ GivePlayerLawfulness(playerid,-10); }
	return true;
}

CMD:number(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_PHONE_BOOK] !=true) return SendClientMessage(playerid, CGRADD, "У вас нет телефонной книги.");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /number [ID]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SendClientMessage(playerid, 0x4A9595AA, "- %s [тел: %i]",PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_PHONE_NUMBER]);
	return true;
}

CMD:eat(playerid, const params[]) // audit pawn.cmd
{
	new menuText[400];
	new goodsPrice[6];
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_BAR_X], g_BusinessInfo[i][E_BUSINESS_BAR_Y], g_BusinessInfo[i][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[i][E_BUSINESS_WORLD])
		{
			goodsPrice[0] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE];
			goodsPrice[1] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 2;
			goodsPrice[2] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 3;
			goodsPrice[3] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 4;
			goodsPrice[4] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 5;
			goodsPrice[5] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 6;
			switch(i)
			{
				case 7,8,18,21,22,25,30,31,32:
					{
						format(menuText,sizeof(menuText),"Бургер \t\t\t{4EF048} $%i\nРыбный суп \t\t{4EF048} $%i\nБольшой бургер \t{4EF048} $%i\nКотлеты \t\t{4EF048} $%i\nПельмени \t\t{4EF048} $%i\nГамбургер \t\t{4EF048} $%i",goodsPrice[0],goodsPrice[1],goodsPrice[2],goodsPrice[3],goodsPrice[4],goodsPrice[5]);
						Dialog_Open(playerid, Dialog:DinerMenu, DIALOG_STYLE_LIST, "{30C3F0}Закусочная", menuText, "Заказать", BUTTON_CANCEL);
						return true;
					}
				case 16,11,17,19,20,24,26,27,29,33,9,10:
					{
						format(menuText,sizeof(menuText),"Пицца маленькая \t\t{4EF048} $%i\nПицца с грибами \t\t{4EF048} $%i\nПицца с сыром \t\t{4EF048} $%i\nПицца большая \t\t{4EF048} $%i\nПицца с ветчиной \t\t{4EF048} $%i\nПицца с куринным мясом \t{4EF048} $%i",goodsPrice[0],goodsPrice[1],goodsPrice[2],goodsPrice[3],goodsPrice[4],goodsPrice[5]);
						Dialog_Open(playerid, Dialog:PizzeriaMenu, DIALOG_STYLE_LIST, "{30C3F0}Пиццерия", menuText, "Заказать", BUTTON_CANCEL);
						return true;
					}
			}
		}
	}
	return true;
}

CMD:buy(playerid, const params[]) // audit pawn.cmd
{
	new menuText[460];
	new goodsPrice[7];
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_BAR_X], g_BusinessInfo[i][E_BUSINESS_BAR_Y], g_BusinessInfo[i][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[i][E_BUSINESS_WORLD])
		{
			switch(i)
			{
				case 12,13,14,15:
					{
						goodsPrice[0] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE];
						goodsPrice[1] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 2;
						goodsPrice[2] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 3;
						goodsPrice[3] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 4;
						goodsPrice[4] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 5;
						goodsPrice[5] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 7;
						goodsPrice[6] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 8;
						format(menuText,sizeof(menuText),"- Справочник \t\t\t{4EF048} $%i\n- Телефонная книга \t\t{4EF048} $%i\n- Изменить номер телефона \t{4EF048} $%i\n- Аптечки \t\t\t{4EF048} $%i\n- Фотоаппарат (10 снимков)\t{4EF048} $%i\n- Букет цветов \t\t\t{4EF048} $%i\n- Перцовый балончик \t\t{4EF048} $%i\n- Парашют \t\t\t{4EF048} $%i\n- Сейф \t\t\t{4EF048} $%i",
							goodsPrice[0],goodsPrice[1],goodsPrice[2],goodsPrice[3],goodsPrice[4],goodsPrice[5],goodsPrice[0],goodsPrice[5],goodsPrice[3]);
						Dialog_Open(playerid, Dialog:BuyProduct, DIALOG_STYLE_LIST, "{30C3F0}Выберите продукт:", menuText, "Купить", BUTTON_CANCEL);
					}
			}
		}
	}
	return true;
}

CMD:drink(playerid, const params[]) // audit pawn.cmd
{
	new menuText[400];
	new goodsPrice[12];
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_BAR_X], g_BusinessInfo[i][E_BUSINESS_BAR_Y], g_BusinessInfo[i][E_BUSINESS_BAR_Z]) && GetPlayerVirtualWorld(playerid) == g_BusinessInfo[i][E_BUSINESS_WORLD] )
		{
			goodsPrice[0] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE];
			goodsPrice[1] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 2;
			goodsPrice[2] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 3;
			goodsPrice[3] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 4;
			goodsPrice[4] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 5;
			goodsPrice[5] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 6;
			goodsPrice[6] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 7;
			goodsPrice[7] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 8;
			goodsPrice[8] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 9;
			goodsPrice[9] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 10;
			goodsPrice[10] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 11;
			goodsPrice[11] = g_BusinessInfo[i][E_BUSINESS_GOODS_PRICE] * 12;
			switch(i)
			{
				case 0,1,2,3,4,23,5,34,35,28,6,36:
					{
						format(menuText,sizeof(menuText),"Капучино \t{4EF048} $%i\nДжин \t\t{4EF048} $%i\nПиво \t\t{4EF048} $%i\nСаке \t\t{4EF048} $%i\nВодка \t\t{4EF048} $%i\nШампанское \t{4EF048} $%i\nТекила \t{4EF048} $%i\nВиски \t\t{4EF048} $%i\nКоньяк \t{4EF048} $%i\nЛикёр \t\t{4EF048} $%i\nРом \t\t{4EF048} $%i\nАбсент \t\t{4EF048} $%i",goodsPrice[0],goodsPrice[1],goodsPrice[2],goodsPrice[3],goodsPrice[4],goodsPrice[5],goodsPrice[6],goodsPrice[7],goodsPrice[8],goodsPrice[9],goodsPrice[10],goodsPrice[11]);
						Dialog_Open(playerid, Dialog:BarMenu, DIALOG_STYLE_LIST, "{30C3F0}Меню барной стойки:", menuText, "Выпить", BUTTON_CANCEL);
					}
			}
		}
	}
	return true;
}

CMD:buygam(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, -2236.9150, 130.1768, 1035.4141)) return true;
	Dialog_Show(playerid, Dialog:ToyShop);
	return true;
}

CMD:buygun(playerid, const params[]) // audit pawn.cmd
{
	if(GetPlayerVirtualWorld(playerid) != 0) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_GUN_LICENSE] == false) return  	SendClientMessage(playerid, CGRADD, "У вас нет лицензии на оружие! (/GPS » Важные места » Автошкола)");
	if(IsPlayerInRangeOfPoint(playerid, 10.0, 286.9145, -38.6596, 1001.5156) || IsPlayerInRangeOfPoint(playerid, 10.0, 285.9187, -86.7644, 1001.5229) || IsPlayerInRangeOfPoint(playerid, 10.0, 313.7110, -140.3784, 999.6016))
	{
		Dialog_Show(playerid, Dialog:BuyGunList);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD,"Вы не в магазине оружия.");
}

stock IsPlayerNearHotDogStand(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 3.0, 1471.0443, -1674.0376, 14.0469)
		||IsPlayerInRangeOfPoint(playerid, 3.0, 1477.1445, -1674.9852, 14.0469)
		||IsPlayerInRangeOfPoint(playerid, 3.0, 1731.17, -1613.27, 13.67)
		||IsPlayerInRangeOfPoint(playerid, 3.0, 1713.11, -1613.27, 13.67)
		||IsPlayerInRangeOfPoint(playerid, 3.0, 2181.1267, -2268.9629, 13.4554)){return true;}
	return false;
}
