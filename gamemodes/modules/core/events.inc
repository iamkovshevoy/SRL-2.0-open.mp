#if defined _srl_core_events_included
	#endinput
#endif
#define _srl_core_events_included

new player_ammo[MAX_PLAYERS];

new starter_skins_male[7][1] =
{
	{134},
	{50},
	{66},
	{32},
	{52},
	{26},
	{1}
};

new starter_skins_female[4][1] =
{
	{90},
	{55},
	{63},
	{138}
};



public OnPlayerConnect(playerid)
{
	static last_session_id;

	player_session_id[playerid] = ++last_session_id;


	ResetPlayerState(playerid);
	CallLocalFunction("OnPlayerReset", "i", playerid);


	saved_values_ready[playerid] = false;


	DestroySpeedometer(playerid);
	CreateSpeedometer(playerid);
	SendClientMessage(playerid, 0xD2D200AA, " Добро пожаловать на "NAME_SERVER"");
	GetPlayerName(playerid, player_info[playerid][pd_name], MAX_PLAYER_NAME);
	CheckPlayerConnection(playerid);
	CheckPlayerBan(playerid);
	TextDrawShowForPlayer(playerid, logo_text_draw);
	SetPlayerColor(playerid, CGREY);


	if(restart_time > 0)
	{
		SendClientMessage(
			playerid,
			CORANGE,
			"Внимание! На сервере скоро произойдёт рестарт. Рекомендуем покинуть сервер на 2 минуты"
		);
		KickPlayerDelayed(playerid);

		return 1;
	}


	login_wait_time[playerid] = 1;


	ResetPlayerData(playerid);
	RemoveMapBuildings(playerid);
	ResetPlayerCarDamage(playerid);


	for(new s = 1; s < sizeof gang_zone_info; s++)
		GangZoneShowForPlayer(playerid, gang_zone_info[s][gd_id], GetGangZoneColor(s));


	GangZoneShowForPlayer(playerid, army_lv_zone, CYELLOW2);
	GangZoneShowForPlayer(playerid, army_sf_zone, CYELLOW2);
	GangZoneShowForPlayer(playerid, grove_zone, 0x009F00AA);
	GangZoneShowForPlayer(playerid, ballas_zone, 0xC044C7AA);
	GangZoneShowForPlayer(playerid, aztecas_zone, 0x02B9AFAA);
	GangZoneShowForPlayer(playerid, vagos_zone, 0xB9B900AA);
	GangZoneShowForPlayer(playerid, rifa_zone, 0x0076AEAA);
	GangZoneShowForPlayer(playerid, biker_zone[0], 1445735634);
	GangZoneShowForPlayer(playerid, biker_zone[1], 1445735634);

	new name[MAX_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);

	if(Account_Exists(name))
		player_temp[playerid][pt_account_exists] = true;
	else
		player_temp[playerid][pt_account_exists] = false;


	return 1;
}


public OnPlayerDisconnect(playerid, reason)
{
	DestroySpeedometer(playerid);
	DisablePlayerCP(playerid);
	DisablePlayerRaceCP(playerid);


	connect_checks {playerid} = 0;


	KillTimer(speedometer_timer[playerid]);


	login_wait_time[playerid] = 0;


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SetVehicleToRespawn(GetPlayerVehicleID(playerid));


	if(GetPlayerSkin(playerid) == player_info[playerid][pd_skin][0])
		player_info[playerid][pd_skin][2] = 1;


	if(GetPlayerSkin(playerid) == player_info[playerid][pd_skin][1])
		player_info[playerid][pd_skin][2] = 2;


	SavePlayer(playerid);
	ResetPlayerData(playerid);
	ResetPlayerState(playerid);
	CallLocalFunction("OnPlayerReset", "i", playerid);


	return 1;
}


public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(!IsPlayerConnected(killerid))
	{
		DisablePlayerCP(playerid);


		checkpoint_active[playerid] = false;


		return 1;
	}


	if(!CallLocalFunction("OnPlayerKill", "ii", playerid, killerid))
		return 1;


	if(IsPlayerInGang(killerid))
	{
		if(IsPlayerInGang(playerid))
			return 1;
	}


	if(IsPlayerInMafia(killerid))
	{
		if(IsPlayerInMafia(playerid))
			return 1;
	}


	if(player_info[killerid][pd_jailed] > 0 || Iter_Contains(PaintballPlayer, killerid) || IsPlayerInLawFaction(killerid))
	{
	}
	else
	{
		if(GetPlayerState(killerid) == PLAYER_STATE_DRIVER)
		{
			if(GetVehicleModel(GetPlayerVehicleID(killerid)) == 432)
				return 1;
		}


		if(kickbox_training[killerid])
			return 1;


		if(player_info[killerid][pd_wanted_level] > 6)
			player_info[killerid][pd_wanted_level] = 6;


		if(player_info[killerid][pd_wanted_level] < 6)
			player_info[killerid][pd_wanted_level] += 3;


		AddPlayerCrime(killerid, "Неизвестный", "Убийство человека");
	}


	DisablePlayerCP(playerid);


	checkpoint_active[playerid] = false;


	return 1;
}


public OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!IsPlayerConnected(playerid))
		return 1;


	if(player_info[playerid][pd_admin_level] >= 1)
	{
		if(!admin_access[playerid])
			return callcmd::alogin(playerid, "");
	}


	if(checkpoint_active[playerid])
	{
		GameTextForPlayer(playerid, "~r~Point is reached", 3000, 1);


		checkpoint_active[playerid] = false;


		DisablePlayerCP(playerid);
		TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][6]);
	}


	if(!CallLocalFunction("OnMissionPoint", "i", playerid))
		return 1;


	if(!keep_checkpoint[playerid])
		DisablePlayerCP(playerid);


	CallLocalFunction("OnWorkPoint", "i", playerid);


	return 1;
}


public OnPlayerExitedMenu(playerid)
{
	ShowMenuForPlayer(GetPlayerMenu(playerid), playerid);

	return 1;
}


public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(!IsPlayerConnected(playerid))
		return 1;


	if(!is_logged_in[playerid])
		return KickPlayerDelayed(playerid);


	new
		entered_vehicle = GetPlayerVehicleID(playerid),
		string[90];

	if(oldstate == PLAYER_STATE_DRIVER)
	{
		vehicle_hit_count[playerid] = 0;
		truck_hit_count[playerid] = 0;
		weapon_check_delay[playerid] = 7;


		HideSpeedometer(playerid);
		KillTimer(vehicle_remove_timer[playerid]);


		player_worlds[playerid][0] = 0;
		player_worlds[playerid][1] = 0;
		player_worlds[playerid][2] = 0;


		KillTimer(speedometer_timer[playerid]);


		seatbelt[playerid] = false;
	}


	if(oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER)
	{
		if(hijack_mission[playerid])
		{
			DisablePlayerCP(playerid);


			hijack_mission[playerid] = false;
		}


		if(taxi_driver[playerid] != NO_TARGET)
		{
			if(map_point_set[playerid])
				Dialog_Show(playerid, Dialog:TaxiMenu);


			map_point_set[playerid] = false;
		}


		weapon_check_delay[playerid] = 7;
	}


	if(newstate == PLAYER_STATE_ONFOOT)
	{
		CallLocalFunction("OnPlayerOnFoot", "i", playerid);

		return 1;
	}


	if(newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
	{
		weapon_check_delay[playerid] = 7;

		new model = GetVehicleModel(entered_vehicle);

		switch(model)
		{
			case 592, 577, 511, 512, 520, 593, 553, 476, 519, 460, 513, 548, 425, 417, 487, 488, 497, 563, 447, 469:
				allowed_weapons[playerid][46] = 1;

			case 457:
				allowed_weapons[playerid][2] = 1;

			case 596, 597, 598, 599:
				allowed_weapons[playerid][25] = 1;
		}


		if(is_vehicle_locked[entered_vehicle])
		{
			if(IsMotorcycle(GetPlayerVehicleID(playerid)))
				SendClientMessage(playerid, CBLUEE, "Данный мотоцикл закрыт");
			else
				SendClientMessage(playerid, CBLUEE, "Данная машина закрыта");


			RemovePlayerFromVehicleAC(playerid);


			return 1;
		}


		new weapons[7][2];

		for(new gun_slot = 0; gun_slot < 7; gun_slot++)
		{
			GetPlayerWeaponData(playerid, WEAPON_SLOT:gun_slot, WEAPON:weapons[gun_slot][0], weapons[gun_slot][1]);


			if(player_info[playerid][pd_gun_skill][2] < 100)
			{
				if(weapons[gun_slot][0] == 29)
					SetPlayerArmedWeapon(playerid, WEAPON:0);
			}


			if(player_info[playerid][pd_gun_skill][4] < 100)
			{
				if(weapons[gun_slot][0] == 31)
					SetPlayerArmedWeapon(playerid, WEAPON:0);
			}


			if(player_info[playerid][pd_gun_skill][3] >= 100)
				continue;


			if(weapons[gun_slot][0] != 30)
				continue;


			SetPlayerArmedWeapon(playerid, WEAPON:0);
		}
	}


	if(newstate == PLAYER_STATE_PASSENGER)
	{
		foreach(new i : Player)
		{
			if(!IsPlayerInVehicle(i, entered_vehicle))
				continue;


			if(GetPlayerState(i) != PLAYER_STATE_DRIVER)
				continue;


			if(transport_duty[i] == 0)
				continue;


			if(transport_duty[i] == 2)
			{
				format(string, sizeof string, "%s показал(a) свой проездной %s'у", PlayerName(playerid), PlayerName(i));
				SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

				return 1;
			}


			if(transport_duty[i] == 1)
			{
				SendClientMessage(playerid, CBLUEE, "Вы сели в такси, по окончанию поездки оцените работу таксиста");
				SendClientMessage(
					playerid,
					CBLUEE,
					"Чтобы проложить путь водителю, отметьте пункт вашего назначения на карте красной меткой"
				);
				SendClientMessage(i, CBLUEE, "Внимание! Пасcажир %s сел в ваше такси", PlayerName(playerid));


				taxi_driver[playerid] = i;


				return 1;
			}
		}
	}


	if(newstate == PLAYER_STATE_DRIVER)
	{
		if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		{
			if(player_worlds[playerid][0] != 0)
				return 1;


			if(player_worlds[playerid][1] != 0)
				return 1;


			if(player_worlds[playerid][2] != 0)
				return 1;


			KillTimer(speedometer_timer[playerid]);


			speedometer_timer[playerid] = SetTimerEx("SpeedometerTimer", 400, true, "i", playerid);
		}


		if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481)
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


		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 481 || GetVehicleModel(GetPlayerVehicleID(playerid)) != 509 || GetVehicleModel(GetPlayerVehicleID(playerid)) != 510)
		{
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

			if(vehicle_engine == 1)
			{
			}
			else
			{
				SendClientMessage(
					playerid,
					0x00FF00AA,
					"{07F72B}Чтобы завести двигатель нажмите на клавишу {FFF714}'2'{07F72B} или откройте меню {FFF714}'/en'"
				);
			}
		}


		if(taking_lesson[playerid])
		{
			if(lesson_car[playerid])
			{
				new
					vehicle_id = GetPlayerVehicleID(playerid),
					car_model = GetVehicleModel(vehicle_id);

				if(car_model != 426)
				{
					SendClientMessage(
						playerid,
						0xB30000AA,
						"Автосдача прекращена, данная машина не предназначена для сдачи экзамена"
					);
					DisablePlayerRaceCP(playerid);


					taking_lesson[playerid] = false;
					lesson_car[playerid] = false;


					DisablePlayerRaceCP(playerid);
				}
			}
		}


		if(GetPlayerDrunkLevel(playerid) > 2000)
		{
			SendClientMessage(
				playerid,
				CLIGHTGREEN,
				"В таком состояние желательно не садитесь за руль, вы можете быть оштрафованы"
			);
		}


		if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
			ShowSpeedometer(playerid);


		if(vehicle_fuel[GetPlayerVehicleID(playerid)] <= 0)
		{
			if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
			{
				vehicle_fuel[GetPlayerVehicleID(playerid)] = 0;


				GameTextForPlayer(playerid, "~r~No Fuel ~w~In Car", 1000, 3);
				SendClientMessage(
					playerid,
					CGREEN,
					"{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста"
				);
				SendClientMessage(
					playerid,
					CGREEN,
					"{1CF211}Если у вас есть канистра с бензином, введите {FFFFFF}(( /fillcar ))"
				);
			}
		}


		if(IsCarLicenseRequired(GetPlayerVehicleID(playerid)))
		{
			if(!player_info[playerid][pd_drive_license])
			{
				if(!taking_lesson[playerid])
				{
					SendClientMessage(
						playerid,
						CGRADD,
						"У вас нет водительских прав! (/GPS » Важные места » Автошкола)"
					);
					RemovePlayerFromVehicleAC(playerid);

					return 1;
				}
			}
		}


		if(IsBoat(GetPlayerVehicleID(playerid)))
		{
			if(!player_info[playerid][pd_boat_license])
			{
				SendClientMessage(
					playerid,
					CGRADD,
					" У вас нет лицензии на водный транспорт! (/GPS » Важные места » Автошкола)"
				);
				RemovePlayerFromVehicleAC(playerid);

				return 1;
			}
		}


		if(IsPlane(GetPlayerVehicleID(playerid)))
		{
			if(!player_info[playerid][pd_fly_license])
			{
				if(!taking_lesson[playerid])
				{
					SendClientMessage(
						playerid,
						CGRADD,
						" У вас нет лицензии на воздушный транспорт! (/GPS » Важные места » Автошкола)"
					);
					RemovePlayerFromVehicleAC(playerid);

					return 1;
				}
			}
		}


		if(Iter_Contains(RacePlayer, playerid))
			return 1;


		if(player_info[playerid][pd_house] != NO_HOUSE)
		{
			if(entered_vehicle == house_info[player_info[playerid][pd_house]][hd_car])
				return 1;
		}


		if(IsHouseCar(entered_vehicle))
			return 1;


		CallLocalFunction("OnVehicleDriver", "ii", playerid, entered_vehicle);
	}


	if(newstate == PLAYER_STATE_SPAWNED)
	{
	}


	return 1;
}


public OnPlayerUpdate(playerid)
{
	if(!is_logged_in[playerid])
		return 1;


	if(!player_info[playerid][pd_tutorial])
	{
		new
			KEY:keys,
			up_down,
			left_right;

		GetPlayerKeys(playerid, keys, up_down, left_right);

		if(left_right > 0)
		{
			if(IsPlayerInRangeOfPoint(playerid, 30, 215.0159, -41.6145, 1002.0234))
			{
				PlayerPlaySound(playerid, 1054, 0.0, 0.0, 0.0);


				if(player_info[playerid][pd_sex] == 1)
				{
					starter_skin_index[playerid]++;

					if(starter_skin_index[playerid] >= sizeof starter_skins_male)
						starter_skin_index[playerid] = 0;


					SetPlayerSkin(playerid, starter_skins_male[starter_skin_index[playerid]][0]);
				}
				else
				{
					starter_skin_index[playerid]++;

					if(starter_skin_index[playerid] >= sizeof starter_skins_female)
						starter_skin_index[playerid] = 0;


					SetPlayerSkin(playerid, starter_skins_female[starter_skin_index[playerid]][0]);
				}
			}

			return 1;
		}

		else if(left_right < 0)
		{
			if(IsPlayerInRangeOfPoint(playerid, 30, 215.0159, -41.6145, 1002.0234))
			{
				PlayerPlaySound(playerid, 1054, 0.0, 0.0, 0.0);


				if(player_info[playerid][pd_sex] == 1)
				{
					starter_skin_index[playerid]--;

					if(starter_skin_index[playerid] < 0)
						starter_skin_index[playerid] = sizeof starter_skins_male - 1;


					SetPlayerSkin(playerid, starter_skins_male[starter_skin_index[playerid]][0]);
				}
				else
				{
					starter_skin_index[playerid]--;

					if(starter_skin_index[playerid] < 0)
						starter_skin_index[playerid] = sizeof starter_skins_female - 1;


					SetPlayerSkin(playerid, starter_skins_female[starter_skin_index[playerid]][0]);
				}
			}

			return 1;
		}
	}


	SyncPlayerMoney(playerid);
	CheckMinerCart(playerid);


	afk_data[playerid][ad_update_tick]++;


	CheckPlayerBunnyHop(playerid);

	new ammo = GetPlayerAmmo(playerid);

	if(ammo != player_ammo[playerid])
	{
		UpdatePlayerGunSkill(playerid, ammo, player_ammo[playerid]);


		player_ammo[playerid] = ammo;
	}


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerCameraFrontVector(playerid, x, y, z);

	if((floatabs(x) >= 1.0) || (floatabs(y) >= 1.0) || (floatabs(z) >= 1.0))
		return 0;


	return 1;
}


public OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
	return 1;
}


public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
	if(Iter_Contains(PaintballPlayer, playerid) || Iter_Contains(PaintballPlayer, damagedid))
		GameTextForPlayer(damagedid, "~w~%s ~r~attacks you!", 1000, 3, PlayerName(playerid));


	if(IsPlayerInPoliceOrFbi(playerid))
	{
		if(!IsPlayerInPoliceOrFbi(damagedid))
		{
			if(_:GetPlayerWeapon(playerid) == 23)
			{
				if(tazed[damagedid])
					return 1;


				if(IsPlayerInAnyVehicle(damagedid))
					return 1;


				SendClientMessage(
					damagedid,
					CBLUEE,
					"Вас обездвижил электрошокером %s на 15 секунд.",
					PlayerName(playerid)
				);
				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы обездвижили электрошокером %s на 15 секунд.",
					PlayerName(damagedid)
				);
				TogglePlayerControllable(damagedid, false);
				ApplyAnimation(damagedid, "CRACK", "crckdeth2", 4.1, false, true, true, true, 1, SYNC_ALL);


				tazed[damagedid] = true;
				cuffed_time[damagedid] = 15;
			}
		}
	}


	if(!IsPlayerInLawFaction(playerid))
	{
		if(IsPlayerInLawFaction(damagedid))
		{
			if(Iter_Contains(PaintballPlayer, playerid))
				return 1;


			if(player_info[playerid][pd_jailed] != 0)
				return 1;


			if(training_started[playerid])
				return 1;


			if(player_info[playerid][pd_wanted_level] >= 3)
				return 1;


			player_info[playerid][pd_wanted_level] += 1;


			AddPlayerCrime(playerid, "Неизвестный", "Покушение");
		}
	}


	return 1;
}
