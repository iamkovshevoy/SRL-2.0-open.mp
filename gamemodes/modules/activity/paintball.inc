/*
	SRL - activity/paintball
	Пейнтбол
*/
#if defined _srl_activity_paintball_included
	#endinput
#endif
#define _srl_activity_paintball_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_PaintballArena;
new g_PaintballStartTime;
new bool:g_PaintballRoundStarted = true;
new bool: g_PaintballActive = false;
new Float:g_PaintballSpawnsFirst[6][3] = {
	{2563.6877,2807.0288,10.8203},
	{2554.0505,2837.7419,10.8203},
	{2585.6748,2848.5283,10.8203},
	{2598.7083,2843.5200,10.8203},
	{2546.7622,2830.9004,14.2559},
	{2575.9900,2839.3103,19.9922}
};
new Float:g_PaintballSpawnsSecond[6][3] = {
	{-973.7027,1077.1874,1344.9927},
	{-968.8734,1098.9012,1345.0068},
	{-970.1556,1019.8835,1345.0763},
	{-1136.8641,1019.9990,1345.7513},
	{-1131.6132,1042.1890,1345.7379},
	{-1135.4269,1099.0701,1345.8190}
};
new g_PaintballResultText[3000] = " ";
new g_PaintballEndTime;
new bool:g_PaintballRunning;
new g_PaintballKills[MAX_PLAYERS];
new g_PaintballDeaths[MAX_PLAYERS];

//------------------------------------- NEW paint ball --------------------
forward PaintballTimer();

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_PaintballGunPickup[1] || pickupid == g_PaintballGunPickup[4] ||  pickupid == g_PaintballGunPickup[7])//шот
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return GivePlayerWeaponAC(playerid, 25, 25);
	}
	else if(pickupid == g_PaintballGunPickup[0])//deagle
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return GivePlayerWeaponAC(playerid, 24, 24);
	}
	else if(pickupid == g_PaintballGunPickup[2] || pickupid == g_PaintballGunPickup[6] ||  pickupid == g_PaintballGunPickup[9])//м4
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return GivePlayerWeaponAC(playerid, 31, 25);
	}
	else if(pickupid == g_PaintballGunPickup[3] || pickupid == g_PaintballGunPickup[5] ||  pickupid == g_PaintballGunPickup[8])//мp5
	{
		if(Iter_Contains(PaintballPlayer, playerid)) return GivePlayerWeaponAC(playerid, 29, 25);
	}
	else if(pickupid == g_PaintballPickup[0]) //пэинт вход в помещение
	{
		if(g_PaintballRoundStarted == true) return SendClientMessage(playerid,CGRADD,"Регистрация закрыта.");
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] <=2 ) return SendClientMessage(playerid,CGRADD,"Участвовать можно с 3-х лет проживания в штате.");
		if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
		{
			SendClientMessage(playerid,CORANGE,"Вы не можете учавствовать с предупреждением.");
			SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
			return true;
		}
		SetPlayerInterior(playerid,7);
		SetPlayerArmedWeapon(playerid, WEAPON:0);
		SetPlayerPosAC(playerid,315.0114,-141.0909,999.6016);
		SetPlayerFacingAngle(playerid,5.9869);
		SetPlayerVirtualWorld(playerid,1);
		if(!Iter_Contains(PaintballPlayer, playerid))
		{
			SendClientMessage(playerid,0x00D900C8, "Подсказка: Для того, чтобы принять участие в пейнтболе, Вам следует зарегистрироваться на матч.");
			SendClientMessage(playerid,0x00D900C8, "Подсказка: Чем больше убийств и меньше смертей, тем больше будет размер приза, который вы получите в конце матча.");
			SendClientMessage(playerid,CLIGHTGREEN, "Подсказка: Цена одного убийства составляет $1000. За каждую свою смерть вы проиграете 500$.");
		}
		return true;
	}
	else if(pickupid == g_PaintballPickup[1])
	{
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,520.7940,-1812.6935,6.5781);
		SetPlayerFacingAngle(playerid,85.5874);
		SetPlayerVirtualWorld(playerid,0);
		if(Iter_Contains(PaintballPlayer, playerid))
		{
			Iter_Remove(PaintballPlayer, playerid);
			g_PaintballPlayerCount -= 1;
		}
		return true;
	}
	else if(pickupid == g_EventRegisterPickup[1])
	{
		if(g_PaintballRoundStarted == true) return SendClientMessage(playerid,CGRADD,"Регистрация закрыта.");
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] <=2 ) return SendClientMessage(playerid,CGRADD,"Участвовать можно с 3-х лет проживания в штате.");
		if(g_PlayerInfo[playerid][E_PLAYER_WARNS] >=1)
		{
			SendClientMessage(playerid,CORANGE,"Вы не можете учавствовать с предупреждением.");
			SendClientMessage(playerid,CORANGE,"Подать заявку на снятие предупреждений можно через главное меню: /menu - Мой аккаунт");
			return true;
		}
		if(Iter_Contains(PaintballPlayer, playerid)) return SendClientMessage(playerid,CGRADD," Вы уже зарегистрированы на матч.");
		g_PaintballPlayerCount += 1;
		g_EventPlaceNumber[playerid] = g_PaintballPlayerCount;
		SendClientMessage(playerid, CBLUEE, "Вы зарегистрировались на матч под номером: %i",g_EventPlaceNumber[playerid]);
		Iter_Add(PaintballPlayer, playerid);
		return true;
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(Iter_Contains(PaintballPlayer, playerid))
	{
		if(g_PaintballArena == 1)
		{
			if(!IsPlayerInRangeOfPoint(playerid, 50.0, 2581.7427, 2825.7510, 10.8203))
			{
				SendClientMessage(playerid,CNEWS,"Вы были дисквалифицированы.");
				Iter_Remove(PaintballPlayer, playerid);
			}
		}
	}
	if(killerid != INVALID_PLAYER_ID && Iter_Contains(PaintballPlayer, killerid) && Iter_Contains(PaintballPlayer, playerid))//пэйит
	{
		SetPlayerHealthAC(killerid, 100.0);
		g_PaintballKills[killerid] ++;
		g_PaintballDeaths[playerid] ++;
		GameTextForPlayer(playerid, "~r~Kills: ~w~%i ~r~Death: ~w~%i", 5000, GAME_TEXT_SUBTITLE, g_PaintballKills[playerid], g_PaintballDeaths[playerid]);
		GameTextForPlayer(killerid, "~g~100HP~n~~r~ Kills: ~w~%i ~r~Death: ~w~%i", 5000, GAME_TEXT_SUBTITLE, g_PaintballKills[killerid], g_PaintballDeaths[killerid]);
	}
	return 1;
}

hook OnSpawnForced(playerid)
{
	if(!g_PaintballRoundStarted || !Iter_Contains(PaintballPlayer, playerid))
	{
		Iter_Remove(PaintballPlayer, playerid);
		return 1;
	}
	ResetPlayerWeaponsAC(playerid);
	SetPlayerHealthAC(playerid, 100.0);
	SetPlayerArmourAC(playerid, 0);
	new randomIndex;
	if(g_PaintballArena == 1)
	{
		randomIndex = random(sizeof(g_PaintballSpawnsFirst));
		SetPlayerPosAC(playerid, g_PaintballSpawnsFirst[randomIndex][0], g_PaintballSpawnsFirst[randomIndex][1], g_PaintballSpawnsFirst[randomIndex][2]);
		SetPlayerInterior(playerid,0);
	}
	else
	{
		randomIndex = random(sizeof(g_PaintballSpawnsSecond));
		SetPlayerPosAC(playerid, g_PaintballSpawnsSecond[randomIndex][0], g_PaintballSpawnsSecond[randomIndex][1], g_PaintballSpawnsSecond[randomIndex][2]);
		SetPlayerInterior(playerid,10);
	}
	SetPlayerVirtualWorld(playerid,0);
	return Y_HOOKS_BREAK_RETURN_0;
}

// Регистрация открывается в 12:40, 14:40 ... 22:40 и 0:40
hook OnSecond(hour, minute, second)
{
	if(minute != 40 || g_PaintballActive) return 1;
	switch(hour) { case 0,12,14,16,18,20,22: {} default: return 1; }
	g_PaintballActive = true;
	g_PaintballStartTime = 300;
	g_PaintballRoundStarted = false;
	g_PaintballTimer = SetTimer("PaintballTimer",1000,true);
	if(random(2) == 1)
	{
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Начало пейнтболa через 5 минут. Место проведения: Заброшенный военный завод K.A.C.C. Регистрация на пляже ЛС");
		g_PaintballArena = 1;
	}
	else
	{
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Начало пейнтболa через 5 минут. Место проведения: RC Battlefield. Регистрация на пляже ЛС");
		g_PaintballArena = 2;
	}
	return 1;
}

public PaintballTimer()
{
	new string[130];
	g_PaintballStartTime -=1;
	if(g_PaintballRunning == true)
	{
		g_PaintballEndTime -=1;
		if(g_PaintballArena == 1)
		{
			format(string,sizeof(string),"{E5FA28}Раунд закончится через:\n{FFFFFF}%s минут(ы)",FormatDuration(g_PaintballEndTime));
			Update3DText(g_MiscLabels[79], 0x008080FF, string);
		}
		else
		{
			format(string,sizeof(string),"{E5FA28}Раунд закончится через:\n{FFFFFF}%s минут(ы)",FormatDuration(g_PaintballEndTime));
			Update3DText(g_MiscLabels[81], 0x008080FF, string);
		}
		if(g_PaintballEndTime == 0)
		{
			Update3DText(g_MiscLabels[78], 0x00D900C8, " ");
			Update3DText(g_MiscLabels[79], 0x79F200AA, " ");
			Update3DText(g_MiscLabels[81], 0x79F200AA, " ");
			SendClientMessageToAll(0xFFAAFFAA," Внимание! Пейнтбол окончен. (( Посмотреть список участников: /paintlist ))");
			foreach (new i : PaintballPlayer)
			{
				new price = g_PaintballKills[i]*1000 -g_PaintballDeaths[i]*500;
				SendClientMessage(i, -1, " Вы убили: %i. Вы погибли: %i. Вы выиграли или проиграли: {37EB23}$%i",g_PaintballKills[i],g_PaintballDeaths[i],price);
				format(g_PaintballResultText,3000,"%s\n- %s  [ +%i ] [ -%i ] [ $%i ]",g_PaintballResultText,PLAYER_NAME(i),g_PaintballKills[i],g_PaintballDeaths[i],price);
				ResetPlayerWeaponsAC(i);
				PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);
				SetPlayerPosAC(i, 307.4971,-142.1225,1004.0625);
				SetPlayerFacingAngle(i, 270.7548);
				SetPlayerVirtualWorld(i,1);
				SetPlayerInterior(i,7);
				SetPlayerFactionColor(i);
				g_PlayerInfo[i][E_PLAYER_BANK] +=price;
				g_PaintballKills[i] = 0;
				g_PaintballDeaths[i] = 0;
			}
			Iter_Clear(PaintballPlayer);
			g_PaintballRoundStarted = true;
			g_PaintballRunning = false;
			g_PaintballActive = false;
			KillTimer(g_PaintballTimer);
		}
		return true;
	}
	if(g_PaintballRoundStarted == false)
	{
		if(g_PaintballArena == 1)
		{
			format(string,sizeof(string),"{D7EB23}Матч начнётся через:\n{FFFFFF}%s\n{D7EB23}Место проведения:\n {FFFFFF}Заброшенный военный завод K.A.C.C",FormatDuration(g_PaintballStartTime));
			Update3DText(g_MiscLabels[78], 0x008080FF, string);
		}
		else
		{
			format(string,sizeof(string),"{D7EB23}Матч начнётся через:\n{FFFFFF}%s\n{D7EB23}Место проведения:\n {FFFFFF}RC Battlefield",FormatDuration(g_PaintballStartTime));
			Update3DText(g_MiscLabels[78], 0x008080FF, string);
		}
	}
	if(g_PaintballStartTime == 120)
	{
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Начало пейнтболa через 2 минуты. Место регистрации: Пляж Лос Сантос");
		g_PaintballRoundStarted = false;
	}
	if(g_PaintballStartTime == 0)
	{
		if(g_PaintballPlayerCount < 1)
		{
			Update3DText(g_MiscLabels[78], 0x00D900C8, " ");
			Update3DText(g_MiscLabels[79], 0x79F200AA, " ");
			Update3DText(g_MiscLabels[81], 0x79F200AA, " ");
			//SendClientMessageToAll(CYELLOW, "» SMS: Внимание! Матч по Пейнтболу отменен из-за недостаточного количества участников. Отправитель: SA NEWS");
			SendClientMessageToAll(0xFFAAFFAA," Внимание! Матч по пейнтболу отменен из-за недостаточного количества участников");
			g_PaintballRoundStarted = true;
			g_PaintballActive = false;
			g_PaintballPlayerCount = 0;
			Iter_Clear(PaintballPlayer);
			return KillTimer(g_PaintballTimer);
		}
		g_PaintballRoundStarted = true;
		g_PaintballEndTime = 300;
		g_PaintballPlayerCount = 0;
		g_PaintballRunning = true;
		g_PaintballResultText = " ";
		Update3DText(g_MiscLabels[78], CREDD, " ");
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Матч по пейнтболу стартовал. Длительность матча: 5 минут");
		foreach (new i : PaintballPlayer)
		{
			g_TeleportGraceTime[i] = 5;
			g_PaintballKills[i] = 0;
			g_PaintballDeaths[i] = 0;
			new randomIndex;
			SetPlayerArmourAC(i, 0);
			ResetPlayerWeaponsAC(i);
			SendClientMessage(i,CYELLOW, "Здесь каждый сам за себя! Найдите себе оружие, чтобы убить противника!");
			PlayerPlaySound(i, 1097, 0.0, 0.0, 0.0);
			if(g_PaintballArena == 1)
			{
				SetPlayerVirtualWorld(i,0);
				SetPlayerInterior(i,0);
				randomIndex = random(sizeof(g_PaintballSpawnsFirst));
				SetPlayerPosAC(i, g_PaintballSpawnsFirst[randomIndex][0], g_PaintballSpawnsFirst[randomIndex][1], g_PaintballSpawnsFirst[randomIndex][2]);
			}
			else
			{
				SetPlayerVirtualWorld(i,0);
				SetPlayerInterior(i,10);
				randomIndex = random(sizeof(g_PaintballSpawnsSecond));
				SetPlayerPosAC(i, g_PaintballSpawnsSecond[randomIndex][0], g_PaintballSpawnsSecond[randomIndex][1], g_PaintballSpawnsSecond[randomIndex][2]);
			}
		}
	}
	return true;
}

CMD:apaint(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 5) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	if(g_PaintballActive == true) return SendClientMessage(playerid,CGRADD,"Пеинтбол уже начат.");
	g_PaintballStartTime = 300;
	g_PaintballActive = true;
	g_PaintballRoundStarted = false;
	g_PaintballTimer = SetTimer("PaintballTimer",1000,true);
	new randomIndex = 0 + random(2);
	if(randomIndex == 1)
	{
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Начало пейнтболa через 5 минут. Место проведения: Заброшенный военный завод K.A.C.C. Регистрация на пляже ЛС");
		g_PaintballArena = 1;
	}
	else
	{
		SendClientMessageToAll(0xFFAAFFAA," Внимание! Начало пейнтболa через 5 минут. Место проведения: RC Battlefield. Регистрация на пляже ЛС");
		g_PaintballArena = 2;
	}
	return true;
}

CMD:paintlist(playerid, const params[]) // audit pawn.cmd
{
	return Dialog_Message(playerid, "{30C3F0}Список участников:", g_PaintballResultText, BUTTON_HIDE);
}
