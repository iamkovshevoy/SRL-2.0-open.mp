/*
	SRL - player/needs
	Голод, зависимость, алкоголь, туалет
*/
#if defined _srl_player_needs_included
	#endinput
#endif
#define _srl_player_needs_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new PlayerBar:g_HungerBar[MAX_PLAYERS] = {INVALID_PLAYER_BAR_ID, ...}; // audit progress2

forward EndDrugsEffect(playerid);

// ----- события -----
hook OnPlayerSecond(playerid)
{
	PlayWithdrawalAnimation(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_SEX] != 1) return 1;
	if(g_PissTime[playerid] > 0) { g_PissTime[playerid] -= 1; }
	if(g_PissTime[playerid] == 10)
	{
		SendClientMessage(playerid,CBLUEE,"Вы хотите в туалет, используйте команду: /piss");
		ApplyAnimation(playerid,"MISC","Scratchballs_01",4.0,false,false,false,false,0,SYNC_ALL);
	}
	if(g_PissTime[playerid] == 1)
	{
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:68);
		g_PissTime[playerid] = 1200;
	}
	return 1;
}

hook OnSecond(hour, minute, second)
{
	static hungerTick, withdrawalTick;
	if(++hungerTick >= 60)
	{
		hungerTick = 0;
		foreach (new i : Player) if(g_IsLoggedIn[i]) UpdatePlayerHunger(i);
	}
	if(++withdrawalTick >= 600) // audit timer: the counter was reset inside the loop, only the first player got the withdrawal
	{
		withdrawalTick = 0;
		foreach (new i : Player) if(g_IsLoggedIn[i] && !g_DrugWithdrawal[i]) StartDrugWithdrawal(i);
	}
	return 1;
}

// Раз в минуту: сытость, голодный теряет здоровье
stock UpdatePlayerHunger(playerid)
{
	new Float:health;
	GetPlayerHealth(playerid,health);
	PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] >= 1) { g_PlayerInfo[playerid][E_PLAYER_HUNGER] -=1; }
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] == 10 || g_PlayerInfo[playerid][E_PLAYER_HUNGER] == 5) { SendClientMessage(playerid, 0x8FEC4AAA, "Вы проголодались! Посетите бар, закусочную или купите ХотДог"); }
	if(health <= 10.0 && g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return true; // новичка голод не убивает
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] <= 0) { SetPlayerHealthAC(playerid, health - 3.0); }
	return true;
}

stock UpdateSatietyBar(playerid) // audit progress2
{
	if(!IsPlayerConnected(playerid)) return 0;

	if(!IsValidPlayerProgressBar(playerid, g_HungerBar[playerid])) g_HungerBar[playerid] = CreatePlayerProgressBar(playerid, 548.00, 35.00, 57.50, 6.19, 0x0033FFFF, 100.0);
	SetPlayerProgressBarValue(playerid, g_HungerBar[playerid], float(g_PlayerInfo[playerid][E_PLAYER_HUNGER]));
	ShowPlayerProgressBar(playerid, g_HungerBar[playerid]);
	return 1;
}

CMD:piss(playerid, const params[]) // audit pawn.cmd
{
	if(IsPlayerPlayingAnimation(playerid, "handscower")) return true;
	if(GetPlayerInterior(playerid) == 0) return SendClientMessage(playerid, CGRADD, "Функция доступна только в помещение");
	if(g_DrugWithdrawal[playerid]) return true;
	if(GetPlayerState(playerid)!=PLAYER_STATE_ONFOOT) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	if(g_PlayerInfo[playerid][E_PLAYER_SEX] != 1) return true;
	SetPlayerSpecialAction(playerid,SPECIAL_ACTION:68);
	g_PissTime[playerid] = 1200;
	//SetPlayerAttachedObject(playerid, 1, 322, 1, -0.403834, 0.239940, 0.038157, 279.414489, 0.000000, 0.000000, 1.000000, 1.000000, 1.000000 );
	return true;
}

//Public 40
public EndDrugsEffect(playerid)
{
	if(g_IsLoggedIn[playerid] != true) return true;
	if(!IsPlayerConnected(playerid)) return true;
	new hour, minute, second;
	gettime(hour, minute, second);
	SetPlayerTime(playerid,hour,0); //noon
	SetPlayerWeather(playerid, 14);
	SetPlayerDrunkLevel (playerid, 0);
	KillTimer(g_DrugsTimer[playerid]);
	return true;
}

stock StartDrugWithdrawal(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_DRUG_ADDICTION] < 3000) return true;
	g_DrugWithdrawal[playerid] = true;
	SendClientMessage(playerid, CREDD, "~~~~~~ У вас началась ломка ~~~~~~");
	SendClientMessage(playerid, CYELLOW, "Примите наркотик или вызовите медика");
	if(GetPlayerState(playerid)==PLAYER_STATE_ONFOOT) {ApplyAnimation(playerid,"CRACK","crckdeth1",4.1,true,true,true,true,1,SYNC_ALL);}
	return true;
}

stock PlayWithdrawalAnimation(playerid)
{
	if(g_DrugWithdrawal[playerid])
	{
		if(GetPlayerState(playerid)==PLAYER_STATE_ONFOOT)
		{
			new animIndex = random(4);
			switch(animIndex)
			{
				case 0:  ApplyAnimation(playerid,"CRACK","crckdeth1",4.1,false,true,true,false,0,SYNC_ALL);
				case 1: ApplyAnimation(playerid,"CRACK","crckdeth3",4.1,false,true,true,false,0,SYNC_ALL);
				case 2: ApplyAnimation(playerid,"CRACK","crckidle2",4.1,false,true,true,false,0,SYNC_ALL);
				case 3: ApplyAnimation(playerid,"CRACK","crckidle4",4.1,false,true,true,false,0,SYNC_ALL);
			}
		}
	}
}

// Удаление питьевых
stock RemoveMapBuildings(playerid)
{
	//---------------------------- 4 дракона -----------------------------------
	RemoveBuildingForPlayer(playerid, 2785, 1968.73, 1029.66, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1968.73, 1029.66, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1967.41, 1029.66, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1967.41, 1029.66, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 1978, 1963.71, 1010.12, 992.508, 0.25);
	RemoveBuildingForPlayer(playerid, 1978, 1959.4, 1010.12, 992.508, 0.25);
	RemoveBuildingForPlayer(playerid, 1978, 1963.71, 1025.7, 992.508, 0.25);
	RemoveBuildingForPlayer(playerid, 1978, 1959.4, 1025.7, 992.508, 0.25);
	RemoveBuildingForPlayer(playerid, 1895, 1940.69, 989.172, 992.883, 0.25);
	RemoveBuildingForPlayer(playerid, 1895, 1938.05, 986.625, 992.883, 0.25);
	RemoveBuildingForPlayer(playerid, 1895, 1943.22, 986.523, 992.883, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1962.34, 1020.18, 992.469, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1960.37, 1020.17, 992.469, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1962.34, 1015.66, 992.469, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1960.37, 1015.66, 992.469, 0.25);
	RemoveBuildingForPlayer(playerid, 14562, 1975.82, 1017.71, 994.75, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1967.41, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1967.41, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1968.73, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1968.73, 1014.00, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1967.41, 1014.00, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1967.41, 1006.34, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1968.73, 1006.34, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1940.88, 1006.11, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1939.7, 1014.22, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1939.7, 1021.41, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1940.55, 1029.48, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1942.12, 1006.57, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1941.02, 1014.23, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1941.02, 1021.41, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2785, 1941.84, 1029.13, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1967.41, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1967.41, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1968.73, 1021.69, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1968.73, 1014.00, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1967.41, 1014.00, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1967.41, 1006.34, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1968.73, 1006.34, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1940.88, 1006.11, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1939.7, 1014.22, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1939.7, 1021.41, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1940.55, 1029.48, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1942.12, 1006.57, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1941.02, 1014.23, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1941.02, 1021.41, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 2786, 1941.84, 1029.13, 992.312, 0.25);
	RemoveBuildingForPlayer(playerid, 14567, 1955.12, 995.711, 992.922, 0.25);
	RemoveBuildingForPlayer(playerid, 14566, 1954.4, 994.992, 992.922, 0.25);
	RemoveBuildingForPlayer(playerid, 14568, 1953.68, 994.281, 992.922, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1965.1, 998.305, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1964.57, 998.453, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1962.41, 991.875, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1961.96, 992.203, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1957.72, 987.195, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1957.45, 987.672, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1964.55, 1037.28, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1965.09, 1037.35, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1961.92, 1043.36, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1962.4, 1043.63, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1957.32, 1047.98, 992.984, 0.25);
	RemoveBuildingForPlayer(playerid, 2325, 1957.66, 1048.41, 992.984, 0.25);
	//------------ Автоматы в казино
	RemoveBuildingForPlayer(playerid, 2188, 1125.1406, -3.4141, 1000.5781, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1127.0781, -1.6797, 1000.5781, 0.25);
	RemoveBuildingForPlayer(playerid, 2188, 1125.1484, -0.0313, 1000.5781, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1135.0469, -3.0781, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1133.6875, -1.6250, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1135.0000, -0.1797, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1124.8203, 3.7969, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1125.8672, 3.7969, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1127.8828, 3.7969, 1000.5234, 0.25);
	RemoveBuildingForPlayer(playerid, 2640, 1126.8828, 3.7969, 1000.5234, 0.25);
	//------------ Забор  у зоны 51
	RemoveBuildingForPlayer(playerid, 1411, 347.1953, 1799.2656, 18.7578, 0.25);
	RemoveBuildingForPlayer(playerid, 1411, 342.9375, 1796.2891, 18.7578, 0.25);
	//------------------------- Полоса
	RemoveBuildingForPlayer(playerid, 3366, 276.6563, 2023.7578, 16.6328, 0.25);
	RemoveBuildingForPlayer(playerid, 16094, 191.1406, 1870.0391, 21.4766, 0.25);
	RemoveBuildingForPlayer(playerid, 3268, 276.6563, 2023.7578, 16.6328, 0.25);
	//-------------------------
	RemoveBuildingForPlayer(playerid, 5935, 1120.1563, -1303.4531, 18.5703, 0.25);// Дом сзади медиков лс
	RemoveBuildingForPlayer(playerid, 5737, 1120.1563, -1303.4531, 18.5703, 0.25);// Дом сзади медиков лс
	RemoveBuildingForPlayer(playerid, 966, -2436.8516, 495.4531, 28.9531, 0.25);//шлаг у бывщей базы фбр
	RemoveBuildingForPlayer(playerid, 967, -2438.7266, 495.0078, 29.1016, 0.25);
	RemoveBuildingForPlayer(playerid, 968, -2436.8125, 495.4688, 29.6797, 0.25);
	RemoveBuildingForPlayer(playerid, 985, 2497.4063, 2777.0703, 11.5313, 0.25);
	RemoveBuildingForPlayer(playerid, 986, 2497.4063, 2769.1094, 11.5313, 0.25);
	//RemoveBuildingForPlayer(playerid,2188,1128.90002441,0.40000001,1000.70001221, 200.0);
	// Coda
	RemoveBuildingForPlayer(playerid, 1209, -2420.2188,   984.5781,   44.2969, 0.1); // P'n'S около Jizzy
	RemoveBuildingForPlayer(playerid, 1302, -2420.1797,   985.9453,   44.2969, 0.1); // P'n'S около Jizzy

	// Chips
	RemoveBuildingForPlayer(playerid,  956,  1634.1094, -2237.5313,   12.8906, 0.1); // LS, Airport International
	RemoveBuildingForPlayer(playerid,  956,  2139.5156, -1161.4844,   23.3594, 0.1); // LS, Jefferson
	RemoveBuildingForPlayer(playerid,  956,  2153.2344, -1016.1484,   62.2344, 0.1); // LS, Las Colinas
	RemoveBuildingForPlayer(playerid,  956,  2480.8594, -1959.2734,   12.9609, 0.1); // LS, Willowfield
	RemoveBuildingForPlayer(playerid,  956, -2229.1875,   286.4141,   34.7031, 0.1); // SF, Park behind Build
	RemoveBuildingForPlayer(playerid,  956, -1350.1172,   493.8594,   10.5859, 0.1); // SF, Avianosec
	RemoveBuildingForPlayer(playerid,  956,  1398.8438,  2222.6094,   10.4219, 0.1); // LV, Redsans West, Baseball
	RemoveBuildingForPlayer(playerid,  956,  1659.4609,  1722.8594,   10.2188, 0.1); // LV, Airport, Binco
	RemoveBuildingForPlayer(playerid,  956,  2647.6953,  1129.6641,   10.2188, 0.1); // LV, Come-a-lot, Gas Station
	RemoveBuildingForPlayer(playerid,  956,  2845.7266,  1295.0469,   10.7891, 0.1); // LV, Linden Stantion
	RemoveBuildingForPlayer(playerid,  956,   662.4297,  -552.1641,   15.7109, 0.1); // Dillmore, Gas Station
	RemoveBuildingForPlayer(playerid,  956,  2271.7266,   -76.4609,   25.9609, 0.1); // Palomino Creek, Library
	RemoveBuildingForPlayer(playerid,  956, -1455.1172,  2591.6641,   55.2344, 0.1); // El Quebrados
	RemoveBuildingForPlayer(playerid,  956,  -253.7422,  2599.7578,   62.2422, 0.1); // Las Payasadas
	RemoveBuildingForPlayer(playerid,  956,   -76.0313,  1227.9922,   19.1250, 0.1); // Fort Carson
	RemoveBuildingForPlayer(playerid, 1776,  2155.8438,  1607.8750, 1000.0625, 0.1); // Int 1, LV, Caligula Hall
	RemoveBuildingForPlayer(playerid, 1776,  2202.4531,  1617.0078, 1000.0625, 0.1); // Int 1, LV, Caligula Warehouse
	RemoveBuildingForPlayer(playerid, 1776,  2209.2422,  1621.2109, 1000.0625, 0.1); // Int 1, LV, Caligula Warehouse
	RemoveBuildingForPlayer(playerid, 1776,  2222.3672,  1602.6406, 1000.0625, 0.1); // Int 1, LV, Caligula Garage
	RemoveBuildingForPlayer(playerid, 1776,   330.6797,   178.5000, 1020.0703, 0.1); // Int 3, LV, Architec, 3rd Floor
	RemoveBuildingForPlayer(playerid, 1776,   331.9219,   178.5000, 1020.0703, 0.1); // Int 3, LV, Architec, 3rd Floor
	RemoveBuildingForPlayer(playerid, 1776,   350.9063,   206.0859, 1008.4766, 0.1); // Int 3, LV, Architec, Office
	RemoveBuildingForPlayer(playerid, 1776,   361.5625,   158.6172, 1008.4766, 0.1); // Int 3, LV, Architec, Hall
	RemoveBuildingForPlayer(playerid, 1776,   371.5938,   178.4531, 1020.0703, 0.1); // Int 3, LV, Architec, 3rd Floor
	RemoveBuildingForPlayer(playerid, 1776,   374.8906,   188.9766, 1008.4766, 0.1); // Int 3, LV, Architec, Lounge Hall
	RemoveBuildingForPlayer(playerid, 1776,   379.0391,  -178.8828, 1000.7344, 0.1); // Int 17, Ring Donut
	RemoveBuildingForPlayer(playerid, 1776,   500.5625,    -1.3672, 1000.7344, 0.1); // Int 17, Club Alhambra
	RemoveBuildingForPlayer(playerid, 1776,   -33.8750,  -186.7656, 1003.6328, 0.1); // 24/7
	RemoveBuildingForPlayer(playerid, 1776,   -16.5313,  -140.2969, 1003.6328, 0.1); // 24/7
	RemoveBuildingForPlayer(playerid, 1776,   -17.5469,   -91.7109, 1003.6328, 0.1); // 24/7
	RemoveBuildingForPlayer(playerid, 1776,   -36.1484,   -57.8750, 1003.6328, 0.1); // 24/7

	// Sprunk
	RemoveBuildingForPlayer(playerid,  955, -2118.9688,  -423.6484,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2118.6172,  -422.4141,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2097.2734,  -398.3359,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2092.0859,  -490.0547,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2068.5625,  -398.3359,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2063.2734,  -490.0547,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2039.8516,  -398.3359,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2034.4609,  -490.0547,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2011.1406,  -398.3359,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -2005.6484,  -490.0547,   34.7266, 0.1); // SF, Stadium
	RemoveBuildingForPlayer(playerid,  955, -1980.7891,   142.6641,   27.0703, 0.1); // SF, Depot
	RemoveBuildingForPlayer(playerid,  955, -1350.1172,   492.2891,   10.5859, 0.1); // SF, Avianosec
	RemoveBuildingForPlayer(playerid,  955,  -862.8281,  1536.6094,   21.9844, 0.1); // Las Barrancas, Cow
	RemoveBuildingForPlayer(playerid,  955,  -253.7422,  2597.9531,   62.2422, 0.1); // Las Payasadas, Place
	RemoveBuildingForPlayer(playerid,  955,   -14.7031,  1175.3594,   18.9531, 0.1); // Fort Carson, Cow
	RemoveBuildingForPlayer(playerid,  955,   201.0156,  -107.6172,    0.8984, 0.1); // Blueberry
	RemoveBuildingForPlayer(playerid, 1775,   373.8281,  -178.1406, 1000.7344, 0.1); // Int 17, Ring Donut
	RemoveBuildingForPlayer(playerid, 1775,   501.8281,    -1.4297, 1000.7344, 0.1); // Int 17, Club Alhambra
	RemoveBuildingForPlayer(playerid, 1775,   495.9688,   -24.3203, 1000.7344, 0.1); // Int 17, Club Alhambra (Exit)
	RemoveBuildingForPlayer(playerid,  955,  1154.7266, -1460.8906,   15.1563, 0.1); // LS, Market
	RemoveBuildingForPlayer(playerid,  955,  1277.8359,   372.5156,   18.9531, 0.1); // Montgomery, Paper Cuts
	RemoveBuildingForPlayer(playerid,  955,  1520.1484,  1055.2656,   10.0000, 0.1); // LV, LVA Freight Depot
	RemoveBuildingForPlayer(playerid,  955,  1729.7891, -1943.0469,   12.9453, 0.1); // LS, Uniti Station
	RemoveBuildingForPlayer(playerid,  955,  1789.2109, -1369.2656,   15.1641, 0.1); // LS, Downtown
	RemoveBuildingForPlayer(playerid,  955,  1928.7344, -1772.4453,   12.9453, 0.1); // LS, Idlewood
	RemoveBuildingForPlayer(playerid,  955,  2060.1172, -1897.6406,   12.9297, 0.1); // LS, Willowfield
	RemoveBuildingForPlayer(playerid,  955,  2085.7734,  2071.3594,   10.4531, 0.1); // LV, Sexshop
	RemoveBuildingForPlayer(playerid, 1775,  2155.9063,  1606.7734, 1000.0547, 0.1); // Int 1, LV, Caligula Hall
	RemoveBuildingForPlayer(playerid, 1775,  2209.9063,  1607.1953, 1000.0547, 0.1); // Int 1, LV, Caligula Stolovaja
	RemoveBuildingForPlayer(playerid, 1775,  2222.2031,  1606.7734, 1000.0547, 0.1); // Int 1, LV, Caligula Garage
	RemoveBuildingForPlayer(playerid, 1775,  2225.2031, -1153.4219, 1025.9063, 0.1); // Int 15, LS, Jefferson Hotel
	RemoveBuildingForPlayer(playerid,  955,  2319.9922,  2532.8516,   10.2188, 0.1); // LV, Julius Threway North, Pizza
	RemoveBuildingForPlayer(playerid,  955,  2325.9766, -1645.1328,   14.2109, 0.1); // LS, East, Green Bar
	RemoveBuildingForPlayer(playerid,  955,  2352.1797, -1357.1563,   23.7734, 0.1); // LS, East, Liquor
	RemoveBuildingForPlayer(playerid,  955,  2503.1406,  1243.6953,   10.2188, 0.1); // LV, The Camel's Toe
	RemoveBuildingForPlayer(playerid, 1775,  2576.7031, -1284.4297, 1061.0938, 0.1); // Int 2, LS, Crackpalace
	RemoveBuildingForPlayer(playerid, 1775,   -19.0391,   -57.8359, 1003.6328, 0.1); // Int #, 24/7
	RemoveBuildingForPlayer(playerid, 1775,   -16.1172,   -91.6406, 1003.6328, 0.1); // Int #, 24/7
	RemoveBuildingForPlayer(playerid, 1775,   -32.4453,  -186.6953, 1003.6328, 0.1); // Int #, 24/7
	RemoveBuildingForPlayer(playerid, 1775,   -35.7266,  -140.2266, 1003.6328, 0.1); // Int #, 24/7
	RemoveBuildingForPlayer(playerid, 1775,   -15.1016,  -140.2266, 1003.6328, 0.1); // Int #, 24/7
	return false;
}
