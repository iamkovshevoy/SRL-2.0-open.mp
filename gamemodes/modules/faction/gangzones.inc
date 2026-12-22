/*
	SRL - faction/gangzones
	Территории банд: захват
*/
#if defined _srl_faction_gangzones_included
	#endinput
#endif
#define _srl_faction_gangzones_included

// ----- данные модуля -----
/* Выборы */
new g_WarAttackerCount,g_WarDefenderCount;
new bool:g_GangWarActive = false;
new g_FlashingZone[20];
new bool:g_IsCapturingZone[19] = false;

new Float:g_DefaultGangZones[86][4] = {
	{1755.295166, -2176.507812, 1885.295166, -2036.507812},
	{1885.295166, -2176.507812, 2015.295166, -2036.507812},
	{2015.295166, -2176.507812, 2145.295166, -2036.507812},
	{2145.295166, -2176.507812, 2275.295166, -2036.507812},
	{2275.295166, -2176.507812, 2405.295166, -2036.507812},
	{2405.295166, -2176.507812, 2535.295166, -2036.507812},
	{2535.295166, -2176.507812, 2665.295166, -2036.507812},
	{2665.295166, -2176.507812, 2795.295166, -2036.507812},
	{2795.295166, -2176.507812, 2925.295166, -2036.507812},
	{1625.295166, -2036.507812, 1755.295166, -1896.507812},
	{1755.295166, -2036.507812, 1885.295166, -1896.507812},
	{1885.295166, -2036.507812, 2015.295166, -1896.507812},
	{2015.295166, -2036.507812, 2145.295166, -1896.507812},
	{2145.295166, -2036.507812, 2275.295166, -1896.507812},
	{2275.295166, -2036.507812, 2405.295166, -1896.507812},
	{2405.295166, -2036.507812, 2535.295166, -1896.507812},
	{2535.295166, -2036.507812, 2665.295166, -1896.507812},
	{2665.295166, -2036.507812, 2795.295166, -1896.507812},
	{2795.295166, -2036.507812, 2925.295166, -1896.507812},
	{1625.295166, -1896.507812, 1755.295166, -1756.507812},
	{1755.295166, -1896.507812, 1885.295166, -1756.507812},
	{1885.295166, -1896.507812, 2015.295166, -1756.507812},
	{2015.295166, -1896.507812, 2145.295166, -1756.507812},
	{2275.295166, -1896.507812, 2405.295166, -1756.507812},
	{2405.295166, -1896.507812, 2535.295166, -1756.507812},
	{2535.295166, -1896.507812, 2665.295166, -1756.507812},
	{2665.295166, -1896.507812, 2795.295166, -1756.507812},
	{2795.295166, -1896.507812, 2925.295166, -1756.507812},
	{1625.295166, -1756.507812, 1755.295166, -1616.507812},
	{1755.295166, -1756.507812, 1885.295166, -1616.507812},
	{1885.295166, -1756.507812, 2015.295166, -1616.507812},
	{2015.295166, -1756.507812, 2145.295166, -1616.507812},
	{2145.295166, -1756.507812, 2275.295166, -1616.507812},
	{2275.295166, -1756.507812, 2405.295166, -1616.507812},
	{2535.295166, -1756.507812, 2665.295166, -1616.507812},
	{2665.295166, -1756.507812, 2795.295166, -1616.507812},
	{2795.295166, -1756.507812, 2925.295166, -1616.507812},
	{1625.295166, -1616.507812, 1755.295166, -1476.507812},
	{1755.295166, -1616.507812, 1885.295166, -1476.507812},
	{1885.295166, -1616.507812, 2015.295166, -1476.507812},
	{2015.295166, -1616.507812, 2145.295166, -1476.507812},
	{2145.295166, -1616.507812, 2275.295166, -1476.507812},
	{2275.295166, -1616.507812, 2405.295166, -1476.507812},
	{2405.295166, -1616.507812, 2535.295166, -1476.507812},
	{2535.295166, -1616.507812, 2665.295166, -1476.507812},
	{2665.295166, -1616.507812, 2795.295166, -1476.507812},
	{2795.295166, -1616.507812, 2925.295166, -1476.507812},
	{1625.295166, -1476.507812, 1755.295166, -1336.507812},
	{1755.295166, -1476.507812, 1885.295166, -1336.507812},
	{1885.295166, -1476.507812, 2015.295166, -1336.507812},
	{2015.295166, -1476.507812, 2145.295166, -1336.507812},
	{2145.295166, -1476.507812, 2275.295166, -1336.507812},
	{2275.295166, -1476.507812, 2405.295166, -1336.507812},
	{2405.295166, -1476.507812, 2535.295166, -1336.507812},
	{2535.295166, -1476.507812, 2665.295166, -1336.507812},
	{2665.295166, -1476.507812, 2795.295166, -1336.507812},
	{2795.295166, -1476.507812, 2925.295166, -1336.507812},
	{1625.295166, -1336.507812, 1755.295166, -1196.507812},
	{1755.295166, -1336.507812, 1885.295166, -1196.507812},
	{1885.295166, -1336.507812, 2015.295166, -1196.507812},
	{2015.295166, -1336.507812, 2145.295166, -1196.507812},
	{2145.295166, -1336.507812, 2275.295166, -1196.507812},
	{2275.295166, -1336.507812, 2405.295166, -1196.507812},
	{2405.295166, -1336.507812, 2535.295166, -1196.507812},
	{2535.295166, -1336.507812, 2665.295166, -1196.507812},
	{2665.295166, -1336.507812, 2795.295166, -1196.507812},
	{2795.295166, -1336.507812, 2925.295166, -1196.507812},
	{1625.295166, -1196.507812, 1755.295166, -1056.507812},
	{1755.295166, -1196.507812, 1885.295166, -1056.507812},
	{1885.295166, -1196.507812, 2015.295166, -1056.507812},
	{2145.295166, -1196.507812, 2275.295166, -1056.507812},
	{2275.295166, -1196.507812, 2405.295166, -1056.507812},
	{2405.295166, -1196.507812, 2535.295166, -1056.507812},
	{2535.295166, -1196.507812, 2665.295166, -1056.507812},
	{2665.295166, -1196.507812, 2795.295166, -1056.507812},
	{2795.295166, -1196.507812, 2925.295166, -1056.507812},
	{1625.295166, -1056.507812, 1755.295166, -916.507812},
	{1755.295166, -1056.507812, 1885.295166, -916.507812},
	{1885.295166, -1056.507812, 2015.295166, -916.507812},
	{2015.295166, -1056.507812, 2145.295166, -916.507812},
	{2275.295166, -1056.507812, 2405.295166, -916.507812},
	{2405.295166, -1056.507812, 2535.295166, -916.507812},
	{2535.295166, -1056.507812, 2665.295166, -916.507812},
	{2665.295166, -1056.507812, 2795.295166, -916.507812},
	{2795.295166, -1056.507812, 2925.295166, -916.507812},
	{2795.295166, -916.507812, 2925.295166, -776.507812}
};
//--------------
new g_CaptureZone = NO_ZONE; // the zone of the current war, only one war goes at a time
new g_ZoneIncomeTime;
new g_ZoneWarTime; // seconds left before the zone can be won

//Public 21
forward CaptureTimer();
//Public 48
forward GangZoneTimer();

public CaptureTimer()
{
	new string[300];
	new text[50],text2[50];
	new b = g_CaptureZone;
	if(b == NO_ZONE || g_ZoneWarTime <= 0) return true;
	GangZoneFlashForAll(g_FlashingZone[g_GangZoneInfo[b][E_GANGZONE_ATTACKER]],CREDD);
	g_ZoneWarTime --;
	switch(g_GangZoneInfo[b][E_GANGZONE_ATTACKER])
	{
		case 12: text = "Ballas";
		case 13: text = "Vagos";
		case 15: text = "Grove";
		case 17: text = "Aztecas";
		case 18: text = "Rifa";
	}
	switch(g_GangZoneInfo[b][E_GANGZONE_OWNER])
	{
		case 12: text2 = "Ballas";
		case 13: text2 = "Vagos";
		case 15: text2 = "Grove";
		case 17: text2 = "Aztecas";
		case 18: text2 = "Rifa";
	}
	if(g_ZoneWarTime >=1)
	{
		format(string,sizeof(string),"{FF2424}Война за территорию:\n{FFFFFF}%s (%i) против %s (%i)\n{18F21C}До конца войны:\n{FFFFFF}%s",text,g_WarDefenderCount,text2,g_WarAttackerCount,FormatDuration(g_ZoneWarTime));
		Update3DText(g_MiscLabels[85], 0x008080FF, string);
	}
	if(g_ZoneWarTime == 300)
	{
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_OWNER],TEAM_GROVE_COLOR,"Внимание! Территория будет мигать 5 минут. Победит банда, которая останется последней");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_OWNER],-1,"Территория будет мигать до тех пор, пока на ней не останется одна банда");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_ATTACKER],TEAM_GROVE_COLOR,"Внимание! Территория будет мигать 5 минут. Победит банда, которая останется последней");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_ATTACKER],-1,"Территория будет мигать до тех пор, пока на ней не останется одна банда");
	}
	if(g_ZoneWarTime == 120)
	{
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_OWNER],TEAM_GROVE_COLOR,"Внимание! Территория будет мигать 2 минуты. Победит банда, которая останется последней");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_OWNER],-1,"Территория будет мигать до тех пор, пока на ней не останется одна банда");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_ATTACKER],TEAM_GROVE_COLOR,"Внимание! Территория будет мигать 2 минуты. Победит банда, которая останется последней");
		SendFactionMessage(g_GangZoneInfo[b][E_GANGZONE_ATTACKER],-1,"Территория будет мигать до тех пор, пока на ней не останется одна банда");
	}
	return true;
}

stock SaveGangZones() // audit mysql
{
	for(new i = 1; i < sizeof(g_GangZoneInfo); i++)
	{
		new query[256];
		mysql_format(g_SqlHandle, query, sizeof(query), "REPLACE INTO `gangzones` (`idx`,`x1`,`y1`,`x2`,`y2`,`owner`) VALUES (%i,%f,%f,%f,%f,%i)", i,
			g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1], g_GangZoneInfo[i][E_GANGZONE_COORDS][2], g_GangZoneInfo[i][E_GANGZONE_COORDS][3], g_GangZoneInfo[i][E_GANGZONE_OWNER]);
		mysql_tquery(g_SqlHandle, query);
	}
}

CMD:capture(playerid, const params[]) // audit pawn.cmd
{
	new string[256];
	if(GetPlayerVirtualWorld(playerid) !=0) return true;
	if(!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,"Вы не можете захватить территорию");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return SendClientMessage(playerid,CGRADD, MSG_BAD_RANK);
	if(IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в машине.");
	if(g_IsCapturingZone[g_PlayerInfo[playerid][E_PLAYER_FACTION]] == true) return SendClientMessage(playerid,CGRADD,"В данный момент вы уже воюете.");
	if(g_GangWarActive !=false) return SendClientMessage(playerid,CGRADD,"В данный момент уже идёт война.");
	g_CommandFloodDelay[playerid] = gettime() + 3;
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]) && g_GangZoneInfo[i][E_GANGZONE_OWNER] != g_PlayerInfo[playerid][E_PLAYER_FACTION] && i != g_CaptureZone)
		{
			if(g_CaptureBlocked[g_PlayerInfo[playerid][E_PLAYER_FACTION]] == true) return SendClientMessage(playerid,CGRADD,"Нельзя начать войну в этом часу");
			if(g_CaptureBlocked[g_GangZoneInfo[i][E_GANGZONE_OWNER]] == true) return SendClientMessage(playerid,CGRADD,"Данная банда уже воевала в этом часу.");
			if(g_IsCapturingZone[g_GangZoneInfo[i][E_GANGZONE_OWNER]] == true) return SendClientMessage(playerid,CGRADD,"В данный момент банда уже воюет.");
			format(string,sizeof(string),"%s спровоцировал войну за территорию против банды %s",PLAYER_NAME(playerid),GetGangName(g_GangZoneInfo[i][E_GANGZONE_OWNER]));
			SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION],GetGangZoneColor(i),string);
			g_WarAttackerCount = 0;
			g_WarDefenderCount = 0;
			foreach (new s : Player)
			{
				if(g_PlayerInfo[s][E_PLAYER_FACTION] == g_GangZoneInfo[i][E_GANGZONE_OWNER]) g_WarAttackerCount++;
				if(g_PlayerInfo[s][E_PLAYER_FACTION] == g_PlayerInfo[playerid][E_PLAYER_FACTION]) g_WarDefenderCount++;
			}
			format(string,sizeof(string),"Внимание! На вашу территорию напала банда %s из %i человек(a)",GetGangName(g_PlayerInfo[playerid][E_PLAYER_FACTION]),g_WarAttackerCount);
			SendFactionMessage(g_GangZoneInfo[i][E_GANGZONE_OWNER],GetGangZoneColor(g_PlayerInfo[playerid][E_PLAYER_FACTION]),string);
			SendFactionMessage(g_GangZoneInfo[i][E_GANGZONE_OWNER],-1,"Территория будет мигать 10 минут. Победит банда, которая останется последней");
			SendFactionMessage(g_GangZoneInfo[i][E_GANGZONE_OWNER],-1,"Территория будет мигать до тех пор, пока на ней не останется 1 банда");
			GangZoneFlashForAll(g_GangZoneInfo[i][E_GANGZONE_ID],CREDD);
			g_FlashingZone[g_PlayerInfo[playerid][E_PLAYER_FACTION]] = g_GangZoneInfo[i][E_GANGZONE_ID];
			new Float:playerPos[3];
			GetPlayerPos(playerid,playerPos[0],playerPos[1],playerPos[2]);
			format(string,sizeof(string),"{FF2424}Война за территорию:\n{FFFFFF}%s (%i) против %s (%i)\n{18F21C}До конца войны:\n{FFFFFF}%s",GetGangName(g_GangZoneInfo[i][E_GANGZONE_OWNER]),g_WarDefenderCount,GetGangName(g_PlayerInfo[playerid][E_PLAYER_FACTION]),g_WarAttackerCount,FormatDuration(g_ZoneWarTime));
			g_MiscLabels[85] = Create3DText(string,CYELLOW, playerPos[0],playerPos[1], playerPos[2]+15,200.0,0,false);
			g_ZoneWarTime = 600;
			g_GangZoneInfo[i][E_GANGZONE_ATTACKER] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
			g_ZoneIncomeTime = 600;
			g_CaptureZone = i;
			g_IsCapturingZone[g_PlayerInfo[playerid][E_PLAYER_FACTION]] = true;
			g_CaptureBlocked[g_PlayerInfo[playerid][E_PLAYER_FACTION]] = true;
			g_CaptureBlocked[g_GangZoneInfo[i][E_GANGZONE_OWNER]] = true;
			g_IsCapturingZone[g_GangZoneInfo[i][E_GANGZONE_OWNER]] = true;
			KillTimer(g_CaptureTimer);
			g_CaptureTimer = SetTimer("CaptureTimer",1000,true);
			g_GangWarActive = true;
			g_GangZoneTimer = SetTimer("GangZoneTimer",5000,true);
			break;
		}
	}
	return 1;
}

CMD:sellzone(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if (!IsPlayerInGang(playerid)) return SendClientMessage(playerid,CGRADD,MSG_NOT_IN_GANG);
	if(g_PlayerInfo[playerid][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, MSG_IN_JAIL);
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]))
		{
			if(g_PlayerInfo[playerid][E_PLAYER_LEADER] != g_GangZoneInfo[i][E_GANGZONE_OWNER]) return 	SendClientMessage(playerid, CGRADD, "Вы не на своей зоне.");
			new amount;
			if(sscanf(params, "uI(0)", targetId, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /sellzoneID [ID] [Цена]");
			if(amount < 1000 || amount > 50000) { SendClientMessage(playerid, CGRADD, "Цена должна быть: от 1000 до 50000."); return true; }
			if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
			if(!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
			if (!IsPlayerInGang(targetId)) return SendClientMessage(playerid,CGRADD,"Данный игрок не состоит в банде.");
			if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
			SendClientMessage(playerid, CBLUEE, "Вы предложили %s купить территорию за $%i",PLAYER_NAME(targetId),amount);
			SendClientMessage(targetId, CBLUEE, "%s предлагает Вам купить территорию за $%i . Чтобы купить введите: {FFFFFF}/use zone",PLAYER_NAME(playerid),amount);
			g_ZoneOffer[targetId] = playerid;
			g_ZoneSellerGang[targetId] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
			g_ZoneOfferPrice[targetId] = amount;
			format(string, sizeof(string), "%s предлагает %s купить территорию",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
			SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
		}
	}
	return true;
}

CMD:setgz(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 7) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	new faction;
	sscanf(params, "I(0)", faction);
	if(!IsCaptureFaction(faction)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /setgz [банда]");
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		if(IsPlayerInSquare(playerid,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]))
		{
			g_GangZoneInfo[i][E_GANGZONE_OWNER] = faction;
			GangZoneStopFlashForAll(g_GangZoneInfo[i][E_GANGZONE_ID]);
			GangZoneHideForAll(g_GangZoneInfo[i][E_GANGZONE_ID]);
			GangZoneShowForAll(g_GangZoneInfo[i][E_GANGZONE_ID],GetGangZoneColor(i));
			SaveGangZones();
			SendClientMessage(playerid,-1, "Зоны ID: %i",g_GangZoneInfo[i][E_GANGZONE_ID]);
			return true;
		}
	}
	return true;
}

public GangZoneTimer()
{
	new string[144];
	new i = g_CaptureZone;
	if(i == NO_ZONE || g_ZoneWarTime != 0) return true;
	new playerCount[MAX_FACTIONS];
	g_ZoneIncomeTime -=5;
	if(g_ZoneIncomeTime <=0)
	{
		SendGangMessage(0xB30000AA,"Внимание! Время на захват территории вышло.");
		Delete3DText(g_MiscLabels[85]);
		g_CaptureZone = NO_ZONE;
		KillTimer(g_CaptureTimer); // a tie: nobody stopped these timers and the next war ran twice as fast
		KillTimer(g_GangZoneTimer);
		g_GangWarActive = false;
		GangZoneStopFlashForAll(g_GangZoneInfo[i][E_GANGZONE_ID]);
		SaveGangZones();
		g_IsCapturingZone[15] = false;
		g_IsCapturingZone[12] = false;
		g_IsCapturingZone[13] = false;
		g_IsCapturingZone[17] = false;
		g_IsCapturingZone[18] = false;
	}
	foreach(new x : Player)
	{
		if(IsPlayerInSquare(x,g_GangZoneInfo[i][E_GANGZONE_COORDS][0], g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3])&&IsPlayerInGang(x))
		{
			if(GetPlayerVirtualWorld(x) == 0)
			{
				new faction;
				if(g_PlayerInfo[x][E_PLAYER_LEADER] !=0) {faction = g_PlayerInfo[x][E_PLAYER_LEADER];}
				else { faction = g_PlayerInfo[x][E_PLAYER_FACTION];}
				playerCount[faction] ++;
			}
		}
	}
	new activeZones;
	for(new x =0;x<MAX_FACTIONS;x++)
	{
		if(playerCount[x] > 0 && IsCaptureFaction(x)) activeZones ++;
	}
	if(activeZones == 1)
	{
		for(new x =0;x<MAX_FACTIONS;x++)
		{
			if(playerCount[x] > 0)
			{
				new zoneColor,zoneId;
				zoneColor = x;
				zoneId = i;
				if(g_GangZoneInfo[i][E_GANGZONE_OWNER] == x)
				{
					format(string,sizeof(string),"Внимание! Банда %s отстояла свою территорию",GetGangName(zoneColor));
					Delete3DText(g_MiscLabels[85]);
					SendGangMessage(GetGangZoneColor(x),string);
					GangZoneStopFlashForAll(g_GangZoneInfo[zoneId][E_GANGZONE_ID]);
					g_IsCapturingZone[15] = false;
					g_IsCapturingZone[12] = false;
					g_IsCapturingZone[13] = false;
					g_IsCapturingZone[17] = false;
					g_IsCapturingZone[18] = false;
					g_CaptureZone = NO_ZONE;
					g_GangWarActive = false;
					KillTimer(g_CaptureTimer);
					KillTimer(g_GangZoneTimer);
				}
				else
				{
					g_CaptureZone = NO_ZONE;
					Delete3DText(g_MiscLabels[85]);
					g_GangZoneInfo[zoneId][E_GANGZONE_ATTACKER] = 0;
					g_GangZoneInfo[zoneId][E_GANGZONE_OWNER] = zoneColor;
					GangZoneStopFlashForAll(g_GangZoneInfo[zoneId][E_GANGZONE_ID]);
					GangZoneHideForAll(g_GangZoneInfo[zoneId][E_GANGZONE_ID]);
					GangZoneShowForAll(g_GangZoneInfo[zoneId][E_GANGZONE_ID],GetGangZoneColor(zoneId));
					format(string,sizeof(string),"Внимание! Банда %s выигрывает войну за территорию",GetGangName(zoneColor));
					SendGangMessage(GetGangZoneColor(zoneColor),string);
				}
				SaveGangZones();
				g_GangWarActive = false;
				KillTimer(g_CaptureTimer);
				KillTimer(g_GangZoneTimer);
				g_IsCapturingZone[15] = false;
				g_IsCapturingZone[12] = false;
				g_IsCapturingZone[13] = false;
				g_IsCapturingZone[17] = false;
				g_IsCapturingZone[18] = false;
				break;
			}
		}
	}
	return true;
}

stock LoadGangZones()
{
	g_BikerZone[0] = GangZoneCreate(-355.925811, 1258.665893, -259.925811, 1346.665893);
	g_BikerZone[1] = GangZoneCreate(-131.885192, 1321.168823, -43.885185, 1417.168823);
	g_ArmyLvZone = GangZoneCreate(-49.979476, 1695.982177, 414.020507, 2175.982177);
	g_ArmySfZone = GangZoneCreate(-1523.021118, 275.312866, -1211.021118, 539.312866);
	g_GroveZone = GangZoneCreate(2405.295166, -1756.506958, 2535.295166, -1616.507202);
	g_BallasZone = GangZoneCreate(2015.295166,-1196.506958,2145.295166,-1056.507202);
	g_AztecasZone = GangZoneCreate(1625.295166,-2176.507080,1755.295043,-2036.507202);
	g_VagosZone = GangZoneCreate(2145.295166, -1056.507812, 2275.295166, -916.507812);
	g_RifaZone = GangZoneCreate(2145.295166,-1896.506958,2275.295166,-1756.507202);
	new time = GetTickCount();
	new query[160], rows, zoneOwner, zoneCount = 0;
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		zoneCount++;
		mysql_format(g_SqlHandle, query, sizeof(query), "SELECT `x1`,`y1`,`x2`,`y2`,`owner` FROM `gangzones` WHERE `idx` = %i", i);
		new Cache:zoneCache = mysql_query(g_SqlHandle, query);
		cache_get_row_count(rows);
		zoneOwner = 0;
		if(rows < 1)
		{
			g_GangZoneInfo[i][E_GANGZONE_COORDS][0] = g_DefaultGangZones[i][0];
			g_GangZoneInfo[i][E_GANGZONE_COORDS][1] = g_DefaultGangZones[i][1];
			g_GangZoneInfo[i][E_GANGZONE_COORDS][2] = g_DefaultGangZones[i][2];
			g_GangZoneInfo[i][E_GANGZONE_COORDS][3] = g_DefaultGangZones[i][3];
		}
		else
		{
			cache_get_value_name_float(0, "x1", g_GangZoneInfo[i][E_GANGZONE_COORDS][0]);
			cache_get_value_name_float(0, "y1", g_GangZoneInfo[i][E_GANGZONE_COORDS][1]);
			cache_get_value_name_float(0, "x2", g_GangZoneInfo[i][E_GANGZONE_COORDS][2]);
			cache_get_value_name_float(0, "y2", g_GangZoneInfo[i][E_GANGZONE_COORDS][3]);
			cache_get_value_name_int(0, "owner", zoneOwner);
		}
		cache_delete(zoneCache);
		g_GangZoneInfo[i][E_GANGZONE_OWNER] = zoneOwner;
		if(g_GangZoneInfo[i][E_GANGZONE_OWNER] == 0) g_GangZoneInfo[i][E_GANGZONE_OWNER] = g_CaptureFactions[random(sizeof(g_CaptureFactions))];
		g_GangZoneInfo[i][E_GANGZONE_ID] = GangZoneCreate(g_GangZoneInfo[i][E_GANGZONE_COORDS][0],g_GangZoneInfo[i][E_GANGZONE_COORDS][1],g_GangZoneInfo[i][E_GANGZONE_COORDS][2],g_GangZoneInfo[i][E_GANGZONE_COORDS][3]);
	}
	printf("- %i GangZone загружено за %i (ms)",zoneCount,GetTickCount() - time);
}

stock IsPlayerInGangTerritory(playerid)
{
	if(IsPlayerInSquare(playerid,2405.295166, -1756.506958, 2535.295166, -1616.507202)
		|| IsPlayerInSquare(playerid,2015.295166,-1196.506958,2145.295166,-1056.507202)
		|| IsPlayerInSquare(playerid,1625.295166,-2176.507080,1755.295043,-2036.507202)
		|| IsPlayerInSquare(playerid,2145.295166, -1056.507812, 2275.295166, -916.507812)
		|| IsPlayerInSquare(playerid,2145.295166,-1896.506958,2275.295166,-1756.507202)
		|| IsPlayerInRangeOfPoint(playerid, 30.0, -69.0254, 1361.1454, 1080.2109)
		|| IsPlayerInRangeOfPoint(playerid, 30.0, 301.5627, 303.5082, 999.1484)
		|| IsPlayerInRangeOfPoint(playerid, 30.0, 2496.0125, -1708.4578, 1014.7422)
		|| IsPlayerInRangeOfPoint(playerid, 30.0, -50.4165, 1400.4911, 1084.4297)
		|| IsPlayerInRangeOfPoint(playerid, 30.0, 2807.7693, -1167.2642, 1025.5703))
	{return true;}
	return false;
}

stock GetGangZoneColor(zoneId)
{
	new zoneColor;
	switch(g_GangZoneInfo[zoneId][E_GANGZONE_OWNER])
	{
		case 12: zoneColor =0xC044C7AA;
		case 13: zoneColor = 0xB9B900AA;
		case 15: zoneColor =0x009F00AA;
		case 17: zoneColor =0x02B9AFAA;
		case 18: zoneColor = 0x0076AEAA;
		default: zoneColor = 0xFEFEFEFF;
	}
	return zoneColor;
}

