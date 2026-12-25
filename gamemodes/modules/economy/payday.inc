#if defined _srl_economy_payday_included
	#endinput
#endif
#define _srl_economy_payday_included

#include <YSI_Coding\y_hooks>

forward RunPayday();



hook OnSecond(hour, minute, second)
{
	if(current_hour == hour)
		return 1;


	current_hour = hour;


	RunPayday();
	SetWorldTime(hour);


	return 1;
}


public RunPayday()
{
	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);
	SetWeather(random(6));
	PayAllPlayers();
	ProcessBusinessBills();
	ProcessHouseBills();
	ProcessWorkshopBills();
	UpdateHouses();


	switch(hour)
	{
		case 8, 10, 12, 14, 16, 18, 20, 22, 0:
		{
			for(new h = 0; h < sizeof capture_blocked; h++)
				capture_blocked[h] = false;
		}
	}


	mafia_war_blocked = false;


	for(new i = 0; i < sizeof gang_zone_count; i++)
		gang_zone_count[i] = 0;


	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		switch(gang_zone_info[i][gd_owner])
		{
			case 12:
				gang_zone_count[0] += 1;

			case 13:
				gang_zone_count[1] += 1;

			case 15:
				gang_zone_count[2] += 1;

			case 17:
				gang_zone_count[3] += 1;

			case 18:
				gang_zone_count[4] += 1;
		}
	}


	faction_bank[5] += 300 * gang_zone_count[2];
	faction_bank[3] += 300 * gang_zone_count[0];
	faction_bank[4] += 300 * gang_zone_count[1];
	faction_bank[6] += 300 * gang_zone_count[3];
	faction_bank[7] += 300 * gang_zone_count[4];


	return 1;
}



stock PayAllPlayers()
{
	new
		hour,
		minute,
		second,
		string[128];

	gettime(hour, minute, second);


	foreach(new i : Player)
	{
		if(player_info[i][pd_level] >= 1)
		{
			if(is_logged_in[i])
			{
				new house = player_info[i][pd_house];

				AddFactionPaycheck(i);

				new paycheck;

				if(!IsPlayerTaxFree(i) && player_info[i][pd_level] >= 5)
				{
					player_temp[i][pt_tax] = player_info[i][pd_paycheck] * tax_rate / 100;
					paycheck = player_info[i][pd_paycheck] - player_temp[i][pt_tax];
				}
				else
					paycheck = player_info[i][pd_paycheck];


				if(player_temp[i][pt_session_time] < 1800)
				{
					if(player_info[i][pd_faction] != F_NONE)
						paycheck = paycheck / 2;
				}


				PlayMusicForPlayer(i);

				if(player_info[i][pd_vip] > 0)
				{
					SendClientMessage(i, 0xF47A00AA, "--------=== [ ЧЕК ОТ БАНКА SA ] ===--------");
					GameTextForPlayer(i, "PayDay", 5000, 1);
				}
				else
				{
					SendClientMessage(i, CYELLOW, "--------=== [ ЧЕК ОТ БАНКА SA ] ===--------");
					GameTextForPlayer(i, "~y~PayDay", 5000, 1);
				}


				SendClientMessage(i, -1, "- Время: %i:00 часов", hour);

				if(!IsPlayerTaxFree(i))
				{
					if(player_info[i][pd_level] >= 5)
					{
						SendClientMessage(i, CWANTED, "- Налог государству: -$%i", player_temp[i][pt_tax]);


						player_info[i][pd_bank] -= player_temp[i][pt_tax];
					}
				}


				SendClientMessage(i, CWANTED, "- Счёт за телефон: -$%i", call_cost[i]);

				if(IsPlayerInArmy(i))
					SendClientMessage(i, -1, "- Зарплата военных: {0CF01F}$%i", paycheck);
				else
					SendClientMessage(i, -1, "- Зарплата: {0CF01F}$%i", paycheck);


				AddJobPaycheck(i);
				SendClientMessage(i, -1, " ");


				player_info[i][pd_bank] += paycheck;
				player_info[i][pd_phone_balance] -= call_cost[i];
				call_cost[i] = 0;


				SendClientMessage(i, -1, "- Текущий баланс: {0CF01F}$%i", player_info[i][pd_bank]);
				GivePlayerLawfulness(i, 1);


				faction_bank[8] += player_temp[i][pt_tax];

				new property = player_info[i][pd_business];

				if(player_info[i][pd_business] != NO_BUSINESS)
				{
					if(property < 100)
					{
						new electricity_bill = business_info[property][bd_price] / 1000;

						if(business_info[property][bd_electricity] >= electricity_bill)
							business_info[property][bd_electricity] -= electricity_bill;
						else
							business_info[property][bd_locked] = 1;


						if(business_info[property][bd_products] <= 0)
							business_info[property][bd_locked] = 1;


						business_info[property][bd_balance] += business_info[property][bd_income];
						business_info[property][bd_income] = 0;
						business_info[property][bd_clients] = 0;

						if(business_info[property][bd_locked] == 0)
						{
							SendClientMessage(
								i,
								-1,
								"- Баланс банка оплаты электричества: {0CF01F}$%i",
								business_info[property][bd_electricity]
							);
						}

						else if(business_info[property][bd_closed_hours] < 15)
						{
							business_info[property][bd_closed_hours] += 1;

							SendClientMessage(
								i,
								CYELLOW2,
								"- Ваш бизнес закрыт уже: %i час(а)",
								business_info[property][bd_closed_hours]
							);
						}


						if(business_info[property][bd_mafia] != 0)
						{
							new mafia_share = business_info[property][bd_balance] * 20 / 100;

							if(business_info[property][bd_balance] >= mafia_share)
							{
								switch(business_info[property][bd_mafia])
								{
									case 6:
										mafia_bank[1] += mafia_share;

									case 14:
										mafia_bank[2] += mafia_share;

									case 5:
										mafia_bank[0] += mafia_share;
								}


								business_info[property][bd_balance] -= mafia_share;
							}
						}


						if(business_info[property][bd_closed_hours] >= 15)
						{
							SendClientMessage(i, CREDD, "- Ваш бизнес был продан гос-ву за неуплату налогов");
							ResetBusiness(property);


							player_info[i][pd_business] = NO_BUSINESS;
						}
					}


					if(property >= 100)
					{
						new electricity_bill = fuel_station_info[property - 100][fsd_price] / 1000;

						if(fuel_station_info[property - 100][fsd_electricity] >= electricity_bill)
							fuel_station_info[property - 100][fsd_electricity] -= electricity_bill;
						else
							fuel_station_info[property - 100][fsd_locked] = 1;


						if(fuel_station_info[property - 100][fsd_stock] <= 0)
							fuel_station_info[property - 100][fsd_locked] = 1;


						fuel_station_info[property - 100][fsd_balance] += fuel_station_info[property - 100][fsd_income];
						fuel_station_info[property - 100][fsd_income] = 0;

						if(fuel_station_info[property - 100][fsd_locked] == 0)
						{
							SendClientMessage(
								i,
								-1,
								"- Баланс банка оплаты электричества: {0CF01F}$%i",
								fuel_station_info[property - 100][fsd_electricity]
							);
						}

						else if(fuel_station_info[property - 100][fsd_closed_hours] < 15)
						{
							fuel_station_info[property - 100][fsd_closed_hours] += 1;

							SendClientMessage(
								i,
								CYELLOW2,
								"- Ваш бизнес закрыт уже: %i час(а)",
								fuel_station_info[property - 100][fsd_closed_hours]
							);
						}


						if(fuel_station_info[property - 100][fsd_closed_hours] >= 15)
						{
							SendClientMessage(i, CREDD, "- Ваш бизнес был продан гос-ву за неуплату налогов");
							ResetFuelStation(property - 100);


							player_info[i][pd_business] = NO_BUSINESS;
						}
					}
				}


				if(player_info[i][pd_workshop] != 255)
				{
					new workshop = player_info[i][pd_workshop];

					SendClientMessage(
						i,
						-1,
						"- Баланс банка оплаты аренды автомастерской: {0CF01F}$%i",
						workshop_info[workshop][wd_rent]
					);


					workshop_info[workshop][wd_rent] -= 500;

					if(workshop_info[workshop][wd_rent] <= 0)
					{
						SendClientMessage(
							i,
							CREDD,
							"- Ваша мастерская была продана, деньги со счёта и аренды переведены в банк"
						);


						player_info[i][pd_bank] += workshop_info[workshop][wd_balance] + workshop_info[workshop][wd_rent];
						workshop_info[workshop][wd_owned] = 0;
						workshop_info[workshop][wd_owner_online] = 0;
						workshop_info[workshop][wd_clients] = 0;

						strmid(workshop_info[workshop][wd_owner], "The State", 0, strlen("The State"), 255);
						PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);


						player_info[i][pd_workshop] = 255;


						format(
							string,
							sizeof string,
							"{FAC411}Автомастерская: {FFFFFF}%s\n{FAC411}Стоимость: {FFFFFF}%i\n{FAC411}Информация: {FFFFFF}/stats",
							workshop_info[workshop][wd_name],
							workshop_info[workshop][wd_price]
						);
						Update3DText(workshop_info[workshop][wd_label], CYELLOW, string);
					}
				}


				if(player_info[i][pd_house] != NO_HOUSE)
				{
					switch(house_info[house][hd_class])
					{
						case 0, 4:
						{
							house_info[house][hd_account] -= 50;
							faction_bank[8] += 50;
						}

						case 1, 3:
						{
							house_info[house][hd_account] -= 100;
							faction_bank[8] += 100;
						}

						case 2:
						{
							house_info[house][hd_account] -= 150;
							faction_bank[8] += 150;
						}
					}


					if(house_info[house][hd_robbed] == 1)
					{
						house_info[house][hd_robbed] = 0;
						house_info[house][hd_account] -= 500;
					}


					SendClientMessage(i, -1, "- Домашний счёт: {0CF01F}$%i", house_info[house][hd_account]);

					if(house_info[house][hd_account] <= -2000)
					{
						player_info[i][pd_bank] += house_info[house][hd_price] / 2 + house_info[house][hd_account];
						house_info[house][hd_heal_upgrade] = 0;
						house_info[house][hd_locked] = 1;
						house_info[house][hd_owner_id] = NO_TARGET;
						house_info[house][hd_owned] = 0;

						strmid(house_info[house][hd_owner], "The State", 0, strlen("The State"), 255);
						SendClientMessage(
							i,
							CREDD,
							"- Ваш дом был продан гос-ву за неуплату налогов, деньги переведены в банк"
						);


						house_info[house][hd_account] = 0;

						RemoveVehicle(house_info[house][hd_car]);
						SetHouseCar(player_info[i][pd_house], NO_CAR);

						if(IsPlayerInRangeOfPoint(i, 10.0, 300.0169, 2917.0835, 41.2269))
						{
							SetPlayerPosAC(
								i,
								house_info[house][hd_entrance][0],
								house_info[house][hd_entrance][1],
								house_info[house][hd_entrance][2]
							);
							SetPlayerInterior(i, 0);
							SetPlayerVirtualWorld(i, 0);
						}


						player_info[i][pd_house] = NO_HOUSE;
						player_info[i][pd_house_refund] = 0;
					}
				}


				if(player_info[i][pd_vip] > 0)
					SendClientMessage(i, 0xF47A00AA, "=====================================");
				else
					SendClientMessage(i, CYELLOW, "=====================================");
			}
		}


		player_info[i][pd_exp]++;

		new
			exp = player_info[i][pd_exp],
			next_level = player_info[i][pd_level] + 1,
			exp_needed = next_level * level_exp;

		if(exp >= exp_needed)
		{
			SendClientMessage(i, 0x00FF00AA, "Поздравляем! Вы перешли на следующий уровень");


			player_info[i][pd_level] += 1;
			player_info[i][pd_exp] = 1;

			SetPlayerScore(i, player_info[i][pd_level]);
		}


		rated_taxi_driver[i] = NO_TARGET;
		player_info[i][pd_paycheck] = 0;


		GiveReferralBonus(i);
	}


	switch(hour)
	{
		case 8, 10, 12, 14, 16, 18, 20, 22, 0:
		{
			for(new h = 0; h < sizeof capture_blocked; h++)
				capture_blocked[h] = false;
		}
	}


	mafia_war_blocked = false;


	for(new i = 0; i < sizeof gang_zone_count; i++)
		gang_zone_count[i] = 0;


	for(new i = 1; i < sizeof gang_zone_info; i++)
	{
		switch(gang_zone_info[i][gd_owner])
		{
			case 12:
				gang_zone_count[0] += 1;

			case 13:
				gang_zone_count[1] += 1;

			case 15:
				gang_zone_count[2] += 1;

			case 17:
				gang_zone_count[3] += 1;

			case 18:
				gang_zone_count[4] += 1;
		}
	}


	faction_bank[5] += 300 * gang_zone_count[2];
	faction_bank[3] += 300 * gang_zone_count[0];
	faction_bank[4] += 300 * gang_zone_count[1];
	faction_bank[6] += 300 * gang_zone_count[3];
	faction_bank[7] += 300 * gang_zone_count[4];


	return 1;
}


stock FormatSkillBar(slash_count, point_count)
{
	new string[101];

	for(new i = 0; i < slash_count; i++)
		strcat(string, "|");


	for(new i = 0; i < point_count; i++)
		strcat(string, ".");


	return string;
}


stock AddJobPaycheck(playerid)
{
	if(player_info[playerid][pd_job] == JOB_TAXI)
	{
		if(taxi_client_count[playerid] != 0)
		{
			new bonus;

			switch(player_info[playerid][pd_taxi_level])
			{
				case 0:
					bonus = 0;

				case 1:
					bonus = 500 * taxi_client_count[playerid];

				case 2:
					bonus = 550 * taxi_client_count[playerid];

				case 3..5:
					bonus = 600 * taxi_client_count[playerid];

				case 6..7:
					bonus = 650 * taxi_client_count[playerid];

				case 8..10:
					bonus = 700 * taxi_client_count[playerid];

				case 11..15:
					bonus = 750 * taxi_client_count[playerid];

				case 16..17:
					bonus = 800 * taxi_client_count[playerid];

				case 18..20:
					bonus = 850 * taxi_client_count[playerid];

				default:
					bonus = 850 * taxi_client_count[playerid];
			}


			SendClientMessage(playerid, CGREEN, "- Премия: $%i за %i человек(а)", bonus, taxi_client_count[playerid]);


			player_info[playerid][pd_bank] += bonus;
			taxi_client_count[playerid] = 0;
		}
	}


	if(player_info[playerid][pd_job_salary] > 0)
	{
		SendClientMessage(playerid, -1, "- За работу: {0CF01F}$%i", player_info[playerid][pd_job_salary]);


		player_info[playerid][pd_bank] += player_info[playerid][pd_job_salary];
		player_info[playerid][pd_job_salary] = 0;

		if(player_info[playerid][pd_job] == JOB_BUS)
			bus_earnings[playerid] = 0;
	}


	return 1;
}


stock AddFactionPaycheck(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case 1, 21, 10:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 5000;

				case 2:
					player_info[playerid][pd_paycheck] += 5500;

				case 3:
					player_info[playerid][pd_paycheck] += 6000;

				case 4:
					player_info[playerid][pd_paycheck] += 6500;

				case 5:
					player_info[playerid][pd_paycheck] += 7000;

				case 6:
					player_info[playerid][pd_paycheck] += 7500;

				case 7:
					player_info[playerid][pd_paycheck] += 8000;

				case 8:
					player_info[playerid][pd_paycheck] += 8500;

				case 9:
					player_info[playerid][pd_paycheck] += 9000;

				case 10:
					player_info[playerid][pd_paycheck] += 9500;

				case 11:
					player_info[playerid][pd_paycheck] += 10000;

				case 12:
					player_info[playerid][pd_paycheck] += 10500;

				case 13:
					player_info[playerid][pd_paycheck] += 11000;

				case 14:
					player_info[playerid][pd_paycheck] += 11500;

				case 15:
					player_info[playerid][pd_paycheck] += 12000;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}

		case 2:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 7000;

				case 2:
					player_info[playerid][pd_paycheck] += 8000;

				case 3:
					player_info[playerid][pd_paycheck] += 9000;

				case 4:
					player_info[playerid][pd_paycheck] += 10000;

				case 5:
					player_info[playerid][pd_paycheck] += 11000;

				case 6:
					player_info[playerid][pd_paycheck] += 12000;

				case 7:
					player_info[playerid][pd_paycheck] += 13000;

				case 8:
					player_info[playerid][pd_paycheck] += 14000;

				case 9:
					player_info[playerid][pd_paycheck] += 15000;

				case 10:
					player_info[playerid][pd_paycheck] += 17000;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}

		case 3, 19:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 3000;

				case 2:
					player_info[playerid][pd_paycheck] += 3500;

				case 3:
					player_info[playerid][pd_paycheck] += 4000;

				case 4:
					player_info[playerid][pd_paycheck] += 4500;

				case 5:
					player_info[playerid][pd_paycheck] += 5000;

				case 6:
					player_info[playerid][pd_paycheck] += 5500;

				case 7:
					player_info[playerid][pd_paycheck] += 6000;

				case 8:
					player_info[playerid][pd_paycheck] += 6500;

				case 9:
					player_info[playerid][pd_paycheck] += 7000;

				case 10:
					player_info[playerid][pd_paycheck] += 7500;

				case 11:
					player_info[playerid][pd_paycheck] += 8000;

				case 12:
					player_info[playerid][pd_paycheck] += 8500;

				case 13:
					player_info[playerid][pd_paycheck] += 9000;

				case 14:
					player_info[playerid][pd_paycheck] += 9500;

				case 15:
					player_info[playerid][pd_paycheck] += 9900;

				case 16:
					player_info[playerid][pd_paycheck] += 10000;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}

		case 7:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 3000;

				case 2:
					player_info[playerid][pd_paycheck] += 6000;

				case 3:
					player_info[playerid][pd_paycheck] += 8000;

				case 4:
					player_info[playerid][pd_paycheck] += 10000;

				case 5:
					player_info[playerid][pd_paycheck] += 16000;

				case 6:
					player_info[playerid][pd_paycheck] += 21000;

				case 7:
					player_info[playerid][pd_paycheck] += 22000;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}

		case 22:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 3500;

				case 2:
					player_info[playerid][pd_paycheck] += 4000;

				case 3:
					player_info[playerid][pd_paycheck] += 4500;

				case 4:
					player_info[playerid][pd_paycheck] += 5000;

				case 5:
					player_info[playerid][pd_paycheck] += 5500;

				case 6:
					player_info[playerid][pd_paycheck] += 6000;

				case 7:
					player_info[playerid][pd_paycheck] += 6500;

				case 8:
					player_info[playerid][pd_paycheck] += 7000;

				case 9:
					player_info[playerid][pd_paycheck] += 7500;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}

		case 11:
		{
			switch(player_info[playerid][pd_rank])
			{
				case 0:
					player_info[playerid][pd_paycheck] += 0;

				case 1:
					player_info[playerid][pd_paycheck] += 3000;

				case 2:
					player_info[playerid][pd_paycheck] += 3500;

				case 3:
					player_info[playerid][pd_paycheck] += 4000;

				case 4:
					player_info[playerid][pd_paycheck] += 4500;

				case 5:
					player_info[playerid][pd_paycheck] += 5000;

				case 6:
					player_info[playerid][pd_paycheck] += 5500;

				case 7:
					player_info[playerid][pd_paycheck] += 6000;

				case 8:
					player_info[playerid][pd_paycheck] += 6500;

				case 9:
					player_info[playerid][pd_paycheck] += 7000;

				case 10:
					player_info[playerid][pd_paycheck] += 7500;

				default:
					player_info[playerid][pd_paycheck] = 0;
			}
		}
	}


	if(player_info[playerid][pd_faction] == F_NONE)
	{
		if(player_info[playerid][pd_rank] == 0)
			player_info[playerid][pd_paycheck] = 0;
	}


	if(player_info[playerid][pd_faction] != F_NONE)
	{
		if(faction_bank[8] <= 0)
		{
			if(!IsPlayerTaxFree(playerid))
			{
				player_info[playerid][pd_paycheck] = 0;


				SendClientMessage(playerid, CRED, "Казна мэрии пуста. Выплат нет");
			}
		}
	}


	return 1;
}



CMD:payday(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] >= 7)
		return RunPayday();

	return 1;
}
