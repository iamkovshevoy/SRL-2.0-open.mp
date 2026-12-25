#if defined _srl_job_school_included
	#endinput
#endif
#define _srl_job_school_included

#include <YSI_Coding\y_hooks>

new instructor_count = 0;
new lesson_checkpoint[MAX_PLAYERS];


enum
{
	CHECKPOINT_1,
	CHECKPOINT_2,
	CHECKPOINT_3,
	CHECKPOINT_4,
	CHECKPOINT_5,
	CHECKPOINT_6,
	CHECKPOINT_7,
	CHECKPOINT_8,
	CHECKPOINT_9,
	CHECKPOINT_10,
	CHECKPOINT_11,
	CHECKPOINT_13,
	CHECKPOINT_14,
	CHECKPOINT_15,
	CHECKPOINT_16,
	CHECKPOINT_17,
	CHECKPOINT_18,
	CHECKPOINT_19,
	CHECKPOINT_20,
	CHECKPOINT_21,
	CHECKPOINT_22,
	CHECKPOINT_23,
	CHECKPOINT_24,
	CHECKPOINT_25,
	CHECKPOINT_26,
	CHECKPOINT_27,
	CHECKPOINT_28,
	CHECKPOINT_29,
	CHECKPOINT_30,
	CHECKPOINT_31,
	CHECKPOINT_32,
	CHECKPOINT_33,
	CHECKPOINT_34,
	CHECKPOINT_35,
	CHECKPOINT_36,
	CHECKPOINT_37,
	CHECKPOINT_38,
	CHECKPOINT_40,
	CHECKPOINT_41,
	CHECKPOINT_42,
	CHECKPOINT_43,
	CHECKPOINT_44,
	CHECKPOINT_45,
	CHECKPOINT_46,
	CHECKPOINT_47,
	CHECKPOINT_48,
	CHECKPOINT_49,
	CHECKPOINT_50,
	CHECKPOINT_51,
	CHECKPOINT_52,
	CHECKPOINT_53,
	CHECKPOINT_54,
	CHECKPOINT_55,
	CHECKPOINT_56,
	CHECKPOINT_57,
	CHECKPOINT_58,
	CHECKPOINT_59,
	CHECKPOINT_60,
	CHECKPOINT_61,
	CHECKPOINT_62,
	CHECKPOINT_63,
	CHECKPOINT_64,
	CHECKPOINT_65,
	CHECKPOINT_66
}


new const traffic_rules_text[] = "\
	{BFA1AD}1. Общие правила:{FFFFFF}\n\
	Обгон транспортного средства разрешен только с левой стороны,\n\
	при этом водители обязаны убедиться, что встречная полоса свободна на достаточном для обгона расстояние.\n\
	При ДТП водители обязаны позвонить в полицию, и дождаться ДПС\n\n\
	{BFA1AD}2. Скорость движения:\n\
	{FFFFFF}В пределах города разрешается движение транспортных средств со скоростью не более 50 км/ч.\n\
	В жилых зонах и на дворовых территориях не более 30 км/ч\n\n\
	{BFA1AD}3. Остановка и стоянка:\n\
	{FFFFFF}Остановка и стоянка транспортных средств разрешаются на правой стороне дороги на обочине.\n\
	В специальных отведённых для этого местах\n\n\
	{BFA1AD}4. ДПС:\n\
	{FFFFFF}При виде автомобиля с включённой сереной, водитель обязан сбавить скорость и прижаться к обочине.\n\
	Водитель обязан предъявить паспорт/лицензии, если тот попросил.";



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == misc_pickup[8])
	{
		return Dialog_Message(
			playerid,
			"{30C3F0}Информация",
			"{6DDB48}Стомость лицензий:\n- Морской транспорт - 5000$\n- Лицензия пилота - 10 000$\n- Лицензия на оружие - 50 000$\n- Лицензия на бизнес - 100 000$",
			BUTTON_OK
		);
	}

	else if(pickupid == misc_pickup[13])
	{
		if(player_info[playerid][pd_drive_license])
			return SendClientMessage(playerid, CGRADD, "У вас уже есть права.");


		if(taking_lesson[playerid])
			return SendClientMessage(playerid, CGRADD, "Вы уже начали урок по вождению");


		if(pickup_delay[playerid] > gettime())
			return 1;


		new
			exam_info[300],
			exam_price;

		switch(player_info[playerid][pd_level])
		{
			case 1, 2:
				exam_price = 500;

			case 3, 4, 5:
				exam_price = 5000;

			case 6..15:
				exam_price = 10000;

			default:
				exam_price = 30000;
		}


		format(
			exam_info,
			sizeof exam_info,
			"Здесь вы можете получить водительские права\nЦена одного экзамена составляет $%i.\nПеред началом вы пройдёте краткий инструктаж\n\nХотите начать экзамен?",
			exam_price
		);
		Dialog_Open(
			playerid,
			Dialog:AutoExam,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}Автосдача на права:",
			exam_info,
			BUTTON_YES,
			BUTTON_NO
		);


		return 1;
	}

	return 1;
}


hook OnPlayerEnterDynRaceCP(playerid, checkpointid)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(lesson_car[playerid])
		{
			new
				vehicle_id = GetPlayerVehicleID(playerid),
				car_model = GetVehicleModel(vehicle_id);

			if(car_model != 426)
			{
				RemovePlayerFromVehicleAC(playerid);


				lesson_car[playerid] = false;
				taking_lesson[playerid] = false;


				DisablePlayerRaceCP(playerid);


				return Y_HOOKS_BREAK_RETURN_1;
			}


			switch(lesson_checkpoint[playerid])
			{
				case CHECKPOINT_1:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_2;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2047.1299,
						-82.7046,
						34.9072,
						-2021.2046,
						-72.2330,
						34.9150,
						5.0
					);
				}

				case CHECKPOINT_2:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_3;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2021.2046,
						-72.2330,
						34.9150,
						-2004.2841,
						-56.4547,
						34.9083,
						5.0
					);
				}

				case CHECKPOINT_3:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_4;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2004.2841,
						-56.4547,
						34.9083,
						-2004.3656,
						63.5635,
						29.0903,
						5.0
					);
				}

				case CHECKPOINT_4:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_5;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2004.3656,
						63.5635,
						29.0903,
						-2003.5389,
						169.0928,
						27.2806,
						5.0
					);
				}

				case CHECKPOINT_5:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_6;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2003.5389,
						169.0928,
						27.2806,
						-1999.3879,
						309.9337,
						34.7228,
						5.0
					);
				}

				case CHECKPOINT_6:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_7;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1999.3879,
						309.9337,
						34.7228,
						-1999.1091,
						488.9284,
						34.7584,
						5.0
					);
				}

				case CHECKPOINT_7:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_8;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1999.1091,
						488.9284,
						34.7584,
						-2020.0480,
						506.7851,
						34.7583,
						5.0
					);
				}

				case CHECKPOINT_8:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_9;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2020.0480,
						506.7851,
						34.7583,
						-2123.5198,
						506.4044,
						34.7593,
						5.0
					);
				}

				case CHECKPOINT_9:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_10;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2123.5198,
						506.4044,
						34.7593,
						-2147.1807,
						490.5033,
						34.7583,
						5.0
					);
				}

				case CHECKPOINT_10:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_11;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2147.1807,
						490.5033,
						34.7583,
						-2149.1292,
						407.9551,
						34.8205,
						5.0
					);
				}

				case CHECKPOINT_11:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_13;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2149.1292,
						407.9551,
						34.8205,
						-2148.8479,
						229.6411,
						34.9152,
						5.0
					);
				}

				case CHECKPOINT_13:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_14;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2148.8479,
						229.6411,
						34.9152,
						-2165.5833,
						210.6641,
						34.9144,
						5.0
					);
				}

				case CHECKPOINT_14:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_15;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2165.5833,
						210.6641,
						34.9144,
						-2233.7517,
						210.4253,
						34.9137,
						5.0
					);
				}

				case CHECKPOINT_15:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_16;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2233.7517,
						210.4253,
						34.9137,
						-2249.0859,
						233.7054,
						34.9071,
						5.0
					);
				}

				case CHECKPOINT_16:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_17;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2249.0859,
						233.7054,
						34.9071,
						-2261.7542,
						372.9274,
						33.2418,
						5.0
					);
				}

				case CHECKPOINT_17:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_18;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2261.7542,
						372.9274,
						33.2418,
						-2359.8423,
						484.6871,
						30.3849,
						5.0
					);
				}

				case CHECKPOINT_18:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_19;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2359.8423,
						484.6871,
						30.3849,
						-2383.4255,
						790.3303,
						34.7652,
						5.0
					);
				}

				case CHECKPOINT_19:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_20;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2383.4255,
						790.3303,
						34.7652,
						-2364.3657,
						805.9047,
						36.6098,
						5.0
					);
				}

				case CHECKPOINT_20:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_21;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2364.3657,
						805.9047,
						36.6098,
						-2217.7344,
						806.2595,
						49.0387,
						5.0
					);
				}

				case CHECKPOINT_21:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_22;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2217.7344,
						806.2595,
						49.0387,
						-2095.3938,
						806.2051,
						69.1558,
						5.0
					);
				}

				case CHECKPOINT_22:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_23;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2095.3938,
						806.2051,
						69.1558,
						-2023.7908,
						806.1768,
						47.0934,
						5.0
					);
				}

				case CHECKPOINT_23:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_24;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2023.7908,
						806.1768,
						47.0934,
						-2000.5417,
						825.1227,
						45.0399,
						5.0
					);
				}

				case CHECKPOINT_24:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_25;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2000.5417,
						825.1227,
						45.0399,
						-2000.4559,
						901.5263,
						45.0433,
						5.0
					);
				}

				case CHECKPOINT_25:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_26;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2000.4559,
						901.5263,
						45.0433,
						-1983.4757,
						917.6733,
						45.0391,
						5.0
					);
				}

				case CHECKPOINT_26:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_27;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1983.4757,
						917.6733,
						45.0391,
						-1859.3486,
						917.3110,
						34.7522,
						5.0
					);
				}

				case CHECKPOINT_27:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_28;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1859.3486,
						917.3110,
						34.7522,
						-1738.9817,
						917.5093,
						24.4839,
						5.0
					);
				}

				case CHECKPOINT_28:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_29;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1738.9817,
						917.5093,
						24.4839,
						-1584.8662,
						917.9406,
						7.2808,
						5.0
					);
				}

				case CHECKPOINT_29:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_30;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1584.8662,
						917.9406,
						7.2808,
						-1541.6730,
						928.6280,
						6.7821,
						5.0
					);
				}

				case CHECKPOINT_30:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_31;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1541.6730,
						928.6280,
						6.7821,
						-1540.8986,
						962.7398,
						6.7813,
						5.0
					);
				}

				case CHECKPOINT_31:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_32;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1540.8986,
						962.7398,
						6.7813,
						-1586.9012,
						1029.1655,
						6.7806,
						5.0
					);
				}

				case CHECKPOINT_32:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_33;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1586.9012,
						1029.1655,
						6.7806,
						-1634.6927,
						1240.9236,
						6.7836,
						5.0
					);
				}

				case CHECKPOINT_33:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_34;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1634.6927,
						1240.9236,
						6.7836,
						-1733.3973,
						1340.2684,
						6.7808,
						5.0
					);
				}

				case CHECKPOINT_34:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_35;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1733.3973,
						1340.2684,
						6.7808,
						-1822.0417,
						1375.2615,
						6.7819,
						5.0
					);
				}

				case CHECKPOINT_35:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_36;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1822.0417,
						1375.2615,
						6.7819,
						-1930.4690,
						1306.2540,
						6.7826,
						5.0
					);
				}

				case CHECKPOINT_36:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_37;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-1930.4690,
						1306.2540,
						6.7826,
						-2025.0059,
						1304.6970,
						6.8203,
						5.0
					);
				}

				case CHECKPOINT_37:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_38;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2025.0059,
						1304.6970,
						6.8203,
						-2062.1274,
						1281.8025,
						7.5473,
						5.0
					);
				}

				case CHECKPOINT_38:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_40;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2062.1274,
						1281.8025,
						7.5473,
						-2270.4485,
						1204.1831,
						53.2871,
						5.0
					);
				}

				case CHECKPOINT_40:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_41;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2270.4485,
						1204.1831,
						53.2871,
						-2267.0386,
						1095.9159,
						79.6025,
						5.0
					);
				}

				case CHECKPOINT_41:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_42;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2267.0386,
						1095.9159,
						79.6025,
						-2266.0283,
						990.1443,
						75.1669,
						5.0
					);
				}

				case CHECKPOINT_42:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_43;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2266.0283,
						990.1443,
						75.16690,
						-2266.5266,
						807.7878,
						49.0438,
						5.0
					);
				}

				case CHECKPOINT_43:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_44;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2266.5266,
						807.7878,
						49.0438,
						-2266.6682,
						585.7730,
						36.3168,
						5.0
					);
				}

				case CHECKPOINT_44:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_45;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2266.6682,
						585.7730,
						36.3168,
						-2242.5308,
						562.4396,
						34.75896,
						5.0
					);
				}

				case CHECKPOINT_45:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_46;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2242.5308,
						562.4396,
						34.7589,
						-2229.0964,
						540.6600,
						34.7586,
						5.0
					);
				}

				case CHECKPOINT_46:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_47;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2229.0964,
						540.6600,
						34.7586,
						-2209.9031,
						506.0080,
						34.7579,
						5.0
					);
				}

				case CHECKPOINT_47:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_48;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2209.9031,
						506.0080,
						34.7579,
						-2102.6755,
						501.8567,
						34.7602,
						5.0
					);
				}

				case CHECKPOINT_48:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_49;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2102.6755,
						501.8567,
						34.7602,
						-2020.8113,
						501.6382,
						34.7586,
						5.0
					);
				}

				case CHECKPOINT_49:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_50;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2020.8113,
						501.6382,
						34.7586,
						-2007.8937,
						491.4999,
						34.7592,
						5.0
					);
				}

				case CHECKPOINT_50:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_51;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2007.8937,
						491.4999,
						34.7592,
						-2009.4333,
						253.1356,
						30.0010,
						5.0
					);
				}

				case CHECKPOINT_51:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_52;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2009.4333,
						253.1356,
						30.0010,
						-2008.9186,
						60.0073,
						29.5201,
						5.0
					);
				}

				case CHECKPOINT_52:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_53;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2008.9186,
						60.0073,
						29.5201,
						-2008.8951,
						-83.7164,
						35.0135,
						5.0
					);
				}

				case CHECKPOINT_53:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_54;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2008.8951,
						-83.7164,
						35.0135,
						-2007.6554,
						-162.2175,
						35.4526,
						5.0
					);
				}

				case CHECKPOINT_54:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_55;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2007.6554,
						-162.2175,
						35.4526,
						-2007.6746,
						-276.8484,
						35.0604,
						5.0
					);
				}

				case CHECKPOINT_55:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_56;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2007.6746,
						-276.8484,
						35.0604,
						-2038.9626,
						-289.8528,
						35.1186,
						5.0
					);
				}

				case CHECKPOINT_56:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_57;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2038.9626,
						-289.8528,
						35.1186,
						-2195.3115,
						-290.1100,
						35.0690,
						5.0
					);
				}

				case CHECKPOINT_57:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_58;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2195.3115,
						-290.1100,
						35.0690,
						-2205.7070,
						-272.5776,
						35.0689,
						5.0
					);
				}

				case CHECKPOINT_58:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_59;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2205.7070,
						-272.5776,
						35.0689,
						-2205.3076,
						-204.0107,
						35.0867,
						5.0
					);
				}

				case CHECKPOINT_59:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_60;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2205.3076,
						-204.0107,
						35.0867,
						-2236.1755,
						-187.5369,
						34.9148,
						5.0
					);
				}

				case CHECKPOINT_60:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_61;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2236.1755,
						-187.5369,
						34.9148,
						-2251.8374,
						-86.5177,
						34.9136,
						5.0
					);
				}

				case CHECKPOINT_61:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_62;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2251.8374,
						-86.5177,
						34.9136,
						-2234.4314,
						-72.5208,
						34.9151,
						5.0
					);
				}

				case CHECKPOINT_62:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_63;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2234.4314,
						-72.5208,
						34.9151,
						-2083.7751,
						-72.7984,
						34.9150,
						5.0
					);
				}

				case CHECKPOINT_63:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_64;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2083.7751,
						-72.7984,
						34.9150,
						-2046.7074,
						-84.9175,
						34.9071,
						5.0
					);
				}

				case CHECKPOINT_64:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_65;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2046.7074,
						-84.9175,
						34.9071,
						-2079.5813,
						-95.3732,
						34.9071,
						5.0
					);
				}

				case CHECKPOINT_65:
				{
					lesson_checkpoint[playerid] = CHECKPOINT_66;


					SetPlayerRaceCP(playerid, CP_TYPE:1, -2079.5813, -95.3732, 32.9071, 0.0, 0.0, 0.0, 5.0);
				}

				case CHECKPOINT_66:
				{
					new Float:health;

					GetVehicleHealth(GetPlayerVehicleID(playerid), health);

					if(health >= 850)
					{
						lesson_car[playerid] = false;
						taking_lesson[playerid] = false;
						player_info[playerid][pd_drive_license] = true;


						DisablePlayerRaceCP(playerid);
						SendClientMessage(playerid, 0x83F031AA, "Экзамен пройден! Вы успешно сдали на права");
						SetVehicleToRespawn(GetPlayerVehicleID(playerid));
					}
					else
					{
						SendClientMessage(
							playerid,
							CREDD,
							"Вы недостаточно хорошо водите, чтобы получить права. Экзамен провален"
						);
						RemovePlayerFromVehicleAC(playerid);


						lesson_car[playerid] = false;
						taking_lesson[playerid] = false;
					}
				}
			}
		}
	}

	return 1;
}


hook OnPlayerOnFoot(playerid)
{
	if(taking_lesson[playerid])
	{
		if(lesson_car[playerid])
		{
			SendClientMessage(playerid, 0xB30000AA, "Автосдача прекращена, вы покинули автомобиль");
			DisablePlayerRaceCP(playerid);


			taking_lesson[playerid] = false;
			lesson_car[playerid] = false;


			DisablePlayerRaceCP(playerid);
		}
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= school_vehicles[0])
	{
		if(entered_vehicle <= school_vehicles[10])
		{
			if(player_info[playerid][pd_faction] == F_INSTRUCTORS || taking_lesson[playerid])
			{
			}
			else
			{
				SendClientMessage(playerid, CGRADD, "Вы не школьный инструктор, данный транспорт вам недоступен");
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}


	if(entered_vehicle >= school_vehicles[0])
	{
		if(entered_vehicle <= school_vehicles[9])
		{
			if(!player_info[playerid][pd_drive_license])
			{
				if(taking_lesson[playerid])
				{
					vehicle_fuel[GetPlayerVehicleID(playerid)] = 100;


					SendClientMessage(
						playerid,
						0x00D900C8,
						"Подсказка: Для того, чтобы открыть шлагбаум, нажмите клавишу 'H'"
					);
					SendClientMessage(playerid, 0x00D900C8, "Права Вы получите в конце экзамена по вождению");
					SendClientMessage(playerid, -1, "Рекомендуем Вам не повредить машину до конца экзамена");


					lesson_checkpoint[playerid] = CHECKPOINT_1;


					SetPlayerRaceCP(
						playerid,
						CP_TYPE:0,
						-2056.8748,
						-97.6126,
						32.9113,
						-2047.1299,
						-82.7046,
						32.9072,
						5.0
					);
				}
			}

			return Y_HOOKS_BREAK_RETURN_0;
		}
	}


	return 1;
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(taking_lesson[playerid])
	{
		if(lesson_car[playerid])
		{
			DisablePlayerRaceCP(playerid);


			taking_lesson[playerid] = false;
			lesson_car[playerid] = false;


			DisablePlayerRaceCP(playerid);
		}
	}

	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(player_info[playerid][pd_faction] != F_INSTRUCTORS)
		return 1;


	SpawnPlayerAt(playerid, -2031.7778, -117.3789, 1035.1719, 268.5241, 3, 1);


	return Y_HOOKS_BREAK_RETURN_0;
}



DialogCreate:InstructorMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:InstructorMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Меню инструктора:",
		"- Выдать водительские права\n- Выдать лицензию на полёты\n- Выдать лицензию на вождение водного транспорта\n- Выдать лицензию на оружие\n- Выдать лицензию на бизнес\n- Начать урок\n- Завершить урок",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:InstructorMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	new
		Float:vehicle_x,
		Float:vehicle_y,
		Float:vehicle_z,
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	GetPlayerPos(selected_player[playerid], vehicle_x, vehicle_y, vehicle_z);

	new
		clicked_name[MAX_PLAYER_NAME],
		player_name[MAX_PLAYER_NAME];

	GetPlayerName(selected_player[playerid], clicked_name, 24);
	GetPlayerName(playerid, player_name, 24);


	if(!IsPlayerNearPlayer(6.0, playerid, selected_player[playerid]))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	switch(listitem)
	{
		case 0:
		{
			if(player_info[selected_player[playerid]][pd_drive_license])
				return SendClientMessage(playerid, CGRADD, "У данного игрока уже есть эта лицензия.");


			SendClientMessage(playerid, CBLUEE, "Вы выдали водительские права %s.", clicked_name);


			player_info[selected_player[playerid]][pd_drive_license] = true;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s выдал вам водительские права",
				player_name
			);
			format(string, sizeof string, "%s выдал(а) лицензию %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 1:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, "Выдать права можно с 4 ранга");


			if(player_info[selected_player[playerid]][pd_fly_license])
				return SendClientMessage(playerid, CGRADD, "У данного игрока уже есть эта лицензия.");


			SendClientMessage(playerid, CBLUEE, "Вы выдали права на воздушный транспорт %s.", clicked_name);


			player_info[selected_player[playerid]][pd_fly_license] = true;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s выдал вам права на воздушный транспорт",
				player_name
			);
			format(string, sizeof string, "%s выдал(а) лицензию %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, "Выдать права можно с 3 ранга");


			if(player_info[selected_player[playerid]][pd_boat_license])
				return SendClientMessage(playerid, CGRADD, "У данного игрока уже есть эта лицензия.");


			SendClientMessage(playerid, CBLUEE, "Вы выдали лицензию на лодки %s.", clicked_name);


			player_info[selected_player[playerid]][pd_boat_license] = true;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s выдал вам лицензию на лодки",
				player_name
			);
			format(string, sizeof string, "%s выдал(а) лицензию %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 3:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, "Выдать права можно с 4 ранга");


			if(player_info[selected_player[playerid]][pd_gun_license])
				return SendClientMessage(playerid, CGRADD, "У данного игрока уже есть эта лицензия.");


			SendClientMessage(playerid, CBLUEE, "Вы выдали лицензию на оружие %s.", clicked_name);


			player_info[selected_player[playerid]][pd_gun_license] = true;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s выдал вам лицензию на оружие",
				player_name
			);
			format(string, sizeof string, "%s выдал(а) лицензию %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 5:
		{
			if(taking_lesson[selected_player[playerid]])
				return SendClientMessage(playerid, CGRADD, "Вы уже начинали с этим игроком урок.");


			SendClientMessage(playerid, CBLUEE, "Вы начали урок у %s.", clicked_name);


			taking_lesson[selected_player[playerid]] = true;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s начал с Вами урок по вождению",
				player_name
			);
			format(string, sizeof string, "%s начал(а) урок по вождению с %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 6:
		{
			if(!taking_lesson[selected_player[playerid]])
				return SendClientMessage(playerid, CGRADD, "Вы не начинали урок с этим игроком.");


			SendClientMessage(playerid, CBLUEE, "Вы завершили урок у %s.", clicked_name);


			taking_lesson[selected_player[playerid]] = false;


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s завершил с Вами урок по вождению",
				player_name
			);
			format(string, sizeof string, "%s завершил(а) урок по вождению с %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			return 1;
		}

		case 4:
		{
			if(player_info[playerid][pd_rank] < 5)
				return SendClientMessage(playerid, CGRADD, "Выдать лицензию можно с 5 ранга");


			new property = player_info[selected_player[playerid]][pd_business];

			if(player_info[selected_player[playerid]][pd_business_license])
				return SendClientMessage(playerid, CGRADD, "У данного игрока уже есть эта лицензия.");


			if(property == NO_BUSINESS)
				return SendClientMessage(playerid, CGRADD, "У игрока нет бизнеса.");


			SendClientMessage(playerid, CBLUEE, "Вы выдали лицензию на бизнес %s.", clicked_name);


			player_info[selected_player[playerid]][pd_business_license] = true;


			format(string, sizeof string, "%s выдал(а) лицензию %s", player_name, clicked_name);
			SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


			if(property >= 100)
				fuel_station_info[property - 100][fsd_license] = player_info[selected_player[playerid]][pd_business_license];
			else
				business_info[property][bd_license] = player_info[selected_player[playerid]][pd_business_license];


			SendClientMessage(
				selected_player[playerid],
				CBLUEE,
				"Инструктор %s выдал вам лицензию на бизнес",
				player_name
			);


			return 1;
		}
	}


	return 1;
}


DialogResponse:DrivingBriefing(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		pickup_delay[playerid] = gettime() + 5;


		Dialog_Open(
			playerid,
			Dialog:TrafficRules,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}Правила дорожного движения:",
			traffic_rules_text,
			BUTTON_NEXT,
			BUTTON_CANCEL
		);


		return 1;
	}
	else
		return HideSpeedometer(playerid);
}


DialogResponse:TrafficRules(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return 1;


	instructor_count = 0;


	foreach(new i : Player)
	{
		switch(player_info[i][pd_faction])
		{
			case 11:
			{
				if(IsPlayerInRangeOfPoint(i, 20.0, -2029.8051, -114.5299, 1035.1719))
				{
					if(on_duty[i])
					{
						instructor_count++;


						SendClientMessage(
							playerid,
							0x4A9595AA,
							"- Инструктор: %s [тел: %i]",
							PlayerName(i),
							player_info[i][pd_phone_number]
						);
					}
				}
			}
		}
	}


	if(instructor_count >= 1)
	{
		SendClientMessage(playerid, CYELLOW2, "Внимание! В данный момент экзамен на права принимают инструкторы");
		SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /call [номер инструктора]");
		format(
			string,
			sizeof string,
			"Уведомление: %s хочет сдать на водительские права, клиент ждёт вас в автошколе",
			PlayerName(playerid)
		);
		SendFactionMessage(11, TEAM_AZTECAS_COLOR, string);

		return 1;
	}


	new exam_price;

	switch(player_info[playerid][pd_level])
	{
		case 1, 2:
			exam_price = 500;

		case 3, 4, 5:
			exam_price = 5000;

		case 6..15:
			exam_price = 10000;

		default:
			exam_price = 30000;
	}


	if(player_info[playerid][pd_cash] < exam_price)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	SendClientMessage(
		playerid,
		0x83F031AA,
		"Автосдача начата, выйдите на улицу и сядьте в автомобиль для сдачи на права"
	);


	player_info[playerid][pd_cash] -= exam_price;


	ShowMoneyChange(playerid, -exam_price);


	lesson_car[playerid] = true;
	taking_lesson[playerid] = true;


	SetPlayerRaceCP(playerid, CP_TYPE:1, -2077.2729, -92.4760, 34.1641, -2077.2729, -92.4760, 35.1641, 6.0);


	return 1;
}


DialogResponse:AutoExam(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		pickup_delay[playerid] = gettime() + 5;


		Dialog_Open(
			playerid,
			Dialog:DrivingBriefing,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}Инструктаж:",
			"{96ED2B}Кнопки:\n{6D68ED}Л.АLT {FFFFFF}- открыть или закрыть двери (для личных авто)\n{6D68ED}NUM 2 {FFFFFF}- пристегнуть или растегнуть ремень безопасности\n\n{96ED2B}Индикаторы спидометра:\n{FFFFFF}KPH - измерениие скорости в км/ч\n{278F3F}][ {FFFFFF}- двери автомобиля открыты\n{FF0000}[] {FFFFFF}- двери автомобиля закрыты\n{40ED43}BELT {FFFFFF}- ремень пристёгнут\n{FF0000}BELT {FFFFFF}- ремень расстёгнут\n{7046F0}LIGHT {FFFFFF}- индикатор фар",
			BUTTON_NEXT,
			BUTTON_CANCEL
		);


		return 1;
	}
	else
		return 1;
}



CMD:licenses(playerid, const params[])
{
	new
		text1[20],
		text4[20],
		text3[20],
		text5[20],
		text7[20];

	if(player_info[playerid][pd_drive_license])
		text1 = "{14F51B}Есть";
	else
		text1 = "{F23F48}Нет";


	if(player_info[playerid][pd_fly_license])
		text4 = "{14F51B}Есть";
	else
		text4 = "{F23F48}Нет";


	if(player_info[playerid][pd_boat_license])
		text5 = "{14F51B}Есть";
	else
		text5 = "{F23F48}Нет";


	if(player_info[playerid][pd_gun_license])
		text7 = "{14F51B}Есть";
	else
		text7 = "{F23F48}Нет";


	if(player_info[playerid][pd_business_license])
		text3 = "{14F51B}Есть";
	else
		text3 = "{F23F48}Нет";


	SendClientMessage(playerid, CTWHITE, "Лицензии:");
	SendClientMessage(playerid, 0xC0E1EEFF, "Водительские права: %s", text1);
	SendClientMessage(playerid, 0xC0E1EEFF, "Лицензия пилота: %s", text4);
	SendClientMessage(playerid, 0xC0E1EEFF, "Лицензия на катера: %s", text5);
	SendClientMessage(playerid, 0xC0E1EEFF, "Лицензия на оружие: %s", text7);
	SendClientMessage(playerid, 0xC0E1EEFF, "Лицензия на бизнес: %s", text3);


	return 1;
}


alias:showlicenses("sl")
CMD:showlicenses(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /showlicenses [ID]");


	if(flood_delay[playerid] > gettime())
		return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(8.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(GetPlayerState(target_id) == PLAYER_STATE_SPECTATING)
	{
		if(spectate_id[target_id] != INVALID_PLAYER_ID)
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	}


	flood_delay[playerid] = gettime() + 4;

	new
		text1[20],
		text4[20],
		text5[20],
		text3[20],
		text7[20];

	if(player_info[playerid][pd_drive_license])
		text1 = "{14F51B}Есть";
	else
		text1 = "{F23F48}Нет";


	if(player_info[playerid][pd_fly_license])
		text4 = "{14F51B}Есть";
	else
		text4 = "{F23F48}Нет";


	if(player_info[playerid][pd_boat_license])
		text5 = "{14F51B}Есть";
	else
		text5 = "{F23F48}Нет";


	if(player_info[playerid][pd_gun_license])
		text7 = "{14F51B}Есть";
	else
		text7 = "{F23F48}Нет";


	if(player_info[playerid][pd_business_license])
		text3 = "{14F51B}Есть";
	else
		text3 = "{F23F48}Нет";


	SendClientMessage(target_id, CTWHITE, "Лицензии:");
	SendClientMessage(target_id, 0xC0E1EEFF, "Водительские права: %s", text1);
	SendClientMessage(target_id, 0xC0E1EEFF, "Лицензия пилота: %s", text4);
	SendClientMessage(target_id, 0xC0E1EEFF, "Лицензия на катера: %s", text5);
	SendClientMessage(target_id, 0xC0E1EEFF, "Лицензия на оружие: %s", text7);
	SendClientMessage(target_id, 0xC0E1EEFF, "Лицензия на бизнес: %s", text3);
	format(string, sizeof string, "%s показал(а) свои лицензии %s'у", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);


	return 1;
}


CMD:pdd(playerid, const params[])
{
	Dialog_Message(playerid, "{30C3F0}Правила дорожного движения:", traffic_rules_text, BUTTON_OK);

	return 1;
}
