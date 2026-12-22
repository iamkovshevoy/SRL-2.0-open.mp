/*
	SRL - core/utils
	Общие функции: диалоги, строки, расстояния, сообщения
*/
#if defined _srl_core_utils_included
	#endinput
#endif
#define _srl_core_utils_included

forward AfkTimer();
//Public 28
forward StopMusic();
forward ClearPlayerAnimation(playerid);

//Public 2
// audit mdialog: shared click feedback that OnDialogResponse used to play for every dialog
stock PlayDialogSound(playerid, response)
{
	if(g_IsLoggedIn[playerid] == true)
	{
		if(response) PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
		else PlayerPlaySound(playerid, 17001, 0.0, 0.0, 0.0);
	}
	return 1;
}

DialogResponse:Message(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	return 1;
}

FormatDuration(number)
{
	new hours = 0, minutes = 0, seconds = 0, string[100];
	hours = floatround(number / 3600);
	minutes = floatround((number / 60) - (hours * 60));
	seconds = floatround(number - ((hours * 3600) + (minutes * 60)));
	if(hours > 0) { format(string, 100, "%i:%02dм:%02dс", hours, minutes, seconds); }
	else { format(string, 100, "%i:%02d", minutes, seconds); }
	return string;
}

public AfkTimer()
{
	foreach(new x : Player) // audit perf: connected players only
	{
		if(g_AfkData[x][E_AFK_CHECKED_TICK] == g_AfkData[x][E_AFK_UPDATE_TICK])
		{
			if(g_AfkData[x][E_AFK_SPAWNED] == true) { g_AfkData[x][E_AFK_ACTIVE] = true; }
		}
		g_AfkData[x][E_AFK_CHECKED_TICK] = g_AfkData[x][E_AFK_UPDATE_TICK];
	}
	return true;
}

/*stock RepairMesto(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid,7.5,2064.2842,-1831.4736,13.5469))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,487.6401,-1739.9479,11.1385))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,1024.8651,-1024.0870,32.1016))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,617.5467,-2.0437,1000.5823))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,615.2847,-124.2390,997.6888))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,-1904.7019,284.5968,41.0469))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,-2425.7822,1022.1392,50.3977))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,-1420.5195,2584.2305,55.8433))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,-99.9417,1117.9048,19.7417))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,1975.2384,2162.5088,11.0703))return true;
	else if(IsPlayerInRangeOfPoint(playerid,7.5,720.0854,-457.8807,16.3359))return true;
	else if(IsPlayerInRangeOfPoint(playerid,20,610.9915,-11.1024,1000.9219))return true;
	else return false;
}*/

stock IsSafeFileName(const name[])
{
	new len = strlen(name);
	if(len < 1 || len > 40) return false;
	for(new i = 0; i < len; i++)
	{
		new symbol = name[i];
		if(!(symbol >= 'a' && symbol <= 'z') && !(symbol >= 'A' && symbol <= 'Z') && !(symbol >= '0' && symbol <= '9') && symbol != '_' && symbol != '-') return false;
	}
	return true;
}

WriteLog(const filename[], const string[])
{
	new year, month,day;
	new hour,minute,second;
	new logPath[100];
	new line[320];
	gettime(hour,minute,second);
	getdate(year, month, day);
	format(logPath,sizeof(logPath),"Files/Logs/%s.log",filename);
	new File:account = fopen(logPath, io_append);
	if(!account) return; // audit bug: scriptfiles/Files/Logs is missing, fputchar on a bad handle raised a runtime error
	format(line,sizeof(line),"[LOG]: %s [%i/%i/%i][%i:%i:%i]\r\n",string,day,month,year,hour,minute,second);
	for (new charIndex=0, textLength = strlen(line); charIndex < textLength; charIndex++)
	{
		fputchar(account, line[charIndex], false);
	}
	fclose(account);
}

//------------------------------------------ Работа с файлами END --------------
stock SplitString(const source[], destination[][], delimiter)
{
	new i, partStart;
	new partIndex;
	new len;
	while(i <= strlen(source)){
		if(source[i]==delimiter || i==strlen(source)){
			len = strmid(destination[partIndex], source, partStart, i, 128);
			destination[partIndex][len] = 0;
			partStart = i+1;
			partIndex++;
		}
		i++;
	}
	return true;
}

stock IsPlayerInPrisonZone(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 50.0, 264.5192, 77.5142, 1001.0391)// лс
		|| IsPlayerInRangeOfPoint(playerid, 40.0, 219.2903, 110.4449, 999.0156) // //сф
		|| IsPlayerInRangeOfPoint(playerid, 40.0, 198.5827, 162.2299, 1003.0300) // //лв
		||IsPlayerInRangeOfPoint(playerid, 60.0, 5508.0195, 1245.3512, 23.1886)){return true;}
	return false;
}

stock IsPlayerInNoDmZone(playerid)
{
	if(IsPlayerInRangeOfPoint(playerid, 40.0, -1968.7635, 117.8891, 27.6875) // //вокзал сф
		|| IsPlayerInRangeOfPoint(playerid, 40.0, 1727.6703, -1629.5129, 20.2137) // //отель
		|| IsPlayerInRangeOfPoint(playerid, 40.0, 2397.0969, -1635.5596, 858.9211) // //Больница
		||IsPlayerInRangeOfPoint(playerid, 20.0, 1774.6963, -1303.9036, 120.2586) // //cтудия
		||IsPlayerInRangeOfPoint(playerid, 20.0, 1079.9117, -3562.1565, 1439.4207) // //МЧС СФ
		||IsPlayerInRangeOfPoint(playerid, 20.0, 1170.1366, 1354.4613, 10.9219) // /военкомат
		||IsPlayerInRangeOfPoint(playerid, 20.0, 2317.1843, -1642.5031, -96.0260) // spzal
		||IsPlayerInRangeOfPoint(playerid, 70.0, 1955.4968, 1019.8976, 992.4688) // casino
	//-------------
		||IsPlayerInRangeOfPoint(playerid, 30.0, 1185.9353, -1324.4043, 13.5592) // у больницы
		||IsPlayerInRangeOfPoint(playerid, 30.0, 768.7019, -36.7051, 1000.6865) // антидм в зале сф
		||IsPlayerInRangeOfPoint(playerid, 20.0, 219.3920, 113.1877, 999.0156) // антидм в тюрьме SFPD
		||IsPlayerInRangeOfPoint(playerid, 20.0, 198.1325, 159.5397, 1003.0234) // антидм в тюрьме LVPD
		||IsPlayerInRangeOfPoint(playerid, 30.0, 366.5458, 173.7046, 1008.3828) // антидм в мэрии
		||IsPlayerInRangeOfPoint(playerid, 30.0, 307.6095, -135.5201, 999.6016) // в здание Пэинта
		||IsPlayerInRangeOfPoint(playerid, 30.0, 1001.6965, 1002.4363, 1999.7999) // студия NEWS
		||IsPlayerInRangeOfPoint(playerid, 30.0, 1416.2052, -1702.8870, 13.5395) // antidm возле банка
		||IsPlayerInRangeOfPoint(playerid, 15.0, 2311.4485, -8.9980, 26.7422) // антидм в банке
	//	||IsPlayerInRangeOfPoint(playerid, 30.0, -2044.0466, 466.8999, 35.1719) // новости
		||IsPlayerInRangeOfPoint(playerid, 50.0, 2189.1860, -2265.6208, 13.5018) // Работа грузчка
		||IsPlayerInRangeOfPoint(playerid, 30.0, 264.2419, 77.8722, 1001.0391) // в тюрьме
		||IsPlayerInRangeOfPoint(playerid, 40.0, 829.0444, 5.0235, 1004.1870)
		||IsPlayerInRangeOfPoint(playerid, 40.0, -1819.8044, -1647.8030, 21.7500)// На шахте
		||IsPlayerInRangeOfPoint(playerid, 40.0, 2220.6558, -1149.8075, 1025.7969) // антидм нубореспа внутри
		||IsPlayerInRangeOfPoint(playerid, 50.0, 1480.9207, -1747.6909, 15.3086)// антидм
		|IsPlayerInRangeOfPoint(playerid, 50.0, -2047.5869, -88.4401, 35.1641)//у автошколы
		||IsPlayerInRangeOfPoint(playerid, 10.0, -2031.7778, -117.3789, 1035.1719)){return true;}
	return false;
}

//--------------------------------- СТОКИ END ----------------------------------
//--------------------------------- ФУНКЦИИ СЕРВЕРА ----------------------------
stock GetMiniMapCoords(Float:x,Float:y,&Float:mapX,&Float:mapY,&Float:mapZ)
{
	mapX = x/2000;
	mapZ = y/2000;
	mapY = POS_Y;
	mapX+=POS_X;
	mapZ+=POS_Z;
}

stock GetClosestPlayer(playerid)
{
	new Float:x, Float:y, Float:z, Float:distance, Float:nearestDistance = 99999.99, closestId = -1;
	if(!GetPlayerPos(playerid, x, y, z)) return -1;
	foreach (new i : Player)
	{
		if(i == playerid) continue;
		distance = GetPlayerDistanceFromPoint(i, x, y, z);
		if(distance < nearestDistance)
		{
			nearestDistance = distance;
			closestId = i;
		}
	}
	return closestId;
}

stock PlayMusicForPlayer(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		SetTimer("StopMusic",5000,false); // audit perf: was a repeating timer created on every call and never killed
		PlayerPlaySound(playerid, 1068, 0.0, 0.0, 0.0);
	}
	return true;
}

public StopMusic()
{
	foreach (new i : Player)
	{
		PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);
	}
	return true;
}

stock SendProximityMessage(Float:radius, playerid, const string[],color1,color2,color3,color4,color5)
{
	if(!IsPlayerConnected(playerid)) return true;
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && g_SpectateID[playerid] != INVALID_PLAYER_ID) return true;
	new Float:x, Float:y, Float:z, Float:posX, Float:posY, Float:posZ, Float:distance;
	new world = GetPlayerVirtualWorld(playerid);
	GetPlayerPos(playerid, x, y, z);
	foreach (new i : Player)
	{
		if(g_AdminHearsAll[i]) { SendClientMessage(i, color1, string); continue; }
		if(GetPlayerVirtualWorld(i) != world) continue;
		GetPlayerPos(i, posX, posY, posZ);
		distance = floatabs(x - posX);
		if(floatabs(y - posY) > distance) distance = floatabs(y - posY);
		if(floatabs(z - posZ) > distance) distance = floatabs(z - posZ);
		if(distance >= radius) continue;
		if(distance < radius/16) SendClientMessage(i, color1, string); // чем дальше, тем бледнее
		else if(distance < radius/8) SendClientMessage(i, color2, string);
		else if(distance < radius/4) SendClientMessage(i, color3, string);
		else if(distance < radius/2) SendClientMessage(i, color4, string);
		else SendClientMessage(i, color5, string);
	}
	return true;
}

stock IsPlayerPlayingAnimation(playerid, const animation[])
{
	if(!GetPlayerAnimationIndex(playerid)) return false;
	else
	{
		new animLib[32], animName[32];
		GetAnimationName(GetPlayerAnimationIndex(playerid), animLib, sizeof(animLib), animName, sizeof(animName));
		if(!strcmp(animName, animation, true)) return true;
	}
	return false;
}

// audit pawn.cmd: strtok removed, commands parse params via sscanf

stock IsPlayerNearPlayer(Float:radius, playerid, targetid)
{
	new Float:x, Float:y, Float:z;
	if(!GetPlayerPos(targetid, x, y, z)) return false;
	return IsPlayerInRangeOfPoint(playerid, radius, x, y, z);
}

stock GivePlayerLawfulness(playerid, amount)
{
	g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] += amount;
	if(g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] <= -100) {g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] =-100;}
	if(g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] > 100) { g_PlayerInfo[playerid][E_PLAYER_LAWFULNESS] = 100;} // audit bug: the hunger was set instead
	return true;
}

stock GivePlayerSatiety(playerid, amount)
{
	UpdateSatietyBar(playerid); // audit progress2
	g_PlayerInfo[playerid][E_PLAYER_HUNGER] += amount;
	if(g_PlayerInfo[playerid][E_PLAYER_HUNGER] > 100) { g_PlayerInfo[playerid][E_PLAYER_HUNGER] = 100;}
	SendClientMessage(playerid, CBLUEE, "Уровень голода: {FFFFFF}%i из 100",g_PlayerInfo[playerid][E_PLAYER_HUNGER]);
	return true;
}

// Изменение денег под счётчиком на экране. Счётчик занимает первую строку стиля, поэтому ~n~
stock ShowMoneyChange(playerid, amount)
{
	if(amount < 0) return GameTextForPlayer(playerid, "~n~~r~-$%i", 3000, GAME_TEXT_MONEY, -amount);
	if(amount > 0) return GameTextForPlayer(playerid, "~n~~g~+$%i", 3000, GAME_TEXT_MONEY, amount);
	return true;
}

stock GivePlayerMoneyAC(playerid, amount)
{
	g_PlayerInfo[playerid][E_PLAYER_CASH] += amount;
	ShowMoneyChange(playerid, amount);
	return true;
}

stock IsPlayerInSquare(playerid,Float:minX,Float:minY,Float:maxX,Float:maxY)
{
	new Float:posX,Float:posY,Float:posZ;
	GetPlayerPos(playerid, posX, posY, posZ);
	if((posX <= maxX && posX >= minX) && (posY <= maxY && posY >= minY)) return true;
	return false;
}

stock IsCaptureFaction(faction)
{
	for(new i =0;i<sizeof(g_CaptureFactions);i++)
	{
		if(faction == g_CaptureFactions[i]) return true;
	}
	return false;
}

stock GetXYBehindPlayer(const playerid, &Float:x, &Float:y, const Float:distance)
{
	new Float:angle; GetPlayerPos(playerid, x, y, angle); GetPlayerFacingAngle(playerid, angle);
	if (IsPlayerInAnyVehicle(playerid))
	{
		new vehicleId=GetPlayerVehicleID(playerid);
		if (vehicleId > 0 && vehicleId <= MAX_VEHICLES)
		{
			GetVehicleZAngle(vehicleId, angle);
		}
	}
	x -= (distance * floatsin(-angle, degrees)); y -= (distance * floatcos(-angle, degrees));
}

public ClearPlayerAnimation(playerid) return ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,SYNC_ALL);
