/*
	SRL - property/houses
	Дома
*/
#if defined _srl_property_houses_included
	#endinput
#endif
#define _srl_property_houses_included

#include <YSI_Coding\y_hooks>

// ----- состояние игрока -----  сбрасывается при входе и выходе
static
	s_MedkitDelay[MAX_PLAYERS];

hook OnPlayerReset(playerid)
{
	s_MedkitDelay[playerid] = 0;
	return 1;
}

// ----- данные модуля -----
new g_VehicleNames[212][] = {
	"Landstalker","Bravura","Buffalo","Linerunner","Pereniel","Sentinel","Dumper","Firetruck","Trashmaster","Stretch","Manana","Infernus",
	"Voodoo","Pony","Mule","Cheetah","Ambulance","Leviathan","Moonbeam","Esperanto","Taxi","Washinon","Bobcat","Mr Whoopee","BF Injection",
	"Hunter","Premier","Enforcer","Securicar","Banshee","Predator","Bus","Rhino","Barracks","Hotknife","Trailer","Previon","Coach","Cabbie",
	"Stallion","Rumpo","RC Bandit","Romero","Packer","Monster","Admiral","Squalo","Seasparrow","Pizzaboy","Tram","Trailer","Turismo","Speeder",
	"Reefer","Tropic","Flatbed","Yankee","Caddy","Solair","Berkley's RC Van","Skimmer","PCJ-600","Faggio","Freeway","RC Baron","RC Raider",
	"Glendale","Oceanic","Sanchez","Sparrow","Patriot","Quad","Coastguard","Dinghy","Hermes","Sabre","Rustler","ZR3 50","Walton","Regina",
	"Comet","BMX","Burrito","Camper","Marquis","Baggage","Dozer","Maverick","News Chopper","Rancher","FBI Rancher","Virgo","Greenwood",
	"Jetmax","Hotring","Sandking","Blista Compact","Police Maverick","Boxville","Benson","Mesa","RC Goblin","Hotring A","Hotring B",
	"Bloodring Banger","Rancher","Super GT","Elegant","Journey","Bike","Mountain Bike","Beagle","Cropdust","Stunt","Tanker","RoadTrain",
	"Nebula","Majestic","Buccaneer","Shamal","Hydra","FCR-900","NRG-500","HPV1000","Cement Truck","Tow Truck","Fortune","Cadrona","FBI Truck",
	"Willard","Forklift","Tractor","Combine","Feltzer","Remington","Slamvan","Blade","Freight","Streak","Vortex","Vincent","Bullet","Clover",
	"Sadler","Firetruck","Hustler","Intruder","Primo","Cargobob","Tampa","Sunrise","Merit","Utility","Nevada","Yosemite","Windsor","Monster A",
	"Monster B","Uranus","Jester","Sultan","Stratum","Elegy","Raindance","RC Tiger","Flash","Tahoma","Savanna","Bandito","Freight","Trailer",
	"Kart","Mower","Duneride","Sweeper","Broadway","Tornado","AT-400","DFT-30","Huntley","Stafford","BF-400","Newsvan","Tug","Trailer A","Emperor",
	"Wayfarer","Euros","Hotdog","Club","Trailer B","Trailer C","Andromada","Dodo","RC Cam","Launch","Police Car","Police Car",
	"Police Car","Police Ranger","Picador","S.W.A.T.","Alpha","Phoenix","Glendale","Sadler","L Trailer A","L Trailer B",
	"Stair Trailer","Boxville","Farm Plow","U Trailer" };

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_MainPickup[49])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 5000) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		if(g_HouseInfo[house][E_HOUSE_CAR] == NO_CAR || !g_IsStolenVehicle[g_HouseInfo[house][E_HOUSE_CAR]]) return SendClientMessage(playerid, CGRADD, "Вашу машину никто не угонял");
		g_IsStolenVehicle[g_HouseInfo[house][E_HOUSE_CAR]] = false;
		SendClientMessage(playerid, 0xFF8000AA,"Вы выкупили свою машину. Теперь вы можете её забрать");
		GivePlayerMoneyAC(playerid, -5000);
		return true;
	}
	return 1;
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(_:newkeys == 2)
	{
		// audit perf: the house is identified by the virtual world, no need to scan every house
		for(new i = GetPlayerVirtualWorld(playerid) - 50, once = true; once && i >= 0 && i < sizeof(g_HouseInfo); once = false)
		{
			if(IsPlayerInRangeOfPoint(playerid,  10.0, 300.0169,2917.0835,41.2269))
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
				{
					SetVehiclePos(GetPlayerVehicleID(playerid), g_HouseInfo[i][E_HOUSE_CAR_POS][0], g_HouseInfo[i][E_HOUSE_CAR_POS][1], g_HouseInfo[i][E_HOUSE_CAR_POS][2]);
					SetVehicleZAngle(GetPlayerVehicleID(playerid), g_HouseInfo[i][E_HOUSE_CAR_POS][3]);
					PutPlayerInVehicleAC(playerid,GetPlayerVehicleID(playerid),0);
					SetCameraBehindPlayer(playerid);
					SetPlayerInterior(playerid,0);
					LinkVehicleToInterior(GetPlayerVehicleID(playerid),0);
					SetPlayerVirtualWorld(playerid, 0);
					SetVehicleVirtualWorld(g_HouseInfo[i][E_HOUSE_CAR], 0);
				}
			}
		}
	}
	if(_:newkeys == 1024)
	{
		// audit perf: the house is identified by the virtual world, no need to scan every house
		for(new i = GetPlayerVirtualWorld(playerid) - 50, once = true; once && i >= 0 && i < sizeof(g_HouseInfo); once = false)
		{
			if(IsPlayerInRangeOfPoint(playerid,  3.0, 306.1868,2911.1567,42.3500))
			{
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid,0);
				SetPlayerPosAC(playerid,g_HouseInfo[i][E_HOUSE_ENTRANCE][0],g_HouseInfo[i][E_HOUSE_ENTRANCE][1],g_HouseInfo[i][E_HOUSE_ENTRANCE][2]);
			}
			if (IsPlayerInRangeOfPoint(playerid, 2.0, g_HouseInfo[i][E_HOUSE_EXIT][0], g_HouseInfo[i][E_HOUSE_EXIT][1], g_HouseInfo[i][E_HOUSE_EXIT][2]) && GetPlayerVirtualWorld(playerid) == i+50)
			{
				Dialog_Show(playerid, Dialog:ExitBuilding);
			}
		}
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] !=NO_HOUSE)
	{
		g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_OWNER_ONLINE] = 0;
		SaveHouseCarState(playerid);
		RemoveHouseCar(g_PlayerInfo[playerid][E_PLAYER_HOUSE]);
	}
	return 1;
}

hook OnSpawnPlace(playerid)
{
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(house == NO_HOUSE) return 1;
	g_HouseInfo[house][E_HOUSE_OWNER_ID] = playerid;
	if(g_PlayerInfo[playerid][E_PLAYER_SPAWN_AT_HOUSE] == false) return 1;
	if(g_HouseInfo[house][E_HOUSE_ACCOUNT] < 0)
	{
		SendClientMessage(playerid, CYELLOW, "Внимание! На вашем домашнем счету $%i",g_HouseInfo[house][E_HOUSE_ACCOUNT]);
		SendClientMessage(playerid, CYELLOW, "Срочно оплатите задолжность, иначе вы будете выселены государством!");
	}
	SetPlayerInterior(playerid,g_HouseInfo[house][E_HOUSE_INTERIOR]);
	SetPlayerPosAC(playerid, g_HouseInfo[house][E_HOUSE_EXIT][0], g_HouseInfo[house][E_HOUSE_EXIT][1],g_HouseInfo[house][E_HOUSE_EXIT][2]);
	SetPlayerVirtualWorld(playerid, house+50);
	return Y_HOOKS_BREAK_RETURN_0;
}

alias:hpanel("hm", "home")

DialogCreate:ExitBuilding(playerid)
{
	return Dialog_Open(playerid, Dialog:ExitBuilding, DIALOG_STYLE_MSGBOX, "{30C3F0}Выход:",
		"{FFFFFF}Выберите место, куда вы хотите выйти:",
		"Улица", "Гараж");
}

DialogResponse:ExitBuilding(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response) return callcmd::exit(playerid, "");
	else
	{
		new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
		if (!IsPlayerInRangeOfPoint(playerid, 20.0, g_HouseInfo[house][E_HOUSE_EXIT][0], g_HouseInfo[house][E_HOUSE_EXIT][1], g_HouseInfo[house][E_HOUSE_EXIT][2])) return SendClientMessage(playerid, CGRADD,"Необходимо находиться в своём доме.");
		SetPlayerInterior(playerid,1);
		SetPlayerPosAC(playerid, 304.3291,2911.0247,42.3355); // Warp the player
		SetPlayerVirtualWorld(playerid, house+50);
		return true;
	}
}

DialogCreate:HouseInteriorList(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseInteriorList, DIALOG_STYLE_LIST, "Интеръер:",
		"Деревянный\nМрамор\nДворец\nЧетыре комнаты\nБелое дерево\nЧетыре комнаты с белыми обоями\nКрасное деверо\nТри тёмные комнаты\nДве комнаты с красной кроватью\nДвухэтажный с тремя диванами\nКомната Кетти\nОдна комната GTA",
		BUTTON_OK, BUTTON_HIDE);
}

DialogResponse:HouseInteriorList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:	Dialog_Show(playerid, Dialog:HouseIntWood);
		case 1:	Dialog_Show(playerid, Dialog:HouseIntMarble);
		case 2: Dialog_Show(playerid, Dialog:HouseIntPalace);
		case 3:	Dialog_Show(playerid, Dialog:HouseIntFourRooms);
		case 4:	Dialog_Show(playerid, Dialog:HouseIntWhiteWood);
		case 5: Dialog_Show(playerid, Dialog:HouseIntFourRoomsWhite);
		case 6:	Dialog_Show(playerid, Dialog:HouseIntRedWood);
		case 7: Dialog_Show(playerid, Dialog:HouseIntThreeDark);
		case 8: Dialog_Show(playerid, Dialog:HouseIntRedBed);
		case 9: Dialog_Show(playerid, Dialog:HouseIntThreeSofas);
		case 10: Dialog_Show(playerid, Dialog:HouseIntKatie);
		case 11: Dialog_Show(playerid, Dialog:HouseIntOneRoom);
	}
	return true;
}

DialogCreate:HouseIntWood(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntWood, DIALOG_STYLE_INPUT, "{30C3F0}Деревянный стиль",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntWood(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 4;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = -261.9759;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1456.8844;
	g_HouseInfo[house][E_HOUSE_EXIT][2] = 1084.3672;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен деревянный интеръер",house);
	return true;
}

DialogCreate:HouseIntMarble(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntMarble, DIALOG_STYLE_INPUT, "{30C3F0}Мрамор",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntMarble(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 234.1571;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1064.9569;
	g_HouseInfo[house][E_HOUSE_EXIT][2] = 1084.2104;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntPalace(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntPalace, DIALOG_STYLE_INPUT, "{30C3F0}Дворец",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntPalace(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 5;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 140.9131;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1367.9713;
	g_HouseInfo[house][E_HOUSE_EXIT][2] = 1083.8621;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntFourRooms(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntFourRooms, DIALOG_STYLE_INPUT, "{30C3F0}Четыре комнаты",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntFourRooms(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 5;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 22.7783;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1404.9600;
	g_HouseInfo[house][E_HOUSE_EXIT][2] = 1084.4297;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntWhiteWood(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntWhiteWood, DIALOG_STYLE_INPUT, "{30C3F0}Белое дерево",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntWhiteWood(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 10;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 23.8334;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1340.4812;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1084.3750;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntFourRoomsWhite(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntFourRoomsWhite, DIALOG_STYLE_INPUT, "{30C3F0}Четыре комнаты с белыми обоями",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntFourRoomsWhite(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 4;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 261.0654;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1284.2991;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1080.2578;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntRedWood(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntRedWood, DIALOG_STYLE_INPUT, "{30C3F0}Красное дерево",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntRedWood(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 2;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 491.0190;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1399.0691;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1080.2578;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntThreeDark(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntThreeDark, DIALOG_STYLE_INPUT, "{30C3F0}Три тёмные комнаты",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntThreeDark(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 2;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 225.9761;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 1239.9126;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1082.1406;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntRedBed(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntRedBed, DIALOG_STYLE_INPUT, "{30C3F0}Красная кровать",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntRedBed(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 10;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 2261.3103;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= -1136.4467;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1050.6328;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntThreeSofas(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntThreeSofas, DIALOG_STYLE_INPUT, "{30C3F0}Три дивана",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntThreeSofas(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 12;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 2324.5422;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= -1149.0509;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =1050.7101;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntKatie(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntKatie, DIALOG_STYLE_INPUT, "{30C3F0}Кэтти",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntKatie(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 2;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 266.7121;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 304.8470;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =999.1484;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:HouseIntOneRoom(playerid)
{
	return Dialog_Open(playerid, Dialog:HouseIntOneRoom, DIALOG_STYLE_INPUT, "{30C3F0}Одна комната",
		"Введите номер дома в строчку ниже:",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HouseIntOneRoom(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new house = strval(inputtext);
	if(!strlen(inputtext))return SendClientMessage(playerid, CGRADD, "Ошибка: Вы не ввели номер дома");
	g_HouseInfo[house][E_HOUSE_INTERIOR] = 1;
	g_HouseInfo[house][E_HOUSE_EXIT][0] = 244.0408;
	g_HouseInfo[house][E_HOUSE_EXIT][1]= 305.0399;
	g_HouseInfo[house][E_HOUSE_EXIT][2] =999.1484;
	SendClientMessage(playerid, CYELLOW, "[R]: Дому %i установлен новый интеръер",house);
	return true;
}

DialogCreate:ShelfSelect(playerid)
{
	return Dialog_Open(playerid, Dialog:ShelfSelect, DIALOG_STYLE_MSGBOX, "{30C3F0}Выберите полку:",
		"{FFFFFF}Вы купили новую одежду в свой гардероб\nТеперь выберите полку для сохранения:",
		"Первая", "Вторая");
}

DialogResponse:ShelfSelect(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		g_PlayerInfo[playerid][E_PLAYER_SKIN][0] = GetPlayerSkin(playerid);//Узнаём его скин и записываем в акаунт
		TogglePlayerControllable(playerid, true);//Размораживаем его
		SendClientMessage(playerid, CYELLOW, "Ваша одежда была сохранена на первой полке.");
		SetPlayerVirtualWorld(playerid,0);
		g_PlayerInfo[playerid][E_PLAYER_SKIN][2]  = 1;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][0]);
		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
			SetPlayerFacingAngle(playerid, 348.2888);
		}
		if(GetPlayerInterior(playerid) == 5)
		{
			SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
			SetPlayerFacingAngle(playerid, 101.4322);
		}
		g_BuyingClothes[playerid] = false;
	}
	else
	{
		g_PlayerInfo[playerid][E_PLAYER_SKIN][1] = GetPlayerSkin(playerid);//Узнаём его скин и записываем в акаунт
		TogglePlayerControllable(playerid, true);//Размораживаем его
		SendClientMessage(playerid, CYELLOW, "Ваша одежда была сохранена на второй полке.");
		SetPlayerVirtualWorld(playerid,0);
		g_PlayerInfo[playerid][E_PLAYER_SKIN][2]  = 2;
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_SKIN][1]);
		if(GetPlayerInterior(playerid) == 15)
		{
			SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
			SetPlayerFacingAngle(playerid, 348.2888);
		}
		if(GetPlayerInterior(playerid) == 5)
		{
			SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
			SetPlayerFacingAngle(playerid, 101.4322);
		}
		g_BuyingClothes[playerid] = false;
	}
	return true;
}

DialogCreate:SellCarConfirm(playerid)
{
	return Dialog_Open(playerid, Dialog:SellCarConfirm, DIALOG_STYLE_MSGBOX, "{30C3F0}Продажа автомобиля",
		"{FFFFFF}Внимание! Вы собираетесь продать своё транспортное средство.\nВы уверены, что хотите это сделать?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:SellCarConfirm(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(response) return callcmd::sellcarhouse(playerid, "");
	else callcmd::hpanel(playerid, "");
	return 1;
}

DialogCreate:SellHouseConfirm(playerid)
{
	return Dialog_Open(playerid, Dialog:SellHouseConfirm, DIALOG_STYLE_MSGBOX, "{30C3F0}Продажа дома:",
		"{FFFFFF}Внимание! Вы собираетесь продать дом.\nВы уверены, что хотите продать дом?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:SellHouseConfirm(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(!response) return callcmd::hpanel(playerid, "");
	if(g_FactionBank[8] < g_HouseInfo[house][E_HOUSE_PRICE]) return SendClientMessage(playerid,CGRADD,"В казне мерии недостаточно денег. Продать дом невозможно  в данный момент");
	g_HouseInfo[house][E_HOUSE_HEAL_UPGRADE] = 0;
	g_HouseInfo[house][E_HOUSE_LOCKED] = 1;
	g_HouseInfo[house][E_HOUSE_OWNED] = 0;
	g_FactionBank[8] -=g_HouseInfo[house][E_HOUSE_PRICE];
	RemoveVehicle(g_HouseInfo[house][E_HOUSE_CAR]);
	SetHouseCar(g_PlayerInfo[playerid][E_PLAYER_HOUSE], NO_CAR);
	strmid(g_HouseInfo[house][E_HOUSE_OWNER], "The State", 0, strlen("The State"), 255);
	g_PlayerInfo[playerid][E_PLAYER_BANK] +=g_HouseInfo[house][E_HOUSE_PRICE]+g_HouseInfo[house][E_HOUSE_ACCOUNT];
	SendClientMessage(playerid, CYELLOW,  "Вы успешно продали свой дом за $%i, деньги переведены в банк", g_HouseInfo[house][E_HOUSE_PRICE]+g_HouseInfo[house][E_HOUSE_ACCOUNT]);
	g_HouseInfo[house][E_HOUSE_ACCOUNT] = 0;
	g_HouseInfo[house][E_HOUSE_OWNER_ID] = NO_TARGET;
	SetPlayerInterior(playerid,0);
	SetPlayerVirtualWorld(playerid, 0);
	SetPlayerPosAC(playerid,g_HouseInfo[house][E_HOUSE_ENTRANCE][0],g_HouseInfo[house][E_HOUSE_ENTRANCE][1],g_HouseInfo[house][E_HOUSE_ENTRANCE][2]);
	g_PlayerInfo[playerid][E_PLAYER_HOUSE] = NO_HOUSE;
	UpdateHouses();
	return true;
}

DialogResponse:TowTruck(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(!response) return true;
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(g_PlayerInfo[playerid][E_PLAYER_CASH] < 3000) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
	foreach (new i : Player)
	{
		if(GetPlayerVehicleID(i) == g_HouseInfo[house][E_HOUSE_CAR]) return SendClientMessage(playerid, CGRADD, "Ваша машина используется.");
	}
	if(g_HouseInfo[house][E_HOUSE_CAR] != NO_CAR && g_IsStolenVehicle[g_HouseInfo[house][E_HOUSE_CAR]]) return SendClientMessage(playerid, CGRADD, "Ваша машина была угнана. Заберите её");
	SaveHouseCarState(playerid);
	RemoveHouseCar(house);
	CreateHouseCar(playerid);
	GivePlayerMoneyAC(playerid,-3000);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	return true;
}

DialogCreate:HomeSettings(playerid)
{
	return Dialog_Open(playerid, Dialog:HomeSettings, DIALOG_STYLE_LIST, "{30C3F0}Настройки дома:",
		"- {19F511}Открыть {FFFFFF}или {F51120}закрыть{FFFFFF} дом\n- Использовать аптечку\n- Гардероб\n- Продажа\n- Сейф дома",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:HomeSettings(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(!response) return true;
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	switch(listitem)
	{
		case 0:
			{
				if(g_HouseInfo[house][E_HOUSE_LOCKED] == 1)
				{
					g_HouseInfo[house][E_HOUSE_LOCKED] = 0;
					GameTextForPlayer(playerid, "~g~Unlocked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					callcmd::hpanel(playerid, "");
					return true;
				}
				if(g_HouseInfo[house][E_HOUSE_LOCKED] == 0)
				{
					g_HouseInfo[house][E_HOUSE_LOCKED] = 1;
					GameTextForPlayer(playerid, "~r~Locked", 5000, GAME_TEXT_NOTICE);
					PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
					callcmd::hpanel(playerid, "");
					return true;
				}
			}
		case 3: Dialog_Show(playerid, Dialog:HomeSell);
		case 1: { callcmd::healme(playerid, ""); callcmd::hpanel(playerid, "");}
		case 4:
			{
				if(g_HouseInfo[house][E_HOUSE_SAFE] ==0) return SendClientMessage(playerid, CGRADD, "В доме нет сейфа. Купить его можно в магазине 24/7");
				new safeInfo[400],pistolText[50],shotgunText[50],akText[20],m4Text[20],mp5Text[20];
				if(g_HouseInfo[house][E_HOUSE_GUN][0] == 24 && g_HouseInfo[house][E_HOUSE_GUN_AMMO][0] > 0) { pistolText = "{2BE01B}Пистолет"; } else { pistolText = "{F23030}Пистолет"; }
				if(g_HouseInfo[house][E_HOUSE_GUN][1] == 25 && g_HouseInfo[house][E_HOUSE_GUN_AMMO][1] > 0) { shotgunText = "{2BE01B}Shotgun"; } else { shotgunText = "{F23030}Shotgun"; }
				if(g_HouseInfo[house][E_HOUSE_GUN][2] == 30 && g_HouseInfo[house][E_HOUSE_GUN_AMMO][2] > 0) { akText = "{2BE01B}AK - 47"; } else { akText = "{F23030}AK - 47"; }
				if(g_HouseInfo[house][E_HOUSE_GUN][4] == 31 && g_HouseInfo[house][E_HOUSE_GUN_AMMO][4] > 0) { m4Text = "{2BE01B}M4"; } else { m4Text = "{F23030}M4"; }
				if(g_HouseInfo[house][E_HOUSE_GUN][3] == 29 && g_HouseInfo[house][E_HOUSE_GUN_AMMO][3] > 0) { mp5Text = "{2BE01B}MP5"; } else { mp5Text = "{F23030}MP5"; }
				format(safeInfo,sizeof(safeInfo),"{EDDD2D}- Наркотики \t\t[ %i гр. ]\n- %s \t\t[ %i п. ]\n- %s \t\t[ %i п. ]\n- %s \t\t[ %i п. ]\n- %s \t\t\t[ %i п. ]\n- %s \t\t\t[ %i п. ]\n{918F76}Положить всё оружие в сейф",g_HouseInfo[house][E_HOUSE_DRUGS],pistolText,g_HouseInfo[house][E_HOUSE_GUN_AMMO][0],shotgunText,g_HouseInfo[house][E_HOUSE_GUN_AMMO][1],akText,g_HouseInfo[house][E_HOUSE_GUN_AMMO][2],m4Text,g_HouseInfo[house][E_HOUSE_GUN_AMMO][4],mp5Text,g_HouseInfo[house][E_HOUSE_GUN_AMMO][3]);
				Dialog_Open(playerid, Dialog:HomeSafe, DIALOG_STYLE_LIST, "{30C3F0}Сейф:", safeInfo, BUTTON_NEXT, BUTTON_BACK);
				return true;
			}
		case 2:
			{
				if(IsPlayerInWorkdayFaction(playerid) && g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD, "Для начала завершите рабочий день");
				if(g_PlayerInfo[playerid][E_PLAYER_SKIN][1] <=0) return SendClientMessage(playerid, CGRADD, "В вашей гардеробной комнате больше нет вещей.");
				if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE || IsPlayerInWorkdayFaction(playerid))
				{
					SendClientMessage(playerid, -1, "Выберите вид своего персонажа:");
					SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
					SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
					g_TeleportGraceTime[playerid] = 7;
				//SetPlayerPos_by_Rich(playerid, 258.5936,-41.5547,1002.0234);
					SetPlayerPosAC(playerid, 257.8893,-42.1294,1002.0234);
					SetPlayerFacingAngle(playerid, 52.6419);
					SetPlayerCameraPos(playerid,255.4695,-40.2420,1002.0234); //Камера вход
					SetPlayerCameraLookAt(playerid,257.9226,-42.1147,1002.0234);
					SetPlayerVirtualWorld(playerid,house+50);
					SetPlayerInterior(playerid,14);
					ShowMenuForPlayer(g_WardrobeMenu,playerid);
					TogglePlayerControllable(playerid, false);
				}
				else return SendClientMessage(playerid, CGRADD, "Вы состоите в организации. Гардероб вам недоступен");
			}
	}
	return true;
}

DialogResponse:HomeStats(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	callcmd::homeedit(playerid, "");
	return true;
}

DialogResponse:HomeDrugs(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(response) return Dialog_Show(playerid, Dialog:HomeDrugsTake);
	else return Dialog_Show(playerid, Dialog:HomeDrugsPut);
}

DialogCreate:HomeDrugsTake(playerid)
{
	return Dialog_Open(playerid, Dialog:HomeDrugsTake, DIALOG_STYLE_INPUT, "{30C3F0}Взять наркотики",
		"Введите количество наркотиков, в строчку ниже:",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:HomeDrugsTake(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	new amount;
	amount = strval(inputtext);
	if(!response)return callcmd::hpanel(playerid, "");
	if(amount < 1 || amount > 100) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 100");
	if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_DRUGS]< amount) return SendClientMessage(playerid,CGRADD,"Нет столько наркотиков в доме.");
	if(g_PlayerInfo[playerid][E_PLAYER_DRUGS] >= 1000) return SendClientMessage(playerid,CGRADD,"Вы не можете взять больше");
	SendClientMessage(playerid,CBLUEE,"Вы взяли: %i грамм(а) наркотиков",amount);
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] +=amount;
	g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_DRUGS] -=amount;
	return true;
}

DialogCreate:HomeDrugsPut(playerid)
{
	return Dialog_Open(playerid, Dialog:HomeDrugsPut, DIALOG_STYLE_INPUT, "{30C3F0}Положить наркотики",
		"Введите количество наркотиков, в строчку ниже:",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:HomeDrugsPut(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	new amount;
	amount = strval(inputtext);
	if(!response)return callcmd::hpanel(playerid, "");
	if(amount < 1 || amount > 1000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 1000");
	if(g_PlayerInfo[playerid][E_PLAYER_DRUGS] < amount) return SendClientMessage(playerid,CGRADD,"У вас недостаточно наркотиков");
	if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_DRUGS] >= 150) return SendClientMessage(playerid,CGRADD,"Вы не можете положить больше.");
	SendClientMessage(playerid,CBLUEE,"Вы положили: %i грамм(а) наркотиков",amount);
	g_PlayerInfo[playerid][E_PLAYER_DRUGS] -=amount;
	g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_DRUGS] +=amount;
	return true;
}

DialogResponse:HomeSafe(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	new string[160];
	if(!response) return callcmd::hpanel(playerid, "");
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	switch(listitem)
	{
		case 0:
			{
				format(string, sizeof(string), "{FFFFFF}Наркотиков в доме: %i гр.\n\nВы хотите взять или положить наркотики?",g_HouseInfo[house][E_HOUSE_DRUGS]);
				Dialog_Open(playerid, Dialog:HomeDrugs, DIALOG_STYLE_MSGBOX, "{30C3F0}Наркотики:", string, "Взять", "Положить");
				return true;
			}
		case 1:
			{
				if(g_HouseInfo[house][E_HOUSE_GUN][0] == 0) return SendClientMessage(playerid,CGRADD,"В вашем доме нет пистолетов");
				GivePlayerWeaponAC(playerid, g_HouseInfo[house][E_HOUSE_GUN][0], g_HouseInfo[house][E_HOUSE_GUN_AMMO][0]); g_HouseInfo[house][E_HOUSE_GUN][0] = 0; g_HouseInfo[house][E_HOUSE_GUN_AMMO][0] = 0; callcmd::hpanel(playerid, "");
			}
		case 2:
			{
				if(g_HouseInfo[house][E_HOUSE_GUN][1] == 0) return SendClientMessage(playerid,CGRADD,"В вашем доме нет дробовиков");
				GivePlayerWeaponAC(playerid, g_HouseInfo[house][E_HOUSE_GUN][1], g_HouseInfo[house][E_HOUSE_GUN_AMMO][1]); g_HouseInfo[house][E_HOUSE_GUN][1] = 0; g_HouseInfo[house][E_HOUSE_GUN_AMMO][1] = 0; callcmd::hpanel(playerid, "");
			}
		case 3:
			{
				if(g_HouseInfo[house][E_HOUSE_GUN][2] == 0) return SendClientMessage(playerid,CGRADD,"В вашем доме нет AK47");
				GivePlayerWeaponAC(playerid, g_HouseInfo[house][E_HOUSE_GUN][2], g_HouseInfo[house][E_HOUSE_GUN_AMMO][2]); g_HouseInfo[house][E_HOUSE_GUN][2] = 0; g_HouseInfo[house][E_HOUSE_GUN_AMMO][2] = 0; callcmd::hpanel(playerid, "");
			}
		case 4:
			{
				if(g_HouseInfo[house][E_HOUSE_GUN][4] == 0) return SendClientMessage(playerid,CGRADD,"В вашем доме нет M4");
				GivePlayerWeaponAC(playerid, g_HouseInfo[house][E_HOUSE_GUN][4], g_HouseInfo[house][E_HOUSE_GUN_AMMO][4]); g_HouseInfo[house][E_HOUSE_GUN][4] = 0; g_HouseInfo[house][E_HOUSE_GUN_AMMO][4] = 0; callcmd::hpanel(playerid, "");
			}
		case 5:
			{
				if(g_HouseInfo[house][E_HOUSE_GUN][3] == 0) return SendClientMessage(playerid,CGRADD,"В вашем доме нет MP5");
				GivePlayerWeaponAC(playerid, g_HouseInfo[house][E_HOUSE_GUN][3], g_HouseInfo[house][E_HOUSE_GUN_AMMO][3]); g_HouseInfo[house][E_HOUSE_GUN][3] = 0; g_HouseInfo[house][E_HOUSE_GUN_AMMO][3] = 0; callcmd::hpanel(playerid, "");
			}
		case 6:
			{
				new weaponData[8];
				GetPlayerWeaponData(playerid, WEAPON_SLOT:2, WEAPON:weaponData[0], weaponData[1]);
				GetPlayerWeaponData(playerid, WEAPON_SLOT:3, WEAPON:weaponData[2], weaponData[3]);
				GetPlayerWeaponData(playerid, WEAPON_SLOT:5, WEAPON:weaponData[4], weaponData[5]);
				GetPlayerWeaponData(playerid, WEAPON_SLOT:4, WEAPON:weaponData[6], weaponData[7]);
				if(weaponData[0] !=0)
				{
					g_HouseInfo[house][E_HOUSE_GUN][0]  = weaponData[0];
					g_HouseInfo[house][E_HOUSE_GUN_AMMO][0]  += weaponData[1];
					SendClientMessage(playerid,CBLUEE,"Вы положили пистолет в сейф");
				}
				if(weaponData[2] == 25)
				{
					g_HouseInfo[house][E_HOUSE_GUN][1]  = weaponData[2];
					g_HouseInfo[house][E_HOUSE_GUN_AMMO][1] += weaponData[3];
					SendClientMessage(playerid,CBLUEE,"Вы положили дробовик в сейф");
				}
				if(weaponData[4] == 30)
				{
					g_HouseInfo[house][E_HOUSE_GUN][2]  = weaponData[4];
					g_HouseInfo[house][E_HOUSE_GUN_AMMO][2]  += weaponData[5];
					SendClientMessage(playerid,CBLUEE,"Вы положили AK47 в сейф");
				}
				if(weaponData[4] == 31)
				{
					g_HouseInfo[house][E_HOUSE_GUN][4]  = weaponData[4];
					g_HouseInfo[house][E_HOUSE_GUN_AMMO][4]  += weaponData[5];
					SendClientMessage(playerid,CBLUEE,"Вы положили M4 в сейф");
				}
				if(weaponData[6] ==29)
				{
					g_HouseInfo[house][E_HOUSE_GUN][3]  = weaponData[6];
					g_HouseInfo[house][E_HOUSE_GUN_AMMO][3]  += weaponData[7];
					SendClientMessage(playerid,CBLUEE,"Вы положили MP5 в сейф");
				}
				ResetPlayerWeaponsAC(playerid);
				callcmd::hpanel(playerid, "");
			}
	}
	return true;
}

DialogCreate:HomeSell(playerid)
{
	return Dialog_Open(playerid, Dialog:HomeSell, DIALOG_STYLE_LIST, "{30C3F0}Продажа:",
		"- Продать дом\n- Продать транспорт",
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:HomeSell(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::hpanel(playerid, "");
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:SellHouseConfirm);
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
				if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] == 462) return SendClientMessage(playerid, CGRADD, "Вы не можете продать мопед");
				Dialog_Show(playerid, Dialog:SellCarConfirm);
			}
	}
	return true;
}

DialogResponse:HomeAccount(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(!response) return callcmd::atm(playerid, "");
	new property = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:HomeAccount, DIALOG_STYLE_INPUT, "{30C3F0}Домашний счёт:", "Введите сумму, которую вы хотите положить на счёт дома", "Перевести", BUTTON_BACK);
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 23300)    return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1 - 23300");
	if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >= 23300) return	SendClientMessage(playerid, CGRADD, "Ваш баланс более 23300$, платёж невозможен.");
	if(g_PlayerInfo[playerid][E_PLAYER_BANK] < amount) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
	g_PlayerInfo[playerid][E_PLAYER_BANK] -= amount;
	g_HouseInfo[property][E_HOUSE_ACCOUNT] +=amount;
	SendClientMessage(playerid, CBLUEE,  "Вы внесли на счёт вашего дома $%i. Домашний счёт: $%i", amount,g_HouseInfo[property][E_HOUSE_ACCOUNT]);
	return true;
}

DialogResponse:HomeAccountDeposit(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас нет дома."); // audit bug: array index
	if(!response) return true;
	new property = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	new sum;
	switch(g_HouseInfo[property][E_HOUSE_CLASS])
	{
		case 0: sum = 50;
		case 1: sum = 100;
		case 2: sum = 150;
		case 3: sum = 100;
		case 4: sum = 50;
	}
	switch(listitem)
	{
		case 0: Dialog_Open(playerid, Dialog:HomeAccount, DIALOG_STYLE_INPUT, "{30C3F0}Домашний счёт:", "Введите сумму, которую вы хотите положить на счёт дома:", "Перевести", BUTTON_CANCEL);
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < 5*sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=5*sum) return	SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= 5*sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=5*sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на 5 часов.");
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=sum) return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на час.");
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < 24*sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=24*sum) return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= 24*sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=24*sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на сутки.");
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < 72*sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=72*sum) return SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= 72*sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=72*sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на 3 суток.");
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < 168*sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=168*sum) return	SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= 168*sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=168*sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на неделю.");
			}
		case 6:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < 672*sum) return	SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
				if(g_HouseInfo[property][E_HOUSE_ACCOUNT] >=672*sum) return	SendClientMessage(playerid, CGRADD, "На балансе дома уже достаточно средств.");
				g_PlayerInfo[playerid][E_PLAYER_BANK] -= 672*sum;
				g_HouseInfo[property][E_HOUSE_ACCOUNT] +=672*sum;
				SendClientMessage(playerid, CBLUEE, "Вы оплатили счёт оплаты электроэнергии на месяц.");
			}
	}
	return true;
}

DialogResponse:HouseForSale(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) { g_HousePickupDelay[playerid] = gettime() + 3; return 1; }
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return	SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");
	if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
	{
		SendClientMessage(playerid,CORANGE,"На ваш аккаунт наложены ограничения.");
		SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
		return true;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE_REFUND] > 0) return	SendClientMessage(playerid, CGRADD, "Заберите деньги за ваш предыдущий дом в банке.");
	new Float:oldX, Float:oldY, Float:oldZ;
	GetPlayerPos(playerid, oldX, oldY, oldZ);
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 2.0, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]) && g_HouseInfo[h][E_HOUSE_OWNED] == 0)
		{
			if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] != NO_HOUSE) return SendClientMessage(playerid, CGRADD, "У вас уже есть дом, продайте его для покупки нового.");
			if(g_PlayerInfo[playerid][E_PLAYER_BANK] < g_HouseInfo[h][E_HOUSE_PRICE]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY_IN_BANK);
			g_PlayerInfo[playerid][E_PLAYER_HOUSE] = h;
			g_PlayerInfo[playerid][E_PLAYER_HOTEL_ROOM] = 0;
			g_HouseInfo[h][E_HOUSE_OWNED] = 1;
			g_HouseInfo[h][E_HOUSE_HEAL_UPGRADE] = 0;
			g_HouseInfo[h][E_HOUSE_ACCOUNT] = 0;
			g_HouseInfo[h][E_HOUSE_SAFE] = 0;
			strmid(g_HouseInfo[h][E_HOUSE_OWNER], PLAYER_NAME(playerid), 0, strlen(PLAYER_NAME(playerid)), 255);
			g_PlayerInfo[playerid][E_PLAYER_BANK] -= g_HouseInfo[h][E_HOUSE_PRICE];
			g_FactionBank[8] +=g_HouseInfo[h][E_HOUSE_PRICE];
			SetPlayerInterior(playerid,g_HouseInfo[h][E_HOUSE_INTERIOR]);
			SetPlayerPosAC(playerid,g_HouseInfo[h][E_HOUSE_EXIT][0],g_HouseInfo[h][E_HOUSE_EXIT][1],g_HouseInfo[h][E_HOUSE_EXIT][2]);
			SetPlayerVirtualWorld(playerid,h+50);
			new text[30];
			switch(g_HouseInfo[h][E_HOUSE_CLASS])
			{
				case 0,4: text = "50";
				case 1,3: text = "100";
				case 2: text = "150";
			}
			PlayerPlaySound(playerid, 31205, 0.0, 0.0, 0.0);
			g_HouseInfo[h][E_HOUSE_OWNER_ID] = playerid;
			SendClientMessage(playerid, -1, "Поздравляем с покупкой дома!");
			SendClientMessage(playerid, 0x00D900C8, "Внимание! Теперь каждый час со счёта вашего дома будут снимать коммунальные платежи в размере %s$",text);
			SendClientMessage(playerid, 0x00D900C8, "Если на счету менее -2000$, вас выселят. Выселение происходит и во время оффлайн статуса");
			SendClientMessage(playerid, 0x00D900C8, "Пополнить домашний счёт можно через банкомат (( Помощь: /menu » Команды сервера » Дом ))");
			SendClientMessage(playerid, -1, "Меню управления домом: /home");
			g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_OWNER_ONLINE] = 1;
			if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] == 0) { g_PlayerInfo[playerid][E_PLAYER_CAR][0] = 462; }
			new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
			SetHouseCar(house, AddStaticVehicleEx(g_PlayerInfo[playerid][E_PLAYER_CAR][0], 300.0169,2917.0835,41.2269,89.9105, g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13], g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14],18000));
			LockCar(g_HouseInfo[house][E_HOUSE_CAR]);
			RepairHouseCar(g_HouseInfo[house][E_HOUSE_CAR]);
			g_IsHouseVehicle[g_HouseInfo[house][E_HOUSE_CAR]] = true;
			LinkVehicleToInterior(g_HouseInfo[house][E_HOUSE_CAR],1);
			SetVehicleVirtualWorld(g_HouseInfo[house][E_HOUSE_CAR], house+50);
			UpdateHouses();
			return true;
		}
	}
	return true;
}

DialogResponse:HouseOccupied(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) { g_HousePickupDelay[playerid] = gettime() + 3; return 1; }
	for(new i = 0; i < sizeof(g_HouseInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 3.0, g_HouseInfo[i][E_HOUSE_ENTRANCE][0], g_HouseInfo[i][E_HOUSE_ENTRANCE][1], g_HouseInfo[i][E_HOUSE_ENTRANCE][2]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == i || g_HouseInfo[i][E_HOUSE_LOCKED] == 0)
			{
				SetPlayerInterior(playerid,g_HouseInfo[i][E_HOUSE_INTERIOR]);
				SetPlayerVirtualWorld(playerid,i+50);
				SetPlayerPosAC(playerid,g_HouseInfo[i][E_HOUSE_EXIT][0],g_HouseInfo[i][E_HOUSE_EXIT][1],g_HouseInfo[i][E_HOUSE_EXIT][2]);
				return true;
			}
			else return GameTextForPlayer(playerid, "~w~House ~r~Locked", 5000, GAME_TEXT_NOTICE);
		}
	}
	return true;
}

stock SaveProperties()
{
	new index;
	while (index < sizeof(g_HouseInfo))
	{
		new query[1024];
		mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `houses` (`idx`,`entrance_0`,`entrance_1`,`entrance_2`,`exit_0`,`exit_1`,`exit_2`,`owner`,`price`,`heal_upgrade`,`interior`,`locked`,`owned`,`account`,`owner_online`,`drugs`,`robbed`,`class`,`safe`,`car_pos_0`,`car_pos_1`,`car_pos_2`,`car_pos_3`,`car`,`owner_id`,`gun_0`,`gun_1`,`gun_2`,`gun_3`,`gun_4`,`gun_ammo_0`,`gun_ammo_1`,`gun_ammo_2`,`gun_ammo_3`,`gun_ammo_4`) VALUES (%i,%f,%f,%f,%f,%f,%f,'%e',%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i)", index,
			g_HouseInfo[index][E_HOUSE_ENTRANCE][0],
			g_HouseInfo[index][E_HOUSE_ENTRANCE][1],
			g_HouseInfo[index][E_HOUSE_ENTRANCE][2],
			g_HouseInfo[index][E_HOUSE_EXIT][0],
			g_HouseInfo[index][E_HOUSE_EXIT][1],
			g_HouseInfo[index][E_HOUSE_EXIT][2],
			g_HouseInfo[index][E_HOUSE_OWNER],
			g_HouseInfo[index][E_HOUSE_PRICE],
			g_HouseInfo[index][E_HOUSE_HEAL_UPGRADE],
			g_HouseInfo[index][E_HOUSE_INTERIOR],
			g_HouseInfo[index][E_HOUSE_LOCKED],
			g_HouseInfo[index][E_HOUSE_OWNED],
			g_HouseInfo[index][E_HOUSE_ACCOUNT],
			g_HouseInfo[index][E_HOUSE_OWNER_ONLINE],
			g_HouseInfo[index][E_HOUSE_DRUGS],
			g_HouseInfo[index][E_HOUSE_ROBBED],
			g_HouseInfo[index][E_HOUSE_CLASS],
			g_HouseInfo[index][E_HOUSE_SAFE],
			g_HouseInfo[index][E_HOUSE_CAR_POS][0],
			g_HouseInfo[index][E_HOUSE_CAR_POS][1],
			g_HouseInfo[index][E_HOUSE_CAR_POS][2],
			g_HouseInfo[index][E_HOUSE_CAR_POS][3],
			g_HouseInfo[index][E_HOUSE_CAR],
			g_HouseInfo[index][E_HOUSE_OWNER_ID],
			g_HouseInfo[index][E_HOUSE_GUN][0],
			g_HouseInfo[index][E_HOUSE_GUN][1],
			g_HouseInfo[index][E_HOUSE_GUN][2],
			g_HouseInfo[index][E_HOUSE_GUN][3],
			g_HouseInfo[index][E_HOUSE_GUN][4],
			g_HouseInfo[index][E_HOUSE_GUN_AMMO][0],
			g_HouseInfo[index][E_HOUSE_GUN_AMMO][1],
			g_HouseInfo[index][E_HOUSE_GUN_AMMO][2],
			g_HouseInfo[index][E_HOUSE_GUN_AMMO][3],
			g_HouseInfo[index][E_HOUSE_GUN_AMMO][4]);
		mysql_tquery(g_SqlHandle, query);
		index++;
	}
	index = 0;
	//----------------------------------
	while (index < sizeof(g_WorkshopInfo))
	{
		new query[1024];
		mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `garages` (`idx`,`owned`,`owner`,`name`,`entrance_x`,`entrance_y`,`entrance_z`,`exit_x`,`exit_y`,`exit_z`,`price`,`world`,`locked`,`clients`,`tuning_price`,`rent`,`balance`,`owner_online`,`mafia`) VALUES (%i,%i,'%e','%e',%f,%f,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i)", index,
			g_WorkshopInfo[index][E_WORKSHOP_OWNED],
			g_WorkshopInfo[index][E_WORKSHOP_OWNER],
			g_WorkshopInfo[index][E_WORKSHOP_NAME],
			g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_X],
			g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_Y],
			g_WorkshopInfo[index][E_WORKSHOP_ENTRANCE_Z],
			g_WorkshopInfo[index][E_WORKSHOP_EXIT_X],
			g_WorkshopInfo[index][E_WORKSHOP_EXIT_Y],
			g_WorkshopInfo[index][E_WORKSHOP_EXIT_Z],
			g_WorkshopInfo[index][E_WORKSHOP_PRICE],
			g_WorkshopInfo[index][E_WORKSHOP_WORLD],
			g_WorkshopInfo[index][E_WORKSHOP_LOCKED],
			g_WorkshopInfo[index][E_WORKSHOP_CLIENTS],
			g_WorkshopInfo[index][E_WORKSHOP_TUNING_PRICE],
			g_WorkshopInfo[index][E_WORKSHOP_RENT],
			g_WorkshopInfo[index][E_WORKSHOP_BALANCE],
			g_WorkshopInfo[index][E_WORKSHOP_OWNER_ONLINE],
			g_WorkshopInfo[index][E_WORKSHOP_MAFIA]);
		mysql_tquery(g_SqlHandle, query);
		index++;
	}
	index = 0;
	while (index < sizeof(g_FuelStationInfo))
	{
		new query[1024];
		mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `fillings` (`idx`,`owned`,`owner`,`name`,`entrance_x`,`entrance_y`,`entrance_z`,`level_needed`,`price`,`entrance_cost`,`balance`,`locked`,`map_icon`,`stock`,`liter_price`,`income`,`mafia`,`closed_hours`,`electricity`,`order_cost`,`order_paid`,`license`,`owner_online`) VALUES (%i,%i,'%e','%e',%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i)", index,
			g_FuelStationInfo[index][E_FUEL_OWNED],
			g_FuelStationInfo[index][E_FUEL_OWNER],
			g_FuelStationInfo[index][E_FUEL_NAME],
			g_FuelStationInfo[index][E_FUEL_ENTRANCE_X],
			g_FuelStationInfo[index][E_FUEL_ENTRANCE_Y],
			g_FuelStationInfo[index][E_FUEL_ENTRANCE_Z],
			g_FuelStationInfo[index][E_FUEL_LEVEL_NEEDED],
			g_FuelStationInfo[index][E_FUEL_PRICE],
			g_FuelStationInfo[index][E_FUEL_ENTRANCE_COST],
			g_FuelStationInfo[index][E_FUEL_BALANCE],
			g_FuelStationInfo[index][E_FUEL_LOCKED],
			g_FuelStationInfo[index][E_FUEL_MAP_ICON],
			g_FuelStationInfo[index][E_FUEL_STOCK],
			g_FuelStationInfo[index][E_FUEL_LITER_PRICE],
			g_FuelStationInfo[index][E_FUEL_INCOME],
			g_FuelStationInfo[index][E_FUEL_MAFIA],
			g_FuelStationInfo[index][E_FUEL_CLOSED_HOURS],
			g_FuelStationInfo[index][E_FUEL_ELECTRICITY],
			g_FuelStationInfo[index][E_FUEL_ORDER_COST],
			g_FuelStationInfo[index][E_FUEL_ORDER_PAID],
			g_FuelStationInfo[index][E_FUEL_LICENSE],
			g_FuelStationInfo[index][E_FUEL_OWNER_ONLINE]);
		mysql_tquery(g_SqlHandle, query);
		index++;
	}
	index = 0;
	while (index < sizeof(g_BusinessInfo))
	{
		new query[1024];
		mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `businesses` (`idx`,`owned`,`owner`,`name`,`extortion`,`entrance_x`,`entrance_y`,`entrance_z`,`exit_x`,`exit_y`,`exit_z`,`price`,`entrance_cost`,`balance`,`locked`,`interior`,`products`,`clients`,`product_price`,`income`,`goods_price`,`bar_x`,`bar_y`,`bar_z`,`mafia`,`world`,`closed_hours`,`electricity`,`license`,`order_cost`,`order_paid`,`angle`,`owner_online`) VALUES (%i,%i,'%e','%e','%e',%f,%f,%f,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%i,%i,%i,%f,%f,%f,%i,%i,%i,%i,%i,%i,%i,%f,%i)", index,
			g_BusinessInfo[index][E_BUSINESS_OWNED],
			g_BusinessInfo[index][E_BUSINESS_OWNER],
			g_BusinessInfo[index][E_BUSINESS_NAME],
			g_BusinessInfo[index][E_BUSINESS_EXTORTION],
			g_BusinessInfo[index][E_BUSINESS_ENTRANCE_X],
			g_BusinessInfo[index][E_BUSINESS_ENTRANCE_Y],
			g_BusinessInfo[index][E_BUSINESS_ENTRANCE_Z],
			g_BusinessInfo[index][E_BUSINESS_EXIT_X],
			g_BusinessInfo[index][E_BUSINESS_EXIT_Y],
			g_BusinessInfo[index][E_BUSINESS_EXIT_Z],
			g_BusinessInfo[index][E_BUSINESS_PRICE],
			g_BusinessInfo[index][E_BUSINESS_ENTRANCE_COST],
			g_BusinessInfo[index][E_BUSINESS_BALANCE],
			g_BusinessInfo[index][E_BUSINESS_LOCKED],
			g_BusinessInfo[index][E_BUSINESS_INTERIOR],
			g_BusinessInfo[index][E_BUSINESS_PRODUCTS],
			g_BusinessInfo[index][E_BUSINESS_CLIENTS],
			g_BusinessInfo[index][E_BUSINESS_PRODUCT_PRICE],
			g_BusinessInfo[index][E_BUSINESS_INCOME],
			g_BusinessInfo[index][E_BUSINESS_GOODS_PRICE],
			g_BusinessInfo[index][E_BUSINESS_BAR_X],
			g_BusinessInfo[index][E_BUSINESS_BAR_Y],
			g_BusinessInfo[index][E_BUSINESS_BAR_Z],
			g_BusinessInfo[index][E_BUSINESS_MAFIA],
			g_BusinessInfo[index][E_BUSINESS_WORLD],
			g_BusinessInfo[index][E_BUSINESS_CLOSED_HOURS],
			g_BusinessInfo[index][E_BUSINESS_ELECTRICITY],
			g_BusinessInfo[index][E_BUSINESS_LICENSE],
			g_BusinessInfo[index][E_BUSINESS_ORDER_COST],
			g_BusinessInfo[index][E_BUSINESS_ORDER_PAID],
			g_BusinessInfo[index][E_BUSINESS_ANGLE],
			g_BusinessInfo[index][E_BUSINESS_OWNER_ONLINE]);
		mysql_tquery(g_SqlHandle, query);
		index++;
	}
	return true;
}

CMD:open(playerid, const params[]) // audit pawn.cmd
{
	new property = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if (property != NO_HOUSE && strcmp(PLAYER_NAME(playerid), g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_OWNER], true) == 0)
	{
		if(IsPlayerInRangeOfPoint(playerid, 10.0, g_HouseInfo[property][E_HOUSE_ENTRANCE][0], g_HouseInfo[property][E_HOUSE_ENTRANCE][1], g_HouseInfo[property][E_HOUSE_ENTRANCE][2]))
		{
			if(g_HouseInfo[property][E_HOUSE_LOCKED] == 1)
			{
				g_HouseInfo[property][E_HOUSE_LOCKED] = 0;
				GameTextForPlayer(playerid, "~w~House ~g~Unlocked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
			if(g_HouseInfo[property][E_HOUSE_LOCKED] == 0)
			{
				g_HouseInfo[property][E_HOUSE_LOCKED] = 1;
				GameTextForPlayer(playerid, "~w~House ~r~Locked", 5000, GAME_TEXT_NOTICE);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return true;
			}
		}
		else return SendClientMessage(playerid, CGRADD, "Вы не у своего дома.");
	}
	else return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	return 1;
}

CMD:hpanel(playerid, const params[]) // audit pawn.cmd
{
	new string[650];
	new property = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if (property == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	if(GetPlayerInterior(playerid) == 0)
	{
		SendClientMessage(playerid, -1,"Ваш дом отмечен на карте красной меткой");
		g_CheckpointActive[playerid] = true;
		SetPlayerCP(playerid, g_HouseInfo[property][E_HOUSE_ENTRANCE][0], g_HouseInfo[property][E_HOUSE_ENTRANCE][1], g_HouseInfo[property][E_HOUSE_ENTRANCE][2],5);
		return true;
	}
	if (!IsPlayerInRangeOfPoint(playerid, 20.0, g_HouseInfo[property][E_HOUSE_EXIT][0], g_HouseInfo[property][E_HOUSE_EXIT][1], g_HouseInfo[property][E_HOUSE_EXIT][2])) return SendClientMessage(playerid, CGRADD,"Необходимо находиться в своём доме.");
	new houseClass[3],lockText[30],safeText[30];
	switch(g_HouseInfo[property][E_HOUSE_CLASS])
	{
		case 0: houseClass = "N";
		case 1: houseClass = "D";
		case 2: houseClass = "C";
		case 3:	houseClass = "B";
		default: houseClass = "A";
	}
	if(g_HouseInfo[property][E_HOUSE_LOCKED] == 1){lockText = "{F52222}Закрыт";}
	else {lockText = "{13F022}Открыт"; }
	if(g_HouseInfo[property][E_HOUSE_SAFE] == 0){safeText = "{F52222}Нет";}
	else {safeText = "{13F022}Есть"; }
	format(string, sizeof(string), "{FFFFFF}- Гос. цена: {DEFF05}$%i\n{FFFFFF}- Номер: {DEFF05}%i\n{FFFFFF}- Жилец: {1BF51B}%s\n{FFFFFF}- Класс: {DEFF05}%s\n{FFFFFF}- Состояние: %s\n{FFFFFF}- Аптечки: {DEFF05}%i ш\n{FFFFFF}- Домашний счёт: {DEFF05}$%i\n{FFFFFF}- Машина: {DEFF05}%s\n{FFFFFF}- Наркотики: {DEFF05}%i гр.\n\n{47AEED}Улучшения:\n{FFFFFF}- Гардероб: Есть\n- Сейф: %s\n\n{26F026}Нажмите 'Изменить', чтобы войти в настройки дома",
		g_HouseInfo[property][E_HOUSE_PRICE],property,g_HouseInfo[property][E_HOUSE_OWNER],houseClass,lockText,g_HouseInfo[property][E_HOUSE_HEAL_UPGRADE],g_HouseInfo[property][E_HOUSE_ACCOUNT],g_VehicleNames[GetVehicleModel(g_HouseInfo[property][E_HOUSE_CAR])-400],g_HouseInfo[property][E_HOUSE_DRUGS],safeText);
	Dialog_Open(playerid, Dialog:HomeStats, DIALOG_STYLE_MSGBOX, "{30C3F0}Статистика дома:", string, "Изменить", BUTTON_CANCEL);
	return true;
}

CMD:homeedit(playerid, const params[]) // audit pawn.cmd
{
	new property = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if (property == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	if (!IsPlayerInRangeOfPoint(playerid, 20.0, g_HouseInfo[property][E_HOUSE_EXIT][0], g_HouseInfo[property][E_HOUSE_EXIT][1], g_HouseInfo[property][E_HOUSE_EXIT][2])) return SendClientMessage(playerid, CGRADD,"Необходимо находиться в своём доме.");
	Dialog_Show(playerid, Dialog:HomeSettings);
	return true;
}

CMD:healme(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new Float:health;
	GetPlayerHealth(playerid,health);
	if(health >=100) return SendClientMessage(playerid, CGRADD, "Вы не нуждаетесь в лечение");
	for(new i = 0; i < sizeof(g_HouseInfo); i++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 50.0, g_HouseInfo[i][E_HOUSE_EXIT][0], g_HouseInfo[i][E_HOUSE_EXIT][1], g_HouseInfo[i][E_HOUSE_EXIT][2]) &&GetPlayerVirtualWorld(playerid) == i+50 )
		{
			//	if (!IsPlayerInRangeOfPoint(playerid, 30.0, g_HouseInfo[i][E_HOUSE_EXIT][0], g_HouseInfo[i][E_HOUSE_EXIT][1], g_HouseInfo[i][E_HOUSE_EXIT][2])) return SendMe(playerid, CGRADD, "Вы не в доме");
			if(s_MedkitDelay[playerid] > gettime() ) return SendClientMessage(playerid, CGRADD, "Использовать аптечку можно раз в 5 минут");
			if(g_HouseInfo[i][E_HOUSE_HEAL_UPGRADE] < 1) return	SendClientMessage(playerid, CGRADD, "В данном доме нет аптечек");
			SetPlayerChatBubble(playerid, "использовал(а) аптечку", CPURPLE, 30.0, 10000);
			format(string, sizeof(string), "%s использовал(а) аптечку", PLAYER_NAME(playerid));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
			SendClientMessage(playerid, -1, "Вы были вылечены до 100 процентов");
			g_HouseInfo[i][E_HOUSE_HEAL_UPGRADE] -=1;
			SetPlayerHealthAC(playerid, 100.0);
			SendClientMessage(playerid, CBLUEE, "Осталось %i аптечек", g_HouseInfo[i][E_HOUSE_HEAL_UPGRADE]);
			s_MedkitDelay[playerid] = gettime() + 300;
			return true;
		}
	}
	return true;
}

CMD:moveout(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_GOVERNMENT) return SendClientMessage(playerid, CGRADD, "Вы не сотрудник мэрии");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] !=5) return SendClientMessage(playerid, CGRADD, "Вы не член ФССП");
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if (IsPlayerInRangeOfPoint(playerid, 8.0, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]))
		{
			if(g_HouseInfo[h][E_HOUSE_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Дом выставлен на продажу");
			if(g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] == 1) return SendClientMessage(playerid, CGRADD, "Владелец дома в сети. Выселение невозможно");
			if(g_HouseInfo[h][E_HOUSE_ACCOUNT] >-2000) return SendClientMessage(playerid, CGRADD, "Выселение возможно при задолжности в -2000$.");
			SendClientMessage(playerid, CGREEN, "Вы выселили должника и заработали $1000 к своей зарплате.");
			g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 400;
			new houseCash = g_HouseInfo[h][E_HOUSE_PRICE]-g_HouseInfo[h][E_HOUSE_ACCOUNT];
			if(Account_Exists(g_HouseInfo[h][E_HOUSE_OWNER]))
			{
				new account = Account_Open(g_HouseInfo[h][E_HOUSE_OWNER]);
				Account_SetInt(account,"house",NO_HOUSE);
				Account_SetInt(account,"house_refund",houseCash);
				Account_Close(account);
			}
			g_HouseInfo[h][E_HOUSE_HEAL_UPGRADE] = 0;
			g_HouseInfo[h][E_HOUSE_LOCKED] = 1;
			g_HouseInfo[h][E_HOUSE_OWNED] = 0;
			g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] = 0;
			strmid(g_HouseInfo[h][E_HOUSE_OWNER], "The State", 0, strlen("The State"), 255);
			UpdateHouses();
			return true;
		}
	}
	return true;
}

CMD:robhouse(playerid, const params[]) // audit pawn.cmd
{
	if(!IsPlayerInGang(playerid)) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN] > gettime() ) return SendClientMessage(playerid, CGRADD,"Грабить можно раз в 30 минут");
	new inGangZone = IsPlayerInGangTerritory(playerid); // audit perf: independent of the zone, evaluated once
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(inGangZone || (IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]))
		{
			for(new h = 0; h < sizeof(g_HouseInfo); h++)
			{
				if (IsPlayerInRangeOfPoint(playerid, 8.0, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]))
				{
					if(g_HouseInfo[h][E_HOUSE_ROBBED] == 1) return SendClientMessage(playerid, CGRADD, "Этот дом уже грабили в этом часу");
					if(g_HouseInfo[h][E_HOUSE_OWNED] == 0) return SendClientMessage(playerid, CGRADD, "Дом на продаже");
					if(g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] == 0) return SendClientMessage(playerid, CGRADD, "Владелец дома не в сети");
					if(h == g_PlayerInfo[playerid][E_PLAYER_HOUSE]) return SendClientMessage(playerid, CGRADD, "Вы не можете ограбить собственный дом.");
					if(g_HouseInfo[h][E_HOUSE_ACCOUNT] < 500) return SendClientMessage(playerid, CGRADD, "В доме нечего уже грабить.");
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == g_PlayerInfo[g_HouseInfo[h][E_HOUSE_OWNER_ID]][E_PLAYER_FACTION] ) return SendClientMessage(playerid, CGRADD, "Нельзя ограбить члена своей банды.");
					if(g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] < 6) {  g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] +=3; }
					AddPlayerCrime(playerid,"Неизвестный", "Ограбление дома");
					GivePlayerMoneyAC(playerid,500);
					g_PlayerInfo[playerid][E_PLAYER_ROB_COOLDOWN] =gettime()+ 1800;
					g_HouseInfo[h][E_HOUSE_ROBBED] = 1;
					SendClientMessage(g_HouseInfo[h][E_HOUSE_OWNER_ID], CREDD, "Внимание! Ваш дом был ограблен, деньги спишутся за ремонт во время зп");
					GivePlayerRankPoint(playerid);
					return true;
				}
			}
		}
	}
	return true;
}

CMD:fixcar(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	if(!IsPlayerInRangeOfPoint(playerid,  10.0, 300.0169,2917.0835,41.2269)) return SendClientMessage(playerid, CGRADD, "Вы не в гараже");
	new text[30];
	if(g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR] != NO_CAR && g_IsStolenVehicle[g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_CAR]]) { text = "{FF0000}Угнана";}
	else { text = "{C8FF00}Не угнана";}
	format(string, sizeof(string), "{FFFFFF}Желаете отбуксировать машину к дому?\nЦена: {11F511}3000$\n{FFFFFF}Статус: %s",text);
	Dialog_Open(playerid, Dialog:TowTruck, DIALOG_STYLE_MSGBOX, "Буксир:", string, BUTTON_YES, BUTTON_NO);
	return true;
}

CMD:showcarpass(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	if(GetPlayerVehicleID(playerid) != g_HouseInfo[house][E_HOUSE_CAR]) return SendClientMessage(playerid,CGRADD,"Вы не в своей машине");
	if(sscanf(params, "u", targetId)) return   	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /showcarpass [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, "Данный игрок не рядом.");
	SendClientMessage(targetId,CTWHITE,"Документы на машину:");
	SendClientMessage(targetId,0xC0E1EEFF, "Модель: %s",g_VehicleNames[GetVehicleModel(GetPlayerVehicleID(playerid))-400]);
	SendClientMessage(targetId,0xC0E1EEFF, "Владелец: %s",g_HouseInfo[house][E_HOUSE_OWNER]);
	SendClientMessage(targetId,0xC0E1EEFF, "Состояние: %i процентов",g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION]);
	format(string, sizeof(string), "%s достал(a) документы и показал(a) их %s",PLAYER_NAME(playerid),PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:carpass(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, CGRADD, "Вы не за рулём.");
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_VEHICLE);
	if(g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] >100) { g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION] = 100;}
	if(GetPlayerVehicleID(playerid) != g_HouseInfo[house][E_HOUSE_CAR]) return SendClientMessage(playerid,CGRADD,"Вы не в своей машине");
	SendClientMessage(playerid,CTWHITE,"Документы на машину:");
	SendClientMessage(playerid,0xC0E1EEFF, "Модель: %s",g_VehicleNames[GetVehicleModel(GetPlayerVehicleID(playerid))-400]);
	SendClientMessage(playerid,0xC0E1EEFF, "Владелец: %s",g_HouseInfo[house][E_HOUSE_OWNER]);
	SendClientMessage(playerid,0xC0E1EEFF, "Состояние: %i процентов",g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION]);
	SetPlayerChatBubble(playerid,"достал(a) документы из бардачка",CPURPLE,20.0,10000);
	format(string, sizeof(string), "%s достал(a) документы из бардачка",PLAYER_NAME(playerid));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	return true;
}

CMD:sellcarhouse(playerid, const params[]) // audit pawn.cmd
{
	new carModel = g_PlayerInfo[playerid][E_PLAYER_CAR][0];
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid,CGRADD, MSG_NO_HOUSE);
	if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] == 462) return SendClientMessage(playerid,CGRADD, "Вы не можете продать мопед");
	if(carModel == 462) return   SendClientMessage(playerid,CGRADD,"Вы не можете продать мопед");
	new bank = g_PlayerInfo[playerid][E_PLAYER_BANK];
	switch(g_PlayerInfo[playerid][E_PLAYER_CAR][0])
	{
		case 400: g_PlayerInfo[playerid][E_PLAYER_BANK] += 65000;
		case 404: g_PlayerInfo[playerid][E_PLAYER_BANK] += 50000;
		case 436: g_PlayerInfo[playerid][E_PLAYER_BANK] += 50000;
		case 439: g_PlayerInfo[playerid][E_PLAYER_BANK] += 75000;
		case 458: g_PlayerInfo[playerid][E_PLAYER_BANK] += 60000;
		case 466: g_PlayerInfo[playerid][E_PLAYER_BANK] += 55000;
		case 475: g_PlayerInfo[playerid][E_PLAYER_BANK] += 95000;
		case 478: g_PlayerInfo[playerid][E_PLAYER_BANK] += 50000;
		case 479: g_PlayerInfo[playerid][E_PLAYER_BANK] += 55000;
		case 492: g_PlayerInfo[playerid][E_PLAYER_BANK] += 70000;
		case 516: g_PlayerInfo[playerid][E_PLAYER_BANK] += 70000;
		case 517: g_PlayerInfo[playerid][E_PLAYER_BANK] += 75000;
		case 518: g_PlayerInfo[playerid][E_PLAYER_BANK] += 85000;
		case 526: g_PlayerInfo[playerid][E_PLAYER_BANK] += 55000;
		case 527: g_PlayerInfo[playerid][E_PLAYER_BANK] += 50000;
		case 542: g_PlayerInfo[playerid][E_PLAYER_BANK] += 60000;
		case 543: g_PlayerInfo[playerid][E_PLAYER_BANK] += 50000;
		case 546: g_PlayerInfo[playerid][E_PLAYER_BANK] += 70000;
		case 547: g_PlayerInfo[playerid][E_PLAYER_BANK] += 55000;
		case 549: g_PlayerInfo[playerid][E_PLAYER_BANK] += 60000;
		case 567: g_PlayerInfo[playerid][E_PLAYER_BANK] += 100000;
		case 419: g_PlayerInfo[playerid][E_PLAYER_BANK] += 400000;
		case 421: g_PlayerInfo[playerid][E_PLAYER_BANK] += 415000;
		case 445: g_PlayerInfo[playerid][E_PLAYER_BANK] += 405000;
		case 489: g_PlayerInfo[playerid][E_PLAYER_BANK] += 440000;
		case 491: g_PlayerInfo[playerid][E_PLAYER_BANK] += 400000;
		case 533: g_PlayerInfo[playerid][E_PLAYER_BANK] += 410000;
		case 534: g_PlayerInfo[playerid][E_PLAYER_BANK] += 360000;
		case 554: g_PlayerInfo[playerid][E_PLAYER_BANK] += 420000;
		case 555: g_PlayerInfo[playerid][E_PLAYER_BANK] += 500000;
		case 561: g_PlayerInfo[playerid][E_PLAYER_BANK] += 405000;
		case 579: g_PlayerInfo[playerid][E_PLAYER_BANK] += 465000;
		case 580: g_PlayerInfo[playerid][E_PLAYER_BANK] += 500000;
		case 589: g_PlayerInfo[playerid][E_PLAYER_BANK] += 350000;
		case 603: g_PlayerInfo[playerid][E_PLAYER_BANK] += 400000;
		case 418: g_PlayerInfo[playerid][E_PLAYER_BANK] += 350000;
		case 461: g_PlayerInfo[playerid][E_PLAYER_BANK] += 500000;
		case 581: g_PlayerInfo[playerid][E_PLAYER_BANK] += 500000;
		case 586: g_PlayerInfo[playerid][E_PLAYER_BANK] += 400000;
		case 401: g_PlayerInfo[playerid][E_PLAYER_BANK] += 170000;
		case 405: g_PlayerInfo[playerid][E_PLAYER_BANK] += 200000;
		case 412: g_PlayerInfo[playerid][E_PLAYER_BANK] += 175000;
		case 422: g_PlayerInfo[playerid][E_PLAYER_BANK] += 155000;
		case 426: g_PlayerInfo[playerid][E_PLAYER_BANK] += 210000;
		case 467: g_PlayerInfo[playerid][E_PLAYER_BANK] += 185000;
		case 474: g_PlayerInfo[playerid][E_PLAYER_BANK] += 185000;
		case 496: g_PlayerInfo[playerid][E_PLAYER_BANK] += 240000;
		case 507: g_PlayerInfo[playerid][E_PLAYER_BANK] += 225000;
		case 529: g_PlayerInfo[playerid][E_PLAYER_BANK] += 220000;
		case 536: g_PlayerInfo[playerid][E_PLAYER_BANK] += 200000;
		case 540: g_PlayerInfo[playerid][E_PLAYER_BANK] += 165000;
		case 550: g_PlayerInfo[playerid][E_PLAYER_BANK] += 240000;
		case 551: g_PlayerInfo[playerid][E_PLAYER_BANK] += 240000;
		case 566: g_PlayerInfo[playerid][E_PLAYER_BANK] += 175000;
		case 575: g_PlayerInfo[playerid][E_PLAYER_BANK] += 230000;
		case 576: g_PlayerInfo[playerid][E_PLAYER_BANK] += 175000;
		case 585: g_PlayerInfo[playerid][E_PLAYER_BANK] += 175000;
		case 600: g_PlayerInfo[playerid][E_PLAYER_BANK] += 210000;
		case 402: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2400000;
		case 411: g_PlayerInfo[playerid][E_PLAYER_BANK] += 3000000;
		case 415: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2800000;
		case 429: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2700000;
		case 451: g_PlayerInfo[playerid][E_PLAYER_BANK] += 3000000;
		case 506: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2550000;
		case 541: g_PlayerInfo[playerid][E_PLAYER_BANK] += 3000000;
		case 522: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2300000;
		case 434: g_PlayerInfo[playerid][E_PLAYER_BANK] += 2400000;
		case 477: g_PlayerInfo[playerid][E_PLAYER_BANK] += 950000;
		case 480: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1200000;
		case 535: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1000000;
		case 545: g_PlayerInfo[playerid][E_PLAYER_BANK] += 950000;
		case 558: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1050000;
		case 559: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1100000;
		case 560: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1125000;
		case 562: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1100000;
		case 565: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1050000;
		case 587: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1050000;
		case 602: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1000000;
		case 521: g_PlayerInfo[playerid][E_PLAYER_BANK] += 950000;
		case 463: g_PlayerInfo[playerid][E_PLAYER_BANK] += 1000000;
		case 468: g_PlayerInfo[playerid][E_PLAYER_BANK] += 950000;
		default: g_PlayerInfo[playerid][E_PLAYER_BANK] += 0;
	}
	SendClientMessage(playerid,CYELLOW,"Вы продали транспортное средство за $%i, деньги переведены в банк",g_PlayerInfo[playerid][E_PLAYER_BANK] - bank);
	ShowMoneyChange(playerid, g_PlayerInfo[playerid][E_PLAYER_BANK] - bank);
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	ResetPlayerCarTuning(playerid);
	ResetPlayerCarDamage(playerid);
	g_PlayerInfo[playerid][E_PLAYER_CAR][0] = 462;
	RemoveHouseCar(house);
	CreateHouseCar(playerid);
	return true;
}

CMD:changehouse(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return  SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /changehouse [ID] [Цена]");
	if(amount < 50000 || amount > 25000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 50000 - 25000000");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if(g_PlayerInfo[targetId][E_PLAYER_HOUSE] == NO_HOUSE) { SendClientMessage(playerid, CGRADD, "У игрока нет дома"); return true; }
	SendClientMessage(playerid, CBLUEE, "Вы предложили %s купить ваш дом за $%i",PLAYER_NAME(targetId),amount);
	SendClientMessage(targetId, CBLUEE, "%s предлагает вам купить его дом за $%i. Гос. цена: $%i",PLAYER_NAME(playerid),amount,g_HouseInfo[g_PlayerInfo[playerid][E_PLAYER_HOUSE]][E_HOUSE_PRICE]);
	SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(string, sizeof(string), "%s предложил(а) %s обменяться домами",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_HouseOffer[targetId] = playerid;
	g_HouseOfferPrice[targetId] = amount;
	g_OfferType[targetId] = 5;
	return true;
}

CMD:changecar(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");
	if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] == 462) return SendClientMessage(playerid, CGRADD, "Вы не можете обменять свой мопед.");
	if(g_PlayerInfo[playerid][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid,CGRADD, MSG_NO_HOUSE);
	new amount;
	if(sscanf(params, "uI(0)", targetId, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /changecar [ID] [Цена]");
	if(amount < 1000 || amount > 6000000) return SendClientMessage(playerid, 0x00D900C8, "Подсказка: {FFFFFF}Допустимые значения: 1000 - 6000000");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[targetId][E_PLAYER_HOUSE] == NO_HOUSE) return SendClientMessage(playerid,CGRADD, "У данного игрока нет дома");
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	SendClientMessage(playerid, CBLUEE, "Вы предложили %s обменяться машинами за $%i",PLAYER_NAME(targetId),amount);
	SendClientMessage(playerid, 0xC0E1EEFF, "- Информация о машине %s: Название %s, Состояние: %i процентов",PLAYER_NAME(targetId),g_VehicleNames[g_PlayerInfo[targetId][E_PLAYER_CAR][0]-400],g_PlayerInfo[targetId][E_PLAYER_CAR_CONDITION]);
	SendClientMessage(targetId, CBLUEE, "%s предлагает вам обменяться машинами за $%i",PLAYER_NAME(playerid),amount);
	SendClientMessage(targetId, 0xC0E1EEFF, "- Информация о машине %s: Название: %s, Состояние: %i процентов",PLAYER_NAME(playerid),g_VehicleNames[g_PlayerInfo[playerid][E_PLAYER_CAR][0]-400],g_PlayerInfo[playerid][E_PLAYER_CAR_CONDITION]);
	SendClientMessage(targetId, -1, "Нажмите {48FC23}'Y' {FFFFFF}если вы согласны, или {FF0000}'N', {FFFFFF}если нет");
	format(string, sizeof(string), "%s предложил(а) обменяться машинами %s'у",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
	SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
	g_CarOffer[targetId] = playerid;
	g_CarOfferPrice[targetId] = amount;
	g_OfferType[targetId] = 4;
	return true;
}

stock ProcessHouseBills()
{
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 1 && g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] == 0)
		{
			switch(g_HouseInfo[h][E_HOUSE_CLASS])
			{
				case 0: g_HouseInfo[h][E_HOUSE_ACCOUNT] -=50;
				case 1: g_HouseInfo[h][E_HOUSE_ACCOUNT] -=100;
				case 2: g_HouseInfo[h][E_HOUSE_ACCOUNT] -=150;
				case 3: g_HouseInfo[h][E_HOUSE_ACCOUNT] -=100;
				case 4: g_HouseInfo[h][E_HOUSE_ACCOUNT] -=50;
			}
		}
	}
	return true;
}

stock SetHouseCar(house, vehicleid)
{
	g_HouseInfo[house][E_HOUSE_CAR] = vehicleid;
	if(vehicleid == NO_CAR) Iter_Remove(HouseCar, house);
	else Iter_Add(HouseCar, house);
	return true;
}

// машина игрока появляется у его дома: вход, эвакуатор, продажа, обмен
stock CreateHouseCar(playerid)
{
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(house == NO_HOUSE) return false;
	if(g_PlayerInfo[playerid][E_PLAYER_CAR][0] == 0) g_PlayerInfo[playerid][E_PLAYER_CAR][0] = 462;
	new vehicleId = AddStaticVehicleEx(g_PlayerInfo[playerid][E_PLAYER_CAR][0], 300.0169,2917.0835,41.2269,89.9105, g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][13], g_PlayerInfo[playerid][E_PLAYER_CAR_TUNING][14],18000);
	SetHouseCar(house, vehicleId);
	LockCar(vehicleId);
	g_VehicleLockIndicator[vehicleId] = true;
	g_IsHouseVehicle[vehicleId] = true;
	g_IsStolenVehicle[vehicleId] = false;
	g_VehicleFuel[vehicleId] = g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL];
	RepairHouseCar(vehicleId);
	LinkVehicleToInterior(vehicleId, 1);
	SetVehicleVirtualWorld(vehicleId, house+50);
	UpdateVehicleDamageStatus(vehicleId, VEHICLE_PANEL_STATUS:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0], VEHICLE_DOOR_STATUS:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1], VEHICLE_LIGHT_STATUS:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2], VEHICLE_TYRE_STATUS:g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3]);
	return true;
}

stock RemoveHouseCar(house)
{
	if(g_HouseInfo[house][E_HOUSE_CAR] == NO_CAR) return false;
	RemoveVehicle(g_HouseInfo[house][E_HOUSE_CAR]);
	SetHouseCar(house, NO_CAR);
	return true;
}

// запоминает топливо и повреждения машины, вызывать до RemoveHouseCar
stock SaveHouseCarState(playerid)
{
	new house = g_PlayerInfo[playerid][E_PLAYER_HOUSE];
	if(house == NO_HOUSE || g_HouseInfo[house][E_HOUSE_CAR] == NO_CAR) return false;
	new panelDamage,doorDamage,lightDamage,tireDamage;
	GetVehicleDamageStatus(g_HouseInfo[house][E_HOUSE_CAR], VEHICLE_PANEL_STATUS:panelDamage, VEHICLE_DOOR_STATUS:doorDamage, VEHICLE_LIGHT_STATUS:lightDamage, VEHICLE_TYRE_STATUS:tireDamage);
	g_PlayerInfo[playerid][E_PLAYER_CAR_FUEL] = g_VehicleFuel[g_HouseInfo[house][E_HOUSE_CAR]];
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][0] = panelDamage;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][1] = doorDamage;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][2] = lightDamage;
	g_PlayerInfo[playerid][E_PLAYER_CAR_DAMAGE][3] = tireDamage;
	return true;
}

stock bool:IsHouseCar(vehicleid)
{
	foreach (new i : HouseCar) if(g_HouseInfo[i][E_HOUSE_CAR] == vehicleid) return true;
	return false;
}

stock RepairHouseCar(vehicleid)
{
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_HOUSE] !=NO_HOUSE)
		{
			if(vehicleid == g_HouseInfo[g_PlayerInfo[i][E_PLAYER_HOUSE]][E_HOUSE_CAR])
			{
				SetVehicleNumberPlate(vehicleid, NAME_SERVER); // audit bug: the macro was inside the quotes
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][0] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][0]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][1] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][1]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][2] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][2]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][3] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][3]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][4] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][4]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][5] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][5]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][6] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][6]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][7] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][7]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][8] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][8]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][9] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][9]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][10] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][10]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][11] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][11]);
				if(g_PlayerInfo[i][E_PLAYER_CAR_TUNING][12] !=0) AddVehicleComponent (vehicleid, g_PlayerInfo[i][E_PLAYER_CAR_TUNING][12]);
				ChangeVehicleColours(vehicleid, 	g_PlayerInfo[i][E_PLAYER_CAR_TUNING][13], g_PlayerInfo[i][E_PLAYER_CAR_TUNING][14]);
			}
		}
	}
	return true;
}

stock LoadHouses()
{
	new rows, tmp[256];
	new Cache:cachedRows = mysql_query(g_SqlHandle, "SELECT * FROM `houses` ORDER BY `idx`");
	cache_get_row_count(rows);
	for (new index = 0; index < rows && index < sizeof(g_HouseInfo); index++)
	{
		cache_get_value_name_float(index, "entrance_0", g_HouseInfo[index][E_HOUSE_ENTRANCE][0]);
		cache_get_value_name_float(index, "entrance_1", g_HouseInfo[index][E_HOUSE_ENTRANCE][1]);
		cache_get_value_name_float(index, "entrance_2", g_HouseInfo[index][E_HOUSE_ENTRANCE][2]);
		cache_get_value_name_float(index, "exit_0", g_HouseInfo[index][E_HOUSE_EXIT][0]);
		cache_get_value_name_float(index, "exit_1", g_HouseInfo[index][E_HOUSE_EXIT][1]);
		cache_get_value_name_float(index, "exit_2", g_HouseInfo[index][E_HOUSE_EXIT][2]);
		cache_get_value_name(index, "owner", tmp, sizeof(tmp));
		strmid(g_HouseInfo[index][E_HOUSE_OWNER], tmp, 0, strlen(tmp), 255);
		cache_get_value_name_int(index, "price", g_HouseInfo[index][E_HOUSE_PRICE]);
		cache_get_value_name_int(index, "heal_upgrade", g_HouseInfo[index][E_HOUSE_HEAL_UPGRADE]);
		cache_get_value_name_int(index, "interior", g_HouseInfo[index][E_HOUSE_INTERIOR]);
		cache_get_value_name_int(index, "locked", g_HouseInfo[index][E_HOUSE_LOCKED]);
		cache_get_value_name_int(index, "owned", g_HouseInfo[index][E_HOUSE_OWNED]);
		cache_get_value_name_int(index, "account", g_HouseInfo[index][E_HOUSE_ACCOUNT]);
		cache_get_value_name_int(index, "owner_online", g_HouseInfo[index][E_HOUSE_OWNER_ONLINE]);
		cache_get_value_name_int(index, "drugs", g_HouseInfo[index][E_HOUSE_DRUGS]);
		cache_get_value_name_int(index, "robbed", g_HouseInfo[index][E_HOUSE_ROBBED]);
		cache_get_value_name_int(index, "class", g_HouseInfo[index][E_HOUSE_CLASS]);
		cache_get_value_name_int(index, "safe", g_HouseInfo[index][E_HOUSE_SAFE]);
		cache_get_value_name_float(index, "car_pos_0", g_HouseInfo[index][E_HOUSE_CAR_POS][0]);
		cache_get_value_name_float(index, "car_pos_1", g_HouseInfo[index][E_HOUSE_CAR_POS][1]);
		cache_get_value_name_float(index, "car_pos_2", g_HouseInfo[index][E_HOUSE_CAR_POS][2]);
		cache_get_value_name_float(index, "car_pos_3", g_HouseInfo[index][E_HOUSE_CAR_POS][3]);
		g_HouseInfo[index][E_HOUSE_CAR] = NO_CAR; // the saved vehicle id is from the previous start, the car is created when the owner logs in
		cache_get_value_name_int(index, "owner_id", g_HouseInfo[index][E_HOUSE_OWNER_ID]);
		cache_get_value_name_int(index, "gun_0", g_HouseInfo[index][E_HOUSE_GUN][0]);
		cache_get_value_name_int(index, "gun_1", g_HouseInfo[index][E_HOUSE_GUN][1]);
		cache_get_value_name_int(index, "gun_2", g_HouseInfo[index][E_HOUSE_GUN][2]);
		cache_get_value_name_int(index, "gun_3", g_HouseInfo[index][E_HOUSE_GUN][3]);
		cache_get_value_name_int(index, "gun_4", g_HouseInfo[index][E_HOUSE_GUN][4]);
		cache_get_value_name_int(index, "gun_ammo_0", g_HouseInfo[index][E_HOUSE_GUN_AMMO][0]);
		cache_get_value_name_int(index, "gun_ammo_1", g_HouseInfo[index][E_HOUSE_GUN_AMMO][1]);
		cache_get_value_name_int(index, "gun_ammo_2", g_HouseInfo[index][E_HOUSE_GUN_AMMO][2]);
		cache_get_value_name_int(index, "gun_ammo_3", g_HouseInfo[index][E_HOUSE_GUN_AMMO][3]);
		cache_get_value_name_int(index, "gun_ammo_4", g_HouseInfo[index][E_HOUSE_GUN_AMMO][4]);
	}
	cache_delete(cachedRows);
	printf("- houses loaded: %i", rows);
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		Create3DText("{20FA0C}Покинуть гараж в машине\n{EAFF00}Клавиша сиглана: {FFFFFF}'H'\n{20FA0C}Выйти из гаража\n{EAFF00}Нажмите: {FFFFFF}ALT",CYELLOW,306.1854,2911.2314,42.3498+0.8,9.0,h+50,false);
		g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] = 0;
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 0)
		{
			g_HouseInfo[h][E_HOUSE_ACCOUNT] = 100;
			g_HouseInfo[h][E_HOUSE_DRUGS] = 0;
			g_HouseInfo[h][E_HOUSE_LOCKED] = 1;
			g_HouseInfo[h][E_HOUSE_HEAL_UPGRADE] = 0;
			g_HouseInfo[h][E_HOUSE_PICKUP] = CreateDynamicPickup(1273, 23, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], -1);
			g_HouseInfo[h][E_HOUSE_MAP_ICON] = CreateDynamicMapIcon(g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], 31, -1, 0, -1, -1, 100.0);
		}
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 1)
		{
			g_HouseInfo[h][E_HOUSE_PICKUP] = CreateDynamicPickup(1272, 23, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], -1);
			g_HouseInfo[h][E_HOUSE_MAP_ICON] = CreateDynamicMapIcon(g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], 32, -1, 0, -1, -1, 100.0);
		}
	}
	return true;
}

stock ShowHouseStats(playerid,targetid)
{
	if(!IsPlayerConnected(playerid))return true;
	new menuText[400];
	format(menuText,sizeof(menuText),"Номер: %i\nНа счету дома: $%i\t\tАптечек: %i\nЦена: $%i\nОткрыт/закрыт: %i\nКласс: %i",
		targetid,g_HouseInfo[targetid][E_HOUSE_ACCOUNT],g_HouseInfo[targetid][E_HOUSE_HEAL_UPGRADE],g_HouseInfo[targetid][E_HOUSE_PRICE],g_HouseInfo[targetid][E_HOUSE_LOCKED],g_HouseInfo[targetid][E_HOUSE_CLASS]);
	Dialog_Message(playerid, "{30C3F0}Cостояние дома", menuText, "$");
	return true;
}

stock UpdateHouses()
{
	for(new h = 0; h < sizeof(g_HouseInfo); h++)
	{
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 0)
		{
			g_HouseInfo[h][E_HOUSE_OWNER_ONLINE] = 0;
			DestroyDynamicMapIcon(g_HouseInfo[h][E_HOUSE_MAP_ICON]);
			DestroyDynamicPickup(g_HouseInfo[h][E_HOUSE_PICKUP]);
			g_HouseInfo[h][E_HOUSE_PICKUP] = CreateDynamicPickup(1273, 23, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]);
			g_HouseInfo[h][E_HOUSE_MAP_ICON] = CreateDynamicMapIcon(g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], 31, -1, 0, -1, -1, 100.0);
		}
		if(g_HouseInfo[h][E_HOUSE_OWNED] == 1)
		{
			DestroyDynamicMapIcon(g_HouseInfo[h][E_HOUSE_MAP_ICON]);
			DestroyDynamicPickup(g_HouseInfo[h][E_HOUSE_PICKUP]);
			g_HouseInfo[h][E_HOUSE_PICKUP] = CreateDynamicPickup(1272, 23, g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2]);
			g_HouseInfo[h][E_HOUSE_MAP_ICON] = CreateDynamicMapIcon(g_HouseInfo[h][E_HOUSE_ENTRANCE][0], g_HouseInfo[h][E_HOUSE_ENTRANCE][1], g_HouseInfo[h][E_HOUSE_ENTRANCE][2], 32, -1, 0, -1, -1, 100.0);
		}
	}
	return true;
}

stock IsPlayerTaxFree(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_VAGOS,F_GROVE,F_BALLAS,F_AZTECAS,F_RIFA ,F_LCN,F_YAKUZA,F_RUSSIAN_MAFIA,F_BIKER : return true;  }
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_NONE) return true;
	return false;
}
