/*
	SRL - faction/government
	Мэрия и выборы
*/
#if defined _srl_faction_government_included
	#endinput
#endif
#define _srl_faction_government_included

#include <YSI_Coding\y_hooks>

// ----- данные модуля -----
new g_Candidate1[50] = "Нет кандидата";
new g_Candidate2[50] = "Нет кандидата";
new g_Candidate3[50] = "Нет кандидата";
new g_Candidate4[50] = "Нет кандидата";
new g_Candidate5[50] = "Нет кандидата";
new g_CandidateVotes[5];

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid == g_GovernmentPickup[3]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1480.8832,-1769.0471,18.7958);
		SetPlayerFacingAngle(playerid, 0.3133);
		DisablePlayerCP(playerid);
		g_PickupCheckpoint[playerid] = 0;
		return true;
	}
	else if(pickupid == g_GovernmentPickup[1]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,0);
		SetPlayerPosAC(playerid,1411.3784,-1789.9296,14.5647);
		SetPlayerFacingAngle(playerid, 94.6852);
		DisablePlayerCP(playerid);
		return true;
	}
	else if(pickupid == g_GovernmentPickup[2]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerPosAC(playerid,366.4958,193.5977,1008.3828);
		SetPlayerFacingAngle(playerid, 91.0948);
		SetPlayerCP(playerid,361.8299,173.7298,1008.3828,1.5);
		g_PickupCheckpoint[playerid] = 2;
		return true;
	}
	else if(pickupid == g_GovernmentPickup[0]) //
	{
		SetCameraBehindPlayer(playerid);
		SetPlayerInterior(playerid,3);
		SetPlayerPosAC(playerid,385.9440,173.6978,1008.3828);
		SetPlayerFacingAngle(playerid, 88.1044);
		SetPlayerCP(playerid,361.8299,173.7298,1008.3828,1.5);
		g_PickupCheckpoint[playerid] = 2;
		return true;
	}
	return 1;
}

hook OnMissionPoint(playerid)
{
	if(g_PickupCheckpoint[playerid] == 2)
	{
		if(GetPlayerInterior(playerid) == 3)
		{
			if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) return (SendClientMessage(playerid, CGRADD, "Вы состоите в организации"), Y_HOOKS_BREAK_RETURN_0);
			if(g_PlayerInfo[playerid][E_PLAYER_BUSINESS] != NO_BUSINESS) return (SendClientMessage(playerid, CGRADD,"Мэрия: Вы бизнесмен"), Y_HOOKS_BREAK_RETURN_0);
			if(g_PlayerInfo[playerid][E_PLAYER_WORKSHOP] != 255) return (SendClientMessage(playerid, CGRADD,"Мэрия: У вас есть автомастерская"), Y_HOOKS_BREAK_RETURN_0);
			if(g_LoaderJob[playerid]) return (SendClientMessage(playerid,CGRADD,"Вы работаете грузчиком. Необходимо уволиться"), Y_HOOKS_BREAK_RETURN_0);
			if(g_MinerJob[playerid]) return (SendClientMessage(playerid,CGRADD,"Вы работаете шахётром. Неоходимо уволиться"), Y_HOOKS_BREAK_RETURN_0);
			Dialog_Show(playerid, Dialog:JobHireC);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnVehicleDriver(playerid, enteredVehicle)
{
	//------------------------------------[City Hall]----------------------------
	if(enteredVehicle >= g_GovernmentVehicles[0] && enteredVehicle <= g_GovernmentVehicles[3])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT) { }
		else
		{
			SendClientMessage(playerid, CGRADD, "Вы не представитель Правительства, данный транспорт вам недоступен");
			RemovePlayerFromVehicleAC(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	g_BallotTaken[playerid] = false;
	return 1;
}

hook OnSpawnPlace(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_GOVERNMENT) return 1;
	SpawnPlayerAt(playerid, 374.4398,190.2159,1014.1875, 177.1133, 3, 0);
	return Y_HOOKS_BREAK_RETURN_0;
}

// Выборы заканчиваются в 55 минут
hook OnSecond(hour, minute, second)
{
	if(!g_ElectionActive || minute < 55) return 1;
	g_ElectionActive = false;
	SendClientMessageToAll(0xD0E324AA, " Внимание! Выборы окончены. Посмотреть результаты голосования можно в мэрии");
	for(new i = 66; i <= 70; i++) { Delete3DText(g_MiscLabels[i]); }
	return 1;
}

alias:government("gov")

DialogResponse:CandidateEditor(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:Candidate1);
		case 1: Dialog_Show(playerid, Dialog:Candidate2);
		case 2: Dialog_Show(playerid, Dialog:Candidate3);
		case 3: Dialog_Show(playerid, Dialog:Candidate4);
		case 4: Dialog_Show(playerid, Dialog:Candidate5);
	}
	return true;
}

stock FormatVoteText(voteText[], size = sizeof(voteText))
{
	format(voteText, size, "{13E876}Итоги голосования:\n{68E0F2}Кандидат 1: %s Голосов: %i\nКандидат 2: %s Голосов: %i\nКандидат 3: %s Голосов: %i\nКандидат 4: %s Голосов: %i\nКандидат 5: %s Голосов: %i",g_Candidate1,g_CandidateVotes[0],g_Candidate2,g_CandidateVotes[1],g_Candidate3,g_CandidateVotes[2],g_Candidate4,g_CandidateVotes[3],g_Candidate5,g_CandidateVotes[4]);
	return 1;
}

stock UpdateVoteLabel()
{
	new voteText[460];
	FormatVoteText(voteText);
	return Update3DText(g_MiscLabels[68], 0x00D900C8, voteText);
}

DialogCreate:Candidate1(playerid)
{
	return Dialog_Open(playerid, Dialog:Candidate1, DIALOG_STYLE_INPUT, "{30C3F0}Кандидат #1",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del", BUTTON_BACK);
}

DialogResponse:Candidate1(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::edcand(playerid, "");
	new textLength = strlen(inputtext);
	if(textLength <=0)
	{
		format(g_Candidate1,40,"Нет кандидата");
		SendClientMessage(playerid,-1,"Кандидат удалён");
		g_CandidateVotes[0] = 0;
		UpdateVoteLabel();
		return callcmd::edcand(playerid, "");
	}
	strmid(g_Candidate1, inputtext, 0, strlen(inputtext), sizeof(g_Candidate1));
	SendClientMessage(playerid,CREDD,"Кандидат #1: %s ",g_Candidate1);
	g_CandidateVotes[0] = 0;
	UpdateVoteLabel();
	return callcmd::edcand(playerid, "");
}

DialogResponse:CandidateList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(!strcmp(g_Candidate1, "Нет кандидата")) return SendClientMessage(playerid,CGRADD,"Кандидат не указан. Голосование невозможно");
				g_CandidateVotes[0] += 1;
				SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", g_Candidate1);
				g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = gettime()+ 3600;
				g_BallotTaken[playerid] = false;
				RemovePlayerAttachedObject(playerid,0);
				SendClientMessage(playerid, 0xFF7837AA,"Ваш голос учтён, спасибо, что пришли на выборы.");
				UpdateVoteLabel();
				return true;
			}
		case 1:
			{
				if(!strcmp(g_Candidate2, "Нет кандидата")) return SendClientMessage(playerid,CGRADD,"Кандидат не указан. Голосование невозможно");
				g_CandidateVotes[1] += 1;
				SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", g_Candidate2);
				g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = gettime()+ 3600;
				g_BallotTaken[playerid] = false;
				RemovePlayerAttachedObject(playerid,0);
				SendClientMessage(playerid, 0xFF7837AA,"Ваш голос учтён, спасибо, что пришли на выборы.");
				UpdateVoteLabel();
				return true;
			}
		case 2:
			{
				if(!strcmp(g_Candidate3, "Нет кандидата")) return SendClientMessage(playerid,CGRADD,"Кандидат не указан. Голосование невозможно");
				g_CandidateVotes[2] += 1;
				SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", g_Candidate3);
				g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = gettime()+ 3600;
				g_BallotTaken[playerid] = false;
				RemovePlayerAttachedObject(playerid,0);
				SendClientMessage(playerid, 0xFF7837AA,"Ваш голос учтён, спасибо, что пришли на выборы.");
				UpdateVoteLabel();
				return true;
			}
		case 3:
			{
				if(!strcmp(g_Candidate4, "Нет кандидата")) return SendClientMessage(playerid,CGRADD,"Кандидат не указан. Голосование невозможно");
				g_CandidateVotes[3] += 1;
				SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", g_Candidate4);
				g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = gettime()+ 3600;
				g_BallotTaken[playerid] = false;
				RemovePlayerAttachedObject(playerid,0);
				SendClientMessage(playerid, 0xFF7837AA,"Ваш голос учтён, спасибо, что пришли на выборы.");
				UpdateVoteLabel();
				return true;
			}
		case 4:
			{
				if(!strcmp(g_Candidate5, "Нет кандидата")) return SendClientMessage(playerid,CGRADD,"Кандидат не указан. Голосование невозможно");
				g_CandidateVotes[4] += 1;
				SendClientMessage(playerid, CBLUEE, "Вы отдали свой голос за {FFFFFF}%s", g_Candidate5);
				g_PlayerInfo[playerid][E_PLAYER_VOTE_COOLDOWN] = gettime()+ 3600;
				g_BallotTaken[playerid] = false;
				RemovePlayerAttachedObject(playerid,0);
				SendClientMessage(playerid, 0xFF7837AA,"Ваш голос учтён, спасибо, что пришли на выборы.");
				UpdateVoteLabel();
				return true;
			}
	}
	return true;
}

DialogCreate:Candidate2(playerid)
{
	return Dialog_Open(playerid, Dialog:Candidate2, DIALOG_STYLE_INPUT, "{30C3F0}Кандидат #2",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del", BUTTON_BACK);
}

DialogResponse:Candidate2(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::edcand(playerid, "");
	new textLength = strlen(inputtext);
	if(textLength <=0)
	{
		format(g_Candidate2,40,"Нет кандидата");
		SendClientMessage(playerid,-1,"Кандидат удалён");
		g_CandidateVotes[1] = 0;
		UpdateVoteLabel();
		return callcmd::edcand(playerid, "");
	}
	strmid(g_Candidate2, inputtext, 0, strlen(inputtext), sizeof(g_Candidate2));
	SendClientMessage(playerid,CREDD,"Кандидат #1: %s ",g_Candidate2);
	g_CandidateVotes[1] = 0;
	UpdateVoteLabel();
	return callcmd::edcand(playerid, "");
}

DialogCreate:Candidate3(playerid)
{
	return Dialog_Open(playerid, Dialog:Candidate3, DIALOG_STYLE_INPUT, "{30C3F0}Кандидат #3",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del", BUTTON_BACK);
}

DialogResponse:Candidate3(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::edcand(playerid, "");
	new textLength = strlen(inputtext);
	if(textLength <=0)
	{
		format(g_Candidate3,40,"Нет кандидата");
		SendClientMessage(playerid,-1,"Кандидат удалён");
		g_CandidateVotes[2] = 0;
		UpdateVoteLabel();
		return callcmd::edcand(playerid, "");
	}
	strmid(g_Candidate3, inputtext, 0, strlen(inputtext), sizeof(g_Candidate3));
	SendClientMessage(playerid,CREDD,"Кандидат #1: %s ",g_Candidate3);
	g_CandidateVotes[2] = 0;
	UpdateVoteLabel();
	return callcmd::edcand(playerid, "");
}

DialogCreate:Candidate4(playerid)
{
	return Dialog_Open(playerid, Dialog:Candidate4, DIALOG_STYLE_INPUT, "{30C3F0}Кандидат #4",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del", BUTTON_BACK);
}

DialogResponse:Candidate4(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::edcand(playerid, "");
	new textLength = strlen(inputtext);
	if(textLength <=0)
	{
		format(g_Candidate4,40,"Нет кандидата");
		SendClientMessage(playerid,-1,"Кандидат удалён");
		g_CandidateVotes[3] = 0;
		UpdateVoteLabel();
		return 	callcmd::edcand(playerid, "");
	}
	strmid(g_Candidate4, inputtext, 0, strlen(inputtext), sizeof(g_Candidate4));
	SendClientMessage(playerid,CREDD,"Кандидат #1: %s ",g_Candidate4);
	g_CandidateVotes[3] = 0;
	UpdateVoteLabel();
	return 	callcmd::edcand(playerid, "");
}

DialogCreate:Candidate5(playerid)
{
	return Dialog_Open(playerid, Dialog:Candidate5, DIALOG_STYLE_INPUT, "{30C3F0}Кандидат #5",
		"Введите имя кандидата, или оставьте строчку пустой для удаления",
		"Done/Del", BUTTON_BACK);
}

DialogResponse:Candidate5(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::edcand(playerid, "");
	new textLength = strlen(inputtext);
	if(textLength <=0)
	{
		format(g_Candidate5,40,"Нет кандидата");
		SendClientMessage(playerid,-1,"Кандидат удалён");
		g_CandidateVotes[4] = 0;
		UpdateVoteLabel();
		return 	callcmd::edcand(playerid, "");
	}
	strmid(g_Candidate5, inputtext, 0, strlen(inputtext), sizeof(g_Candidate5));
	SendClientMessage(playerid,CREDD,"Кандидат #1: %s ",g_Candidate5);
	g_CandidateVotes[4] = 0;
	UpdateVoteLabel();
	return 	callcmd::edcand(playerid, "");
}

DialogCreate:ElectionSystem(playerid)
{
	return Dialog_Open(playerid, Dialog:ElectionSystem, DIALOG_STYLE_LIST, "{30C3F0}Система выборов",
		"Начать выборы\nИзменить кандидатов\nЗавершить выборы",
		"Выбрать", BUTTON_CANCEL);
}

DialogResponse:ElectionSystem(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new hour, minute, second;
	gettime(hour, minute, second);
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(g_ElectionActive == true) return	SendClientMessage(playerid, CGRADD, "Выборы уже начаты");
				if(hour >=0 && minute >=10) return	SendClientMessage(playerid, CGRADD, "Начать выборы можно в начале следующего часа.");
				g_ElectionActive = true;
				SendClientMessageToAll(0xD0E324AA, " Внимание! Начались выборы нового губернатора штата. Проголосовать можно на четвертом этаже в мэрии");
				g_MiscLabels[66] = Create3DText("Внимание! Для участия в голосование\nпройдите на четвертый этаж",CWHITE,371.3375,152.6487,1010.1875,10.0,0,true);
				g_MiscLabels[67] = Create3DText("Проходите в левую комнату\nдля участия в выборах",CWHITE,370.3755,164.4482,1025.7891,20.0,0,true);
				new voteText[460];
				FormatVoteText(voteText);
				g_MiscLabels[68] = Create3DText(voteText,0xFFFF00AA,355.0110,153.2095,1026.5859+0.8,10.0,0,true);
				g_MiscLabels[69] = Create3DText("{5DE01B}Взять бюллетень\n{FFFFFF}нажмите: 'F'",CYELLOW,362.9060,154.0013,1025.7964,20.0,0,true);
				g_MiscLabels[70] = Create3DText("{5DE01B}Проголосовать\n{FFFFFF}нажмите: 'F'",CYELLOW,355.2626,154.1548,1025.7891,20.0,0,true);
				for(new h = 0; h < sizeof(g_CandidateVotes); h++) { g_CandidateVotes[h] = 0; }
			}
		case 1:  callcmd::edcand(playerid, "");
		case 2: { if(g_ElectionActive == false) return	SendClientMessage(playerid, CGRADD, "Выборы не проводятся."); g_ElectionActive = false; SendClientMessage(playerid, CREDD, "Выборы окончены."); Delete3DText(g_MiscLabels[66]); Delete3DText(g_MiscLabels[70]); Delete3DText(g_MiscLabels[67]); Delete3DText(g_MiscLabels[68]); Delete3DText(g_MiscLabels[69]);}
	}
	return true;
}

DialogCreate:CityHallMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:CityHallMenu, DIALOG_STYLE_LIST, "{30C3F0}Управление мэрией:",
		"- Проверить баланс казны\n- Установить процент налога\n- Установить цену за лечение\n- Должники\n- Статистика",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:CityHallMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[400];
	if(!response) return true;
	switch(listitem)
	{
		case 0: SendClientMessage(playerid, CBLUEE, "В казне мэрии: $%i", g_FactionBank[8]);
		case 1:
			{
				if (g_PlayerInfo[playerid][E_PLAYER_LEADER] !=F_GOVERNMENT) return SendClientMessage(playerid, CGRADD, "Вы не губернатор");
				Dialog_Open(playerid, Dialog:TaxMenu, DIALOG_STYLE_INPUT, "{30C3F0}Налог:", "Введите процент налога, взымаемого с граждан:", "Установить", BUTTON_BACK);
			}
		case 2:
			{
				if (g_PlayerInfo[playerid][E_PLAYER_LEADER] !=F_GOVERNMENT) return SendClientMessage(playerid, CGRADD, "Вы не губернатор");
				Dialog_Show(playerid, Dialog:HealPrice);
			}
		case 3:
			{
				SendClientMessage(playerid, CYELLOW, "Должники:");
				for(new h = 0; h < sizeof(g_HouseInfo); h++)
				{
					if(g_HouseInfo[h][E_HOUSE_OWNED] == 1 && g_HouseInfo[h][E_HOUSE_ACCOUNT] <=-2000)
					{
						SendClientMessage(playerid, CBLUEE, "Дом: %i. Должник: %s. Долг: %i", h,g_HouseInfo[h][E_HOUSE_OWNER],g_HouseInfo[h][E_HOUSE_ACCOUNT]);
					}
				}
			}
		case 4:
			{
				format(string,sizeof(string), "{FFCF0F}Продуктов на складе: %i\nМеталлолома на складе: %i\n\n{0FC3FF}Склады:\n{FFFFFF}- LSPD: %i\n{FFFFFF}- ВМФ: %i\n{FFFFFF}- Армия LV: %i\n{FFFFFF}- SFPD: %i\n{FFFFFF}- LVPD: %i\n{FFFFFF}- FBI: %i\n\n{91F72A}Цены:\n- За лечение $%i\n- Налог %i проц.",g_RawMaterials[1],g_RawMaterials[0],
					g_MaterialsStorage[1], g_MaterialsStorage[0],g_MaterialsStorage[13],g_MaterialsStorage[2],g_MaterialsStorage[3],g_MaterialsStorage[4],g_HospitalPrice,g_TaxRate);
				Dialog_Message(playerid, "{30C3F0}Статистика:", string, BUTTON_OK);
			}
	}
	return true;
}

DialogResponse:TaxMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::fm(playerid, "");
	if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:TaxMenu, DIALOG_STYLE_INPUT, "{30C3F0}Налог государству:", "Введите сумму налога, взымаемого с граждан: {8A8185}(От 1 до 20 процентов)", "Установить", "Отменить");
	new amount;
	amount = strval(inputtext);
	if(amount < 1 || amount > 20) return Dialog_Open(playerid, Dialog:TaxMenu, DIALOG_STYLE_INPUT, "{30C3F0}Налог государству:", "Введите сумму налога, взымаемого с граждан: {8A8185}(От 1 до 20 процентов)", "Установить", "Отменить");
	g_TaxRate = amount;
	SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
	SendClientMessageToAll(0x0080C0AA, "Взымаемый налог с граждан установлен в размере - %i процента",g_TaxRate);
	return true;
}

DialogCreate:PaymentMethod(playerid)
{
	return Dialog_Open(playerid, Dialog:PaymentMethod, DIALOG_STYLE_LIST, "{30C3F0}Выберите способ оплаты:",
		"- Оплатить через банк\n- Оплатить наличными",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:PaymentMethod(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!IsPlayerConnected(g_FreeOffer[playerid])) return SendClientMessage(playerid, CGRADD, "Игрок уже вышел с сервера."); // audit bug: array index
	if(!response) return true;
	switch(listitem)
	{
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_CASH] < g_FreeOfferPrice[playerid])
				{
					SendClientMessage(g_FreeOffer[playerid], CGRADD, "У этого игрока нет столько денег на руках.");
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					return true;
				}
				g_TeleportGraceTime[playerid] = 7;
				g_PlayerInfo[g_FreeOffer[playerid]][E_PLAYER_CASH] +=g_FreeOfferPrice[playerid];
				GivePlayerMoneyAC(playerid,-g_FreeOfferPrice[playerid]);
				SendClientMessage(playerid, CBLUEE,"Вы оплатили услуги адвоката %s наличными. Сумма оплаты: $%i",PLAYER_NAME(g_FreeOffer[playerid]), g_FreeOfferPrice[playerid]);
				SendClientMessage(g_FreeOffer[playerid], CBLUEE,"Вы выпустили %s за $%i",PLAYER_NAME(playerid), g_FreeOfferPrice[playerid]);
				SendClientMessage(playerid, CGREEN, "Теперь вы свободны");
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 1)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,1553.4962,-1675.2714,16.1953);//Тюрьма
					SetPlayerFacingAngle(playerid, 95.0636);
				}
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 2)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,-1607.1873,721.3649,12.2721);//Тюрьма
					SetPlayerFacingAngle(playerid, 2.3026);
				}
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 3)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,2334.8467,2454.9456,14.9688);//Тюрьма
					SetPlayerFacingAngle(playerid, 115.7874);
				}
				g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAILED] = 0;
				g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				return true;
			}
		case 0:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_BANK] < g_FreeOfferPrice[playerid])
				{
					SendClientMessage(g_FreeOffer[playerid], CGRADD, "У игрока недостаточно денег в банке");
					SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);
					return true;
				}
				g_TeleportGraceTime[playerid] = 7;
				g_PlayerInfo[g_FreeOffer[playerid]][E_PLAYER_CASH] +=g_FreeOfferPrice[playerid];
				g_PlayerInfo[playerid][E_PLAYER_BANK] -=g_FreeOfferPrice[playerid];
				SendClientMessage(playerid, CBLUEE,"Вы оплатили услуги адвоката %s через банк. Сумма оплаты: $%i",PLAYER_NAME(g_FreeOffer[playerid]), g_FreeOfferPrice[playerid]);
				SendClientMessage(g_FreeOffer[playerid], CBLUEE,"Вы выпустили %s за $%i",PLAYER_NAME(playerid), g_FreeOfferPrice[playerid]);
				SendClientMessage(playerid, CGREEN, "Теперь вы свободны");
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 1)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,1553.4962,-1675.2714,16.1953);//Тюрьма
					SetPlayerFacingAngle(playerid, 95.0636);
				}
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 2)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,-1607.1873,721.3649,12.2721);//Тюрьма
					SetPlayerFacingAngle(playerid, 2.3026);
				}
				if(g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] == 3)
				{
					SetPlayerInterior(playerid, 0);
					SetPlayerPosAC(playerid,2334.8467,2454.9456,14.9688);//Тюрьма
					SetPlayerFacingAngle(playerid, 115.7874);
				}
				g_PlayerInfo[playerid][E_PLAYER_JAIL_PLACE] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAIL_TIME] = 0;
				g_PlayerInfo[playerid][E_PLAYER_JAILED] = 0;
				g_PlayerInfo[playerid][E_PLAYER_WANTED_LEVEL] = 0;
				SetPlayerWantedLevel(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
			}
	}
	return true;
}

DialogCreate:JobHireC(playerid)
{
	return Dialog_Open(playerid, Dialog:JobHireC, DIALOG_STYLE_MSGBOX, "{30C3F0}Устройство на работу",
		"Посмотреть список доступных работ?",
		BUTTON_YES, BUTTON_NO);
}

DialogResponse:JobHireC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	new menuText[100];
	format(menuText,sizeof(menuText), "{30C3F0}Выберите работу, Ваш Lvl: {FFFFFF}%i",g_PlayerInfo[playerid][E_PLAYER_LEVEL]);
	Dialog_Open(playerid, Dialog:JobList, DIALOG_STYLE_LIST, menuText, "1. Таксист\t\t\t {2380FA}| 1 лвл\n2. Продавец хот догов\t\t {2380FA}| 1 лвл\n3. Развозчик продуктов\t {2380FA}| 3 лвл\n4. Механик\t\t\t {2380FA}| 2 лвл\n5. Прораб\t\t\t {2380FA}| 3 лвл\n6. Дальнобойщик\t\t {2380FA}| 4 лвл\n7. Водитель автобуса\t\t {2380FA}| 2 лвл\n{82767B}- Уволиться с работы", BUTTON_OK, "Выйти");
	return true;
}

DialogResponse:JobList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_MECHANIC) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, "Вам необходим 2 уровень");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_MECHANIC;
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Механика");
				SendClientMessage(playerid, CBLUEE, "Машины механика вы можете найти возле заправок.");
				return true;
			}
		case 1:
			{
			//	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 1) return	SendMe(playerid, CGRADD, "Вам необходим 2 уровень");
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_HOTDOG) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_HOTDOG;
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Продавца хотдогов");
				SendClientMessage(playerid, CBLUEE, "Для начала работы, вам необходимо подписать контракт с закусной: /hcontract");
				SendClientMessage(playerid, CBLUEE, "Машины вы можете найти в автопарке LS: /GPS - По работе - Стоянка машин");
				SendClientMessage(playerid, CBLUEE, "Заработанные деньги, вы порлучите во время зарплаты");
				return true;
			}
		case 0:
			{
			//if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return 	SendMe(playerid, CGRADD, "Вам необходим 2 уровень");
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TAXI) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_TAXI;
				if(g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL] <=0) { g_PlayerInfo[playerid][E_PLAYER_TAXI_LEVEL] = 1;}
				if(g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP] <=0) { g_PlayerInfo[playerid][E_PLAYER_TAXI_EXP] = 1;}
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Таксиста");
				return true;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_PRODUCTS) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return	SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_PRODUCTS;
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Развозчика продуктов");
				SendClientMessage(playerid, CBLUEE, "Для начала работы, направляйтесь на склад продуктов / нефтезавод: /GPS");
				return true;
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 4) return	SendClientMessage(playerid, CGRADD, "Вам необходим 4 уровень");
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_TRUCKER) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_TRUCKER;
				if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL] < 1){ g_PlayerInfo[playerid][E_PLAYER_TRUCKER_LEVEL] = 1; }
				if(g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] < 100){ g_PlayerInfo[playerid][E_PLAYER_TRUCKER_EXP] = 100; }
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Дальнобойщика");
				SendClientMessage(playerid, CBLUEE, "Чтобы начать работу, едьте на стоянку аренды машин: /GPS");
				return true;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return	SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_FOREMAN) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_FOREMAN;
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Прораба. Введите: /GPS - По работе - Работа грузчика");
				SendClientMessage(playerid, CBLUEE, "За 1 ящик, перетащенный рабочим, вы получаете 50$");
				return true;
			}
		case 6:
			{

				if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 2) return	SendClientMessage(playerid, CGRADD, "Вам необходим 2 уровень");
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_BUS) return SendClientMessage(playerid, CGRADD, "Вы уже устроены на данную работу");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_BUS;
				SendClientMessage(playerid, CBLUEE, "Вас успешно приняли на работу Водителя автобуса");
				return true;
			}
		case 7:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_NONE) return SendClientMessage(playerid, CGRADD, "Вы нигде не работаете");
				g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
				SendClientMessage(playerid, CBLUEE, "Вы уволились с работы");
			}
	}
	return 1;
}

CMD:free(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_GOVERNMENT && g_PlayerInfo[playerid][E_PLAYER_RANK] == 2)
	{
		if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
		if(g_PlayerInfo[playerid][E_PLAYER_JAILED] !=0) return SendClientMessage(playerid, CGRADD,  "Вы посажены в тюрьму. Команда недоступна");
		new amount;
		if(sscanf(params, "ui", targetId, amount)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /free [ID] [Цена]");
		if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND); // audit bug: sscanf 'u' may return INVALID_PLAYER_ID, which was used as an array index
		if(g_PlayerInfo[targetId][E_PLAYER_JAILED] != 1) return SendClientMessage(playerid, CGRADD, "Человек не в тюрьме.");
		if (!IsPlayerNearPlayer(8.0, playerid, targetId)) return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
		if(amount < 100 || amount > 50000) { SendClientMessage(playerid, CGRADD, "Цена не может быть меньше 100 и больше 50000."); return true; }
		if(targetId == playerid)  return  SendClientMessage(playerid,CGRADD, MSG_OWN_ID);
		if(!IsPlayerNearPlayer(8.0, playerid, playerid)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
		SendClientMessage(playerid, CBLUEE, "Вы предложили %s выпустить его за $%i",PLAYER_NAME(targetId),amount);
		SendClientMessage(targetId, CBLUEE, "Адвокат %s предлагает вам свободу за $%i",PLAYER_NAME(playerid),amount);
		Dialog_Show(targetId, Dialog:PaymentMethod);
		g_FreeOffer[targetId] = playerid;
		g_FreeOfferPrice[targetId] = amount;
		g_FreeOfferMethod[targetId] = 0;
		return true;

	}
	else return SendClientMessage(playerid, CGRADD, "Вы не адвокат.");
}

CMD:government(playerid, const params[]) // audit pawn.cmd
{
	if(IsPlayerInStateFaction(playerid))
	{
		if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, "Вам нужен 3 уровень");
		if(g_FloodDelay[playerid] > gettime() ) return SendClientMessage(playerid, 0xFF7979AA, MSG_DONT_FLOOD);
		if(g_PlayerInfo[playerid][E_PLAYER_MUTED] == true) return SendClientMessage(playerid, TEAM_CYAN_COLOR, MSG_MUTED);
		if(IsIpAddress(params) || ContainsWebSite(params)) return MutePlayerForAdvert(playerid);
		new result[64];
		sscanf(params, "S()[64]", result);
		if(!strlen(result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} (/gov)ernment [текст]");
		new rankText[40];
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 1:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_LSPD) { rankText = "Шериф LSPD"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 9) { rankText = "LSPD"; }
					else return true;
				}
			case 10:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_SFPD) { rankText = "Шериф SFPD"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 9) { rankText = "SFPD"; }
					else return true;
				}
			case 11:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 5) { rankText = "Инструктор"; }
					else return true;
				}
			case 21:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_LVPD) { rankText = "Шериф LVPD"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 9) { rankText = "LVPD"; }
					else return true;
				}
			case 2:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 10) { rankText = "Директор FBI"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 9) { rankText = "FBI"; }
					else return true;
				}
			case 19:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_ARMY_LV) { rankText = "Генерал Армии ЛВ"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 14) { rankText = "Армия ЛВ"; }
					else return true;
				}
			case 3:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_ARMY_SF) { rankText = "Генерал ВМФ"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 14) { rankText = "ВМФ"; }
					else return true;
				}
			case 7:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_RANK] == 5) { rankText = "Мэрия"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] == 7) { rankText = "Губернатор"; }
					else return true;
				}
			case F_MEDICS:
				{
					if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
					if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_MEDICS) { rankText = "Глав. врач"; }
					else if(g_PlayerInfo[playerid][E_PLAYER_RANK] >= 6) { rankText = "МЧС"; }
					else return true;
				}
			default: SendClientMessage(playerid, CGRADD,"Вам недоступен данный чат.");
		}
		SendClientMessageToAll(-1, "~~~~~~~~~~~~~~~~~~~~~~~ Государственные новости ~~~~~~~~~~~~~~~~~~~~~~~");
		SendClientMessageToAll(0x0080C0AA, "%s - %s: %s", rankText, PLAYER_NAME(playerid), result);
		g_FloodDelay[playerid] = gettime() + 5;
		return true;
	}
	else return SendClientMessage(playerid, CGRADD,"Вы не представитель департамента.");
}

CMD:edcand(playerid, const params[]) // audit pawn.cmd
{
	new string[560];
	if(g_PlayerInfo[playerid][E_PLAYER_ADMIN_LEVEL] < 3) return SendClientMessage(playerid, CGRADD, MSG_NO_ACCESS);
	format(string, sizeof(string), "1. Проголосовать за - %s {2380FA}( Голосов: %i )\n2. Проголосовать за - %s {2380FA}( Голосов: %i )\n3. Проголосовать за - %s {2380FA}( Голосов: %i )\n4. Проголосовать за - %s {2380FA}( Голосов: %i )\n5. Проголосовать за - %s {2380FA}( Голосов: %i )\n",g_Candidate1,g_CandidateVotes[0],g_Candidate2,g_CandidateVotes[1],g_Candidate3,g_CandidateVotes[2],g_Candidate4,g_CandidateVotes[3],g_Candidate5,g_CandidateVotes[4]);
	Dialog_Open(playerid, Dialog:CandidateEditor, DIALOG_STYLE_LIST, "{30C3F0}Редактор кандидатов:", string, "Edit", BUTTON_CANCEL);
	return true;
}

CMD:candidates(playerid, const params[]) // audit pawn.cmd
{
	new string[560];
	if(g_PlayerInfo[playerid][E_PLAYER_LEVEL] < 3) return	SendClientMessage(playerid, CGRADD, "Вам необходим 3 уровень");
	if(!IsPlayerInRangeOfPoint(playerid, 4.0, 355.2626, 154.1548, 1025.7891)) return	SendClientMessage(playerid,CGRADD,"Вы не у места для голосования.");
	format(string, sizeof(string), "1. Проголосовать за - %s {2380FA}( Голосов: %i )\n2. Проголосовать за - %s {2380FA}( Голосов: %i )\n3. Проголосовать за - %s {2380FA}( Голосов: %i )\n4. Проголосовать за - %s {2380FA}( Голосов: %i )\n5. Проголосовать за - %s {2380FA}( Голосов: %i )\n",g_Candidate1,g_CandidateVotes[0],g_Candidate2,g_CandidateVotes[1],g_Candidate3,g_CandidateVotes[2],g_Candidate4,g_CandidateVotes[3],g_Candidate5,g_CandidateVotes[4]);
	Dialog_Open(playerid, Dialog:CandidateList, DIALOG_STYLE_LIST, "{30C3F0}Кандидаты:", string, "Голос", BUTTON_CANCEL);
	return true;
}
