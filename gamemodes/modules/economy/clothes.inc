/*
	SRL - economy/clothes
	Одежда и гардероб
*/
#if defined _srl_economy_clothes_included
	#endinput
#endif
#define _srl_economy_clothes_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_ShopSkinsMale[50][2] ={//Мужские скины
	{66,1000},
	{143,1000},
	{50,1000},
	{79,1000},
	{96,1000},
	{239,1000},
	{135,1000},
	{15,2000},
	{160,2000},
	{155,2000},
	{24,50000},
	{94,50000},//50 000
	{23,300000},//300 000
	{259,500000},//500 000
	{73,500000},
	{185,1000000},
	{184,1000000},
	{22,1500000},
	{21,1500000},
	{101,1500000},
	{4,1500000},
	{5,1600000},
	{29,1700000},
	{28,1800000},
	{20,1900000},
	{19,1900000},
	{18,1900000},
	{17,1900000},
	{254,2000000},
	{67, 2000000},
	{6,2000000},
	{289,2000000},
	{248,2000000},
	{100,2000000},
	{247,2000000},
	{228,2000000},
	{249,2500000},
	{82,2500000},
	{83,2500000},
	{84,2500000},
	{293,2500000},
	{242,3000000},
	{122,3000000},
	{121,3000000},
	{126,4000000},
	{295,4000000},
	{46,5000000},
	{294,5000000},
	{292,6000000},
	{3,7000000}
};
new g_ShopSkinsFemale[13][2] ={//Женские скины
	{192,100000},
	{216,100000},
	{11,500000},
	{219,1000000},//
	{93,2000000},
	{211,2000000},
	{233,2000000},
	{148,3000000},
	{169,4000000},
	{141,5000000},
	{76,5000000},
	{150,5000000},
	{214,5000000}
};

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MainPickup[46])// парикмахерская
	{
		SetPlayerInterior(playerid,3);
		SetPlayerPosAC(playerid,418.4599,-82.3533,1001.8047);
		SetPlayerFacingAngle(playerid,356.7376);
		return true;
	}
	else if(pickupid == g_MainPickup[47])
	{
		new skin =2 + random(100);
		SetPlayerVirtualWorld(playerid,skin);
		SetPlayerPos(playerid,418.4803,-74.5501,1001.8047);
		SetPlayerCameraPos(playerid,418.4803+3.0,-74.5501,1001.8047);
		SetPlayerCameraLookAt(playerid,418.4803,-74.5501,1001.8047);
		TogglePlayerControllable(playerid, false);
		ShowMenuForPlayer(g_ClothesShopMenu[0],playerid);
		g_ClothesMenuOpen[playerid] = true;
		return true;
	}
	else if(pickupid == g_BincoPickup[0]) //Binco
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid,0);
		SetPlayerInterior(playerid,15);
		SetPlayerPosAC(playerid,207.5585,-109.0255,1005.1328);
		SetPlayerFacingAngle(playerid,355.6600);
		return true;
	}
	else if(pickupid == g_BincoPickup[1]) //Binco
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid,0);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2244.3115,-1663.4633,15.4766);
		SetPlayerFacingAngle(playerid, 348.2888);
		return true;
	}
	else if(pickupid == g_VictimPickup[0]) //виктим
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerVirtualWorld(playerid,0);
		SetPlayerInterior(playerid,5);
		SetPlayerPosAC(playerid,225.2378,-8.0487,1002.2109);
		SetPlayerFacingAngle(playerid, 89.5070);
		return true;
	}
	else if(pickupid == g_VictimPickup[1]) //
	{
		//	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] >=1) {	SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);}
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) {	SetPlayerActiveSkin(playerid);}
		SetPlayerVirtualWorld(playerid,0);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,458.0936,-1501.5496,31.0372);
		SetPlayerFacingAngle(playerid, 101.4322);
		return true;
	}
	else if(pickupid == g_SkinShopPickup[0])
	{
		if(	g_PlayerInfo[playerid][E_PLAYER_SEX] != 1) return SendClientMessage(playerid, CBLUEE,"Вы ошиблись кабинкой");
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return Dialog_Show(playerid, Dialog:SkinActions);
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) return callcmd::buyodezhda(playerid, "");
	}
	else if(pickupid == g_SkinShopPickup[2])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return Dialog_Show(playerid, Dialog:SkinActions);
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) return callcmd::buyodezhda(playerid, "");
	}
	else if(pickupid == g_SkinShopPickup[1])
	{
		if(	g_PlayerInfo[playerid][E_PLAYER_SEX] != 2) return SendClientMessage(playerid, CBLUEE,"Вы ошиблись кабинкой");
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return Dialog_Show(playerid, Dialog:SkinActions);
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) return callcmd::buyodezhda(playerid, "");
	}
	return 1;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	if(menu == g_BuyClothesMenu)//Если меню игрока buyclothes то..
	{
		if(GetPlayerVirtualWorld(playerid) == 0) return HideMenuForPlayer(g_BuyClothesMenu, playerid);
		if(GetPlayerInterior(playerid) == 5 ||  GetPlayerInterior(playerid) == 15)
		{
			switch(row)//Переключаем "кнопки"
			{
				case 0: { return true; }
				case 1:
					{
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1)
						{
							g_ShopSkinIndex[playerid]++;//Увелчиваем переменную..
							if(g_ShopSkinIndex[playerid] >= 50) { g_ShopSkinIndex[playerid] = 0; }
							SetPlayerSkin(playerid,g_ShopSkinsMale[g_ShopSkinIndex[playerid]][0]);//Меняем игроку скин на тот каторый он выбрал
							GameTextForPlayer(playerid, "~g~COST: ~w~$%i", 9999, GAME_TEXT_SUBTITLE, g_ShopSkinsMale[g_ShopSkinIndex[playerid]][1]);//Показываем ему стоимость скина
						}
						else// Или если игрок женщина
						{
							g_ShopSkinIndex[playerid]++;//велчиваем переменную
							if(g_ShopSkinIndex[playerid] >= 13){ g_ShopSkinIndex[playerid] = 0; }
							SetPlayerSkin(playerid,g_ShopSkinsFemale[g_ShopSkinIndex[playerid]][0]);//Меняем её скин
							GameTextForPlayer(playerid, "~g~COST: ~w~$%i", 9999, GAME_TEXT_SUBTITLE, g_ShopSkinsFemale[g_ShopSkinIndex[playerid]][1]);//Показываем стоимость скина
						}
						ShowMenuForPlayer(g_BuyClothesMenu, playerid);//Показываем меню, т.к. после нажатия на любую кнопку оно исчезает
					}
				case 2://Если игрока нажал на "кнопку" buy
					{
						if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1)//Если он мужик то
						{
							new cost;//Создадим переменную..
							cost = g_ShopSkinsMale[g_ShopSkinIndex[playerid]][1];//Приравниваем переменную к цене скина в масиве Цыфра 1 - второй столбик масива
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] >= cost)//Если у него денег больше и равно цене скина то
							{
								if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE)
								{
									SetPlayerSkin(playerid,GetPlayerSkin(playerid));//Меняем ему скин на тот каторый он купил
									GivePlayerMoneyAC(playerid, -cost);
									g_ShopSkinIndex[playerid]=0;//Обнуляем переменную.
									Dialog_Show(playerid, Dialog:ShelfSelect);
									return true;
								}
								else
								{
									g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = GetPlayerSkin(playerid);//Узнаём его скин и записываем в акаунт
									SetPlayerSkin(playerid,GetPlayerSkin(playerid));//Меняем ему скин на тот каторый он купил
									TogglePlayerControllable(playerid, true);//Размораживаем его
									SetPlayerVirtualWorld(playerid,0);
									SetCameraBehindPlayer(playerid);
									SetPlayerInterior(playerid,0);
									if(GetPlayerInterior(playerid) == 15)
									{
										SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
										SetPlayerFacingAngle(playerid, 348.2888);
									}
									else
									{
										SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
										SetPlayerFacingAngle(playerid, 101.4322);
									}
									GivePlayerMoneyAC(playerid, -cost);
									g_ShopSkinIndex[playerid]=0;//Обнуляем переменную.
									g_BuyingClothes[playerid] = false;
									return true;
								}
							}
							else
							{
								SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
								ShowMenuForPlayer(g_BuyClothesMenu, playerid);
							}
						}
						else
						{
							new goodsPrice;
							goodsPrice = g_ShopSkinsFemale[g_ShopSkinIndex[playerid]][1];//Приравниваем переменную к цене скина в масиве Цыфра 1 - второй столбик масива
							if(g_PlayerInfo[playerid][E_PLAYER_CASH] >= goodsPrice)//Если у неё денег больше или равно цене скину в масиве то
							{
								if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE)
								{
									SetPlayerSkin(playerid,GetPlayerSkin(playerid));//Меняем ему скин на тот каторый он купил
									GivePlayerMoneyAC(playerid, -goodsPrice);
									g_ShopSkinIndex[playerid]=0;//Обнуляем переменную.
									Dialog_Show(playerid, Dialog:ShelfSelect);
									return true;
								}
								else
								{
									g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = GetPlayerSkin(playerid);//Узнаём его скин и записываем в акаунт
									SetPlayerSkin(playerid,GetPlayerSkin(playerid));//Меняем ему скин на тот каторый он купил
									TogglePlayerControllable(playerid, true);//Размораживаем его
									SetPlayerVirtualWorld(playerid,0);
									SetCameraBehindPlayer(playerid);
									SetPlayerInterior(playerid,0);
									if(GetPlayerInterior(playerid) == 15)
									{
										SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
										SetPlayerFacingAngle(playerid, 348.2888);
									}
									else
									{
										SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
										SetPlayerFacingAngle(playerid, 101.4322);
									}
									GivePlayerMoneyAC(playerid, -goodsPrice);
									g_ShopSkinIndex[playerid]=0;//Обнуляем переменную.
									g_BuyingClothes[playerid] = false;
									return true;
								}
							}
							else//Если у неё меньше денег то
							{
								SendClientMessage(playerid,CGRADD,MSG_NO_MONEY);
								ShowMenuForPlayer(g_BuyClothesMenu, playerid);
							}
						}
					}
				case 3://Если игрок нажал на "кнопку" Exit
					{
						if(GetPlayerInterior(playerid) == 15)
						{
							SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
							SetPlayerFacingAngle(playerid, 348.2888);
						}
						else
						{
							SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
							SetPlayerFacingAngle(playerid, 101.4322);
						}
						SetPlayerActiveSkin(playerid);//Меняем на скин каторый у игрока был
						TogglePlayerControllable(playerid, true);//Размораживаем
						SetPlayerVirtualWorld(playerid,0);
						SetCameraBehindPlayer(playerid);
						SetPlayerInterior(playerid,0);
						SetCameraBehindPlayer(playerid);//Делаем норм камеру
						SetPlayerVirtualWorld(playerid,0);
						g_ShopSkinIndex[playerid]=0;//Обнуляем переменную.
						HideMenuForPlayer(g_BuyClothesMenu, playerid);
						g_BuyingClothes[playerid] = false;
					}
			}
		}
	}
	else if(menu == g_WardrobeMenu)
	{
		switch(row)
		{
			case 1:
				{
					switch(g_PlayerInfo[playerid][E_PLAYER_SEX])
					{
						case 1: if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] == 230 && g_PlayerInfo[playerid][E_PLAYER_SKIN][0] == 230) {ShowMenuForPlayer(g_WardrobeMenu,playerid); GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE); return true; }
						case 2: if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] == 90 && g_PlayerInfo[playerid][E_PLAYER_SKIN][0] == 90) {ShowMenuForPlayer(g_WardrobeMenu,playerid);  GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE); return true; }
					}
					SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
					ShowMenuForPlayer(g_WardrobeMenu,playerid);
					GameTextForPlayer(playerid, "~w~Shelf ~g~1", 1000, GAME_TEXT_SUBTITLE);
					ApplyAnimation( playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0 ,SYNC_ALL);
				}
			case 2:
				{
					switch(g_PlayerInfo[playerid][E_PLAYER_SEX])
					{
						case 1: if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] == 230 && g_PlayerInfo[playerid][E_PLAYER_SKIN][0] == 230) {ShowMenuForPlayer(g_WardrobeMenu,playerid); GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE); return true; }
						case 2: if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] == 90 && g_PlayerInfo[playerid][E_PLAYER_SKIN][0] == 90) {ShowMenuForPlayer(g_WardrobeMenu,playerid);  GameTextForPlayer(playerid, "~r~Your wardrobe is empty", 5000, GAME_TEXT_SUBTITLE); return true; }
					}
					SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][1]);
					ShowMenuForPlayer(g_WardrobeMenu,playerid);
					GameTextForPlayer(playerid, "~w~Shelf ~g~2", 1000, GAME_TEXT_SUBTITLE);
					ApplyAnimation( playerid, "CLOTHES", "CLO_Buy", 4.1, false, false, false, false, 0 ,SYNC_ALL);
				}
			case 3: callcmd::exit(playerid, "");
		}
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	if(g_ShopSkinIndex[playerid] != 0) { HideMenuForPlayer(g_BuyClothesMenu, playerid); }
	g_BuyingClothes[playerid] = false;
	return 1;
}

DialogCreate:SkinActions(playerid)
{
	return Dialog_Open(playerid, Dialog:SkinActions, DIALOG_STYLE_MSGBOX, "{30C3F0}Действия:",
		"{FFFFFF}Вы хотите переодеться или купить одежду?",
		"Переодеть", "Купить");
}

DialogResponse:SkinActions(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
		g_BuyingClothes[playerid] = false;
		ShowMenuForPlayer(g_SkinSelectMenu[0],playerid);
		new world = random(123);
		SetPlayerVirtualWorld(playerid,world);
		TogglePlayerControllable(playerid, false);
		g_SkinSelectIndex[playerid] = 2;
		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerInterior(playerid,15);
			SetPlayerPosAC(playerid, 217.6159,-100.2821,1005.2578);
			SetPlayerFacingAngle(playerid, 89.6608);
			SetPlayerCameraPos(playerid,212.8830,-100.2558,1005.2578);
			SetPlayerCameraLookAt(playerid,217.6159,-100.2821,1005.2578);
		}
		else
		{
			SetPlayerInterior(playerid,5);
			SetPlayerPosAC(playerid, 222.3489,-8.5845,1002.2109);
			SetPlayerFacingAngle(playerid, 266.7302);
			SetPlayerCameraPos(playerid,222.3489 + 3, -8.5845,1002.2109);
			SetPlayerCameraLookAt(playerid,222.3489,-8.5845,1002.2109);
		}
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 1,10,21: g_InviteSkin[playerid] = 283;
			case 2: {  g_InviteSkin[playerid] = 286; }
			case 3,19:  g_InviteSkin[playerid] = 287;
			case 4: {  g_InviteSkin[playerid] = 100; }
			case 5: {  g_InviteSkin[playerid] = 223; }
			case 6: {  g_InviteSkin[playerid] = 120; }
			case 7: {  g_InviteSkin[playerid] = 57; }
			case 8: {  g_InviteSkin[playerid] = 171; }
			case 9: {  g_InviteSkin[playerid] = 250; }
			case 11: {  g_InviteSkin[playerid] = 59; }
			case 12: {  g_InviteSkin[playerid] = 102; }
			case 13: {  g_InviteSkin[playerid] = 108; }
			case 14: {  g_InviteSkin[playerid] = 111; }
			case 15: {  g_InviteSkin[playerid] = 106; }
			case 16: {  g_InviteSkin[playerid] = 250; }
			case 17: {  g_InviteSkin[playerid] = 114; }
			case 18: {  g_InviteSkin[playerid] = 173; }
			case 20: {  g_InviteSkin[playerid] = 250; }
			case F_MEDICS: {  g_InviteSkin[playerid] = 70; }
		}
		g_SkinSelectFaction[playerid] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
		g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[playerid];
		return true;
	}
	else
	{
		if(g_BuyingClothes[playerid])return KickPlayerDelayed(playerid);
		if(!IsPlayerInWorkdayFaction(playerid)) return SendClientMessage(playerid, CGRADD,  "Вам недоступна данная функция");
		if(g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  "Для начала завершите рабочий день");
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerInterior(playerid,15);
			SetPlayerPosAC(playerid, 217.6159,-100.2821,1005.2578);
			SetPlayerFacingAngle(playerid, 89.6608);
			SetPlayerCameraPos(playerid,212.8830,-100.2558,1005.2578);
			SetPlayerCameraLookAt(playerid,217.6159,-100.2821,1005.2578);
		}
		else
		{
			SetPlayerInterior(playerid,5);
			SetPlayerPosAC(playerid, 222.3489,-8.5845,1002.2109);
			SetPlayerFacingAngle(playerid, 266.7302);
			SetPlayerCameraPos(playerid,222.3489 + 3, -8.5845,1002.2109);
			SetPlayerCameraLookAt(playerid,222.3489,-8.5845,1002.2109);
		}
		ShowMenuForPlayer(g_BuyClothesMenu, playerid);
		TogglePlayerControllable(playerid, false);
		g_ShopSkinIndex[playerid]=0;
		new skin =2 + random(100);
		SetPlayerVirtualWorld(playerid,skin);
		g_BuyingClothes[playerid] = true;
		return true;
	}
}

DialogCreate:FinishPurchaseA(playerid)
{
	return Dialog_Open(playerid, Dialog:FinishPurchaseA, DIALOG_STYLE_MSGBOX, "{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:FinishPurchaseA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return ShowMenuForPlayer(g_CarShopMenu,playerid);
	Iter_Remove(RacePlayer, playerid);
	new vehicleId = GetPlayerVehicleID(playerid);
	RemoveVehicle(vehicleId);
	SetPlayerPosAC(playerid,561.7575,-1287.4320,17.2482);
	SetPlayerFacingAngle(playerid, 13.2154);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid,0);
	HideMenuForPlayer(g_CarShopMenu, playerid);
	return true;
}

DialogCreate:FinishPurchaseB(playerid)
{
	return Dialog_Open(playerid, Dialog:FinishPurchaseB, DIALOG_STYLE_MSGBOX, "{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:FinishPurchaseB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return ShowMenuForPlayer(g_CarShopMenu,playerid);
	new vehicleId = GetPlayerVehicleID(playerid);
	RemoveVehicle(vehicleId);
	SetPlayerPosAC(playerid,-1955.2683,296.5081,35.4688);
	SetPlayerFacingAngle(playerid, 103.0512);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid,0);
	HideMenuForPlayer(g_CarShopMenu, playerid);
	return true;
}

DialogCreate:FinishPurchaseC(playerid)
{
	return Dialog_Open(playerid, Dialog:FinishPurchaseC, DIALOG_STYLE_MSGBOX, "{30C3F0}Завершение покупки:",
		"{FFFFFF}Вы действительно хотите покинуть магазин?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:FinishPurchaseC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return ShowMenuForPlayer(g_CarShopMenu,playerid);
	new vehicleId = GetPlayerVehicleID(playerid);
	RemoveVehicle(vehicleId);
	SetPlayerPosAC(playerid,-1641.4141,1203.1854,7.2452);
	TogglePlayerControllable(playerid, true);
	SetPlayerVirtualWorld(playerid,0);
	HideMenuForPlayer(g_CarShopMenu, playerid);
	return true;
}

CMD:buyodezhda(playerid, const params[]) // audit pawn.cmd
{
	if(g_BuyingClothes[playerid])return KickPlayerDelayed(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, "Вам нужен второй уровень");
	SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
	SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
	ShowMenuForPlayer(g_BuyClothesMenu, playerid);//Показываем ему меню..
	SetPlayerActiveSkin(playerid);
	if(GetPlayerInterior(playerid) == 15)
	{
		SetPlayerInterior(playerid,15);
		SetPlayerPosAC(playerid, 217.6159,-100.2821,1005.2578);
		SetPlayerFacingAngle(playerid, 89.6608);
		SetPlayerCameraPos(playerid,212.8830,-100.2558,1005.2578);
		SetPlayerCameraLookAt(playerid,217.6159,-100.2821,1005.2578);
	}
	else
	{
		SetPlayerInterior(playerid,5);
		SetPlayerPosAC(playerid, 222.3489,-8.5845,1002.2109);
		SetPlayerFacingAngle(playerid, 266.7302);
		SetPlayerCameraPos(playerid,222.3489 + 3, -8.5845,1002.2109);
		SetPlayerCameraLookAt(playerid,222.3489,-8.5845,1002.2109);
	}
	TogglePlayerControllable(playerid, false);//Замораживаем, чтоы не ходил туда сюда :D
	g_ShopSkinIndex[playerid] = 0;//Обнуляем переменную.
	new skin =2 + random(100);
	SetPlayerVirtualWorld(playerid,skin);
	g_BuyingClothes[playerid] = true;
	return true;
}
