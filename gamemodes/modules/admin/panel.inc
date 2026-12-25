#if defined _srl_admin_panel_included
	#endinput
#endif
#define _srl_admin_panel_included

new radio_enabled = 0;



stock ShutdownGameMode()
{
	KillTimer(business_war_timer);
	KillTimer(gang_zone_timer);
	KillTimer(capture_timer);
	KillTimer(paintball_timer);
	KillTimer(race_timer);
	KillTimer(processor_timer);
	KillTimer(countdown_timer);
	KillTimer(minimap_timer);
	GameModeExit();

	return 1;
}



DialogCreate:AdminPanel(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminPanel,
		DIALOG_STYLE_LIST,
		"{F02943}Административная панель:",
		"- Раздел разработчика\n- Система выборов губернатора\n- Команды администратора\n- OFFLINE: Посадить игрока в присон\n- OFFLINE: Снять игрока с лидерки\n- Начать пейнтбол \n- Начать гонку\n- Очистить всем чат\n- Баланс организаций\n- RADIO [ON/OFF]\n- Мажоры",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:AdminPanel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_admin_level] < 7)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			Dialog_Show(playerid, Dialog:DeveloperPanel);
		}

		case 8:
		{
			if(player_info[playerid][pd_admin_level] < 7)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			Dialog_Show(playerid, Dialog:CheckBalance);


			return 1;
		}

		case 2:
			Dialog_Show(playerid, Dialog:AdminCommands);

		case 3:
		{
			if(player_info[playerid][pd_admin_level] < 2)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			Dialog_Open(
				playerid,
				Dialog:AdminJail,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Посадить в присон:",
				"Введите ник игрока в строчку ниже:",
				"Посадить",
				BUTTON_CANCEL
			);


			return 1;
		}

		case 4:
		{
			if(player_info[playerid][pd_admin_level] < 5)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			Dialog_Open(
				playerid,
				Dialog:AdminRemoveLeader,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Снять с лидерки:",
				"Введите ник игрока в строчку ниже:",
				"Снять",
				BUTTON_CANCEL
			);


			return 1;
		}

		case 5:
			callcmd::apaint(playerid, "");

		case 6:
			callcmd::arace(playerid, "");

		case 7:
			callcmd::clearchat(playerid, "");

		case 1:
		{
			if(player_info[playerid][pd_admin_level] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


			Dialog_Show(playerid, Dialog:ElectionSystem);
		}

		case 10:
			callcmd::richmans(playerid, "");

		case 9:
		{
			if(radio_enabled == 0)
			{
				format(
					string,
					sizeof string,
					"Админ %s[%i] отключил доступ к радио онлайн",
					PlayerName(playerid),
					playerid
				);
				SendAdminMessage(CORANGE, string, 1);


				radio_enabled = 1;


				return 1;
			}
			else
			{
				format(
					string,
					sizeof string,
					"Админ %s[%i] включил доступ к радио онлайн",
					PlayerName(playerid),
					playerid
				);
				SendAdminMessage(CORANGE, string, 1);


				radio_enabled = 0;


				return 1;
			}
		}
	}


	return 1;
}


DialogCreate:DeveloperPanel(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:DeveloperPanel,
		DIALOG_STYLE_LIST,
		"{F02943}Раздел разработчика:",
		"- Активировать рестарт\n- Общая статистика сервера\n- Продажа домов / бизнесов\n- Сохранение файлов",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:DeveloperPanel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::apanel(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			restart_time = 130;


			SendClientMessage(playerid, CBLUEE, "Рестарт произойдёт через 2 минуты");
		}

		case 1:
			callcmd::serverstat(playerid, "");

		case 2:
			Dialog_Show(playerid, Dialog:ChooseAction);

		case 3:
			callcmd::saveall(playerid, "");
	}


	return 1;
}


DialogResponse:AdminRemoveLeader(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return callcmd::apanel(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:AdminRemoveLeader,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Снять с лидерки:",
			"Введите ник игрока в строчку ниже:",
			"Снять",
			BUTTON_CANCEL
		);
	}


	new online_name[MAX_PLAYER_NAME];

	foreach(new i : Player)
	{
		GetPlayerName(i, online_name, MAX_PLAYER_NAME);

		if(!strcmp(inputtext, online_name, true))
			return SendClientMessage(playerid, CGRADD, "Данный игрок в сети, используйте /uval");
	}


	if(!Account_Exists(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:AdminRemoveLeader,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"Данный аккаунт не существует:",
			"Снять",
			BUTTON_CANCEL
		);
	}


	new account = Account_Open(inputtext);

	Account_SetInt(account, "leader", 0);
	Account_SetInt(account, "faction", 0);
	Account_SetInt(account, "faction_rank", 0);
	Account_SetInt(account, "login_notice", 4);
	Account_Close(account);
	format(string, sizeof string, "[OFFLEADER]: Админ %s снял лидерку с %s", PlayerName(playerid), inputtext);
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}


DialogCreate:ChooseAction(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ChooseAction,
		DIALOG_STYLE_LIST,
		"{30C3F0}Выберите действие:",
		"- Продать все дома\n- Распределить все дома по классам\n- Распределить дома по интеръерам\n- Продать все бизнесы\n- Продать все заправки",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:ChooseAction(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::apanel(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			new found;

			for(new h = 0; h < sizeof house_info; h++)
			{
				if(house_info[h][hd_owned] == 1)
				{
					found++;
					house_info[h][hd_owned] = 0;

					strmid(house_info[h][hd_owner], "The State", 0, strlen("The State"), 255);
				}
			}


			if(found == 0)
				return SendClientMessage(playerid, CGRADD, "Все дома уже проданы");


			UpdateHouses();
			SendClientMessage(playerid, CYELLOW, "[R]: Все дома были проданы. Владельцы небыли сняты");


			return 1;
		}

		case 1:
		{
			SendClientMessage(playerid, CYELLOW, "[R]: Все дома распределены по классам.");


			for(new h = 0; h < sizeof house_info; h++)
			{
				if(house_info[h][hd_price] <= 300000)
					house_info[h][hd_class] = 0;


				if(house_info[h][hd_price] >= 500000)
					house_info[h][hd_class] = 1;


				if(house_info[h][hd_price] >= 2000000)
					house_info[h][hd_class] = 2;


				if(house_info[h][hd_price] >= 3000000)
					house_info[h][hd_class] = 3;


				if(house_info[h][hd_price] > 5000000)
					house_info[h][hd_class] = 4;
			}


			return 1;
		}

		case 2:
		{
			for(new h = 0; h < sizeof house_info; h++)
			{
				new house_class = house_info[h][hd_class];

				if(house_class == 0)
				{
					house_info[h][hd_interior] = 10;
					house_info[h][hd_exit][0] = 2261.3103;
					house_info[h][hd_exit][1] = -1136.4467;
					house_info[h][hd_exit][2] = 1050.6328;
				}


				if(house_class == 0)
				{
					if(house_info[h][hd_price] >= 100000)
					{
						house_info[h][hd_interior] = 5;
						house_info[h][hd_exit][0] = 2233.5161;
						house_info[h][hd_exit][1] = -1115.2629;
						house_info[h][hd_exit][2] = 1050.8828;
					}
				}


				if(house_class == 0)
				{
					if(house_info[h][hd_price] >= 150000)
					{
						house_info[h][hd_interior] = 1;
						house_info[h][hd_exit][0] = 222.7442;
						house_info[h][hd_exit][1] = 1287.6396;
						house_info[h][hd_exit][2] = 1082.1406;
					}
				}


				if(house_class == 0)
				{
					if(house_info[h][hd_price] >= 250000)
					{
						house_info[h][hd_interior] = 1;
						house_info[h][hd_exit][0] = 2217.6121;
						house_info[h][hd_exit][1] = -1076.4684;
						house_info[h][hd_exit][2] = 1050.4844;
					}
				}


				if(house_class == 0)
				{
					if(house_info[h][hd_price] >= 300000)
					{
						house_info[h][hd_interior] = 10;
						house_info[h][hd_exit][0] = 2261.3103;
						house_info[h][hd_exit][1] = -1136.4467;
						house_info[h][hd_exit][2] = 1050.6328;
					}
				}


				if(house_class == 1)
				{
					house_info[h][hd_interior] = 2;
					house_info[h][hd_exit][0] = 225.9761;
					house_info[h][hd_exit][1] = 1239.9126;
					house_info[h][hd_exit][2] = 1082.1406;
				}


				if(house_class == 1)
				{
					if(house_info[h][hd_price] >= 400000)
					{
						house_info[h][hd_interior] = 9;
						house_info[h][hd_exit][0] = 260.7996;
						house_info[h][hd_exit][1] = 1237.2324;
						house_info[h][hd_exit][2] = 1084.2578;
					}
				}


				if(house_class == 2)
				{
					house_info[h][hd_interior] = 10;
					house_info[h][hd_exit][0] = 23.8334;
					house_info[h][hd_exit][1] = 1340.4812;
					house_info[h][hd_exit][2] = 1084.3750;
				}


				if(house_class == 2)
				{
					if(house_info[h][hd_price] >= 1000000)
					{
						house_info[h][hd_interior] = 2;
						house_info[h][hd_exit][0] = 2237.2451;
						house_info[h][hd_exit][1] = -1081.5953;
						house_info[h][hd_exit][2] = 1049.0234;
					}
				}


				if(house_class == 2)
				{
					if(house_info[h][hd_price] >= 2000000)
					{
						house_info[h][hd_interior] = 15;
						house_info[h][hd_exit][0] = 295.3906;
						house_info[h][hd_exit][1] = 1472.3273;
						house_info[h][hd_exit][2] = 1080.2578;
					}
				}


				if(house_class == 3)
				{
					house_info[h][hd_interior] = 4;
					house_info[h][hd_exit][0] = -261.9759;
					house_info[h][hd_exit][1] = 1456.8844;
					house_info[h][hd_exit][2] = 1084.3672;
				}


				if(house_class == 3)
				{
					if(house_info[h][hd_price] >= 10000000)
					{
						house_info[h][hd_interior] = 9;
						house_info[h][hd_exit][0] = 83.0431;
						house_info[h][hd_exit][1] = 1322.2841;
						house_info[h][hd_exit][2] = 1083.8662;
					}
				}


				if(house_class == 4)
				{
					house_info[h][hd_interior] = 12;
					house_info[h][hd_exit][0] = 2324.5422;
					house_info[h][hd_exit][1] = -1149.0509;
					house_info[h][hd_exit][2] = 1050.7101;
				}
			}


			SendClientMessage(playerid, CYELLOW, "[R]: Все дома распределены по интеръерам");
		}

		case 3:
		{
			new found;

			for(new i = 0; i < sizeof business_info; i++)
			{
				if(business_info[i][bd_owned] != 0)
				{
					found++;


					ResetBusiness(i);
				}
			}


			if(found == 0)
				return SendClientMessage(playerid, CGRADD, "Все бизнесы уже проданы");


			SendClientMessage(playerid, CYELLOW, "[R]: Все бизнесы были проданы. Владельцы небыли сняты");
		}

		case 4:
		{
			new found;

			for(new i = 0; i < sizeof fuel_station_info; i++)
			{
				if(fuel_station_info[i][fsd_owned] != 0)
				{
					found++;


					ResetFuelStation(i);
				}
			}


			if(found == 0)
				return SendClientMessage(playerid, CGRADD, "Все заправки уже проданы");


			SendClientMessage(playerid, CYELLOW, "[R]: Все заправки были проданы. Владельцы небыли сняты");
		}
	}


	return 1;
}


DialogResponse:TeleportA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	teleport_grace_time[playerid] = 7;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:TeleportB);

		case 1:
		{
			SetPlayerPosAC(playerid, -1966.2202, 138.1273, 27.6875);
			SetPlayerInterior(playerid, 0);
		}

		case 2:
		{
			SetPlayerPosAC(playerid, 1475.9197, -1768.0853, 18.7958);
			SetPlayerInterior(playerid, 0);
		}

		case 3:
		{
			SetPlayerPosAC(playerid, 1188.9264, -1326.2562, 13.5674);
			SetPlayerInterior(playerid, 0);
		}

		case 4:
		{
			SetPlayerPosAC(playerid, -1863.3453, -1562.9989, 21.7500);
			SetPlayerInterior(playerid, 0);
		}

		case 5:
		{
			SetPlayerPosAC(playerid, 2182.6470, -2276.5984, 13.5337);
			SetPlayerInterior(playerid, 0);
		}

		case 6:
		{
			SetPlayerPosAC(playerid, 2201.7083, -1697.3547, 13.6818);
			SetPlayerInterior(playerid, 0);
		}

		case 7:
		{
			SetPlayerPosAC(playerid, -2042.7015, -92.3698, 35.1718);
			SetPlayerInterior(playerid, 0);
		}

		case 8:
		{
			SetPlayerPosAC(playerid, -1077.7568, -2305.7173, 52.3192);
			SetPlayerInterior(playerid, 0);
		}

		case 9:
		{
			SetPlayerPosAC(playerid, 1727.3346, -1634.3112, 20.2161);
			SetPlayerInterior(playerid, 0);
		}

		case 10:
		{
			SetPlayerPosAC(playerid, 1793.4021, -1289.7921, 13.5715);
			SetPlayerInterior(playerid, 0);
		}

		case 11:
		{
			SetPlayerPosAC(playerid, 1416.4756, -1698.6932, 13.5395);
			SetPlayerInterior(playerid, 0);
		}

		case 12:
		{
			SetPlayerPosAC(playerid, 82.1025, 1920.3364, 17.6807);
			SetPlayerInterior(playerid, 0);
		}

		case 13:
		{
			SetPlayerPosAC(playerid, 2015.9565, 1017.2611, 996.8750);
			SetPlayerInterior(playerid, 0);
		}

		case 14:
		{
			SetPlayerPosAC(playerid, 1359.0708, -1278.9153, 13.3582);
			SetPlayerInterior(playerid, 0);
		}

		case 15:
		{
			SetPlayerPosAC(playerid, -1336.3948, 466.9529, 7.1875);
			SetPlayerInterior(playerid, 0);
		}

		case 16:
		{
			SetPlayerPosAC(playerid, 320.1389, 1952.5820, 17.6406);
			SetPlayerInterior(playerid, 0);
		}

		case 17:
		{
			SetPlayerPosAC(playerid, 1630.3284, -1150.3087, 24.0703);
			SetPlayerInterior(playerid, 0);
		}

		case 18:
		{
			SetPlayerPosAC(playerid, 1959.5488, -2180.7593, 13.5469);
			SetPlayerInterior(playerid, 0);
		}

		case 19:
		{
			SetPlayerPosAC(playerid, -106.9140, -1133.2681, 1.5156);
			SetPlayerInterior(playerid, 0);
		}

		case 20:
		{
			SetPlayerPosAC(playerid, 1559.5801, -1253.9790, 277.8798);
			SetPlayerInterior(playerid, 0);
		}

		case 21:
		{
			SetPlayerPosAC(playerid, 523.9570, -1812.8896, 6.5781);
			SetPlayerInterior(playerid, 0);
		}

		case 22:
		{
			SetPlayerPosAC(playerid, -1981.3750, 261.1596, 35.1719);
			SetPlayerInterior(playerid, 0);
		}

		case 23:
		{
			SetPlayerPosAC(playerid, 1171.8092, 1369.0092, 10.8203);
			SetPlayerInterior(playerid, 0);
		}
	}


	SetPlayerVirtualWorld(playerid, 0);


	return 1;
}


DialogCreate:TeleportB(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:TeleportB,
		DIALOG_STYLE_LIST,
		"{30C3F0}Выберите место:",
		"LSPD\nFBI\nАрмия SF\nБайкеры\nLCN\nЯкудза\nМэрия\nNEWS\nSFPD\nBallas\nVagos\nRM\nGrove\nAzteck\nRifa\nАрмия LV\nLVPD\nБольница",
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:TeleportB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::tp(playerid, "");


	teleport_grace_time[playerid] = 7;


	switch(listitem)
	{
		case 0:
			SetPlayerPosAC(playerid, 1568.4552, -1694.0969, 5.8906);

		case 1:
			SetPlayerPosAC(playerid, -330.6942, 1533.1934, 75.3594);

		case 2:
			SetPlayerPosAC(playerid, -1345.6444, 495.8506, 11.2027);

		case 3:
			SetPlayerPosAC(playerid, -85.4185, 1373.6143, 10.2734);

		case 4:
			SetPlayerPosAC(playerid, 1132.0187, -2035.0857, 69.0078);

		case 5:
			SetPlayerPosAC(playerid, 1460.2635, 2779.1284, 10.8203);

		case 6:
			SetPlayerPosAC(playerid, 1482.1069, -1765.1715, 18.7958);

		case 7:
			SetPlayerPosAC(playerid, 644.8732, -1361.3556, 13.5920);

		case 8:
			SetPlayerPosAC(playerid, -1588.8691, 716.3770, -5.2422);

		case 9:
			SetPlayerPosAC(playerid, 2084.9126, -1166.0353, 25.1209);

		case 10:
			SetPlayerPosAC(playerid, 2253.3408, -1031.1418, 56.4093);

		case 11:
			SetPlayerPosAC(playerid, 947.8230, 1732.9984, 8.8516);

		case 12:
			SetPlayerPosAC(playerid, 2494.2664, -1679.5405, 13.3384);

		case 13:
			SetPlayerPosAC(playerid, 1680.7236, -2111.6501, 13.5469);

		case 14:
			SetPlayerPosAC(playerid, 2178.8083, -1807.5308, 13.3731);

		case 15:
			SetPlayerPosAC(playerid, 203.5311, 1899.7733, 17.6406);

		case 16:
			SetPlayerPosAC(playerid, 2292.4924, 2450.7566, 10.8203);

		case 17:
			SetPlayerPosAC(playerid, 1176.4341, -1325.2682, 14.0211);
	}


	SetPlayerInterior(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);


	return 1;
}



CMD:apanel(playerid, const params[])
{
	if(player_info[playerid][pd_admin_level] >= 1)
		return Dialog_Show(playerid, Dialog:AdminPanel);

	return 1;
}
