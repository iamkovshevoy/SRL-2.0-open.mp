/*
	SRL - faction/police
	Полиция и ФБР
*/
#if defined _srl_faction_police_included
	#endinput
#endif
#define _srl_faction_police_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_Shield[MAX_PLAYERS],
	s_TazerFloodDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_Shield[playerid] = false;
	s_TazerFloodDelay[playerid] = 0;
	return 1;
}

/*ШЛАГБАУМЫ*/
forward CloseArmyLvBarrier();
forward CloseLicenseBarrier();
forward CloseLspdBarrier();
forward CloseLoaderBarrier();

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_FbiPickup[3]) //Пикап в складе
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-309.4986,1537.4639,75.5625);
		SetPlayerFacingAngle(playerid, 132.0082);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_FbiPickup[2]) //Пикап у склада
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,316.3837,-167.8547,999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 7);
		return true;
	}
	else if(pickupid == g_FbiPickup[1]) //fbi вЫход
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid,-328.9247,1533.6267,75.3570);
		SetPlayerFacingAngle(playerid, 180.5518);
		return true;
	}
	else if(pickupid == g_FbiPickup[0]) //fbi вход
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid,322.1685,304.5911,999.1484);
		SetPlayerFacingAngle(playerid, 6.1412);
		return true;
	}
	else if(pickupid == g_LspdPickup[0]) //LSPDPIC вход в городе
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,246.6428,65.8026,1003.6406);
		SetPlayerFacingAngle(playerid, 2.2168);
		return true;
	}
	else if(pickupid == g_LspdPickup[1])///LSPDPIC выход в городе
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1552.8159,-1675.4498,16.1953);
		SetPlayerFacingAngle(playerid, 91.8310);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_LspdPickup[4])//LSPDPIC вых из гаража
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1528.010864,-1678.141723,5.890625);
		SetPlayerFacingAngle(playerid, 259.617370);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_LspdPickup[2])//LSPDPIC вход на склад
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,316.3837,-167.8547,999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 5);
		return true;
	}
	else if(pickupid == g_SfpdPickup[3])//Вход в гараж гаража в sfpd
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,316.3837,-167.8547,999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 1);
		return true;
	}
	else if(pickupid == g_SfpdPickup[0])//
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1606.4532,674.2636,-5.2422);
		SetPlayerFacingAngle(playerid, 357.2527);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_SfpdPickup[2])//
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,10);
		SetPlayerPosAC(playerid,246.4572,110.3545,1003.2188);
		SetPlayerFacingAngle(playerid, 0.3340);
		return true;
	}
	else if(pickupid == g_SfpdPickup[1])//
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,-1590.8289,716.0479,-5.2422);
		SetPlayerFacingAngle(playerid, 269.9364);
		return true;
	}
	else if(pickupid == g_LspdPickup[5])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,6);
		SetPlayerPosAC(playerid,246.5438,85.7663,1003.6406);
		SetPlayerFacingAngle(playerid, 278.0311);
	}
	else if(pickupid == g_LspdPickup[3])//LSPDPIC выход в гараже
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1568.6962,-1692.2069,5.8906);
		SetPlayerFacingAngle(playerid, 179.238433);
		SetPlayerVirtualWorld(playerid, 0);
		return true;
	}
	else if(pickupid == g_LvpdPickup[0]) //lvpd 1 вход в здание с гаража
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerVirtualWorld(playerid, 122);
		SetPlayerPosAC(playerid,238.5033,141.1578,1003.0234);
		SetPlayerFacingAngle(playerid, 359.1617);
		return true;
	}
	else if(pickupid == g_LvpdPickup[1])//lvpd 2 вход в гараж..
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,2293.8032,2451.1313,10.8203);
		SetPlayerFacingAngle(playerid,88.4734);
		return true;
	}
	else if(pickupid == g_LvpdPickup[2]) //lvpd 3 в здание
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerVirtualWorld(playerid, 122);
		SetPlayerPosAC(playerid,288.7445,169.2445,1007.1719);
		SetPlayerFacingAngle(playerid, 9.7598);
		return true;
	}
	else if(pickupid == g_LvpdPickup[3])//lvpd  4 на улицу
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,2340.1965,2455.9792,14.9688);
		SetPlayerFacingAngle(playerid, 178.3347);
		return true;
	}
	else if(pickupid == g_LvpdPickup[4])//lvpd 5 оружие вход
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете войти. На вас надеты наручники.");
		Dialog_Show(playerid, Dialog:EnterBuildingA);
		return true;
	}
	else if(pickupid == g_LvpdPickup[5])//lvpd 6 оружие выход
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid,2293.3225,2468.6162,10.8203);
		SetPlayerFacingAngle(playerid, 93.6957);
		return true;
	}
	else if(pickupid == g_LvpdPickup[6]) return Dialog_Show(playerid, Dialog:EnterBuildingB);
	else if(pickupid == g_PoliceGunPickup[0])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_FBI) return SendClientMessage(playerid, CGRADD,"Вы не агент ФБР.");
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		if(g_GunTakeDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");
		if(g_MaterialsStorage[4] < 250) return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		GivePlayerWeaponAC(playerid, 23, 50);
		GivePlayerWeaponAC(playerid, 41, 100);
		GivePlayerWeaponAC(playerid, 29, 100);
		GivePlayerWeaponAC(playerid, 17, 2);
		SetPlayerArmourAC(playerid, 100);
		g_MaterialsStorage[4] -= 250;
		SendClientMessage(playerid, CBLUEE,"Вы взяли со склада FBI:");
		SendClientMessage(playerid, 0xFFBD9DAA,"- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- MP5: 100 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Дымовые гранаты: 2 ш.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Газовый балончик: 100 мл.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Бронижелет");
		g_GunTakeDelay[playerid] = gettime() + 300;
		SetPlayerHealthAC(playerid, 100.0);
		return true;
	}
	else if(pickupid == g_PoliceGunPickup[1])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_LSPD) return SendClientMessage(playerid, CGRADD, "Вы не состоите в LSPD.");
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		if(g_GunTakeDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");
		if(g_MaterialsStorage[1] < 250) return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerArmourAC(playerid, 100);
		g_MaterialsStorage[1] -= 250;
		g_WeaponCheckDelay[playerid] = 7;
		SendClientMessage(playerid, CBLUEE,"Вы взяли со склада LSPD:");
		SendClientMessage(playerid, 0xFFBD9DAA,"- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Дубинка");
		g_GunTakeDelay[playerid] = gettime() + 300;
		SetPlayerHealthAC(playerid, 100.0);
		return true;
	}
	else if(pickupid == g_PoliceGunPickup[3])
	{
		if( g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_LVPD) return SendClientMessage(playerid, CGRADD, "Вы не состоите в LVPD.");
		if(g_GunTakeDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");
		if(g_MaterialsStorage[3] < 250) return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerArmourAC(playerid, 100);
		g_MaterialsStorage[3] -= 250;
		g_WeaponCheckDelay[playerid] = 7;
		SendClientMessage(playerid, CBLUEE,"Вы взяли со склада LVPD:");
		SendClientMessage(playerid, 0xFFBD9DAA,"- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Дубинка");
		g_GunTakeDelay[playerid] = gettime() + 300;
		SetPlayerHealthAC(playerid, 100.0);
		return true;
	}
	else if(pickupid == g_PoliceGunPickup[2])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SFPD) return SendClientMessage(playerid, CGRADD,"Вы не cостоите в SFPD");
		if(g_GunTakeDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");
		if(g_MaterialsStorage[2] < 250) return	SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");
		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerHealthAC(playerid, 100.0);
		g_MaterialsStorage[2] -= 250;
		g_WeaponCheckDelay[playerid] = 7;
		SendClientMessage(playerid, CBLUEE,"Вы взяли со склада SFPD:");
		SendClientMessage(playerid, 0xFFBD9DAA,"- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA,"- Дубинка");
		g_GunTakeDelay[playerid] = gettime() + 300;
		return true;
	}
	else if(pickupid == g_Area69Pickup[1]) //
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,154.4782,1945.3804,19.6958);
		SetPlayerFacingAngle(playerid, 286.4127);
		return true;
	}
	else if(pickupid == g_Area69Pickup[0]) //
	{
		if (!IsPlayerInStateFaction(playerid)) return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,148.4845,1938.3699,19.2030);
		SetPlayerFacingAngle(playerid,185.9596);
		return true;
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(IsPlayerInRangeOfPoint(playerid, 10.0,1544.59997559,-1627.30004883,13.60000038))
	{
		if(IsPlayerInAnyVehicle(playerid) && _:newkeys == 2)
		{
			if(IsPlayerInLawFaction(playerid) || GetPlayerSkin(playerid) == 282)
			{
				MoveDynamicObject(g_Barriers[1], 1544.69995117,-1630.80004883,13.10000038+0.004, 0.004,0.00000000,0.00000000,90.00000000);
				SetTimer ("CloseLspdBarrier", 10000, false);
			}
		}
	}
	else if(IsPlayerInRangeOfPoint(playerid, 8.0,2201.111111,-2249.1999511719,13.1999))
	{
		if(IsPlayerInAnyVehicle(playerid) && _:newkeys == 2)
		{
			MoveDynamicObject(g_Barriers[0], 2198.6000,-2247.0000,13.1999+0.004, 0.004,0.00000000,0.00000000,90.00000000);
			SetTimer ("CloseLoaderBarrier", 10000, false);
		}
	}
	else if(IsPlayerInRangeOfPoint(playerid, 8.0,342.89941406,1796.09960938,18.09999924))
	{
		if(IsPlayerInAnyVehicle(playerid) && _:newkeys == 2)
		{
			MoveDynamicObject(g_Barriers[3],342.89941406,1796.09960938,18.09999924+0.004,0.004,0.0000,8.00000000,33.99267578);
			SetTimer ("CloseArmyLvBarrier", 10000, false);
		}
	}
	else if(IsPlayerInRangeOfPoint(playerid, 8.0,-2074.8999023438,-92.199996948242,34.20000076))
	{
		if(IsPlayerInAnyVehicle(playerid) && _:newkeys == 2)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 426)
			{
				MoveDynamicObject(g_Barriers[2], -2074.9294921875,-87.803686523438,35+0.004, 0.004,0.00000000,0.00000000,-270.00000000); // Координаты
				SetTimer ("CloseLicenseBarrier", 10000, false);
			}
		}
	}
	if(newkeys & KEY_JUMP && !(oldkeys & KEY_JUMP) && GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CUFFED) { ApplyAnimation(playerid, "GYMNASIUM", "gym_jog_falloff",4.1,false,true,true,false,0); }
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ LVPD машины ] ---------------------------------------------
	if(enteredVehicle >= g_LvpdVehicles[0] && enteredVehicle <= g_LvpdVehicles[18])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LVPD) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в LVPD, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------- [ FBI машины ] ---------------------------------------------
	if(enteredVehicle >= g_FbiVehicles[0] && enteredVehicle <= g_FbiVehicles[13])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не агент FBI, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------- [ LSPD машины ] ---------------------------------------------
	if(enteredVehicle >= g_LspdVehicles[0] && enteredVehicle <= g_LspdVehicles[26])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LSPD || GetPlayerSkin(playerid) == 282) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в Полиции LS, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//----------------------------------------- [ SFPD машины ] ---------------------------------------------
	if(enteredVehicle >= g_SfpdVehicles[0] && enteredVehicle <= g_SfpdVehicles[28])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_SFPD)
		{
			SendClientMessage(playerid, CGRADD, "Вы не состоите в SFPD, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] > 0 &&  !Iter_Contains(PaintballPlayer, playerid))
	{
		if(IsPlayerInPoliceOrFbi(killerid))
		{
			SetPlayerWantedLevel(playerid, 0);
			g_PlayerInfo[playerid][E_PLAYER_JAILED] = 1;
			g_PlayerInfo[playerid][E_PLAYER_WANTED_DEATHS] += 1;
			GivePlayerLawfulness(playerid,-5);
			switch(g_PlayerInfo[killerid][E_PLAYER_FACTION])
			{
				case 1,2: g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 1;
				case 10:  g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 2;
				case 21:  g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 3;
			}
			switch(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE])
			{
				case 1:
					{
						SetPlayerInterior(playerid, 6);
						SetPlayerPosAC(playerid,264.1425,77.4712,1001.0391);
						SetPlayerFacingAngle(playerid, 263.0160);
					}
				case 2:
					{
						SetPlayerInterior(playerid, 10);
						SetPlayerPosAC(playerid,219.5400,109.9767,999.0156);
						SetPlayerFacingAngle(playerid, 1.0000);
					}
				case 3:
					{
						SetPlayerInterior(playerid, 3);
						SetPlayerPosAC(playerid,198.3642,161.8103,1003.0300);
						SetPlayerFacingAngle(playerid, 1.0000);
					}
			}
			switch(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL])
			{
				case 1: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 600;
				case 2: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 1200;
				case 3: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 1800;
				case 4: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 2400;
				case 5: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 3000;
				case 6: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 3600;
				default: g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 3600;
			}
			SendClientMessage(playerid,CWANTED,"Вы посажены в тюрьму на %s минут.",FormatDuration(g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME]));
			SendClientMessage(killerid,CBLUEE,"Вы посадили %s в тюрьму на %s минут.",PLAYER_NAME(playerid),FormatDuration(g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME]));
			g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] =0;
			g_PlayerInfo[killerid][E_PLAYER_PAYCHECK] += 400;
			SendClientMessage(killerid, 0x54BE41AA, "Вы заработали 400$ к своей зарплате");
		}
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	new string[128];
	if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true)
	{
		format(string, sizeof(string), "<< %s попал(а) в тюрьму за выход при аресте >>",PLAYER_NAME(playerid));
		SendPoliceMessage(CWANTED, string);
	}
	return 1;
}

hook OnSpawnForced(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_JAILED])
	{
		case 1:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE])
				{
					case 1: SpawnPlayerAt(playerid, 264.1425,77.4712,1001.0391, 263.0160, 6);
					case 2: SpawnPlayerAt(playerid, 219.5400,109.9767,999.0156, 1.0000, 10);
					case 3: SpawnPlayerAt(playerid, 198.3642,161.8103,1003.0300, 1.0000, 3);
					default: return 1;
				}
				return Y_HOOKS_BREAK_RETURN_0;
			}
		case 4: // Присон
			{
				SetPlayerVirtualWorld(playerid,1);
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid,5508.3706,1244.7594,23.1886);
				return Y_HOOKS_BREAK_RETURN_0;
			}
	}
	return 1;
}

hook OnSpawnPlace(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case F_LSPD: SpawnPlayerAt(playerid, 254.6382,66.4876,1003.6406, 88.2664, 6, 0);
		case F_FBI: SpawnPlayerAt(playerid, 322.4131,316.9056,999.1484, 180.5557, 5);
		case F_SFPD: SpawnPlayerAt(playerid, 246.1956,122.4511,1003.2188, 179.2491, 10);
		case F_LVPD: SpawnPlayerAt(playerid, 211.3636,184.3113,1003.0313, 174.3579, 3, 122);
		default: return 1;
	}
	return Y_HOOKS_BREAK_RETURN_0;
}

hook OnPlayerSecond(playerid)
{
	new suspect = g_PatrolOffer[playerid];
	if(g_OnPatrol[playerid] && IsPlayerConnected(suspect) && g_PatrolAccepted[suspect]) // метка погони
	{
		new Float:x, Float:y, Float:z;
		GetPlayerPos(suspect, x, y, z);
		SetPlayerCP(playerid, x, y, z, 2.5);
	}
	if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] >= 1)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == false && !Iter_Contains(PaintballPlayer, playerid) && g_AfkData[playerid][E_AFK_SECONDS] <= 10)
		{
			SetPlayerChatBubble(playerid, "{FF0000}В розыске!", 0x00D900C8, 11.0, 2000);
		}
		g_WantedTime[playerid] ++;
		if(g_WantedTime[playerid] > 900)
		{
			g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] -=1;
			SendClientMessage(playerid,-1,"Ваш уровень узнаваемости понизился");
			SetPlayerWantedLevel(playerid, g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
			g_WantedTime[playerid] = 0;
		}
	}
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] > 0)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] > 0) { g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME]--; }
		if(g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] <= 0) { ReleaseFromJail(playerid); }
	}
	if(g_Tazed[playerid])
	{
		if(g_CuffedTime[playerid] <= 0)
		{
			SendClientMessage(playerid, CGREEN,"Время тайзера прошло. Вы можете двигаться.");
			TogglePlayerControllable(playerid, true);
			g_Tazed[playerid] = false;
			g_CuffedTime[playerid] = 0;
		}
		else { g_CuffedTime[playerid] --; }
	}
	return 1;
}

// Срок вышел: выход у того участка, где сидел
stock ReleaseFromJail(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] == 1)
	{
		g_TeleportGraceTime[playerid] = 7;
		switch(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE])
		{
			case 1: SpawnPlayerAt(playerid, 1553.4962,-1675.2714,16.1953, 95.0636, 0);
			case 2: SpawnPlayerAt(playerid, -1607.1873,721.3649,12.2721, 2.3026, 0);
			case 3: SpawnPlayerAt(playerid, 2334.8467,2454.9456,14.9688, 115.7874, 0);
		}
	}
	else if(g_PlayerInfo[playerid][E_PLAYER_JAILED] == 4)
	{
		SetPlayerWorldBounds(playerid,20000.0000,-20000.0000,20000.0000,-20000.0000);
		SetPlayerInterior(playerid, 0);
		RespawnPlayer(playerid);
	}
	g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
	g_PlayerInfo[playerid][E_PLAYER_JAILED] = 0;
	SendClientMessage(playerid, CGREEN,"Вы заплатили долг обществу, теперь вы свободны");
	g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 0;
	g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
	SetPlayerWantedLevel(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	GameTextForPlayer(playerid, "~g~Good Luck!", 5000, 1);
	return true;
}

alias:suspect("su")

DialogCreate:TakeDriveLicense(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeDriveLicense, DIALOG_STYLE_INPUT, "{30C3F0}Вод. права:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeDriveLicense(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeDriveLicense);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_DRIVE_LICENSE] == false) return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас водительские права.", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_DRIVE_LICENSE] = false;
	SendClientMessage(playerid, CBLUEE, "Вы забрали водительские права у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s водительские права", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakePilotLicense(playerid)
{
	return Dialog_Open(playerid, Dialog:TakePilotLicense, DIALOG_STYLE_INPUT, "{30C3F0}Лиц. пилота:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakePilotLicense(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakePilotLicense);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId))  return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_FLY_LICENSE] == false) return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас лицензию на полёты", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_FLY_LICENSE] = false;
	SendClientMessage(playerid, CBLUEE, "Вы забрали лицензию на полёты у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s лицензию на полёты", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakeBoatLicense(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeBoatLicense, DIALOG_STYLE_INPUT, "{30C3F0}Лиц. на лодки:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeBoatLicense(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeBoatLicense);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_BOAT_LICENSE] == false) return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас лицензию на лодки.", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_BOAT_LICENSE] = false;
	SendClientMessage(playerid, CBLUEE, "Вы забрали лицензию на лодки у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s лицензию на лодки", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakeDrugs(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeDrugs, DIALOG_STYLE_INPUT, "{30C3F0}Наркотики:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeDrugs(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeDrugs);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId))  return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_DRUGS] <= 0) return SendClientMessage(playerid, CGRADD, "У игрока нет наркотиков.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас все наркотики", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_DRUGS] = 0;
	SendClientMessage(playerid, CBLUEE, "Вы забрали  наркотики у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s наркотики", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakeWeapons(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeWeapons, DIALOG_STYLE_INPUT, "{30C3F0}Оружие:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeWeapons(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeWeapons);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	SendClientMessage(targetId, CBLUEE,"%s забрал у вас оружие", PLAYER_NAME(playerid));
	ResetPlayerWeaponsAC(targetId);
	SendClientMessage(playerid, CBLUEE, "Вы забрали оружие у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s оружие", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakeMaterials(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeMaterials, DIALOG_STYLE_INPUT, "{30C3F0}Материалы:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeMaterials(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeMaterials);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_MATERIALS] <= 0) return SendClientMessage(playerid, CGRADD, "У игрока нет материалов.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас материалы", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_MATERIALS] = 0;
	SendClientMessage(playerid, CBLUEE, "Вы забрали материалы у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s материалы", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogCreate:TakeKeys(playerid)
{
	return Dialog_Open(playerid, Dialog:TakeKeys, DIALOG_STYLE_INPUT, "{30C3F0}Ключи:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать", BUTTON_CANCEL);
}

DialogResponse:TakeKeys(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	if(!response) return true;
	if(!strlen(inputtext))return Dialog_Show(playerid, Dialog:TakeKeys);
	new targetId = strval(inputtext);
	if(!IsPlayerConnected(targetId)) return	SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_LOCKPICKS] == 0) return SendClientMessage(playerid, CGRADD, "У игрока нет ключей.");
	SendClientMessage(targetId, CBLUEE, "%s забрал у вас все ключи.", PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_LOCKPICKS] = 0;
	SendClientMessage(playerid, CBLUEE, "Вы забрали ключи у %s.",PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s забрал(а) у %s все ключи", PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogResponse:TakeFromPlayer(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:	Dialog_Show(playerid, Dialog:TakeDriveLicense);
		case 1:	Dialog_Show(playerid, Dialog:TakePilotLicense);
		case 2:	Dialog_Show(playerid, Dialog:TakeBoatLicense);
		case 3:	Dialog_Show(playerid, Dialog:TakeDrugs);
		case 4:	Dialog_Show(playerid, Dialog:TakeWeapons);
		case 5: Dialog_Show(playerid, Dialog:TakeMaterials);
		case 6: Dialog_Show(playerid, Dialog:TakeKeys);
	}
	return true;
}

CMD:shield(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerInPolice(playerid)) return SendClientMessage(playerid,CGRADD, "Вы не полицейский");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	if(!s_Shield[playerid])
	{
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		format(string, sizeof(string), "%s достал(а) щит", PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		SetPlayerAttachedObject(playerid, 1, 18637, 14, 0.0, 0.0, 0.0, 0.0, 180.0, 180.0);
		s_Shield[playerid] = true;
	}
	else
	{
		format(string, sizeof(string), "%s спрятал(а) щит", PLAYER_NAME(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		RemovePlayerAttachedObject(playerid, 1);
		s_Shield[playerid] = false;
	}
	return true;
}

CMD:take(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInPoliceOrFbi(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не можете использовать данную команду.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
	Dialog_Open(playerid, Dialog:TakeFromPlayer, DIALOG_STYLE_LIST, "{30C3F0}Отобрать:", "- Водительские права\n- Лицензию на полёты\n- Лицензию на лодки\n- Наркотики\n- Оружие\n- Материалы\n- Ключи", BUTTON_OK, BUTTON_CANCEL);
	return true;
}

CMD:suspect(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/su)spect [ID] [преступление]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, "Этот игрок в тюрьме.");
	if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] >= 6) return    SendClientMessage(playerid, CGRADD, "У данного игрока уже 6 уровней розыска.");
	if (IsPlayerInPoliceOrFbi(targetId)) return SendClientMessage(playerid, CGRADD, "Вы не можете давать розыск законникам.");
	if(!strlen(result)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/su)spect [ID] [преступление]");
	if(GetPlayerState(targetId) != PLAYER_STATE_ONFOOT && GetPlayerState(targetId) != PLAYER_STATE_DRIVER && GetPlayerState(targetId) != PLAYER_STATE_PASSENGER) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (IsPlayerInPolice(playerid))
	{
		if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] >=3) return SendClientMessage(playerid, CGRADD, "Вы не можете выдать более 3 звезд розыска.");
	}
	if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] < 6) {   g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] +=3; }
	AddPlayerCrime(targetId, PLAYER_NAME(playerid), result);
	return true;
}

CMD:mdc(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	new vehicleId = GetPlayerVehicleID(playerid);
	if (!IsPoliceCar(vehicleId)) return SendClientMessage(playerid, CGRADD, "Вы не в полицейской машине.");
	if(sscanf(params, "u", targetId)) return  SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mdc [ID]");
	if(!IsPlayerConnected(targetId))    return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	//if (IsPlayerNearPlayer(5.0, playerid, giveplayerid)){} else { SendMe(playerid, CGRADD, "Человек далеко от Вас."); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] == 0) return  SendClientMessage(playerid, CGRADD, "Данный игрок не в розыске");
	SendClientMessage(playerid,CTWHITE,"Компьютер:");
	SendClientMessage(playerid,-1,"Имя: %s", PLAYER_NAME(targetId));
	SendClientMessage(playerid,CGRADD,"Преступление: %s", g_PlayerCrime[targetId][E_CRIME_REASON]);
	SendClientMessage(playerid,CGRADD, "Претендент: %s", g_PlayerCrime[targetId][E_CRIME_VICTIM]);
	SendClientMessage(playerid,CGRADD,"Обвиняемый: %s", PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s заходит в бортовой компьютер",PLAYER_NAME(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:clear(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	new vehicleId = GetPlayerVehicleID(playerid);
	if (!IsPoliceCar(vehicleId)) return SendClientMessage(playerid, CGRADD, "Вы не в полицейской машине.");
	if(sscanf(params, "u", targetId)) return  SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /clear [ID]");
	if(!IsPlayerConnected(targetId))    return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if (IsPlayerNearPlayer(5.0, playerid, targetId)){} else { SendClientMessage(playerid, CGRADD, MSG_TOO_FAR); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] == 0) return  SendClientMessage(playerid, CGRADD, "Данный игрок не в розыске");
	SendClientMessage(playerid, CBLUEE, "Вы сняли уровни розыска у %s", PLAYER_NAME(targetId));
	SendClientMessage(targetId, CBLUEE, "%s снял с вас уровни розыска",PLAYER_NAME(playerid));
	g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] =0;
	SetPlayerWantedLevel(targetId, 0);
	format(string, sizeof(string), "%s зашёл в базу данных",PLAYER_NAME(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:ticket(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	new amount;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	new result[64];
	if(sscanf(params, "uiS()[64]", targetId, amount, result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ticket [ID] [Цена] [Причина]");
	if(amount < 1 || amount > 50000) { SendClientMessage(playerid, CGRADD, "Штраф не должен привышать 50000 и не должен быть меньше 0$"); return true; }
	if(!IsPlayerConnected(targetId))    return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_CASH] < amount) 	return 	SendClientMessage(playerid, CGRADD, "У игрока нет столько денег");
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if(!strlen(result))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ticket [ID] [Цена] [Причина]");
		return true;
	}
	SendClientMessage(playerid, CBLUEE, "Вы выписали штраф в размере $%i %s. Причина: %s",amount, PLAYER_NAME(targetId), (result));
	SendClientMessage(targetId, CBLUEE, "Офицер %s выписал вам штраф в размере $%i. Причина: %s",PLAYER_NAME(playerid), amount, (result));
	SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	g_TicketOffer[targetId] = playerid;
	g_TicketAmount[targetId] = amount;
	g_OfferType[targetId] = 6;
	return true;
}

CMD:arrest(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInPoliceOrFbi(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(IsPlayerInRangeOfPoint(playerid, 15.0, 268.3327, 77.8972, 1001.0391) || IsPlayerInRangeOfPoint(playerid, 15.0, 227.7436, 114.5075, 999.0156) || IsPlayerInRangeOfPoint(playerid, 15.0, 188.7124, 157.6917, 1003.0234)|| IsPlayerInRangeOfPoint(playerid, 15.0, 218.2263, 114.9286, 999.0156) || IsPlayerInRangeOfPoint(playerid, 20.0, 198.1325, 159.5397, 1003.0234))
	{
		new time;
		if(sscanf(params, "i", time)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /arrest [1,2,3,4,5,6]");
		if(time < 1 || time > 6) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 6");
		new suspect = GetClosestPlayer(playerid);
		if(IsPlayerConnected(suspect))
		{
			if(!IsPlayerNearPlayer(4.0, playerid, suspect)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			if(g_PlayerInfo[suspect][E_PLAYER_CUFFED] == true) return  SendClientMessage(playerid, CGRADD, "Человек в наручниках, снемите их.");
			if(g_PlayerInfo[suspect][E_PLAYER_WANTED_LEVEL] < 1) return  SendClientMessage(playerid, CGRADD, "Человек должен иметь хотя бы один уровень розыска.");
			switch(time)
			{
				case 1: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 600; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 200; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 200$ к своей зарплате"); }
				case 2: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 1200; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 400; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 400$ к своей зарплате"); }
				case 3: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 1800; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 600; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 600$ к своей зарплате"); }
				case 4: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 2400; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 800; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 800$ к своей зарплате"); }
				case 5: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 3000; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 1000; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали $1000 к своей зарплате"); }
				case 6: { g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME] = 3600; g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 1200; SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 1200$ к своей зарплате"); }
			}
			switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
			{
				case 1:
					{
						SendClientMessageToAll(CWANTED, "<< Сотрудник полиции LS %s произвёл арест %s >>",PLAYER_NAME(playerid), PLAYER_NAME(suspect));
					}
				case 10:
					{
						SendClientMessageToAll(CWANTED, "<< Сотрудник полиции SF %s произвёл арест %s >>",PLAYER_NAME(playerid), PLAYER_NAME(suspect));
					}
				case 21:
					{
						SendClientMessageToAll(CWANTED, "<< Сотрудник полиции LV %s произвёл арест %s >>",PLAYER_NAME(playerid), PLAYER_NAME(suspect));
					}
				case 2:
					{
						SendClientMessageToAll(CWANTED, "<< Агент ФБР %s произвёл арест %s >>",PLAYER_NAME(playerid), PLAYER_NAME(suspect));
					}
			}
			g_PlayerInfo[suspect][E_PLAYER_JAILED] = 1;
			g_PlayerInfo[suspect][E_PLAYER_LOGIN_NOTICE] = 0;
			g_PlayerInfo[suspect][E_PLAYER_WANTED_LEVEL] =0;
			SendClientMessage(suspect,CBLUE, "Вы были заключены в тюрьму на %i секунд",g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME]);
			SendClientMessage(playerid,CBLUEE, "Вы посадили %s в тюрьму на %i секунд",PLAYER_NAME(suspect),g_PlayerInfo[suspect][E_PLAYER_JAIL_TIME]);
			g_PlayerInfo[suspect][E_PLAYER_ARRESTS] += 1;
			SetPlayerWantedLevel(suspect, 0);
			ResetPlayerWeaponsAC(suspect);
			g_ArmyUniform[suspect] = false;
			if(IsPlayerInRangeOfPoint(playerid, 20.0, 268.3327, 77.8972, 1001.0391))
			{
				SetPlayerInterior(suspect, 6);
				SetPlayerPosAC(suspect,264.1425,77.4712,1001.0391);
				SetPlayerFacingAngle(suspect, 263.0160);
				g_PlayerInfo[suspect][E_PLAYER_JAIL_PLACE] = 1;
			}
			else if(IsPlayerInRangeOfPoint(playerid, 25.0, 218.2263, 114.9286, 999.0156))
			{
				SetPlayerInterior(suspect, 10);
				SetPlayerPosAC(suspect,219.5400,109.9767,999.0156);
				SetPlayerFacingAngle(suspect, 1.0000);
				g_PlayerInfo[suspect][E_PLAYER_JAIL_PLACE] = 2;
			}
			else if(IsPlayerInRangeOfPoint(playerid, 20.0, 198.3940, 157.9389, 1003.0234))
			{
				SetPlayerInterior(suspect, 3);
				SetPlayerPosAC(suspect,198.3642,161.8103,1003.0300);
				SetPlayerFacingAngle(suspect, 1.0000);
				g_PlayerInfo[suspect][E_PLAYER_JAIL_PLACE] = 3;
				return true;
			}
		}
	}
	else return SendClientMessage(playerid, CGRADD, "Вы далеко от тюрьмы.");
	return 1;
}

CMD:frisk(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
	if(sscanf(params, "u", targetId)) return    SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /frisk [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (!IsPlayerNearPlayer(3.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, "Вы не можете обыскать себя."); return true; }
	new text1[20], text2[20];
	if(g_PlayerInfo[targetId][E_PLAYER_DRUGS] > 0) { text1 = "Есть"; } else { text1 = BUTTON_NO; }
	if(g_PlayerInfo[targetId][E_PLAYER_MATERIALS] > 0) { text2 = "Есть"; } else { text2 = BUTTON_NO; }
	SendClientMessage(playerid, CBLUEE, "Вещи %s:", PLAYER_NAME(targetId));
	SendClientMessage(playerid, CTWHITE, "1. Наркотики: %s", text1);
	SendClientMessage(playerid, CTWHITE, "2. Материалы: %s", text2);
	SendClientMessage(playerid, CTWHITE, "3. Ключи: %i", g_PlayerInfo[targetId][E_PLAYER_LOCKPICKS]);
	format(string, sizeof(string), "%s обыскал %s",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SetPlayerSpecialAction(targetId,SPECIAL_ACTION_HANDSUP);
	return true;
}

CMD:wanted(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInPoliceOrFbi(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	new found, line[100];
	static wantedList[2000]; // не в стеке: список бывает длинным
	wantedList[0] = '\0';
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_WANTED_LEVEL] >= 1)
		{
			format(line,sizeof(line),"{FFFFFF}- %s[%i]. Уровень розыска: {F52533}%i{FFFFFF}\n",PLAYER_NAME(i),i,g_PlayerInfo[i][E_PLAYER_WANTED_LEVEL]);
			strcat(wantedList, line);
			found++;
		}
	}
	if(found == 0) strcat(wantedList, "Нет никого в розыске");
	Dialog_Message(playerid, "{30C3F0}Розыскиваются:", wantedList, BUTTON_HIDE);
	return true;
}

CMD:jail(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL]  < 1) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /jail [ID] [минуты]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	SendClientMessage(playerid, CORANGE,"Вы посадили %s в тюрьму", PLAYER_NAME(targetId));
	ResetPlayerWeaponsAC(targetId);
	SetPlayerInterior(targetId, 6);
	SetPlayerPosAC(targetId,264.1425,77.4712,1001.0391);
	SetPlayerFacingAngle(targetId, 263.0160);
	g_PlayerInfo[targetId][E_PLAYER_JAILED] = 1;
	g_PlayerInfo[targetId][E_PLAYER_JAIL_PLACE] = 1;
	g_PlayerInfo[targetId][E_PLAYER_JAIL_TIME] = amount*60;
	SendClientMessage(targetId, CORANGE, "Вы были посажены в тюрьму администратором на %i минут(ы)", amount);
	g_PlayerInfo[targetId][E_PLAYER_IN_HOSPITAL] = false;
	g_HospitalQueue[targetId] = false;
	return true;
}

CMD:escape(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");
	if(g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] <=0) return  SendClientMessage(playerid, CGRADD, "У вас нет ключей от камеры");
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] == 1)
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] >= 1) { g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] -= 1; }
		format(string, sizeof(string), "%s совершил(а) побег из тюрьмы",PLAYER_NAME(playerid));
		SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		SetPlayerInterior(playerid, 0);
		if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 1)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid,1553.4962,-1675.2714,16.1953);//Тюрьма
			SetPlayerFacingAngle(playerid, 95.0636);
		}
		if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 2)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid,-1607.1873,721.3649,12.2721);//Тюрьма
			SetPlayerFacingAngle(playerid, 2.3026);
		}
		if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 3)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid,2334.8467,2454.9456,14.9688);//Тюрьма
			SetPlayerFacingAngle(playerid, 115.7874);
		}
		g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
		g_PlayerInfo[playerid][E_PLAYER_JAILED] = 0;
		g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 0;
		SetPlayerWantedLevel(playerid, 0);
		SetPlayerVirtualWorld(playerid,0);
		g_Tazed[playerid] = false;
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION_NONE);
		if(IsPlayerAttachedObjectSlotUsed(playerid,0)) RemovePlayerAttachedObject(targetId,0);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,SYNC_ALL);
		SendClientMessage(playerid, CYELLOW, "Вы совершили побег из тюрьмы.");
		if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] < 6) { g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] += 1; }
		AddPlayerCrime(playerid, "Неизвестный", "Побег из тюрьмы");
		return true;
	}
	else
	{
		if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] != true) return  SendClientMessage(playerid, CGRADD, "Вы не в наручниках.");
		{
			if(g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] >= 1) { g_PlayerInfo[playerid][E_PLAYER_LOCKPICKS] -= 1; }
			TogglePlayerControllable(playerid, true);
			g_Tazed[playerid] = false;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION_NONE);
			g_PlayerInfo[playerid][E_PLAYER_CUFFED] = false;
			if(IsPlayerAttachedObjectSlotUsed(playerid,0)) RemovePlayerAttachedObject(targetId,0);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,SYNC_ALL);
			format(string, sizeof(string), "%s снял(а) c себя наручники",PLAYER_NAME(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		}
	}
	return true;
}

CMD:givecopkeys(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPolice(playerid)) return SendClientMessage(playerid,CGRADD, "Вы не полицейский");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(sscanf(params, "u", targetId)) return 	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /givecopkeys [ID]");
	if(GetPlayerState(targetId) == PLAYER_STATE_SPECTATING && g_SpectateID[targetId] != INVALID_PLAYER_ID) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_LOCKPICKS] >= 5) return SendClientMessage(playerid, CGRADD, "Вы не можете выдать больше ключей данному игроку");
	g_PlayerInfo[targetId][E_PLAYER_LOCKPICKS] +=1;
	SendClientMessage(targetId, CBLUEE, "%s выдал(а) Вам ключи",PLAYER_NAME(playerid));
	format(string, sizeof(string), "Офицер %s выдал ключи %s'у",PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:ftazer(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerConnected(playerid)) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_FBI) return SendClientMessage(playerid, CGRADD, "Вы не агент ФБР");
	if(s_TazerFloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, "Перезарядка еще не прошла.");
	if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
	new officerName[MAX_PLAYER_NAME];
	GetPlayerName(playerid,officerName,sizeof(officerName));
	new option[128];
	if(sscanf(params, "s[128]", option)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /ftazer [1/2/3]");
	if(strcmp(option,"1", true) == 0)
	{
		format(string, sizeof(string), "Агент ФБР %s оглушил всех на 15 секунд", officerName);
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		new Float:x,Float:y,Float:z;
		GetPlayerPos(playerid,x,y,z);
		foreach (new i : Player)
		{
			if(IsPlayerInRangeOfPoint(i,20,x,y,z) && i != playerid)
			{
				if(g_PlayerInfo[i][E_PLAYER_FACTION] != F_FBI && g_PlayerInfo[i][E_PLAYER_ADMIN_LEVEL] ==0)
				{
					TogglePlayerControllable(i,false);
					SendClientMessage(i,-1,"Вы были оглушены электрошокером на 15 секунд");
					SetPlayerSpecialAction(i,SPECIAL_ACTION_HANDSUP);
					g_Tazed[i] = true;
					g_CuffedTime[i] = 15;
				}
			}
		}
	}
	if(strcmp(option,"2", true) == 0)
	{
		format(string, sizeof(string), "Агент ФБР %s оглушил всех полицейских на 15 секунд", officerName);
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		new Float:x,Float:y,Float:z;
		GetPlayerPos(playerid,x,y,z);
		foreach (new i : Player)
		{
			if(IsPlayerInRangeOfPoint(i,20,x,y,z) && i != playerid)
			{
				if(IsPlayerInPoliceOrFbi(i))
				{
					if(g_PlayerInfo[i][E_PLAYER_FACTION] !=F_FBI && g_PlayerInfo[i][E_PLAYER_ADMIN_LEVEL] ==0)
					{
						TogglePlayerControllable(i,false);
						SendClientMessage(i,-1,"Вы были оглушены электрошокером на 15 секунд");
						SetPlayerSpecialAction(i,SPECIAL_ACTION_HANDSUP);
						g_Tazed[i] = true;
						g_CuffedTime[i] = 15;
					}
				}
			}
		}
	}
	if(strcmp(option,"3", true) == 0)
	{
		format(string, sizeof(string), "Агент ФБР %s оглушил всех гражданских на 15 секунд", officerName);
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		new Float:x,Float:y,Float:z;
		GetPlayerPos(playerid,x,y,z);
		foreach (new i : Player)
		{
			if(IsPlayerInRangeOfPoint(i,20,x,y,z) && i != playerid)
			{
				if(g_PlayerInfo[i][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[i][E_PLAYER_LEADER] == 0 && g_PlayerInfo[i][E_PLAYER_ADMIN_LEVEL] ==0)
				{
					TogglePlayerControllable(i,false);
					SendClientMessage(i,-1,"Вы были оглушены электрошокером на 15 секунд");
					SetPlayerSpecialAction(i,SPECIAL_ACTION_HANDSUP);
					g_Tazed[i] = true;
					g_CuffedTime[i] = 15;
				}
			}
		}
	}
	s_TazerFloodDelay[playerid] = gettime() + 10;
	return 1;
}

CMD:tazer(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(IsPlayerInPoliceOrFbi(playerid) || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_CASINO && g_PlayerInfo[playerid][E_PLAYER_RANK] == 2 || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT && g_PlayerInfo[playerid][E_PLAYER_RANK] == 3 || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT && g_PlayerInfo[playerid][E_PLAYER_RANK] == 4)
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
		if(IsPlayerInAnyVehicle(playerid)) return     SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");
		new suspect = GetClosestPlayer(playerid);
		if(!IsPlayerConnected(suspect)) return true;
		if(g_Tazed[suspect]) return   SendClientMessage(playerid, CGRADD, "Данный игрок уже под действием тайзера");
		if(!IsPlayerNearPlayer(5.0, playerid, suspect)) return SendClientMessage(playerid, CGRADD, "Рядом с вами ни кого нет");
		if(IsPlayerInPoliceOrFbi(suspect)) return SendClientMessage(playerid, CGRADD, "Вы не можете ударить тазером законника");
		if(IsPlayerInAnyVehicle(suspect)) return SendClientMessage(playerid, CGRADD, "Данный игрок в машине");
		SendClientMessage(suspect, CBLUEE, "Вас обездвижил электрошокером %s на 15 секунд.",PLAYER_NAME(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы обездвижили электрошокером %s на 15 секунд.", PLAYER_NAME(suspect));
		format(string, sizeof(string), "%s проводит задержание %s ",PLAYER_NAME(playerid) ,PLAYER_NAME(suspect));
		SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		TogglePlayerControllable(suspect, false);
		SetPlayerSpecialAction(suspect,SPECIAL_ACTION_HANDSUP);
		g_Tazed[suspect] = true;
		g_CuffedTime[suspect] = 15;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}

CMD:cuff(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cuff [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(IsPlayerInPoliceOrFbi(targetId)) return    SendClientMessage(playerid, CGRADD, "Вы не можете надеть наручники на законника");
	if(g_PlayerInfo[targetId][E_PLAYER_CUFFED] == true) return    SendClientMessage(playerid, CGRADD, "Данный игрок уже в наручниках");
	if (!IsPlayerNearPlayer(4.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, "Вы не можете надеть наручники на самого себя.");
	if(g_Tazed[targetId]) return SendClientMessage(playerid, CGRADD, "Игрок под воздействием тайзера. Надеть невозможно");
	SendClientMessage(targetId, CBLUEE, "%s надел на вас наручники.",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы надели наручники на %s.", PLAYER_NAME(targetId));
	format(string, sizeof(string), "%s надел(а) на %s наручники.",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_PlayerInfo[targetId][E_PLAYER_CUFFED] = true;
	SetPlayerSpecialAction(targetId,SPECIAL_ACTION_CUFFED);
	SetPlayerAttachedObject(targetId, 0, 19418, 6, -0.011000, 0.028000, -0.022000, -15.600012, -33.699977, -81.700035, 0.891999, 1.000000, 1.168000);
	return true;
}

CMD:uncuff(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /uncuff [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, "Вы не можете снять наручники с самого себя."); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_CUFFED] != true) return    SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках");
	SendClientMessage(targetId, CBLUEE, "С вас снял наручники %s.",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы сняли наручники с %s.", PLAYER_NAME(targetId));
	TogglePlayerControllable(targetId, true);
	SetPlayerSpecialAction(targetId,SPECIAL_ACTION_NONE);
	if(IsPlayerAttachedObjectSlotUsed(targetId,0)) RemovePlayerAttachedObject(targetId,0);
	g_PlayerInfo[targetId][E_PLAYER_CUFFED] = false;
	format(string, sizeof(string), "%s снял(а) наручники с %s",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:find(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_FBI) return SendClientMessage(playerid, CGRADD, "Вы не агент ФБР.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(sscanf(params, "u", targetId)) {
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /find [ID]");
		DisablePlayerCP(playerid);
		return true;
	}
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	new Float:x,Float:y,Float:z;
	GetPlayerPos(targetId, x,y,z);
	SetPlayerCP(playerid, x,y,z, 3);
	g_PickupCheckpoint[playerid] = 0;
	return true;
}

CMD:cput(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInPoliceOrFbi(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы не представитель закона");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2)  return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	if(GetPlayerState(playerid)!=PLAYER_STATE_DRIVER) return  	SendClientMessage(playerid,CGRADD,"Вы не за рулём.");
	if (!IsPoliceCar(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cput [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_WANTED_LEVEL] <=0) return SendClientMessage(playerid, CGRADD, "Человек не розыскивается.");
	if(IsPlayerInAnyVehicle(targetId)) return SendClientMessage(playerid, CGRADD, "Данный игрок уже в машине.");
	if(g_PlayerInfo[targetId][E_PLAYER_CUFFED] != true) return    SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках");
	if(!IsPlayerNearPlayer(4.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	new randomIndex = 1+random(3);
	PutPlayerInVehicleAC(targetId, GetPlayerVehicleID(playerid), randomIndex);
	SetCameraBehindPlayer(targetId);
	format(string, sizeof(string), "%s затащил(а) подозреваемого %s в машину", PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:patrul(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(!IsPlayerInPolice(playerid))  return SendClientMessage(playerid,CGRADD,"Вы не полицейский.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 6)  return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	if(GetPlayerState(playerid)!=PLAYER_STATE_DRIVER) return  	SendClientMessage(playerid,CGRADD,"Вы не за рулём.");
	if (!IsPoliceCar(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");
	//giveplayerid = GetClosestPlayer(playerid);
	new Float:x,Float:y,Float:z;
	GetPlayerPos(playerid,x,y,z);
	if(g_OnPatrol[playerid])
	{
		format(string, sizeof(string), "%s завершил(а) преследование", PLAYER_NAME(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		SendClientMessage(playerid, CGRADD, "Диспетчер: Преследование завершено.");
		g_OnPatrol[playerid] = false;
		g_PatrolOffer[playerid] = NO_TARGET;
		DisablePlayerCP(playerid);
		return true;
	}
	new suspect = GetClosestPlayer(playerid);
	if(IsPlayerNearPlayer(100.0, playerid, suspect) && suspect != playerid && g_PlayerInfo[suspect][E_PLAYER_WANTED_LEVEL] > 0)
	{
		g_OnPatrol[playerid] = true;
		g_PatrolOffer[playerid] = suspect;
		g_PatrolAccepted[g_PatrolOffer[playerid]] = true;
		new Float: posX, Float:posY, Float:posZ;
		GetPlayerPos(suspect, posX, posY, posZ);
		SetPlayerCP(playerid, posX,posY,posZ,2.5);
		SendClientMessage(playerid, CWANTED, "Диспетчер: Обнаружен преступник: %s, передаю координаты. Начинайте преследование",PLAYER_NAME(suspect));
		format(string, sizeof(string), "%s начал(а) преследование", PLAYER_NAME(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Диспетчер: В вашем районе подозреваемых не обнаружено");
}

CMD:ceject(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(!IsPlayerInPolice(playerid))  return SendClientMessage(playerid,CGRADD,"Вы не полицейский.");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2)  return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	if (!IsPoliceCar(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");
	if(sscanf(params, "u", targetId)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ceject [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_CUFFED] !=true) return   SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках.");
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 1:
			{
				if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1566.7180, -1693.1312, 5.8906)) return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");
				SetPlayerInterior(targetId, 6);
				SetPlayerVirtualWorld(targetId, 0);
				SetPlayerPosAC(targetId,  268.2633,77.2373,1001.0391);
				SetPlayerFacingAngle(targetId, 33.6180);
				DisablePlayerCP(playerid);
			}
		case 10:
			{
				if(!IsPlayerInRangeOfPoint(playerid, 10.0, -1592.5693, 715.8378, -5.2422)) return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");
				SetPlayerInterior(targetId, 10);
				SetPlayerVirtualWorld(targetId, 0);
				SetPlayerPosAC(targetId,  217.6889,119.2955,999.0156);
				SetPlayerFacingAngle(targetId, 187.1476);
				DisablePlayerCP(playerid);
			}
		case 21:
			{
				if(!IsPlayerInRangeOfPoint(playerid, 10.0, 2294.0879, 2451.8726, 10.8203)) return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");
				SetPlayerInterior(targetId, 3);
				SetPlayerVirtualWorld(targetId, 0);
				SetPlayerPosAC(targetId, 237.9339,141.0570,1003.0234);
				SetPlayerFacingAngle(targetId, 359.1617);
				DisablePlayerCP(playerid);
				SetPlayerVirtualWorld(targetId, 122);
			}
	}
	GameTextForPlayer(playerid, "~g~Good work!", 5000, 1);
	SetCameraBehindPlayer(targetId);
	return true;
}

stock IsPlayerInPoliceOrArmy(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LSPD,F_SFPD ,F_ARMY_LV,F_ARMY_SF,F_LVPD: return true;  }
	}
	return false;
}

stock IsPlayerInLawFaction(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LSPD,F_FBI,F_LVPD ,F_SFPD,F_ARMY_LV,F_ARMY_SF,F_GOVERNMENT: return true;  }
	}
	return false;
}

stock IsPlayerInPolice(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LSPD,F_LVPD,F_SFPD: return true;  }
	}
	return false;
}

stock IsPlayerInPoliceOrFbi(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LSPD,F_FBI,F_LVPD,F_SFPD: return true;  }
	}
	return false;
}

stock AddPlayerCrime(playerid, const killerid[], const reason[])
{
	g_PlayerInfo[playerid][E_PLAYER_CRIMES] ++;
	if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] > 6) { g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 6; }
	new senderName[MAX_PLAYER_NAME];
	GetPlayerName(playerid, senderName, sizeof(senderName));
	SendClientMessage(playerid, CWANTED, "Вы совершили преступление - %s. Сообщает: %s.",reason,killerid);
	strmid(g_PlayerCrime[playerid][E_CRIME_VICTIM], killerid, 0, strlen(killerid), 32);
	strmid(g_PlayerCrime[playerid][E_CRIME_REASON], reason, 0, strlen(reason), 100);
	SendClientMessage(playerid, CYELLOW,"Ваш уровень розыска: {FFFFFF}%i", g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
	SetPlayerWantedLevel(playerid, g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL]);
	GivePlayerLawfulness(playerid,-5);
	foreach (new i : Player)
	{
		if(IsPlayerInPoliceOrFbi(i))
		{
			SendClientMessage(i, CWANTED, "Рация: %s объявлен(a) в розыск. Преступление: %s. Сообщает: %s",senderName,reason,killerid);
		}
	}
	return true;
}

stock SendPoliceMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(g_IsLoggedIn[i] == false) continue;
		if(g_PlayerInfo[i][E_PLAYER_FACTION] == F_LSPD  || g_PlayerInfo[i][E_PLAYER_FACTION] == F_LVPD || g_PlayerInfo[i][E_PLAYER_FACTION] == F_SFPD)
		{
			SendClientMessage(i, color, string);
		}
	}
	return true;
}

public CloseArmyLvBarrier() return MoveDynamicObject(g_Barriers[3],342.89941406,1796.09960938,18.09999924-0.004,0.004,0.00000000,90.00000000,33.99267578);

public CloseLicenseBarrier() return MoveDynamicObject(g_Barriers[2],-2074.9294921875,-87.803686523438,35-0.004,0.004,0.00000000,270.00000000,-270.00000000);// Автошкола

public CloseLspdBarrier() return MoveDynamicObject(g_Barriers[1],1544.69995117,-1630.80004883,13.10000038-0.004,0.004,0.00000000,89.00000000,90.00000000);// LSPD

public CloseLoaderBarrier() return MoveDynamicObject(g_Barriers[0], 2198.6000,-2247.0000,13.1999-0.004, 0.004,0.00000000,0.00000000,90.00000000); // Шлагбаум у грузчиков
