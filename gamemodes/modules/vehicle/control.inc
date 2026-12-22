/*
	SRL - vehicle/control
	Управление транспортом: двигатель, замки, багажник
*/
#if defined _srl_vehicle_control_included
	#endinput
#endif
#define _srl_vehicle_control_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	bool:s_CarTheftMission[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_CarTheftMission[playerid] = false;
	return 1;
}

// ----- данные модуля -----
new bool:g_JerrycanInVehicle[MAX_VEHICLES];
new g_VehicleGuns[MAX_VEHICLES][7];
new g_VehicleAmmo[MAX_VEHICLES][7];

//Public 16

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if (newkeys == KEY_FIRE) { if(IsPlayerInAnyVehicle(playerid)) { callcmd::lock(playerid, ""); }}
	if (newkeys == KEY_SUBMISSION)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) { callcmd::enn(playerid, ""); }
	}
	if(newkeys == KEY_ANALOG_DOWN)
	{
		if(IsPlayerInAnyVehicle(playerid)) { callcmd::belt(playerid, ""); }
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Аренда машины ] ---------------------------------------------
	if((enteredVehicle >= g_RentVehiclesSfLv[0]) && (enteredVehicle <= g_RentVehiclesSfLv[15]))
	{
		if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
		{
			new vehicleId = GetPlayerVehicleID(playerid);
			new vehicleModel = GetVehicleModel(vehicleId);
			switch(vehicleModel)
			{
				case 401,405,426,466,475,492,500: Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины", "{FFFFFF}Стоимость аренды машины {27F535}10000$", "Снять", BUTTON_CANCEL);
				case 404,436,410: Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины", "{FFFFFF}Стоимость аренды машины {27F535}6000$", "Снять", BUTTON_CANCEL);
			}
			TogglePlayerControllable(playerid, false);
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}
	//--------------------------------------------------------
	if(enteredVehicle >= g_RentVehiclesLs[0] && enteredVehicle <= g_RentVehiclesLs[5])
	{
		if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
		{
			new vehicleId = GetPlayerVehicleID(playerid);
			new vehicleModel = GetVehicleModel(vehicleId);
			switch(vehicleModel)
			{
				case 401,405,426: Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины:", "{FFFFFF}Стоимость аренды машины {27F535}10000$", "Снять", BUTTON_CANCEL);
				case 404,436,410: Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда машины:", "{FFFFFF}Стоимость аренды машины {27F535}6000$", "Снять", BUTTON_CANCEL);
			}
			TogglePlayerControllable(playerid, false);
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

// Заглохший двигатель: машина с прочностью до 400 не едет
hook OnPlayerSecond(playerid)
{
	RemovePlayerFromCarRoof(playerid);
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 1;
	new Float:vehicleHealth, vehicleid = GetPlayerVehicleID(playerid);
	GetVehicleHealth(vehicleid, vehicleHealth);
	if(vehicleHealth > 400.0) return 1;
	GameTextForPlayer(playerid, "~r~ENGINE HAS BROKEN", 4000, 3);
	GetVehicleParamsEx(vehicleid,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	SetVehicleParamsEx(vehicleid,VEHICLE_PARAMS_OFF,VEHICLE_PARAMS_OFF,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	if(vehicleHealth <= 300.0) SetVehicleHealth(vehicleid, 301.0);
	return 1; // audit timer: was a "break" in a common loop, only the first broken car was stopped
}

alias:belt("remen")

// audit open.mp: int wrappers over tagged natives (STRONG_TAGS)
public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if(!IsPlayerConnected(playerid)) return true;
	if(g_IsLoggedIn[playerid] != true) return true;
	DropLoaderBox(playerid);
	DropMinerCart(playerid);
	g_WeaponCheckDelay[playerid] = 10;
	SetVehicleParamsForPlayer(vehicleid, playerid, 0, g_IsVehicleLocked[vehicleid]);
	return true;
}

DialogResponse:GetWeaponSelect(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new gun;
	new ammo;
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	switch(listitem)
	{
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 100) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 24; ammo = 50;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 100;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 100) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 25; ammo = 50;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 100;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 200) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 31; ammo = 100;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 200;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 200) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 30; ammo = 100;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 200;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 400) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 29; ammo = 200;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 400;
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_MATERIALS] < 200) return SendClientMessage(playerid,0xBB0000AA,MSG_NO_MATERIALS);
				gun = 23; ammo = 100;
				g_PlayerInfo[playerid][E_PLAYER_MATERIALS] -= 200;
			}
	}
	ApplyAnimation(playerid,"GHETTO_DB","GDB_Car_SMO",4.0,false,false,false,false,0,SYNC_ALL);
	SetTimerEx("ClearPlayerAnimation", 3000, false, "i", playerid);
	GivePlayerWeaponAC(playerid, gun, ammo);
	SetPlayerChatBubble(playerid,"сделал(а) себе оружие",CPURPLE,20.0,10000);
	format(string, sizeof(string), "%s сделал(а) себе оружие", PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string,CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

DialogResponse:TrunkMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new vehicleId = GetNearestCar(playerid);
	if(vehicleId <= 0) return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");
	switch(listitem)
	{
		case 0:
			{
				if(g_JerrycanInVehicle[vehicleId] == true)
				{
					if(g_Jerrycan[playerid]) return SendClientMessage(playerid,CGRADD,"У вас уже есть канистра.");
					g_Jerrycan[playerid] = true;
					ApplyAnimation( playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0 ,SYNC_ALL);//
					SetPlayerAttachedObject( playerid, 0, 1650, 6, 0.085137, 0.025393, 0.000000, 349.523437, 281.280456, 0.000000, 1.000000, 1.000000, 1.000000 );
					SendClientMessage(playerid, CBLUEE, "Вы взяли канистру из багажника");
					SetVehicleParamsEx(vehicleId ,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,1,g_VehicleObjective);
					g_JerrycanInVehicle[vehicleId] = false;
					return true;
				}
				else
				{
					if(!g_Jerrycan[playerid]) return SendClientMessage(playerid,CGRADD,"У вас нет канистры");
					g_Jerrycan[playerid] = false;
					ApplyAnimation( playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0 ,SYNC_ALL);//
					g_JerrycanInVehicle[vehicleId] = true;
					SendClientMessage(playerid, CBLUEE, "Вы положили канистру в багажник");
					SetVehicleParamsEx(vehicleId ,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,1,g_VehicleObjective);
					RemovePlayerAttachedObject(playerid,0);
					return true;
				}
			}
		case 1:
			{
				new gunName[20];
				SendClientMessage(playerid,CBLUEE, "В багажнике:");
				for (new gunSlot = 0; gunSlot < 7; gunSlot++)
				{
					switch(g_VehicleGuns[vehicleId][gunSlot])
					{
						case 31: gunName = "M4";
						case 30: gunName = "AK47";
						case 25: gunName = "Shotgun";
						case 29: gunName = "MP5";
						case 24: gunName = "Deagle";
						case 33: gunName = "Rifle";
						case 23: gunName = "SDPistol";
						default: gunName = "Предмет";
					}
					SendClientMessage(playerid,-1, "- %s: %i п.",gunName, g_VehicleAmmo[vehicleId][gunSlot]);
				}
				return true;
			}
		case 2:
			{
				new weapons[7][2];
				for (new gunSlot = 0; gunSlot < 7; gunSlot++)
				{
					GetPlayerWeaponData(playerid, WEAPON_SLOT:gunSlot, WEAPON:weapons[gunSlot][0], weapons[gunSlot][1]);
					if(g_VehicleGuns[vehicleId][gunSlot] == 0) { g_VehicleGuns[vehicleId][gunSlot] = weapons[gunSlot][0]; }
					g_VehicleAmmo[vehicleId][gunSlot] += weapons[gunSlot][1];
				}
				ApplyAnimation( playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0 ,SYNC_ALL);//
				GameTextForPlayer(playerid, "~y~You put a gun", 3000, GAME_TEXT_NOTICE);
				ResetPlayerWeaponsAC(playerid);
				SetVehicleParamsEx(vehicleId ,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,1,g_VehicleObjective);
				return true;
			}
		case 3:
			{
				for (new gunSlot = 0; gunSlot < 7; gunSlot++)
				{
					GivePlayerWeaponAC(playerid, g_VehicleGuns[vehicleId][gunSlot], g_VehicleAmmo[vehicleId][gunSlot]);
					g_VehicleGuns[vehicleId][gunSlot] = 0; g_VehicleAmmo[vehicleId][gunSlot] = 0;
				}
				ApplyAnimation( playerid, "CAR_CHAT", "car_talkm_in", 4.1, false, false, false, false, 0 ,SYNC_ALL);//
				GameTextForPlayer(playerid, "~g~You get a gun", 3000, GAME_TEXT_NOTICE);
				SetVehicleParamsEx(vehicleId ,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,1,g_VehicleObjective);
				return true;
			}
		case 4: SetVehicleParamsEx(vehicleId ,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,0,g_VehicleObjective);
	}
	return 1;
}

DialogCreate:ManageMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:ManageMenu, DIALOG_STYLE_LIST, "{30C3F0}Управление:",
		"- {1BE02B}Завести {FFFFFF}двигатель\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}капот\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}багажник\n- INFO",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:ManageMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	GetVehicleParamsEx(GetPlayerVehicleID(playerid),g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	switch(listitem)
	{
		case 0: SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
		case 1:
			{
				if(g_VehicleBonnet == 1) { SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, 0, g_VehicleBoot, g_VehicleObjective); }
				else { SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, 1, g_VehicleBoot, g_VehicleObjective); }
			}
		case 2:
			{
				if(g_VehicleBoot == 1) { SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, 0, g_VehicleObjective); }
				else { SetVehicleParamsEx(GetPlayerVehicleID(playerid) ,g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, 1, g_VehicleObjective); }
			}
		case 3:
			{
				Dialog_Message(playerid, "{30C3F0}Управление:", "{96ED2B}Кнопки:\n{6D68ED}Л.АLT {FFFFFF}- открыть или закрыть двери (для личных авто)\n{6D68ED}NUM 2 {FFFFFF}- пристегнуть или растегнуть ремень безопасности\n\n{96ED2B}Индикаторы спидометра:\n{FFFFFF}KPH - измерениие скорости в км/ч\n{278F3F}][ {FFFFFF}- двери автомобиля открыты\n{FF0000}[] {FFFFFF}- двери автомобиля закрыты\n{40ED43}BELT {FFFFFF}- ремень пристёгнут\n{FF0000}BELT {FFFFFF}- ремень расстёгнут\n{CAD67E}LIGHT {FFFFFF}- индикатор фар", BUTTON_OK);
				return true;
			}
	}
	return true;
}

DialogResponse:RentCar(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new vehicleId = GetPlayerVehicleID(playerid);
	new vehicleModel = GetVehicleModel(vehicleId);
	if(response)
	{
		switch(vehicleModel)
		{
			case 401,405,426,466,475,492,500,506:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 10000)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					GivePlayerMoneyAC(playerid,-10000);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					TogglePlayerControllable(playerid, true);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали машину в автосалоне San Andreas");
					return true;
				}
			case 420:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 250)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					GivePlayerMoneyAC(playerid,-250);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					TogglePlayerControllable(playerid, true);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали такси за 250$");
					return true;
				}
			case 404,436,410:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 6000)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					GivePlayerMoneyAC(playerid,-6000);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали машину в автосалоне San Andreas");
					TogglePlayerControllable(playerid, true);
					return true;
				}
			case 515,403,514:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 1000)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					GivePlayerMoneyAC(playerid,-1000);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					TogglePlayerControllable(playerid, true);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за $1000");
					SendClientMessage(playerid, 0x00D900C8, "Езжайте на один из заводов (/GPS - По работе - Дальнобойщики), для того, чтобы получить товар (/tload)");
					SendClientMessage(playerid, CBLUEE, "Продать товар можно в одном из Портов в Лос Сантос или Сан Фиерро (/tunload)");
					SendClientMessage(playerid, CBLUEE, "Ваш навык (/tskill) повышается, если купленный товар, вы продадите дороже, чем купили (/tmonitor)");
					return true;
				}
			case 588,438:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					Delete3DText(g_JobLabels[playerid][1]);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					TogglePlayerControllable(playerid, true);
					GivePlayerMoneyAC(playerid,-500);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за 500$");
					return true;
				}
			case 525:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 500)
					{
						SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
						RemovePlayerFromVehicleAC(playerid);
						TogglePlayerControllable(playerid, true);
						return true;
					}
					GivePlayerMoneyAC(playerid,-500);
					g_RentedVehicle[playerid] = GetPlayerVehicleID(playerid);
					TogglePlayerControllable(playerid, true);
					SendClientMessage(playerid, CBLUEE, "Вы арендовали машину за 500$");
					SendClientMessage(playerid, 0x00D900C8, "Подсказка: Для того, чтобы начать работу, подпишите контракт с заправкой (( /mcontract ))");
					return true;
				}
		}
	}
	else
	{
		RemovePlayerFromVehicleAC(playerid);
		TogglePlayerControllable(playerid, true);
		return true;
	}
	return 1;
}

public OnVehicleDeath(vehicleid, killerid) // audit plugins: signature as in open.mp / Nex-AC
{
	return true;
}

// игрок стоит на крыше машины с водителем: ставим его позади неё
stock RemovePlayerFromCarRoof(playerid)
{
	new vehicleId = GetPlayerSurfingVehicleID(playerid);
	if(vehicleId == INVALID_VEHICLE_ID || GetVehicleDriver(vehicleId) == INVALID_PLAYER_ID || IsBoat(vehicleId)) return false;
	switch(GetVehicleModel(vehicleId)) { case 478, 554: return false; }
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	GetXYBehindPlayer(playerid, x, y, 2.0);
	SetPlayerPosAC(playerid, x, y, z);
	return true;
}

//Public 18
public OnPlayerExitVehicle(playerid, vehicleid)
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	if(IsMotorcycle(vehicleid)) { RemovePlayerAttachedObject(playerid,3); }
	g_VehicleHitCount[playerid] = 0;
	g_TruckHitCount[playerid] = 0;
	g_WeaponCheckDelay[playerid] = 7;
	HideSpeedometer(playerid);
	KillTimer(g_SpeedometerTimer[playerid]);
	if(s_CarTheftMission[playerid]) {s_CarTheftMission[playerid] = false; SendClientMessage(playerid, CRED, "Миссия отменена, вы покинули автомобиль.");}
	if(Iter_Contains(RacePlayer, playerid))
	{
		PlayerPlaySound(playerid, 31202, 0.0, 0.0, 0.0);
		RemoveVehicleComponent(vehicleid,1009);
		RemoveVehicle(vehicleid);
		SendClientMessage(playerid, CNEWS, "Вы были дисквалифицированы.");
		DisablePlayerRaceCP(playerid);
		g_RaceStage[playerid] = 0;
		g_RaceCheckpointCount[playerid] = 0;
		TogglePlayerControllable(playerid, true);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid,831.9918,1.6614,1004.1797);
		SetPlayerFacingAngle(playerid, 39.0413);
		Iter_Remove(RacePlayer, playerid);
	}
	if(g_OnAirState[playerid] != 255)
	{
		SendClientMessage(playerid, CBLUEE, "Вы вышли из прямого эфира");
		g_OnAirState[playerid] = 255;
	}
	if(g_TransportDuty[playerid] == 1)
	{
		Delete3DText(g_JobLabels[playerid][1]);
		SendClientMessage(playerid, CBLUEE, "Рабочий день завершен");
		g_TransportDuty[playerid] = 0;
	}
	if(vehicleid >= g_MechanicVehicles[0] && vehicleid <= g_MechanicVehicles[12] ||  vehicleid >= g_TaxiVehicles[0] && vehicleid <= g_TaxiVehicles[61] || vehicleid >= g_BusVehicles[0] && vehicleid <= g_BusVehicles[21])
	{
		g_IsVehicleLocked[vehicleid] = false;
		UnlockCar(vehicleid);
		g_VehicleLockIndicator[vehicleid] = false;
	}
	if(g_TransportDuty[playerid] == 2) { EndBusWork(playerid); }
	return true;
}

CMD:trunk(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	new vehicleId = GetNearestCar(playerid);
	if(IsMotorcycle(vehicleId)) return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);
	if(IsVehicleWithoutSpeedometer(vehicleId)) return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);
	if(IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");
	if(vehicleId <= 0) return SendClientMessage(playerid, CGRADD, "Вы слишком далеко от машины");
	if(g_IsVehicleLocked[vehicleId] == true) return SendClientMessage(playerid, CBLUEE, "Данная машина закрыта");
	new text[30];
	if(g_JerrycanInVehicle[vehicleId] == true) { text = "Достать"; } else { text = "Положить"; }
	format(string, sizeof(string), "%s канистру\nОбыскать\n- Спрятать всё оружие\n- Вытащить всё оружие\nЗакрыть багажник",text);
	Dialog_Open(playerid, Dialog:TrunkMenu, DIALOG_STYLE_LIST, "{30C3F0}Багажник:", string, BUTTON_OK, BUTTON_HIDE);
	return true;
}

CMD:enn(playerid, const params[]) // audit pawn.cmd
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481) return true;
	new Float:health;
	new vehicleId;
	vehicleId = GetPlayerVehicleID(playerid);
	GetVehicleHealth(vehicleId, health);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(health <=400.0)
		{
			SendClientMessage(playerid,0xB70000AA, "Двигатель не заводится");
			SendClientMessage(playerid, CGREEN, "{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста");
			return true;
		}
	}
	GetVehicleParamsEx(GetPlayerVehicleID(playerid), g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, g_VehicleBoot, g_VehicleObjective);
	if(GetPlayerVehicleID(playerid) == INVALID_VEHICLE_ID) return true;
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(g_VehicleEngine == 0)
		{
			if(IsPlane(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
				return true;
			}
			if(IsMotorcycle(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
				return true;
			}
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
			//SPD(playerid, Dialog:ManageMenu,DIALOG_STYLE_LIST,"{30C3F0}Управление:","- {1BE02B}Завести {FFFFFF}двигатель\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}капот\n- {1BE02B}Открыть {FFFFFF}или {FF0000}закрыть {FFFFFF}багажник\n- INFO",Ok,Cancel);
			return true;
		}
		else
		{
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),0,0,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
			return true;
		}
	}
	return true;
}

CMD:en(playerid, const params[]) // audit pawn.cmd
{
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 481) return true;
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, CGRADD, MSG_ILLEGAL_VEHICLE);
	new Float:health;
	new vehicleId;
	vehicleId = GetPlayerVehicleID(playerid);
	GetVehicleHealth(vehicleId, health);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(health <=400.0)
		{
			SendClientMessage(playerid,0xB70000AA, "Двигатель не заводится");
			SendClientMessage(playerid, CGREEN, "{1CF211}Используйте телефон {FFFFFF}(( /call )) {1CF211}вызвать механика / таксиста");
			return true;
		}
	}
	GetVehicleParamsEx(GetPlayerVehicleID(playerid), g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, g_VehicleBoot, g_VehicleObjective);
	if(GetPlayerVehicleID(playerid) == INVALID_VEHICLE_ID) return true;
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(g_VehicleEngine == 0)
		{
			if(IsPlane(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
				return true;
			}
			if(IsMotorcycle(GetPlayerVehicleID(playerid)))
			{
				SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
				return true;
			}
			//SetVehicleParamsEx(GetPlayerVehicleID(playerid),1,1,alarm,doors,bonnet,boot,objective);
			Dialog_Show(playerid, Dialog:ManageMenu);
			return true;
		}
		else
		{
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),0,0,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
			return true;
		}
	}
	return true;
}

CMD:block(playerid, const params[]) // audit pawn.cmd
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_BUS) return SendClientMessage(playerid,CGRADD,"Вы не водитель автобуса.");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 431) return SendClientMessage(playerid,CGRADD,"Вы не в автобусе.");
	new lockStatus = g_IsVehicleLocked[GetPlayerVehicleID(playerid)];
	switch (lockStatus)
	{
		case 0:
			{
				GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
				LockCar(GetPlayerVehicleID(playerid));
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = true;
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = true;
				PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
			}
		case 1:
			{
				GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = false;
				UnlockCar(GetPlayerVehicleID(playerid));
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = false;
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
	}
	return true;
}

CMD:tlock(playerid, const params[]) // audit pawn.cmd
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TAXI) return SendClientMessage(playerid,CGRADD,"Вы не таксист.");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 420) return SendClientMessage(playerid,CGRADD,"Вы не в машине таксиста.");
	if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
	{
		if(g_TransportDuty[playerid] == 0)
		{
			TogglePlayerControllable(playerid, false);
			Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда такси:", "{FFFFFF}Стоимость аренды такси {3FEB1C}250$", "Снять", BUTTON_CANCEL);
			return true;
		}
	}
	new lockStatus = g_IsVehicleLocked[GetPlayerVehicleID(playerid)];
	switch (lockStatus)
	{
		case 0:
			{
				GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
				LockCar(GetPlayerVehicleID(playerid));
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = true;
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = true;
				PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
			}
		case 1:
			{
				GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = false;
				UnlockCar(GetPlayerVehicleID(playerid));
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = false;
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
	}
	return true;
}

CMD:mlock(playerid, const params[]) // audit pawn.cmd
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid,CGRADD,"Вы должны быть за рулем");
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_MECHANIC) return SendClientMessage(playerid,CGRADD,"Вы не механик.");
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 525) return SendClientMessage(playerid,CGRADD,"Вы не в машине механика.");
	new lockStatus = g_IsVehicleLocked[GetPlayerVehicleID(playerid)];
	switch (lockStatus)
	{
		case 0:
			{
				GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
				LockCar(GetPlayerVehicleID(playerid));
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = true;
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = true;
				PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
			}
		case 1:
			{
				GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
				g_IsVehicleLocked[GetPlayerVehicleID(playerid)] = false;
				UnlockCar(GetPlayerVehicleID(playerid));
				g_VehicleLockIndicator[GetPlayerVehicleID(playerid)] = false;
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
	}
	return true;
}

CMD:lock(playerid, const params[]) // audit pawn.cmd
{
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	new carId;
	if (g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return true;
	if(g_HouseInfo[house][E_HOUSE_CAR] <= 0) return SendClientMessage(playerid, CGRADD, "У вас нет машины.");
	carId = g_PlayerInfo[playerid][E_PLAYER_HOUSE]+1;
	if(g_HouseInfo[house][E_HOUSE_CAR] != 299)
	{
		carId = g_HouseInfo[house][E_HOUSE_CAR];
	}
	new lockStatus = g_IsVehicleLocked[carId];
	new Float:carX,Float:carY,Float:carZ;
	GetVehiclePos(carId, carX, carY, carZ);
	if(g_IsStolenVehicle[g_HouseInfo[house][E_HOUSE_CAR]] == true) return SendClientMessage(playerid, CGRADD, "Машина закрыта. Выкупите её");
	switch (lockStatus)
	{
		case 0:
			{
				if(IsPlayerInRangeOfPoint(playerid, 4.0, carX, carY, carZ) )
				{
					if(g_HouseInfo[house][E_HOUSE_CAR] == carId )
					{
						GameTextForPlayer(playerid, "~w~Car ~r~Lock", 5000, GAME_TEXT_NOTICE);
						PlayerPlaySound(playerid, 24600, 0.0, 0.0, 0.0);
						LockCar(g_HouseInfo[house][E_HOUSE_CAR]);
						g_IsVehicleLocked[g_HouseInfo[house][E_HOUSE_CAR]] = true;
						if(IsMotorcycle(g_HouseInfo[house][E_HOUSE_CAR])) { SetPlayerChatBubble(playerid,"закрыл(а) мотоцикл",CPURPLE,20.0,10000); }
						else { SetPlayerChatBubble(playerid,"закрыл(а) автомобиль",CPURPLE,20.0,10000); }
						g_VehicleLockIndicator[g_HouseInfo[house][E_HOUSE_CAR]] = true;
					}
				}
			}
		case 1:
			{
				if(IsPlayerInRangeOfPoint(playerid, 4.0, carX, carY, carZ) )
				{
					if(g_HouseInfo[house][E_HOUSE_CAR] == carId )
					{
						GameTextForPlayer(playerid, "~w~Car ~g~Unlock", 5000, GAME_TEXT_NOTICE);
						PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
						if(IsMotorcycle(g_HouseInfo[house][E_HOUSE_CAR])) { SetPlayerChatBubble(playerid,"открыл(а) мотоцикл",CPURPLE,20.0,10000); }
						else { SetPlayerChatBubble(playerid,"открыл(а) автомобиль",CPURPLE,20.0,10000); }
						g_IsVehicleLocked[g_HouseInfo[house][E_HOUSE_CAR]] = false;
						UnlockCar(g_HouseInfo[house][E_HOUSE_CAR]);
						g_VehicleLockIndicator[g_HouseInfo[house][E_HOUSE_CAR]] = false;
						return true;
					}
				}
			}
	}
	return true;
}

CMD:belt(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid))) return true;
	if(IsBoat(GetPlayerVehicleID(playerid))) return true;
	if(!g_Seatbelt[playerid])
	{
		g_Seatbelt[playerid] = true;
		g_ReportFloodDelay[playerid] = gettime() + 3;
		if(IsMotorcycle(GetPlayerVehicleID(playerid)))
		{
			SetPlayerAttachedObject(playerid, 3 , 18645, 2,0.070000, 0.000000, 0.000000, 88.000000, 75.000000, 0.000000);
			SetPlayerChatBubble(playerid, "надел(а) шлем", CPURPLE, 15.0, 100);
			GameTextForPlayer(playerid, "~g~Wearing a Helmet", 5000, GAME_TEXT_NOTICE);
			return true;
		}
		else
		{
			GameTextForPlayer(playerid, "~g~Belt Fastened", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "пристегнул(а) ремень безопасности", CPURPLE, 15.0, 1000);
			return true;
		}
	}
	else
	{
		g_Seatbelt[playerid] = false;
		if(IsMotorcycle(GetPlayerVehicleID(playerid)))
		{
			RemovePlayerAttachedObject(playerid,3);
			GameTextForPlayer(playerid, "~r~Helmet Shot", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "снял(а) шлем", CPURPLE, 15.0, 100);
			return true;
		}
		else
		{
			GameTextForPlayer(playerid, "~r~Belt Unfastened", 5000, GAME_TEXT_NOTICE);
			SetPlayerChatBubble(playerid, "расстегнул(а) ремень безопасности", CPURPLE, 15.0, 1000);
			return true;
		}
	}
}

CMD:eject(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(!IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Вы должны быть в машине.");
	if(GetPlayerState(playerid)!=PLAYER_STATE_DRIVER) return  	SendClientMessage(playerid,CGRADD,"Вы не водитель.");
	if(sscanf(params, "u", targetId)) return		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /eject [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, "Вы не можете выкинуть из машины себя.");
	if(IsPlayerInVehicle(targetId,GetPlayerVehicleID(playerid)))
	{
		SendClientMessage(playerid, CBLUEE, "Вы выкинули из машины %s.", PLAYER_NAME(targetId));
		SendClientMessage(targetId, CBLUEE, "%s выкинул(а) вас из машины.", PLAYER_NAME(playerid));
		RemovePlayerFromVehicleAC(targetId);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "Данный игрок не в вашей машине.");
}

//Public 35
public OnVehicleMod(playerid,vehicleid,componentid)
{
	new string[144];
	if(GetPlayerInterior(playerid) == 0)
	{
		format(string, sizeof(string), "[Античит] %s[%i] кикнут 'Тюнинг собейтом'",PLAYER_NAME(playerid),playerid);
		SendAdminMessage(CORANGE,string,1);
		SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9004");
		RemoveVehicleComponent(vehicleid,componentid);
		SetVehicleToRespawn(vehicleid);
		KickPlayerDelayed(playerid);
	}
	return true;
}

//Public 36
public OnVehicleRespray(playerid, vehicleid, color1, color2)
{
	g_InTuning[playerid] = true;
	return 1;
}

//Public 38
public OnVehicleSpawn(vehicleid)
{
	new string[40];
	if(g_IsServerVehicle[vehicleid] == false)
	{
		format(string, sizeof(string), "[ADM]: ID%i созданная машина автоматом удалена(/veh)",vehicleid);
		SendAdminMessage(CORANGE,string,1);
		RemoveVehicle(vehicleid);
		return true;
	}
	RepairHouseCar(vehicleid);
	g_VehicleGangMaterials[vehicleid] = 0;
	g_IsVehicleLocked[vehicleid] = false;
	SetVehicleNumberPlate(vehicleid, NAME_SERVER); // audit bug: the macro was inside the quotes
	for (new gunSlot = 0; gunSlot < 7; gunSlot++) { g_VehicleGuns[vehicleid][gunSlot] = 0; g_VehicleAmmo[vehicleid][gunSlot] = 0; }
	if(vehicleid >= g_MechanicVehicles[0] && vehicleid <= g_MechanicVehicles[12] ||  vehicleid >= g_TaxiVehicles[0] && vehicleid <= g_TaxiVehicles[61] || vehicleid >= g_BusVehicles[0] && vehicleid <= g_BusVehicles[21])
	{
		g_IsVehicleLocked[vehicleid] = false;
		UnlockCar(vehicleid);
		g_VehicleLockIndicator[vehicleid] = false;
	}
	if(g_IsStolenVehicle[vehicleid] == true) {  g_IsStolenVehicle[vehicleid] = false; }
	if(vehicleid >= g_SchoolVehicles[0] && vehicleid <= g_SchoolVehicles[9])
	{
		g_VehicleFuel[vehicleid] = 100;
	}
	if(vehicleid >= g_TaxiVehicles[0] && vehicleid <= g_TaxiVehicles[61] || vehicleid >= g_HotdogVehicles[0] && vehicleid <= g_HotdogVehicles[6] || vehicleid >= g_MechanicVehicles[0] && vehicleid <= g_MechanicVehicles[12])
	{
		g_VehicleFuel[vehicleid] = 50;
	}
	if(g_IsRobbedVehicle[vehicleid] == true)
	{
		Delete3DText(g_RobbedVehicleLabel[vehicleid]);
		g_IsRobbedVehicle[vehicleid] = false;
	}
	return true;
}

//Public 41
public OnVehicleDamageStatusUpdate(vehicleid, playerid)
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	new Float:carX,Float:carY,Float:carZ;
	new Float:vehicleHealth;
	GetVehicleHealth(vehicleid, vehicleHealth);
	new Float:health;
	GetPlayerHealth(playerid,health);
	if (GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		g_VehicleHitCount[playerid] +=1;
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TRUCKER && g_TruckerCargoType[playerid] !=0)
		{
			if(IsTruck(vehicleid))
			{
				g_TruckHitCount[playerid] += 1;
				if(g_TruckerCargoWeight[playerid] >= 4 && g_TruckHitCount[playerid] > 5 )
				{
					GetVehiclePos(g_TruckerTrailer[playerid],carX,carY,carZ);
					if(IsPlayerInRangeOfPoint(playerid,30,carX,carY,carZ))
					{
						g_TruckerCargoWeight[playerid] -= 3;
						SendClientMessage(playerid, 0x00D535AA, "{C42100}Вы потеряли часть груза");
						g_TruckHitCount[playerid] = 0;
						return true;
					}
				}
			}
		}
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE && g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] < 1)
		{
			if(vehicleid == g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR])
			{
				SendClientMessage(playerid,0xB30000AA,"Ваша машина разбита, вы не можете на ней ездить.");
				g_VehicleFuel[vehicleid] = 0;
				g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 0;
				RemovePlayerFromVehicleAC(playerid);
				return true;
			}
		}
		if(g_VehicleHitCount[playerid] > 5 &&  g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE)
		{
			if(vehicleid == g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR])
			{
				g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] -= 1;
			}
			g_VehicleHitCount[playerid] = 0;
		}
		if(!g_Seatbelt[playerid])
		{
			SetPlayerHealthAC(playerid, health - 5.0);
		}
	}
	return true;
}

// номер удалённой машины достаётся новой: возвращаем начальные значения
stock ResetVehicleData(vehicleId)
{
	if(g_IsRobbedVehicle[vehicleId]) Delete3DText(g_RobbedVehicleLabel[vehicleId]);
	g_IsRobbedVehicle[vehicleId] = false;
	g_IsServerVehicle[vehicleId] = true;
	g_IsHouseVehicle[vehicleId] = false;
	g_IsStolenVehicle[vehicleId] = false;
	g_IsVehicleLocked[vehicleId] = false;
	g_VehicleLockIndicator[vehicleId] = false;
	g_JerrycanInVehicle[vehicleId] = false;
	g_VehicleFuel[vehicleId] = 50;
	g_VehicleGangMaterials[vehicleId] = 0;
	g_VehicleArmyMaterials[vehicleId] = 0;
	g_HelicopterMaterials[vehicleId] = 0;
	g_FuelTruckLoad[vehicleId] = 0;
	g_ProductVehicleLoad[vehicleId] = 0;
	for(new i = 0; i < 7; i++)
	{
		g_VehicleGuns[vehicleId][i] = 0;
		g_VehicleAmmo[vehicleId][i] = 0;
	}
	return true;
}

// удалять машины только этой функцией, а не DestroyVehicle
stock RemoveVehicle(vehicleId)
{
	if(!IsValidVehicle(vehicleId)) return false;
	ResetVehicleData(vehicleId);
	Iter_Remove(RaceVehicle, vehicleId);
	return DestroyVehicle(vehicleId);
}

stock UnlockCar(carId)
{
	g_VehicleLockIndicator[carId] = false;
	g_IsVehicleLocked[carId] = false;
	GetVehicleParamsEx(carId,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	SetVehicleParamsEx(carId,g_VehicleEngine,g_VehicleLights,g_VehicleAlarm,0,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
	foreach (new i : Player) SetVehicleParamsForPlayer(carId,i,0,0);
	return true;
}

stock LockCar(carId)
{
	g_IsVehicleLocked[carId] = true;
	foreach (new i : Player) SetVehicleParamsForPlayer(carId,i,0,1);
}

stock SyncLockedDoors(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		foreach (new i : Vehicle)
		{
			if(g_IsVehicleLocked[i]) SetVehicleParamsForPlayer(i,playerid,0,1);
		}
	}
	return true;
}

stock ResetPlayerCarDamage(playerid)
{
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2] = 0;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3] = 0;
	return false;
}
