/*
	SRL - job/trucker
	Дальнобойщик
*/
#if defined _srl_job_trucker_included
	#endinput
#endif
#define _srl_job_trucker_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_RawMaterialPrices[] = {400,500,600,700,800};

// ----- события -----
hook OnVehicleDriver(playerid, enteredVehicle)
{
	//----------------------------------------- [ Дальнобой машины ] ---------------------------------------------
	if(enteredVehicle >= g_TruckerVehicles[0] && enteredVehicle <= g_TruckerVehicles[8])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TRUCKER && g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 403 && g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL] < 5)
			{
				SendClientMessage(playerid, CGRADD, "Для этой машины необходим 5 навык дальнобойщика.");
				RemovePlayerFromVehicleAC(playerid);
				return Y_HOOKS_BREAK_RETURN_0;
			}
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 515 && g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL] < 15)
			{
				SendClientMessage(playerid, CGRADD, "Для этой машины необходим 15 навык дальнобойщика.");
				RemovePlayerFromVehicleAC(playerid);
				return Y_HOOKS_BREAK_RETURN_0;
			}
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 515 && g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL] < 25)
			{
				SendClientMessage(playerid, CGRADD, "Для этой машины необходим 25 навык дальнобойщика.");
				RemovePlayerFromVehicleAC(playerid);
				return Y_HOOKS_BREAK_RETURN_0;
			}
			if(g_RentedVehicle[playerid] != GetPlayerVehicleID(playerid) )
			{
				TogglePlayerControllable(playerid, false);
				Dialog_Open(playerid, Dialog:RentCar, DIALOG_STYLE_MSGBOX, "{30C3F0}Аренда:", "{FFFFFF}Стоимость аренды {00FC08}$1000.\n{FFFFFF}Желаете арендовать?", BUTTON_YES, BUTTON_NO);
			}
		}
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}
	return 1;
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TRUCKER && g_TruckerCargoType[playerid] !=0)
	{
		RemoveVehicle(g_TruckerTrailer[playerid]);
		g_TruckerTrailer[playerid] = NO_TARGET;
		g_TruckerCargoType[playerid] = 0;
		g_TruckerCargoWeight[playerid] = 0;
		g_TruckerCargoCost[playerid] = 0;
		g_TruckerCargoIncome[playerid] = 0;
	}
	return 1;
}

hook OnPlayerDisconnect(playerid, reason)
{
	if(g_TruckerCargoType[playerid] !=0)
	{
		RemoveVehicle(g_TruckerTrailer[playerid]);
	}
	return 1;
}

CMD:tunload(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new vehicleId = GetPlayerVehicleID(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TRUCKER) return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");
	if(!IsPlayerNearFactory(playerid)) return SendClientMessage(playerid, CGRADD, "Вы находитесь не в порту.");
	if(g_TruckerCargoType[playerid] ==0) return SendClientMessage(playerid, CGRADD, "Ваша фура не загружена.");
	if(!IsTruck(vehicleId)) return SendClientMessage(playerid, CGRADD, "Вы находитесь не в фуре.");
	new randomSpawn = random(sizeof(g_RawMaterialPrices));
	new price = g_RawMaterialPrices[randomSpawn];
	new Float:carX,Float:carY,Float:carZ;
	GetVehiclePos(g_TruckerTrailer[playerid],carX,carY,carZ);
	if(!IsPlayerInRangeOfPoint(playerid,40,carX,carY,carZ)) return SendClientMessage(playerid, CGRADD, "Рядом с вами нет вашего прицепа");
	if(IsPlayerInRangeOfPoint(playerid, 30.0, 2768.8652, -2456.3130, 13.6432))// порт лс
	{
		if(g_TruckerCargoType[playerid] == 1)//дерево
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[8];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			g_FactoryPrices[8]  = price;
			format(string,sizeof(string),"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[6],g_FactoryPrices[7],g_FactoryPrices[8]);
			Update3DText(g_CargoLabels[6], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0;}
		}
		else if(g_TruckerCargoType[playerid] == 2)
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[6];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_FactoryPrices[6]  = price;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			format(string,sizeof(string),"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[6],g_FactoryPrices[7],g_FactoryPrices[8]);
			Update3DText(g_CargoLabels[6], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0; }
		}
		else if(g_TruckerCargoType[playerid] == 3)
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[7];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_FactoryPrices[7]  = price;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			format(string,sizeof(string),"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[6],g_FactoryPrices[7],g_FactoryPrices[8]);
			Update3DText(g_CargoLabels[6], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0; }
		}
	}
	else if(IsPlayerInRangeOfPoint(playerid, 30.0, -1731.2516, 118.7760, 3.5547))// порт sf
	{
		if(g_TruckerCargoType[playerid] == 1)
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[11];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_FactoryPrices[11]  = price;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			format(string,sizeof(string),"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[9],g_FactoryPrices[10],g_FactoryPrices[11]);
			Update3DText(g_CargoLabels[7], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0; }
		}
		else if(g_TruckerCargoType[playerid] == 2)
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[9];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_FactoryPrices[9]  = price;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			format(string,sizeof(string),"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[9],g_FactoryPrices[10],g_FactoryPrices[11]);
			Update3DText(g_CargoLabels[7], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0; }
		}
		else if(g_TruckerCargoType[playerid] == 3)
		{
			new payment = g_TruckerCargoWeight[playerid]*g_FactoryPrices[10];
			SendClientMessage(playerid, 0x00CA65AA, "Вы доставили %i т. груза, на сумму $%i",g_TruckerCargoWeight[playerid],payment);
			GivePlayerMoneyAC(playerid,payment);
			RemoveVehicle(g_TruckerTrailer[playerid]);
			g_TruckerTrailer[playerid] = NO_TARGET;
			g_TruckerCargoType[playerid] = 0;
			g_TruckerCargoWeight[playerid] = 0;
			g_FactoryPrices[10]  = price;
			g_TruckerCargoIncome[playerid] = payment;
			if(g_TruckerCargoIncome[playerid] > g_TruckerCargoCost[playerid])
			{
				new exp = g_TruckerCargoIncome[playerid] - g_TruckerCargoCost[playerid];
				g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] +=exp;
				g_TruckerCargoIncome[playerid] = 0;
				g_TruckerCargoCost[playerid] = 0;
			}
			format(string,sizeof(string),"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",g_FactoryPrices[9],g_FactoryPrices[10],g_FactoryPrices[11]);
			Update3DText(g_CargoLabels[7], CYELLOW, string);
			if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] >=20000) { g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL]+=1; g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 0; }
		}
	}
	else return true;
	return 1;
}

CMD:tload(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new vehicleId = GetPlayerVehicleID(playerid);
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TRUCKER) return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");
	if(!IsTruck(vehicleId)) return SendClientMessage(playerid, CGRADD, "Вы не в фуре.");
	if(g_TruckerCargoType[playerid] !=0)
	{
		RemoveVehicle(g_TruckerTrailer[playerid]);
		g_TruckerTrailer[playerid] = NO_TARGET;
		g_TruckerCargoType[playerid] = 0;
		g_TruckerCargoWeight[playerid] = 0;
		SendClientMessage(playerid, CREDD, "Вы разгрузили свою фуру.");
		return true;
	}
	new ammo;
	if(sscanf(params, "i", ammo)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /tload [тонны]");
	if(ammo < 1) return SendClientMessage(playerid, CGRADD, "Слишком мало товара, ваш миним 1 тонна.");
	if(ammo > 40) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 40 т.");
	switch(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL])
	{
		case 1: { if(ammo > 7) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 7 т."); }
		case 2: { if(ammo > 8) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 8 т."); }
		case 3: { if(ammo > 9) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 9 т."); }
		case 4: { if(ammo > 10) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 10 т."); }
		case 5: { if(ammo > 11) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 11 т."); }
		case 6: { if(ammo > 12) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 12 т."); }
		case 7: { if(ammo > 13) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 13 т."); }
		case 8: { if(ammo > 14) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 14 т."); }
		case 9: { if(ammo > 15) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 15 т."); }
		case 10: { if(ammo > 16) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 16 т."); }
		case 11: { if(ammo > 17) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 17 т."); }
		case 12: { if(ammo > 18) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 18 т."); }
		case 13: { if(ammo > 19) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 19 т."); }
		case 14: { if(ammo > 20) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 20 т."); }
		case 15: { if(ammo > 21) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 21 т."); }
		case 16: { if(ammo > 22) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 22 т."); }
		case 17: { if(ammo > 23) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 23 т."); }
		case 18: { if(ammo > 24) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 24 т."); }
		case 19: { if(ammo > 25) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 25 т."); }
		case 20: { if(ammo > 26) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 26 т."); }
		case 21: { if(ammo > 27) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 27 т."); }
		case 22: { if(ammo > 28) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 28 т."); }
		case 23: { if(ammo > 29) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 29 т."); }
		case 24: { if(ammo > 30) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 30 т."); }
		case 25: { if(ammo > 31) return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 31 т."); }
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, 241.7575, 1419.3497, 11.2011))
	{
		new price = ammo*g_FactoryPrices[0];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[0]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicleEx(584,241.7575,1419.3497,11.2011,268.1468,-1,-1,VEHICLE_RESPAWN_TIME); // нефтезавод
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 2;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[0]< 700) { g_FactoryPrices[0] += 100; }
		if(g_FactoryPrices[1] > 300) { g_FactoryPrices[1] -= 100; }
		format(string,sizeof(string),"Нефтезавод №1\nЦена груза: %i",g_FactoryPrices[0]);
		Update3DText(g_CargoLabels[1], CYELLOW, string);
		format(string,sizeof(string),"Нефтезавод №2\nЦена груза: %i",g_FactoryPrices[1]);
		Update3DText(g_CargoLabels[0], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1054.3276, -666.5637, 31.8767))
	{
		new price = ammo*g_FactoryPrices[1];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[1]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicle(584,-1058.1694,-666.1717,35.5817,270.2108,-1,-1); // !
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 2;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[1]< 700) { g_FactoryPrices[1] += 100; }
		if(g_FactoryPrices[0] > 300) { g_FactoryPrices[0] -= 100; }
		format(string,sizeof(string),"Нефтезавод №2\nЦена груза: %i",g_FactoryPrices[1]);
		Update3DText(g_CargoLabels[0], CYELLOW, string);
		format(string,sizeof(string),"Нефтезавод №1\nЦена груза: %i",g_FactoryPrices[0]);
		Update3DText(g_CargoLabels[1], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, 616.9144, 866.3604, -43.1012))// уголь 1
	{
		new price = ammo*g_FactoryPrices[2];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[2]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicleEx(450,616.9144,866.3604,-43.1012,185.3264,-1,-1,VEHICLE_RESPAWN_TIME); // !!!
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 3;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[2]< 700) { g_FactoryPrices[2] += 100; }
		if(g_FactoryPrices[3] > 300) { g_FactoryPrices[3] -= 100; }
		format(string,sizeof(string),"Склад угля №1\nЦена груза: %i",g_FactoryPrices[2]);
		Update3DText(g_CargoLabels[2], CYELLOW, string);
		format(string,sizeof(string),"Склад угля №2\nЦена груза: %i",g_FactoryPrices[3]);
		Update3DText(g_CargoLabels[3], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1861.2662, -1718.8777, 21.4555))// уголь 2
	{
		new price = ammo*g_FactoryPrices[3];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[3]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicleEx(450,-1861.2662,-1718.8777,21.4555,130.7105,-1,-1,VEHICLE_RESPAWN_TIME);// !!2
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 3;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[3]< 700) { g_FactoryPrices[3] += 100; }
		if(g_FactoryPrices[2] > 300) { g_FactoryPrices[2] -= 100; }
		format(string,sizeof(string),"Склад угля №2\nЦена груза: %i",g_FactoryPrices[3]);
		Update3DText(g_CargoLabels[3], CYELLOW, string);
		format(string,sizeof(string),"Склад угля №1\nЦена груза: %i",g_FactoryPrices[2]);
		Update3DText(g_CargoLabels[2], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, -456.4370, -51.9487, 59.6065))// дерево 1
	{
		new price = ammo*g_FactoryPrices[4];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[4]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicleEx(450,-456.4370,-51.9487,59.6065,181.9260,-1,-1,VEHICLE_RESPAWN_TIME);// леc1
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 1;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[4]< 700) { g_FactoryPrices[4] += 100; }
		if(g_FactoryPrices[5] > 300) { g_FactoryPrices[5] -= 100; }
		format(string,sizeof(string),"Лесопилка №1\nЦена груза: %i",g_FactoryPrices[4]);
		Update3DText(g_CargoLabels[4], CYELLOW, string);
		format(string,sizeof(string),"Лесопилка №2\nЦена груза: %i",g_FactoryPrices[5]);
		Update3DText(g_CargoLabels[5], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1969.3839, -2434.8350, 30.3387))// дерево 2
	{
		new price = ammo*g_FactoryPrices[5];
		if(g_PlayerInfo[playerid][E_PLAYER_CASH] <ammo*g_FactoryPrices[5]) return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
		g_TruckerTrailer[playerid] = AddStaticVehicleEx(450,-1969.3839,-2434.8350,30.3387,141.5553,-1,-1,VEHICLE_RESPAWN_TIME);// лес2
		g_TruckerCargoWeight[playerid] = ammo;
		g_TruckerCargoType[playerid] = 1;
		GivePlayerMoneyAC(playerid,-price);
		SendClientMessage(playerid, 0x00D535AA, "Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",ammo,price);
		if(g_FactoryPrices[5]< 700) { g_FactoryPrices[5] += 100; }
		if(g_FactoryPrices[4] > 300) { g_FactoryPrices[4] -= 100; }
		format(string,sizeof(string),"Лесопилка №2\nЦена груза: %i",g_FactoryPrices[5]);
		Update3DText(g_CargoLabels[5], CYELLOW, string);
		format(string,sizeof(string),"Лесопилка №1\nЦена груза: %i",g_FactoryPrices[4]);
		Update3DText(g_CargoLabels[4], CYELLOW, string);
		g_TruckerCargoIncome[playerid] = 0;
		g_TruckerCargoCost[playerid] = price;
	}
	return true;
}

CMD:tskill(playerid, const params[]) // audit pawn.cmd
{
	new text[15],text2[15],text3[15];
	switch(g_TruckerCargoType[playerid])
	{
		case 0: text = "Пустой";
		case 1: text = "Дерево";
		case 2: text = "Нефть";
		case 3: text = "Уголь";
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL])
	{
		case 1..14: text2 = "31";
		case 15..24: text2 = "45";
		case 25..30: text2 = "50";
	}
	switch(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL])
	{
		case 1: text3 = "7";
		case 2: text3 = "8";
		case 3: text3 = "9";
		case 4: text3 = "10";
		case 5: text3 = "11";
		case 6: text3 = "12";
		case 7: text3 = "13";
		case 8: text3 = "14";
		case 9: text3 = "15";
		case 10: text3 = "16";
		case 11: text3 = "17";
		case 12: text3 = "18";
		case 13: text3 = "19";
		case 14: text3 = "20";
		case 15: text3 = "21";
		case 16: text3 = "22";
		case 17: text3 = "23";
		case 18: text3 = "24";
		case 19: text3 = "25";
		case 20: text3 = "26";
		case 21: text3 = "27";
		case 22: text3 = "28";
		case 23: text3 = "29";
		case 24: text3 = "30";
		case 25: text3 = "31";
	}
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TRUCKER) return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");
	if(!IsTruck(GetPlayerVehicleID(playerid)))
	{
		new menuText[100];
		format(menuText,sizeof(menuText), "Навык:\n\tLVL:%i\n\tEXP:%i/20000\nФура:\nВы не арендуете грузовик.",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL],g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP]);
		Dialog_Message(playerid, "{30C3F0}Информация:", menuText, BUTTON_OK);
		return true;
	}
	new menuText[300];
	format(menuText,sizeof(menuText), "Навык:\n\tLVL:%i\n\tEXP:%i/20000\nФура:\n\tМакс. Груз: %sт.\n\tЗагружено: %iт. из %sт.\nГруз: %s",g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL],g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP],text3,g_TruckerCargoWeight[playerid],text2,text);
	Dialog_Message(playerid, "{30C3F0}Информация:", menuText, BUTTON_OK);
	return true;
}

CMD:tmonitor(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] != JOB_TRUCKER) return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");
	if(!IsPlayerNearMaterialsDepot(playerid)) return SendClientMessage(playerid, CGRADD, "Вы должны находиться на каком либо из заводов.");
	new menuText[440];
	format(menuText,sizeof(menuText), "Заводы:\nНефтезавод №1. Цена 1т.:\n\t%i\nНефтезавод №2. Цена 1т.:\n\t%i\nСклад угля №1. Цена 1т.:\n\t%i\nСклад угля №2. Цена 1т.:\n\t%i\nЛесопилка №1. Цена 1т.:\n\t%i\nЛесопилка №2. Цена 1т.:\n\t%i\nПорты:\nПорты ЛС, Цена 1т.:\n\tНефть: %i\n\tУголь: %i\n\tДерево: %i\nПорты CФ, Цена 1т.:\n\n\tНефть: %i\n\tУголь: %i\n\tДерево: %i",g_FactoryPrices[0],g_FactoryPrices[1],g_FactoryPrices[2]
		,g_FactoryPrices[3],g_FactoryPrices[4],g_FactoryPrices[5],g_FactoryPrices[6],g_FactoryPrices[7],g_FactoryPrices[8],g_FactoryPrices[9],g_FactoryPrices[10],g_FactoryPrices[11]);
	Dialog_Message(playerid, "{30C3F0}Мониторинг цен:", menuText, BUTTON_HIDE);
	return true;
}
