#if defined _srl_core_streamer_included
	#endinput
#endif
#define _srl_core_streamer_included

new label_hash[1024];

new player_checkpoint[MAX_PLAYERS];
new player_race_checkpoint[MAX_PLAYERS];



stock Create3DText(
	const text[],
	color,
	Float:x,
	Float:y,
	Float:z,
	Float:draw_distance,
	virtualworld,
	bool:test_los = false
)
{
	new id = _:CreateDynamic3DTextLabel(
		text,
		color,
		x,
		y,
		z,
		draw_distance,
		INVALID_PLAYER_ID,
		INVALID_VEHICLE_ID,
		_:test_los,
		virtualworld
	);

	if(id > 0)
	{
		if(id < sizeof label_hash)
			label_hash[id] = 0;
	}

	return id;
}


stock Delete3DText(labelid)
{
	return DestroyDynamic3DTextLabel(Text3D:labelid);
}


stock Update3DText(labelid, color, const text[])
{
	return UpdateDynamic3DTextLabelText(Text3D:labelid, color, text);
}


stock AttachLabelToVehicle(labelid, vehicleid, Float:x, Float:y, Float:z)
{
	Streamer_SetIntData(STREAMER_TYPE_3D_TEXT_LABEL, labelid, E_STREAMER_ATTACHED_VEHICLE, vehicleid);
	Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, labelid, E_STREAMER_X, x);
	Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, labelid, E_STREAMER_Y, y);
	Streamer_SetFloatData(STREAMER_TYPE_3D_TEXT_LABEL, labelid, E_STREAMER_Z, z);

	return 1;
}


stock RemovePlayerAttachedObjects(playerid)
{
	RemovePlayerAttachedObject(playerid, 1);
	RemovePlayerAttachedObject(playerid, 2);
	RemovePlayerAttachedObject(playerid, 3);
	RemovePlayerAttachedObject(playerid, 4);
	RemovePlayerAttachedObject(playerid, 0);

	return 1;
}


stock UpdateLabelCached(id, color, const text[])
{
	new slot = _:id;

	if(slot < 0 || slot >= sizeof label_hash)
		return Update3DText(id, color, text);


	new hash = color | 1;

	for(new k = 0; text[k] != '\0'; k++)
		hash = hash * 31 + text[k];


	if(label_hash[slot] == hash)
		return 1;


	label_hash[slot] = hash;


	return Update3DText(id, color, text);
}


stock HandlePropertyPickup(playerid, pickupid)
{
	new
		Float:old_x,
		Float:old_y,
		Float:old_z,
		string[200],
		text[50],
		debt_text[40],
		house_class[5];

	GetPlayerPos(playerid, old_x, old_y, old_z);

	if(old_x != 0.0)
	{
		if(old_y != 0.0)
		{
			if(old_z != 0.0)
			{
				for(new b = 0; b < sizeof workshop_info; b++)
				{
					if(IsPlayerInRangeOfPoint(playerid, 1.75, workshop_info[b][wd_entrance_x], workshop_info[b][wd_entrance_y], workshop_info[b][wd_entrance_z]))
					{
						if(workshop_info[b][wd_owned] == 0)
							return Dialog_Show(playerid, Dialog:WorkshopForSale);


						if(workshop_info[b][wd_locked] == 1)
							return GameTextForPlayer(playerid, "~w~Auto Repair ~r~Locked", 5000, GAME_TEXT_NOTICE);
					}
				}


				for(new b = 0; b < sizeof business_info; b++)
				{
					if(IsPlayerInRangeOfPoint(playerid, 1.75, business_info[b][bd_entrance_x], business_info[b][bd_entrance_y], business_info[b][bd_entrance_z]))
					{
						if(business_info[b][bd_owned] == 0)
							return GameTextForPlayer(playerid, "~b~Enter to buy: ~w~/buybiz", 2000, 1);


						switch(b)
						{
							case 0, 1, 2, 3, 4, 5, 34, 35, 28:
							{
								if(player_info[playerid][pd_business] == b)
								{
									if(business_info[b][bd_owned] == 1)
									{
										SetPlayerInterior(playerid, business_info[b][bd_interior]);
										SetPlayerPosAC(
											playerid,
											business_info[b][bd_exit_x],
											business_info[b][bd_exit_y],
											business_info[b][bd_exit_z]
										);
										SetPlayerVirtualWorld(playerid, business_info[b][bd_world]);
										SetPlayerFacingAngle(playerid, business_info[b][bd_angle]);

										return 1;
									}
								}

								else if(!business_entered[playerid])
								{
									if(business_info[b][bd_locked] == 1)
										return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);


									format(
										string,
										sizeof string,
										"{FFFFFF}Желаете войти за {22E01B}$%i?",
										business_info[b][bd_entrance_cost]
									);
									Dialog_Open(
										playerid,
										Dialog:EnterBuildingC,
										DIALOG_STYLE_MSGBOX,
										"{30C3F0}Вход:",
										string,
										BUTTON_YES,
										BUTTON_NO
									);


									return 1;
								}

								else
								{
									if(business_info[b][bd_owned] == 1)
									{
										SetPlayerInterior(playerid, business_info[b][bd_interior]);
										SetPlayerPosAC(
											playerid,
											business_info[b][bd_exit_x],
											business_info[b][bd_exit_y],
											business_info[b][bd_exit_z]
										);
										SetPlayerVirtualWorld(playerid, business_info[b][bd_world]);
										SetPlayerFacingAngle(playerid, business_info[b][bd_angle]);
										GameTextForPlayer(playerid, "Welcome", 5000, 1);
									}

									return 1;
								}
							}

							default:
							{
								if(business_info[b][bd_owned] == 1)
								{
									SetPlayerInterior(playerid, business_info[b][bd_interior]);
									SetPlayerPosAC(
										playerid,
										business_info[b][bd_exit_x],
										business_info[b][bd_exit_y],
										business_info[b][bd_exit_z]
									);
									SetPlayerVirtualWorld(playerid, business_info[b][bd_world]);
									SetPlayerFacingAngle(playerid, business_info[b][bd_angle]);
								}

								return 1;
							}
						}
					}
				}


				for(new h = 0; h < sizeof house_info; h++)
				{
					if(house_info[h][hd_pickup] != pickupid)
						continue;


					if(IsPlayerInRangeOfPoint(playerid, 0.9, house_info[h][hd_entrance][0], house_info[h][hd_entrance][1], house_info[h][hd_entrance][2]))
					{
						if(house_pickup_delay[playerid] > gettime())
							return 1;


						switch(house_info[h][hd_class])
						{
							case 0:
								house_class = "N";

							case 1:
								house_class = "D";

							case 2:
								house_class = "C";

							case 3:
								house_class = "B";

							default:
								house_class = "A";
						}


						if(house_info[h][hd_owned] == 1)
						{
							if(house_info[h][hd_account] <= -2000)
								debt_text = "{B0A7AB}(Должник)";


							switch(house_info[h][hd_owner_online])
							{
								case 0:
									text = "{F70505}Не в сети{FFFFFF}";

								case 1:
									text = "{05F731}В сети{FFFFFF}";
							}


							format(
								string,
								sizeof string,
								"{ABA4A7}Жилец: %s {FFFFFF}[%s]\n{ABA4A7}Класс: {70F51D}%s\n{ABA4A7}Номер дома: {70F51D}%i\n{ABA4A7}Домашний счёт: {70F51D}$%i %s",
								house_info[h][hd_owner],
								text,
								house_class,
								h,
								house_info[h][hd_account],
								debt_text
							);
							Dialog_Open(
								playerid,
								Dialog:HouseOccupied,
								DIALOG_STYLE_MSGBOX,
								"{F23D3D}Дом занят:",
								string,
								"Войти",
								BUTTON_HIDE
							);


							return 1;
						}
						else
						{
							format(
								string,
								sizeof string,
								"{ABA4A7}Цена: {70F51D}$%i\n{ABA4A7}Класс: {70F51D}%s\n{ABA4A7}Номер дома: {70F51D}%i",
								house_info[h][hd_price],
								house_class,
								h
							);
							Dialog_Open(
								playerid,
								Dialog:HouseForSale,
								DIALOG_STYLE_MSGBOX,
								"{8ECF3A}Дом на продаже:",
								string,
								"Купить",
								BUTTON_HIDE
							);

							return 1;
						}
					}
				}
			}
		}
	}

	return 1;
}


stock SetPlayerGpsPoint(playerid, Float:x, Float:y, Float:z, Float:size)
{
	SendClientMessage(
		playerid,
		-1,
		"Расстояние: {F7FF05}%.1f {FFFFFF}метров",
		GetPlayerDistanceFromPoint(playerid, x, y, z)
	);
	SetPlayerRaceCP(playerid, CP_TYPE:1, x, y, z, 0, 0, 0, size);


	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid)))
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		TextDrawShowForPlayer(playerid, speedometer_text_draw[playerid][6]);


	return 1;
}


stock DisablePlayerCP(playerid)
{
	if(player_checkpoint[playerid] != 0)
	{
		DestroyDynamicCP(STREAMER_TAG_CP:player_checkpoint[playerid]);


		player_checkpoint[playerid] = 0;
	}

	return 1;
}


stock SetPlayerCP(playerid, Float:x, Float:y, Float:z, Float:size)
{
	DisablePlayerCP(playerid);


	player_checkpoint[playerid] = _:CreateDynamicCP(x, y, z, size, -1, -1, playerid, 20000.0);


	return 1;
}


stock DisablePlayerRaceCP(playerid)
{
	if(player_race_checkpoint[playerid] != 0)
	{
		DestroyDynamicRaceCP(STREAMER_TAG_RACE_CP:player_race_checkpoint[playerid]);


		player_race_checkpoint[playerid] = 0;
	}

	return 1;
}


stock SetPlayerRaceCP(
	playerid,
	T_CP_TYPE:type,
	Float:x,
	Float:y,
	Float:z,
	Float:next_x,
	Float:next_y,
	Float:next_z,
	Float:size
)
{
	DisablePlayerRaceCP(playerid);


	player_race_checkpoint[playerid] = _:CreateDynamicRaceCP(
		_:type,
		x,
		y,
		z,
		next_x,
		next_y,
		next_z,
		size,
		-1,
		-1,
		playerid,
		20000.0
	);


	return 1;
}
