/*
	SRL - economy/payday
	Зарплата и налоги
*/
#if defined _srl_economy_payday_included
	#endinput
#endif
#define _srl_economy_payday_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnSecond(hour, minute, second)
{
	if(g_CurrentHour == hour) return 1;
	g_CurrentHour = hour;
	RunPayday();
	SetWorldTime(hour);
	return 1;
}

//Public 22
forward RunPayday();

public RunPayday()
{
	new hour, minute, second;
	gettime(hour, minute, second);
	SetWeather(random(6));
	PayAllPlayers();
	ProcessBusinessBills();
	ProcessHouseBills();
	ProcessWorkshopBills();
	UpdateHouses();
	switch(hour)
	{
		case 8,10,12,14,16,18,20,22,0: for(new h = 0; h < sizeof(g_CaptureBlocked); h++) { g_CaptureBlocked[h] = false; }
	}
	g_MafiaWarBlocked = false;
	for(new i =0;i<sizeof(g_GangZoneCount);i++) { g_GangZoneCount[i] = 0; }
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		switch(g_GangZoneInfo[i][E_GANGZONE_OWNER])
		{
			case 12: g_GangZoneCount[0] +=1;
			case 13: g_GangZoneCount[1] +=1;
			case 15: g_GangZoneCount[2] +=1;
			case 17: g_GangZoneCount[3] +=1;
			case 18: g_GangZoneCount[4] +=1;
		}
	}
	g_FactionBank[5]+=300*g_GangZoneCount[2];
	g_FactionBank[3]+=300*g_GangZoneCount[0];
	g_FactionBank[4]+=300*g_GangZoneCount[1];
	g_FactionBank[6]+=300*g_GangZoneCount[3];
	g_FactionBank[7]+=300*g_GangZoneCount[4];
	return true;
}

stock PayAllPlayers()
{
	new hour, minute, second, string[128];
	gettime(hour, minute, second);
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_LEVEL] >= 1 && g_IsLoggedIn[i] == true)
		{
			new house = g_PlayerInfo[i][E_PLAYER_HOUSE];
			AddFactionPaycheck(i);
			new paycheck;
			if(!IsPlayerTaxFree(i) && g_PlayerInfo[i][E_PLAYER_LEVEL] >= 5 )
			{
				g_PlayerTemp[i][E_TEMP_TAX] = g_PlayerInfo[i][E_PLAYER_PAYCHECK]*g_TaxRate/100;
				paycheck = g_PlayerInfo[i][E_PLAYER_PAYCHECK]-g_PlayerTemp[i][E_TEMP_TAX];
			}
			else { paycheck = g_PlayerInfo[i][E_PLAYER_PAYCHECK]; }
			//
			if(g_PlayerTemp[i][E_TEMP_SESSION_TIME] < 1800)
			{
				if(g_PlayerInfo[i][E_PLAYER_FACTION] !=F_NONE) { paycheck = paycheck / 2;  }
			}
			//
			PlayMusicForPlayer(i);
			if(g_PlayerInfo[i][E_PLAYER_VIP] > 0) { SendClientMessage(i, 0xF47A00AA, "--------=== [ ЧЕК ОТ БАНКА SA ] ===--------"); GameTextForPlayer(i, "PayDay", 5000, 1); }
			else { SendClientMessage(i, CYELLOW, "--------=== [ ЧЕК ОТ БАНКА SA ] ===--------"); GameTextForPlayer(i, "~y~PayDay", 5000, 1); }
			SendClientMessage(i, -1,   "- Время: %i:00 часов",hour);
			if(!IsPlayerTaxFree(i) && g_PlayerInfo[i][E_PLAYER_LEVEL] >= 5 )
			{
				SendClientMessage(i, CWANTED,   "- Налог государству: -$%i",g_PlayerTemp[i][E_TEMP_TAX]);
				g_PlayerInfo[i][E_PLAYER_BANK] -= g_PlayerTemp[i][E_TEMP_TAX];
			}
			SendClientMessage(i, CWANTED, "- Счёт за телефон: -$%i",g_CallCost[i]);
			if(IsPlayerInArmy(i)) { SendClientMessage(i, -1,"- Зарплата военных: {0CF01F}$%i", paycheck); }
			else { SendClientMessage(i, -1,"- Зарплата: {0CF01F}$%i", paycheck); }
			AddJobPaycheck(i);
			SendClientMessage(i, -1, " ");
			g_PlayerInfo[i][E_PLAYER_BANK] += paycheck;
			g_PlayerInfo[i][E_PLAYER_PHONE_BALANCE] -=g_CallCost[i];
			g_CallCost[i] = 0;
			SendClientMessage(i, -1, "- Текущий баланс: {0CF01F}$%i", g_PlayerInfo[i][E_PLAYER_BANK]);
			GivePlayerLawfulness(i,1);
			g_FactionBank[8] +=g_PlayerTemp[i][E_TEMP_TAX];
			new property = g_PlayerInfo[i][E_PLAYER_BUSINESS];
			if(g_PlayerInfo[i][E_PLAYER_BUSINESS] != NO_BUSINESS)
			{
				if(property < 100)
				{
					new electricityBill = g_BusinessInfo[property][E_BUSINESS_PRICE] / 1000;
					if(g_BusinessInfo[property][E_BUSINESS_ELECTRICITY] >=electricityBill)  { g_BusinessInfo[property][E_BUSINESS_ELECTRICITY] -=electricityBill; } else { g_BusinessInfo[property][E_BUSINESS_LOCKED] = 1;}
					if(g_BusinessInfo[property][E_BUSINESS_PRODUCTS] <=0) { g_BusinessInfo[property][E_BUSINESS_LOCKED] = 1;}
					g_BusinessInfo[property][E_BUSINESS_BALANCE] += g_BusinessInfo[property][E_BUSINESS_INCOME];
					g_BusinessInfo[property][E_BUSINESS_INCOME] = 0;
					g_BusinessInfo[property][E_BUSINESS_CLIENTS] = 0;
					if(g_BusinessInfo[property][E_BUSINESS_LOCKED] == 0)
					{
						SendClientMessage(i, -1, "- Баланс банка оплаты электричества: {0CF01F}$%i",g_BusinessInfo[property][E_BUSINESS_ELECTRICITY]);
					}
					else
					{
						if(g_BusinessInfo[property][E_BUSINESS_CLOSED_HOURS] < 15)
						{
							g_BusinessInfo[property][E_BUSINESS_CLOSED_HOURS] +=1;
							SendClientMessage(i, CYELLOW2, "- Ваш бизнес закрыт уже: %i час(а)",g_BusinessInfo[property][E_BUSINESS_CLOSED_HOURS]);
						}
					}
					if(g_BusinessInfo[property][E_BUSINESS_MAFIA] !=0)
					{
						new mafiaShare = g_BusinessInfo[property][E_BUSINESS_BALANCE]*20/100;
						if(g_BusinessInfo[property][E_BUSINESS_BALANCE] >= mafiaShare)
						{
							switch(g_BusinessInfo[property][E_BUSINESS_MAFIA])
							{
								case 6:  g_MafiaBank[1] +=mafiaShare;
								case 14:  g_MafiaBank[2] +=mafiaShare;
								case 5:  g_MafiaBank[0] +=mafiaShare;
							}
							g_BusinessInfo[property][E_BUSINESS_BALANCE] -= mafiaShare;
						}
					}
					if(g_BusinessInfo[property][E_BUSINESS_CLOSED_HOURS] >= 15)
					{
						SendClientMessage(i, CREDD, "- Ваш бизнес был продан гос-ву за неуплату налогов");
						ResetBusiness(property);
						g_PlayerInfo[i][E_PLAYER_BUSINESS] = NO_BUSINESS;
					}
				}
				if(property >= 100)
				{
					new electricityBill = g_FuelStationInfo[property-100][E_FUEL_PRICE] / 1000;
					if(g_FuelStationInfo[property-100][E_FUEL_ELECTRICITY] >=electricityBill)  { g_FuelStationInfo[property-100][E_FUEL_ELECTRICITY] -=electricityBill; } else { g_FuelStationInfo[property-100][E_FUEL_LOCKED] = 1;}
					if(g_FuelStationInfo[property-100][E_FUEL_STOCK] <=0) { g_FuelStationInfo[property-100][E_FUEL_LOCKED] = 1;}
					g_FuelStationInfo[property-100][E_FUEL_BALANCE] += g_FuelStationInfo[property-100][E_FUEL_INCOME];
					g_FuelStationInfo[property-100][E_FUEL_INCOME] = 0;
					if(g_FuelStationInfo[property-100][E_FUEL_LOCKED] == 0)
					{
						SendClientMessage(i, -1, "- Баланс банка оплаты электричества: {0CF01F}$%i",g_FuelStationInfo[property-100][E_FUEL_ELECTRICITY]);
					}
					else
					{
						if(g_FuelStationInfo[property-100][E_FUEL_CLOSED_HOURS] < 15)
						{
							g_FuelStationInfo[property-100][E_FUEL_CLOSED_HOURS] +=1;
							SendClientMessage(i, CYELLOW2, "- Ваш бизнес закрыт уже: %i час(а)",g_FuelStationInfo[property-100][E_FUEL_CLOSED_HOURS]);
						}
					}
					if(g_FuelStationInfo[property-100][E_FUEL_CLOSED_HOURS] >= 15)
					{
						SendClientMessage(i, CREDD, "- Ваш бизнес был продан гос-ву за неуплату налогов");
						ResetFuelStation(property-100);
						g_PlayerInfo[i][E_PLAYER_BUSINESS] = NO_BUSINESS;
					}
				}
			}
			if(g_PlayerInfo[i][E_PLAYER_WORKSHOP] != 255)
			{
				new workshop = g_PlayerInfo[i][E_PLAYER_WORKSHOP];
				SendClientMessage(i, -1, "- Баланс банка оплаты аренды автомастерской: {0CF01F}$%i",g_WorkshopInfo[workshop][E_WORKSHOP_RENT]);
				g_WorkshopInfo[workshop][E_WORKSHOP_RENT] -= 500;
				if(g_WorkshopInfo[workshop][E_WORKSHOP_RENT] <=0)
				{
					SendClientMessage(i, CREDD, "- Ваша мастерская была продана, деньги со счёта и аренды переведены в банк");
					g_PlayerInfo[i][E_PLAYER_BANK] += g_WorkshopInfo[workshop][E_WORKSHOP_BALANCE]+g_WorkshopInfo[workshop][E_WORKSHOP_RENT];
					g_WorkshopInfo[workshop][E_WORKSHOP_OWNED] = 0;
					g_WorkshopInfo[workshop][E_WORKSHOP_OWNER_ONLINE] = 0;
					g_WorkshopInfo[workshop][E_WORKSHOP_CLIENTS]  = 0;
					strmid(g_WorkshopInfo[workshop][E_WORKSHOP_OWNER], "The State", 0, strlen("The State"), 255);
					PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
					g_PlayerInfo[i][E_PLAYER_WORKSHOP] = 255;
					format(string, sizeof(string), "{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",g_WorkshopInfo[workshop][E_WORKSHOP_NAME],g_WorkshopInfo[workshop][E_WORKSHOP_PRICE]);
					Update3DText(g_WorkshopInfo[workshop][E_WORKSHOP_LABEL], CYELLOW, string);
				}
			}
			if(g_PlayerInfo[i][E_PLAYER_HOUSE] != NO_HOUSE)
			{
				switch(g_HouseInfo[house][E_HOUSE_CLASS])
				{
					case 0,4: { g_HouseInfo[house][E_HOUSE_ACCOUNT] -=50; g_FactionBank[8] +=50; }
					case 1,3: { g_HouseInfo[house][E_HOUSE_ACCOUNT] -=100; g_FactionBank[8] +=100; }
					case 2: { g_HouseInfo[house][E_HOUSE_ACCOUNT] -=150; g_FactionBank[8] +=150; }
				}
				if(g_HouseInfo[house][E_HOUSE_ROBBED] == 1)
				{
					g_HouseInfo[house][E_HOUSE_ROBBED] = 0;
					g_HouseInfo[house][E_HOUSE_ACCOUNT] -= 500;
				}
				SendClientMessage(i, -1, "- Домашний счёт: {0CF01F}$%i",g_HouseInfo[house][E_HOUSE_ACCOUNT]);
				if(g_HouseInfo[house][E_HOUSE_ACCOUNT] <=-2000)
				{
					g_PlayerInfo[i][E_PLAYER_BANK] +=g_HouseInfo[house][E_HOUSE_PRICE]/2+g_HouseInfo[house][E_HOUSE_ACCOUNT];
					g_HouseInfo[house][E_HOUSE_HEAL_UPGRADE] = 0;
					g_HouseInfo[house][E_HOUSE_LOCKED] = 1;
					g_HouseInfo[house][E_HOUSE_OWNER_ID] = NO_TARGET;
					g_HouseInfo[house][E_HOUSE_OWNED] = 0;
					strmid(g_HouseInfo[house][E_HOUSE_OWNER], "The State", 0, strlen("The State"), 255);
					SendClientMessage(i, CREDD, "- Ваш дом был продан гос-ву за неуплату налогов, деньги переведены в банк");
					g_HouseInfo[house][E_HOUSE_ACCOUNT] = 0;
					RemoveVehicle(g_HouseInfo[house][E_HOUSE_CAR]);
					SetHouseCar(g_PlayerInfo[i][E_PLAYER_HOUSE], NO_CAR);
					if(IsPlayerInRangeOfPoint(i,  10.0, 300.0169,2917.0835,41.2269))
					{
						SetPlayerPosAC(i,g_HouseInfo[house][E_HOUSE_ENTRANCE][0], g_HouseInfo[house][E_HOUSE_ENTRANCE][1], g_HouseInfo[house][E_HOUSE_ENTRANCE][2]);
						SetPlayerInterior(i,0);
						SetPlayerVirtualWorld(i, 0);
					}
					g_PlayerInfo[i][E_PLAYER_HOUSE] = NO_HOUSE;
					g_PlayerInfo[i][E_PLAYER_HOUSE_REFUND] = 0;
				}
			}
			if(g_PlayerInfo[i][E_PLAYER_VIP] > 0) { SendClientMessage(i, 0xF47A00AA, "=====================================");  }
			else { SendClientMessage(i, CYELLOW, "=====================================");  }
		}
		/*if(g_IsLoggedIn[i] == true)
		{
		if(TimeInGame[i] >= 600) { g_PlayerInfo[i][E_PLAYER_EXP]++; }
		else { SendMe(i,0xFF8040AA, "Вы провели на сервере менее 10 минут, вы не получили EXP"); }
		}*/
		g_PlayerInfo[i][E_PLAYER_EXP]++;
		new exp = g_PlayerInfo[i][E_PLAYER_EXP];
		new nextLevel = g_PlayerInfo[i][E_PLAYER_LEVEL]+1;
		new expNeeded = nextLevel*g_LevelExp;
		if(exp  >= expNeeded)
		{
			SendClientMessage(i,0x00FF00AA, "Поздравляем! Вы перешли на следующий уровень");
			g_PlayerInfo[i][E_PLAYER_LEVEL] += 1;
			g_PlayerInfo[i][E_PLAYER_EXP] = 1;
			SetPlayerScore(i, g_PlayerInfo[i][E_PLAYER_LEVEL]);
		}
		g_RatedTaxiDriver[i] = NO_TARGET;
		g_PlayerInfo[i][E_PLAYER_PAYCHECK] = 0;
		GiveReferralBonus(i);
	}
	switch(hour)
	{
		case 8,10,12,14,16,18,20,22,0: for(new h = 0; h < sizeof(g_CaptureBlocked); h++) { g_CaptureBlocked[h] = false; }
	}
	g_MafiaWarBlocked = false;
	for(new i =0;i<sizeof(g_GangZoneCount);i++) { g_GangZoneCount[i] = 0; }
	for(new i =1;i<sizeof(g_GangZoneInfo);i++)
	{
		switch(g_GangZoneInfo[i][E_GANGZONE_OWNER])
		{
			case 12: g_GangZoneCount[0] +=1;
			case 13: g_GangZoneCount[1] +=1;
			case 15: g_GangZoneCount[2] +=1;
			case 17: g_GangZoneCount[3] +=1;
			case 18: g_GangZoneCount[4] +=1;
		}
	}
	g_FactionBank[5]+=300*g_GangZoneCount[2];
	g_FactionBank[3]+=300*g_GangZoneCount[0];
	g_FactionBank[4]+=300*g_GangZoneCount[1];
	g_FactionBank[6]+=300*g_GangZoneCount[3];
	g_FactionBank[7]+=300*g_GangZoneCount[4];
	return true;
}

CMD:payday(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] >= 7) return RunPayday();
	return 1;
}

stock FormatSkillBar(slashCount,pointCount)
{
	new string[101];
	for(new i = 0; i < slashCount; i++) strcat(string, "|");
	for(new i = 0; i < pointCount; i++) strcat(string, ".");
	return string;
}

stock AddJobPaycheck(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TAXI && g_TaxiClientCount[playerid] !=0)
	{
		new bonus;
		switch(g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL])
		{
			case 0: bonus = 0;
			case 1: { bonus = 500* g_TaxiClientCount[playerid]; }
			case 2: { bonus = 550* g_TaxiClientCount[playerid]; }
			case 3..5: { bonus = 600* g_TaxiClientCount[playerid]; }
			case 6..7: { bonus = 650* g_TaxiClientCount[playerid]; }
			case 8..10: { bonus = 700* g_TaxiClientCount[playerid]; }
			case 11..15: { bonus = 750* g_TaxiClientCount[playerid]; }
			case 16..17: { bonus = 800* g_TaxiClientCount[playerid]; }
			case 18..20: { bonus = 850* g_TaxiClientCount[playerid]; }
			default: { bonus = 850* g_TaxiClientCount[playerid]; }
		}
		SendClientMessage(playerid, CGREEN, "- Премия: $%i за %i человек(а)",bonus,g_TaxiClientCount[playerid]);
		g_PlayerInfo[playerid][E_PLAYER_BANK] += bonus;
		g_TaxiClientCount[playerid] = 0;
	}
	if(g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY] > 0)
	{
		SendClientMessage(playerid, -1, "- За работу: {0CF01F}$%i",g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY]);
		g_PlayerInfo[playerid][E_PLAYER_BANK] += g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY];
		g_PlayerInfo[playerid][E_PLAYER_JOB_SALARY] = 0;
		if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_BUS) { g_BusEarnings[playerid] = 0; }
	}
	return true;
}

stock AddFactionPaycheck(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 1,21,10:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5000;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5500;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6000;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6500;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7000;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7500;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8000;
					case 8: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8500;
					case 9: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9000;
					case 10: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9500;
					case 11: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 10000;
					case 12: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 10500;
					case 13: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 11000;
					case 14: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 11500;
					case 15: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 12000;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
		//===============================================[Зарплата FBI]======================
		case 2:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7000;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8000;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9000;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 10000;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] +=  11000 ;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 12000;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 13000;
					case 8: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 14000;
					case 9: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 15000;
					case 10: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] +=17000;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
		//==============================================[Зарплата Армии]====================
		case 3,19:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3000;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3500;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4000;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4500;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5000;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5500;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6000;
					case 8: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6500;
					case 9: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7000;
					case 10: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7500;
					case 11: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8000;
					case 12: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8500;
					case 13: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9000;
					case 14: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9500;
					case 15: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 9900;
					case 16: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 10000;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
		//=========================================[Зарплата Мэрии]============================
		case 7:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3000;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6000;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 8000;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 10000;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 16000;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 21000 ;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 22000 ;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
		//================[Зарплата МинЗдрав]=========================
		case 22:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3500;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4000;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4500;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5000;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5500;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6000;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6500;
					case 8: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7000;
					case 9: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7500;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
		//==========================================[Зарплата инструкторов]==================
		case 11:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_RANK])
				{
					case 0: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 0;
					case 1: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3000;
					case 2: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 3500 ;
					case 3: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4000;
					case 4: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 4500 ;
					case 5: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5000;
					case 6: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 5500;
					case 7: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6000;
					case 8: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 6500;
					case 9: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7000 ;
					case 10: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] += 7500;
					default: g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				}
			}
	}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_RANK] == 0) { g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;}
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE)
	{
		if(g_FactionBank[8] <= 0)
		{
			if(!IsPlayerTaxFree(playerid))
			{
				g_PlayerInfo[playerid][E_PLAYER_PAYCHECK] = 0;
				SendClientMessage(playerid, CRED, "Казна мэрии пуста. Выплат нет");
			}
		}
	}
	return true;
}
