#if defined _srl_vehicle_control_included
	#endinput
#endif
#define _srl_vehicle_control_included

#include <YSI_Coding\y_hooks>

static bool:car_theft_mission[MAX_PLAYERS];

new bool:jerrycan_in_vehicle[MAX_VEHICLES];
new vehicle_guns[MAX_VEHICLES][7];
new vehicle_ammo[MAX_VEHICLES][7];



hook OnPlayerReset(playerid)
{
	car_theft_mission[playerid] = false;

	return 1;
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY_FIRE)
	{
		if(IsPlayerInAnyVehicle(playerid))
			callcmd::lock(playerid, "");
	}


	if(newkeys == KEY_SUBMISSION)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
			callcmd::enn(playerid, "");
	}


	if(newkeys == KEY_ANALOG_DOWN)
	{
		if(IsPlayerInAnyVehicle(playerid))
			callcmd::belt(playerid, "");
	}


	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= rent_vehicles_sf_lv[0])
	{
		if(entered_vehicle <= rent_vehicles_sf_lv[15])
		{
			if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
			{
				new
					vehicle_id = GetPlayerVehicleID(playerid),
					vehicle_model = GetVehicleModel(vehicle_id);

				switch(vehicle_model)
				{
					case 401, 405, 426, 466, 475, 492, 500:
					{
						Dialog_Open(
							playerid,
							Dialog:RentCar,
							DIALOG_STYLE_MSGBOX,
							"{30C3F0}Аренда машины",
							"{FFFFFF}Стоимость аренды машины {27F535}10000$",
							"Снять",
							BUTTON_CANCEL
						);
					}

					case 404, 436, 410:
					{
						Dialog_Open(
							playerid,
							Dialog:RentCar,
							DIALOG_STYLE_MSGBOX,
							"{30C3F0}Аренда машины",
							"{FFFFFF}Стоимость аренды машины {27F535}6000$",
							"Снять",
							BUTTON_CANCEL
						);
					}
				}


				TogglePlayerControllable(playerid, false);
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	if(entered_vehicle >= rent_vehicles_ls[0])
	{
		if(entered_vehicle <= rent_vehicles_ls[5])
		{
			if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
			{
				new
					vehicle_id = GetPlayerVehicleID(playerid),
					vehicle_model = GetVehicleModel(vehicle_id);

				switch(vehicle_model)
				{
					case 401, 405, 426:
					{
						Dialog_Open(
							playerid,
							Dialog:RentCar,
							DIALOG_STYLE_MSGBOX,
							"{30C3F0}Аренда машины:",
							"{FFFFFF}Стоимость аренды машины {27F535}10000$",
							"Снять",
							BUTTON_CANCEL
						);
					}

					case 404, 436, 410:
					{
						Dialog_Open(
							playerid,
							Dialog:RentCar,
							DIALOG_STYLE_MSGBOX,
							"{30C3F0}Аренда машины:",
							"{FFFFFF}Стоимость аренды машины {27F535}6000$",
							"Снять",
							BUTTON_CANCEL
						);
					}
				}


				TogglePlayerControllable(playerid, false);
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	return 1;
}


hook OnPlayerSecond(playerid)
{
	RemovePlayerFromCarRoof(playerid);


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	new
		Float:vehicle_health,
		vehicleid = GetPlayerVehicleID(playerid);

	GetVehicleHealth(vehicleid, vehicle_health);

	if(vehicle_health > 400.0)
		return 1;


	GameTextForPlayer(playerid, "~r~ENGINE HAS BROKEN", 4000, 3);
	GetVehicleParamsEx(
		vehicleid,
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);
	SetVehicleParamsEx(
		vehicleid,
		VEHICLE_PARAMS_OFF,
		VEHICLE_PARAMS_OFF,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	if(vehicle_health <= 300.0)
		SetVehicleHealth(vehicleid, 301.0);


	return 1;
}


public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(!is_logged_in[playerid])
		return 1;


	DropLoaderBox(playerid);
	DropMinerCart(playerid);


	weapon_check_delay[playerid] = 10;


	SetVehicleParamsForPlayer(vehicleid, playerid, 0, is_vehicle_locked[vehicleid]);


	return 1;
}


public OnVehicleDeath(vehicleid, killerid)
{
	return 1;
}


public OnPlayerExitVehicle(playerid, vehicleid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	if(IsMotorcycle(vehicleid))
		RemovePlayerAttachedObject(playerid, 3);


	vehicle_hit_count[playerid] = 0;
	truck_hit_count[playerid] = 0;
	weapon_check_delay[playerid] = 7;


	HideSpeedometer(playerid);
	KillTimer(speedometer_timer[playerid]);


	if(car_theft_mission[playerid])
	{
		car_theft_mission[playerid] = false;


		SendClientMessage(playerid, CRED, "Миссия отменена, вы покинули автомобиль.");
	}


	if(Iter_Contains(RacePlayer, playerid))
	{
		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		RemoveVehicleComponent(vehicleid, 1009);
		RemoveVehicle(vehicleid);
		SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы.");
		DisablePlayerRaceCP(playerid);


		race_stage[playerid] = 0;
		race_checkpoint_count[playerid] = 0;


		TogglePlayerControllable(playerid, true);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 831.9918, 1.6614, 1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);
		Iter_Remove(RacePlayer, playerid);
	}


	if(on_air_state[playerid] != 255)
	{
		SendClientMessage(playerid, CBLUEE, "Вы вышли из прямого эфира");


		on_air_state[playerid] = 255;
	}


	if(transport_duty[playerid] == 1)
	{
		Delete3DText(job_labels[playerid][1]);
		SendClientMessage(playerid, CBLUEE, "Рабочий день завершен");


		transport_duty[playerid] = 0;
	}


	if(vehicleid >= mechanic_vehicles[0] && vehicleid <= mechanic_vehicles[12] || vehicleid >= taxi_vehicles[0] && vehicleid <= taxi_vehicles[61] || vehicleid >= bus_vehicles[0] && vehicleid <= bus_vehicles[21])
	{
		is_vehicle_locked[vehicleid] = false;


		UnlockCar(vehicleid);


		vehicle_lock_indicator[vehicleid] = false;
	}


	if(transport_duty[playerid] == 2)
		EndBusWork(playerid);


	return 1;
}


public OnVehicleMod(playerid, vehicleid, componentid)
{
	new string[144];

	if(GetPlayerInterior(playerid) == 0)
	{
		format(string, sizeof string, "[Античит] %s[%i] кикнут 'Тюнинг собейтом'", PlayerName(playerid), playerid);
		SendAdminMessage(CORANGE, string, 1);
		SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9004");
		RemoveVehicleComponent(vehicleid, componentid);
		SetVehicleToRespawn(vehicleid);
		KickPlayerDelayed(playerid);
	}

	return 1;
}


public OnVehicleRespray(playerid, vehicleid, color1, color2)
{
	in_tuning[playerid] = true;

	return 1;
}


public OnVehicleSpawn(vehicleid)
{
	new string[40];

	if(!is_server_vehicle[vehicleid])
	{
		format(string, sizeof string, "[ADM]: ID%i созданная машина автоматом удалена(/veh)", vehicleid);
		SendAdminMessage(CORANGE, string, 1);
		RemoveVehicle(vehicleid);

		return 1;
	}


	RepairHouseCar(vehicleid);


	vehicle_gang_materials[vehicleid] = 0;
	is_vehicle_locked[vehicleid] = false;


	SetVehicleNumberPlate(vehicleid, NAME_SERVER);


	for(new gun_slot = 0; gun_slot < 7; gun_slot++)
	{
		vehicle_guns[vehicleid][gun_slot] = 0;
		vehicle_ammo[vehicleid][gun_slot] = 0;
	}


	if(vehicleid >= mechanic_vehicles[0] && vehicleid <= mechanic_vehicles[12] || vehicleid >= taxi_vehicles[0] && vehicleid <= taxi_vehicles[61] || vehicleid >= bus_vehicles[0] && vehicleid <= bus_vehicles[21])
	{
		is_vehicle_locked[vehicleid] = false;


		UnlockCar(vehicleid);


		vehicle_lock_indicator[vehicleid] = false;
	}


	if(is_stolen_vehicle[vehicleid])
		is_stolen_vehicle[vehicleid] = false;


	if(vehicleid >= school_vehicles[0])
	{
		if(vehicleid <= school_vehicles[9])
			vehicle_fuel[vehicleid] = 100;
	}


	if(vehicleid >= taxi_vehicles[0] && vehicleid <= taxi_vehicles[61] || vehicleid >= hotdog_vehicles[0] && vehicleid <= hotdog_vehicles[6] || vehicleid >= mechanic_vehicles[0] && vehicleid <= mechanic_vehicles[12])
		vehicle_fuel[vehicleid] = 50;


	if(is_robbed_vehicle[vehicleid])
	{
		Delete3DText(robbed_vehicle_label[vehicleid]);


		is_robbed_vehicle[vehicleid] = false;
	}


	return 1;
}


public OnVehicleDamageStatusUpdate(vehicleid, playerid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	new
		Float:car_x,
		Float:car_y,
		Float:car_z,
		Float:vehicle_health;

	GetVehicleHealth(vehicleid, vehicle_health);

	new Float:health;

	GetPlayerHealth(playerid, health);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		vehicle_hit_count[playerid] += 1;


		if(player_info[playerid][pd_job] == JOB_TRUCKER)
		{
			if(trucker_cargo_type[playerid] != 0)
			{
				if(IsTruck(vehicleid))
				{
					truck_hit_count[playerid] += 1;


					if(trucker_cargo_weight[playerid] >= 4)
					{
						if(truck_hit_count[playerid] > 5)
						{
							GetVehiclePos(trucker_trailer[playerid], car_x, car_y, car_z);

							if(IsPlayerInRangeOfPoint(playerid, 30, car_x, car_y, car_z))
							{
								trucker_cargo_weight[playerid] -= 3;


								SendClientMessage(playerid, 0x00D535AA, "{C42100}Вы потеряли часть груза");


								truck_hit_count[playerid] = 0;


								return 1;
							}
						}
					}
				}
			}
		}


		if(player_info[playerid][pd_house] != NO_HOUSE)
		{
			if(player_info[playerid][pd_car_condition] < 1)
			{
				if(vehicleid == house_info[player_info[playerid][pd_house]][hd_car])
				{
					SendClientMessage(playerid, 0xB30000AA, "Ваша машина разбита, вы не можете на ней ездить.");


					vehicle_fuel[vehicleid] = 0;
					player_info[playerid][pd_car_condition] = 0;


					RemovePlayerFromVehicleAC(playerid);


					return 1;
				}
			}
		}


		if(vehicle_hit_count[playerid] > 5)
		{
			if(player_info[playerid][pd_house] != NO_HOUSE)
			{
				if(vehicleid == house_info[player_info[playerid][pd_house]][hd_car])
					player_info[playerid][pd_car_condition] -= 1;


				vehicle_hit_count[playerid] = 0;
			}
		}


		if(!seatbelt[playerid])
			SetPlayerHealthAC(playerid, health - 5.0);
	}


	return 1;
}



stock RemovePlayerFromCarRoof(playerid)
{
	new vehicle_id = GetPlayerSurfingVehicleID(playerid);

	if(vehicle_id == INVALID_VEHICLE_ID || GetVehicleDriver(vehicle_id) == INVALID_PLAYER_ID || IsBoat(vehicle_id))
		return 0;


	switch(GetVehicleModel(vehicle_id))
	{
		case 478, 554:
			return 0;
	}


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);
	GetXYBehindPlayer(playerid, x, y, 2.0);
	SetPlayerPosAC(playerid, x, y, z);


	return 1;
}


stock ResetVehicleData(vehicle_id)
{
	if(is_robbed_vehicle[vehicle_id])
		Delete3DText(robbed_vehicle_label[vehicle_id]);


	is_robbed_vehicle[vehicle_id] = false;
	is_server_vehicle[vehicle_id] = true;
	is_house_vehicle[vehicle_id] = false;
	is_stolen_vehicle[vehicle_id] = false;
	is_vehicle_locked[vehicle_id] = false;
	vehicle_lock_indicator[vehicle_id] = false;
	jerrycan_in_vehicle[vehicle_id] = false;
	vehicle_fuel[vehicle_id] = 50;
	vehicle_gang_materials[vehicle_id] = 0;
	vehicle_army_materials[vehicle_id] = 0;
	helicopter_materials[vehicle_id] = 0;
	fuel_truck_load[vehicle_id] = 0;
	product_vehicle_load[vehicle_id] = 0;


	for(new i = 0; i < 7; i++)
	{
		vehicle_guns[vehicle_id][i] = 0;
		vehicle_ammo[vehicle_id][i] = 0;
	}


	return 1;
}


stock RemoveVehicle(vehicle_id)
{
	if(!IsValidVehicle(vehicle_id))
		return 0;


	ResetVehicleData(vehicle_id);
	Iter_Remove(RaceVehicle, vehicle_id);


	return DestroyVehicle(vehicle_id);
}


stock UnlockCar(car_id)
{
	vehicle_lock_indicator[car_id] = false;
	is_vehicle_locked[car_id] = false;


	GetVehicleParamsEx(
		car_id,
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);
	SetVehicleParamsEx(
		car_id,
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		0,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	foreach(new i : Player)
		SetVehicleParamsForPlayer(car_id, i, 0, 0);


	return 1;
}


stock LockCar(car_id)
{
	is_vehicle_locked[car_id] = true;


	foreach(new i : Player)
		SetVehicleParamsForPlayer(car_id, i, 0, 1);
}


stock SyncLockedDoors(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		foreach(new i : Vehicle)
		{
			if(is_vehicle_locked[i])
				SetVehicleParamsForPlayer(i, playerid, 0, 1);
		}
	}

	return 1;
}


stock ResetPlayerCarDamage(playerid)
{
	player_info[playerid][pd_car_damage][0] = 0;
	player_info[playerid][pd_car_damage][1] = 0;
	player_info[playerid][pd_car_damage][2] = 0;
	player_info[playerid][pd_car_damage][3] = 0;

	return 0;
}



DialogResponse:GetWeaponSelect(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		gun,
		ammo;

	if(!response)
		return 1;


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_materials] < 100)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 24;
			ammo = 50;
			player_info[playerid][pd_materials] -= 100;
		}

		case 1:
		{
			if(player_info[playerid][pd_materials] < 100)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 25;
			ammo = 50;
			player_info[playerid][pd_materials] -= 100;
		}

		case 2:
		{
			if(player_info[playerid][pd_materials] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 31;
			ammo = 100;
			player_info[playerid][pd_materials] -= 200;
		}

		case 3:
		{
			if(player_info[playerid][pd_materials] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 30;
			ammo = 100;
			player_info[playerid][pd_materials] -= 200;
		}

		case 4:
		{
			if(player_info[playerid][pd_materials] < 400)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 29;
			ammo = 200;
			player_info[playerid][pd_materials] -= 400;
		}

		case 5:
		{
			if(player_info[playerid][pd_materials] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, MSG_NO_MATERIALS);


			gun = 23;
			ammo = 100;
			player_info[playerid][pd_materials] -= 200;
		}
	}


	ApplyAnimation(playerid, "GHETTO_DB", "GDB_Car_SMO", 4.0, false, false, false, false, 0, SYNC_ALL);
	SetTimerEx("ClearPlayerAnimation", 3000, false, "i", playerid);
	GivePlayerWeaponAC(playerid, gun, ammo);
	SetPlayerChatBubble(playerid, "сделал(а) себе оружие", CPURPLE, 20.0, 10000);
	format(string, sizeof string, "%s сделал(а) себе оружие", PlayerName(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


DialogResponse:TrunkMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new vehicle_id = GetNearestCar(playerid);

	if(vehicle_id <= 0)
		return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");


	switch(listitem)
	{
		case 0:
		{
			if(jerrycan_in_vehicle[vehicle_id])
			{
				if(jerrycan[playerid])
					return SendClientMessage(playerid, CGRADD, "У вас уже есть канистра.");


				jerrycan[playerid] = true;


				ApplyAnimation(playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0, SYNC_ALL);
				SetPlayerAttachedObject(
					playerid,
					0,
					1650,
					6,
					0.085137,
					0.025393,
					0.000000,
					349.523437,
					281.280456,
					0.000000,
					1.000000,
					1.000000,
					1.000000
				);
				SendClientMessage(playerid, CBLUEE, "Вы взяли канистру из багажника");
				SetVehicleParamsEx(
					vehicle_id,
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					1,
					vehicle_objective
				);


				jerrycan_in_vehicle[vehicle_id] = false;


				return 1;
			}
			else
			{
				if(!jerrycan[playerid])
					return SendClientMessage(playerid, CGRADD, "У вас нет канистры");


				jerrycan[playerid] = false;


				ApplyAnimation(playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0, SYNC_ALL);


				jerrycan_in_vehicle[vehicle_id] = true;


				SendClientMessage(playerid, CBLUEE, "Вы положили канистру в багажник");
				SetVehicleParamsEx(
					vehicle_id,
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					1,
					vehicle_objective
				);
				RemovePlayerAttachedObject(playerid, 0);


				return 1;
			}
		}

		case 1:
		{
			new gun_name[20];

			SendClientMessage(playerid, CBLUEE, "В багажнике:");


			for(new gun_slot = 0; gun_slot < 7; gun_slot++)
			{
				switch(vehicle_guns[vehicle_id][gun_slot])
				{
					case 31:
						gun_name = "M4";

					case 30:
						gun_name = "AK47";

					case 25:
						gun_name = "Shotgun";

					case 29:
						gun_name = "MP5";

					case 24:
						gun_name = "Deagle";

					case 33:
						gun_name = "Rifle";

					case 23:
						gun_name = "SDPistol";

					default:
						gun_name = "Предмет";
				}


				SendClientMessage(playerid, -1, "- %s: %i п.", gun_name, vehicle_ammo[vehicle_id][gun_slot]);
			}


			return 1;
		}

		case 2:
		{
			new weapons[7][2];

			for(new gun_slot = 0; gun_slot < 7; gun_slot++)
			{
				GetPlayerWeaponData(playerid, WEAPON_SLOT:gun_slot, WEAPON:weapons[gun_slot][0], weapons[gun_slot][1]);

				if(vehicle_guns[vehicle_id][gun_slot] == 0)
					vehicle_guns[vehicle_id][gun_slot] = weapons[gun_slot][0];


				vehicle_ammo[vehicle_id][gun_slot] += weapons[gun_slot][1];
			}


			ApplyAnimation(playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0, SYNC_ALL);
			GameTextForPlayer(playerid, "~y~You put a gun", 3000, GAME_TEXT_NOTICE);
			ResetPlayerWeaponsAC(playerid);
			SetVehicleParamsEx(
				vehicle_id,
				vehicle_engine,
				vehicle_lights,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				1,
				vehicle_objective
			);


			return 1;
		}

		case 3:
		{
			for(new gun_slot = 0; gun_slot < 7; gun_slot++)
			{
				GivePlayerWeaponAC(playerid, vehicle_guns[vehicle_id][gun_slot], vehicle_ammo[vehicle_id][gun_slot]);


				vehicle_guns[vehicle_id][gun_slot] = 0;
				vehicle_ammo[vehicle_id][gun_slot] = 0;
			}


			ApplyAnimation(playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0, SYNC_ALL);
			GameTextForPlayer(playerid, "~g~You get a gun", 3000, GAME_TEXT_NOTICE);
			SetVehicleParamsEx(
				vehicle_id,
				vehicle_engine,
				vehicle_lights,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				1,
				vehicle_objective
			);


			return 1;
		}

		case 4:
		{
			SetVehicleParamsEx(
				vehicle_id,
				vehicle_engine,
				vehicle_lights,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				0,
				vehicle_objective
			);
		}
	}


	return 1;
}


DialogCreate:ManageMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ManageMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Управление:",
		"- {1BE02B}Завести {FFFFFF}двигатель\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}капот\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}багажник\n- INFO",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:ManageMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	GetVehicleParamsEx(
		GetPlayerVehicleID(playerid),
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	switch(listitem)
	{
		case 0:
		{
			SetVehicleParamsEx(
				GetPlayerVehicleID(playerid),
				1,
				1,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				vehicle_boot,
				vehicle_objective
			);
		}

		case 1:
		{
			if(vehicle_bonnet == 1)
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					0,
					vehicle_boot,
					vehicle_objective
				);
			}
			else
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					1,
					vehicle_boot,
					vehicle_objective
				);
			}
		}

		case 2:
		{
			if(vehicle_boot == 1)
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					0,
					vehicle_objective
				);
			}
			else
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					vehicle_engine,
					vehicle_lights,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					1,
					vehicle_objective
				);
			}
		}

		case 3:
		{
			Dialog_Message(
				playerid,
				"{30C3F0}Управление:",
				"{96ED2B}Кнопки:\n{6D68ED}Л.АLT {FFFFFF}- открыть или закрыть двери (для личных авто)\n{6D68ED}NUM 2 {FFFFFF}- пристегнуть или растегнуть ремень безопасности\n\n{96ED2B}Индикаторы спидометра:\n{FFFFFF}KPH - измерениие скорости в км/ч\n{278F3F}][ {FFFFFF}- двери автомобиля открыты\n{FF0000}[] {FFFFFF}- двери автомобиля закрыты\n{40ED43}BELT {FFFFFF}- ремень пристёгнут\n{FF0000}BELT {FFFFFF}- ремень расстёгнут\n{CAD67E}LIGHT {FFFFFF}- индикатор фар",
				BUTTON_OK
			);

			return 1;
		}
	}


	return 1;
}


DialogResponse:RentCar(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		vehicle_id = GetPlayerVehicleID(playerid),
		vehicle_model = GetVehicleModel(vehicle_id);

	if(response)
	{
		switch(vehicle_model)
		{
			case 401, 405, 426, 466, 475, 492, 500, 506:
			{
				if(player_info[playerid][pd_cash] < 10000)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				GivePlayerMoneyAC(playerid, -10000);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				TogglePlayerControllable(playerid, true);
				SendClientMessage(playerid, CBLUEE, "Вы арендовали машину в автосалоне San Andreas");


				return 1;
			}

			case 420:
			{
				if(player_info[playerid][pd_cash] < 250)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				GivePlayerMoneyAC(playerid, -250);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				TogglePlayerControllable(playerid, true);
				SendClientMessage(playerid, CBLUEE, "Вы арендовали такси за 250$");


				return 1;
			}

			case 404, 436, 410:
			{
				if(player_info[playerid][pd_cash] < 6000)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				GivePlayerMoneyAC(playerid, -6000);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				SendClientMessage(playerid, CBLUEE, "Вы арендовали машину в автосалоне San Andreas");
				TogglePlayerControllable(playerid, true);


				return 1;
			}

			case 515, 403, 514:
			{
				if(player_info[playerid][pd_cash] < 1000)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				GivePlayerMoneyAC(playerid, -1000);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				TogglePlayerControllable(playerid, true);
				SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за $1000");
				SendClientMessage(
					playerid,
					0x00D900C8,
					"Езжайте на один из заводов (/GPS - По работе - Дальнобойщики), для того, чтобы получить товар (/tload)"
				);
				SendClientMessage(
					playerid,
					CBLUEE,
					"Продать товар можно в одном из Портов в Лос Сантос или Сан Фиерро (/tunload)"
				);
				SendClientMessage(
					playerid,
					CBLUEE,
					"Ваш навык (/tskill) повышается, если купленный товар, вы продадите дороже, чем купили (/tmonitor)"
				);


				return 1;
			}

			case 588, 438:
			{
				if(player_info[playerid][pd_cash] < 500)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				Delete3DText(job_labels[playerid][1]);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				TogglePlayerControllable(playerid, true);
				GivePlayerMoneyAC(playerid, -500);
				SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за 500$");


				return 1;
			}

			case 525:
			{
				if(player_info[playerid][pd_cash] < 500)
				{
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					RemovePlayerFromVehicleAC(playerid);
					TogglePlayerControllable(playerid, true);

					return 1;
				}


				GivePlayerMoneyAC(playerid, -500);


				rented_vehicle[playerid] = GetPlayerVehicleID(playerid);


				TogglePlayerControllable(playerid, true);
				SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за 500$");
				SendClientMessage(
					playerid,
					0x00D900C8,
					"Подсказка: Для того, чтобы начать работу, подпишите контракт с заправкой (( /mcontract ))"
				);


				return 1;
			}
		}
	}
	else
	{
		RemovePlayerFromVehicleAC(playerid);
		TogglePlayerControllable(playerid, true);

		return 1;
	}

	return 1;
}



CMD:trunk(playerid, const params[])
{
	new
		string[256],
		vehicle_id = GetNearestCar(playerid);

	if(IsMotorcycle(vehicle_id))
		return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);


	if(IsVehicleWithoutSpeedometer(vehicle_id))
		return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");


	if(vehicle_id <= 0)
		return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");


	if(is_vehicle_locked[vehicle_id])
		return SendClientMessage(playerid, CBLUEE, "Данная машина закрыта");


	new text[30];

	if(jerrycan_in_vehicle[vehicle_id])
		text = "Достать";
	else
		text = "Положить";


	format(
		string,
		sizeof string,
		"%s канистру\nОбыскать\n- Спрятать всё оружие\n- Вытащить всё оружие\nЗакрыть багажник",
		text
	);
	Dialog_Open(playerid, Dialog:TrunkMenu, DIALOG_STYLE_LIST, "{30C3F0}Багажник:", string, BUTTON_OK, BUTTON_HIDE);


	return 1;
}


CMD:enn(playerid, const params[])
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481)
		return 1;


	new
		Float:health,
		vehicle_id;

	vehicle_id = GetPlayerVehicleID(playerid);

	GetVehicleHealth(vehicle_id, health);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(health <= 400.0)
		{
			SendClientMessage(playerid, 0xB70000AA, "Двигатель не заводится");
			SendClientMessage(
				playerid,
				CGREEN,
				"{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста"
			);

			return 1;
		}
	}


	GetVehicleParamsEx(
		GetPlayerVehicleID(playerid),
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	if(GetPlayerVehicleID(playerid) == INVALID_VEHICLE_ID)
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(vehicle_engine == 0)
		{
			if(IsPlane(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					1,
					1,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					vehicle_boot,
					vehicle_objective
				);

				return 1;
			}


			if(IsMotorcycle(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					1,
					1,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					vehicle_boot,
					vehicle_objective
				);

				return 1;
			}


			SetVehicleParamsEx(
				GetPlayerVehicleID(playerid),
				1,
				1,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				vehicle_boot,
				vehicle_objective
			);


			return 1;
		}
		else
		{
			SetVehicleParamsEx(
				GetPlayerVehicleID(playerid),
				0,
				0,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				vehicle_boot,
				vehicle_objective
			);

			return 1;
		}
	}


	return 1;
}


CMD:en(playerid, const params[])
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481)
		return 1;


	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);


	new
		Float:health,
		vehicle_id;

	vehicle_id = GetPlayerVehicleID(playerid);

	GetVehicleHealth(vehicle_id, health);


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(health <= 400.0)
		{
			SendClientMessage(playerid, 0xB70000AA, "Двигатель не заводится");
			SendClientMessage(
				playerid,
				CGREEN,
				"{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста"
			);

			return 1;
		}
	}


	GetVehicleParamsEx(
		GetPlayerVehicleID(playerid),
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);


	if(GetPlayerVehicleID(playerid) == INVALID_VEHICLE_ID)
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(vehicle_engine == 0)
		{
			if(IsPlane(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					1,
					1,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					vehicle_boot,
					vehicle_objective
				);

				return 1;
			}


			if(IsMotorcycle(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(
					GetPlayerVehicleID(playerid),
					1,
					1,
					vehicle_alarm,
					vehicle_doors,
					vehicle_bonnet,
					vehicle_boot,
					vehicle_objective
				);

				return 1;
			}


			Dialog_Show(playerid, Dialog:ManageMenu);


			return 1;
		}
		else
		{
			SetVehicleParamsEx(
				GetPlayerVehicleID(playerid),
				0,
				0,
				vehicle_alarm,
				vehicle_doors,
				vehicle_bonnet,
				vehicle_boot,
				vehicle_objective
			);

			return 1;
		}
	}


	return 1;
}


CMD:block(playerid, const params[])
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


	if(player_info[playerid][pd_job] != JOB_BUS)
		return SendClientMessage(playerid, CGRADD, "Вы не водитель автобуса.");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 431)
		return SendClientMessage(playerid, CGRADD, "Вы не в автобусе.");


	new lock_status = is_vehicle_locked[GetPlayerVehicleID(playerid)];

	switch(lock_status)
	{
		case 0:
		{
			GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
			LockCar(GetPlayerVehicleID(playerid));


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = true;
			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = true;


			PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
		}

		case 1:
		{
			GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = false;


			UnlockCar(GetPlayerVehicleID(playerid));


			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = false;


			PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


			return 1;
		}
	}


	return 1;
}


CMD:tlock(playerid, const params[])
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


	if(player_info[playerid][pd_job] != JOB_TAXI)
		return SendClientMessage(playerid, CGRADD, "Вы не таксист.");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 420)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине таксиста.");


	if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
	{
		if(transport_duty[playerid] == 0)
		{
			TogglePlayerControllable(playerid, false);
			Dialog_Open(
				playerid,
				Dialog:RentCar,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Аренда такси:",
				"{FFFFFF}Стоимость аренды такси {3FEB1C}250$",
				"Снять",
				BUTTON_CANCEL
			);

			return 1;
		}
	}


	new lock_status = is_vehicle_locked[GetPlayerVehicleID(playerid)];

	switch(lock_status)
	{
		case 0:
		{
			GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
			LockCar(GetPlayerVehicleID(playerid));


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = true;
			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = true;


			PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
		}

		case 1:
		{
			GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = false;


			UnlockCar(GetPlayerVehicleID(playerid));


			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = false;


			PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


			return 1;
		}
	}


	return 1;
}


CMD:mlock(playerid, const params[])
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы должны быть за рулем");


	if(player_info[playerid][pd_job] != JOB_MECHANIC)
		return SendClientMessage(playerid, CGRADD, "Вы не механик.");


	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
		return SendClientMessage(playerid, CGRADD, "Вы не в машине механика.");


	new lock_status = is_vehicle_locked[GetPlayerVehicleID(playerid)];

	switch(lock_status)
	{
		case 0:
		{
			GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
			LockCar(GetPlayerVehicleID(playerid));


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = true;
			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = true;


			PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
		}

		case 1:
		{
			GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);


			is_vehicle_locked[GetPlayerVehicleID(playerid)] = false;


			UnlockCar(GetPlayerVehicleID(playerid));


			vehicle_lock_indicator[GetPlayerVehicleID(playerid)] = false;


			PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


			return 1;
		}
	}


	return 1;
}


CMD:lock(playerid, const params[])
{
	new
		house = player_info[playerid][pd_house],
		car_id;

	if(player_info[playerid][pd_house] == NO_HOUSE)
		return 1;


	if(house_info[house][hd_car] <= 0)
		return SendClientMessage(playerid, CGRADD, "У вас нет машины.");


	car_id = player_info[playerid][pd_house] + 1;


	if(house_info[house][hd_car] != 299)
		car_id = house_info[house][hd_car];


	new
		lock_status = is_vehicle_locked[car_id],
		Float:car_x,
		Float:car_y,
		Float:car_z;

	GetVehiclePos(car_id, car_x, car_y, car_z);


	if(is_stolen_vehicle[house_info[house][hd_car]])
		return SendClientMessage(playerid, CGRADD, "Машина закрыта. Выкупите её");


	switch(lock_status)
	{
		case 0:
		{
			if(IsPlayerInRangeOfPoint(playerid, 4.0, car_x, car_y, car_z))
			{
				if(house_info[house][hd_car] == car_id)
				{
					GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
					LockCar(house_info[house][hd_car]);


					is_vehicle_locked[house_info[house][hd_car]] = true;


					if(IsMotorcycle(house_info[house][hd_car]))
						SetPlayerChatBubble(playerid, "закрыл(а) мотоцикл", CPURPLE, 20.0, 10000);
					else
						SetPlayerChatBubble(playerid, "закрыл(а) автомобиль", CPURPLE, 20.0, 10000);


					vehicle_lock_indicator[house_info[house][hd_car]] = true;
				}
			}
		}

		case 1:
		{
			if(IsPlayerInRangeOfPoint(playerid, 4.0, car_x, car_y, car_z))
			{
				if(house_info[house][hd_car] == car_id)
				{
					GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);


					if(IsMotorcycle(house_info[house][hd_car]))
						SetPlayerChatBubble(playerid, "открыл(а) мотоцикл", CPURPLE, 20.0, 10000);
					else
						SetPlayerChatBubble(playerid, "открыл(а) автомобиль", CPURPLE, 20.0, 10000);


					is_vehicle_locked[house_info[house][hd_car]] = false;


					UnlockCar(house_info[house][hd_car]);


					vehicle_lock_indicator[house_info[house][hd_car]] = false;


					return 1;
				}
			}
		}
	}


	return 1;
}


alias:belt("remen")
CMD:belt(playerid, const params[])
{
	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);


	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		return 1;


	if(IsBoat(GetPlayerVehicleID(playerid)))
		return 1;


	if(!seatbelt[playerid])
	{
		seatbelt[playerid] = true;
		report_flood_delay[playerid] = gettime() + 3;


		if(IsMotorcycle(GetPlayerVehicleID(playerid)))
		{
			SetPlayerAttachedObject(
				playerid,
				3,
				18645,
				2,
				0.070000,
				0.000000,
				0.000000,
				88.000000,
				75.000000,
				0.000000
			);
			SetPlayerChatBubble(playerid, "надел(а) шлем", CPURPLE, 15.0, 100);
			GameTextForPlayer(playerid, "~g~Wearing a Helmet", 5000, GAME_TEXT_NOTICE);

			return 1;
		}
		else
		{
			GameTextForPlayer(playerid, "~g~Belt Fastened", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "пристегнул(а) ремень безопасности", CPURPLE, 15.0, 1000);

			return 1;
		}
	}
	else
	{
		seatbelt[playerid] = false;


		if(IsMotorcycle(GetPlayerVehicleID(playerid)))
		{
			RemovePlayerAttachedObject(playerid, 3);
			GameTextForPlayer(playerid, "~r~Helmet Shot", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "снял(а) шлем", CPURPLE, 15.0, 100);

			return 1;
		}
		else
		{
			GameTextForPlayer(playerid, "~r~Belt Unfastened", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "расстегнул(а) ремень безопасности", CPURPLE, 15.0, 1000);

			return 1;
		}
	}
}


CMD:eject(playerid, const params[])
{
	new target_id;

	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы должны быть в машине.");


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, CGRADD, "Вы не водитель.");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /eject [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, "Вы не можете выкинуть из машины себя.");


	if(IsPlayerInVehicle(target_id, GetPlayerVehicleID(playerid)))
	{
		SendClientMessage(playerid, CBLUEE, "Вы выкинули из машины %s.", PlayerName(target_id));
		SendClientMessage(target_id, CBLUEE, "%s выкинул(а) вас из машины.", PlayerName(playerid));
		RemovePlayerFromVehicleAC(target_id);

		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Данный игрок не в вашей машине.");
}
