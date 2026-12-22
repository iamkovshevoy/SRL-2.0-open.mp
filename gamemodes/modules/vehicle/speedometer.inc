/*
	SRL - vehicle/speedometer
	Спидометр
*/
#if defined _srl_vehicle_speedometer_included
	#endinput
#endif
#define _srl_vehicle_speedometer_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnSpawnReset(playerid)
{
	HideSpeedometer(playerid);
	return 1;
}

/*stock DestroyTexdraws(playerid)
{
    TextDrawDestroy(SPEEDOMETR[playerid][0]);
    TextDrawDestroy(SPEEDOMETR[playerid][1]);
    TextDrawDestroy(SPEEDOMETR[playerid][2]);
    TextDrawDestroy(SPEEDOMETR[playerid][3]);
    TextDrawDestroy(SPEEDOMETR[playerid][4]);
    TextDrawDestroy(SPEEDOMETR[playerid][5]);
    TextDrawDestroy(SPEEDOMETR[playerid][6]);
    TextDrawDestroy(SPEEDOMETR[playerid][7]);
	TextDrawDestroy(LOGOURL[playerid][0]);
	TextDrawDestroy(LOGOURL[playerid][1]);
	return true;
}*/

/*The New спидометр*/
// что сейчас написано на спидометре: клиенту уходит только изменившееся
static enum E_SPEEDOMETER
{
	E_SPEEDOMETER_SPEED,
	E_SPEEDOMETER_FUEL,
	E_SPEEDOMETER_COLOR,
	E_SPEEDOMETER_LOCK,
	E_SPEEDOMETER_BELT,
	E_SPEEDOMETER_LIGHTS
}
static s_Speedometer[MAX_PLAYERS][E_SPEEDOMETER];

static stock bool:SpeedometerChanged(playerid, E_SPEEDOMETER:field, value)
{
	if(s_Speedometer[playerid][field] == value) return false;
	s_Speedometer[playerid][field] = value;
	return true;
}

forward SpeedometerTimer(playerid);

public SpeedometerTimer(playerid)
{
	new vehicleId = GetPlayerVehicleID(playerid), speed = GetPlayerVehicleSpeed(playerid); // audit perf: evaluated once per tick
	g_FuelTick[playerid]+=1;
	GetVehicleParamsEx(vehicleId, g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, g_VehicleBoot, g_VehicleObjective);
	if(g_VehicleFuel[vehicleId] <= 0 && speed > 0 && !IsVehicleWithoutSpeedometer(vehicleId))
	{
		g_VehicleFuel[vehicleId] = 0;
		if(g_VehicleEngine != 0 || g_VehicleLights != 0)
		{
			g_VehicleEngine = 0;
			g_VehicleLights = 0;
			SetVehicleParamsEx(vehicleId,0,0,g_VehicleAlarm,g_VehicleDoors,g_VehicleBonnet,g_VehicleBoot,g_VehicleObjective);
		}
	}
	new string[100], fuel = g_VehicleFuel[vehicleId], fuelColor = 0x00FF00AA;
	if(fuel > 200) fuelColor = 0xE8E800AA;
	else if(fuel < 40) fuelColor = 0xFF0000AA;
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_SPEED, speed))
	{
		format(string, 4, "%i", speed);
		TextDrawSetString(g_SpeedometerTextDraw[playerid][1], string);
	}
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_LOCK, g_VehicleLockIndicator[vehicleId])) TextDrawSetString(g_SpeedometerTextDraw[playerid][7], g_VehicleLockIndicator[vehicleId] ? "~r~[]" : "~g~][");
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_BELT, g_Seatbelt[playerid])) TextDrawSetString(g_SpeedometerTextDraw[playerid][3], g_Seatbelt[playerid] ? "~g~Belt" : "~r~Belt");
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_LIGHTS, g_VehicleLights == 1)) TextDrawSetString(g_SpeedometerTextDraw[playerid][4], g_VehicleLights == 1 ? "~y~Light" : " ");
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_FUEL, fuel))
	{
		format(string, sizeof(string), "%i", fuel);
		TextDrawSetString(g_SpeedometerTextDraw[playerid][5], string);
	}
	if(SpeedometerChanged(playerid, E_SPEEDOMETER_COLOR, fuelColor))
	{
		TextDrawColour(g_SpeedometerTextDraw[playerid][5], fuelColor);
		TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][5]);
	}
	if(IsPlayerInAnyVehicle(playerid))
	{
		new Float:posX, Float:posY, Float:posZ;//переменные
		GetPlayerPos(playerid, posX, posY, posZ);//проверка на координаты
		if(speed > 123 && posZ < 30)
		{
			format(string, sizeof(string), "[Античит] %s[%i] кикнут 'СпидХак'",PLAYER_NAME(playerid),playerid);
			SendAdminMessage(CORANGE,string,1);
			SendClientMessage(playerid,CORANGE,"Вы были кикнуты по подозрению в читерстве. #9011");
			KickPlayerDelayed(playerid);
		}
	}
	//---------------------------------------------------------------------------
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_FuelTick[playerid] >= 120)
	{
		new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		if(g_VehicleEngine != 0)
		{
			if(g_VehicleFuel[vehicleId] > 0)
			{
				if(IsSuperCar(vehicleId)) {  g_VehicleFuel[vehicleId] -= 2; }
				else { g_VehicleFuel[vehicleId] -= 1; }
			}
			g_FuelTick[playerid] = 0;
			if(house !=NO_HOUSE)
			{
				if(vehicleId == g_HouseInfo[house][E_HOUSE_CAR])
				{
					if(g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] > 0)
					{
						if(IsSuperCar(vehicleId)) {  g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] -= 2; }
						else { g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] -= 1; }
					}
				}
			}
		}
	}
	return true;
}

stock DestroySpeedometer(playerid)
{
	for(new k = 0; k < 8; k++)
	{
		if(g_SpeedometerTextDraw[playerid][k] != INVALID_TEXT_DRAW)
		{
			TextDrawDestroy(g_SpeedometerTextDraw[playerid][k]);
		}
		g_SpeedometerTextDraw[playerid][k] = INVALID_TEXT_DRAW;
	}
	return 1;
}

stock CreateSpeedometer(playerid)
{
	for(new E_SPEEDOMETER:i; i < E_SPEEDOMETER; i++) s_Speedometer[playerid][i] = cellmin; // новые текстдравы: отправить всё заново
	g_SpeedometerTextDraw[playerid][1] = TextDrawCreate(441.000000, 362.000000, "000");
	TextDrawAlignment(g_SpeedometerTextDraw[playerid][1], TEXT_DRAW_ALIGN:3);
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][1], CBLUEE);
	TextDrawFont(g_SpeedometerTextDraw[playerid][1], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][1], 0.740000, 4.299999);
	TextDrawColour(g_SpeedometerTextDraw[playerid][1], 255);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][1], 1);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][1], true);

	g_SpeedometerTextDraw[playerid][0] = TextDrawCreate(571.000000, 364.000000, "BG"); // В центре чёрный
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][0], 255);
	TextDrawFont(g_SpeedometerTextDraw[playerid][0], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][0], 0.000000, 4.200000);
	TextDrawColour(g_SpeedometerTextDraw[playerid][0], CBOX);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][0], 0);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][0], true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][0], 1);
	TextDrawUseBox(g_SpeedometerTextDraw[playerid][0], true);
	TextDrawBoxColour(g_SpeedometerTextDraw[playerid][0], CBOX);
	TextDrawTextSize(g_SpeedometerTextDraw[playerid][0], 387.000000, 2.000000);

	g_SpeedometerTextDraw[playerid][2] = TextDrawCreate(446.000000, 367.000000, "KPH");
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][2], 255);
	TextDrawFont(g_SpeedometerTextDraw[playerid][2], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][2], 0.329999, 1.099999);
	TextDrawColour(g_SpeedometerTextDraw[playerid][2], -1);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][2], 0);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][2], true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][2], 0);

	g_SpeedometerTextDraw[playerid][3] = TextDrawCreate(479.000000, 367.000000, "//");
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][3], 255);
	TextDrawFont(g_SpeedometerTextDraw[playerid][3], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][3], 0.329999, 1.099999);
	TextDrawColour(g_SpeedometerTextDraw[playerid][3], -1);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][3], 1);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][3], true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][3], 0);

	g_SpeedometerTextDraw[playerid][4] = TextDrawCreate(520.000000, 367.000000, "_");
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][4], 255);
	TextDrawFont(g_SpeedometerTextDraw[playerid][4], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][4], 0.329999, 1.099999);
	TextDrawColour(g_SpeedometerTextDraw[playerid][4], -1);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][4], 1);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][4], true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][4], 0);

	g_SpeedometerTextDraw[playerid][6] = TextDrawCreate(460.000000, 350.000000, "_");
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][6], 255);
	TextDrawFont(g_SpeedometerTextDraw[playerid][6], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][6], 0.329999, 1.099999);
	TextDrawColour(g_SpeedometerTextDraw[playerid][6], 0xFFFF00AA);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][6], 1);
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][6], true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][6], 0);

	g_SpeedometerTextDraw[playerid][7] = TextDrawCreate(446.000000, 385.000000, "_");//сам Text Draw Status
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][7], CBLACK);//обводка текста
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][7],0.399999,1.010000);//размер текста
	TextDrawFont(g_SpeedometerTextDraw[playerid][7], TEXT_DRAW_FONT:1);//стиль
	TextDrawColour(g_SpeedometerTextDraw[playerid][7], CGREEN);//цвет текста
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][7], 1);//размер обводки
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][7],true);
	TextDrawSetShadow(g_SpeedometerTextDraw[playerid][7],1);//тень

	g_SpeedometerTextDraw[playerid][5] = TextDrawCreate(473.000000, 385.000000, "_");//сам Text Draw fuel
	//	TextDrawAlignment(SPEEDOMETR[playerid][5], 3);
	TextDrawBackgroundColour(g_SpeedometerTextDraw[playerid][5], CBLACK);//обводка текста
	TextDrawLetterSize(g_SpeedometerTextDraw[playerid][5],0.399999,1.010000);//размер текста
	TextDrawFont(g_SpeedometerTextDraw[playerid][5], TEXT_DRAW_FONT:2);//стиль
	TextDrawColour(g_SpeedometerTextDraw[playerid][5], 0x00FF00AA);
	TextDrawSetOutline(g_SpeedometerTextDraw[playerid][5], 1);//размер обводки
	TextDrawSetProportional(g_SpeedometerTextDraw[playerid][5],true);

	return false;
}

stock ShowSpeedometer(playerid)
{
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][1]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][0]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][5]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][7]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][2]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][3]);
	TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][4]);
	if(g_CheckpointActive[playerid]) { TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]); }
	return true;
}

stock HideSpeedometer(playerid)
{
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][0]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][1]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][2]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][3]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][4]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][5]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][7]);
	TextDrawHideForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]);
	return true;
}

stock GetPlayerSpeed(playerid)
{
	if(playerid != INVALID_PLAYER_ID)
	{
		new Float:velocity[3],Float:speed;
		GetPlayerVelocity(playerid, velocity[0], velocity[1], velocity[2]);
		speed = VectorSize(velocity[0], velocity[1], velocity[2])*200;
		return floatround(speed,floatround_round);
	}
	return INVALID_PLAYER_ID;
}

stock GetPlayerVehicleSpeed(playerid)//Функция с помощью которой мы получаем скорость автомобиля
{
	new Float:x, Float:y, Float:z;
	if(IsPlayerInAnyVehicle(playerid)) GetVehicleVelocity(GetPlayerVehicleID(playerid), x, y, z);
	else GetPlayerVelocity(playerid, x, y, z);
	return floatround(VectorSize(x, y, z) * 100);
}
