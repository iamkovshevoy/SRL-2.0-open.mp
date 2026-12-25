#if defined _srl_faction_army_included
	#endinput
#endif
#define _srl_faction_army_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == army_gun_pickup[0])
	{
		if(player_info[playerid][pd_faction] != F_ARMY_LV)
			return SendClientMessage(playerid, CGRADD, "Вы не солдат Армии ЛВ");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		if(materials_storage[13] < 400)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		GivePlayerWeaponAC(playerid, 24, 50);
		GivePlayerWeaponAC(playerid, 31, 150);
		SetPlayerArmourAC(playerid, 100);
		SetPlayerHealthAC(playerid, 100.0);


		materials_storage[13] -= 400;
		weapon_check_delay[playerid] = 7;
		gun_take_delay[playerid] = gettime() + 300;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада Армии LV:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Deagle: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- M4: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");


		return 1;
	}

	else if(pickupid == army_gun_pickup[1])
	{
		if(player_info[playerid][pd_faction] != F_ARMY_SF)
			return SendClientMessage(playerid, CGRADD, "Вы не солдат Армии СФ");


		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(materials_storage[0] < 400)
			return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


		if(gun_take_delay[playerid] > gettime())
			return SendClientMessage(playerid, CGRADD, "Оружие можно брать один раз в 5 минут");


		GivePlayerWeaponAC(playerid, 24, 50);
		GivePlayerWeaponAC(playerid, 31, 150);
		SetPlayerArmourAC(playerid, 100);
		SetPlayerHealthAC(playerid, 100.0);


		materials_storage[0] -= 400;
		weapon_check_delay[playerid] = 7;


		SendClientMessage(playerid, CBLUEE, "Вы взяли со склада ВМФ:");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Deagle: 50 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- M4: 150 п.");
		SendClientMessage(playerid, 0xFFBD9DAA, "- Бронижелет");


		gun_take_delay[playerid] = gettime() + 300;


		return 1;
	}

	else if(pickupid == recruit_office_pickup[0])
	{
		SetPlayerPosAC(playerid, 1168.8717, 1360.1467, 10.9219);
		SetPlayerFacingAngle(playerid, 181.7817);


		if(player_info[playerid][pd_faction] == F_NONE)
		{
			SetPlayerAttachedObject(playerid, 1, 2384, 1, 0.11, 0.36, 0.0, 0.0, 90.0);
			ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, true, false, false, true, 1, SYNC_ALL);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION:25);
		}


		SetPlayerVirtualWorld(playerid, 1);


		return 1;
	}

	else if(pickupid == recruit_office_pickup[1])
	{
		RemovePlayerAttachedObject(playerid, 1);
		SetPlayerPosAC(playerid, 1168.6367, 1366.3485, 10.8125);
		SetPlayerFacingAngle(playerid, 0.0467);
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
		SetPlayerVirtualWorld(playerid, 0);


		player_temp[playerid][pt_pass_faction] = 0;


		return 1;
	}

	else if(pickupid == recruit_office_pickup[2])
	{
		if(player_info[playerid][pd_faction] != F_NONE)
			return SendClientMessage(playerid, CGRADD, "Вы состоите в организации.");


		if(player_temp[playerid][pt_pass_faction] == 0)
			return SendClientMessage(playerid, CGRADD, "У вас нет пропуска.");


		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:0);
		ResetPlayerWeaponsAC(playerid);


		invite_skin[playerid] = 287;


		RemovePlayerAttachedObjects(playerid);
		ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, SYNC_ALL);


		player_info[playerid][pd_uniform_skin] = 287;
		player_info[playerid][pd_faction] = player_temp[playerid][pt_pass_faction];
		player_info[playerid][pd_rank] = 1;
		player_info[playerid][pd_leader] = 0;


		UpdateFactionMember(playerid);
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
		SetPlayerInterior(playerid, 5);
		SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
		ShowMenuForPlayer(skin_select_menu[0], playerid);
		SetPlayerPosAC(playerid, 222.3489, -8.5845, 1002.2109);
		SetPlayerFacingAngle(playerid, 266.7302);
		SetPlayerCameraPos(playerid, 222.3489 + 3, -8.5845, 1002.2109);
		SetPlayerCameraLookAt(playerid, 222.3489, -8.5845, 1002.2109);
		TogglePlayerControllable(playerid, false);


		skin_select_faction[playerid] = player_info[playerid][pd_faction];
		skin_select_index[playerid] = 2;

		new skin = 2 + random(100);

		SetPlayerVirtualWorld(playerid, skin);
		SetPlayerArmourAC(playerid, 0);


		player_temp[playerid][pt_pass_faction] = 0;


		return 1;
	}

	else if(pickupid == recruit_office_pickup[3])
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		switch(player_info[playerid][pd_faction])
		{
			case 3, 19:
			{
				if(player_info[playerid][pd_rank] < 15)
					return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
			}

			default:
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
		}


		SendClientMessage(playerid, CYELLOW, "Чтобы выбать пропуск, введите: {FFFFFF}/givemiss");


		return 1;
	}

	return 1;
}


hook OnMissionPoint(playerid)
{
	new vehicle_id = GetPlayerVehicleID(playerid);

	if(helicopter_mission_stage[playerid] == 1)
	{
		if(GetVehicleModel(vehicle_id) != 548)
			return (DisablePlayerCP(playerid), Y_HOOKS_BREAK_RETURN_0);


		if(helicopter_materials[GetPlayerVehicleID(playerid)] >= 10000)
		{
			SendClientMessage(playerid, CGRADD, "Вертолёт загружен");
			SendClientMessage(
				playerid,
				-1,
				"Доставьте материалы в Армию LV. Армия LV на карте помечена красным маркером"
			);


			helicopter_mission_stage[playerid] = 2;


			DisablePlayerCP(playerid);
			SetPlayerCP(playerid, 334.5107, 1994.6956, 17.6406, 10);


			return Y_HOOKS_BREAK_RETURN_0;
		}


		helicopter_materials[vehicle_id] = 10000;


		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно загружены.");
		SendClientMessage(playerid, 0xD2D200AA, "- Всего: %i", helicopter_materials[GetPlayerVehicleID(playerid)]);
		SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 10000");
		SendClientMessage(playerid, -1, "Доставьте материалы в Армию LV. Армия LV на карте помечена красным маркером");


		helicopter_mission_stage[playerid] = 2;


		DisablePlayerCP(playerid);
		SetPlayerCP(playerid, 334.5107, 1994.6956, 17.6406, 10);


		return Y_HOOKS_BREAK_RETURN_0;
	}


	if(helicopter_mission_stage[playerid] == 2)
	{
		if(materials_storage[13] >= 80000)
		{
			helicopter_mission_stage[playerid] = 0;


			SendClientMessage(playerid, CGRADD, "Склад армии заполнен.");
			DisablePlayerCP(playerid);


			return Y_HOOKS_BREAK_RETURN_0;
		}


		GivePlayerMoneyAC(playerid, 500);
		GivePlayerRankPoint(playerid);


		helicopter_materials[GetPlayerVehicleID(playerid)] = 0;
		materials_storage[13] += 10000;

		if(materials_storage[13] > 80000)
			materials_storage[13] = 80000;


		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
		SendClientMessage(playerid, CYELLOW, "На складе Армии ЛВ: %i из 80000", materials_storage[13]);
		DisablePlayerCP(playerid);


		army_materials_loading[playerid] = 0;
		helicopter_mission_stage[playerid] = 0;


		return Y_HOOKS_BREAK_RETURN_0;
	}
	else
	{
		switch(army_materials_loading[playerid])
		{
			case 20:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] >= 5000)
				{
					army_materials_loading[playerid] = 0;


					SendClientMessage(playerid, CGRADD, "Грузовик уже заполнен");
					DisablePlayerCP(playerid);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[13] < 5000)
				{
					army_materials_loading[playerid] = 0;


					SendClientMessage(playerid, CGRADD, "На складе не достаточно материалов для загрузки");
					DisablePlayerCP(playerid);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] += 5000;
				materials_storage[13] -= 5000;


				SendClientMessage(
					playerid,
					TEAM_GROVE_COLOR,
					"Миссия по развозке материалов начата! Материалы загружены."
				);
				DisablePlayerCP(playerid);
				SendClientMessage(playerid, CYELLOW, "Введите: /carm, чтобы выбрать место доставки материалов");


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 160:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[14] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[14] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(player_info[playerid][pd_faction] == F_BIKER)
					GivePlayerMoneyAC(playerid, 1500);


				if(materials_storage[14] > 50000)
					materials_storage[14] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Байкеров: %i из 50000", materials_storage[14]);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 100:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[9] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[9] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[9] > 50000)
					materials_storage[9] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Ballas Gang: %i из 50000", materials_storage[9]);


				if(IsPlayerInGang(playerid))
					GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 101:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[11] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[11] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[11] > 50000)
					materials_storage[11] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Vagos Gang: %i из 50000", materials_storage[11]);


				if(IsPlayerInGang(playerid))
					GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 102:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[10] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[10] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[10] > 50000)
					materials_storage[10] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Grove Street: %i из 50000", materials_storage[10]);


				if(IsPlayerInGang(playerid))
					GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 103:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[12] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[12] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[12] > 50000)
					materials_storage[12] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Aztecas Gang: %i из 50000", materials_storage[12]);


				if(IsPlayerInGang(playerid))
					GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 104:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[8] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[8] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[8] > 50000)
					materials_storage[8] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе Rifa Gang: %i из 50000", materials_storage[8]);


				if(IsPlayerInGang(playerid))
					GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 35:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[2] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[2] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[2] > 50000)
					materials_storage[2] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе SFPD: %i из 50000", materials_storage[2]);
				GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 150:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[3] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[3] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[3] > 50000)
					materials_storage[3] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе LVPD: %i из 50000", materials_storage[3]);
				GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 31:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[1] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[1] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[1] > 50000)
					materials_storage[1] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе LSPD: %i из 50000", materials_storage[1]);
				GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 24:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[4] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[4] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[4] > 50000)
					materials_storage[4] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе FBI: %i из 50000", materials_storage[4]);
				GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 21:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


					return Y_HOOKS_BREAK_RETURN_0;
				}


				if(materials_storage[0] >= 50000)
				{
					army_materials_loading[playerid] = 0;


					DisablePlayerCP(playerid);
					SendClientMessage(playerid, CGRADD, MSG_STORAGE_FULL);


					return Y_HOOKS_BREAK_RETURN_0;
				}


				vehicle_army_materials[GetPlayerVehicleID(playerid)] -= 5000;
				materials_storage[0] += 5000;


				DisablePlayerCP(playerid);


				army_materials_loading[playerid] = 0;


				if(materials_storage[0] > 50000)
					materials_storage[0] = 50000;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов завершена.");
				SendClientMessage(playerid, CYELLOW, "На складе ВМФ: %i из 50000", materials_storage[0]);
				GivePlayerRankPoint(playerid);


				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}


hook OnPlayerOnFoot(playerid)
{
	if(helicopter_mission_stage[playerid] != 0)
	{
		SendClientMessage(playerid, 0xB30000AA, "Миссия по доставке материалов завершена. Вы покинули транспорт");
		DisablePlayerCP(playerid);


		helicopter_mission_stage[playerid] = 0;
	}

	else if(army_materials_loading[playerid] != 0)
	{
		SendClientMessage(playerid, 0xB30000AA, "Миссия по доставке материалов завершена. Вы покинули транспорт");
		DisablePlayerCP(playerid);


		army_materials_loading[playerid] = 0;
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(GetVehicleModel(entered_vehicle) == 548)
	{
		if(IsPlayerInArmy(playerid))
		{
			if(player_info[playerid][pd_rank] >= 3)
				SendClientMessage(playerid, CYELLOW, "Введите: /carm, чтобы начать миссию по доставке материалов");
		}
	}


	if(GetVehicleModel(entered_vehicle) == 520)
	{
		if(player_info[playerid][pd_level] < 2)
		{
			if(player_info[playerid][pd_faction] == F_NONE)
			{
				ResetPlayerWeaponsAC(playerid);
				KickPlayerDelayed(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}


		if(player_info[playerid][pd_faction] == F_ARMY_SF && player_info[playerid][pd_rank] == 16 || player_info[playerid][pd_faction] == F_ARMY_LV && player_info[playerid][pd_rank] == 16)
		{
		}
		else
		{
			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);
			SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);
			RemovePlayerFromVehicleAC(playerid);
			SendClientMessage(playerid, CGRADD, "Вы не генерал армии, данный транспорт вам недоступен");

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(GetVehicleModel(entered_vehicle) == 425)
	{
		if(player_info[playerid][pd_level] < 2)
		{
			if(player_info[playerid][pd_faction] == F_NONE)
			{
				KickPlayerDelayed(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}


		if(player_info[playerid][pd_faction] == F_ARMY_SF && player_info[playerid][pd_rank] == 16 || player_info[playerid][pd_faction] == F_ARMY_LV && player_info[playerid][pd_rank] == 16)
		{
		}
		else
		{
			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);
			SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);
			RemovePlayerFromVehicleAC(playerid);
			SendClientMessage(playerid, CGRADD, "Вы не генерал армии, данный транспорт вам недоступен");

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(GetVehicleModel(entered_vehicle) == 432)
	{
		if(player_info[playerid][pd_level] < 2)
		{
			if(player_info[playerid][pd_faction] == F_NONE)
			{
				KickPlayerDelayed(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}


		if(player_info[playerid][pd_faction] == F_ARMY_SF && player_info[playerid][pd_rank] == 16 || player_info[playerid][pd_faction] == F_ARMY_LV && player_info[playerid][pd_rank] == 16)
		{
		}
		else
		{
			new
				Float:pos_x,
				Float:pos_y,
				Float:pos_z;

			GetPlayerPos(playerid, pos_x, pos_y, pos_z);
			SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);
			RemovePlayerFromVehicleAC(playerid);
			SendClientMessage(playerid, CGRADD, "Вы не генерал армии, данный транспорт вам недоступен");

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle >= army_materials_vehicles[0])
	{
		if(entered_vehicle <= army_materials_vehicles[2])
		{
			if(player_info[playerid][pd_faction] == F_ARMY_LV || uniform_on[playerid] || player_info[playerid][pd_faction] == F_BIKER)
			{
				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы в фуре:");
				SendClientMessage(
					playerid,
					0xD2D200AA,
					"- Всего: %i м.",
					vehicle_army_materials[GetPlayerVehicleID(playerid)]
				);
				SendClientMessage(playerid, 0xD2D200AA, "- Вместимость: 5000 м.");
				SendClientMessage(playerid, CYELLOW, "Введите: /carm, чтобы начать миссию по доставке материалов");
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Данный вид транспорта вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= army_sf_vehicles[30])
	{
		if(entered_vehicle <= army_sf_vehicles[31])
		{
			if(player_info[playerid][pd_faction] == F_ARMY_SF && player_info[playerid][pd_rank] >= 3)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= army_sf_vehicles[0])
	{
		if(entered_vehicle <= army_sf_vehicles[31])
		{
			if(player_info[playerid][pd_faction] == F_ARMY_SF || uniform_on[playerid])
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не солдат Армии СФ, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= army_lv_vehicles[35])
	{
		if(entered_vehicle <= army_lv_vehicles[36])
		{
			if(player_info[playerid][pd_faction] == F_ARMY_LV && player_info[playerid][pd_rank] >= 3)
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вам нужен 3 ранг в армии, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= army_lv_vehicles[0])
	{
		if(entered_vehicle <= army_lv_vehicles[36])
		{
			if(player_info[playerid][pd_faction] == F_ARMY_LV || uniform_on[playerid])
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не cолдат Армии ЛВ, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(IsPlayerInArmy(killerid))
	{
		if(IsPlayerInGang(playerid))
		{
			if(IsPlayerInSquare(playerid, -1523.021118, 275.312866, -1211.021118, 539.312866) || IsPlayerInSquare(playerid, -49.979476, 1695.982177, 414.020507, 2175.982177))
				GivePlayerRankPoint(killerid);
		}
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	helicopter_mission_stage[playerid] = 0;
	army_materials_loading[playerid] = 0;
	uniform_on[playerid] = false;

	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(!IsPlayerInArmy(playerid))
		return 1;


	if(army_uniform[playerid])
		SetPlayerSkin(playerid, 252);


	if(player_info[playerid][pd_faction] == F_ARMY_SF)
		SpawnPlayerAt(playerid, -1346.0748, 492.5634, 11.2027, 1.0545, 0, 0);
	else
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 241.7503, 1852.6790, 8.7578);
		SetPlayerVirtualWorld(playerid, 0);
	}


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnPlayerGreet(playerid, word)
{
	if(word == GREET_OTHER || !IsPlayerInArmy(playerid))
		return 1;


	PlayerEmote(playerid, "отдал(а) воинское приветствие");


	return Y_HOOKS_BREAK_RETURN_0;
}



stock IsPlayerArmyLeader(playerid)
{
	switch(player_info[playerid][pd_leader])
	{
		case F_ARMY_SF, F_ARMY_LV:
			return 1;
	}

	return 0;
}


stock IsPlayerInArmy(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_ARMY_SF, F_ARMY_LV:
				return 1;
		}
	}

	return 0;
}


stock IsPlayerNearMaterialsDepot(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 30.0, 2768.8652, -2456.3130, 13.6432) || IsPlayerInRangeOfPoint(playerid, 30.0, -1731.2516, 118.7760, 3.5547) || IsPlayerInRangeOfPoint(playerid, 30.0, 256.3357, 1414.8756, 10.7075) || IsPlayerInRangeOfPoint(playerid, 30.0, -1046.8665, -670.7180, 32.3516) || IsPlayerInRangeOfPoint(playerid, 30.0, 608.5959, 847.8583, -43.1546) || IsPlayerInRangeOfPoint(playerid, 30.0, -1873.5098, -1720.3622, 21.7500) || IsPlayerInRangeOfPoint(playerid, 30.0, -449.1434, -65.1681, 59.4134) || IsPlayerInRangeOfPoint(playerid, 30.0, 2234.9160, 2771.5859, 10.7043) || IsPlayerInRangeOfPoint(playerid, 30.0, -1979.3334, -2435.7168, 30.6250))
		return 1;

	return 0;
}


stock IsPlayerNearFactory(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 30.0, 2768.8652, -2456.3130, 13.6432) || IsPlayerInRangeOfPoint(playerid, 30.0, -1731.2516, 118.7760, 3.5547))
		return 1;

	return 0;
}



CMD:givemiss(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	switch(player_info[playerid][pd_faction])
	{
		case 3, 19:
		{
			if(player_info[playerid][pd_rank] < 15)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
		}

		default:
			return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	}


	if(!IsPlayerInRangeOfPoint(playerid, 3.0, 1173.1199, 1346.7769, 10.9219))
		return SendClientMessage(playerid, CGRADD, "Вы не у места выдачи пропусков.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /givemiss [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(player_info[target_id][pd_business] != NO_BUSINESS)
		return SendClientMessage(playerid, CGRADD, "Данный игрок бизнесмен");


	if(player_info[target_id][pd_workshop] != 255)
		return SendClientMessage(playerid, CGRADD, "Данный игрок владеет автомастерской");


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_faction] != F_NONE)
		return SendClientMessage(playerid, CGRADD, "Данный игрок уже где-то состоит");


	if(player_info[target_id][pd_warns] != 0)
		return SendClientMessage(playerid, CGRADD, "Нельзя выдать игроку с ограничениями");


	if(player_temp[target_id][pt_pass_faction] != 0)
		return SendClientMessage(playerid, CGRADD, "У игрока уже есть пропуск");


	SendClientMessage(target_id, CBLUEE, "%s выдал вам пропуск. Следуйте на выход.", PlayerName(playerid));


	invite_spawn[target_id] = true;


	format(string, sizeof string, "%s записал(a) %s в состав армии", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	player_temp[target_id][pt_pass_faction] = player_info[playerid][pd_faction];


	return 1;
}


CMD:switchskin(playerid, const params[])
{
	if(!IsPlayerInGang(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);


	if(!army_uniform[playerid])
		return SendClientMessage(playerid, CGRADD, "У вас нет армейской формы");


	new in_gang_zone = IsPlayerInGangTerritory(playerid);

	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		if(in_gang_zone || (IsPlayerInSquare(playerid, gang_zone_info[i][gd_coords][0], gang_zone_info[i][gd_coords][1], gang_zone_info[i][gd_coords][2], gang_zone_info[i][gd_coords][3]) && player_info[playerid][pd_faction] == gang_zone_info[i][gd_owner]))
		{
			if(uniform_on[playerid])
			{
				uniform_on[playerid] = false;


				SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
				SendClientMessage(playerid, CBLUEE, "Вы сняли армейскую форму");
				SetPlayerFactionColor(playerid);


				return 1;
			}


			SendClientMessage(playerid, CBLUEE, "Вы переоделись в армейскую форму");
			SetPlayerSkin(playerid, 287);
			SetPlayerColor(playerid, CGREEN);


			army_uniform[playerid] = false;
			uniform_on[playerid] = true;


			return 1;
		}
	}


	return 1;
}


CMD:carm(playerid, const params[])
{
	if(player_info[playerid][pd_faction] == F_ARMY_LV || uniform_on[playerid] || player_info[playerid][pd_faction] == F_BIKER)
	{
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433)
			return SendClientMessage(playerid, CGRADD, "Вы не в матовозе.");


		Dialog_Show(playerid, Dialog:MaterialsDelivery);


		return 1;
	}

	else if(player_info[playerid][pd_faction] == F_ARMY_SF)
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 548)
			return SendClientMessage(playerid, CGRADD, "Вы не в загрузочном вертолёте.");


		if(helicopter_mission_stage[playerid] != 0)
			return SendClientMessage(playerid, CGRADD, "Миссия уже начата.");


		SetPlayerCP(playerid, -1420.8081, 1485.0721, 11.8084, 12.0);
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Миссия по доставке материалов начата.");
		SendClientMessage(
			playerid,
			-1,
			"Отправляйтесь на корабль, для загрузки материалов. Корабль помечен на карте красным маркером"
		);


		helicopter_mission_stage[playerid] = 1;
	}

	return 1;
}
