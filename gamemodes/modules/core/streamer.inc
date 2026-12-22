/*
	SRL - core/streamer
	Обёртки стримера: пикапы, чекпоинты, 3D-тексты
*/
#if defined _srl_core_streamer_included
	#endinput
#endif
#define _srl_core_streamer_included

// ----- данные модуля -----
// audit streamer: 3D text labels are dynamic (streamer) labels; wrappers keep the old call shape
new g_LabelHash[1024];
// audit streamer: per-player checkpoints are dynamic (streamer) objects; these wrappers keep the old call shape
new g_PlayerCheckpoint[MAX_PLAYERS];
new g_PlayerRaceCheckpoint[MAX_PLAYERS];

stock Create3DText(const text[], color, Float:x, Float:y, Float:z, Float:drawDistance, virtualworld, bool:testLos = false)
{
	new id = _:CreateDynamic3DTextLabel(text, color, x, y, z, drawDistance, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, _:testLos, virtualworld);
	if(id > 0 && id < sizeof(g_LabelHash)) g_LabelHash[id] = 0;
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
	RemovePlayerAttachedObject(playerid,1);
	RemovePlayerAttachedObject(playerid,2);
	RemovePlayerAttachedObject(playerid,3);
	RemovePlayerAttachedObject(playerid,4);
	RemovePlayerAttachedObject(playerid,0);
	return true;
}

// audit perf: sends a 3D text update only when the text or colour actually changed
stock UpdateLabelCached(id, color, const text[])
{
	new slot = _:id;
	if(slot < 0 || slot >= sizeof(g_LabelHash)) return Update3DText(id, color, text);
	new hash = color | 1;
	for(new k = 0; text[k] != '\0'; k++) hash = hash * 31 + text[k];
	if(g_LabelHash[slot] == hash) return 1;
	g_LabelHash[slot] = hash;
	return Update3DText(id, color, text);
}

// a player stepped on a pickup: workshop, business and house entrances
stock HandlePropertyPickup(playerid, pickupid)
{
	new Float:oldX, Float:oldY, Float:oldZ;
	new string[200],text[50],debtText[40],houseClass[5];
	GetPlayerPos(playerid, oldX, oldY, oldZ);
	if(oldX!=0.0 && oldY!=0.0 && oldZ!=0.0)
	{
		for(new b = 0; b < sizeof(g_WorkshopInfo); b++)
		{
			if (IsPlayerInRangeOfPoint(playerid, 1.75, g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_X], g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_Y], g_WorkshopInfo[b][E_WORKSHOP_ENTRANCE_Z]))
			{
				if(g_WorkshopInfo[b][E_WORKSHOP_OWNED] == 0) return Dialog_Show(playerid, Dialog:WorkshopForSale);
				if(g_WorkshopInfo[b][E_WORKSHOP_LOCKED] == 1) return GameTextForPlayer(playerid, "~w~Auto Repair ~r~Locked", 5000, GAME_TEXT_NOTICE);
			}
		}
		//-------------------------------------------------------------
		for(new b = 0; b < sizeof(g_BusinessInfo); b++)
		{
			if (IsPlayerInRangeOfPoint(playerid, 1.75, g_BusinessInfo[b][E_BUSINESS_ENTRANCE_X], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Y], g_BusinessInfo[b][E_BUSINESS_ENTRANCE_Z]))
			{
				if(g_BusinessInfo[b][E_BUSINESS_OWNED] == 0) return GameTextForPlayer(playerid, "~b~Enter to buy: ~w~/buybiz", 2000, 1);
				switch(b)
				{
					case 0,1,2,3,4,5,34,35,28:
						{
							if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] == b)
							{
								if(g_BusinessInfo[b][E_BUSINESS_OWNED] == 1)
								{
									SetPlayerInterior(playerid,g_BusinessInfo[b][E_BUSINESS_INTERIOR]);
									SetPlayerPosAC(playerid,g_BusinessInfo[b][E_BUSINESS_EXIT_X],g_BusinessInfo[b][E_BUSINESS_EXIT_Y],g_BusinessInfo[b][E_BUSINESS_EXIT_Z]);
									SetPlayerVirtualWorld(playerid,g_BusinessInfo[b][E_BUSINESS_WORLD]);
									SetPlayerFacingAngle(playerid,g_BusinessInfo[b][E_BUSINESS_ANGLE]);
									return true;
								}
							}
							else
							{
								if(!g_BusinessEntered[playerid])
								{
									if(g_BusinessInfo[b][E_BUSINESS_LOCKED] == 1) return GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
									format(string,sizeof(string), "{FFFFFF}Желаете войти за {22E01B}$%i?",g_BusinessInfo[b][E_BUSINESS_ENTRANCE_COST]);
									Dialog_Open(playerid, Dialog:EnterBuildingC, DIALOG_STYLE_MSGBOX, "{30C3F0}Вход:", string, BUTTON_YES, BUTTON_NO);
									return true;
								}
								else
								{
									if(g_BusinessInfo[b][E_BUSINESS_OWNED] == 1)
									{
										SetPlayerInterior(playerid,g_BusinessInfo[b][E_BUSINESS_INTERIOR]);
										SetPlayerPosAC(playerid,g_BusinessInfo[b][E_BUSINESS_EXIT_X],g_BusinessInfo[b][E_BUSINESS_EXIT_Y],g_BusinessInfo[b][E_BUSINESS_EXIT_Z]);
										SetPlayerVirtualWorld(playerid,g_BusinessInfo[b][E_BUSINESS_WORLD]);
										SetPlayerFacingAngle(playerid,g_BusinessInfo[b][E_BUSINESS_ANGLE]);
										GameTextForPlayer(playerid, "Welcome", 5000, 1);
									}
									return true;
								}
							}
						}
					default:
						{
							if(g_BusinessInfo[b][E_BUSINESS_OWNED] == 1)
							{
								SetPlayerInterior(playerid,g_BusinessInfo[b][E_BUSINESS_INTERIOR]);
								SetPlayerPosAC(playerid,g_BusinessInfo[b][E_BUSINESS_EXIT_X],g_BusinessInfo[b][E_BUSINESS_EXIT_Y],g_BusinessInfo[b][E_BUSINESS_EXIT_Z]);
								SetPlayerVirtualWorld(playerid,g_BusinessInfo[b][E_BUSINESS_WORLD]);
								SetPlayerFacingAngle(playerid,g_BusinessInfo[b][E_BUSINESS_ANGLE]);
							}
							return true;
						}
				}
			}
		}
		//-------------------------------------------------------------
		//-------------------------------------------------------------
		for(new h = 0; h < sizeof(g_HouseInfo); h++)
		{
			if(g_HouseInfo[h][E_HOUSE_PICKUP] != pickupid) continue;
			if(IsPlayerInRangeOfPoint(playerid, 0.9, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]))
			{
				if(g_HousePickupDelay[playerid] > gettime() ) return true;
				switch(g_HouseInfo[h][E_HOUSE_CLASS])
				{
					case 0: houseClass = "N";
					case 1: houseClass = "D";
					case 2: houseClass = "C";
					case 3:	houseClass = "B";
					default: houseClass = "A";
				}
				if(g_HouseInfo[h][E_HOUSE_OWNED] == 1)
				{
					if(g_HouseInfo[h][E_HOUSE_ACCOUNT] <=-2000) { debtText = "{B0A7AB}(Должник)";}
					switch(g_HouseInfo[h][E_HOUSE_OWNER_ONLINE])
					{
						case 0: text = "{F70505}Не в сети{FFFFFF}";
						case 1: text = "{05F731}В сети{FFFFFF}";
					}
					format(string, sizeof(string), "{ABA4A7}Жилец: %s {FFFFFF}[%s]\n{ABA4A7}Класс: {70F51D}%s\n{ABA4A7}Номер дома: {70F51D}%i\n{ABA4A7}Домашний счёт: {70F51D}$%i %s",g_HouseInfo[h][E_HOUSE_OWNER],text,houseClass,h,g_HouseInfo[h][E_HOUSE_ACCOUNT],debtText);
					Dialog_Open(playerid, Dialog:HouseOccupied, DIALOG_STYLE_MSGBOX, "{F23D3D}Дом занят:", string, "Войти", BUTTON_HIDE);
					return true;
				}
				else
				{
					format(string, sizeof(string), "{ABA4A7}Цена: {70F51D}$%i\n{ABA4A7}Класс: {70F51D}%s\n{ABA4A7}Номер дома: {70F51D}%i",g_HouseInfo[h][E_HOUSE_PRICE],houseClass,h);
					Dialog_Open(playerid, Dialog:HouseForSale, DIALOG_STYLE_MSGBOX, "{8ECF3A}Дом на продаже:", string, "Купить", BUTTON_HIDE);//Диалог домов
					return true;
				}
			}
		}
	}
	return true;
}

stock SetPlayerGpsPoint(playerid, Float:x, Float:y, Float:z, Float:size)
{
	SendClientMessage(playerid, -1,"Расстояние: {F7FF05}%.1f {FFFFFF}метров",GetPlayerDistanceFromPoint(playerid, x, y, z));
	SetPlayerRaceCP(playerid,CP_TYPE:1,x,y,z, 0,0,0,size);
	if(IsVehicleWithoutSpeedometer(GetPlayerVehicleID(playerid))) return true;
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) { TextDrawShowForPlayer(playerid, g_SpeedometerTextDraw[playerid][6]); }
	return true;
}

stock DisablePlayerCP(playerid)
{
	if(g_PlayerCheckpoint[playerid] != 0)
	{
		DestroyDynamicCP(STREAMER_TAG_CP:g_PlayerCheckpoint[playerid]);
		g_PlayerCheckpoint[playerid] = 0;
	}
	return 1;
}

stock SetPlayerCP(playerid, Float:x, Float:y, Float:z, Float:size)
{
	DisablePlayerCP(playerid);
	g_PlayerCheckpoint[playerid] = _:CreateDynamicCP(x, y, z, size, -1, -1, playerid, 20000.0); // large distance: the marker must be visible from anywhere, as with a native checkpoint
	return 1;
}

stock DisablePlayerRaceCP(playerid)
{
	if(g_PlayerRaceCheckpoint[playerid] != 0)
	{
		DestroyDynamicRaceCP(STREAMER_TAG_RACE_CP:g_PlayerRaceCheckpoint[playerid]);
		g_PlayerRaceCheckpoint[playerid] = 0;
	}
	return 1;
}

stock SetPlayerRaceCP(playerid, T_CP_TYPE:type, Float:x, Float:y, Float:z, Float:nextX, Float:nextY, Float:nextZ, Float:size)
{
	DisablePlayerRaceCP(playerid);
	g_PlayerRaceCheckpoint[playerid] = _:CreateDynamicRaceCP(_:type, x, y, z, nextX, nextY, nextZ, size, -1, -1, playerid, 20000.0);
	return 1;
}

