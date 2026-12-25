#if defined _srl_vehicle_speedometer_included
	#endinput
#endif
#define _srl_vehicle_speedometer_included

#include <YSI_Coding\y_hooks>

forward SpeedometerTimer(playerid);


static enum E_SPEEDOMETER
{
	s_speed,
	s_fuel,
	s_color,
	s_lock,
	s_belt,
	s_lights
}

static speedometer[MAX_PLAYERS][E_SPEEDOMETER];



static stock bool:SpeedometerChanged(playerid, E_SPEEDOMETER:field, value)
{
	if(speedometer[playerid][field] == value)
		return false;


	speedometer[playerid][field] = value;


	return true;
}



hook OnSpawnReset(playerid)
{
	HideSpeedometer(playerid);

	return 1;
}


public SpeedometerTimer(playerid)
{
	new
		vehicle_id = GetPlayerVehicleID(playerid),
		speed = GetPlayerVehicleSpeed(playerid);

	fuel_tick[playerid] += 1;


	GetVehicleParamsEx(
		vehicle_id,
		vehicle_engine,
		vehicle_lights,
		vehicle_alarm,
		vehicle_doors,
		vehicle_bonnet,
		vehicle_boot,
		vehicle_objective
	);

	if(vehicle_fuel[vehicle_id] <= 0)
	{
		if(speed > 0)
		{
			if(!IsVehicleWithoutSpeedometer(vehicle_id))
			{
				vehicle_fuel[vehicle_id] = 0;


				if(vehicle_engine != 0 || vehicle_lights != 0)
				{
					vehicle_engine = 0;
					vehicle_lights = 0;


					SetVehicleParamsEx(
						vehicle_id,
						0,
						0,
						vehicle_alarm,
						vehicle_doors,
						vehicle_bonnet,
						vehicle_boot,
						vehicle_objective
					);
				}
			}
		}
	}


	new
		string[100],
		fuel = vehicle_fuel[vehicle_id],
		fuel_color = 0x00FF00AA;

	if(fuel > 200)
		fuel_color = 0xE8E800AA;

	else if(fuel < 40)
		fuel_color = 0xFF0000AA;


	if(SpeedometerChanged(playerid, s_speed, speed))
	{
		format(string, 4, "%i", speed);
		TextDrawSetString(speedometer_text_draw[playerid][1], string);
	}


	if(SpeedometerChanged(playerid, s_lock, vehicle_lock_indicator[vehicle_id]))
		TextDrawSetString(speedometer_text_draw[playerid][7], vehicle_lock_indicator[vehicle_id] ? "~r~[]" : "~g~][");


	if(SpeedometerChanged(playerid, s_belt, seatbelt[playerid]))
		TextDrawSetString(speedometer_text_draw[playerid][3], seatbelt[playerid] ? "~g~Belt" : "~r~Belt");


	if(SpeedometerChanged(playerid, s_lights, vehicle_lights == 1))
		TextDrawSetString(speedometer_text_draw[playerid][4], vehicle_lights == 1 ? "~y~Light" : " ");


	if(SpeedometerChanged(playerid, s_fuel, fuel))
	{
		format(string, sizeof string, "%i", fuel);
		TextDrawSetString(speedometer_text_draw[playerid][5], string);
	}


	if(SpeedometerChanged(playerid, s_color, fuel_color))
	{
		TextDrawColour(speedometer_text_draw[playerid][5], fuel_color);
		TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][5]);
	}


	if(IsPlayerInAnyVehicle(playerid))
	{
		new
			Float:pos_x,
			Float:pos_y,
			Float:pos_z;

		GetPlayerPos(playerid, pos_x, pos_y, pos_z);


		if(speed > 123)
		{
			if(pos_z < 30)
			{
				format(string, sizeof string, "[Античит] %s[%i] кикнут 'СпидХак'", PlayerName(playerid), playerid);
				SendAdminMessage(CORANGE, string, 1);
				SendClientMessage(playerid, CORANGE, "Вы были кикнуты по подозрению в читерстве. #9011");
				KickPlayerDelayed(playerid);
			}
		}
	}


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(fuel_tick[playerid] >= 120)
		{
			new house = player_info[playerid][pd_house];

			if(vehicle_engine != 0)
			{
				if(vehicle_fuel[vehicle_id] > 0)
				{
					if(IsSuperCar(vehicle_id))
						vehicle_fuel[vehicle_id] -= 2;
					else
						vehicle_fuel[vehicle_id] -= 1;
				}


				fuel_tick[playerid] = 0;


				if(house != NO_HOUSE)
				{
					if(vehicle_id == house_info[house][hd_car])
					{
						if(player_info[playerid][pd_car_fuel] > 0)
						{
							if(IsSuperCar(vehicle_id))
								player_info[playerid][pd_car_fuel] -= 2;
							else
								player_info[playerid][pd_car_fuel] -= 1;
						}
					}
				}
			}
		}
	}


	return 1;
}



stock DestroySpeedometer(playerid)
{
	for(new k = 0; k < 8; k++)
	{
		if(speedometer_text_draw[playerid][k] != INVALID_TEXT_DRAW)
			TextDrawDestroy(speedometer_text_draw[playerid][k]);


		speedometer_text_draw[playerid][k] = INVALID_TEXT_DRAW;
	}

	return 1;
}


stock CreateSpeedometer(playerid)
{
	for(new E_SPEEDOMETER:i; i < E_SPEEDOMETER; i++)
		speedometer[playerid][i] = cellmin;


	speedometer_text_draw[playerid][1] = TextDrawCreate(441.000000, 362.000000, "000");

	TextDrawAlignment(speedometer_text_draw[playerid][1], TEXT_DRAW_ALIGN:3);
	TextDrawBackgroundColour(speedometer_text_draw[playerid][1], CBLUEE);
	TextDrawFont(speedometer_text_draw[playerid][1], TEXT_DRAW_FONT:3);
	TextDrawLetterSize(speedometer_text_draw[playerid][1], 0.740000, 4.299999);
	TextDrawColour(speedometer_text_draw[playerid][1], 255);
	TextDrawSetOutline(speedometer_text_draw[playerid][1], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][1], true);


	speedometer_text_draw[playerid][0] = TextDrawCreate(571.000000, 364.000000, "BG");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][0], 255);
	TextDrawFont(speedometer_text_draw[playerid][0], TEXT_DRAW_FONT:1);
	TextDrawLetterSize(speedometer_text_draw[playerid][0], 0.000000, 4.200000);
	TextDrawColour(speedometer_text_draw[playerid][0], CBOX);
	TextDrawSetOutline(speedometer_text_draw[playerid][0], 0);
	TextDrawSetProportional(speedometer_text_draw[playerid][0], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][0], 1);
	TextDrawUseBox(speedometer_text_draw[playerid][0], true);
	TextDrawBoxColour(speedometer_text_draw[playerid][0], CBOX);
	TextDrawTextSize(speedometer_text_draw[playerid][0], 387.000000, 2.000000);


	speedometer_text_draw[playerid][2] = TextDrawCreate(446.000000, 367.000000, "KPH");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][2], 255);
	TextDrawFont(speedometer_text_draw[playerid][2], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(speedometer_text_draw[playerid][2], 0.329999, 1.099999);
	TextDrawColour(speedometer_text_draw[playerid][2], -1);
	TextDrawSetOutline(speedometer_text_draw[playerid][2], 0);
	TextDrawSetProportional(speedometer_text_draw[playerid][2], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][2], 0);


	speedometer_text_draw[playerid][3] = TextDrawCreate(479.000000, 367.000000, "//");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][3], 255);
	TextDrawFont(speedometer_text_draw[playerid][3], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(speedometer_text_draw[playerid][3], 0.329999, 1.099999);
	TextDrawColour(speedometer_text_draw[playerid][3], -1);
	TextDrawSetOutline(speedometer_text_draw[playerid][3], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][3], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][3], 0);


	speedometer_text_draw[playerid][4] = TextDrawCreate(520.000000, 367.000000, "_");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][4], 255);
	TextDrawFont(speedometer_text_draw[playerid][4], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(speedometer_text_draw[playerid][4], 0.329999, 1.099999);
	TextDrawColour(speedometer_text_draw[playerid][4], -1);
	TextDrawSetOutline(speedometer_text_draw[playerid][4], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][4], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][4], 0);


	speedometer_text_draw[playerid][6] = TextDrawCreate(460.000000, 350.000000, "_");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][6], 255);
	TextDrawFont(speedometer_text_draw[playerid][6], TEXT_DRAW_FONT:2);
	TextDrawLetterSize(speedometer_text_draw[playerid][6], 0.329999, 1.099999);
	TextDrawColour(speedometer_text_draw[playerid][6], 0xFFFF00AA);
	TextDrawSetOutline(speedometer_text_draw[playerid][6], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][6], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][6], 0);


	speedometer_text_draw[playerid][7] = TextDrawCreate(446.000000, 385.000000, "_");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][7], CBLACK);
	TextDrawLetterSize(speedometer_text_draw[playerid][7], 0.399999, 1.010000);
	TextDrawFont(speedometer_text_draw[playerid][7], TEXT_DRAW_FONT:1);
	TextDrawColour(speedometer_text_draw[playerid][7], CGREEN);
	TextDrawSetOutline(speedometer_text_draw[playerid][7], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][7], true);
	TextDrawSetShadow(speedometer_text_draw[playerid][7], 1);


	speedometer_text_draw[playerid][5] = TextDrawCreate(473.000000, 385.000000, "_");

	TextDrawBackgroundColour(speedometer_text_draw[playerid][5], CBLACK);
	TextDrawLetterSize(speedometer_text_draw[playerid][5], 0.399999, 1.010000);
	TextDrawFont(speedometer_text_draw[playerid][5], TEXT_DRAW_FONT:2);
	TextDrawColour(speedometer_text_draw[playerid][5], 0x00FF00AA);
	TextDrawSetOutline(speedometer_text_draw[playerid][5], 1);
	TextDrawSetProportional(speedometer_text_draw[playerid][5], true);


	return 0;
}


stock ShowSpeedometer(playerid)
{
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][1]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][0]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][5]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][7]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][2]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][3]);
	TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][4]);


	if(checkpoint_active[playerid])
		TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][6]);


	return 1;
}


stock HideSpeedometer(playerid)
{
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][0]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][1]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][2]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][3]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][4]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][5]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][7]);
	TextDrawHideForPlayer(playerid, speedometer_text_draw[playerid][6]);

	return 1;
}


stock GetPlayerSpeed(playerid)
{
	if(playerid != INVALID_PLAYER_ID)
	{
		new
			Float:velocity[3],
			Float:speed;

		GetPlayerVelocity(playerid, velocity[0], velocity[1], velocity[2]);


		speed = VectorSize(velocity[0], velocity[1], velocity[2]) * 200;


		return floatround(speed, floatround_round);
	}

	return INVALID_PLAYER_ID;
}


stock GetPlayerVehicleSpeed(playerid)
{
	new
		Float:x,
		Float:y,
		Float:z;

	if(IsPlayerInAnyVehicle(playerid))
		GetVehicleVelocity(GetPlayerVehicleID(playerid), x, y, z);
	else
		GetPlayerVelocity(playerid, x, y, z);

	return floatround(VectorSize(x, y, z) * 100);
}
