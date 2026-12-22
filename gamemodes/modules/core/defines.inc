/*
	SRL - core/defines
	Константы, тексты и макросы
*/
#if defined _srl_core_defines_included
	#endinput
#endif
#define _srl_core_defines_included

/* DEFINE */
//-------------------------------------------------------------------------
#define MOD_VERSION              "RP"
#define NAME_SERVER              "RP"
#define NAME_MAP                 "Los Santos"
//-------------------------------------------------------------------------
// Стили gametext_plus: 0-6 рисует сама игра, 7-17 - библиотека
#define GAME_TEXT_MONEY          12 // сумма под счётчиком денег, см. ShowMoneyChange
#define GAME_TEXT_NOTICE         16 // уведомление слева под чатом
#define GAME_TEXT_SUBTITLE       17 // подсказка внизу по центру

#define MSG_ENTER_VALUE          "Введите значение в строчку ниже:"
#define MSG_FUNCTION_DISABLED    "Функция временно недоступна."
#define MSG_NO_MATERIALS         "Недостаточно материалов."
#define MSG_STORAGE_FULL         "Склад уже заполнен."
#define MSG_NOT_IN_VEHICLE       "Вы должны находиться в транспорте."
#define MSG_MUTED                "У вас бан чата, чат временно недоступен (/time)"
#define MSG_NO_MONEY             "Недостаточно средств."
#define MSG_DONT_FLOOD           "Перестань флудить!"
#define MSG_PLAYER_NOT_FOUND     "Игрок с данным ID отсутствует на сервере."
#define MSG_OWN_ID               "Ошибка: Вы указали свой ID."
#define MSG_TOO_FAR              "Вы слишком далеко."
#define MSG_BAD_RANK             "Функция недоступна для вашего ранга."
#define MSG_NOT_LEADER           "Вы не являетесь лидером."
#define MSG_NO_MONEY_IN_BANK     "Недостаточно денег в банке."
#define MSG_NO_HOUSE             "У вас нет собственного дома."
#define MSG_IN_JAIL              "Вы в тюрьме, функция недоступна"
#define MSG_NOT_IN_GANG          "Вы не состоите в банде."
#define MSG_NOT_IN_ARMY_SF       "Вы не состоите в Армии СФ."
#define MSG_NO_ACCESS            "Вам недоступна данная функция."
#define MSG_ENTER_AMOUNT         "{FFFFFF}Введите количество в строчку ниже:"
#define MSG_ENTER_SUM            "{FFFFFF}Введите сумму в строчку ниже:"
#define MSG_NO_WORKSHOP          "Вы не владеете автомастерской."
#define MSG_NO_BUSINESS          "Вы не владеете бизнесом."
#define MSG_NO_PRODUCTS          "Извините, недостаточно продуктов."
#define MSG_NO_GOODS             "Извините, в магазине закончился товар."
#define MSG_ENTER_PLAYER_ID      "{FFFFFF}Введите {269AD4}[ID] {FFFFFF}игрока в строчку ниже:"
#define BUTTON_YES               "Да"
#define BUTTON_NO                "Нет"
#define BUTTON_OK                "Ок"
#define BUTTON_CANCEL            "Отмена"
#define BUTTON_BACK              "Назад"
#define BUTTON_HIDE              "Скрыть"
#define BUTTON_NEXT              "Далее"
#define MSG_ILLEGAL_VEHICLE      "Недопустимый транспорт"
#define MSG_NOT_LOGGED_IN        "Данный игрок не вступил в игру."
#define MSG_NO_PASS              "У вас нет пропуска. Дверь заперта"
#define MSG_ERROR                "{FF6347}Ошибка!"
#define MSG_PLAYER_ONLINE        "Ошибка: Данный игрок в сети!"
#define MSG_START_WORK_FIRST     "Для начала начните рабочий день на базе организации."
//-------------------------------------------------------------------------
//* ID диалогов */
//* ---------- */
#define VEHICLE_RESPAWN_TIME 900                                                          //Время до спавна машины
#define PLAYER_NAME(%1) g_PlayerInfo[%1][E_PLAYER_NAME]
#define POS_X 1798.6000
#define POS_Y -1881.6550
#define POS_Z 14.3381
#define PROCESSOR_UPDATE 1000
//-------------------------------------------------------------------------
#define F_NONE 		0 // Гражданни
#define F_LSPD 		1 // LSPD
#define F_FBI		2 // FBI
#define F_BIKER		4 // BIKER
#define F_ARMY_SF 	3 // ARMY SF
#define F_LCN 		5 // LCN
#define F_YAKUZA 	6 // Якудза
#define F_GOVERNMENT 	7 // Мэрия
#define F_CASINO 	8 // Крупье
#define F_SF_NEWS 	9 // SFNEWS
#define F_SFPD 		10 // SFPD
#define F_INSTRUCTORS 		11 // Инструкторы
#define F_BALLAS 	12 // BALLAS
#define F_VAGOS 	13 // VAGOS
#define F_RUSSIAN_MAFIA 		14 // Русская мафия
#define F_GROVE 	15 // Груф
#define F_AZTECAS 	17 // Азтеки
#define F_RIFA 		18 // Рифа
#define F_ARMY_LV 	19 // Армия LV
#define F_LVPD 		21 // LVPD
#define F_MEDICS 	22 // Медики LS

// audit magic numbers: named values
#define NO_HOUSE -1 // g_PlayerInfo[][E_PLAYER_HOUSE]: the player has no house
#define NO_BUSINESS -1 // g_PlayerInfo[][E_PLAYER_BUSINESS]: the player has no business
#define NO_SLOT_USER -1 // g_SlotMachineUser[]: the slot machine is free
// OnPlayerGreet: чем поздоровался
#define GREET_NONE 0
#define GREET_HELLO 1 // привет
#define GREET_OTHER 2 // ку, хай, q
#define GREET_SALUTE 3 // здравия
#define NO_CALL -1 // Mobile[]: no active phone call
#define NO_TARGET -1 // "nobody": offers, calls, partners (0 is a valid player id)
#define MAX_FACTIONS 23 // faction ids 0..22
#define NO_ZONE -1 // g_CaptureZone: no war for a territory
#define NO_CAR -1 // g_HouseInfo[][E_HOUSE_CAR]: the house has no car
#define JOB_NONE 0
#define JOB_BUS 1
#define JOB_MECHANIC 2
#define JOB_HOTDOG 3
#define JOB_TAXI 4
#define JOB_PRODUCTS 5
#define JOB_FOREMAN 8
#define JOB_TRUCKER 9

#define FUEL_STATION_COUNT 16// Кол-во заправок
#define BUSINESS_COUNT    37// Кол-во Бизнесов
// audit save: shadow copy of the saved fields, see PSync()
#define PS_COUNT 107
//-------------------------------------- СОХРАНЕНИЕ ----------------------------
//Public 25
// audit save: a player's data is written to MySQL only when it changes. PSync() runs from ServerSecondTimer (once a second)
// and compares the saved fields with the last written values (g_SavedValues); only the changed ones go into a small UPDATE.
// Fast ticking values (jail/mute/faction time, game time) and HP are written by SavePlayer (periodic, spawn, disconnect).
#define PS_INT(%0,%1,%2) if(!g_SavedValuesReady[playerid] || _:%2 != g_SavedValues[playerid][%0]) { g_SavedValues[playerid][%0] = _:%2; PlayerSync_Add(playerid, set, %1, _:%2); }
#define PS_TICK(%0,%1,%2) if(force || !g_SavedValuesReady[playerid] || ((_:%2 == 0) != (g_SavedValues[playerid][%0] == 0)) || _:%2 - g_SavedValues[playerid][%0] > 10 || g_SavedValues[playerid][%0] - _:%2 > 10) { g_SavedValues[playerid][%0] = _:%2; PlayerSync_Add(playerid, set, %1, _:%2); }
