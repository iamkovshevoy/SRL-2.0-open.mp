/*
	SRL - core/events
	Колбэки SA-MP: проверки и рассылка событий модулям
*/
#if defined _srl_core_events_included
	#endinput
#endif
#define _srl_core_events_included

/*
	Модули подписываются на события строкой "hook ..." (YSI y_hooks), порядок вызова = порядок #include в SRL.pwn.

	Колбэки open.mp хукаются напрямую. Первыми идут rakcheat и общие проверки из core/checks:
	OnPlayerDeath, OnPlayerText, OnPlayerKeyStateChange, OnPlayerSelectedMenuRow, OnPlayerDisconnect
	OnPlayerPickUpDynPickup                            = OnPlayerPickUpDynamicPickup, полное имя для хука слишком длинное
	OnPlayerEnterDynRaceCP                             = OnPlayerEnterDynamicRaceCP, по той же причине

	Свои события, готового колбэка для них нет:
	OnPlayerReset(playerid)                            вход и выход: сбросить данные игрока
	OnMissionPoint(playerid)                           чекпоинт: задания
	OnWorkPoint(playerid)                              чекпоинт: работы, которые сами ставят следующий
	OnVehicleDriver(playerid, newcar)                  сел за руль, права проверены
	OnPlayerOnFoot(playerid)                           вышел из машины
	OnPlayerKill(playerid, killerid)                   смерть от игрока, до выдачи розыска

	Спавн (player/spawn):
	OnSpawnReset(playerid)                             появился: сбросить свои метки и меню
	OnSpawnForced(playerid)                            особое место: слежка, пейнтбол, тюрьма, больница, спортзал
	OnSpawnPlace(playerid)                             свой дом, затем база организации; никто не ответил - гостиница

	Секундный таймер (core/timers):
	OnSecond(hour, minute, second)                     раз в секунду на сервер
	OnPlayerSecond(playerid)                           раз в секунду на каждого вошедшего игрока

	Чат (social/chat):
	OnPlayerGreet(playerid, word)                      приветствие, word = GREET_...

	return 1                       - передать событие следующим модулям
	return Y_HOOKS_BREAK_RETURN_0  - событие обработано, дальше не передавать (сообщение в чат не уйдёт)
	return Y_HOOKS_BREAK_RETURN_1  - то же для колбэков, которым нужен ответ 1

	В имени своего события нельзя писать CP, TD, Obj, Cmd, Act, Col, Cnt, Inv, Dyn, Upd:
	y_hooks разворачивает их в Checkpoint, TextDraw, Object... и хук молча не вызывается.
*/

// ----- данные модуля -----
new g_PlayerAmmo[MAX_PLAYERS];
//------------------------------- Для регистрации ------------------------
new g_StarterSkinsMale[7][1] ={//Бомжи мужики скины
	{134},
	{50},
	{66},
	{32},
	{52},
	{26},
	{1}
};
new g_StarterSkinsFemale[4][1] ={//Бомжи бабы скины
	{90},
	{55},
	{63},
	{138}
};

//Public 1
public OnPlayerConnect(playerid)
{
	ResetPlayerState(playerid); // the slot may keep values written after the previous player left
	CallLocalFunction("OnPlayerReset", "i", playerid);
	g_SavedValuesReady[playerid] = false; // audit save
	DestroySpeedometer(playerid); // audit perf
	CreateSpeedometer(playerid);
	SendClientMessage(playerid, 0xD2D200AA, " Добро пожаловать на "NAME_SERVER"");
	GetPlayerName(playerid, g_PlayerInfo[playerid][E_PLAYER_NAME], MAX_PLAYER_NAME);
	CheckPlayerConnection(playerid);
	CheckPlayerBan(playerid);
	TextDrawShowForPlayer(playerid, g_LogoTextDraw);
	SetPlayerColor(playerid, CGREY);
	if(g_RestartTime > 0)
	{
		SendClientMessage(playerid, CORANGE, "Внимание! На сервере скоро произойдёт рестарт. Рекомендуем покинуть сервер на 2 минуты");
		KickPlayerDelayed(playerid);
		return true;
	}
	g_LoginWaitTime[playerid] = 1;
	ResetPlayerData(playerid);
	RemoveMapBuildings(playerid);
	ResetPlayerCarDamage(playerid);
	//--------------------------------------------------------------------------
	for(new s =1;s<sizeof(g_GangZoneInfo);s++) { GangZoneShowForPlayer(playerid,g_GangZoneInfo[s][E_GANGZONE_ID],GetGangZoneColor(s));}
	GangZoneShowForPlayer(playerid, g_ArmyLvZone, CYELLOW2);
	GangZoneShowForPlayer(playerid, g_ArmySfZone, CYELLOW2);
	GangZoneShowForPlayer(playerid, g_GroveZone, 0x009F00AA);
	GangZoneShowForPlayer(playerid, g_BallasZone, 0xC044C7AA);
	GangZoneShowForPlayer(playerid, g_AztecasZone, 0x02B9AFAA);
	GangZoneShowForPlayer(playerid, g_VagosZone, 0xB9B900AA);
	GangZoneShowForPlayer(playerid, g_RifaZone, 0x0076AEAA);
	GangZoneShowForPlayer(playerid, g_BikerZone[0], 1445735634);
	GangZoneShowForPlayer(playerid, g_BikerZone[1], 1445735634);
	//--------------------------------------------------------------------------
	new name[MAX_PLAYER_NAME];
	GetPlayerName(playerid, name, sizeof(name));
	if(Account_Exists(name)) { g_PlayerTemp[playerid][E_TEMP_ACCOUNT_EXISTS] = true; }
	else { g_PlayerTemp[playerid][E_TEMP_ACCOUNT_EXISTS] = false; }
	return true;
}

//Public 3
public OnPlayerDisconnect(playerid, reason)
{
	DestroySpeedometer(playerid); // audit perf
	DisablePlayerCP(playerid); // audit streamer
	DisablePlayerRaceCP(playerid);
	g_ConnectChecks{playerid} = 0;
	KillTimer(g_SpeedometerTimer[playerid]);
	g_LoginWaitTime[playerid] = 0;
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) { SetVehicleToRespawn(GetPlayerVehicleID(playerid)); }
	if(GetPlayerSkin(playerid) == g_PlayerInfo[playerid][E_PLAYER_SKIN][0]) { g_PlayerInfo[playerid][E_PLAYER_SKIN][2]  = 1;}
	if(GetPlayerSkin(playerid) == g_PlayerInfo[playerid][E_PLAYER_SKIN][1]) { g_PlayerInfo[playerid][E_PLAYER_SKIN][2]  = 2;}
	SavePlayer(playerid);
	ResetPlayerData(playerid);
	ResetPlayerState(playerid); // last: the hooks and the code above still need the state
	CallLocalFunction("OnPlayerReset", "i", playerid);
	return true;
}

//Public 4
public OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(!IsPlayerConnected(killerid)) { DisablePlayerCP(playerid); g_CheckpointActive[playerid] = false; return true; }
	if(!CallLocalFunction("OnPlayerKill", "ii", playerid, killerid)) return true; // only with a killer, 0 = no wanted level for it
	if(IsPlayerInGang(killerid) && IsPlayerInGang(playerid)) return true;
	if(IsPlayerInMafia(killerid) &&  IsPlayerInMafia(playerid)) return true;
	if(g_PlayerInfo[killerid][E_PLAYER_JAILED] > 0 || Iter_Contains(PaintballPlayer, killerid) || IsPlayerInLawFaction(killerid)) {}
	else
	{
		if(GetPlayerState(killerid) == PLAYER_STATE_DRIVER) { if(GetVehicleModel(GetPlayerVehicleID(killerid)) == 432) return true; }
		if(g_KickboxTraining[killerid]) return true;
		if(g_PlayerInfo[killerid][E_PLAYER_WANTED_LEVEL] > 6) { g_PlayerInfo[killerid][E_PLAYER_WANTED_LEVEL] = 6; }
		if(g_PlayerInfo[killerid][E_PLAYER_WANTED_LEVEL] < 6) { g_PlayerInfo[killerid][E_PLAYER_WANTED_LEVEL] += 3; }
		AddPlayerCrime(killerid, "Неизвестный", "Убийство человека");
	}
	DisablePlayerCP(playerid);
	g_CheckpointActive[playerid] = false;
	return true;
}

//Public 6
public OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid) // audit streamer
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	if (g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 1 && !g_AdminAccess[playerid]) return callcmd::alogin(playerid, "");
	if(g_CheckpointActive[playerid]) { GameTextForPlayer(playerid, "~r~Point is reached", 3000, 1); g_CheckpointActive[playerid] = false; DisablePlayerCP(playerid); TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]);}
	if(!CallLocalFunction("OnMissionPoint", "i", playerid)) return true; // audit modules: missions, 0 = handled
	if(!g_KeepCheckpoint[playerid]) { DisablePlayerCP(playerid); }
	CallLocalFunction("OnWorkPoint", "i", playerid); // jobs that set the next checkpoint themselves
	return true;
}

//Public 7
//Public 8

//Public 12

//Public 13
//Public 14

//Public 14

//Public 15
public OnPlayerExitedMenu(playerid)
{
	ShowMenuForPlayer(GetPlayerMenu(playerid), playerid);
	return true;
}

//Public 17
public OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate) // audit open.mp
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_IsLoggedIn[playerid] == false) return KickPlayerDelayed(playerid);
	new enteredVehicle = GetPlayerVehicleID(playerid);
	new string[90];
	//----------------------------------------------- PLAYER_STATE_WASTED && (oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER ----------------------------
	/*if(newstate == PLAYER_STATE_WASTED && (oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER ))
	{
		new Float:slx, Float:sly, Float:slz;
		GetPlayerPos(playerid, slx, sly, slz);
		SetPlayerPosAC(playerid, slx, sly, slz+5);
		new Float:P[3];
		GetPlayerPos(playerid,P[0],P[1],P[2]);
		P[2] += 7.0;
		SetPlayerPosAC(playerid,P[0],P[1],P[2]);
	}*/
	if(oldstate == PLAYER_STATE_DRIVER)
	{
		g_VehicleHitCount[playerid] = 0;
		g_TruckHitCount[playerid] = 0;
		g_WeaponCheckDelay[playerid] = 7;
		HideSpeedometer(playerid);
		KillTimer(g_VehicleRemoveTimer[playerid]);
		g_PlayerWorlds[playerid][0] = 0;
		g_PlayerWorlds[playerid][1] = 0;
		g_PlayerWorlds[playerid][2] = 0;
		KillTimer(g_SpeedometerTimer[playerid]);
		g_Seatbelt[playerid] = false;
	}
	if(oldstate == PLAYER_STATE_DRIVER || oldstate == PLAYER_STATE_PASSENGER)
	{
		if(g_HijackMission[playerid])
		{
			DisablePlayerCP(playerid);
			g_HijackMission[playerid] = false;
		}
		if(g_TaxiDriver[playerid] !=NO_TARGET)
		{
			if(g_MapPointSet[playerid])
			{
				Dialog_Show(playerid, Dialog:TaxiMenu);
			}
			g_MapPointSet[playerid] = false;
		}
		g_WeaponCheckDelay[playerid] = 7;
	}
	if(newstate == PLAYER_STATE_ONFOOT)
	{
		CallLocalFunction("OnPlayerOnFoot", "i", playerid); // audit modules
		return true;
	}
	//----------------------------------------------- PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER ----------------------------
	if(newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
	{
		g_WeaponCheckDelay[playerid] = 7;
		new model = GetVehicleModel(enteredVehicle);
		switch(model)
		{
			case 592,577,511,512,520,593,553,476,519,460,513,548,425,417,487,488,497,563,447,469: g_AllowedWeapons[playerid][46]= 1;
			case 457: g_AllowedWeapons[playerid][2]= 1;
			case 596,597,598,599: g_AllowedWeapons[playerid][25]= 1;
		}
		if(g_IsVehicleLocked[enteredVehicle] == true)
		{
			if(IsMotorcycle(GetPlayerVehicleID(playerid))) { SendClientMessage(playerid, CBLUEE, "Данный мотоцикл закрыт"); }
			else { SendClientMessage(playerid, CBLUEE, "Данная машина закрыта"); }
			RemovePlayerFromVehicleAC(playerid);
			return true;
		}
		new weapons[7][2];
		for (new gunSlot = 0; gunSlot < 7; gunSlot++)
		{
			GetPlayerWeaponData(playerid, WEAPON_SLOT:gunSlot, WEAPON:weapons[gunSlot][0], weapons[gunSlot][1]);
			if(g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][2] < 100 && weapons[gunSlot][0] == 29) { SetPlayerArmedWeapon(playerid, WEAPON:0); }
			if(g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][4] < 100 && weapons[gunSlot][0] == 31) { SetPlayerArmedWeapon(playerid, WEAPON:0); }
			if(g_PlayerInfo[playerid][E_PLAYER_GUN_SKILL][3] < 100 && weapons[gunSlot][0] == 30) { SetPlayerArmedWeapon(playerid, WEAPON:0); }
		}
	}
	//----------------------------------------------- newstate == PLAYER_STATE_PASSENGER ----------------------------
	if(newstate == PLAYER_STATE_PASSENGER) // TAXI & BUSSES
	{
		foreach (new i : Player)
		{
			if(IsPlayerInVehicle(i, enteredVehicle) && GetPlayerState(i) == PLAYER_STATE_DRIVER && g_TransportDuty[i] != 0)
			{
				if(g_TransportDuty[i] == 2)
				{
					format(string, sizeof(string), "%s показал(a) свой проездной %s'у", PLAYER_NAME(playerid) ,PLAYER_NAME(i));
					SendProximityMessage(10.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
					return true;
				}
				if(g_TransportDuty[i] == 1)
				{
					SendClientMessage(playerid, CBLUEE, "Вы сели в такси, по окончанию поездки оцените работу таксиста");
					SendClientMessage(playerid, CBLUEE, "Чтобы проложить путь водителю, отметьте пункт вашего назначения на карте красной меткой");
					SendClientMessage(i, CBLUEE, "Внимание! Пасcажир %s сел в ваше такси", PLAYER_NAME(playerid));
					g_TaxiDriver[playerid] = i;
					return true;
				}
			}
		}
	}
	//----------------------------------------------- newstate == PLAYER_STATE_DRIVER ----------------------------
	if(newstate == PLAYER_STATE_DRIVER) //buggy dont finnish
	{
		if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		{
			if(g_PlayerWorlds[playerid][0] !=0) return true;
			if(g_PlayerWorlds[playerid][1] !=0) return true;
			if(g_PlayerWorlds[playerid][2] !=0) return true;
			KillTimer(g_SpeedometerTimer[playerid]); // audit bug: never leave two speedometer timers running
			g_SpeedometerTimer[playerid] = SetTimerEx("SpeedometerTimer", 400, true, "i", playerid);
		}
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481)
		{
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
		}
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 481 || GetVehicleModel(GetPlayerVehicleID(playerid)) != 509 || GetVehicleModel(GetPlayerVehicleID(playerid)) != 510)
		{
			GetVehicleParamsEx(GetPlayerVehicleID(playerid), g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, g_VehicleBoot, g_VehicleObjective);
			if(g_VehicleEngine == 1) { }
			else
			{
				SendClientMessage(playerid,0x00FF00AA,"{07F72B}Чтобы завести двигатель нажмите на клавишу {FFF714}'2'{07F72B} или откройте меню {FFF714}'/en'");
			}
		}
		if(g_TakingLesson[playerid] && g_LessonCar[playerid])
		{
			new vehicleId = GetPlayerVehicleID(playerid);
			new carModel = GetVehicleModel(vehicleId);
			if(carModel != 426)
			{
				SendClientMessage(playerid, 0xB30000AA, "Автосдача прекращена, данная машина не предназначена для сдачи экзамена");
				DisablePlayerRaceCP(playerid);
				g_TakingLesson[playerid] = false;
				g_LessonCar[playerid] = false;
				DisablePlayerRaceCP(playerid);
			}
		}
		if(GetPlayerDrunkLevel(playerid) > 2000) { SendClientMessage(playerid, CLIGHTGREEN, "В таком состояние желательно не садитесь за руль, вы можете быть оштрафованы"); }
		if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))  { ShowSpeedometer(playerid); }// Показывает спидометр
		if(g_VehicleFuel[GetPlayerVehicleID(playerid)] <= 0)
		{
			if(!IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
			{
				g_VehicleFuel[GetPlayerVehicleID(playerid)] = 0;
				//RemovePlayerFromVehicleAC(playerid);
				GameTextForPlayer(playerid, "~r~No Fuel ~w~In Car", 1000, 3);
				SendClientMessage(playerid, CGREEN, "{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста");
				SendClientMessage(playerid, CGREEN, "{1CF211}Если у вас есть канистра с бензином, введите {FFFFFF}(( /fillcar ))");
			}
		}
		if(IsCarLicenseRequired(GetPlayerVehicleID(playerid)))// водительские
		{
			if(g_PlayerInfo[playerid][E_PLAYER_DRIVE_LICENSE] == false && !g_TakingLesson[playerid])
			{
				SendClientMessage(playerid, CGRADD, "У вас нет водительских прав! (/GPS » Важные места » Автошкола)");
				RemovePlayerFromVehicleAC(playerid);
				return true;
			}
		}
		if(IsBoat(GetPlayerVehicleID(playerid)))// Лодки
		{
			if(g_PlayerInfo[playerid][E_PLAYER_BOAT_LICENSE] == false)
			{
				SendClientMessage(playerid, CGRADD, " У вас нет лицензии на водный транспорт! (/GPS » Важные места » Автошкола)");
				RemovePlayerFromVehicleAC(playerid);
				return true;
			}
		}
		if(IsPlane(GetPlayerVehicleID(playerid)))// Полёт
		{
			if(g_PlayerInfo[playerid][E_PLAYER_FLY_LICENSE] == false && !g_TakingLesson[playerid])
			{
				SendClientMessage(playerid, CGRADD, " У вас нет лицензии на воздушный транспорт! (/GPS » Важные места » Автошкола)");
				RemovePlayerFromVehicleAC(playerid);
				return true;
			}
		}
		if(Iter_Contains(RacePlayer, playerid)) return true;
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE)
		{
			if(enteredVehicle == g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]) return true;// своя тачка
		}
		if(IsHouseCar(enteredVehicle)) return true;
		CallLocalFunction("OnVehicleDriver", "ii", playerid, enteredVehicle); // audit modules: faction and job cars
	}
	if(newstate == PLAYER_STATE_SPAWNED) { }
	return true;
}

//Public 31
/*паблик обновления*/
public OnPlayerUpdate(playerid)
{
	if(!g_IsLoggedIn[playerid]) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_TUTORIAL] == false)
	{
		new KEY:keys,upDown,leftRight;
		GetPlayerKeys(playerid,keys,upDown,leftRight);

		if(leftRight > 0)
		{
			if(IsPlayerInRangeOfPoint(playerid,30,215.0159,-41.6145,1002.0234))
			{
				PlayerPlaySound(playerid, 1054, 0.0, 0.0, 0.0);
				if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1)
				{
					g_StarterSkinIndex[playerid]++;//Увелчиваем переменную..
					if(g_StarterSkinIndex[playerid] >= sizeof(g_StarterSkinsMale)) // audit bug: the last skin was never offered
					{
						g_StarterSkinIndex[playerid] = 0;
					}
					SetPlayerSkin(playerid,g_StarterSkinsMale[g_StarterSkinIndex[playerid]][0]);
				}
				else// Или если игрок женщина
				{
					g_StarterSkinIndex[playerid]++;//велчиваем переменную
					if(g_StarterSkinIndex[playerid] >= sizeof(g_StarterSkinsFemale))
					{
						g_StarterSkinIndex[playerid] = 0;//Обнуляем её т.е. переходим к скину 0(Не CJ А каторый в Масиве g_ShopSkinsFemale самый первый)
					}
					SetPlayerSkin(playerid,g_StarterSkinsFemale[g_StarterSkinIndex[playerid]][0]);//Меняем её скин
				}
			}
			return true;
		}
		else if(leftRight < 0)
		{
			if(IsPlayerInRangeOfPoint(playerid,30,215.0159,-41.6145,1002.0234))
			{
				PlayerPlaySound(playerid, 1054, 0.0, 0.0, 0.0);
				if(g_PlayerInfo[playerid][E_PLAYER_SEX] == 1)//Если он мужик
				{
					g_StarterSkinIndex[playerid]--;//Уменьшаем переменную
					if(g_StarterSkinIndex[playerid] < 0) // audit bug: skin 0 was skipped
					{
						g_StarterSkinIndex[playerid] = sizeof(g_StarterSkinsMale) - 1;
					}
					SetPlayerSkin(playerid,g_StarterSkinsMale[g_StarterSkinIndex[playerid]][0]);//Меняем скин
				}
				else//Если она женщина
				{
					g_StarterSkinIndex[playerid]--;//Уменьшаем переменную
					if(g_StarterSkinIndex[playerid] < 0) // audit bug: skin 0 was skipped
					{
						g_StarterSkinIndex[playerid] = sizeof(g_StarterSkinsFemale) - 1; // audit bug: was 4, one past the end
					}
					SetPlayerSkin(playerid,g_StarterSkinsFemale[g_StarterSkinIndex[playerid]][0]);//Меняем скин
				}
			}
			return true;
		}
	}
	//-----------------------------------------------------------
	SyncPlayerMoney(playerid);
	CheckMinerCart(playerid);
	g_AfkData[playerid][E_AFK_UPDATE_TICK]++;
	CheckPlayerBunnyHop(playerid);
	new ammo = GetPlayerAmmo(playerid);
	if(ammo != g_PlayerAmmo[playerid])
	{
		UpdatePlayerGunSkill(playerid, ammo, g_PlayerAmmo[playerid]);
		g_PlayerAmmo[playerid] = ammo;
	}
	new Float:x,Float:y,Float:z;
	GetPlayerCameraFrontVector(playerid,x,y,z);
	if((floatabs(x) >= 1.0) || (floatabs(y) >= 1.0) || (floatabs(z) >= 1.0)) return false;
	return true;
}

//Public 32

//Public 42
public OnPlayerTakeDamage(playerid, issuerid, Float: amount, WEAPON:weaponid, bodypart) // audit open.mp
{
	return true;
}

//Public 43
public OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart) // audit open.mp
{
	/*if(!IsPlayerInAnyVehicle(playerid))
   	{
		if(weaponid >= 16 && weaponid <= 45)
		{
			new p_ammo = GetPlayerAmmo(playerid);
			if(InfinityAmmo[ playerid ][ Ammos ][ weaponid ] == p_ammo)
			{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'Бесконечные патроны'",GN(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendMe(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9012");
			KickPlayerDelayed(playerid);
			return true;
			}
			else InfinityAmmo[ playerid ][ Ammos ][ weaponid ] = p_ammo;
		}
	}*/
	if(Iter_Contains(PaintballPlayer, playerid) || Iter_Contains(PaintballPlayer, damagedid) )
	{
		GameTextForPlayer(damagedid, "~w~%s ~r~attacks you!", 1000, 3, PLAYER_NAME(playerid));
	}
	if(IsPlayerInPoliceOrFbi(playerid) && !IsPlayerInPoliceOrFbi(damagedid))
	{
		if(_:GetPlayerWeapon(playerid) == 23)
		{
			if(g_Tazed[damagedid]) return true;
			if(IsPlayerInAnyVehicle(damagedid)) return true;
			SendClientMessage(damagedid, CBLUEE, "Вас обездвижил электрошокером %s на 15 секунд.",PLAYER_NAME(playerid));
			SendClientMessage(playerid, CBLUEE, "Вы обездвижили электрошокером %s на 15 секунд.", PLAYER_NAME(damagedid));
			TogglePlayerControllable(damagedid, false);
			ApplyAnimation(damagedid,"CRACK","crckdeth2",4.1,false,true,true,true,1,SYNC_ALL);
			g_Tazed[damagedid] = true;
			g_CuffedTime[damagedid] = 15;
		}
	}
	if(!IsPlayerInLawFaction(playerid) && IsPlayerInLawFaction(damagedid))
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return true;
		if(g_PlayerInfo[playerid][E_PLAYER_JAILED] !=0) return true;
		if(g_TrainingStarted[playerid]) return true;
		if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] >= 3) return true;
		g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] += 1;
		AddPlayerCrime(playerid, "Неизвестный", "Покушение");
	}
	return true;
}
