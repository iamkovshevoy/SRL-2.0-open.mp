#if defined _srl_job_trucker_included
	#endinput
#endif
#define _srl_job_trucker_included

#include <YSI_Coding\y_hooks>

new raw_material_prices[] =
{
	400, 500, 600, 700, 800
};



hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= trucker_vehicles[0])
	{
		if(entered_vehicle <= trucker_vehicles[8])
		{
			if(player_info[playerid][pd_job] == JOB_TRUCKER && player_info[playerid][pd_faction] == F_NONE)
			{
				if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 403)
				{
					if(player_info[playerid][pd_trucker_level] < 5)
					{
						SendClientMessage(playerid, CGRADD, "Для этой машины необходим 5 навык дальнобойщика.");
						RemovePlayerFromVehicleAC(playerid);

						return Y_HOOKS_BREAK_RETURN_0;
					}
				}


				if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 515)
				{
					if(player_info[playerid][pd_trucker_level] < 15)
					{
						SendClientMessage(playerid, CGRADD, "Для этой машины необходим 15 навык дальнобойщика.");
						RemovePlayerFromVehicleAC(playerid);

						return Y_HOOKS_BREAK_RETURN_0;
					}
				}


				if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 515)
				{
					if(player_info[playerid][pd_trucker_level] < 25)
					{
						SendClientMessage(playerid, CGRADD, "Для этой машины необходим 25 навык дальнобойщика.");
						RemovePlayerFromVehicleAC(playerid);

						return Y_HOOKS_BREAK_RETURN_0;
					}
				}


				if(rented_vehicle[playerid] != GetPlayerVehicleID(playerid))
				{
					TogglePlayerControllable(playerid, false);
					Dialog_Open(
						playerid,
						Dialog:RentCar,
						DIALOG_STYLE_MSGBOX,
						"{30C3F0}Аренда:",
						"{FFFFFF}Стоимость аренды {00FC08}$1000.\n{FFFFFF}Желаете арендовать?",
						BUTTON_YES,
						BUTTON_NO
					);
				}
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(player_info[playerid][pd_job] == JOB_TRUCKER)
	{
		if(trucker_cargo_type[playerid] != 0)
		{
			RemoveVehicle(trucker_trailer[playerid]);


			trucker_trailer[playerid] = NO_TARGET;
			trucker_cargo_type[playerid] = 0;
			trucker_cargo_weight[playerid] = 0;
			trucker_cargo_cost[playerid] = 0;
			trucker_cargo_income[playerid] = 0;
		}
	}

	return 1;
}


hook OnPlayerDisconnect(playerid, reason)
{
	if(trucker_cargo_type[playerid] != 0)
		RemoveVehicle(trucker_trailer[playerid]);

	return 1;
}



CMD:tunload(playerid, const params[])
{
	new
		string[160],
		vehicle_id = GetPlayerVehicleID(playerid);

	if(player_info[playerid][pd_job] != JOB_TRUCKER)
		return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");


	if(!IsPlayerNearFactory(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы находитесь не в порту.");


	if(trucker_cargo_type[playerid] == 0)
		return SendClientMessage(playerid, CGRADD, "Ваша фура не загружена.");


	if(!IsTruck(vehicle_id))
		return SendClientMessage(playerid, CGRADD, "Вы находитесь не в фуре.");


	new
		random_spawn = random(sizeof raw_material_prices),
		price = raw_material_prices[random_spawn],
		Float:car_x,
		Float:car_y,
		Float:car_z;

	GetVehiclePos(trucker_trailer[playerid], car_x, car_y, car_z);

	if(!IsPlayerInRangeOfPoint(playerid, 40, car_x, car_y, car_z))
		return SendClientMessage(playerid, CGRADD, "Рядом с вами нет вашего прицепа");


	if(IsPlayerInRangeOfPoint(playerid, 30.0, 2768.8652, -2456.3130, 13.6432))
	{
		switch(trucker_cargo_type[playerid])
		{
			case 1:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[8];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				factory_prices[8] = price;

				format(
					string,
					sizeof string,
					"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[6],
					factory_prices[7],
					factory_prices[8]
				);
				Update3DText(cargo_labels[6], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}

			case 2:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[6];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				factory_prices[6] = price;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				format(
					string,
					sizeof string,
					"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[6],
					factory_prices[7],
					factory_prices[8]
				);
				Update3DText(cargo_labels[6], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}

			case 3:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[7];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				factory_prices[7] = price;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				format(
					string,
					sizeof string,
					"Порт ЛС\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[6],
					factory_prices[7],
					factory_prices[8]
				);
				Update3DText(cargo_labels[6], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}
		}
	}

	else if(IsPlayerInRangeOfPoint(playerid, 30.0, -1731.2516, 118.7760, 3.5547))
	{
		switch(trucker_cargo_type[playerid])
		{
			case 1:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[11];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				factory_prices[11] = price;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				format(
					string,
					sizeof string,
					"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[9],
					factory_prices[10],
					factory_prices[11]
				);
				Update3DText(cargo_labels[7], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}

			case 2:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[9];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				factory_prices[9] = price;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				format(
					string,
					sizeof string,
					"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[9],
					factory_prices[10],
					factory_prices[11]
				);
				Update3DText(cargo_labels[7], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}

			case 3:
			{
				new payment = trucker_cargo_weight[playerid] * factory_prices[10];

				SendClientMessage(
					playerid,
					0x00CA65AA,
					"Вы доставили %i т. груза, на сумму $%i",
					trucker_cargo_weight[playerid],
					payment
				);
				GivePlayerMoneyAC(playerid, payment);
				RemoveVehicle(trucker_trailer[playerid]);


				trucker_trailer[playerid] = NO_TARGET;
				trucker_cargo_type[playerid] = 0;
				trucker_cargo_weight[playerid] = 0;
				factory_prices[10] = price;
				trucker_cargo_income[playerid] = payment;

				if(trucker_cargo_income[playerid] > trucker_cargo_cost[playerid])
				{
					new exp = trucker_cargo_income[playerid] - trucker_cargo_cost[playerid];

					player_info[playerid][pd_trucker_exp] += exp;
					trucker_cargo_income[playerid] = 0;
					trucker_cargo_cost[playerid] = 0;
				}


				format(
					string,
					sizeof string,
					"Порт SF\nНефть: %i\nУголь: %i\nДерево: %i",
					factory_prices[9],
					factory_prices[10],
					factory_prices[11]
				);
				Update3DText(cargo_labels[7], CYELLOW, string);


				if(player_info[playerid][pd_trucker_exp] >= 20000)
				{
					player_info[playerid][pd_trucker_level] += 1;
					player_info[playerid][pd_trucker_exp] = 0;
				}
			}
		}
	}

	else
		return 1;


	return 1;
}


CMD:tload(playerid, const params[])
{
	new
		string[160],
		vehicle_id = GetPlayerVehicleID(playerid);

	if(player_info[playerid][pd_job] != JOB_TRUCKER)
		return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");


	if(!IsTruck(vehicle_id))
		return SendClientMessage(playerid, CGRADD, "Вы не в фуре.");


	if(trucker_cargo_type[playerid] != 0)
	{
		RemoveVehicle(trucker_trailer[playerid]);


		trucker_trailer[playerid] = NO_TARGET;
		trucker_cargo_type[playerid] = 0;
		trucker_cargo_weight[playerid] = 0;


		SendClientMessage(playerid, CREDD, "Вы разгрузили свою фуру.");


		return 1;
	}


	new ammo;

	if(sscanf(params, "i", ammo))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /tload [тонны]");


	if(ammo < 1)
		return SendClientMessage(playerid, CGRADD, "Слишком мало товара, ваш миним 1 тонна.");


	if(ammo > 40)
		return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 40 т.");


	switch(player_info[playerid][pd_trucker_level])
	{
		case 1:
		{
			if(ammo > 7)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 7 т.");
		}

		case 2:
		{
			if(ammo > 8)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 8 т.");
		}

		case 3:
		{
			if(ammo > 9)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 9 т.");
		}

		case 4:
		{
			if(ammo > 10)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 10 т.");
		}

		case 5:
		{
			if(ammo > 11)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 11 т.");
		}

		case 6:
		{
			if(ammo > 12)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 12 т.");
		}

		case 7:
		{
			if(ammo > 13)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 13 т.");
		}

		case 8:
		{
			if(ammo > 14)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 14 т.");
		}

		case 9:
		{
			if(ammo > 15)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 15 т.");
		}

		case 10:
		{
			if(ammo > 16)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 16 т.");
		}

		case 11:
		{
			if(ammo > 17)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 17 т.");
		}

		case 12:
		{
			if(ammo > 18)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 18 т.");
		}

		case 13:
		{
			if(ammo > 19)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 19 т.");
		}

		case 14:
		{
			if(ammo > 20)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 20 т.");
		}

		case 15:
		{
			if(ammo > 21)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 21 т.");
		}

		case 16:
		{
			if(ammo > 22)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 22 т.");
		}

		case 17:
		{
			if(ammo > 23)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 23 т.");
		}

		case 18:
		{
			if(ammo > 24)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 24 т.");
		}

		case 19:
		{
			if(ammo > 25)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 25 т.");
		}

		case 20:
		{
			if(ammo > 26)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 26 т.");
		}

		case 21:
		{
			if(ammo > 27)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 27 т.");
		}

		case 22:
		{
			if(ammo > 28)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 28 т.");
		}

		case 23:
		{
			if(ammo > 29)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 29 т.");
		}

		case 24:
		{
			if(ammo > 30)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 30 т.");
		}

		case 25:
		{
			if(ammo > 31)
				return SendClientMessage(playerid, CGRADD, "Слишком много товара, ваш максимум 31 т.");
		}
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, 241.7575, 1419.3497, 11.2011))
	{
		new price = ammo * factory_prices[0];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[0])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicleEx(
			584,
			241.7575,
			1419.3497,
			11.2011,
			268.1468,
			-1,
			-1,
			VEHICLE_RESPAWN_TIME
		);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 2;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[0] < 700)
			factory_prices[0] += 100;


		if(factory_prices[1] > 300)
			factory_prices[1] -= 100;


		format(string, sizeof string, "Нефтезавод №1\nЦена груза: %i", factory_prices[0]);
		Update3DText(cargo_labels[1], CYELLOW, string);
		format(string, sizeof string, "Нефтезавод №2\nЦена груза: %i", factory_prices[1]);
		Update3DText(cargo_labels[0], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1054.3276, -666.5637, 31.8767))
	{
		new price = ammo * factory_prices[1];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[1])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicle(584, -1058.1694, -666.1717, 35.5817, 270.2108, -1, -1);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 2;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[1] < 700)
			factory_prices[1] += 100;


		if(factory_prices[0] > 300)
			factory_prices[0] -= 100;


		format(string, sizeof string, "Нефтезавод №2\nЦена груза: %i", factory_prices[1]);
		Update3DText(cargo_labels[0], CYELLOW, string);
		format(string, sizeof string, "Нефтезавод №1\nЦена груза: %i", factory_prices[0]);
		Update3DText(cargo_labels[1], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, 616.9144, 866.3604, -43.1012))
	{
		new price = ammo * factory_prices[2];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[2])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicleEx(
			450,
			616.9144,
			866.3604,
			-43.1012,
			185.3264,
			-1,
			-1,
			VEHICLE_RESPAWN_TIME
		);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 3;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[2] < 700)
			factory_prices[2] += 100;


		if(factory_prices[3] > 300)
			factory_prices[3] -= 100;


		format(string, sizeof string, "Склад угля №1\nЦена груза: %i", factory_prices[2]);
		Update3DText(cargo_labels[2], CYELLOW, string);
		format(string, sizeof string, "Склад угля №2\nЦена груза: %i", factory_prices[3]);
		Update3DText(cargo_labels[3], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1861.2662, -1718.8777, 21.4555))
	{
		new price = ammo * factory_prices[3];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[3])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicleEx(
			450,
			-1861.2662,
			-1718.8777,
			21.4555,
			130.7105,
			-1,
			-1,
			VEHICLE_RESPAWN_TIME
		);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 3;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[3] < 700)
			factory_prices[3] += 100;


		if(factory_prices[2] > 300)
			factory_prices[2] -= 100;


		format(string, sizeof string, "Склад угля №2\nЦена груза: %i", factory_prices[3]);
		Update3DText(cargo_labels[3], CYELLOW, string);
		format(string, sizeof string, "Склад угля №1\nЦена груза: %i", factory_prices[2]);
		Update3DText(cargo_labels[2], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, -456.4370, -51.9487, 59.6065))
	{
		new price = ammo * factory_prices[4];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[4])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicleEx(
			450,
			-456.4370,
			-51.9487,
			59.6065,
			181.9260,
			-1,
			-1,
			VEHICLE_RESPAWN_TIME
		);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 1;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[4] < 700)
			factory_prices[4] += 100;


		if(factory_prices[5] > 300)
			factory_prices[5] -= 100;


		format(string, sizeof string, "Лесопилка №1\nЦена груза: %i", factory_prices[4]);
		Update3DText(cargo_labels[4], CYELLOW, string);
		format(string, sizeof string, "Лесопилка №2\nЦена груза: %i", factory_prices[5]);
		Update3DText(cargo_labels[5], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	if(IsPlayerInRangeOfPoint(playerid, 20.0, -1969.3839, -2434.8350, 30.3387))
	{
		new price = ammo * factory_prices[5];

		if(player_info[playerid][pd_cash] < ammo * factory_prices[5])
			return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


		trucker_trailer[playerid] = AddStaticVehicleEx(
			450,
			-1969.3839,
			-2434.8350,
			30.3387,
			141.5553,
			-1,
			-1,
			VEHICLE_RESPAWN_TIME
		);
		trucker_cargo_weight[playerid] = ammo;
		trucker_cargo_type[playerid] = 1;


		GivePlayerMoneyAC(playerid, -price);
		SendClientMessage(
			playerid,
			0x00D535AA,
			"Загружено %i тонн(ы) груза, на сумму $%i. Разгрузиться можно в порту: /tunload",
			ammo,
			price
		);


		if(factory_prices[5] < 700)
			factory_prices[5] += 100;


		if(factory_prices[4] > 300)
			factory_prices[4] -= 100;


		format(string, sizeof string, "Лесопилка №2\nЦена груза: %i", factory_prices[5]);
		Update3DText(cargo_labels[5], CYELLOW, string);
		format(string, sizeof string, "Лесопилка №1\nЦена груза: %i", factory_prices[4]);
		Update3DText(cargo_labels[4], CYELLOW, string);


		trucker_cargo_income[playerid] = 0;
		trucker_cargo_cost[playerid] = price;
	}


	return 1;
}


CMD:tskill(playerid, const params[])
{
	new
		text[15],
		text2[15],
		text3[15];

	switch(trucker_cargo_type[playerid])
	{
		case 0:
			text = "Пустой";

		case 1:
			text = "Дерево";

		case 2:
			text = "Нефть";

		case 3:
			text = "Уголь";
	}


	switch(player_info[playerid][pd_trucker_level])
	{
		case 1..14:
			text2 = "31";

		case 15..24:
			text2 = "45";

		case 25..30:
			text2 = "50";
	}


	switch(player_info[playerid][pd_trucker_level])
	{
		case 1:
			text3 = "7";

		case 2:
			text3 = "8";

		case 3:
			text3 = "9";

		case 4:
			text3 = "10";

		case 5:
			text3 = "11";

		case 6:
			text3 = "12";

		case 7:
			text3 = "13";

		case 8:
			text3 = "14";

		case 9:
			text3 = "15";

		case 10:
			text3 = "16";

		case 11:
			text3 = "17";

		case 12:
			text3 = "18";

		case 13:
			text3 = "19";

		case 14:
			text3 = "20";

		case 15:
			text3 = "21";

		case 16:
			text3 = "22";

		case 17:
			text3 = "23";

		case 18:
			text3 = "24";

		case 19:
			text3 = "25";

		case 20:
			text3 = "26";

		case 21:
			text3 = "27";

		case 22:
			text3 = "28";

		case 23:
			text3 = "29";

		case 24:
			text3 = "30";

		case 25:
			text3 = "31";
	}


	if(player_info[playerid][pd_job] != JOB_TRUCKER)
		return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");


	if(!IsTruck(GetPlayerVehicleID(playerid)))
	{
		new menu_text[100];

		format(
			menu_text,
			sizeof menu_text,
			"Навык:\n\tLVL:%i\n\tEXP:%i/20000\nФура:\nВы не арендуете грузовик.",
			player_info[playerid][pd_trucker_level],
			player_info[playerid][pd_trucker_exp]
		);
		Dialog_Message(playerid, "{30C3F0}Информация:", menu_text, BUTTON_OK);

		return 1;
	}


	new menu_text[300];

	format(
		menu_text,
		sizeof menu_text,
		"Навык:\n\tLVL:%i\n\tEXP:%i/20000\nФура:\n\tМакс. Груз: %sт.\n\tЗагружено: %iт. из %sт.\nГруз: %s",
		player_info[playerid][pd_trucker_level],
		player_info[playerid][pd_trucker_exp],
		text3,
		trucker_cargo_weight[playerid],
		text2,
		text
	);
	Dialog_Message(playerid, "{30C3F0}Информация:", menu_text, BUTTON_OK);


	return 1;
}


CMD:tmonitor(playerid, const params[])
{
	if(player_info[playerid][pd_job] != JOB_TRUCKER)
		return SendClientMessage(playerid, CGRADD, "Вы не дальнобойщик.");


	if(!IsPlayerNearMaterialsDepot(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы должны находиться на каком либо из заводов.");


	new menu_text[440];

	format(
		menu_text,
		sizeof menu_text,
		"Заводы:\nНефтезавод №1. Цена 1т.:\n\t%i\nНефтезавод №2. Цена 1т.:\n\t%i\nСклад угля №1. Цена 1т.:\n\t%i\nСклад угля №2. Цена 1т.:\n\t%i\nЛесопилка №1. Цена 1т.:\n\t%i\nЛесопилка №2. Цена 1т.:\n\t%i\nПорты:\nПорты ЛС, Цена 1т.:\n\tНефть: %i\n\tУголь: %i\n\tДерево: %i\nПорты CФ, Цена 1т.:\n\n\tНефть: %i\n\tУголь: %i\n\tДерево: %i",
		factory_prices[0],
		factory_prices[1],
		factory_prices[2],
		factory_prices[3],
		factory_prices[4],
		factory_prices[5],
		factory_prices[6],
		factory_prices[7],
		factory_prices[8],
		factory_prices[9],
		factory_prices[10],
		factory_prices[11]
	);
	Dialog_Message(playerid, "{30C3F0}Мониторинг цен:", menu_text, BUTTON_HIDE);


	return 1;
}
