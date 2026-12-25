#if defined _srl_player_profile_included
	#endinput
#endif
#define _srl_player_profile_included

#include <YSI_Coding\y_hooks>

static bool:name_tags_off[MAX_PLAYERS];



hook OnPlayerReset(playerid)
{
	name_tags_off[playerid] = false;

	return 1;
}



stock ChangePlayerName(playerid)
{
	new
		old_name[MAX_PLAYER_NAME],
		string[200],
		key = player_info[playerid][pd_house],
		workshop = player_info[playerid][pd_workshop],
		business_id = player_info[playerid][pd_business];

	GetPlayerName(playerid, old_name, sizeof old_name);


	if(player_info[playerid][pd_house] != NO_HOUSE)
	{
		if(strcmp(old_name, house_info[player_info[playerid][pd_house]][hd_owner], true) == 0)
		{
			strmid(
				house_info[key][hd_owner],
				requested_nickname[playerid],
				0,
				strlen(requested_nickname[playerid]),
				255
			);
		}
	}


	if(player_info[playerid][pd_workshop] != 255)
	{
		if(strcmp(old_name, workshop_info[player_info[playerid][pd_workshop]][wd_owner], true) == 0)
		{
			strmid(
				workshop_info[workshop][wd_owner],
				requested_nickname[playerid],
				0,
				strlen(requested_nickname[playerid]),
				255
			);
		}
	}


	if(business_id != NO_BUSINESS)
	{
		if(business_id > 100)
		{
			business_id -= 100;

			strmid(
				fuel_station_info[business_id][fsd_owner],
				requested_nickname[playerid],
				0,
				strlen(requested_nickname[playerid]),
				255
			);
		}
		else
		{
			strmid(
				business_info[business_id][bd_owner],
				requested_nickname[playerid],
				0,
				strlen(requested_nickname[playerid]),
				255
			);
		}


		SaveProperties();
	}


	SetPlayerName(playerid, next_nickname);
	Account_Rename(old_name, next_nickname);
	format(string, sizeof string, "<< %s сменил(a) своё имя и фамилию на: %s >>", old_name, next_nickname);
	WriteLog("Setname", string);
	SendClientMessageToAll(CORANGE, string);


	player_info[playerid][pd_ip_check] = false;

	new account = Account_Open(next_nickname);

	Account_SetString(account, "old_name", old_name);
	Account_Close(account);
	SavePlayer(playerid);
	SendClientMessage(playerid, CGREEN, "Ваш ник одобрен. Теперь вас зовут: {FFFF1F}%s.", next_nickname);
	SendClientMessage(playerid, CYELLOW, "Выйдите из игры и пропишите новый ник в окне SA-MP клиента.");
	SavePlayer(playerid);
	KickPlayerDelayed(playerid);


	return 1;
}


stock ShowPlayerStats(playerid, targetid)
{
	if(IsPlayerConnected(playerid))
	{
		if(IsPlayerConnected(targetid))
		{
			new sex_text[32];

			switch(player_info[targetid][pd_sex])
			{
				case 1:
					sex_text = "Мужчина";

				case 2:
					sex_text = "Женщина";
			}


			new faction_text[32];

			switch(player_info[targetid][pd_faction])
			{
				case 0:
					faction_text = "-";

				case 1:
					faction_text = "Полиция LS";

				case 2:
					faction_text = "ФБР";

				case 3:
					faction_text = "ВМФ";

				case 4:
					faction_text = "Байкеры";

				case 5:
					faction_text = "ЛКН";

				case 6:
					faction_text = "Yakuza";

				case 7:
					faction_text = "Мэрия";

				case 8:
					faction_text = "Казино";

				case 9:
					faction_text = "SA News";

				case 10:
					faction_text = "SFPD";

				case 11:
					faction_text = "Автошкола";

				case 12:
					faction_text = "The Ballas Gang";

				case 13:
					faction_text = "Vagos Gang";

				case 14:
					faction_text = "Русская Мафия";

				case 15:
					faction_text = "Grove Street";

				case 17:
					faction_text = "The Aztecas Gang";

				case 18:
					faction_text = "The Rifa Gang";

				case 19:
					faction_text = "Армия ЛВ";

				case 21:
					faction_text = "LVPD";

				case F_MEDICS:
					faction_text = "МЧС";
			}


			new
				job_text[30],
				rank_text[30];

			switch(player_info[targetid][pd_faction])
			{
				case 5:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Дон";

						case 9:
							rank_text = "Консильери";

						case 8:
							rank_text = "Младший Босс";

						case 7:
							rank_text = "Капо";

						case 6:
							rank_text = "Сотто-Капо";

						case 5:
							rank_text = "Боец";

						case 4:
							rank_text = "Солдато";

						case 3:
							rank_text = "Сомбаттенте";

						case 2:
							rank_text = "Ассосиато";

						case 1:
							rank_text = "Новицио";
					}
				}

				case 11:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 8:
							rank_text = "Управляющий";

						case 7:
							rank_text = "Директор";

						case 6:
							rank_text = "Старший менеджер";

						case 5:
							rank_text = "Мл. менеджер";

						case 4:
							rank_text = "Координатор";

						case 3:
							rank_text = "Инструктор";

						case 2:
							rank_text = "Экзаменатор";

						case 1:
							rank_text = "Стажёр";
					}
				}

				case 12:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Биг Вилли";

						case 9:
							rank_text = "Райч Нига";

						case 8:
							rank_text = "Фолкс";

						case 7:
							rank_text = "Федерал Блок";

						case 6:
							rank_text = "Гангстер";

						case 5:
							rank_text = "Ап Бро";

						case 4:
							rank_text = "Гун брo";

						case 3:
							rank_text = "Крэкер";

						case 2:
							rank_text = "Младший Нига";

						case 1:
							rank_text = "Блайд";
					}
				}

				case 17:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Падре";

						case 9:
							rank_text = "Нестро";

						case 8:
							rank_text = "Тесосеро";

						case 7:
							rank_text = "Инвасор";

						case 6:
							rank_text = "Сабио";

						case 5:
							rank_text = "Мирандо";

						case 4:
							rank_text = "Лас Геррас";

						case 3:
							rank_text = "Геттор";

						case 2:
							rank_text = "Тирадор";

						case 1:
							rank_text = "Перро";
					}
				}

				case 18:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Падре";

						case 9:
							rank_text = "Аджунто";

						case 8:
							rank_text = "Ауторидад";

						case 7:
							rank_text = "Бандидо";

						case 6:
							rank_text = "Эрмано";

						case 5:
							rank_text = "Джуниор";

						case 4:
							rank_text = "Мачo";

						case 3:
							rank_text = "Амиго";

						case 2:
							rank_text = "Новато";

						case 1:
							rank_text = "Ладрон";
					}
				}

				case 13:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Падре";

						case 9:
							rank_text = "Падрино";

						case 8:
							rank_text = "Лидер VEG";

						case 7:
							rank_text = "Ассосиато";

						case 6:
							rank_text = "VEG";

						case 5:
							rank_text = "Амиго";

						case 4:
							rank_text = "Верификадо";

						case 3:
							rank_text = "Локал";

						case 2:
							rank_text = "Криминаль";

						case 1:
							rank_text = "Новато";
					}
				}

				case 15:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Мэд Дог";

						case 9:
							rank_text = "Легенда";

						case 8:
							rank_text = "Де Кинг";

						case 7:
							rank_text = "Мобста";

						case 6:
							rank_text = "О.Г.";

						case 5:
							rank_text = "Гангста";

						case 4:
							rank_text = "Юонг";

						case 3:
							rank_text = "Килла";

						case 2:
							rank_text = "Хастла";

						case 1:
							rank_text = "Плэйя";
					}
				}

				case 14:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Авторитет";

						case 9:
							rank_text = "Вор в законе";

						case 8:
							rank_text = "Вор";

						case 7:
							rank_text = "Браток";

						case 6:
							rank_text = "Свояк";

						case 5:
							rank_text = "Блатной";

						case 4:
							rank_text = "Барыга";

						case 3:
							rank_text = "Бык";

						case 2:
							rank_text = "Фраер";

						case 1:
							rank_text = "Шнырь";
					}
				}

				case 6:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Кумитё";

						case 9:
							rank_text = "Оябун-кобун";

						case 8:
							rank_text = "Cайко комон";

						case 7:
							rank_text = "Оядзи";

						case 6:
							rank_text = "Камбу";

						case 5:
							rank_text = "Со-хобунтё";

						case 4:
							rank_text = "Вакагасира";

						case 3:
							rank_text = "Сятейгасира";

						case 2:
							rank_text = "Кёдай";

						case 1:
							rank_text = "Вакасю";
					}
				}

				case 9, 16, 20:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Ген. Директор";

						case 9:
							rank_text = "Программный Директор";

						case 8:
							rank_text = "Технический Директор";

						case 7:
							rank_text = "Главный Редактор";

						case 6:
							rank_text = "Редактор";

						case 5:
							rank_text = "Менеджер";

						case 4:
							rank_text = "Ведущий";

						case 3:
							rank_text = "Репортёр";

						case 2:
							rank_text = "Звукооператор";

						case 1:
							rank_text = "Стажер";
					}
				}

				case 8:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 5:
							rank_text = "Директор";

						case 4:
							rank_text = "Зам. директора";

						case 3:
							rank_text = "Крупье";

						case 2:
							rank_text = "Охранник";

						case 1:
							rank_text = "Чипер";
					}
				}

				case 19, 3:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 16:
							rank_text = "Генерал";

						case 15:
							rank_text = "Полковник";

						case 14:
							rank_text = "Подполковник";

						case 13:
							rank_text = "Майор";

						case 12:
							rank_text = "Капитан";

						case 11:
							rank_text = "Ст. Лейтенант";

						case 10:
							rank_text = "Лейтенант";

						case 9:
							rank_text = "Мл. Лейтенант";

						case 8:
							rank_text = "Ст. Прапорщик";

						case 7:
							rank_text = "Прапорщик";

						case 6:
							rank_text = "Старшина";

						case 5:
							rank_text = "Ст. Сержант";

						case 4:
							rank_text = "Сержант";

						case 3:
							rank_text = "Мл. Сержант";

						case 2:
							rank_text = "Ефрейтор";

						case 1:
							rank_text = "Рядовой";
					}
				}

				case 2:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 10:
							rank_text = "Директор FBI";

						case 9:
							rank_text = "Зам.Директора FBI";

						case 8:
							rank_text = "Инспектор FBI";

						case 7:
							rank_text = "Глава отдела CID";

						case 6:
							rank_text = "Глава отдела GNC";

						case 5:
							rank_text = "Агент отдела CID";

						case 4:
							rank_text = "Агент отдела GNC";

						case 3:
							rank_text = "Мл. Агент";

						case 2:
							rank_text = "Дежурный";

						case 1:
							rank_text = "Стажёр";
					}
				}

				case 7:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 7:
							rank_text = "Губернатор";

						case 6:
							rank_text = "Заместитель";

						case 5:
							rank_text = "Член ФССП";

						case 4:
							rank_text = "Начальник охраны";

						case 3:
							rank_text = "Охранник";

						case 2:
							rank_text = "Адвокат";

						case 1:
							rank_text = "Секретарь";
					}
				}

				case 10, 21, 1:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 15:
							rank_text = "Шериф";

						case 14:
							rank_text = "Полковник";

						case 13:
							rank_text = "Подполковник";

						case 12:
							rank_text = "Майор";

						case 11:
							rank_text = "Капитан";

						case 10:
							rank_text = "Ст. Лейтенант";

						case 9:
							rank_text = "Лейтенант";

						case 8:
							rank_text = "Мл. Лейтенант";

						case 7:
							rank_text = "Ст. Прапорщик";

						case 6:
							rank_text = "Прапорщик";

						case 5:
							rank_text = "Ст. Сержант";

						case 4:
							rank_text = "Сержант";

						case 3:
							rank_text = "Мл. Сержант";

						case 2:
							rank_text = "Офицер";

						case 1:
							rank_text = "Кадет";
					}
				}

				case 4:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 9:
							rank_text = "Президент";

						case 8:
							rank_text = "Вице-президент";

						case 7:
							rank_text = "Treasurer";

						case 6:
							rank_text = "Sergeant At Arms";

						case 5:
							rank_text = "Road Captain";

						case 4:
							rank_text = "Member";

						case 3:
							rank_text = "Prospect";

						case 2:
							rank_text = "Hang around";

						case 1:
							rank_text = "Support";
					}
				}

				case F_MEDICS:
				{
					switch(player_info[targetid][pd_rank])
					{
						case 9:
							rank_text = "Глав. Врач";

						case 8:
							rank_text = "Зам.глав врача";

						case 7:
							rank_text = "Хирург";

						case 6:
							rank_text = "Психолог";

						case 5:
							rank_text = "Доктор";

						case 4:
							rank_text = "Спасатель";

						case 3:
							rank_text = "Мед.брат";

						case 2:
							rank_text = "Санитар";

						case 1:
							rank_text = "Интерн";
					}
				}

				default:
				{
					if(player_info[targetid][pd_rank] <= 0)
						rank_text = "-";
				}
			}


			switch(player_info[targetid][pd_job])
			{
				case 1:
					job_text = "Водитель автобуса";

				case 2:
					job_text = "Механик";

				case 3:
					job_text = "Продавец хотдогов";

				case 4:
					job_text = "Таксист";

				case 5:
					job_text = "Развозчик продуктов";

				case 8:
					job_text = "Прораб";

				case 9:
					job_text = "Дальнобойщик";

				default:
					job_text = "Без работы";
			}


			new property = player_info[targetid][pd_business];

			if(property != NO_BUSINESS)
				job_text = "Бизнесмен";


			new vip_text[40];

			switch(player_info[targetid][pd_level])
			{
				case 1..3:
					vip_text = "Новичок";

				case 4..7:
					vip_text = "Начинающий";

				case 8..11:
					vip_text = "Уверенный";

				case 12..20:
					vip_text = "Освоившийся";

				default:
					vip_text = "Постоянный игрок";
			}


			switch(player_info[targetid][pd_vip])
			{
				case 1:
					vip_text = "BRONZE VIP";

				case 2:
					vip_text = "SILVER VIP";

				case 3:
					vip_text = "GOLD VIP";
			}


			new
				business[30],
				house[40];

			if(player_info[targetid][pd_business] != NO_BUSINESS)
				business = "Есть";
			else
				business = "Нет";


			if(player_info[targetid][pd_house] != NO_HOUSE)
				house = "Есть";
			else
				house = "Нет";


			new
				cash = player_info[targetid][pd_cash],
				arrest_count = player_info[targetid][pd_wanted_deaths],
				wanted = player_info[targetid][pd_wanted_level],
				level = player_info[targetid][pd_level],
				exp = player_info[targetid][pd_exp],
				next_level = player_info[targetid][pd_level] + 1,
				exp_needed = next_level * level_exp,
				phone_number = player_info[targetid][pd_phone_number],
				warns = player_info[targetid][pd_warns],
				lawfulness = player_info[targetid][pd_lawfulness],
				addiction = player_info[targetid][pd_drug_addiction],
				player_ip[30];

			GetPlayerIp(targetid, player_ip, sizeof player_ip);

			new stats_text[750];

			format(
				stats_text,
				sizeof stats_text,
				"{FFFFFF}Дата регистрации:\t\t\t%s\nИмя:\t\t\t\t\t{007fff}%s\n\n{FFFFFF}Уровень:\t\t\t\t%i\nExp:\t\t\t\t\t%i из %i\nДеньги:\t\t\t\t\t%i\nНомер телефона:\t\t\t%i\nВарнов:\t\t\t\t%i/3\nЗаконопослушность:\t\t\t%i\nНаркозависимость:\t\t\t%i\nСмертей в розыске:\t\t\t%i\nУровень розыска:\t\t\t%i\n\nОрганизация:\t\t\t\t%s\nРанг:\t\t\t\t\t%s\nДолжность:\t\t\t\t%s\nПол:\t\t\t\t\t%s\n\nДом:\t\t\t\t\t%s\nБизнес:\t\t\t\t\t%s\nСтатус:\t\t\t\t\t{EBDD21}%s",
				player_temp[targetid][pt_register_date],
				PlayerName(targetid),
				level,
				exp,
				exp_needed,
				cash,
				phone_number,
				warns,
				lawfulness,
				addiction,
				arrest_count,
				wanted,
				faction_text,
				rank_text,
				job_text,
				sex_text,
				house,
				business,
				vip_text
			);
			Dialog_Open(
				playerid,
				Dialog:CharacterStats,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Статистика персонажа:",
				stats_text,
				BUTTON_BACK,
				BUTTON_HIDE
			);
		}
	}

	return 1;
}


stock GiveReferralBonus(playerid)
{
	new referrer_name[50];

	if(player_info[playerid][pd_level] == 3)
	{
		if(player_info[playerid][pd_exp] == 1)
		{
			new name[MAX_PLAYER_NAME];

			GetPlayerName(playerid, name, sizeof name);

			if(Account_Exists(name))
			{
				new friend_account = Account_Open(name);

				Account_GetString(friend_account, "referrer", referrer_name);
				Account_Close(friend_account);
			}


			new online_name[MAX_PLAYER_NAME];

			foreach(new s : Player)
			{
				if(is_logged_in[s])
				{
					GetPlayerName(s, online_name, MAX_PLAYER_NAME);

					if(!strcmp(online_name, referrer_name, true) && strcmp(referrer_name, PlayerName(playerid), true))
					{
						SendClientMessage(s, CNEWS, "Вы получили 100 000$, за приглашённого друга!");
						GivePlayerMoneyAC(s, 100000);


						player_info[s][pd_login_notice] = 0;

						new friend_account = Account_Open(PlayerName(s));

						Account_SetString(friend_account, "referrer", "-");
						Account_Close(friend_account);


						return 1;
					}

					else if(Account_Exists(referrer_name))
					{
						new friend_account = Account_Open(referrer_name);

						Account_SetInt(friend_account, "login_notice", 3);
						Account_Close(friend_account);

						return 1;
					}
				}
			}
		}
	}

	return 1;
}


stock SetPlayerSkills(playerid)
{
	if(player_info[playerid][pd_gun_skill][0] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 100);


	if(player_info[playerid][pd_gun_skill][1] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 100);


	if(player_info[playerid][pd_gun_skill][5] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 100);


	if(player_info[playerid][pd_gun_skill][2] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 100);


	if(player_info[playerid][pd_gun_skill][3] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 100);


	if(player_info[playerid][pd_gun_skill][4] >= 100)
		SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 1000);
	else
		SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 100);


	return 1;
}


stock SetPlayerFactionColor(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case 0:
			SetPlayerColor(playerid, 0xFFFFFF20);

		case 1:
			SetPlayerColor(playerid, CDBLUE);

		case 2:
			SetPlayerColor(playerid, 0x313131AA);

		case 3:
			SetPlayerColor(playerid, CGREEN);

		case 4:
			SetPlayerColor(playerid, 0xB30000AA);

		case 5:
			SetPlayerColor(playerid, 0xDDA701FF);

		case 6:
			SetPlayerColor(playerid, CREDD);

		case 7:
			SetPlayerColor(playerid, 0x114D71FF);

		case 12:
			SetPlayerColor(playerid, 0xB313E7FF);

		case 9:
			SetPlayerColor(playerid, 0x56F84EAA);

		case 10:
			SetPlayerColor(playerid, CDBLUE);

		case 11:
			SetPlayerColor(playerid, 0x139BECFF);

		case 8:
			SetPlayerColor(playerid, 0x8813E7FF);

		case 13:
			SetPlayerColor(playerid, 0xDBD604AA);

		case 14:
			SetPlayerColor(playerid, CGRADD);

		case 15:
			SetPlayerColor(playerid, 0x009F00AA);

		case 16:
			SetPlayerColor(playerid, 0x7B94A6AA);

		case 17:
			SetPlayerColor(playerid, TEAM_AZTECAS_COLOR);

		case 18:
			SetPlayerColor(playerid, 0x83BFBFAA);

		case 19:
			SetPlayerColor(playerid, CGREEN);

		case 20:
			SetPlayerColor(playerid, 0xFE2C56AA);

		case 21:
			SetPlayerColor(playerid, CDBLUE);

		case 22:
			SetPlayerColor(playerid, 0xA52A2AFF);
	}

	return 1;
}



DialogCreate:AdminMessage(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdminMessage,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Сообщение администрации",
		"{FFFFFF}Вы собираетесь отправить сообщение администрации сервера.\nсформулируйте ваше сообщение чётко и ясно\n{30B2F2}Чтобы сообщить о нарушение используйте форму: [ID/ник нарушителя] [текст]",
		"Отправить",
		BUTTON_BACK
	);
}

DialogResponse:AdminMessage(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:AdminMessage);


	if(player_info[playerid][pd_level] > 1)
	{
		if(Iter_Count(Admin) == 0)
			return SendClientMessage(playerid, CGRADD, "В данный момент нет администрации в сети");
	}


	SendClientMessage(playerid, CYELLOW, "Сообщение: %s.", (inputtext));
	SendClientMessage(
		playerid,
		-1,
		"Ваше сообщение отправлено администрации сервера. Примерное время ожидания ответа - 5 минут"
	);
	format(string, sizeof string, "Сообщение от %s[%i]: %s", PlayerName(playerid), playerid, (inputtext));
	SendAdminMessage(0xA87844AA, string, 1);


	report_flood_delay[playerid] = gettime() + 10;


	return 1;
}


DialogResponse:RulesPage1(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
	{
		new name[MAX_PLAYER_NAME];

		GetPlayerName(playerid, name, sizeof name);
		Account_Delete(name);
		KickPlayerDelayed(playerid);

		return 1;
	}


	Dialog_Open(
		playerid,
		Dialog:RulesPage2,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}[1/5]: Правила сервера 2/2",
		rules_short_text,
		BUTTON_NEXT,
		BUTTON_BACK
	);


	return 1;
}


DialogResponse:RulesPage2(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		return Dialog_Open(
			playerid,
			Dialog:RegPassword,
			DIALOG_STYLE_INPUT,
			"{30C3F0}[2/5]: Регистрация",
			"{FFFFFF}Вам необходимо придумать пароль.\n{46F06D}Примечания:\n1. Пароль чувствителен к регистру.\n2. Длина пароля от 6 до 15 символов.\n3. Пароль может состоять только из латинских символов.\n{FFFFFF}Введите придуманный пароль в строчку ниже:",
			"Далее",
			BUTTON_BACK
		);
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:RulesPage1,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}[1/5]: Правила сервера 1/2",
			rules_full_text,
			BUTTON_NEXT,
			BUTTON_CANCEL
		);
	}

	return 1;
}


DialogCreate:HelpMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:HelpMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Помощь:",
		"{43B9E8}[ 1 ] {FFFFFF}Общение\n{43B9E8}[ 2 ] {FFFFFF}Список игроков\n{43B9E8}[ 3 ] {FFFFFF}Транспорт\n{43B9E8}[ 4 ] {FFFFFF}Общее\n{43B9E8}[ 5 ] {FFFFFF}Оружие и убийство\n{43B9E8}[ 6 ] {FFFFFF}Role Play\n{43B9E8}[ 7 ] {FFFFFF}Часовая зарплата\n\
		{43B9E8}[ 8 ] {FFFFFF}Зарплата фракции\n{43B9E8}[ 9 ] {FFFFFF}Бизнес\n{43B9E8}[ 10 ] {FFFFFF}Местность\n{43B9E8}[ 11 ] {FFFFFF}Законопослушность\n{43B9E8}[ 12 ] {FFFFFF}Ранги",
		"Читать",
		BUTTON_HIDE
	);
}

DialogResponse:HelpMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Общение:",
				"\
					{FFFFFF}Вы можете обращаться с другими игроками через чат в левом верхнем углу.\n\
					Чтобы напечатать сообщение нажмите клавишу \"F6\" или \"T\"(на латинице).\n\
					Так же с помощью чата используются все команды сервера, к примеру \"/menu\".\n\n\n\
					Используйте \"/menu\" для просмотра команд...\n\
					Более подробное описание вы найдете на нашем форуме: {ED2176}forum.samp-rl.com",
				BUTTON_OK,
				""
			);
		}

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Список игроков:",
				"\
					{FFFFFF}Данный список можно посмотреть нажав клавишу \"TAB\".\n\
					Там вы увидете:\n\n\
					{ED2176}\"ID\" игрока(используется в командах)\n\
					{ED2176}\"Ник(РП имя игрока)\"\n\
					{ED2176}\"Уровень(lvl)\" в графе score(Повышается автоматически каждый отыгранный час)\n\
					{ED2176}\"Пинг\" это не слишком важно, поэтому я не буду нагружать вас лишней информацией.\n\n\
					{FFFFFF}Для просмотра списка полностью, используйте прокрутку с права.\n\
					Вы в этой табличке всегда отображаетесь первым, независимо от ID.",
				BUTTON_OK,
				""
			);
		}

		case 2:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Транспорт:",
				"\
					{FFFFFF}Я надеюсь вы умеете ездить, но даже если нет, наши Авто Инструкторы вас научат.\n\
					В Автошколу вам придется идти в любом случае, поскольку езда разрешена только\n\
					с правами. Ну а пока вы можете воспользоваться мотороллером,\n\
					Или же общественным транспортом\n\n\
					Для того чтобы сесть на пассажирское место используйте клавишу \"G\"",
				BUTTON_OK,
				""
			);
		}

		case 3:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Общее:",
				"\
					{FFFFFF}Играя на сервере ваш лвл повышается автоматически.\n\
					После получения определенного левла открываются новые возможности\n\n\
					Но уровень персонажа не главное! На нашем сервере можно зарабатывать\n\
					деньги, после покупать дома, машины и т.д Можно вступить в банду и воевать за\n\
					территории, тем самым расширяя бизнес. Или стать членом мафии.\n\n\
					Можно работать полицейским защищая гражданских. И это только малая часть доступного.",
				BUTTON_OK,
				""
			);
		}

		case 4:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Оружие и убийство:",
				"\
					{FFFFFF}Для ношения оружия необходима лицензия, без нее вас не впустят в магазин.\n\
					Но оружие можно достать и другими способами.\n\n\
					За убисйтво игрока вы будете объявлены в розыск, как опасный преступник,\n\
					а при аресте вы лишитесь крупной суммы денег и сядете в тюрьму!\n\
					Изначально ваши навыки владения оружием будут малы, но со временем вы сможете\n\
					стать элитным стрелком, и относиться к вам будут с уважением.",
				BUTTON_OK,
				""
			);
		}

		case 5:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Role Play:",
				"\
					{FFFFFF}Role Play - Ролевая игра, игра по ролям.\n\
					Я объясню более понятно. Вам предоставлены уже готовые роли, к примеру\n\
					Бандит, Полицейский.\n\
					Состоя в банде вы продаете наркотики, оружие. Грабите военные склады и т.п.\n\
					Состоя в Полиции вы следите за порядком, и пытаетесь посадить тех же бандитов.\n\
					Если вам не нравиться выше написанное, то можете стать к примеру репортером, и\n\
					вести собственную передачу по радио.",
				BUTTON_OK,
				""
			);
		}

		case 6:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Часовая зарплата:",
				"\
					{FFFFFF}Каждый час в 00 игроки получают банковский чек, в котором указаны все доходы и\n\
					расходы.\n\
					Доходы: Зарплата с работы.\n\
					Расходы: Налог государству(после 5 лвл), Счет за телефон(если вы звонили или вам звонили),\n\
					Квартплата(если вы владелец дома).",
				BUTTON_OK,
				""
			);
		}

		case 7:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Зарплата фракции:",
				"\
					{FFFFFF}В некоторых фракциях вы получаете Зарплату каждый час от государства.\n\
					В других эта зарплата выдается лидером. Все организации на сервере имеют\n\
					свой заработок. где-то нелегальный бизнес, где-то постоянная зарплата.\n\n\
					Банды: Бизнес(Нелегальный), Оружие и Наркотики, Ограбление.\n\
					Репортеры: Бизнес(Легальный), Реклама.\n\
					Мэрия: От адвоката до Управления казной.",
				BUTTON_OK,
				""
			);
		}

		case 8:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Бизнес:",
				"\
					{FFFFFF}Все клубы, бары, забегаловки являются бизнесами, которые можно арендовать.\n\
					По мимо этого еще есть Бензоправки и Магазины.\n\
					Чтобы заработать на бизнесе нужен начальный капитал. Для лицензии,\n\
					Аренды помещения, Продуктов.",
				BUTTON_OK,
				""
			);
		}

		case 9:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Местность:",
				"\
					{FFFFFF}Лос Сантос(1 город) самый опасный город, так как здесь большое количество\n\
					бандитов. Районы банд выделены на карте особыми цветами, но только там\n\
					можно купить оружие по дешевле и никто не спросит у вас лицензии\n\n\
					Сан Фиерро(2 город). Если не хотите каждый день сталкиваться с беззаконием,\n\
					то поселитесь в этом городе.\n\n\
					Лас Вентурас(3 город). Город азарта, город богачей. Конечно здесь не такие раскошные\n\
					особняки как на VINEWOOD, но улицы самые красивые.",
				BUTTON_OK,
				""
			);
		}

		case 10:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Законопослушность:",
				"\
					{FFFFFF}У каждого игрока есть индикатор, который показывает как вы относитесь к закону.\n\
					-100 и +100 Минимум и максимум. Узнать можно заглянув в ваш пасспорт \"/showpass [ID]\"\n\
					С плохим отношением к закону вас могут не принять во многие Фракции, но в банду\n\
					попасть легче.\n\n\
					Законопослушность повышается каждый час на 1, однако может резко упасть если\n\
					совершите преступление",
				BUTTON_OK,
				""
			);
		}

		case 11:
		{
			Dialog_Open(
				playerid,
				Dialog:HelpInfo,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Повышение:",
				"\
					{FFFFFF}В каждой организации за ваш ранг отвечает лидер.\n\
					Но, в бандах и армиях система не много другая.\n\n\
					{57F51D}Чтобы получить следующий ранг в армии необходимо:{FFFFFF}\n- 1. Доставлять материалы\n- 2. Убивать бандитов на территории армии\n\n\
					{82787C}Система действует до 3 ранга\n\n\
					{57F51D}Чтобы получить следующий ранг находясь в банде необходимо:\n\
					{FFFFFF}- 1. Убивать полицейских и армейцев на своей территории в гетто\n- 2. Доставлять маты бандам, переодевшись в армейца\n- 3. Грабить дома и полицейские  машины\n- 4. Доставлять маты мафиям\n\n\
					{82787C}Система действует до 2 ранга",
				BUTTON_OK,
				""
			);
		}
	}


	return 1;
}


DialogResponse:HelpInfo(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	callcmd::help(playerid, "");


	return 1;
}


DialogResponse:NickColor(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	SendClientMessage(playerid, CBLUEE, "Выбранный цвет установлен.");


	switch(listitem)
	{
		case 0:
			SetPlayerColor(playerid, TEAM_HIT_COLOR);

		case 1:
			SetPlayerFactionColor(playerid);

		case 2:
			SetPlayerColor(playerid, 0x313131AA);

		case 3:
			SetPlayerColor(playerid, 0x49E789FF);

		case 4:
			SetPlayerColor(playerid, 0x2A9170FF);

		case 5:
			SetPlayerColor(playerid, 0x9ED201FF);

		case 6:
			SetPlayerColor(playerid, 0x279B1EFF);

		case 7:
			SetPlayerColor(playerid, 0x51964DFF);

		case 8:
			SetPlayerColor(playerid, 0xFF0606FF);

		case 9:
			SetPlayerColor(playerid, 0xF68F67FF);

		case 10:
			SetPlayerColor(playerid, 0xF45000FF);

		case 11:
			SetPlayerColor(playerid, 0xBE8A01FF);

		case 12:
			SetPlayerColor(playerid, 0xB30000FF);

		case 13:
			SetPlayerColor(playerid, 0x954F4FFF);

		case 14:
			SetPlayerColor(playerid, 0xE7961DFF);

		case 15:
			SetPlayerColor(playerid, 0xE6284EFF);

		case 16:
			SetPlayerColor(playerid, 0xFF9DB6FF);

		case 17:
			SetPlayerColor(playerid, 0x110CE7FF);

		case 18:
			SetPlayerColor(playerid, 0x0CD7E7FF);

		case 19:
			SetPlayerColor(playerid, 0x139BECFF);

		case 20:
			SetPlayerColor(playerid, 0x2C9197FF);

		case 21:
			SetPlayerColor(playerid, 0x114D71FF);

		case 22:
			SetPlayerColor(playerid, 0x8813E7FF);

		case 23:
			SetPlayerColor(playerid, 0xB313E7FF);

		case 24:
			SetPlayerColor(playerid, 0x758C9DFF);

		case 25:
			SetPlayerColor(playerid, 0xFFDE24FF);

		case 26:
			SetPlayerColor(playerid, 0xFFEE8AFF);

		case 27:
			SetPlayerColor(playerid, 0xDDB201FF);

		case 28:
			SetPlayerColor(playerid, 0xDDA701FF);

		case 29:
			SetPlayerColor(playerid, 0xB0B000FF);

		case 30:
			SetPlayerColor(playerid, 0x868484FF);

		case 31:
			SetPlayerColor(playerid, 0xB8B6B6FF);

		case 32:
			SetPlayerColor(playerid, 0x333333FF);

		case 33:
			SetPlayerColor(playerid, 0xFAFAFAFF);

		case 34:
			SetPlayerColor(playerid, CBLACK);
	}


	return 1;
}


DialogResponse:PlayerStats(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return callcmd::menu(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			new
				last_donate_date = player_info[playerid][pd_last_donate],
				donated_text = player_info[playerid][pd_donate_total] / 2000;

			format(
				string,
				sizeof string,
				"{FFFFFF}Текущее состояние счёта: \t %i руб.\n\n{4DADD6}Информация:{FFFFFF}\nВсего куплено:\t\t\t $%i\nПоследнее пополнение: \t $%i\n\nВложено: \t\t\t%i руб.\nНомер аккаунта:\t\t {FAE92D}%i",
				player_info[playerid][pd_donate_balance],
				player_info[playerid][pd_donate_total],
				last_donate_date,
				donated_text,
				player_info[playerid][pd_register_number]
			);
			Dialog_Open(
				playerid,
				Dialog:PlayerStats,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Статистика:",
				string,
				BUTTON_OK,
				""
			);
		}

		case 2:
		{
			if(player_info[playerid][pd_donate_balance] <= 0)
				return Dialog_Message(playerid, MSG_ERROR, "Ваш баланс равен нулю.", BUTTON_HIDE);


			format(
				string,
				sizeof string,
				"{FFFFFF}Тут вы можете сделать обмен\nвложенных средств на игровую валюту.\nНажмите кнопку 'Получить', чтобы обменять %i рублей на {2CFC19}$%i.",
				player_info[playerid][pd_donate_balance],
				player_info[playerid][pd_donate_balance] * 2000
			);
			Dialog_Open(
				playerid,
				Dialog:PlayerReceive,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Получение:",
				string,
				"Получить",
				BUTTON_BACK
			);
		}

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:Calculator,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Калькулятор:",
				"{FFFFFF}Воспользуйтесь калькулятором, чтобы посчитать сумму вложений.\n{1BE032}Введите в строчку ниже сумму, которую вы хотите получить:",
				"Счёт",
				BUTTON_BACK
			);
		}

		case 3:
		{
			if(player_info[playerid][pd_warns] <= 0)
				return Dialog_Message(playerid, MSG_ERROR, "На вашем аккаунте нет предупреждений", BUTTON_HIDE);


			format(
				string,
				sizeof string,
				"{FFFFFF}Варны: {FA1928}%i из 3\n{FFFFFF}Стоимость снятия ограничения: {32E01B}100 руб.\n\n{FFFFFF}На вашем счету: {32E01B}%i руб.",
				player_info[playerid][pd_warns],
				player_info[playerid][pd_donate_balance]
			);
			Dialog_Open(
				playerid,
				Dialog:PlayerWarnings,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Предупреждения:",
				string,
				"Снять",
				BUTTON_BACK
			);


			return 1;
		}

		case 4:
			Dialog_Show(playerid, Dialog:PlayerUpgrades);

		case 5:
		{
			Dialog_Message(
				playerid,
				"{30C3F0}INFO",
				"\
					{FFFFFF}Донат - пополнение игровой валюты.\n\
					Подробнее на сайте samp-rl.com/Донат.\n\n\
					{3DBFF2}Возможности:\n{F2A85A}BRONZE VIP: {FFFFFF}/togphone {98A399}(Нужно: 1000000$)\n{F2A85A}SILVER VIP: {FFFFFF}/admins {98A399}(Нужно: 5000000$)\n{F2A85A}GOLD VIP: {FFFFFF}/uninviteme {98A399}(Нужно: 10000000$)",
				BUTTON_OK
			);

			return 1;
		}
	}


	return 1;
}


DialogResponse:PlayerReceive(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[400],
		year,
		month,
		day;

	getdate(year, month, day);


	if(!response)
		return callcmd::menu(playerid, "");


	getdate(year, month, day);

	new donate_money;

	donate_money = player_info[playerid][pd_donate_balance] * 2000;

	ShowMoneyChange(playerid, donate_money);


	player_info[playerid][pd_bank] += donate_money;
	player_info[playerid][pd_donate_total] += donate_money;

	new vip_text[40];

	switch(player_info[playerid][pd_vip])
	{
		case 1:
			vip_text = "BRONZE VIP";

		case 2:
			vip_text = "SILVER VIP";

		case 3:
			vip_text = "GOLD VIP";

		default:
			vip_text = "-";
	}


	if(player_info[playerid][pd_donate_total] >= 1000000)
		player_info[playerid][pd_vip] = 1;


	if(player_info[playerid][pd_donate_total] >= 5000000)
		player_info[playerid][pd_vip] = 2;


	if(player_info[playerid][pd_donate_total] >= 10000000)
		player_info[playerid][pd_vip] = 3;


	format(
		string,
		sizeof string,
		"{DEF50C}Аккаунт %s пополнен.\n\n{FFFFFF}- Дата: %i/%i/%i\n- Пополнение на сумму: {0CF514}$%i\n{FFFFFF}- Счёт в банке: {0CF514}$%i\n{FFFFFF}- Статус: {DEF50C}%s\n\n{DEF50C}Деньги переведены в банк.",
		PlayerName(playerid),
		day,
		month,
		year,
		donate_money,
		player_info[playerid][pd_bank],
		vip_text
	);
	Dialog_Message(playerid, "{30C3F0}Пополнение:", string, BUTTON_OK);


	player_info[playerid][pd_last_donate] = donate_money;
	player_info[playerid][pd_donate_balance] = 0;

	if(player_info[playerid][pd_admin_level] < 7)
	{
		format(
			string,
			sizeof string,
			"%s задонатил $%i. Донат счёт: %i",
			PlayerName(playerid),
			player_info[playerid][pd_last_donate],
			player_info[playerid][pd_donate_total]
		);
		WriteLog("Donaters", string);
	}


	return 1;
}


DialogResponse:PlayerWarnings(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	if(player_info[playerid][pd_donate_balance] < 100)
		return SendClientMessage(playerid, CGRADD, "Недостаточно средств на балансе");


	player_info[playerid][pd_warns] -= 1;
	player_info[playerid][pd_donate_balance] -= 100;


	SendClientMessage(playerid, CGREEN, "Вы успешно сняли предупреждение со своего аккаунта.");


	player_info[playerid][pd_warn_expire_time] = 0;
	player_info[playerid][pd_warn_expires] = false;
	player_info[playerid][pd_donate_total] += 100;


	GameTextForPlayer(playerid, "~b~-100 RUB", 3000, 1);


	return 1;
}


DialogResponse:Calculator(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(amount < 150000 || amount > 10000000)
	{
		return Dialog_Open(
			playerid,
			Dialog:Calculator,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"{F72F61}Вводите не менее 150000 и не более 10000000\n{FFFFFF}Воспользуйтесь калькулятором, чтобы посчитать сумму вложений.\n{1BE032}Введите в строчку ниже сумму, которую вы хотите получить:",
			"Счёт",
			BUTTON_BACK
		);
	}


	new rubles = amount / 2000;

	SendClientMessage(playerid, CTWHITE, "Расчёт суммы вложения:");
	SendClientMessage(
		playerid,
		CGRADD,
		"{F7D22D}Чтобы получить {FFFFFF}%i{F7D22D}$, необходимо пополнить баланс на {FFFFFF}%i {F7D22D}руб",
		amount,
		rubles
	);
	SendClientMessage(playerid, CGRADD, "{F7D22D}Расчёт указан без двойного тарифа");


	return 1;
}


DialogCreate:MyAccount(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MyAccount,
		DIALOG_STYLE_LIST,
		"{30C3F0}Мой аккаунт:",
		"- Статистика персонажа\n- Мои лицензии\n- Мои навыки борьбы\n- Мои навыки стрельбы\n- Мои вещи и предметы\n- Слить деньги\n- Снять ограничения",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:MyAccount(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		year,
		month,
		day;

	getdate(year, month, day);


	if(!response)
		return callcmd::menu(playerid, "");


	new ban_duration = 0;

	switch(listitem)
	{
		case 0:
			ShowPlayerStats(playerid, playerid);

		case 1:
			callcmd::licenses(playerid, "");

		case 2:
			callcmd::mystyles(playerid, "");

		case 3:
			callcmd::myskill(playerid, "");

		case 4:
		{
			new
				phone_book_text[30],
				directory_text[30];

			if(player_info[playerid][pd_phone_book])
				phone_book_text = "Есть";
			else
				phone_book_text = "Нет";


			if(player_info[playerid][pd_directory])
				directory_text = "Есть";
			else
				directory_text = "Нет";


			SendClientMessage(playerid, CBLUEE, "Вещи и предметы:");
			SendClientMessage(playerid, CTWHITE, "1. Наркотики: %i из 1000 гр.", player_info[playerid][pd_drugs]);
			SendClientMessage(playerid, CTWHITE, "2. Материалы: %i из 1000 ш.", player_info[playerid][pd_materials]);
			SendClientMessage(playerid, CTWHITE, "3. Ключи: %i ш.", player_info[playerid][pd_lockpicks]);
			SendClientMessage(playerid, CTWHITE, "4. Тел. книга: %s", phone_book_text);
			SendClientMessage(playerid, CTWHITE, "5. Справочник: %s", directory_text);


			return 1;
		}

		case 5:
		{
			if(!player_info[playerid][pd_email_verified])
				return SendClientMessage(playerid, CYELLOW, "У вас не подтвержден E-Mail адрес на данном аккаунте");


			Dialog_Show(playerid, Dialog:DrainMoney);


			return 1;
		}

		case 6:
		{
			if(player_info[playerid][pd_warns] == 0)
				return SendClientMessage(playerid, CGRADD, "На вашем аккаунте нет предупреждений.");


			if(player_info[playerid][pd_warn_expires])
			{
				SendClientMessage(playerid, -1, "Вы уже подавали заявку. Повторная подача отклонена");
				SendClientMessage(
					playerid,
					CBLUEE,
					"Дата снятия предупреждения: %s. Всего: %i из 3",
					date("%id/%mm/%yyyy в %hh:%ii:%ss", player_info[playerid][pd_warn_expire_time]),
					player_info[playerid][pd_warns]
				);

				return 1;
			}


			player_info[playerid][pd_warn_expires] = true;


			SendClientMessage(playerid, CBLUE, "Вы подали заявку на снятие предупреждения:");
			SendClientMessage(playerid, -1, "- Дата: %i/%i/%i", day, month, year);
			SendClientMessage(playerid, -1, "- Предупреждений: %i из 3", player_info[playerid][pd_warns]);

			if(player_info[playerid][pd_vip] != 0)
				ban_duration = 86400 * 1;
			else
				ban_duration = 86400 * 3;


			player_info[playerid][pd_warn_expire_time] = gettime() + ban_duration;

			SendClientMessage(
				playerid,
				-1,
				"- Дата снятия: %s ",
				date("%id/%mm/%yyyy в %hh:%ii:%ss", player_info[playerid][pd_warn_expire_time])
			);
			SendClientMessage(playerid, CBLUE, "=========================================");


			return 1;
		}
	}


	return 1;
}


DialogCreate:Directory(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:Directory,
		DIALOG_STYLE_LIST,
		"{30C3F0}Справочник",
		"0. Адвокаты\n1. Таксисты\n2. Крупье\n{3DF029}3. Лидеры в сети\n4. Инструкторы\n5. Механики\n6. Медики\n7. Развозчики продуктов\n8. Репортёры",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:Directory(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Адвокаты:");


			foreach(new i : FactionMember[F_GOVERNMENT])
			{
				if(player_info[i][pd_rank] == 2)
				{
					SendClientMessage(
						playerid,
						0x0080FFAA,
						"- %s [тел: %i]",
						PlayerName(i),
						player_info[i][pd_phone_number]
					);
				}
			}
		}

		case 1:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Таксисты:");


			foreach(new i : Player)
			{
				if(player_info[i][pd_job] != JOB_TAXI)
					continue;


				if(transport_duty[i] != 1)
					continue;


				SendClientMessage(
					playerid,
					0x0080FFAA,
					"- %s [тел: %i]",
					PlayerName(i),
					player_info[i][pd_phone_number]
				);
			}
		}

		case 2:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Крупье:");


			foreach(new i : FactionMember[F_CASINO])
			{
				if(player_info[i][pd_rank] != 2)
				{
					SendClientMessage(
						playerid,
						0x0080FFAA,
						"- %s [тел: %i]",
						PlayerName(i),
						player_info[i][pd_phone_number]
					);
				}
			}
		}

		case 3:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Лидеры Online:");

			new faction_text[50];

			foreach(new i : Player)
			{
				if(player_info[i][pd_leader] > 0)
				{
					switch(player_info[i][pd_leader])
					{
						case 1:
							faction_text = "LSPD";

						case 2:
							faction_text = "ФБР";

						case 3:
							faction_text = "ВМФ";

						case 4:
							faction_text = "Байкеры";

						case 5:
							faction_text = "La Cosa Nostra";

						case 6:
							faction_text = "Yakuza";

						case 7:
							faction_text = "Мэрия";

						case 8:
							faction_text = "Казино";

						case 9:
							faction_text = "SA News";

						case 10:
							faction_text = "SFPD";

						case 11:
							faction_text = "Автошкола";

						case 12:
							faction_text = "The Ballas Gang";

						case 13:
							faction_text = "The Vagos Gang";

						case 14:
							faction_text = "Русская мафия";

						case 15:
							faction_text = "The Grove Street";

						case 17:
							faction_text = "The Aztecas Gang";

						case 18:
							faction_text = "The Rifa Gang";

						case 19:
							faction_text = "Армия ЛВ";

						case 21:
							faction_text = "LVPD";

						case 22:
							faction_text = "МЧС";
					}


					SendClientMessage(
						playerid,
						0x0080FFAA,
						"%s: %s [тел: %i] [%i / 3]",
						faction_text,
						PlayerName(i),
						player_info[i][pd_phone_number],
						player_info[i][pd_reprimands]
					);
				}
			}

			return 1;
		}

		case 4:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Инструкторы:");


			foreach(new i : FactionMember[F_INSTRUCTORS])
			{
				SendClientMessage(
					playerid,
					0x0080FFAA,
					"- %s [тел: %i]",
					PlayerName(i),
					player_info[i][pd_phone_number]
				);
			}
		}

		case 5:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Механики:");


			foreach(new i : Player)
			{
				if(player_info[i][pd_job] == JOB_MECHANIC)
				{
					SendClientMessage(
						playerid,
						0x0080FFAA,
						"- %s [тел: %i]",
						PlayerName(i),
						player_info[i][pd_phone_number]
					);
				}
			}


			return 1;
		}

		case 6:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Медики:");


			foreach(new i : FactionMember[F_MEDICS])
			{
				SendClientMessage(
					playerid,
					0x0080FFAA,
					"- %s [тел: %i]",
					PlayerName(i),
					player_info[i][pd_phone_number]
				);
			}


			return 1;
		}

		case 7:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Развозчики продуктов:");


			foreach(new i : Player)
			{
				if(player_info[i][pd_job] == JOB_PRODUCTS)
				{
					SendClientMessage(
						playerid,
						0x0080FFAA,
						"- %s [тел: %i]",
						PlayerName(i),
						player_info[i][pd_phone_number]
					);
				}
			}


			return 1;
		}

		case 8:
		{
			SendClientMessage(playerid, 0xFFFF00AA, "Репортёры:");


			foreach(new i : FactionMember[F_SF_NEWS])
			{
				if(player_info[i][pd_rank] >= 3)
				{
					SendClientMessage(
						playerid,
						0x0080FFAA,
						"- %s [тел: %i]",
						PlayerName(i),
						player_info[i][pd_phone_number]
					);
				}
			}
		}
	}


	return 1;
}


DialogCreate:DrainMoney(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:DrainMoney,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Слив денег:",
		"Если к Вам попали ворованные/читерские деньги\nотправьте их администрации сервера.\nИначе Вы будете забанены как соучастник",
		"Слив",
		BUTTON_BACK
	);
}

DialogResponse:DrainMoney(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[160];

	if(!response)
		return callcmd::menu(playerid, "");


	new amount;

	amount = strval(inputtext);

	if(player_info[playerid][pd_cash] < amount)
		return SendClientMessage(playerid, CGRADD, MSG_NO_MONEY);


	if(amount > 100000000 || amount < 1)
		return Dialog_Show(playerid, Dialog:DrainMoney);


	GivePlayerMoneyAC(playerid, -amount);
	SendClientMessage(playerid, CBLUEE, "Вы избавились от $%i", amount);
	format(string, sizeof string, "%s слил(а) $%i.", PlayerName(playerid), amount);
	SendAdminMessage(CORANGE, string, 1);


	return 1;
}


DialogCreate:ChangeGender(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ChangeGender,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Смена пола:",
		"Какого пола будет ваш персонаж:\n",
		"Мужчина",
		"Женщина"
	);
}

DialogResponse:ChangeGender(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
		player_info[playerid][pd_sex] = 1;
	else
		player_info[playerid][pd_sex] = 2;

	return callcmd::settings(playerid, "");
}


DialogCreate:NickChangeCancel(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:NickChangeCancel,
		DIALOG_STYLE_MSGBOX,
		MSG_ERROR,
		"Вы уже подавали заявку на смену ника.\nХотите её отменить?",
		BUTTON_YES,
		BUTTON_NO
	);
}

DialogResponse:NickChangeCancel(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	format(requested_nickname[playerid], MAX_PLAYER_NAME, "");
	SendClientMessage(playerid, CYELLOW, "Вы успешно отменили заявку на смену никнейма.");


	return 1;
}


DialogCreate:PersonalMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:PersonalMenu,
		DIALOG_STYLE_LIST,
		"Личное меню",
		"- Мой аккаунт\n- Список команды\n- Сообщение администрации\n- Правила сервера\n- Личные настройки\n- Безопасность\n- Донат",
		BUTTON_NEXT,
		BUTTON_HIDE
	);
}

DialogResponse:PersonalMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 1:
			Dialog_Show(playerid, Dialog:CommandList);

		case 0:
			Dialog_Show(playerid, Dialog:MyAccount);

		case 2:
		{
			if(report_flood_delay[playerid] > gettime())
			{
				return SendClientMessage(
					playerid,
					0xFF7979AA,
					"Вы слишком часто используете данную функцию. Подождите 10 cекунд"
				);
			}


			Dialog_Show(playerid, Dialog:AdminMessage);


			return 1;
		}

		case 3:
		{
			Dialog_Open(
				playerid,
				Dialog:RulesShort,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Правила 1/2",
				rules_full_text,
				BUTTON_NEXT,
				""
			);

			return 1;
		}

		case 4:
			callcmd::settings(playerid, "");

		case 5:
		{
			Dialog_Show(playerid, Dialog:SecurityMenu);

			return 1;
		}

		case 6:
		{
			new menu_text[50];

			format(
				menu_text,
				sizeof menu_text,
				"{FFFFFF}Баланс: {3BB7F5}%i {FFFFFF}руб.",
				player_info[playerid][pd_donate_balance]
			);
			Dialog_Open(
				playerid,
				Dialog:PlayerStats,
				DIALOG_STYLE_LIST,
				menu_text,
				"- Моя статистика\n- Калькулятор\n- Получить деньги\n- Снять ограничения\n- Улучшения\n- INFO",
				BUTTON_OK,
				BUTTON_BACK
			);

			return 1;
		}
	}


	return 1;
}


DialogResponse:CharacterStats(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
		return callcmd::menu(playerid, "");
	else
		return 1;
}


DialogResponse:NickChangeReason(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[400];

	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeReason,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Причина смены ника:",
			"{FFFFFF}Для более быстрого реагирования администрации, введите {F20A19}ПРИЧИНУ {FFFFFF}смены ника:",
			BUTTON_NEXT,
			BUTTON_BACK
		);
	}


	if(!strcmp(requested_nickname[playerid], inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeReason,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"{FF6347}Причина смены ника не должна совподать с вашим новым никнеймом.\n{FFFFFF}Для более быстрого реагирования администрации, введите {F20A19}ПРИЧИНУ {FFFFFF}смены ника:",
			BUTTON_NEXT,
			BUTTON_BACK
		);
	}


	format(
		string,
		sizeof string,
		"[Заявка] %s[%i] просит сменить ник на: %s. Причина: %s",
		PlayerName(playerid),
		playerid,
		requested_nickname[playerid],
		(inputtext)
	);
	SendAdminMessage(CUSAGE, string, 1);
	SendClientMessage(
		playerid,
		CYELLOW,
		"Новый ник - %s. Причина смены: %.90s",
		requested_nickname[playerid],
		(inputtext)
	);
	SendClientMessage(playerid, -1, "Ваша заявка на смену ника была отправлена. Ждите одобрения администрации.");
	format(
		string,
		sizeof string,
		"{FFFFFF}Вы подали заявку на смену ника: {4158F0}%s\n{FFFFFF}Новый ник: {4AFA0F}%s\n{FFFFFF}Причина смены: {4AFA0F}%s\n\n{FFFFFF}В скором времени администрация рассмотрит вашу заявку.",
		PlayerName(playerid),
		requested_nickname[playerid],
		(inputtext)
	);
	Dialog_Message(playerid, "{30C3F0}Заявка:", string, BUTTON_OK);


	return 1;
}


DialogResponse:NickChangeNew(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeNew,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Введите новый никнейм:",
			"{FFFFFF}Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника!",
			"Изменить",
			BUTTON_BACK
		);
	}


	if(Account_Exists(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeNew,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"{FF6347}Данный никнейм уже содержится в базе данных!\n{FFFFFF}Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника",
			"Изменить",
			BUTTON_BACK
		);
	}


	if(strlen(inputtext) < 6 || strlen(inputtext) > 20)
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeNew,
			DIALOG_STYLE_MSGBOX,
			MSG_ERROR,
			"{FF6347}Ник должен состоять не менее\nчем из 6 символов и не более 20!",
			"Повтор",
			""
		);
	}


	for(new i = strlen(inputtext); i != 0; --i)
	{
		switch(inputtext[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
			{
				return Dialog_Open(
					playerid,
					Dialog:NickChangeNew,
					DIALOG_STYLE_MSGBOX,
					MSG_ERROR,
					"{FF6347}Ник не должен состоять из кириллицы!",
					"Повтор",
					""
				);
			}
		}
	}


	if((strfind(inputtext, "_", true) == -1))
	{
		return Dialog_Open(
			playerid,
			Dialog:NickChangeNew,
			DIALOG_STYLE_INPUT,
			MSG_ERROR,
			"{FFFFFF}Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника",
			"Изменить",
			BUTTON_BACK
		);
	}


	format(requested_nickname[playerid], MAX_PLAYER_NAME, "%s", inputtext);
	Dialog_Open(
		playerid,
		Dialog:NickChangeReason,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Причина смены ника:",
		"{FFFFFF}Для более быстрого реагирования администрации, введите {F20A19}ПРИЧИНУ {FFFFFF}смены ника:",
		BUTTON_NEXT,
		BUTTON_BACK
	);


	return 1;
}


DialogResponse:Settings(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_faction] == F_NONE)
				return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");


			if(!faction_chat_disabled[playerid])
			{
				faction_chat_disabled[playerid] = true;

				return callcmd::settings(playerid, "");
			}

			else if(faction_chat_disabled[playerid])
			{
				faction_chat_disabled[playerid] = false;

				return callcmd::settings(playerid, "");
			}
		}

		case 1:
			Dialog_Show(playerid, Dialog:ChangeGender);

		case 5:
		{
			new menu_dialog;

			while(menu_dialog++ < 30)
				SendClientMessage(playerid, -1, " ");


			callcmd::settings(playerid, "");
		}

		case 4:
		{
			if(!player_info[playerid][pd_email_verified])
				return SendClientMessage(playerid, CYELLOW, "У вас не подтвержден E-Mail адрес на данном аккаунте");


			if(strlen(requested_nickname[playerid]) > 2)
				return Dialog_Show(playerid, Dialog:NickChangeCancel);


			Dialog_Open(
				playerid,
				Dialog:NickChangeNew,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Введите новый никнейм:",
				"{FFFFFF}Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника!",
				"Изменить",
				BUTTON_BACK
			);


			return 1;
		}

		case 3:
		{
			Dialog_Open(
				playerid,
				Dialog:NickColor,
				DIALOG_STYLE_LIST,
				"{30C3F0}Цвет никнейма:",
				"0. Выключить цвет\n1. Цвет фракции\n2. Чёрный\n3. Ярко зелёный\n4. Бирюзовый\n5. Жёлто-зелёный\n6. Тёмно-зелёный\n7. Серо-зелёный\n8. Красный\n9. Ярко-красный\n10. Оранжевый\n11. Коричневый\n12. Тёмно-красный\n13. Cеро-красный\n14. Жёлто-оранжевый\n15. Малиновый\n16. Розовый\n17. Синий\n18. Голубой\n19. Синяя сталь\n20. Сине-зелёный\n21. Тёмно-синий\n22. Фиолетовый\n23. Индиго\n24. Серо-синий\n25. Жёлтый\n26. Кукурузный\n27. Золотой\n28. Старое золото",
				BUTTON_NEXT,
				BUTTON_BACK
			);

			return 1;
		}

		case 2:
		{
			if(!name_tags_off[playerid])
			{
				callcmd::nameoff(playerid, "");
				callcmd::settings(playerid, "");
			}
			else
			{
				callcmd::nameon(playerid, "");
				callcmd::settings(playerid, "");
			}
		}
	}


	return 1;
}


DialogResponse:RulesShort(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	Dialog_Message(playerid, "{30C3F0}Правила 2/2", rules_short_text, BUTTON_HIDE);


	return 1;
}


DialogCreate:CommandList(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:CommandList,
		DIALOG_STYLE_LIST,
		"{30C3F0}Список команд:",
		"- Список моих команд\n- Обычные\n- Чат\n- Телефон\n- Дом\n- Бизнес\n- Автомобиль\n- Автомастерские",
		BUTTON_NEXT,
		BUTTON_BACK
	);
}

DialogResponse:CommandList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::menu(playerid, "");


	Dialog_Show(playerid, Dialog:CommandList);


	switch(listitem)
	{
		case 1:
		{
			SendClientMessage(playerid, -1, "Команды сервера: Обычные");
			SendClientMessage(playerid, CCOMAND, "<> /spawnchange /time /getafk /escape /timestamp");
			SendClientMessage(playerid, CCOMAND, "<> /divorce /propose /witness ");
			SendClientMessage(playerid, CCOMAND, "<> /pdd /atm /hunger");
			SendClientMessage(playerid, CCOMAND, "<> /licenses /showlicenses /dropmats /dropdrugs");
			SendClientMessage(playerid, CCOMAND, "<> /eject /play /pay /(dir)ectory");
			SendClientMessage(playerid, CCOMAND, "<> /dice /showpass /myskill /transfer");
			SendClientMessage(playerid, CCOMAND, "<> /coin /cancel /id /gps");

			return 1;
		}

		case 2:
		{
			SendClientMessage(playerid, -1, "Команды сервера: Чат");
			SendClientMessage(playerid, CCOMAND, "<> (/o)oc - Глобальный чат");
			SendClientMessage(playerid, CCOMAND, "<> (/b) - OOC чат");
			SendClientMessage(playerid, CCOMAND, "<> (/ad)vertise - Объявление");
			SendClientMessage(playerid, CCOMAND, "<> (/gov)erment - Государственные новости ");
			SendClientMessage(playerid, CCOMAND, "<> (/f)amily - Чат организации");
			SendClientMessage(playerid, CCOMAND, "<> (/s)hout - Крик");
			SendClientMessage(playerid, CCOMAND, "<> (/m)egaphone - Мегафон на служебном транспорте");
			SendClientMessage(playerid, CCOMAND, "<> (/r)adio - Чат государственных организаций (Полиция/ФБР и т.д)");
			SendClientMessage(playerid, CCOMAND, "<> (/d)epartaments - Общий чат государственных организаций");
			SendClientMessage(playerid, CCOMAND, "<> (/me) - Действие (Пример: Имя_Фамилия пожал руку)");
			SendClientMessage(playerid, CCOMAND, "<> (/do) - Действие от 3 лица");
			SendClientMessage(playerid, CCOMAND, "<> (/try) - удачно / неудачно");
			SendClientMessage(playerid, CCOMAND, "<> /fb и /rb - OCC");

			return 1;
		}

		case 3:
		{
			SendClientMessage(playerid, -1, "Команды сервера: Телефон");
			SendClientMessage(
				playerid,
				CCOMAND,
				"<> /call - Позвонить (Номер телефона можно узнать через /number (Клик в Tab))"
			);
			SendClientMessage(playerid, CCOMAND, "<> /sms - Отправить СМС сообщение");
			SendClientMessage(playerid, CCOMAND, "<> (/p)ickup - Ответить на звонок");
			SendClientMessage(playerid, CCOMAND, "<> (/h)angup - Завершить телефонный разговор");
			SendClientMessage(playerid, CCOMAND, "<> /togphone - вкл/выкл телефон");

			return 1;
		}

		case 0:
		{
			if(player_info[playerid][pd_faction] == F_NONE)
			{
				if(player_info[playerid][pd_job] <= 0)
				{
					SendClientMessage(playerid, CCOMAND, "<> /help.");
					Dialog_Show(playerid, Dialog:CommandList);

					return 1;
				}
			}


			if(player_info[playerid][pd_leader] != 0)
				SendClientMessage(playerid, CCOMAND, "<> Управление организацией: /lmenu /giverep");


			switch(player_info[playerid][pd_job])
			{
				case 1:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /route /block");

				case 2:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /repair /refill /mcontract /mlock");

				case 3:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /sellhotdog /duty /hcontract");

				case 4:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /fare /tlock /taxiskill");

				case 5:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /loadprods /loadfuel, /sellfuel");

				case 6:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /jmenu");

				case 8:
					SendClientMessage(playerid, CCOMAND, "<> Работа: /gcontract /getpayday");

				case 9:
				{
					SendClientMessage(
						playerid,
						CCOMAND,
						"<> Работа: /tload - загрузиться, /tunload - разгрузиться, /tskill - скилл,/tmonitor - мониторинг цен"
					);
				}
			}


			if(IsPlayerInPoliceOrFbi(playerid))
			{
				SendClientMessage(
					playerid,
					CCOMAND,
					"<> /shield (/r)adio (/d)epartments (/m)egaphone (/su)spect /arrest  /wanted /cuff  /tazer /patrul"
				);
				SendClientMessage(
					playerid,
					CCOMAND,
					"<> /frisk /take (/gov)ernment  /ram /warehouse /ticket /givecopkeys /cput /ceject /mdc"
				);
			}

			else if(IsPlayerInArmy(playerid))
			{
				SendClientMessage(playerid, CCOMAND, "<> (/r)adio (/d)epartments /members");
				SendClientMessage(playerid, CCOMAND, "<> (/gov)ernment  /warehouse /carm /m");
			}


			switch(player_info[playerid][pd_faction])
			{
				case F_FBI:
				{
					SendClientMessage(playerid, -1, "Команды агента FBI:");
					SendClientMessage(playerid, CCOMAND, "<> /demote - понизить в ранге");
					SendClientMessage(playerid, CCOMAND, "<> /bizlock - закрыть бизнес");
					SendClientMessage(playerid, CCOMAND, "<> /ungag - вытащить кляп");
					SendClientMessage(playerid, CCOMAND, "<> /ftazer - тайзер");
					SendClientMessage(playerid, CCOMAND, "<> /find - поиск");
				}

				case F_BIKER:
				{
					SendClientMessage(playerid, -1, "Команды Байкера:");
					SendClientMessage(playerid, CCOMAND, "<> /f - чат организации");
					SendClientMessage(playerid, CCOMAND, "<> /warehouse - проверить склад");
					SendClientMessage(playerid, CCOMAND, "<> /hijack - взломать замок");
					SendClientMessage(playerid, CCOMAND, "<> /stealing - угнать машину");
				}

				case F_MEDICS:
				{
					SendClientMessage(playerid, -1, "Команды медицинского работника:");
					SendClientMessage(playerid, CCOMAND, "<> (/r)adio - чат организации");
					SendClientMessage(playerid, CCOMAND, "<> (/d)epartments - чат департамента");
					SendClientMessage(playerid, CCOMAND, "<> /heal - восстановить уровень здоровья (больница, скорая)");
					SendClientMessage(playerid, CCOMAND, "<> /bh - проверить уровень алкоголя в крови");
					SendClientMessage(playerid, CCOMAND, "<> /gov - государственные новости");
					SendClientMessage(playerid, CCOMAND, "<> /breaking - спасти от ломки");
					SendClientMessage(playerid, CCOMAND, "<> /healaddict - провести сеанс от наркозависимости");
				}

				case F_CASINO:
				{
					SendClientMessage(playerid, -1, "Команды работника казино:");
					SendClientMessage(playerid, CCOMAND, "<> /f - чат организации");
				}

				case F_GOVERNMENT:
				{
					SendClientMessage(playerid, -1, "Команды сотрудника мэрии:");
					SendClientMessage(playerid, CCOMAND, "<> /r - чат организации");
					SendClientMessage(playerid, CCOMAND, "<> (/d)epartments - чат департамента");
					SendClientMessage(playerid, CCOMAND, "<> /free - освободить из тюрьмы (для адвокатов)");
					SendClientMessage(playerid, CCOMAND, "<> /moveout - выселить должника из дома (OFFLINE ИГРОКА)");
				}

				case F_SF_NEWS:
				{
					SendClientMessage(playerid, -1, "Команды сотрудника новостей:");
					SendClientMessage(playerid, CCOMAND, "<> /f - чат организации");
					SendClientMessage(playerid, CCOMAND, "<> /n - меню организации");
					SendClientMessage(playerid, CCOMAND, "<> /ether - принять звонок");
					SendClientMessage(playerid, CCOMAND, "<> /etheroff - отменить звонок");
				}

				case F_INSTRUCTORS:
				{
					SendClientMessage(playerid, -1, "Команды инструктора:");
					SendClientMessage(playerid, CCOMAND, "<> (/f)amily - чат организации");
					SendClientMessage(playerid, CCOMAND, "<> /(d)epartments - чат департамента");
					SendClientMessage(playerid, CCOMAND, "<> /gov - государственные новости");
					SendClientMessage(playerid, CCOMAND, "<> Клик меню - выдать лицензии");
				}
			}


			if(IsPlayerInMafia(playerid))
			{
				SendClientMessage(playerid, -1, "Команды члена мафии:");
				SendClientMessage(playerid, CCOMAND, "<> (/f)amily - чат организации");
				SendClientMessage(playerid, CCOMAND, "<> /fm - меню организации");
				SendClientMessage(playerid, CCOMAND, "<> /gag - вставить кляп");
				SendClientMessage(playerid, CCOMAND, "<> /ungag - вытащить кляп");
				SendClientMessage(playerid, CCOMAND, "<> /mafiawar - начать войну за бизнес");
				SendClientMessage(playerid, CCOMAND, "<> /getgun - взять оружие со склада");
				SendClientMessage(playerid, CCOMAND, "<> /tie - связать");
				SendClientMessage(playerid, CCOMAND, "<> /untie - развязать");
				SendClientMessage(playerid, CCOMAND, "<> /transmit - передать бизнес");
			}

			else if(IsPlayerInGang(playerid))
			{
				SendClientMessage(playerid, -1, "Команды члена банды:");
				SendClientMessage(playerid, CCOMAND, "<> (/f)amily /getmats /putmats /usedrugs");
				SendClientMessage(playerid, CCOMAND, "<> /unloading  - разгрузка материалов (Мафия/Банды)");
				SendClientMessage(playerid, CCOMAND, "<> /selldrugs  - продать наркотики");
				SendClientMessage(playerid, CCOMAND, "<> /escape - побег / снять наручники");
				SendClientMessage(playerid, CCOMAND, "<> /capture - начать войну за территорию");
				SendClientMessage(playerid, CCOMAND, "<> /respect - посмотреть уровень уважения");
				SendClientMessage(playerid, CCOMAND, "<> /drugsprice - установить цену в притоне");
				SendClientMessage(playerid, -1, "Команды доступные только на своей территории:");
				SendClientMessage(playerid, CCOMAND, "<> /sellgun /sellkeys - продать оружие или ключи");
				SendClientMessage(playerid, CCOMAND, "<> /robhouse /robcar  - ограбление дома или машин");
				SendClientMessage(playerid, CCOMAND, "<> /switchskin - надеть / снять армейкую форму");
				SendClientMessage(playerid, CCOMAND, "<> /sellzone - продать территорию");
				SendClientMessage(playerid, CCOMAND, "<> /get guns - взять оружие");
			}
		}

		case 4:
		{
			if(player_info[playerid][pd_house] == NO_HOUSE)
				return SendClientMessage(playerid, CGRADD, MSG_NO_HOUSE);


			SendClientMessage(playerid, -1, "Команды управления домом:");
			SendClientMessage(playerid, CCOMAND, "<> /hpanel - Главное меню(Настройки дома)");
			SendClientMessage(playerid, CCOMAND, "<> /changehouse - обмен домами");
			SendClientMessage(playerid, CCOMAND, "<> /exit или кнопка Alt - выйти из дома");
			SendClientMessage(playerid, CCOMAND, "<> /open - открыть / закрыть дом");
		}

		case 5:
		{
			if(player_info[playerid][pd_business] == NO_BUSINESS)
				return SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS);


			SendClientMessage(playerid, -1, "Команды управления бизнесом:");
			SendClientMessage(playerid, CCOMAND, "<> /buybiz - Купить бизнес");
			SendClientMessage(playerid, CCOMAND, "<> /bizstats - Статистика бизнеса");
			SendClientMessage(playerid, CCOMAND, "<> /stats - Узнать статистику другого бизнеса");
			SendClientMessage(playerid, CCOMAND, "<> /bpanel - панель управления");
		}

		case 6:
		{
			SendClientMessage(playerid, -1, "Команды управления транспортом:");
			SendClientMessage(playerid, CCOMAND, "<> /carpass - посмотреть документы на машину");
			SendClientMessage(playerid, CCOMAND, "<> /showcarpass - показать документы на машину");
			SendClientMessage(playerid, CCOMAND, "<> /fixcar - обновить машину");
			SendClientMessage(playerid, CCOMAND, "<> /fill - заправить машину");
			SendClientMessage(playerid, CCOMAND, "<> /changecar - обменяться машинами");
			SendClientMessage(playerid, CCOMAND, "<> /fillcar - Заправить машину канистрой");
			SendClientMessage(playerid, CCOMAND, "<> /get fuel - купить канистру");
			SendClientMessage(playerid, CCOMAND, "<> /belt - ремень безопастности");
			SendClientMessage(playerid, CCOMAND, "<> /trunk - багажник");
		}

		case 7:
		{
			if(player_info[playerid][pd_workshop] == 255)
				return SendClientMessage(playerid, CGRADD, MSG_NO_WORKSHOP);


			SendClientMessage(playerid, -1, "Команды управления автомастерской:");
			SendClientMessage(playerid, CCOMAND, "<> /tinfo - информация");
			SendClientMessage(playerid, CCOMAND, "<> /tpanel - панель управления");
			SendClientMessage(playerid, CCOMAND, "<> /stats - информация о мастерской");
		}
	}


	return 1;
}



CMD:stats(playerid, const params[])
{
	for(new h = 0; h < sizeof business_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 6.0, business_info[h][bd_entrance_x], business_info[h][bd_entrance_y], business_info[h][bd_entrance_z]))
		{
			if(business_info[h][bd_owned] == 0)
				return GameTextForPlayer(playerid, "~w~Business ~r~Locked", 5000, GAME_TEXT_NOTICE);


			ShowBusinessStats(playerid, h);
		}
	}


	for(new s = 0; s < sizeof fuel_station_info; s++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 6.0, fuel_station_info[s][fsd_entrance_x], fuel_station_info[s][fsd_entrance_y], fuel_station_info[s][fsd_entrance_z]))
		{
			if(fuel_station_info[s][fsd_owned] == 0)
				return GameTextForPlayer(playerid, "~w~Filling ~r~Locked", 5000, GAME_TEXT_NOTICE);


			ShowFuelStationStats(playerid, s);
		}
	}


	for(new h = 0; h < sizeof workshop_info; h++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 6.0, workshop_info[h][wd_entrance_x], workshop_info[h][wd_entrance_y], workshop_info[h][wd_entrance_z]))
		{
			if(workshop_info[h][wd_owned] == 0)
				return GameTextForPlayer(playerid, "~w~Auto Repair ~r~Locked", 5000, GAME_TEXT_NOTICE);


			ShowWorkshopStats(playerid, h);
		}
	}


	return 1;
}


CMD:respect(playerid, const params[])
{
	return SendClientMessage(
		playerid,
		CBLUEE,
		"Уровень уважения: %i из %i ",
		player_info[playerid][pd_rank_points],
		player_info[playerid][pd_rank] * 10
	);
}


CMD:myskill(playerid, const params[])
{
	if(player_info[playerid][pd_gun_skill][4] > 100)
		player_info[playerid][pd_gun_skill][4] = 100;


	if(player_info[playerid][pd_gun_skill][0] > 100)
		player_info[playerid][pd_gun_skill][0] = 100;


	if(player_info[playerid][pd_gun_skill][1] > 100)
		player_info[playerid][pd_gun_skill][1] = 100;


	if(player_info[playerid][pd_gun_skill][5] > 100)
		player_info[playerid][pd_gun_skill][5] = 100;


	if(player_info[playerid][pd_gun_skill][2] > 100)
		player_info[playerid][pd_gun_skill][2] = 100;


	if(player_info[playerid][pd_gun_skill][4] > 100)
		player_info[playerid][pd_gun_skill][4] = 100;


	new
		list_text[900],
		points[6];

	points[0] = 100 - player_info[playerid][pd_gun_skill][0];
	points[1] = 100 - player_info[playerid][pd_gun_skill][1];
	points[2] = 100 - player_info[playerid][pd_gun_skill][5];
	points[3] = 100 - player_info[playerid][pd_gun_skill][2];
	points[4] = 100 - player_info[playerid][pd_gun_skill][3];
	points[5] = 100 - player_info[playerid][pd_gun_skill][4];

	format(
		list_text,
		sizeof list_text,
		"{FFFFFF}SDPistol:\t[%s]{4159F2}%i\n{FFFFFF}Deagle:\t\t[%s]{4159F2}%i\n{FFFFFF}ShotGun:\t[%s]{4159F2}%i\n{FFFFFF}MP5\t\t[%s]{4159F2}%i\n{FFFFFF}AK47:\t\t[%s]{4159F2}%i\n{FFFFFF}M4A1:\t\t[%s]{4159F2}%i",
		FormatSkillBar(player_info[playerid][pd_gun_skill][0], points[0]),
		player_info[playerid][pd_gun_skill][0],
		FormatSkillBar(player_info[playerid][pd_gun_skill][1], points[1]),
		player_info[playerid][pd_gun_skill][1],
		FormatSkillBar(player_info[playerid][pd_gun_skill][5], points[2]),
		player_info[playerid][pd_gun_skill][5],
		FormatSkillBar(player_info[playerid][pd_gun_skill][2], points[3]),
		player_info[playerid][pd_gun_skill][2],
		FormatSkillBar(player_info[playerid][pd_gun_skill][3], points[4]),
		player_info[playerid][pd_gun_skill][3],
		FormatSkillBar(player_info[playerid][pd_gun_skill][4], points[5]),
		player_info[playerid][pd_gun_skill][4]
	);
	Dialog_Message(playerid, "{30C3F0}Навыки владения оружием:", list_text, BUTTON_HIDE);


	return 1;
}


CMD:iznas(playerid, const params[])
{
	new
		string[160],
		target_id,
		Float:health,
		Float:angle;

	GetPlayerHealth(playerid, health);


	if(player_info[playerid][pd_level] < 2)
		return SendClientMessage(playerid, CGRADD, "Вам необходим 2 уровень, функция недоступна");


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, CGRADD, "Вы в машине, функция недоступна");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /iznas [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!IsPlayerNearPlayer(2.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(IsPlayerInAnyVehicle(target_id))
		return SendClientMessage(playerid, CGRADD, "Данный игрок в машине");


	if(health <= 25)
		return SendClientMessage(playerid, CGRADD, "Ваши силы исчерпаны");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(player_info[target_id][pd_admin_level] >= 1)
		return SendClientMessage(playerid, CGRADD, "На него не действует.");


	if(spray_can[target_id])
	{
		SendClientMessage(playerid, CRED, "Вас обрызгнули перцовым балончиком: {FFFFFF}((-10 хп))");
		SendClientMessage(playerid, CBLUEE, "Вы отбились от маньяка перцовым балончиком");
		format(string, sizeof string, "%s пытается изнасиловалть %s", PlayerName(playerid), PlayerName(target_id));
		SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
		SetPlayerHealthAC(playerid, health - 10.0);

		return 1;
	}


	SendClientMessage(playerid, 0x00D900C8, "Вы изнасиловали прохожего. Жертва отбивается: {FFFFFF}((-25 хп))");
	SetPlayerHealthAC(playerid, health - 25.0);
	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(target_id, angle + 180);
	SendClientMessage(target_id, CREDD, "Вас изнасиловал маньяк");
	format(string, sizeof string, "%s изнасиловал(а) %s", PlayerName(playerid), PlayerName(target_id));
	SendProximityMessage(10.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	ApplyAnimation(target_id, "SNM", "SPANKINGW", 4.1, false, true, true, true, 1, SYNC_ALL);
	ApplyAnimation(playerid, "SNM", "SPANKEDW", 4.1, false, true, true, true, 1, SYNC_ALL);


	return 1;
}


CMD:spawnchange(playerid, const params[])
{
	if(player_info[playerid][pd_house] != NO_HOUSE)
	{
		if(player_info[playerid][pd_spawn_at_house])
		{
			SendClientMessage(playerid, -1, "Теперь вы будете возрождаться на базе организации");


			player_info[playerid][pd_spawn_at_house] = false;
		}
		else
		{
			SendClientMessage(playerid, -1, "Теперь вы будете возрождаться дома");


			player_info[playerid][pd_spawn_at_house] = true;
		}
	}

	return 1;
}


CMD:time(playerid, const params[])
{
	new
		string[400],
		year,
		month,
		day;

	getdate(year, month, day);
	format(string, sizeof string, "%s взглянул(а) на часы", PlayerName(playerid));
	SendProximityMessage(25.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);

	new month_name[30];

	switch(month)
	{
		case 1:
			month_name = "Января";

		case 2:
			month_name = "Февраля";

		case 3:
			month_name = "Марта";

		case 4:
			month_name = "Апреля";

		case 5:
			month_name = "Мая";

		case 6:
			month_name = "Июня";

		case 7:
			month_name = "Июля";

		case 8:
			month_name = "Августа";

		case 9:
			month_name = "Сентября";

		case 10:
			month_name = "Октября";

		case 11:
			month_name = "Ноября";

		case 12:
			month_name = "Декабря";
	}


	new
		hour,
		minute,
		second;

	gettime(hour, minute, second);


	if(IsPlayerInGang(playerid))
	{
		SendClientMessage(
			playerid,
			CYELLOW,
			"Часы для начала войны: {FFFFFF}8:00, 10:00, 12:00, 14:00, 16:00, 18:00, 20:00, 22:00, 00:00 MSK"
		);
	}


	if(player_info[playerid][pd_mute_time] > 0)
	{
		SendClientMessage(
			playerid,
			TEAM_CYAN_COLOR,
			"Вы сможете начать говорить через %s минут(ы)",
			FormatDuration(player_info[playerid][pd_mute_time])
		);
	}


	if(business_war_time > 0)
	{
		if(IsPlayerInMafia(playerid))
		{
			new
				text[50],
				text2[50];

			switch(business_info[captured_business][bd_mafia])
			{
				case 5:
					text = "LCN";

				case 6:
					text = "Якудза";

				case 14:
					text = "RM";
			}


			switch(business_war_attacker)
			{
				case 5:
					text2 = "LCN";

				case 6:
					text2 = "Якудза";

				case 14:
					text2 = "RM";
			}


			if(player_info[playerid][pd_faction] == business_war_attacker || player_info[playerid][pd_faction] == business_info[captured_business][bd_mafia])
			{
				SendClientMessage(
					playerid,
					CYELLOW,
					"В данный момент идёт война между: %s и %s за - {FFFFFF}%s",
					text,
					text2,
					business_info[captured_business][bd_name]
				);
				SendClientMessage(
					playerid,
					CBLUE,
					"Война закончится через: {FFFFFF}%s минут",
					FormatDuration(business_war_time)
				);
			}
		}
	}


	if(player_info[playerid][pd_jail_time] != 0)
	{
		format(
			string,
			sizeof string,
			"{2F72ED}Информация связанная со временем:\n{FFFFFF}Точное время: {2BD639}%i %s %i %i:%i:%i\n{FFFFFF}Нахождение в игре: {2BD639}%s\n{FFFFFF}Осталось сидеть: {2BD639}%s {818F82}(для заключённых)",
			day,
			month_name,
			year,
			hour,
			minute,
			second,
			FormatDuration(player_temp[playerid][pt_session_time]),
			FormatDuration(player_info[playerid][pd_jail_time])
		);
		Dialog_Message(playerid, "{30C3F0}Часы:", string, BUTTON_HIDE);

		return 1;
	}
	else
	{
		format(
			string,
			sizeof string,
			"{2F72ED}Информация связанная со временем:\n{FFFFFF}Точное время: {2BD639}%i %s %i %i:%i:%i\n{FFFFFF}Нахождение в игре: {2BD639}%s",
			day,
			month_name,
			year,
			hour,
			minute,
			second,
			FormatDuration(player_temp[playerid][pt_session_time])
		);
		Dialog_Message(playerid, "{30C3F0}Часы:", string, BUTTON_HIDE);
	}


	if(drug_withdrawal[playerid])
		return 1;


	if(IsPlayerPlayingAnimation(playerid, "handscower"))
		return 1;


	if(IsPlayerPlayingAnimation(playerid, "M_smk_drag"))
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		ApplyAnimation(playerid, "COP_AMBIENT", "Coplook_watch", 4.1, false, false, false, false, 0, SYNC_ALL);


	return 1;
}


CMD:nameon(playerid, const params[])
{
	foreach(new i : Player)
		ShowPlayerNameTagForPlayer(playerid, i, true);


	SendClientMessage(playerid, CBLUEE, "Ники игроков для вас включены.");


	name_tags_off[playerid] = false;


	return 1;
}


CMD:nameoff(playerid, const params[])
{
	foreach(new i : Player)
		ShowPlayerNameTagForPlayer(playerid, i, false);


	SendClientMessage(playerid, CBLUEE, "Ники игроков для вас отключены.");


	name_tags_off[playerid] = true;


	return 1;
}


CMD:exit(playerid, const params[])
{
	if(IsPlayerInRangeOfPoint(playerid, 10.0, 256.8016, -41.3770, 1002.0234))
	{
		teleport_grace_time[playerid] = 7;


		SetPlayerInterior(playerid, house_info[player_info[playerid][pd_house]][hd_interior]);
		SetPlayerPosAC(
			playerid,
			house_info[player_info[playerid][pd_house]][hd_exit][0],
			house_info[player_info[playerid][pd_house]][hd_exit][1],
			house_info[player_info[playerid][pd_house]][hd_exit][2]
		);
		SetPlayerVirtualWorld(playerid, player_info[playerid][pd_house] + 50);
		HideMenuForPlayer(wardrobe_menu, playerid);
		TogglePlayerControllable(playerid, true);


		if(GetPlayerSkin(playerid) == player_info[playerid][pd_skin][0])
			player_info[playerid][pd_skin][2] = 1;


		if(GetPlayerSkin(playerid) == player_info[playerid][pd_skin][1])
			player_info[playerid][pd_skin][2] = 2;


		return 1;
	}

	else if(IsPlayerInRangeOfPoint(playerid, 8.0, 386.2079, 173.5334, 1008.3828))
	{
		teleport_grace_time[playerid] = 7;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1480.8832, -1769.0471, 18.7958);
		SetPlayerFacingAngle(playerid, 0.3133);


		return 1;
	}

	else if(IsPlayerInRangeOfPoint(playerid, 8.0, 366.6773, 193.4174, 1008.3828))
	{
		teleport_grace_time[playerid] = 7;


		SetPlayerInterior(playerid, 0);
		SetPlayerPosAC(playerid, 1411.3784, -1789.9296, 14.5647);
		SetPlayerFacingAngle(playerid, 94.6852);


		return 1;
	}


	for(new i = 0; i < sizeof house_info; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, 3.0, 306.1868, 2911.1567, 42.3500))
		{
			if(GetPlayerVirtualWorld(playerid) == i + 50)
			{
				SetPlayerInterior(playerid, 0);
				SetPlayerVirtualWorld(playerid, 0);
				SetPlayerPosAC(
					playerid,
					house_info[i][hd_entrance][0],
					house_info[i][hd_entrance][1],
					house_info[i][hd_entrance][2]
				);

				return 1;
			}
		}


		if(!IsPlayerInRangeOfPoint(playerid, 3.0, house_info[i][hd_exit][0], house_info[i][hd_exit][1], house_info[i][hd_exit][2]))
			continue;


		if(GetPlayerVirtualWorld(playerid) != i + 50)
			continue;


		pickup_delay[playerid] = gettime() + 3;


		SetPlayerInterior(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPosAC(
			playerid,
			house_info[i][hd_entrance][0],
			house_info[i][hd_entrance][1],
			house_info[i][hd_entrance][2]
		);


		return 1;
	}


	return 1;
}


CMD:clist(playerid, const params[])
{
	Dialog_Open(
		playerid,
		Dialog:NickColor,
		DIALOG_STYLE_LIST,
		"{30C3F0}Цвет никнейма:",
		"0. Выключить цвет\n1. Цвет фракции\n2. Чёрный\n3. Ярко зелёный\n4. Бирюзовый\n5. Жёлто-зелёный\n6. Тёмно-зелёный\n7. Серо-зелёный\n8. Красный\n9. Ярко-красный\n10. Оранжевый\n11. Коричневый\n12. Тёмно-красный\n13. Cеро-красный\n14. Жёлто-оранжевый\n15. Малиновый\n16. Розовый\n17. Синий\n18. Голубой\n19. Синяя сталь\n20. Сине-зелёный\n21. Тёмно-синий\n22. Фиолетовый\n23. Индиго\n24. Серо-синий\n25. Жёлтый\n26. Кукурузный\n27. Золотой\n28. Старое золото",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);

	return 1;
}


alias:directory("dir")
CMD:directory(playerid, const params[])
{
	new string[160];

	if(!player_info[playerid][pd_directory])
		return SendClientMessage(playerid, CGRADD, "У вас нет справочника, купить вы его можете в магазине 24/7");


	format(string, sizeof string, "%s достаёт справочник", PlayerName(playerid));
	SendProximityMessage(5.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
	Dialog_Show(playerid, Dialog:Directory);


	return 1;
}


CMD:help(playerid, const params[])
{
	Dialog_Show(playerid, Dialog:HelpMenu);

	return 1;
}


alias:menu("mm", "donate")
CMD:menu(playerid, const params[])
{
	Dialog_Show(playerid, Dialog:PersonalMenu);

	return 1;
}


CMD:hunger(playerid, const params[])
{
	return SendClientMessage(playerid, CBLUEE, "Уровень голода: %i из 100", player_info[playerid][pd_hunger]);
}


CMD:settings(playerid, const params[])
{
	new
		string[400],
		text2[30],
		text5[30],
		text6[30];

	switch(faction_chat_disabled[playerid])
	{
		case false:
			text2 = "{37EB23}[ВКЛ]";

		case true:
			text2 = "{FF0000}[ВЫКЛ]";
	}


	if(name_tags_off[playerid])
		text6 = "{FF0000}[ВЫКЛ]";
	else
		text6 = "{37EB23}[ВКЛ]";


	switch(player_info[playerid][pd_sex])
	{
		case 1:
			text5 = "М";

		default:
			text5 = "Ж";
	}


	format(
		string,
		sizeof string,
		"- Отображение чата семьи\t\t %s\n- Изменить пол\t\t\t %s\n- Ники игроков\t\t\t\t %s\n- Изменить цвет ника\n- Изменить никнейм\n- Очистить чат",
		text2,
		text5,
		text6
	);
	Dialog_Open(playerid, Dialog:Settings, DIALOG_STYLE_LIST, "{30C3F0}Настройки:", string, BUTTON_OK, BUTTON_BACK);


	return 1;
}
