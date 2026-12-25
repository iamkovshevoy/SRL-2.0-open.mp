#if defined _srl_faction_police_included
	#endinput
#endif
#define _srl_faction_police_included

#include <YSI_Coding\y_hooks>

forward CloseArmyLvBarrier();
forward CloseLicenseBarrier();
forward CloseLspdBarrier();
forward CloseLoaderBarrier();

static bool:shield[MAX_PLAYERS];
static tazer_flood_delay[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	shield[playerid] = false;
	tazer_flood_delay[playerid] = 0;

	return 1;
}


hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == fbi_pickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -309.4986, 1537.4639, 75.5625);
		SetPlayerFacingAngle(playerid, 132.0082);
		SetPlayerVirtualWorld(playerid, 0);

		return 1;
	}

	else if(pickupid == fbi_pickup[2])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerPosAC(playerid, 316.3837, -167.8547, 999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 7);


		return 1;
	}

	else if(pickupid == fbi_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -328.9247, 1533.6267, 75.3570);
		SetPlayerFacingAngle(playerid, 180.5518);

		return 1;
	}

	else if(pickupid == fbi_pickup[0])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 5);
		SetPlayerPosAC(playerid, 322.1685, 304.5911, 999.1484);
		SetPlayerFacingAngle(playerid, 6.1412);


		return 1;
	}

	else if(pickupid == lspd_pickup[0])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerPosAC(playerid, 246.6428, 65.8026, 1003.6406);
		SetPlayerFacingAngle(playerid, 2.2168);


		return 1;
	}

	else if(pickupid == lspd_pickup[1])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1552.8159, -1675.4498, 16.1953);
		SetPlayerFacingAngle(playerid, 91.8310);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == lspd_pickup[4])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1528.010864, -1678.141723, 5.890625);
		SetPlayerFacingAngle(playerid, 259.617370);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == lspd_pickup[2])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerPosAC(playerid, 316.3837, -167.8547, 999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 5);


		return 1;
	}

	else if(pickupid == sfpd_pickup[3])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerPosAC(playerid, 316.3837, -167.8547, 999.5938);
		SetPlayerFacingAngle(playerid, 34.3574);
		SetPlayerVirtualWorld(playerid, 1);


		return 1;
	}

	else if(pickupid == sfpd_pickup[0])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -1606.4532, 674.2636, -5.2422);
		SetPlayerFacingAngle(playerid, 357.2527);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == sfpd_pickup[2])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 10);
		SetPlayerPosAC(playerid, 246.4572, 110.3545, 1003.2188);
		SetPlayerFacingAngle(playerid, 0.3340);

		return 1;
	}

	else if(pickupid == sfpd_pickup[1])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, -1590.8289, 716.0479, -5.2422);
		SetPlayerFacingAngle(playerid, 269.9364);


		return 1;
	}

	else if(pickupid == lspd_pickup[5])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 6);
		SetPlayerPosAC(playerid, 246.5438, 85.7663, 1003.6406);
		SetPlayerFacingAngle(playerid, 278.0311);
	}

	else if(pickupid == lspd_pickup[3])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1568.6962, -1692.2069, 5.8906);
		SetPlayerFacingAngle(playerid, 179.238433);
		SetPlayerVirtualWorld(playerid, 0);


		return 1;
	}

	else if(pickupid == lvpd_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerVirtualWorld(playerid, 122);
		SetPlayerPosAC(playerid, 238.5033, 141.1578, 1003.0234);
		SetPlayerFacingAngle(playerid, 359.1617);

		return 1;
	}

	else if(pickupid == lvpd_pickup[1])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 2293.8032, 2451.1313, 10.8203);
		SetPlayerFacingAngle(playerid, 88.4734);


		return 1;
	}

	else if(pickupid == lvpd_pickup[2])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerVirtualWorld(playerid, 122);
		SetPlayerPosAC(playerid, 288.7445, 169.2445, 1007.1719);
		SetPlayerFacingAngle(playerid, 9.7598);


		return 1;
	}

	else if(pickupid == lvpd_pickup[3])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 2340.1965, 2455.9792, 14.9688);
		SetPlayerFacingAngle(playerid, 178.3347);


		return 1;
	}

	else if(pickupid == lvpd_pickup[4])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете войти. На вас надеты наручники.");


		Dialog_Show(playerid, Dialog:EnterBuildingA);


		return 1;
	}

	else if(pickupid == lvpd_pickup[5])
	{
		if(player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, 0xB30000AA, "Вы не можете выйти. На вас надеты наручники.");


		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(playerid, 2293.3225, 2468.6162, 10.8203);
		SetPlayerFacingAngle(playerid, 93.6957);


		return 1;
	}

	else if(pickupid == lvpd_pickup[6])
		return Dialog_Show(playerid, Dialog:EnterBuildingB);

	else if(pickupid == police_gun_pickup[0])
	{
		if(player_info[playerid][pd_faction] != F_FBI)
			return SendClientMessage(playerid, CGRADD, "Вы не агент ФБР.");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		if(materials_storage[4] < 250)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		GivePlayerWeaponAC(playerid, 23, 50);
		GivePlayerWeaponAC(playerid, 41, 100);
		GivePlayerWeaponAC(playerid, 29, 100);
		GivePlayerWeaponAC(playerid, 17, 2);
		SetPlayerArmourAC(playerid, 100);


		materials_storage[4] -= 250;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада FBI:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- MP5: 100 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Дымовые гранаты: 2 ш.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Газовый балончик: 100 мл.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");


		gun_take_delay[playerid] = gettime() + 300;


		SetPlayerHealthAC(playerid, 100.0);


		return 1;
	}

	else if(pickupid == police_gun_pickup[1])
	{
		if(player_info[playerid][pd_faction] != F_LSPD)
			return SendClientMessage(playerid, CGRADD, "Вы не состоите в LSPD.");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		if(materials_storage[1] < 250)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerArmourAC(playerid, 100);


		materials_storage[1] -= 250;
		weapon_check_delay[playerid] = 7;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада LSPD:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Дубинка");


		gun_take_delay[playerid] = gettime() + 300;


		SetPlayerHealthAC(playerid, 100.0);


		return 1;
	}

	else if(pickupid == police_gun_pickup[3])
	{
		if(player_info[playerid][pd_faction] != F_LVPD)
			return SendClientMessage(playerid, CGRADD, "Вы не состоите в LVPD.");


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		if(materials_storage[3] < 250)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerArmourAC(playerid, 100);


		materials_storage[3] -= 250;
		weapon_check_delay[playerid] = 7;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада LVPD:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Дубинка");


		gun_take_delay[playerid] = gettime() + 300;


		SetPlayerHealthAC(playerid, 100.0);


		return 1;
	}

	else if(pickupid == police_gun_pickup[2])
	{
		if(player_info[playerid][pd_faction] != F_SFPD)
			return SendClientMessage(playerid, CGRADD, "Вы не cостоите в SFPD");


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		if(materials_storage[2] < 250)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		GivePlayerWeaponAC(playerid, 3, 1);
		GivePlayerWeaponAC(playerid, 23, 100);
		GivePlayerWeaponAC(playerid, 29, 150);
		SetPlayerHealthAC(playerid, 100.0);


		materials_storage[2] -= 250;
		weapon_check_delay[playerid] = 7;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада SFPD:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- SDPistol: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- MP5: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Дубинка");


		gun_take_delay[playerid] = gettime() + 300;


		return 1;
	}

	else if(pickupid == area69_pickup[1])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 154.4782, 1945.3804, 19.6958);
		SetPlayerFacingAngle(playerid, 286.4127);


		return 1;
	}

	else if(pickupid == area69_pickup[0])
	{
		if(!IsPlayerInStateFaction(playerid))
			return SendClientMessage(playerid, 0xB30000AA, MSG_NO_PASS);


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 148.4845, 1938.3699, 19.2030);
		SetPlayerFacingAngle(playerid, 185.9596);


		return 1;
	}

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(IsPlayerInRangeOfPoint(playerid, 10.0, 1544.59997559, -1627.30004883, 13.60000038))
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(_:newkeys == 2)
			{
				if(IsPlayerInLawFaction(playerid) || GetPlayerSkin(playerid) == 282)
				{
					MoveDynamicObject(
						barriers[1],
						1544.69995117,
						-1630.80004883,
						13.10000038 + 0.004,
						0.004,
						0.00000000,
						0.00000000,
						90.00000000
					);
					SetTimer("CloseLspdBarrier", 10000, false);
				}
			}
		}
	}

	else if(IsPlayerInRangeOfPoint(playerid, 8.0, 2201.111111, -2249.1999511719, 13.1999))
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(_:newkeys == 2)
			{
				MoveDynamicObject(
					barriers[0],
					2198.6000,
					-2247.0000,
					13.1999 + 0.004,
					0.004,
					0.00000000,
					0.00000000,
					90.00000000
				);
				SetTimer("CloseLoaderBarrier", 10000, false);
			}
		}
	}

	else if(IsPlayerInRangeOfPoint(playerid, 8.0, 342.89941406, 1796.09960938, 18.09999924))
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(_:newkeys == 2)
			{
				MoveDynamicObject(
					barriers[3],
					342.89941406,
					1796.09960938,
					18.09999924 + 0.004,
					0.004,
					0.0000,
					8.00000000,
					33.99267578
				);
				SetTimer("CloseArmyLvBarrier", 10000, false);
			}
		}
	}

	else if(IsPlayerInRangeOfPoint(playerid, 8.0, -2074.8999023438, -92.199996948242, 34.20000076))
	{
		if(IsPlayerInAnyVehicle(playerid))
		{
			if(_:newkeys == 2)
			{
				if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 426)
				{
					MoveDynamicObject(
						barriers[2],
						-2074.9294921875,
						-87.803686523438,
						35 + 0.004,
						0.004,
						0.00000000,
						0.00000000,
						-270.00000000
					);
					SetTimer("CloseLicenseBarrier", 10000, false);
				}
			}
		}
	}


	if(newkeys & KEY_JUMP)
	{
		if(!(oldkeys & KEY_JUMP))
		{
			if(GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_CUFFED)
				ApplyAnimation(playerid, "GYMNASIUM", "gym_jog_falloff", 4.1, false, true, true, false, 0);
		}
	}


	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= lvpd_vehicles[0])
	{
		if(entered_vehicle <= lvpd_vehicles[18])
		{
			if(player_info[playerid][pd_faction] == F_LVPD)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в LVPD, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= fbi_vehicles[0])
	{
		if(entered_vehicle <= fbi_vehicles[13])
		{
			if(player_info[playerid][pd_faction] == F_FBI)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не агент FBI, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= lspd_vehicles[0])
	{
		if(entered_vehicle <= lspd_vehicles[26])
		{
			if(player_info[playerid][pd_faction] == F_LSPD || GetPlayerSkin(playerid) == 282)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в Полиции LS, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= sfpd_vehicles[0])
	{
		if(entered_vehicle <= sfpd_vehicles[28])
		{
			if(player_info[playerid][pd_faction] != F_SFPD)
			{
				SendClientMessage(playerid, CGRADD, "Вы не состоите в SFPD, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(player_info[playerid][pd_wanted_level] > 0)
	{
		if(!Iter_Contains(PaintballPlayer, playerid))
		{
			if(IsPlayerInPoliceOrFbi(killerid))
			{
				SetPlayerWantedLevel(playerid, 0);


				player_info[playerid][pd_jailed] = 1;
				player_info[playerid][pd_wanted_deaths] += 1;


				GivePlayerLawfulness(playerid, -5);


				switch(player_info[killerid][pd_faction])
				{
					case 1, 2:
						player_info[playerid][pd_jail_place] = 1;

					case 10:
						player_info[playerid][pd_jail_place] = 2;

					case 21:
						player_info[playerid][pd_jail_place] = 3;
				}


				switch(player_info[playerid][pd_jail_place])
				{
					case 1:
					{
						SetPlayerInterior(playerid, 6);
						SetPlayerPosAC(playerid, 264.1425, 77.4712, 1001.0391);
						SetPlayerFacingAngle(playerid, 263.0160);
					}

					case 2:
					{
						SetPlayerInterior(playerid, 10);
						SetPlayerPosAC(playerid, 219.5400, 109.9767, 999.0156);
						SetPlayerFacingAngle(playerid, 1.0000);
					}

					case 3:
					{
						SetPlayerInterior(playerid, 3);
						SetPlayerPosAC(playerid, 198.3642, 161.8103, 1003.0300);
						SetPlayerFacingAngle(playerid, 1.0000);
					}
				}


				switch(player_info[playerid][pd_wanted_level])
				{
					case 1:
						player_info[playerid][pd_jail_time] = 600;

					case 2:
						player_info[playerid][pd_jail_time] = 1200;

					case 3:
						player_info[playerid][pd_jail_time] = 1800;

					case 4:
						player_info[playerid][pd_jail_time] = 2400;

					case 5:
						player_info[playerid][pd_jail_time] = 3000;

					case 6:
						player_info[playerid][pd_jail_time] = 3600;

					default:
						player_info[playerid][pd_jail_time] = 3600;
				}


				SendClientMessage(
					playerid,
					CWANTED,
					"Вы посажены в тюрьму на %s минут.",
					FormatDuration(player_info[playerid][pd_jail_time])
				);
				SendClientMessage(
					killerid,
					CBLUEE,
					"Вы посадили %s в тюрьму на %s минут.",
					PlayerName(playerid),
					FormatDuration(player_info[playerid][pd_jail_time])
				);


				player_info[playerid][pd_wanted_level] = 0;
				player_info[killerid][pd_paycheck] += 400;


				SendClientMessage(killerid, 0x54BE41AA, "Вы заработали 400$ к своей зарплате");
			}
		}
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	new string[128];

	if(player_info[playerid][pd_cuffed])
	{
		format(string, sizeof string, "<< %s попал(а) в тюрьму за выход при аресте >>", PlayerName(playerid));
		SendPoliceMessage(CWANTED, string);
	}

	return 1;
}


hook OnSpawnForced(playerid)
{
	switch(player_info[playerid][pd_jailed])
	{
		case 1:
		{
			switch(player_info[playerid][pd_jail_place])
			{
				case 1:
					SpawnPlayerAt(playerid, 264.1425, 77.4712, 1001.0391, 263.0160, 6);

				case 2:
					SpawnPlayerAt(playerid, 219.5400, 109.9767, 999.0156, 1.0000, 10);

				case 3:
					SpawnPlayerAt(playerid, 198.3642, 161.8103, 1003.0300, 1.0000, 3);

				default:
					return 1;
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}

		case 4:
		{
			SetPlayerVirtualWorld(playerid, 1);
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid, 5508.3706, 1244.7594, 23.1886);

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}


hook OnSpawnPlace(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case F_LSPD:
			SpawnPlayerAt(playerid, 254.6382, 66.4876, 1003.6406, 88.2664, 6, 0);

		case F_FBI:
			SpawnPlayerAt(playerid, 322.4131, 316.9056, 999.1484, 180.5557, 5);

		case F_SFPD:
			SpawnPlayerAt(playerid, 246.1956, 122.4511, 1003.2188, 179.2491, 10);

		case F_LVPD:
			SpawnPlayerAt(playerid, 211.3636, 184.3113, 1003.0313, 174.3579, 3, 122);

		default:
			return 1;
	}

	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerSecond(playerid)
{
	new suspect = patrol_offer[playerid];

	if(on_patrol[playerid])
	{
		if(IsPlayerConnected(suspect))
		{
			if(patrol_accepted[suspect])
			{
				new
					Float:x,
					Float:y,
					Float:z;

				GetPlayerPos(suspect, x, y, z);
				SetPlayerCP(playerid, x, y, z, 2.5);
			}
		}
	}


	if(player_info[playerid][pd_wanted_level] >= 1)
	{
		if(!player_info[playerid][pd_muted])
		{
			if(!Iter_Contains(PaintballPlayer, playerid))
			{
				if(afk_data[playerid][ad_seconds] <= 10)
					SetPlayerChatBubble(playerid, "{FF0000}В розыске!", 0x00D900C8, 11.0, 2000);
			}
		}


		wanted_time[playerid]++;

		if(wanted_time[playerid] > 900)
		{
			player_info[playerid][pd_wanted_level] -= 1;


			SendClientMessage(playerid, -1, "Ваш уровень узнаваемости понизился");
			SetPlayerWantedLevel(playerid, player_info[playerid][pd_wanted_level]);


			wanted_time[playerid] = 0;
		}
	}


	if(player_info[playerid][pd_jailed] > 0)
	{
		if(player_info[playerid][pd_jail_time] > 0)
			player_info[playerid][pd_jail_time]--;


		if(player_info[playerid][pd_jail_time] <= 0)
			ReleaseFromJail(playerid);
	}


	if(tazed[playerid])
	{
		if(cuffed_time[playerid] <= 0)
		{
			SendClientMessage(playerid, CGREEN, "Время тайзера прошло. Вы можете двигаться.");
			TogglePlayerControllable(playerid, true);


			tazed[playerid] = false;
			cuffed_time[playerid] = 0;
		}
		else
			cuffed_time[playerid]--;
	}


	return 1;
}


public CloseArmyLvBarrier()
{
	return MoveDynamicObject(
		barriers[3],
		342.89941406,
		1796.09960938,
		18.09999924 - 0.004,
		0.004,
		0.00000000,
		90.00000000,
		33.99267578
	);
}


public CloseLicenseBarrier()
{
	return MoveDynamicObject(
		barriers[2],
		-2074.9294921875,
		-87.803686523438,
		35 - 0.004,
		0.004,
		0.00000000,
		270.00000000,
		-270.00000000
	);
}


public CloseLspdBarrier()
{
	return MoveDynamicObject(
		barriers[1],
		1544.69995117,
		-1630.80004883,
		13.10000038 - 0.004,
		0.004,
		0.00000000,
		89.00000000,
		90.00000000
	);
}


public CloseLoaderBarrier()
{
	return MoveDynamicObject(
		barriers[0],
		2198.6000,
		-2247.0000,
		13.1999 - 0.004,
		0.004,
		0.00000000,
		0.00000000,
		90.00000000
	);
}



stock ReleaseFromJail(playerid)
{
	if(player_info[playerid][pd_jailed] == 1)
	{
		teleport_grace_time[playerid] = 7;


		switch(player_info[playerid][pd_jail_place])
		{
			case 1:
				SpawnPlayerAt(playerid, 1553.4962, -1675.2714, 16.1953, 95.0636, 0);

			case 2:
				SpawnPlayerAt(playerid, -1607.1873, 721.3649, 12.2721, 2.3026, 0);

			case 3:
				SpawnPlayerAt(playerid, 2334.8467, 2454.9456, 14.9688, 115.7874, 0);
		}
	}

	else if(player_info[playerid][pd_jailed] == 4)
	{
		SetPlayerWorldBounds(playerid, 20000.0000, -20000.0000, 20000.0000, -20000.0000);
		SetPlayerInterior(playerid, 0);
		RespawnPlayer(playerid);
	}


	player_info[playerid][pd_jail_time] = 0;
	player_info[playerid][pd_jailed] = 0;


	SendClientMessage(playerid, CGREEN, "Вы заплатили долг обществу, теперь вы свободны");


	player_info[playerid][pd_jail_place] = 0;
	player_info[playerid][pd_wanted_level] = 0;


	SetPlayerWantedLevel(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	GameTextForPlayer(playerid, "~g~Good Luck!", 5000, 1);


	return 1;
}


stock IsPlayerInPoliceOrArmy(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_LSPD, F_SFPD, F_ARMY_LV, F_ARMY_SF, F_LVPD:
				return 1;
		}
	}

	return 0;
}


stock IsPlayerInLawFaction(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_LSPD, F_FBI, F_LVPD, F_SFPD, F_ARMY_LV, F_ARMY_SF, F_GOVERNMENT:
				return 1;
		}
	}

	return 0;
}


stock IsPlayerInPolice(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_LSPD, F_LVPD, F_SFPD:
				return 1;
		}
	}

	return 0;
}


stock IsPlayerInPoliceOrFbi(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_LSPD, F_FBI, F_LVPD, F_SFPD:
				return 1;
		}
	}

	return 0;
}


stock AddPlayerCrime(playerid, const killerid[], const reason[])
{
	player_info[playerid][pd_crimes]++;

	if(player_info[playerid][pd_wanted_level] > 6)
		player_info[playerid][pd_wanted_level] = 6;


	new sender_name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, sender_name, sizeof sender_name);
	SendClientMessage(playerid, CWANTED, "Вы совершили преступление - %s. Сообщает: %s.", reason, killerid);
	strmid(player_crime[playerid][cd_victim], killerid, 0, strlen(killerid), 32);
	strmid(player_crime[playerid][cd_reason], reason, 0, strlen(reason), 100);
	SendClientMessage(playerid, CYELLOW, "Ваш уровень розыска: {FFFFFF}%i", player_info[playerid][pd_wanted_level]);
	SetPlayerWantedLevel(playerid, player_info[playerid][pd_wanted_level]);
	GivePlayerLawfulness(playerid, -5);


	foreach(new i : Player)
	{
		if(IsPlayerInPoliceOrFbi(i))
		{
			SendClientMessage(
				i,
				CWANTED,
				"Рация: %s объявлен(a) в розыск. Преступление: %s. Сообщает: %s",
				sender_name,
				reason,
				killerid
			);
		}
	}


	return 1;
}


stock SendPoliceMessage(color, const string[])
{
	foreach(new i : Player)
	{
		if(!is_logged_in[i])
			continue;


		if(player_info[i][pd_faction] == F_LSPD || player_info[i][pd_faction] == F_LVPD || player_info[i][pd_faction] == F_SFPD)
			SendClientMessage(i, color, string);
	}

	return 1;
}



DialogCreate:TakeDriveLicense(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeDriveLicense,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Вод. права:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeDriveLicense(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeDriveLicense);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!player_info[target_id][pd_drive_license])
		return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас водительские права.", PlayerName(playerid));


	player_info[target_id][pd_drive_license] = false;


	SendClientMessage(playerid, CBLUEE, "Вы забрали водительские права у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s водительские права", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakePilotLicense(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakePilotLicense,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Лиц. пилота:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakePilotLicense(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakePilotLicense);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!player_info[target_id][pd_fly_license])
		return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас лицензию на полёты", PlayerName(playerid));


	player_info[target_id][pd_fly_license] = false;


	SendClientMessage(playerid, CBLUEE, "Вы забрали лицензию на полёты у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s лицензию на полёты", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakeBoatLicense(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeBoatLicense,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Лиц. на лодки:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeBoatLicense(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeBoatLicense);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!player_info[target_id][pd_boat_license])
		return SendClientMessage(playerid, CGRADD, "У игрока нет данной лицензии.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас лицензию на лодки.", PlayerName(playerid));


	player_info[target_id][pd_boat_license] = false;


	SendClientMessage(playerid, CBLUEE, "Вы забрали лицензию на лодки у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s лицензию на лодки", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakeDrugs(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeDrugs,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Наркотики:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeDrugs(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeDrugs);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_drugs] <= 0)
		return SendClientMessage(playerid, CGRADD, "У игрока нет наркотиков.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас все наркотики", PlayerName(playerid));


	player_info[target_id][pd_drugs] = 0;


	SendClientMessage(playerid, CBLUEE, "Вы забрали  наркотики у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s наркотики", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakeWeapons(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeWeapons,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Оружие:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeWeapons(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeWeapons);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас оружие", PlayerName(playerid));
	ResetPlayerWeaponsAC(target_id);
	SendClientMessage(playerid, CBLUEE, "Вы забрали оружие у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s оружие", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakeMaterials(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeMaterials,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Материалы:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeMaterials(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeMaterials);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_materials] <= 0)
		return SendClientMessage(playerid, CGRADD, "У игрока нет материалов.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас материалы", PlayerName(playerid));


	player_info[target_id][pd_materials] = 0;


	SendClientMessage(playerid, CBLUEE, "Вы забрали материалы у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s материалы", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogCreate:TakeKeys(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TakeKeys,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Ключи:",
		MSG_ENTER_PLAYER_ID,
		"Отобрать",
		BUTTON_CANCEL
	);
}

DialogResponse:TakeKeys(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:TakeKeys);


	new target_id = strval(inputtext);

	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_lockpicks] == 0)
		return SendClientMessage(playerid, CGRADD, "У игрока нет ключей.");


	SendClientMessage(target_id, CBLUEE, "%s забрал у вас все ключи.", PlayerName(playerid));


	player_info[target_id][pd_lockpicks] = 0;


	SendClientMessage(playerid, CBLUEE, "Вы забрали ключи у %s.", PlayerName(target_id));
	format(string, sizeof string, "%s забрал(а) у %s все ключи", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogResponse:TakeFromPlayer(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:TakeDriveLicense);

		case 1:
			Dialog_Show(playerid, Dialog:TakePilotLicense);

		case 2:
			Dialog_Show(playerid, Dialog:TakeBoatLicense);

		case 3:
			Dialog_Show(playerid, Dialog:TakeDrugs);

		case 4:
			Dialog_Show(playerid, Dialog:TakeWeapons);

		case 5:
			Dialog_Show(playerid, Dialog:TakeMaterials);

		case 6:
			Dialog_Show(playerid, Dialog:TakeKeys);
	}


	return 1;
}



CMD:shield(playerid, const params[])
{
	new string[160];

	if(!IsPlayerInPolice(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не полицейский");


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(!shield[playerid])
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		format(string, sizeof string, "%s достал(а) щит", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SetPlayerAttachedObject(playerid, 1, 18637, 14, 0.0, 0.0, 0.0, 0.0, 180.0, 180.0);


		shield[playerid] = true;
	}
	else
	{
		format(string, sizeof string, "%s спрятал(а) щит", PlayerName(playerid));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		RemovePlayerAttachedObject(playerid, 1);


		shield[playerid] = false;
	}


	return 1;
}


CMD:take(playerid, const params[])
{
	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не можете использовать данную команду.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 4)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	Dialog_Open(
		playerid,
		Dialog:TakeFromPlayer,
		DIALOG_STYLE_LIST,
		"{30C3F0}Отобрать:",
		"- Водительские права\n- Лицензию на полёты\n- Лицензию на лодки\n- Наркотики\n- Оружие\n- Материалы\n- Ключи",
		BUTTON_OK,
		BUTTON_CANCEL
	);


	return 1;
}


alias:suspect("su")
CMD:suspect(playerid, const params[])
{
	new target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/su)spect [ID] [преступление]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, "Этот игрок в тюрьме.");


	if(player_info[target_id][pd_wanted_level] >= 6)
		return SendClientMessage(playerid, CGRADD, "У данного игрока уже 6 уровней розыска.");


	if(IsPlayerInPoliceOrFbi(target_id))
		return SendClientMessage(playerid, CGRADD, "Вы не можете давать розыск законникам.");


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/su)spect [ID] [преступление]");


	if(GetPlayerState(target_id) != PLAYER_STATE_ONFOOT)
	{
		if(GetPlayerState(target_id) != PLAYER_STATE_DRIVER)
		{
			if(GetPlayerState(target_id) != PLAYER_STATE_PASSENGER)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
		}
	}


	if(IsPlayerInPolice(playerid))
	{
		if(player_info[target_id][pd_wanted_level] >= 3)
			return SendClientMessage(playerid, CGRADD, "Вы не можете выдать более 3 звезд розыска.");
	}


	if(player_info[target_id][pd_wanted_level] < 6)
		player_info[target_id][pd_wanted_level] += 3;


	AddPlayerCrime(target_id, PlayerName(playerid), result);


	return 1;
}


CMD:mdc(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	new vehicle_id = GetPlayerVehicleID(playerid);

	if(!IsPoliceCar(vehicle_id))
		return SendClientMessage(playerid, CGRADD, "Вы не в полицейской машине.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /mdc [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_wanted_level] == 0)
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в розыске");


	SendClientMessage(playerid, CTWHITE, "Компьютер:");
	SendClientMessage(playerid, -1, "Имя: %s", PlayerName(target_id));
	SendClientMessage(playerid, CGRADD, "Преступление: %s", player_crime[target_id][cd_reason]);
	SendClientMessage(playerid, CGRADD, "Претендент: %s", player_crime[target_id][cd_victim]);
	SendClientMessage(playerid, CGRADD, "Обвиняемый: %s", PlayerName(target_id));
	format(string, sizeof string, "%s заходит в бортовой компьютер", PlayerName(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:clear(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	new vehicle_id = GetPlayerVehicleID(playerid);

	if(!IsPoliceCar(vehicle_id))
		return SendClientMessage(playerid, CGRADD, "Вы не в полицейской машине.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /clear [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(IsPlayerNearPlayer(5.0, playerid, target_id))
	{
	}
	else
	{
		SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);

		return 1;
	}


	if(player_info[target_id][pd_wanted_level] == 0)
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в розыске");


	SendClientMessage(playerid, CBLUEE, "Вы сняли уровни розыска у %s", PlayerName(target_id));
	SendClientMessage(target_id, CBLUEE, "%s снял с вас уровни розыска", PlayerName(playerid));


	player_info[target_id][pd_wanted_level] = 0;


	SetPlayerWantedLevel(target_id, 0);
	format(string, sizeof string, "%s зашёл в базу данных", PlayerName(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:ticket(playerid, const params[])
{
	new
		target_id,
		amount;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	new result[64];

	if(sscanf(params, "uiS()[64]", target_id, amount, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ticket [ID] [Цена] [Причина]");


	if(amount < 1 || amount > 50000)
	{
		SendClientMessage(playerid, CGRADD, "Штраф не должен привышать 50000 и не должен быть меньше 0$");

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_cash] < amount)
		return SendClientMessage(playerid, CGRADD, "У игрока нет столько денег");


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(isnull(result))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ticket [ID] [Цена] [Причина]");

		return 1;
	}


	SendClientMessage(
		playerid,
		CBLUEE,
		"Вы выписали штраф в размере $%i %s. Причина: %s",
		amount,
		PlayerName(target_id),
		(result)
	);
	SendClientMessage(
		target_id,
		CBLUEE,
		"Офицер %s выписал вам штраф в размере $%i. Причина: %s",
		PlayerName(playerid),
		amount,
		(result)
	);
	SendClientMessage(target_id, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");


	ticket_offer[target_id] = playerid;
	ticket_amount[target_id] = amount;
	offer_type[target_id] = 6;


	return 1;
}


CMD:arrest(playerid, const params[])
{
	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(IsPlayerInRangeOfPoint(playerid, 15.0, 268.3327, 77.8972, 1001.0391) || IsPlayerInRangeOfPoint(playerid, 15.0, 227.7436, 114.5075, 999.0156) || IsPlayerInRangeOfPoint(playerid, 15.0, 188.7124, 157.6917, 1003.0234) || IsPlayerInRangeOfPoint(playerid, 15.0, 218.2263, 114.9286, 999.0156) || IsPlayerInRangeOfPoint(playerid, 20.0, 198.1325, 159.5397, 1003.0234))
	{
		new time;

		if(sscanf(params, "i", time))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /arrest [1,2,3,4,5,6]");


		if(time < 1 || time > 6)
			return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 6");


		new suspect = GetClosestPlayer(playerid);

		if(IsPlayerConnected(suspect))
		{
			if(!IsPlayerNearPlayer(4.0, playerid, suspect))
				return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


			if(player_info[suspect][pd_cuffed])
				return SendClientMessage(playerid, CGRADD, "Человек в наручниках, снемите их.");


			if(player_info[suspect][pd_wanted_level] < 1)
				return SendClientMessage(playerid, CGRADD, "Человек должен иметь хотя бы один уровень розыска.");


			switch(time)
			{
				case 1:
				{
					player_info[suspect][pd_jail_time] = 600;
					player_info[playerid][pd_paycheck] += 200;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 200$ к своей зарплате");
				}

				case 2:
				{
					player_info[suspect][pd_jail_time] = 1200;
					player_info[playerid][pd_paycheck] += 400;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 400$ к своей зарплате");
				}

				case 3:
				{
					player_info[suspect][pd_jail_time] = 1800;
					player_info[playerid][pd_paycheck] += 600;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 600$ к своей зарплате");
				}

				case 4:
				{
					player_info[suspect][pd_jail_time] = 2400;
					player_info[playerid][pd_paycheck] += 800;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 800$ к своей зарплате");
				}

				case 5:
				{
					player_info[suspect][pd_jail_time] = 3000;
					player_info[playerid][pd_paycheck] += 1000;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали $1000 к своей зарплате");
				}

				case 6:
				{
					player_info[suspect][pd_jail_time] = 3600;
					player_info[playerid][pd_paycheck] += 1200;


					SendClientMessage(playerid, CLIGHTGREEN, "Вы заработали 1200$ к своей зарплате");
				}
			}


			switch(player_info[playerid][pd_faction])
			{
				case 1:
				{
					SendClientMessageToAll(
						CWANTED,
						"<< Сотрудник полиции LS %s произвёл арест %s >>",
						PlayerName(playerid),
						PlayerName(suspect)
					);
				}

				case 10:
				{
					SendClientMessageToAll(
						CWANTED,
						"<< Сотрудник полиции SF %s произвёл арест %s >>",
						PlayerName(playerid),
						PlayerName(suspect)
					);
				}

				case 21:
				{
					SendClientMessageToAll(
						CWANTED,
						"<< Сотрудник полиции LV %s произвёл арест %s >>",
						PlayerName(playerid),
						PlayerName(suspect)
					);
				}

				case 2:
				{
					SendClientMessageToAll(
						CWANTED,
						"<< Агент ФБР %s произвёл арест %s >>",
						PlayerName(playerid),
						PlayerName(suspect)
					);
				}
			}


			player_info[suspect][pd_jailed] = 1;
			player_info[suspect][pd_login_notice] = 0;
			player_info[suspect][pd_wanted_level] = 0;

			SendClientMessage(
				suspect,
				CBLUE,
				"Вы были заключены в тюрьму на %i секунд",
				player_info[suspect][pd_jail_time]
			);
			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы посадили %s в тюрьму на %i секунд",
				PlayerName(suspect),
				player_info[suspect][pd_jail_time]
			);


			player_info[suspect][pd_arrests] += 1;


			SetPlayerWantedLevel(suspect, 0);
			ResetPlayerWeaponsAC(suspect);


			army_uniform[suspect] = false;


			if(IsPlayerInRangeOfPoint(playerid, 20.0, 268.3327, 77.8972, 1001.0391))
			{
				SetPlayerInterior(suspect, 6);
				SetPlayerPosAC(suspect, 264.1425, 77.4712, 1001.0391);
				SetPlayerFacingAngle(suspect, 263.0160);


				player_info[suspect][pd_jail_place] = 1;
			}

			else if(IsPlayerInRangeOfPoint(playerid, 25.0, 218.2263, 114.9286, 999.0156))
			{
				SetPlayerInterior(suspect, 10);
				SetPlayerPosAC(suspect, 219.5400, 109.9767, 999.0156);
				SetPlayerFacingAngle(suspect, 1.0000);


				player_info[suspect][pd_jail_place] = 2;
			}

			else if(IsPlayerInRangeOfPoint(playerid, 20.0, 198.3940, 157.9389, 1003.0234))
			{
				SetPlayerInterior(suspect, 3);
				SetPlayerPosAC(suspect, 198.3642, 161.8103, 1003.0300);
				SetPlayerFacingAngle(suspect, 1.0000);


				player_info[suspect][pd_jail_place] = 3;


				return 1;
			}
		}
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы далеко от тюрьмы.");


	return 1;
}


CMD:frisk(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(Iter_Contains(PaintballPlayer, playerid))
		return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /frisk [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(3.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, "Вы не можете обыскать себя.");

		return 1;
	}


	new
		text1[20],
		text2[20];

	if(player_info[target_id][pd_drugs] > 0)
		text1 = "Есть";
	else
		text1 = BUTTON_NO;


	if(player_info[target_id][pd_materials] > 0)
		text2 = "Есть";
	else
		text2 = BUTTON_NO;


	SendClientMessage(playerid, CBLUEE, "Вещи %s:", PlayerName(target_id));
	SendClientMessage(playerid, CTWHITE, "1. Наркотики: %s", text1);
	SendClientMessage(playerid, CTWHITE, "2. Материалы: %s", text2);
	SendClientMessage(playerid, CTWHITE, "3. Ключи: %i", player_info[target_id][pd_lockpicks]);
	format(string, sizeof string, "%s обыскал %s", PlayerName(playerid), PlayerName(target_id));
	SetPlayerSpecialAction(target_id, SPECIAL_ACTION_HANDSUP);


	return 1;
}


CMD:wanted(playerid, const params[])
{
	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	new
		found,
		line[100];
	static wanted_list[2000];

	wanted_list[0] = '\0';


	foreach(new i : Player)
	{
		if(player_info[i][pd_wanted_level] >= 1)
		{
			format(
				line,
				sizeof line,
				"{FFFFFF}- %s[%i]. Уровень розыска: {F52533}%i{FFFFFF}\n",
				PlayerName(i),
				i,
				player_info[i][pd_wanted_level]
			);
			strcat(wanted_list, line);


			found++;
		}
	}


	if(found == 0)
		strcat(wanted_list, "Нет никого в розыске");


	Dialog_Message(playerid, "{30C3F0}Розыскиваются:", wanted_list, BUTTON_HIDE);


	return 1;
}


CMD:jail(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_admin_level] < 1)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	new amount;

	if(sscanf(params, "uI(0)", target_id, amount))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /jail [ID] [минуты]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	SendClientMessage(playerid, CORANGE, "Вы посадили %s в тюрьму", PlayerName(target_id));
	ResetPlayerWeaponsAC(target_id);
	SetPlayerInterior(target_id, 6);
	SetPlayerPosAC(target_id, 264.1425, 77.4712, 1001.0391);
	SetPlayerFacingAngle(target_id, 263.0160);


	player_info[target_id][pd_jailed] = 1;
	player_info[target_id][pd_jail_place] = 1;
	player_info[target_id][pd_jail_time] = amount * 60;


	SendClientMessage(target_id, CORANGE, "Вы были посажены в тюрьму администратором на %i минут(ы)", amount);


	player_info[target_id][pd_in_hospital] = false;
	hospital_queue[target_id] = false;


	return 1;
}


CMD:escape(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");


	if(player_info[playerid][pd_lockpicks] <= 0)
		return SendClientMessage(playerid, CGRADD, "У вас нет ключей от камеры");


	if(player_info[playerid][pd_jailed] == 1)
	{
		if(player_info[playerid][pd_lockpicks] >= 1)
			player_info[playerid][pd_lockpicks] -= 1;


		format(string, sizeof string, "%s совершил(а) побег из тюрьмы", PlayerName(playerid));
		SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SetPlayerInterior(playerid, 0);


		if(player_info[playerid][pd_jail_place] == 1)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid, 1553.4962, -1675.2714, 16.1953);
			SetPlayerFacingAngle(playerid, 95.0636);
		}


		if(player_info[playerid][pd_jail_place] == 2)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid, -1607.1873, 721.3649, 12.2721);
			SetPlayerFacingAngle(playerid, 2.3026);
		}


		if(player_info[playerid][pd_jail_place] == 3)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerPosAC(playerid, 2334.8467, 2454.9456, 14.9688);
			SetPlayerFacingAngle(playerid, 115.7874);
		}


		player_info[playerid][pd_jail_time] = 0;
		player_info[playerid][pd_jailed] = 0;
		player_info[playerid][pd_jail_place] = 0;


		SetPlayerWantedLevel(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);


		tazed[playerid] = false;


		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);


		if(IsPlayerAttachedObjectSlotUsed(playerid, 0))
			RemovePlayerAttachedObject(target_id, 0);


		ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, SYNC_ALL);
		SendClientMessage(playerid, CYELLOW, "Вы совершили побег из тюрьмы.");


		if(player_info[playerid][pd_wanted_level] < 6)
			player_info[playerid][pd_wanted_level] += 1;


		AddPlayerCrime(playerid, "Неизвестный", "Побег из тюрьмы");


		return 1;
	}
	else
	{
		if(!player_info[playerid][pd_cuffed])
			return SendClientMessage(playerid, CGRADD, "Вы не в наручниках.");


		{
			if(player_info[playerid][pd_lockpicks] >= 1)
				player_info[playerid][pd_lockpicks] -= 1;


			TogglePlayerControllable(playerid, true);


			tazed[playerid] = false;


			SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);


			player_info[playerid][pd_cuffed] = false;


			if(IsPlayerAttachedObjectSlotUsed(playerid, 0))
				RemovePlayerAttachedObject(target_id, 0);


			ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, SYNC_ALL);
			format(string, sizeof string, "%s снял(а) c себя наручники", PlayerName(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		}
	}


	return 1;
}


CMD:givecopkeys(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPolice(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не полицейский");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /givecopkeys [ID]");


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	}


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(player_info[target_id][pd_lockpicks] >= 5)
		return SendClientMessage(playerid, CGRADD, "Вы не можете выдать больше ключей данному игроку");


	player_info[target_id][pd_lockpicks] += 1;


	SendClientMessage(target_id, CBLUEE, "%s выдал(а) Вам ключи", PlayerName(playerid));
	format(string, sizeof string, "Офицер %s выдал ключи %s'у", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:ftazer(playerid, const params[])
{
	new string[160];

	if(!IsPlayerConnected(playerid))
		return 1;


	if(player_info[playerid][pd_faction] != F_FBI)
		return SendClientMessage(playerid, CGRADD, "Вы не агент ФБР");


	if(tazer_flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, "Перезарядка еще не прошла.");


	if(Iter_Contains(PaintballPlayer, playerid))
		return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


	new officer_name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, officer_name, sizeof officer_name);

	new option[128];

	if(sscanf(params, "s[128]", option))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ftazer [1/2/3]");


	if(strcmp(option, "1", true) == 0)
	{
		format(string, sizeof string, "Агент ФБР %s оглушил всех на 15 секунд", officer_name);
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

		new
			Float:x,
			Float:y,
			Float:z;

		GetPlayerPos(playerid, x, y, z);


		foreach(new i : Player)
		{
			if(!IsPlayerInRangeOfPoint(i, 20, x, y, z))
				continue;


			if(i == playerid)
				continue;


			if(player_info[i][pd_faction] != F_FBI)
			{
				if(player_info[i][pd_admin_level] == 0)
				{
					TogglePlayerControllable(i, false);
					SendClientMessage(i, -1, "Вы были оглушены электрошокером на 15 секунд");
					SetPlayerSpecialAction(i, SPECIAL_ACTION_HANDSUP);


					tazed[i] = true;
					cuffed_time[i] = 15;
				}
			}
		}
	}


	if(strcmp(option, "2", true) == 0)
	{
		format(string, sizeof string, "Агент ФБР %s оглушил всех полицейских на 15 секунд", officer_name);
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

		new
			Float:x,
			Float:y,
			Float:z;

		GetPlayerPos(playerid, x, y, z);


		foreach(new i : Player)
		{
			if(!IsPlayerInRangeOfPoint(i, 20, x, y, z))
				continue;


			if(i == playerid)
				continue;


			if(IsPlayerInPoliceOrFbi(i))
			{
				if(player_info[i][pd_faction] != F_FBI)
				{
					if(player_info[i][pd_admin_level] == 0)
					{
						TogglePlayerControllable(i, false);
						SendClientMessage(i, -1, "Вы были оглушены электрошокером на 15 секунд");
						SetPlayerSpecialAction(i, SPECIAL_ACTION_HANDSUP);


						tazed[i] = true;
						cuffed_time[i] = 15;
					}
				}
			}
		}
	}


	if(strcmp(option, "3", true) == 0)
	{
		format(string, sizeof string, "Агент ФБР %s оглушил всех гражданских на 15 секунд", officer_name);
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

		new
			Float:x,
			Float:y,
			Float:z;

		GetPlayerPos(playerid, x, y, z);


		foreach(new i : Player)
		{
			if(!IsPlayerInRangeOfPoint(i, 20, x, y, z))
				continue;


			if(i == playerid)
				continue;


			if(player_info[i][pd_faction] == F_NONE)
			{
				if(player_info[i][pd_leader] == 0)
				{
					if(player_info[i][pd_admin_level] == 0)
					{
						TogglePlayerControllable(i, false);
						SendClientMessage(i, -1, "Вы были оглушены электрошокером на 15 секунд");
						SetPlayerSpecialAction(i, SPECIAL_ACTION_HANDSUP);


						tazed[i] = true;
						cuffed_time[i] = 15;
					}
				}
			}
		}
	}


	tazer_flood_delay[playerid] = gettime() + 10;


	return 1;
}


CMD:tazer(playerid, const params[])
{
	new string[160];

	if(IsPlayerInPoliceOrFbi(playerid) || player_info[playerid][pd_faction] == F_CASINO && player_info[playerid][pd_rank] == 2 || player_info[playerid][pd_faction] == F_GOVERNMENT && player_info[playerid][pd_rank] == 3 || player_info[playerid][pd_faction] == F_GOVERNMENT && player_info[playerid][pd_rank] == 4)
	{
		if(Iter_Contains(PaintballPlayer, playerid))
			return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


		if(IsPlayerInAnyVehicle(playerid))
			return SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");


		new suspect = GetClosestPlayer(playerid);

		if(!IsPlayerConnected(suspect))
			return 1;


		if(tazed[suspect])
			return SendClientMessage(playerid, CGRADD, "Данный игрок уже под действием тайзера");


		if(!IsPlayerNearPlayer(5.0, playerid, suspect))
			return SendClientMessage(playerid, CGRADD, "Рядом с вами ни кого нет");


		if(IsPlayerInPoliceOrFbi(suspect))
			return SendClientMessage(playerid, CGRADD, "Вы не можете ударить тазером законника");


		if(IsPlayerInAnyVehicle(suspect))
			return SendClientMessage(playerid, CGRADD, "Данный игрок в машине");


		SendClientMessage(suspect, CBLUEE, "Вас обездвижил электрошокером %s на 15 секунд.", PlayerName(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы обездвижили электрошокером %s на 15 секунд.", PlayerName(suspect));
		format(string, sizeof string, "%s проводит задержание %s ", PlayerName(playerid), PlayerName(suspect));
		SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		TogglePlayerControllable(suspect, false);
		SetPlayerSpecialAction(suspect, SPECIAL_ACTION_HANDSUP);


		tazed[suspect] = true;
		cuffed_time[suspect] = 15;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
}


CMD:cuff(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(Iter_Contains(PaintballPlayer, playerid))
		return SendClientMessage(playerid, CGRADD, MSG_FUNCTION_DISABLED);


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cuff [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(IsPlayerInPoliceOrFbi(target_id))
		return SendClientMessage(playerid, CGRADD, "Вы не можете надеть наручники на законника");


	if(player_info[target_id][pd_cuffed])
		return SendClientMessage(playerid, CGRADD, "Данный игрок уже в наручниках");


	if(!IsPlayerNearPlayer(4.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, "Вы не можете надеть наручники на самого себя.");


	if(tazed[target_id])
		return SendClientMessage(playerid, CGRADD, "Игрок под воздействием тайзера. Надеть невозможно");


	SendClientMessage(target_id, CBLUEE, "%s надел на вас наручники.", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы надели наручники на %s.", PlayerName(target_id));
	format(string, sizeof string, "%s надел(а) на %s наручники.", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	player_info[target_id][pd_cuffed] = true;


	SetPlayerSpecialAction(target_id, SPECIAL_ACTION_CUFFED);
	SetPlayerAttachedObject(
		target_id,
		0,
		19418,
		6,
		-0.011000,
		0.028000,
		-0.022000,
		-15.600012,
		-33.699977,
		-81.700035,
		0.891999,
		1.000000,
		1.168000
	);


	return 1;
}


CMD:uncuff(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /uncuff [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, "Вы не можете снять наручники с самого себя.");

		return 1;
	}


	if(!player_info[target_id][pd_cuffed])
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках");


	SendClientMessage(target_id, CBLUEE, "С вас снял наручники %s.", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы сняли наручники с %s.", PlayerName(target_id));
	TogglePlayerControllable(target_id, true);
	SetPlayerSpecialAction(target_id, SPECIAL_ACTION_NONE);

	if(IsPlayerAttachedObjectSlotUsed(target_id, 0))
		RemovePlayerAttachedObject(target_id, 0);


	player_info[target_id][pd_cuffed] = false;


	format(string, sizeof string, "%s снял(а) наручники с %s", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:find(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_faction] != F_FBI)
		return SendClientMessage(playerid, CGRADD, "Вы не агент ФБР.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(sscanf(params, "u", target_id))
	{
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /find [ID]");
		DisablePlayerCP(playerid);

		return 1;
	}


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(target_id, x, y, z);
	SetPlayerCP(playerid, x, y, z, 3);


	pickup_checkpoint[playerid] = 0;


	return 1;
}


CMD:cput(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInPoliceOrFbi(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не представитель закона");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");


	if(!IsPoliceCar(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /cput [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_wanted_level] <= 0)
		return SendClientMessage(playerid, CGRADD, "Человек не розыскивается.");


	if(IsPlayerInAnyVehicle(target_id))
		return SendClientMessage(playerid, CGRADD, "Данный игрок уже в машине.");


	if(!player_info[target_id][pd_cuffed])
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках");


	if(!IsPlayerNearPlayer(4.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	new random_index = 1 + random(3);

	PutPlayerInVehicleAC(target_id, GetPlayerVehicleID(playerid), random_index);
	SetCameraBehindPlayer(target_id);
	format(
		string,
		sizeof string,
		"%s затащил(а) подозреваемого %s в машину",
		PlayerName(playerid),
		PlayerName(target_id)
	);
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:patrul(playerid, const params[])
{
	new string[160];

	if(!IsPlayerInPolice(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не полицейский.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 6)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");


	if(!IsPoliceCar(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);


	if(on_patrol[playerid])
	{
		format(string, sizeof string, "%s завершил(а) преследование", PlayerName(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SendClientMessage(playerid, CGRADD, "Диспетчер: Преследование завершено.");


		on_patrol[playerid] = false;
		patrol_offer[playerid] = NO_TARGET;


		DisablePlayerCP(playerid);


		return 1;
	}


	new suspect = GetClosestPlayer(playerid);

	if(IsPlayerNearPlayer(100.0, playerid, suspect) && suspect != playerid && player_info[suspect][pd_wanted_level] > 0)
	{
		on_patrol[playerid] = true;
		patrol_offer[playerid] = suspect;
		patrol_accepted[patrol_offer[playerid]] = true;

		new
			Float:pos_x,
			Float:pos_y,
			Float:pos_z;

		GetPlayerPos(suspect, pos_x, pos_y, pos_z);
		SetPlayerCP(playerid, pos_x, pos_y, pos_z, 2.5);
		SendClientMessage(
			playerid,
			CWANTED,
			"Диспетчер: Обнаружен преступник: %s, передаю координаты. Начинайте преследование",
			PlayerName(suspect)
		);
		format(string, sizeof string, "%s начал(а) преследование", PlayerName(playerid));
		SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Диспетчер: В вашем районе подозреваемых не обнаружено");
}


CMD:ceject(playerid, const params[])
{
	new target_id;

	if(!IsPlayerInPolice(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы не полицейский.");


	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	if(!IsPoliceCar(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, CGRADD, "Вы не в полицейском транспорте.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /ceject [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!player_info[target_id][pd_cuffed])
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в наручниках.");


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	switch(player_info[playerid][pd_faction])
	{
		case 1:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 10.0, 1566.7180, -1693.1312, 5.8906))
				return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");


			SetPlayerInterior(target_id, 6);
			SetPlayerVirtualWorld(target_id, 0);
			SetPlayerPosAC(target_id, 268.2633, 77.2373, 1001.0391);
			SetPlayerFacingAngle(target_id, 33.6180);
			DisablePlayerCP(playerid);
		}

		case 10:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 10.0, -1592.5693, 715.8378, -5.2422))
				return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");


			SetPlayerInterior(target_id, 10);
			SetPlayerVirtualWorld(target_id, 0);
			SetPlayerPosAC(target_id, 217.6889, 119.2955, 999.0156);
			SetPlayerFacingAngle(target_id, 187.1476);
			DisablePlayerCP(playerid);
		}

		case 21:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 10.0, 2294.0879, 2451.8726, 10.8203))
				return SendClientMessage(playerid, CGRADD, "Вы не у полицейского участка.");


			SetPlayerInterior(target_id, 3);
			SetPlayerVirtualWorld(target_id, 0);
			SetPlayerPosAC(target_id, 237.9339, 141.0570, 1003.0234);
			SetPlayerFacingAngle(target_id, 359.1617);
			DisablePlayerCP(playerid);
			SetPlayerVirtualWorld(target_id, 122);
		}
	}


	GameTextForPlayer(playerid, "~g~Good work!", 5000, 1);
	SetCameraBehindPlayer(target_id);


	return 1;
}
