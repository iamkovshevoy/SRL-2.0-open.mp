/*
	SRL - world/pickups
	Пикапы: загрузка, входы и выходы зданий
*/
#if defined _srl_world_pickups_included
	#endinput
#endif
#define _srl_world_pickups_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_StarterHeartPickup[3];

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MainPickup[43]) // пикап снаружи гостиницы
	{
		SetPlayerInterior(playerid,15);
		SetPlayerPosAC(playerid,2193.4060,-1141.2592,1029.7969);
		SetPlayerFacingAngle(playerid,179.6929);
		return true;
	}
	else if(pickupid == g_MainPickup[44]) // пикап внутри гостиницы
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1696.4611,-1667.3395,20.1960);
		SetPlayerFacingAngle(playerid,90.1254);
		return true;
	}
	else if(pickupid == g_MainPickup[45])// парикмахерская
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2072.9226,-1793.8859,13.5469);
		SetPlayerFacingAngle(playerid,268.0635);
		return true;
	}
	else if(pickupid == g_MainPickup[4])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,-2244.3213,-88.3789,35.3203);
		SetPlayerFacingAngle(playerid, 87.1145);
	}
	else if(pickupid == g_MainPickup[40])// пикап снаружи
	{
		SetPlayerInterior(playerid, 15);
		SetPlayerPosAC(playerid,2217.4250,-1150.4849,1025.7969);
		SetPlayerFacingAngle(playerid, 266.8706);
	}
	else if(pickupid == g_MainPickup[41])// пикап внутри
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,1726.8094,-1634.5209,20.2162);
		SetPlayerFacingAngle(playerid, 357.0645);
	}
	else if(pickupid == g_MainPickup[38])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid,0);
		SetPlayerPosAC(playerid,-85.7812,1378.4242,10.2734);
		SetPlayerFacingAngle(playerid, 273.3997);
	}
	else if(pickupid == g_MainPickup[32])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,2421.7114,-1221.1361,25.4387);
		SetPlayerFacingAngle(playerid, 188.2947);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[33])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,816.3043,-1388.4956,13.6172);
		SetPlayerFacingAngle(playerid, 181.2595);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[34])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,-2554.7083,191.6766,6.0905);
		SetPlayerFacingAngle(playerid, 103.8419);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[2])
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,-2623.5752,1410.0554,7.0938);
		SetPlayerFacingAngle(playerid, 210.1440);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[8]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1198.9154,-920.7656,43.0314);
		SetPlayerFacingAngle(playerid, 169.1297);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[17]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2103.1228,-1806.1877,13.5547);
		SetPlayerFacingAngle(playerid, 87.3147);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[27]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1724.2395,1359.9978,7.1875);
		SetPlayerFacingAngle(playerid, 95.2309);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[28]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2672.2251,260.9507,4.6328);
		SetPlayerFacingAngle(playerid, 6.4412);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[26]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1211.6858,1832.1453,41.9297);
		SetPlayerFacingAngle(playerid,282.4671);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[25]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,171.3526,1175.2347,14.7645);
		SetPlayerFacingAngle(playerid,140.5024);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[24]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2825.0491,2404.6685,11.0625);
		SetPlayerFacingAngle(playerid,145.2258);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[23]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2083.2046,2222.5200,10.8203);
		SetPlayerFacingAngle(playerid,171.2327);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[22]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2392.8677,2044.8115,10.8203);
		SetPlayerFacingAngle(playerid,10.5146);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[21]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2397.6299,-1896.9637,13.3828);
		SetPlayerFacingAngle(playerid,359.8379);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[20]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2422.4287,-1509.0544,23.9922);
		SetPlayerFacingAngle(playerid, 271.8136);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[18]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1815.9906,615.9285,35.1719);
		SetPlayerFacingAngle(playerid, 182.5506);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[19]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,924.3772,-1353.6490,13.3772);
		SetPlayerFacingAngle(playerid, 182.5506);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[0]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1833.5907,-1682.9531,13.4669);
		SetPlayerFacingAngle(playerid, 85.5382);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[5]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1657.9347,2197.8618,10.8203);
		SetPlayerFacingAngle(playerid, 183.9151);
		SetPlayerVirtualWorld(playerid, 0);
		RemovePlayerAttachedObject(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[6]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1800.4135,1197.5573,25.1194);
		SetPlayerFacingAngle(playerid, 182.3717);
		SetPlayerVirtualWorld(playerid, 0);
		RemovePlayerAttachedObject(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[7]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,854.0541,-601.7619,18.4219);
		SetPlayerFacingAngle(playerid, 0.6835);
		SetPlayerVirtualWorld(playerid, 0);
		RemovePlayerAttachedObject(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[16]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2322.9351,-156.4350,35.5547);
		SetPlayerFacingAngle(playerid, 347.9544);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[15]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2358.0632,1006.7062,50.8984);
		SetPlayerFacingAngle(playerid, 123.9423);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[14]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1910.2961,829.4795,35.1719);
		SetPlayerFacingAngle(playerid, 315.9941);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[9]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,813.0128,-1616.3463,13.5547);
		SetPlayerFacingAngle(playerid, 274.2879);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[10]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2470.2686,2034.8020,11.0625);
		SetPlayerFacingAngle(playerid, 67.5419);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[13]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2171.8027,2795.0239,10.8203);
		SetPlayerFacingAngle(playerid, 230.1399);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[11]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1874.7699,2071.0903,11.0625);
		SetPlayerFacingAngle(playerid, 205.3864);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[12]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1138.4290,2082.8696,11.0547);
		SetPlayerFacingAngle(playerid, 28.6647);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[1]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2269.5942,-77.4715,26.5859);
		SetPlayerFacingAngle(playerid, 183.8331);
		return true;
	}
	else if(pickupid == g_MainPickup[29]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2307.3132,-1645.9664,14.8270);
		SetPlayerFacingAngle(playerid, 152.2798);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[30]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,693.7242,1964.3466,5.5391);
		SetPlayerFacingAngle(playerid, 177.4527);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[31]) //
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-2489.5676,2361.8823,10.2709);
		SetPlayerFacingAngle(playerid, 229.8266);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_MainPickup[35]) //
	{
		//HideDice(playerid);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,2023.1849,1008.1114,10.8203);
		SetPlayerFacingAngle(playerid, 267.8792);
		return true;
	}
	else if(pickupid == g_SkyscraperPickup[2]) return GivePlayerWeaponAC(playerid, 46, 1);
	else if(pickupid == g_SkyscraperPickup[0]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1572.0481,-1335.3468,16.4844);
		SetPlayerFacingAngle(playerid,315.5244);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid == g_SkyscraperPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1547.1779,-1366.0311,326.2109);
		SetPlayerFacingAngle(playerid,101.2258);
		SetPlayerVirtualWorld(playerid,0);
		return true;
	}
	else if(pickupid >= g_StarterHeartPickup[0]&& pickupid <= g_StarterHeartPickup[2])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] > 3) return SendClientMessage(playerid, 0xB30000AA,"Вы не новичок");
		SetPlayerHealthAC(playerid, 100.0);
		return true;
	}
	else if(pickupid == g_MainPickup[51])
	{
		SetPlayerInterior(playerid,6);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,-2238.3027,136.8124,1035.4141);
		SetPlayerFacingAngle(playerid, 266.9861);
		return true;
	}
	else if(pickupid == g_MainPickup[52])
	{
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,1095.1785,-1273.3005,13.5469);
		SetPlayerFacingAngle(playerid, 176.2987);
		return true;
	}
	else if(pickupid == g_MainPickup[37]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,338.3804,1949.1343,22.0174);
		SetPlayerFacingAngle(playerid, 92.2485);
		return true;
	}
	else if(pickupid == g_MainPickup[36]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,316.9104,-168.6356,999.5938);
		SetPlayerFacingAngle(playerid, 355.8037);
		return true;
	}
	return 1;
}

DialogCreate:PickupRegistration(playerid)
{
	return Dialog_Open(playerid, Dialog:PickupRegistration, DIALOG_STYLE_MSGBOX, "{30C3F0}Регистрация:",
		"{FFFFFF}Хотите вернуть {00FF15}10000$ {FFFFFF}за несостоявшийся бой?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:PickupRegistration(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	GivePlayerMoneyAC(playerid,10000);
	g_FightRegistered[playerid] = false;
	g_FightPlayerCount -= 1;
	Update3DText(g_MiscLabels[54], CWHITE, "Бой не проводится");
	return true;
}

DialogCreate:EnterBuildingA(playerid)
{
	return Dialog_Open(playerid, Dialog:EnterBuildingA, DIALOG_STYLE_MSGBOX, "{30C3F0}Вход:",
		"{FFFFFF}Выберите место куда вы хотите войти:",
		"Склад", "На крышу");
}

DialogResponse:EnterBuildingA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		SetPlayerInterior(playerid,7);
		SetPlayerVirtualWorld(playerid, 15);
		SetPlayerPosAC(playerid,307.3260,-141.8093,1004.0625);
		SetPlayerFacingAngle(playerid, 269.1128);
		return true;
	}
	else
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,2278.3853,2460.9187,38.6837);
		SetPlayerFacingAngle(playerid, 357.9236);
		return true;
	}
}

DialogCreate:EnterBuildingB(playerid)
{
	return Dialog_Open(playerid, Dialog:EnterBuildingB, DIALOG_STYLE_MSGBOX, "{30C3F0}Вход:",
		"{FFFFFF}Выберите место куда вы хотите войти:",
		"Склад", "Гараж");
}

DialogResponse:EnterBuildingB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		SetPlayerInterior(playerid,7);
		SetPlayerVirtualWorld(playerid, 15);
		SetPlayerPosAC(playerid,302.3128,-140.9305,1004.0625);
		SetPlayerFacingAngle(playerid, 318.5262);
		return true;
	}
	else
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,2294.0447,2468.8052,10.8203);
		SetPlayerFacingAngle(playerid, 90.8629);
		return true;
	}
}

DialogResponse:EnterBuildingC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) { g_PickupDelay[playerid] = gettime() + 3; return 1; }
	for(new i = 0; i < sizeof(g_BusinessInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_BusinessInfo[i][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[i][E_BUSINESS_ENTRANCE_Z]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_BusinessInfo[i][E_BUSINESS_ENTRANCE_COST]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
			GivePlayerMoneyAC(playerid, -g_BusinessInfo[i][E_BUSINESS_ENTRANCE_COST]);
			g_BusinessInfo[i][E_BUSINESS_INCOME] += g_BusinessInfo[i][E_BUSINESS_ENTRANCE_COST];
			SetPlayerInterior(playerid,g_BusinessInfo[i][E_BUSINESS_INTERIOR]);
			SetPlayerPosAC(playerid,g_BusinessInfo[i][E_BUSINESS_EXIT_X],g_BusinessInfo[i][E_BUSINESS_EXIT_Y],g_BusinessInfo[i][E_BUSINESS_EXIT_Z]);
			SetPlayerVirtualWorld(playerid,g_BusinessInfo[i][E_BUSINESS_WORLD]);
			SetPlayerFacingAngle(playerid,g_BusinessInfo[i][E_BUSINESS_ANGLE]);
			g_BusinessEntered[playerid] = true;
			GameTextForPlayer(playerid, "Welcome", 5000, 1);
		}
	}
	return true;
}

stock LoadPickups()
{
	g_MainPickup[51] = CreateDynamicPickup(1318, 23, 1094.9073, -1270.7286, 13.5469, 0);
	g_MainPickup[52] = CreateDynamicPickup(1318, 23, -2240.7822, 137.2661, 1035.4141, 0);
	g_StarterHeartPickup[0] = CreateDynamicPickup(1240, 23, 1722.1476, -1613.3906, 13.5469, 0);//
	g_StarterHeartPickup[1] = CreateDynamicPickup(1240, 23, -2022.4296, -118.5522, 1035.1719, 1);//сердечко в аш
	g_StarterHeartPickup[2] = CreateDynamicPickup(1240, 23, 2304.9131, -1661.0195, -96.9041, 0);//спаринг
	g_MainPickup[48] = CreateDynamicPickup(1240, 23, 2393.1602, -1609.4841, 858.9099, 1);//сердечко в больгтца
	g_MainPickup[49] = CreateDynamicPickup(1239, 23, 208.3092, -236.6814, 1.5781, 0);//забрать машину
	g_ArmyMaterialsPickup[0] = CreateDynamicPickup(1239, 2, 223.8502, 1931.5122, 17.6406, 0); // пикап1
	g_ArmyMaterialsPickup[1] = CreateDynamicPickup(1239, 2, 190.7502, 1931.7085, 17.6406, 0); // пикап1
	g_ArmyMaterialsPickup[2] = CreateDynamicPickup(1239, 2, 155.8935, 1903.3306, 18.6603, 0); // пикап3
	g_ArmyMaterialsPickup[3] = CreateDynamicPickup(1239, 2, 137.4635, 1880.8014, 17.8359, 0); // пикап4
	g_ArmyMaterialsPickup[4] = CreateDynamicPickup(1239, 2, 117.9774, 1869.8710, 17.8359, 0); // пикап5
	g_ArmyMaterialsPickup[5] = CreateDynamicPickup(1239, 2, 112.7323, 1875.2440, 17.8359, 0); // пикап6
	g_ArmyMaterialsPickup[6] = CreateDynamicPickup(1239, 2, 153.5131, 1845.9530, 17.6406, 0); // пикап7
	g_ArmyMaterialsPickup[7] = CreateDynamicPickup(1239, 2, 171.9801, 1834.7606, 17.6406, 0); // пикап8
	g_ArmyMaterialsPickup[8] = CreateDynamicPickup(1239, 2, 176.9783, 1841.3126, 17.6406, 0); // пикап9
	g_ArmyMaterialsPickup[9]= CreateDynamicPickup(1239, 2, 233.3041, 1842.0875, 17.6406, 0); // пикап10
	g_EventRegisterPickup[0] = CreateDynamicPickup(1314, 23, 822.3992, 2.7049, 1004.1797, 0); //
	g_EventRegisterPickup[1] = CreateDynamicPickup(353, 23, 313.9781, -139.3102, 1004.0625, 1); //
	g_PaintballGunPickup[0] = CreateDynamicPickup(348, 23, 2547.9141, 2823.8889, 10.8203, 0);//дигл
	g_PaintballGunPickup[2] = CreateDynamicPickup(356, 23, 2589.4546, 2847.0674, 14.2559, 0);//m4
	g_PaintballGunPickup[3] = CreateDynamicPickup(353, 23, 2575.4324, 2848.5190, 19.9922, 0);//mp5
	g_PaintballGunPickup[1] = CreateDynamicPickup(349, 23, 2601.3972, 2808.3320, 14.2559, 0);//шот
	//---------------------------------------
	g_PaintballGunPickup[4] = CreateDynamicPickup(349, 23, -1132.3827, 1028.9791, 1345.7345, 0);//шот
	g_PaintballGunPickup[5] = CreateDynamicPickup(353, 23, -1130.1750, 1058.0529, 1346.4141, 0);//mp5
	g_PaintballGunPickup[6] = CreateDynamicPickup(356, 23, -1092.5743, 1044.9640, 1343.6063, 0);//m4
	g_PaintballGunPickup[7] = CreateDynamicPickup(349, 23, -1016.5708, 1071.5991, 1344.1133, 0);//шот
	g_PaintballGunPickup[8] = CreateDynamicPickup(353, 23, -974.8146, 1089.6846, 1344.9750, 0);//mp5
	g_PaintballGunPickup[9] = CreateDynamicPickup(356, 23, -975.3264, 1060.8209, 1345.6719, 0);//m4
	g_CarShopPickup[0] = CreateDynamicPickup(19134, 23, 562.4449, -1291.9125, 17.2482, 0);
	g_CarShopPickup[1] = CreateDynamicPickup(19134, 23, -1952.2794, 297.8026, 35.4688, 0);
	g_CarShopPickup[2] = CreateDynamicPickup(19134, 23, -1656.6951, 1210.4526, 7.2500, 0);
	g_RacePickup[0] = CreateDynamicPickup(1318, 23, 1956.7323, -2183.6260, 13.5469, 0);
	g_RacePickup[1] = CreateDynamicPickup(1318, 23, 834.6671, 7.2752, 1004.1870, 0);//
	g_BincoPickup[0] = CreateDynamicPickup(1318, 23, 2244.4001, -1665.5652, 15.4766, 0);//
	g_BincoPickup[1] = CreateDynamicPickup(1318, 23, 207.5958, -111.2564, 1005.1328, 0);//
	g_VictimPickup[0] = CreateDynamicPickup(1318, 23, 461.7025, -1500.7941, 31.0454, 0);//
	g_VictimPickup[1] = CreateDynamicPickup(1318, 23, 227.5632, -8.0904, 1002.2109, 0);
	g_MainPickup[4] = CreateDynamicPickup(1318, 23, 1212.0931, -25.8776, 1000.9531, 0);
	g_MainPickup[38] = CreateDynamicPickup(1318, 23, 1212.0931, -25.8776, 1000.9531, 19);
	g_MainPickup[40] = CreateDynamicPickup(1318, 23, 1727.0313, -1637.0321, 20.2174, 0);// Нубореспа
	g_MainPickup[41] = CreateDynamicPickup(1318, 23, 2214.3933, -1150.5000, 1025.7969, 0);// Нубореспа
	g_MainPickup[43] = CreateDynamicPickup(1318, 23, 1699.7322, -1667.8101, 20.2078, 0);//
	g_MainPickup[44] = CreateDynamicPickup(1318, 23, 2193.3633, -1138.6252, 1029.7969, 0);//
	g_MainPickup[45] = CreateDynamicPickup(1318, 23, 418.6373, -84.3674, 1001.8047, 0);//
	g_MainPickup[46] = CreateDynamicPickup(1318, 23, 2070.6267, -1793.8732, 13.5469, 0);//
	g_MainPickup[47] = CreateDynamicPickup(1239, 23, 422.2446, -82.5253, 1001.8047, 0);// Информация о работе грузчика
	g_ShopPickup[0] = CreateDynamicPickup(1318, 23, -25.8496, -141.5474, 1003.5469, 0);
	g_ShopPickup[1] = CreateDynamicPickup(1318, 23, -25.9730, -188.2542, 1003.5469, 0);
	g_ShopPickup[3] = CreateDynamicPickup(1318, 23, -31.0230, -92.0109, 1003.5469, 0);
	g_ShopPickup[2] = CreateDynamicPickup(1318, 23, 6.0346, -31.6810, 1003.5494, 0);
	g_MainPickup[35] = CreateDynamicPickup(19132, 23, 2019.0720, 1017.9552, 996.8750, 0);
	g_MiscPickup[8] = CreateDynamicPickup(1239, 23, -2022.5963, -114.6280, 1035.1719, 1);//
	g_BikerGunPickup[0] = CreateDynamicPickup(353, 23, -311.2926, 1303.4932, 53.6643, 0); //gun Baikers
	g_BikerGunPickup[1] = CreateDynamicPickup(353, 23, -93.9469, 1364.4576, 10.2734, 0); //gun Baikers
	g_PoliceGunPickup[0] = CreateDynamicPickup(353, 23, 311.9774, -165.2273, 999.6010, 7); //gun FBI
	g_PoliceGunPickup[1] = CreateDynamicPickup(353, 23, 311.9774, -165.2273, 999.6010, 5); //gun Police
	g_PoliceGunPickup[2] = CreateDynamicPickup(353, 23, 311.9774, -165.2273, 999.6010, 1); //gun Police
	g_PoliceGunPickup[3] = CreateDynamicPickup(353, 23, 313.9778, -138.5429, 1004.0625, 15); //gun Police
	//g_MiscPickup[2] = CreateDynamicPickup(1239, 23, 359.5201, -2031.8684, 7.8359, 0);//ролики
	g_LspdPickup[0] = CreateDynamicPickup(1318, 23, 1555.1332, -1675.7180, 16.1953, 0);//LSPDPIC вход
	g_LspdPickup[1] = CreateDynamicPickup(1318, 23, 246.7096, 62.8786, 1003.6406, 0);//LSPDPIC выход
	g_LspdPickup[4] = CreateDynamicPickup(1318, 23, 316.6778, -170.0422, 999.5938, 5);//LSPDPIC вых из аммо
	g_LspdPickup[2] = CreateDynamicPickup(1318, 23, 1524.486938, -1677.990844, 6.218750, 0);//LSPDPIC Вход
	g_LspdPickup[5] = CreateDynamicPickup(1318, 23, 1568.6144, -1689.9901, 6.2188, 0);//LSPDPIC Вход из гаража
	g_LspdPickup[3] = CreateDynamicPickup(1318, 23, 246.4416, 87.6784, 1003.6406, 0);//LSPDPIC выход в гараже
	g_SfpdPickup[3]  = CreateDynamicPickup(1318, 23, -1606.4298, 672.0637, -4.9063, 0);//LSPDPIC выход в гараже
	g_SfpdPickup[0]  = CreateDynamicPickup(1318, 23, 316.3047, -170.2971, 999.5938, 1);//LSPDPIC выход в гараже
	g_SfpdPickup[2] = CreateDynamicPickup(1318, 23, -1594.2096, 716.1803, -4.9063, 0);//sfpd
	g_SfpdPickup[1] = CreateDynamicPickup(1318, 23, 246.4636, 107.2969, 1003.2188, 0);//сфпд
	g_LvpdPickup[0] = CreateDynamicPickup(1318, 23, 2297.1138, 2451.4346, 10.8203, 0);//lvpd вход с гаража
	g_LvpdPickup[1] = CreateDynamicPickup(1318, 23, 238.7510, 138.6254, 1003.0234, 122);//lvpd вход в гараж
	g_LvpdPickup[2] = CreateDynamicPickup(1318, 23, 2337.1335, 2459.3105, 14.9742, 0);//Центральный вход
	g_LvpdPickup[3] = CreateDynamicPickup(1318, 23, 288.8456, 166.9235, 1007.1719, 122);//Центральный выход
	g_LvpdPickup[4] = CreateDynamicPickup(1318, 23, 2297.1165, 2468.6892, 10.8203, 0);//lvpd оружие вход
	g_LvpdPickup[5] = CreateDynamicPickup(1318, 23, 305.3511, -141.8894, 1004.0625, 15);//lvpd оружие выход
	g_LvpdPickup[6] = CreateDynamicPickup(1318, 23, 2278.3835, 2458.0950, 38.6837, 0);//крыша
	g_RussianMafiaPickup[1] = CreateDynamicPickup(1318, 23, 937.0892, 1733.2124, 8.8516, 0);//RM вход
	g_RussianMafiaPickup[0] = CreateDynamicPickup(1318, 23, 1298.7498, -797.0133, 1084.0078, 1);//
	g_YakuzaPickup[0] = CreateDynamicPickup(1318, 23, 691.5787, -1275.9271, 13.5607, 0);//
	g_YakuzaPickup[1] = CreateDynamicPickup(1318, 23, 1299.0138, -797.0048, 1084.0078, 0);//
	g_NewsPickup[1] = CreateDynamicPickup(1318, 23, 998.2897, 999.8593, 1999.7999, 1);//
	g_NewsPickup[0] = CreateDynamicPickup(1318, 23, 649.2842, -1360.6786, 13.5853, 0);//
	g_FbiPickup[1] = CreateDynamicPickup(1318, 23, 322.1946, 302.3625, 999.1484, 0);//fbi
	g_FbiPickup[0] = CreateDynamicPickup(1318, 23, -329.6496, 1537.0425, 76.6117, 0);//fbi вход
	g_FbiPickup[2] = CreateDynamicPickup(1318, 23, -307.8701, 1538.7816, 75.5625, 0);//у склада
	g_FbiPickup[3] = CreateDynamicPickup(1318, 23, 316.6778, -170.0422, 999.5938, 7);//выход со склада
	g_LcnPickup[0] = CreateDynamicPickup(1318, 23, 968.2271, -53.2505, 1001.1246, 0);//
	g_LcnPickup[1] = CreateDynamicPickup(1318, 23, 1122.7068, -2037.0194, 69.8942, 0);//La Cosa Nostra вход

	g_SkyscraperPickup[1] = CreateDynamicPickup(1318, 23, 1570.4414, -1337.4539, 16.4844, 0);//тп на верх
	g_SkyscraperPickup[0] = CreateDynamicPickup(1318, 23, 1548.8059, -1363.7478, 326.2183, 0);//тп на верх
	g_SkyscraperPickup[2] = CreateDynamicPickup(371, 23, 1562.6145, -1346.4108, 330.0000, 0);//парашут
	//----
	g_MedicsPickup[0] = CreateDynamicPickup(1318, 23, 1172.2089, -1325.3439, 15.4074, 0);//Снаружи больницы
	g_MedicsPickup[1] = CreateDynamicPickup(1318, 23, 2398.2649, -1595.1066, 858.9099, 1);//Пикап внутри брльницы
	//-------
	g_AmmunationPickup[0] = CreateDynamicPickup(1318, 23, 1368.9360, -1279.7216, 13.5469, 0);//
	g_AmmunationPickup[1] = CreateDynamicPickup(1318, 23, 285.4752, -41.7966, 1001.5156, 0);//
	g_AmmunationPickup[2] = CreateDynamicPickup(1318, 23, -2625.8296, 208.2379, 4.8125, 0);//
	g_AmmunationPickup[3] = CreateDynamicPickup(1318, 23, 285.9187, -86.7644, 1001.5229, 0);//
	g_AmmunationPickup[4] = CreateDynamicPickup(1318, 23, 2159.5449, 943.2165, 10.8203, 0);//
	g_AmmunationPickup[5] = CreateDynamicPickup(1318, 23, 315.8831, -143.6591, 999.6016, 0);//
	g_PaintballPickup[0] = CreateDynamicPickup(1318, 23, 523.9570, -1812.8896, 6.5781, 0);
	g_PaintballPickup[1] = CreateDynamicPickup(1318, 23, 315.8831, -143.6591, 999.6016, 1);//
	g_DrugsPickup[0] = CreateDynamicPickup(1318, 23, 318.6952, 1114.5037, 1083.8828, 0);//наркопритон
	g_DrugsPickup[1] =  CreateDynamicPickup(1318, 23, 2166.0068, -1671.3362, 15.0734, 0);//наркопритон
	g_DrivingSchoolPickup[2] = CreateDynamicPickup(1318, 23, -2026.8085, -103.6107, 1035.1798, 1);//
	g_DrivingSchoolPickup[3] = CreateDynamicPickup(1318, 23, -2026.5902, -101.8477, 35.1641, 0);//
	g_DrivingSchoolPickup[0] = CreateDynamicPickup(1318, 23, -2029.6637, -120.8377, 35.1728, 0);//autoschool2
	g_DrivingSchoolPickup[1] = CreateDynamicPickup(1318, 23, -2029.6525, -119.6210, 1035.1719, 1);//autoschool2
	g_GovernmentPickup[0] = CreateDynamicPickup(1318, 23, 1481.1272, -1771.6830, 18.7958, 0);//Мэрия
	g_GovernmentPickup[1]  = CreateDynamicPickup(1318, 23, 368.4153, 194.0033, 1008.3828, 0);//2выход у мэрии
	g_GovernmentPickup[2]  = CreateDynamicPickup(1318, 23, 1413.2067, -1790.5966, 15.4356, 0);//
	g_GovernmentPickup[3] = CreateDynamicPickup(1318, 23, 390.1618, 173.8988, 1008.3828, 0);//city hall
	g_MiscPickup[3] = CreateDynamicPickup(1318, 23, 1411.5004, -1699.6112, 13.5395, 0);//Банк вход
	g_MiscPickup[4] = CreateDynamicPickup(1318, 23, 2304.6968, -16.1388, 26.7422, 3);//Банк выход
	g_MiscPickup[1] = CreateDynamicPickup(1318, 23, -2172.0627, 252.1688, 35.3385, 0);//Банк  sf выход
	g_MiscPickup[9] = CreateDynamicPickup(1239, 23, 774.0339, -0.4515, 1000.7238, 0);//Инфо пикап в спортзале
	g_MiscPickup[10] = CreateDynamicPickup(1239, 23, 2399.2866, -1644.5734, 858.9138, 1);//В больнице, аптечки
	g_MiscPickup[11] = CreateDynamicPickup(1239, 23, 1796.0186, -1884.2886, 13.5730, 0);//Инфо пикап в автобусники
	g_MiscPickup[12] = CreateDynamicPickup(1239, 23, -1860.2021, -1560.0337, 21.7500, 0);//Инфо пикап шахта
	g_MiscPickup[13] = CreateDynamicPickup(1239, 23, -2026.6854, -114.3436, 1035.1719, 1);//сдача на права
	g_BallasPickup[0] = CreateDynamicPickup(1318, 23, -68.8021, 1351.1979, 1080.2109, 0);//Ballas на улицхтау
	g_BallasPickup[1] = CreateDynamicPickup(1318, 23, 2092.2407, -1166.4686, 26.5859, 0);//Ballas в интерьр
	g_VagosPickup[0] = CreateDynamicPickup(1318, 23, 2259.4377, -1019.0958, 59.2973, 0);//Vagos вход
	g_VagosPickup[1] = CreateDynamicPickup(1318, 23, 299.8215, 310.0887, 1003.3047, 0);//Vagos выход
	g_AztecasPickup[0] = CreateDynamicPickup(1318, 23, 1667.5245, -2106.9404, 14.0723, 0);//Aztecas вход
	g_AztecasPickup[1] = CreateDynamicPickup(1318, 23, -42.5856, 1405.4747, 1084.4297, 0);//Aztecas выход
	g_GrovePickup[0] = CreateDynamicPickup(1318, 23, 2495.7993, -1692.4044, 1014.7422, 1);//grove spawn выход
	g_GrovePickup[1] = CreateDynamicPickup(1318, 23, 2495.3271, -1690.9893, 14.7656, 0);//Дом грув
	g_RifaPickup[0] = CreateDynamicPickup(1318, 23, 2185.7881, -1815.2260, 13.5469, 0);//Дом Rifa
	g_RifaPickup[1] = CreateDynamicPickup(1318, 23, 2807.6819, -1174.7573, 1025.5703, 0);//
	g_RecruitOfficePickup[0] = CreateDynamicPickup(1318, 23, 1168.6439, 1364.2445, 10.8203, 0);// военкомат 1
	g_RecruitOfficePickup[1] = CreateDynamicPickup(1318, 23, 1168.7056, 1361.7867, 10.9293, 1);// военкомат 2
	g_RecruitOfficePickup[2] = CreateDynamicPickup(1318, 23, 1165.4089, 1346.0559, 10.9219, 1);// военкомат 2
	g_RecruitOfficePickup[3] = CreateDynamicPickup(1239, 2, 1173.1165, 1346.7788, 10.9219, 1);// Инфо для генерала
	//----------------------------------------------------------------------[ Русская ]----------------------------------------
	g_Area69Pickup[1] = CreateDynamicPickup(1318, 23, 148.2184, 1940.4326, 19.2268, 0);//стрелка5
	g_Area69Pickup[0] = CreateDynamicPickup(1318, 23, 152.8679, 1944.9822, 19.7289, 0);//стрелка5
	g_MainPickup[36] = CreateDynamicPickup(1318, 23, 340.5722, 1949.2020, 22.0172, 0);//стрелка3
	g_MainPickup[37] = CreateDynamicPickup(1318, 23, 316.3806, -170.2857, 999.5938, 0);//стрелка4
	g_MainPickup[8] = CreateDynamicPickup(1318, 23, 362.9606, -75.2571, 1001.5078, 0);//
	g_MainPickup[9] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 0);//
	g_MainPickup[10] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 1);//
	g_MainPickup[11] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 2);//
	g_MainPickup[12] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 3);//
	g_MainPickup[13] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 4);//
	g_MainPickup[14] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 10);//
	g_MainPickup[15] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 11);//
	g_MainPickup[16] = CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 12);//
	g_MainPickup[17] = CreateDynamicPickup(1318, 23, 372.3208, -133.5208, 1001.4922, 0);//
	g_MainPickup[27] = CreateDynamicPickup(1318, 23, 372.3208, -133.5208, 1001.4922, 3);//
	g_MainPickup[18] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 0);//
	g_MainPickup[20] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 2);//
	g_MainPickup[21] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 3);//
	g_MainPickup[23] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 5);//
	g_MainPickup[22] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 4);//
	g_MainPickup[24] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 7);//
	g_MainPickup[25] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 6);//
	g_MainPickup[26] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 8);//
	g_MainPickup[28] = CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 13);//
	g_MainPickup[19] = CreateDynamicPickup(1318, 23, 377.0486, -193.3056, 1000.6328, 0);//
	g_MainPickup[1] = CreateDynamicPickup(1318, 23, -794.9402, 489.2831, 1376.1953, 0);//
	g_MainPickup[29] = CreateDynamicPickup(1318, 23, 502.0838, -67.5646, 998.7578, 0);//
	g_MainPickup[30] = CreateDynamicPickup(1318, 23, 502.0838, -67.5646, 998.7578, 1);//
	g_MainPickup[31] = CreateDynamicPickup(1318, 23, 502.0838, -67.5646, 998.7578, 2);//
	g_MainPickup[2] = CreateDynamicPickup(1318, 23, -2636.7566, 1402.4591, 906.4609, 0);//
	g_MainPickup[32] = CreateDynamicPickup(1318, 23, 1204.9016, -13.5486, 1000.9219, 0);//
	g_MainPickup[33] = CreateDynamicPickup(1318, 23, 1204.9016, -13.5486, 1000.9219, 1);//
	g_MainPickup[34] = CreateDynamicPickup(1318, 23, 1204.9016, -13.5486, 1000.9219, 2);//
	//g_MainPickup[3] = CreateDynamicPickup(219, 23, 1126.7869, -12.1695, 1002.0859, 0);
	g_FittingRoomPickup = CreateDynamicPickup(1275, 23, 2300.6299, -1660.7104, -96.9041, 0);//
	g_DutyPickup[0] = CreateDynamicPickup(1275, 23, -1349.5819, 492.6571, 11.1953, 0);// У армии СФ
	g_DutyPickup[1] = CreateDynamicPickup(1275, 23, 240.0656, 1858.4991, 14.0840, 0);// У армии lv
	g_DutyPickup[2] = CreateDynamicPickup(1275, 23, -2031.3519, -114.7192, 1035.1719, 1);// У инструкторов
	g_DutyPickup[3] = CreateDynamicPickup(1275, 23, 359.9497, 173.2315, 1025.7891, 0);// У мэрии
	g_DutyPickup[4] = CreateDynamicPickup(1275, 23, 2399.4583, -1641.5941, 858.9138, 1);// У медиков
	g_DutyPickup[5] = CreateDynamicPickup(1275, 23, 999.4493, 1003.6284, 1999.7999, 1);// У NEWS
	g_DutyPickup[6] = CreateDynamicPickup(1275, 23, 253.2835, 76.7777, 1003.6406, 0);// LSPD
	g_DutyPickup[7] = CreateDynamicPickup(1275, 23, 327.2285, 307.3149, 999.1484, 0);// FBI
	//g_DutyPickup[6] = CreateDynamicPickup(1275, 23, 999.4493, 1003.6284, 1999.7999, 0);// У lns
	//g_DutyPickup[7] = CreateDynamicPickup(1275, 23, 999.4493, 1003.6284, 1999.7999, 2);// У lvn
	g_GymPickup[0] = CreateDynamicPickup(1318, 23, 2229.7566, -1721.5988, 13.5646, 0);//спортзал ЛС
	g_GymPickup[1] = CreateDynamicPickup(1318, 23, 772.4290, -5.0806, 1000.7289, 0);//gym
	g_GymPickup[2] = CreateDynamicPickup(1318, 23, -2270.6479, -155.9485, 35.3203, 0);//gym зал в сф
	g_GymPickup[3] = CreateDynamicPickup(1318, 23, 2329.1440, -1667.3171, -96.9041, 0);//gym зал в сф
	g_MainPickup[42] = CreateDynamicPickup(1239, 2, 2226.1624, -2214.5242, 13.2982, 0);// Информация о работе грузчика
	//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Армия: Авиа ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
	g_ArmySfMaterialsPickup[0] = CreateDynamicPickup(1239, 2, -1297.3777, 505.1444, 11.1953, 0);
	g_ArmySfMaterialsPickup[1] = CreateDynamicPickup(1239, 2, -1405.5594, 502.5779, 11.1953, 0);
	g_ArmySfMaterialsPickup[2] = CreateDynamicPickup(1239, 2, -1336.0455, 500.4789, 11.3047, 0);
	g_MiscPickup[7] = CreateDynamicPickup(1275, 23, 2137.9661, -2282.2017, 20.6719, -1);
	g_MiscPickup[5] = CreateDynamicPickup(1275, 2, 756.2382, 5.7520, 1000.6987, 0);// Раздевалка в спорт зале
	g_MiscPickup[6] = CreateDynamicPickup(1274, 23, 2127.5701, -2275.1938, 20.6719, -1);
	g_ArmyGunPickup[1] = CreateDynamicPickup(353, 23, -1341.7183, 491.6123, 11.1953, 0);//Оружие Армии
	g_ArmyGunPickup[0] = CreateDynamicPickup(353, 23, 245.6338, 1859.2839, 14.0840, 0);//Оружие Армии
	g_SkinShopPickup[0] = CreateDynamicPickup(1275, 23, 206.0302, -3.5463, 1001.2109, 0);//скиншоп
	g_SkinShopPickup[1] = CreateDynamicPickup(1275, 23, 205.9253, -12.9991, 1001.2178, 0);//скиншо
	g_SkinShopPickup[2] = CreateDynamicPickup(1275, 23, 217.5722, -97.7502, 1005.2578, 0);//Binco
	g_MainPickup[0] = CreateDynamicPickup(19132, 23, 493.4969, -24.9614, 1000.6719, 0);//
	g_MainPickup[5] = CreateDynamicPickup(1318, 23, 1064.4880, 2140.3977, 10.8203, 0);//
	g_MainPickup[6] = CreateDynamicPickup(1318, 23, 1064.4880, 2140.3977, 10.8203, 1);//
	g_MainPickup[7] = CreateDynamicPickup(1318, 23, 1064.4880, 2140.3977, 10.8203, 2);//

	CreateDynamicPickup(1239, 23, 2768.8652,-2456.3130,13.6432);
	CreateDynamicPickup(1239, 23,-1731.2516,118.7760,3.5547); // //Порт SF
	CreateDynamicPickup(1239, 23,-1046.8665,-670.7180,32.3516); // //Нефтезавод 2
	CreateDynamicPickup(1239, 23,256.3357,1414.8756,10.7075);// //Нефтезавод 1
	CreateDynamicPickup(1239, 23,608.5959,847.8583,-43.1546); // //Склад угля 1
	CreateDynamicPickup(1239, 23,-1873.5098,-1720.3622,21.7500); // //Склад угля 2
	CreateDynamicPickup(1239, 23,-449.1434,-65.1681,59.4134); // //Лесопилка 1
	CreateDynamicPickup(1239, 23,-1979.3334,-2435.7168,30.6250);// //Лесопилка 2
	printf("- Пикапы созданы");
	return true;
}
