#if defined _srl_faction_government_included
	#endinput
#endif
#define _srl_faction_government_included

#include <YSI_Coding\y_hooks>

new candidate1[50] = "Нет кандидата";
new candidate2[50] = "Нет кандидата";
new candidate3[50] = "Нет кандидата";
new candidate4[50] = "Нет кандидата";
new candidate5[50] = "Нет кандидата";
new candidate_votes[5];



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == government_pickup[3])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1480.8832, -1769.0471, 18.7958);
		SetPlayerFacingAngle(playerid, 0.3133);
		DisablePlayerCP(playerid);


		pickup_checkpoint[playerid] = 0;


		return 1;
	}

	else if(pickupid == government_pickup[1])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1411.3784, -1789.9296, 14.5647);
		SetPlayerFacingAngle(playerid, 94.6852);
		DisablePlayerCP(playerid);

		return 1;
	}

	else if(pickupid == government_pickup[2])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 366.4958, 193.5977, 1008.3828);
		SetPlayerFacingAngle(playerid, 91.0948);
		SetPlayerCP(playerid, 361.8299, 173.7298, 1008.3828, 1.5);


		pickup_checkpoint[playerid] = 2;


		return 1;
	}

	else if(pickupid == government_pickup[0])
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid, 3);
		SetPlayerPosAC(playerid, 385.9440, 173.6978, 1008.3828);
		SetPlayerFacingAngle(playerid, 88.1044);
		SetPlayerCP(playerid, 361.8299, 173.7298, 1008.3828, 1.5);


		pickup_checkpoint[playerid] = 2;


		return 1;
	}

	return 1;
}


hook OnMissionPoint(playerid)
{
	if(pickup_checkpoint[playerid] == 2)
	{
		if(GetPlayerInterior(playerid) == 3)
		{
			if(player_info[playerid][pd_faction] != F_NONE)
				return (SendClientMessage(playerid, CGRADD, "Вы состоите в организации"), Y_HOOKS_BREAK_RETURN_0);


			if(player_info[playerid][pd_business] != NO_BUSINESS)
				return (SendClientMessage(playerid, CGRADD, "Мэрия: Вы бизнесмен"), Y_HOOKS_BREAK_RETURN_0);


			if(player_info[playerid][pd_workshop] != 255)
				return (SendClientMessage(playerid, CGRADD, "Мэрия: У вас есть автомастерская"), Y_HOOKS_BREAK_RETURN_0);


			if(loader_job[playerid])
				return (SendClientMessage(playerid, CGRADD, "Вы работаете грузчиком. Необходимо уволиться"), Y_HOOKS_BREAK_RETURN_0);


			if(miner_job[playerid])
				return (SendClientMessage(playerid, CGRADD, "Вы работаете шахётром. Неоходимо уволиться"), Y_HOOKS_BREAK_RETURN_0);


			Dialog_Show(playerid, Dialog:JobHireC);


			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}


hook OnVehicleDriver(playerid, entered_vehicle)
{
	if(entered_vehicle >= government_vehicles[0])
	{
		if(entered_vehicle <= government_vehicles[3])
		{
			if(player_info[playerid][pd_faction] == F_GOVERNMENT)
			{
			}
			else
			{
				SendClientMessage(
					playerid,
					CGRADD,
					"Вы не представитель Правительства, данный транспорт вам недоступен"
				);
				RemovePlayerFromVehicleAC(playerid);

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	ballot_taken[playerid] = false;

	return 1;
}


hook OnSpawnPlace(playerid)
{
	if(player_info[playerid][pd_faction] != F_GOVERNMENT)
		return 1;


	SpawnPlayerAt(playerid, 374.4398, 190.2159, 1014.1875, 177.1133, 3, 0);


	return Y_HOOKS_BREAK_RETURN_0;
}


hook OnSecond(hour, minute, second)
{
	if(!election_active || minute < 55)
		return 1;


	election_active = false;


	SendClientMessageToAll(0xD0E324AA, " Внимание! Выборы окончены. Посмотреть результаты голосования можно в мэрии");


	for(new i = 66; i <= 70; i++)
		Delete3DText(misc_labels[i]);


	return 1;
}



stock FormatVoteText(vote_text[], size = sizeof vote_text)
{
	format(
		vote_text,
		size,
		"{13E876}Итоги голосования:\n{68E0F2}Кандидат 1: %s Голосов: %i\nКандидат 2: %s Голосов: %i\nКандидат 3: %s Голосов: %i\nКандидат 4: %s Голосов: %i\nКандидат 5: %s Голосов: %i",
		candidate1,
		candidate_votes[0],
		candidate2,
		candidate_votes[1],
		candidate3,
		candidate_votes[2],
		candidate4,
		candidate_votes[3],
		candidate5,
		candidate_votes[4]
	);

	return 1;
}


stock UpdateVoteLabel()
{
	new vote_text[460];

	FormatVoteText(vote_text);

	return Update3DText(misc_labels[68], 0x00D900C8, vote_text);
}



DialogResponse:CandidateEditor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			Dialog_Show(playerid, Dialog:Candidate1);

		case 1:
			Dialog_Show(playerid, Dialog:Candidate2);

		case 2:
			Dialog_Show(playerid, Dialog:Candidate3);

		case 3:
			Dialog_Show(playerid, Dialog:Candidate4);

		case 4:
			Dialog_Show(playerid, Dialog:Candidate5);
	}


	return 1;
}


DialogCreate:Candidate1(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Candidate1,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кандидат #1",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del",
		BUTTON_BACK
	);
}

DialogResponse:Candidate1(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::edcand(playerid, "");


	new text_length = strlen(inputtext);

	if(text_length <= 0)
	{
		format(candidate1, 40, "Нет кандидата");
		SendClientMessage(playerid, -1, "Кандидат удалён");


		candidate_votes[0] = 0;


		UpdateVoteLabel();


		return callcmd::edcand(playerid, "");
	}


	strmid(candidate1, inputtext, 0, strlen(inputtext), sizeof candidate1);
	SendClientMessage(playerid, CREDD, "Кандидат #1: %s ", candidate1);


	candidate_votes[0] = 0;


	UpdateVoteLabel();


	return callcmd::edcand(playerid, "");
}


DialogResponse:CandidateList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(!strcmp(candidate1, "Нет кандидата"))
				return SendClientMessage(playerid, CGRADD, "Кандидат не указан. Голосование невозможно");


			candidate_votes[0] += 1;


			SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", candidate1);


			player_info[playerid][pd_vote_cooldown] = gettime() + 3600;
			ballot_taken[playerid] = false;


			RemovePlayerAttachedObject(playerid, 0);
			SendClientMessage(playerid, 0xFF7837AA, "Ваш голос учтён, спасибо, что пришли на выборы.");
			UpdateVoteLabel();


			return 1;
		}

		case 1:
		{
			if(!strcmp(candidate2, "Нет кандидата"))
				return SendClientMessage(playerid, CGRADD, "Кандидат не указан. Голосование невозможно");


			candidate_votes[1] += 1;


			SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", candidate2);


			player_info[playerid][pd_vote_cooldown] = gettime() + 3600;
			ballot_taken[playerid] = false;


			RemovePlayerAttachedObject(playerid, 0);
			SendClientMessage(playerid, 0xFF7837AA, "Ваш голос учтён, спасибо, что пришли на выборы.");
			UpdateVoteLabel();


			return 1;
		}

		case 2:
		{
			if(!strcmp(candidate3, "Нет кандидата"))
				return SendClientMessage(playerid, CGRADD, "Кандидат не указан. Голосование невозможно");


			candidate_votes[2] += 1;


			SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", candidate3);


			player_info[playerid][pd_vote_cooldown] = gettime() + 3600;
			ballot_taken[playerid] = false;


			RemovePlayerAttachedObject(playerid, 0);
			SendClientMessage(playerid, 0xFF7837AA, "Ваш голос учтён, спасибо, что пришли на выборы.");
			UpdateVoteLabel();


			return 1;
		}

		case 3:
		{
			if(!strcmp(candidate4, "Нет кандидата"))
				return SendClientMessage(playerid, CGRADD, "Кандидат не указан. Голосование невозможно");


			candidate_votes[3] += 1;


			SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", candidate4);


			player_info[playerid][pd_vote_cooldown] = gettime() + 3600;
			ballot_taken[playerid] = false;


			RemovePlayerAttachedObject(playerid, 0);
			SendClientMessage(playerid, 0xFF7837AA, "Ваш голос учтён, спасибо, что пришли на выборы.");
			UpdateVoteLabel();


			return 1;
		}

		case 4:
		{
			if(!strcmp(candidate5, "Нет кандидата"))
				return SendClientMessage(playerid, CGRADD, "Кандидат не указан. Голосование невозможно");


			candidate_votes[4] += 1;


			SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", candidate5);


			player_info[playerid][pd_vote_cooldown] = gettime() + 3600;
			ballot_taken[playerid] = false;


			RemovePlayerAttachedObject(playerid, 0);
			SendClientMessage(playerid, 0xFF7837AA, "Ваш голос учтён, спасибо, что пришли на выборы.");
			UpdateVoteLabel();


			return 1;
		}
	}


	return 1;
}


DialogCreate:Candidate2(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Candidate2,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кандидат #2",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del",
		BUTTON_BACK
	);
}

DialogResponse:Candidate2(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::edcand(playerid, "");


	new text_length = strlen(inputtext);

	if(text_length <= 0)
	{
		format(candidate2, 40, "Нет кандидата");
		SendClientMessage(playerid, -1, "Кандидат удалён");


		candidate_votes[1] = 0;


		UpdateVoteLabel();


		return callcmd::edcand(playerid, "");
	}


	strmid(candidate2, inputtext, 0, strlen(inputtext), sizeof candidate2);
	SendClientMessage(playerid, CREDD, "Кандидат #1: %s ", candidate2);


	candidate_votes[1] = 0;


	UpdateVoteLabel();


	return callcmd::edcand(playerid, "");
}


DialogCreate:Candidate3(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Candidate3,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кандидат #3",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del",
		BUTTON_BACK
	);
}

DialogResponse:Candidate3(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::edcand(playerid, "");


	new text_length = strlen(inputtext);

	if(text_length <= 0)
	{
		format(candidate3, 40, "Нет кандидата");
		SendClientMessage(playerid, -1, "Кандидат удалён");


		candidate_votes[2] = 0;


		UpdateVoteLabel();


		return callcmd::edcand(playerid, "");
	}


	strmid(candidate3, inputtext, 0, strlen(inputtext), sizeof candidate3);
	SendClientMessage(playerid, CREDD, "Кандидат #1: %s ", candidate3);


	candidate_votes[2] = 0;


	UpdateVoteLabel();


	return callcmd::edcand(playerid, "");
}


DialogCreate:Candidate4(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Candidate4,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кандидат #4",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del",
		BUTTON_BACK
	);
}

DialogResponse:Candidate4(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::edcand(playerid, "");


	new text_length = strlen(inputtext);

	if(text_length <= 0)
	{
		format(candidate4, 40, "Нет кандидата");
		SendClientMessage(playerid, -1, "Кандидат удалён");


		candidate_votes[3] = 0;


		UpdateVoteLabel();


		return callcmd::edcand(playerid, "");
	}


	strmid(candidate4, inputtext, 0, strlen(inputtext), sizeof candidate4);
	SendClientMessage(playerid, CREDD, "Кандидат #1: %s ", candidate4);


	candidate_votes[3] = 0;


	UpdateVoteLabel();


	return callcmd::edcand(playerid, "");
}


DialogCreate:Candidate5(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Candidate5,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Кандидат #5",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del",
		BUTTON_BACK
	);
}

DialogResponse:Candidate5(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::edcand(playerid, "");


	new text_length = strlen(inputtext);

	if(text_length <= 0)
	{
		format(candidate5, 40, "Нет кандидата");
		SendClientMessage(playerid, -1, "Кандидат удалён");


		candidate_votes[4] = 0;


		UpdateVoteLabel();


		return callcmd::edcand(playerid, "");
	}


	strmid(candidate5, inputtext, 0, strlen(inputtext), sizeof candidate5);
	SendClientMessage(playerid, CREDD, "Кандидат #1: %s ", candidate5);


	candidate_votes[4] = 0;


	UpdateVoteLabel();


	return callcmd::edcand(playerid, "");
}


DialogCreate:ElectionSystem(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ElectionSystem,
		DIALOG_STYLE_LIST,
		"{30C3F0}Система выборов",
		"Начать выборы\nИзменить кандидатов\nЗавершить выборы",
		"Выбрать",
		BUTTON_CANCEL
	);
}

DialogResponse:ElectionSystem(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);


	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(election_active)
				return SendClientMessage(playerid, CGRADD, "Выборы уже начаты");


			if(hour >= 0)
			{
				if(minute >= 10)
					return SendClientMessage(playerid, CGRADD, "Начать выборы можно в начале следующего часа.");
			}


			election_active = true;


			SendClientMessageToAll(
				0xD0E324AA,
				" Внимание! Начались выборы нового губернатора штата. Проголосовать можно на четвертом этаже в мэрии"
			);


			misc_labels[66] = Create3DText(
				"Внимание! Для участия в голосование\nпройдите на четвертый этаж",
				CWHITE,
				371.3375,
				152.6487,
				1010.1875,
				10.0,
				0,
				true
			);
			misc_labels[67] = Create3DText(
				"Проходите в левую комнату\nдля участия в выборах",
				CWHITE,
				370.3755,
				164.4482,
				1025.7891,
				20.0,
				0,
				true
			);

			new vote_text[460];

			FormatVoteText(vote_text);


			misc_labels[68] = Create3DText(vote_text, 0xFFFF00AA, 355.0110, 153.2095, 1026.5859 + 0.8, 10.0, 0, true);
			misc_labels[69] = Create3DText(
				"{5DE01B}Взять бюллетень\n{FFFFFF}нажмите: 'F'",
				CYELLOW,
				362.9060,
				154.0013,
				1025.7964,
				20.0,
				0,
				true
			);
			misc_labels[70] = Create3DText(
				"{5DE01B}Проголосовать\n{FFFFFF}нажмите: 'F'",
				CYELLOW,
				355.2626,
				154.1548,
				1025.7891,
				20.0,
				0,
				true
			);


			for(new h = 0; h < sizeof candidate_votes; h++)
				candidate_votes[h] = 0;
		}

		case 1:
			callcmd::edcand(playerid, "");

		case 2:
		{
			if(!election_active)
				return SendClientMessage(playerid, CGRADD, "Выборы не проводятся.");


			election_active = false;


			SendClientMessage(playerid, CREDD, "Выборы окончены.");
			Delete3DText(misc_labels[66]);
			Delete3DText(misc_labels[70]);
			Delete3DText(misc_labels[67]);
			Delete3DText(misc_labels[68]);
			Delete3DText(misc_labels[69]);
		}
	}


	return 1;
}


DialogCreate:CityHallMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:CityHallMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Управление мэрией:",
		"- Проверить баланс казны\n- Установить процент налога\n- Установить цену за лечение\n- Должники\n- Статистика",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:CityHallMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[400];

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			SendClientMessage(playerid, CBLUEE, "В казне мэрии: $%i", faction_bank[8]);

		case 1:
		{
			if(player_info[playerid][pd_leader] != F_GOVERNMENT)
				return SendClientMessage(playerid, CGRADD, "Вы не губернатор");


			Dialog_Open(
				playerid,
				Dialog:TaxMenu,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Налог:",
				"Введите процент налога, взымаемого с граждан:",
				"Установить",
				BUTTON_BACK
			);
		}

		case 2:
		{
			if(player_info[playerid][pd_leader] != F_GOVERNMENT)
				return SendClientMessage(playerid, CGRADD, "Вы не губернатор");


			Dialog_Show(playerid, Dialog:HealPrice);
		}

		case 3:
		{
			SendClientMessage(playerid, CYELLOW, "Должники:");


			for(new h = 0; h < sizeof house_info; h++)
			{
				if(house_info[h][hd_owned] != 1)
					continue;


				if(house_info[h][hd_account] > -2000)
					continue;


				SendClientMessage(
					playerid,
					CBLUEE,
					"Дом: %i. Должник: %s. Долг: %i",
					h,
					house_info[h][hd_owner],
					house_info[h][hd_account]
				);
			}
		}

		case 4:
		{
			format(
				string,
				sizeof string,
				"{FFCF0F}Продуктов на складе: %i\nМеталлолома на складе: %i\n\n{0FC3FF}Склады:\n{FFFFFF}- LSPD: %i\n{FFFFFF}- ВМФ: %i\n{FFFFFF}- Армия LV: %i\n{FFFFFF}- SFPD: %i\n{FFFFFF}- LVPD: %i\n{FFFFFF}- FBI: %i\n\n{91F72A}Цены:\n- За лечение $%i\n- Налог %i проц.",
				raw_materials[1],
				raw_materials[0],
				materials_storage[1],
				materials_storage[0],
				materials_storage[13],
				materials_storage[2],
				materials_storage[3],
				materials_storage[4],
				hospital_price,
				tax_rate
			);
			Dialog_Message(playerid, "{30C3F0}Статистика:", string, BUTTON_OK);
		}
	}


	return 1;
}


DialogResponse:TaxMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::fm(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:TaxMenu,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Налог государству:",
			"Введите сумму налога, взымаемого с граждан: {8A8185}(От 1 до 20 процентов)",
			"Установить",
			"Отменить"
		);
	}


	new amount;

	amount = strval(inputtext);

	if(amount < 1 || amount > 20)
	{
		return Dialog_Open(
			playerid,
			Dialog:TaxMenu,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Налог государству:",
			"Введите сумму налога, взымаемого с граждан: {8A8185}(От 1 до 20 процентов)",
			"Установить",
			"Отменить"
		);
	}


	tax_rate = amount;


	SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
	SendClientMessageToAll(0x0080C0AA, "Взымаемый налог с граждан установлен в размере - %i процента", tax_rate);


	return 1;
}


DialogCreate:PaymentMethod(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:PaymentMethod,
		DIALOG_STYLE_LIST,
		"{30C3F0}Выберите способ оплаты:",
		"- Оплатить через банк\n- Оплатить наличными",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:PaymentMethod(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);


	if(!IsPlayerConnected(free_offer[playerid]))
		return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера.");


	if(!response)
		return 1;


	switch(listitem)
	{
		case 1:
		{
			if(player_info[playerid][pd_cash] < free_offer_price[playerid])
			{
				SendClientMessage(free_offer[playerid], CGRADD, "У этого игрока нет столько денег на руках.");
				SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);

				return 1;
			}


			teleport_grace_time[playerid] = 7;
			player_info[free_offer[playerid]][pd_cash] += free_offer_price[playerid];


			GivePlayerMoneyAC(playerid, -free_offer_price[playerid]);
			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы оплатили услуги адвоката %s наличными. Сумма оплаты: $%i",
				PlayerName(free_offer[playerid]),
				free_offer_price[playerid]
			);
			SendClientMessage(
				free_offer[playerid],
				CBLUEE,
				"Вы выпустили %s за $%i",
				PlayerName(playerid),
				free_offer_price[playerid]
			);
			SendClientMessage(playerid, CGREEN, "Теперь вы свободны");


			if(player_info[playerid][pd_jail_place] == 1)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, 1553.4962, -1675.2714, 16.1953);
				SetPlayerFacingAngle(playerid, 95.0636);
			}


			if(player_info[playerid][pd_jail_place] == 2)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, -1607.1873, 721.3649, 12.2721);
				SetPlayerFacingAngle(playerid, 2.3026);
			}


			if(player_info[playerid][pd_jail_place] == 3)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, 2334.8467, 2454.9456, 14.9688);
				SetPlayerFacingAngle(playerid, 115.7874);
			}


			player_info[playerid][pd_jail_place] = 0;
			player_info[playerid][pd_jail_time] = 0;
			player_info[playerid][pd_jailed] = 0;
			player_info[playerid][pd_wanted_level] = 0;


			SetPlayerWantedLevel(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);


			return 1;
		}

		case 0:
		{
			if(player_info[playerid][pd_bank] < free_offer_price[playerid])
			{
				SendClientMessage(free_offer[playerid], CGRADD, "У игрока недостаточно денег в банке");
				SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);

				return 1;
			}


			teleport_grace_time[playerid] = 7;
			player_info[free_offer[playerid]][pd_cash] += free_offer_price[playerid];
			player_info[playerid][pd_bank] -= free_offer_price[playerid];


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вы оплатили услуги адвоката %s через банк. Сумма оплаты: $%i",
				PlayerName(free_offer[playerid]),
				free_offer_price[playerid]
			);
			SendClientMessage(
				free_offer[playerid],
				CBLUEE,
				"Вы выпустили %s за $%i",
				PlayerName(playerid),
				free_offer_price[playerid]
			);
			SendClientMessage(playerid, CGREEN, "Теперь вы свободны");


			if(player_info[playerid][pd_jail_place] == 1)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, 1553.4962, -1675.2714, 16.1953);
				SetPlayerFacingAngle(playerid, 95.0636);
			}


			if(player_info[playerid][pd_jail_place] == 2)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, -1607.1873, 721.3649, 12.2721);
				SetPlayerFacingAngle(playerid, 2.3026);
			}


			if(player_info[playerid][pd_jail_place] == 3)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerPosAC(playerid, 2334.8467, 2454.9456, 14.9688);
				SetPlayerFacingAngle(playerid, 115.7874);
			}


			player_info[playerid][pd_jail_place] = 0;
			player_info[playerid][pd_jail_time] = 0;
			player_info[playerid][pd_jailed] = 0;
			player_info[playerid][pd_wanted_level] = 0;


			SetPlayerWantedLevel(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);
		}
	}


	return 1;
}


DialogCreate:JobHireC(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:JobHireC,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Устройство на работу",
		"Посмотреть список доступных работ?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:JobHireC(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	new menu_text[100];

	format(
		menu_text,
		sizeof menu_text,
		"{30C3F0}Выберите работу, Ваш Lvl: {FFFFFF}%i",
		player_info[playerid][pd_level]
	);
	Dialog_Open(
		playerid,
		Dialog:JobList,
		DIALOG_STYLE_LIST,
		menu_text,
		"1. Таксист\t\t\t {2380FA}| 1 лвл\n2. Продавец хот догов\t\t {2380FA}| 1 лвл\n3. Развозчик продуктов\t {2380FA}| 3 лвл\n4. Механик\t\t\t {2380FA}| 2 лвл\n5. Прораб\t\t\t {2380FA}| 3 лвл\n6. Дальнобойщик\t\t {2380FA}| 4 лвл\n7. Водитель автобуса\t\t {2380FA}| 2 лвл\n{82767B}- Уволиться с работы",
		BUTTON_OK,
		"Выйти"
	);


	return 1;
}


DialogResponse:JobList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 3:
		{
			if(player_info[playerid][pd_job] == JOB_MECHANIC)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			if(player_info[playerid][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Вам необходим 2 уровень");


			player_info[playerid][pd_job] = JOB_MECHANIC;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Механика");
			SendClientMessage(playerid, CBLUEE, "Машины механика вы можете найти возле заправок.");


			return 1;
		}

		case 1:
		{
			if(player_info[playerid][pd_job] == JOB_HOTDOG)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			player_info[playerid][pd_job] = JOB_HOTDOG;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Продавца хотдогов");
			SendClientMessage(
				playerid,
				CBLUEE,
				"Для начала работы, вам необходимо подписать контракт с закусной: /hcontract"
			);
			SendClientMessage(
				playerid,
				CBLUEE,
				"Машины вы можете найти в автопарке LS: /GPS - По работе - Стоянка машин"
			);
			SendClientMessage(playerid, CBLUEE, "Заработанные деньги, вы порлучите во время зарплаты");


			return 1;
		}

		case 0:
		{
			if(player_info[playerid][pd_job] == JOB_TAXI)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			player_info[playerid][pd_job] = JOB_TAXI;

			if(player_info[playerid][pd_taxi_level] <= 0)
				player_info[playerid][pd_taxi_level] = 1;


			if(player_info[playerid][pd_taxi_exp] <= 0)
				player_info[playerid][pd_taxi_exp] = 1;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Таксиста");


			return 1;
		}

		case 2:
		{
			if(player_info[playerid][pd_job] == JOB_PRODUCTS)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			if(player_info[playerid][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");


			player_info[playerid][pd_job] = JOB_PRODUCTS;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Развозчика продуктов");
			SendClientMessage(
				playerid,
				CBLUEE,
				"Для начала работы, направляйтесь на склад продуктов / нефтезавод: /GPS"
			);


			return 1;
		}

		case 5:
		{
			if(player_info[playerid][pd_level] < 4)
				return SendClientMessage(playerid, CGRADD, "Вам необходим 4 уровень");


			if(player_info[playerid][pd_job] == JOB_TRUCKER)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			player_info[playerid][pd_job] = JOB_TRUCKER;

			if(player_info[playerid][pd_trucker_level] < 1)
				player_info[playerid][pd_trucker_level] = 1;


			if(player_info[playerid][pd_trucker_exp] < 100)
				player_info[playerid][pd_trucker_exp] = 100;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Дальнобойщика");
			SendClientMessage(playerid, CBLUEE, "Чтобы начать работу, едьте на стоянку аренды машин: /GPS");


			return 1;
		}

		case 4:
		{
			if(player_info[playerid][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");


			if(player_info[playerid][pd_job] == JOB_FOREMAN)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			player_info[playerid][pd_job] = JOB_FOREMAN;


			SendClientMessage(
				playerid,
				CBLUEE,
				"Вас успешно приняли на работу Прораба. Введите: /GPS - По работе - Работа грузчика"
			);
			SendClientMessage(playerid, CBLUEE, "За 1 ящик, перетащенный рабочим, вы получаете 50$");


			return 1;
		}

		case 6:
		{
			if(player_info[playerid][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Вам необходим 2 уровень");


			if(player_info[playerid][pd_job] == JOB_BUS)
				return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");


			player_info[playerid][pd_job] = JOB_BUS;


			SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Водителя автобуса");


			return 1;
		}

		case 7:
		{
			if(player_info[playerid][pd_job] == JOB_NONE)
				return SendClientMessage(playerid, CGRADD, "Вы нигде не работаете");


			player_info[playerid][pd_job] = JOB_NONE;


			SendClientMessage(playerid, CBLUEE, "Вы уволились с работы");
		}
	}


	return 1;
}



CMD:free(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_faction] == F_GOVERNMENT && player_info[playerid][pd_rank] == 2)
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


		if(player_info[playerid][pd_jailed] != 0)
			return SendClientMessage(playerid, CGRADD, "Вы посажены в тюрьму. Команда недоступна");


		new amount;

		if(sscanf(params, "ui", target_id, amount))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /free [ID] [Цена]");


		if(!IsPlayerConnected(target_id))
			return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


		if(player_info[target_id][pd_jailed] != 1)
			return SendClientMessage(playerid, CGRADD, "Человек не в тюрьме.");


		if(!IsPlayerNearPlayer(8.0, playerid, target_id))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		if(!is_logged_in[target_id])
			return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


		if(amount < 100 || amount > 50000)
		{
			SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 100 и больше 50000.");

			return 1;
		}


		if(target_id == playerid)
			return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


		if(!IsPlayerNearPlayer(8.0, playerid, playerid))
			return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


		SendClientMessage(playerid, CBLUEE, "Вы предложили %s выпустить его за $%i", PlayerName(target_id), amount);
		SendClientMessage(target_id, CBLUEE, "Адвокат %s предлагает вам свободу за $%i", PlayerName(playerid), amount);
		Dialog_Show(target_id, Dialog:PaymentMethod);


		free_offer[target_id] = playerid;
		free_offer_price[target_id] = amount;
		free_offer_method[target_id] = 0;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не адвокат.");
}


alias:government("gov")
CMD:government(playerid, const params[])
{
	if(IsPlayerInStateFaction(playerid))
	{
		if(player_info[playerid][pd_level] < 3)
			return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");


		if(flood_delay[playerid] > gettime())
			return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);


		if(player_info[playerid][pd_muted])
			return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);


		if(IsIpAddress(params) || ContainsWebSite(params))
			return MutePlayerForAdvert(playerid);


		new result[64];

		sscanf(params, "S()[64]", result);

		if(isnull(result))
			return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/gov)ernment [текст]");


		new rank_text[40];

		switch(player_info[playerid][pd_faction])
		{
			case 1:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_leader] == F_LSPD)
					rank_text = "Шериф LSPD";

				else if(player_info[playerid][pd_rank] >= 9)
					rank_text = "LSPD";

				else
					return 1;
			}

			case 10:
			{
				if(player_info[playerid][pd_leader] == F_SFPD)
					rank_text = "Шериф SFPD";

				else if(player_info[playerid][pd_rank] >= 9)
					rank_text = "SFPD";

				else
					return 1;
			}

			case 11:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_rank] >= 5)
					rank_text = "Инструктор";
				else
					return 1;
			}

			case 21:
			{
				if(player_info[playerid][pd_leader] == F_LVPD)
					rank_text = "Шериф LVPD";

				else if(player_info[playerid][pd_rank] >= 9)
					rank_text = "LVPD";

				else
					return 1;
			}

			case 2:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_rank] >= 10)
					rank_text = "Директор FBI";

				else if(player_info[playerid][pd_rank] >= 9)
					rank_text = "FBI";

				else
					return 1;
			}

			case 19:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_leader] == F_ARMY_LV)
					rank_text = "Генерал Армии ЛВ";

				else if(player_info[playerid][pd_rank] >= 14)
					rank_text = "Армия ЛВ";

				else
					return 1;
			}

			case 3:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_leader] == F_ARMY_SF)
					rank_text = "Генерал ВМФ";

				else if(player_info[playerid][pd_rank] >= 14)
					rank_text = "ВМФ";

				else
					return 1;
			}

			case 7:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_rank] == 5)
					rank_text = "Мэрия";

				else if(player_info[playerid][pd_rank] == 7)
					rank_text = "Губернатор";

				else
					return 1;
			}

			case F_MEDICS:
			{
				if(!on_duty[playerid])
					return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


				if(player_info[playerid][pd_leader] == F_MEDICS)
					rank_text = "Глав. врач";

				else if(player_info[playerid][pd_rank] >= 6)
					rank_text = "МЧС";

				else
					return 1;
			}

			default:
				SendClientMessage(playerid, CGRADD, "Вам недоступен данный чат.");
		}


		SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
		SendClientMessageToAll(0x0080C0AA, "%s - %s: %s", rank_text, PlayerName(playerid), result);


		flood_delay[playerid] = gettime() + 5;


		return 1;
	}
	else
		return SendClientMessage(playerid, CGRADD, "Вы не представитель департамента.");
}


CMD:edcand(playerid, const params[])
{
	new string[560];

	if(player_info[playerid][pd_admin_level] < 3)
		return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);


	format(
		string,
		sizeof string,
		"1. Проголосовать за - %s {2380FA}( Голосов: %i )\n2. Проголосовать за - %s {2380FA}( Голосов: %i )\n3. Проголосовать за - %s {2380FA}( Голосов: %i )\n4. Проголосовать за - %s {2380FA}( Голосов: %i )\n5. Проголосовать за - %s {2380FA}( Голосов: %i )\n",
		candidate1,
		candidate_votes[0],
		candidate2,
		candidate_votes[1],
		candidate3,
		candidate_votes[2],
		candidate4,
		candidate_votes[3],
		candidate5,
		candidate_votes[4]
	);
	Dialog_Open(
		playerid,
		Dialog:CandidateEditor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Редактор кандидатов:",
		string,
		"Edit",
		BUTTON_CANCEL
	);


	return 1;
}


CMD:candidates(playerid, const params[])
{
	new string[560];

	if(player_info[playerid][pd_level] < 3)
		return SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");


	if(!IsPlayerInRangeOfPoint(playerid, 4.0, 355.2626, 154.1548, 1025.7891))
		return SendClientMessage(playerid, CGRADD, "Вы не у места для голосования.");


	format(
		string,
		sizeof string,
		"1. Проголосовать за - %s {2380FA}( Голосов: %i )\n2. Проголосовать за - %s {2380FA}( Голосов: %i )\n3. Проголосовать за - %s {2380FA}( Голосов: %i )\n4. Проголосовать за - %s {2380FA}( Голосов: %i )\n5. Проголосовать за - %s {2380FA}( Голосов: %i )\n",
		candidate1,
		candidate_votes[0],
		candidate2,
		candidate_votes[1],
		candidate3,
		candidate_votes[2],
		candidate4,
		candidate_votes[3],
		candidate5,
		candidate_votes[4]
	);
	Dialog_Open(
		playerid,
		Dialog:CandidateList,
		DIALOG_STYLE_LIST,
		"{30C3F0}Кандидаты:",
		string,
		"Голос",
		BUTTON_CANCEL
	);


	return 1;
}
