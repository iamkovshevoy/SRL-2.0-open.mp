#if defined _srl_core_defines_included
	#endinput
#endif
#define _srl_core_defines_included

#define MOD_VERSION              "RP"
#define NAME_SERVER              "RP"
#define NAME_MAP                 "Los Santos"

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

#define PlayerName(%1) player_info[%1][pd_name]

#define SyncInt(%0,%1,%2) if(!saved_values_ready[playerid] || _:%2 != saved_values[playerid][%0]) { saved_values[playerid][%0] = _:%2; PlayerSync_Add(playerid, set, %1, _:%2); }
#define SyncTick(%0,%1,%2) if(force || !saved_values_ready[playerid] || ((_:%2 == 0) != (saved_values[playerid][%0] == 0)) || _:%2 - saved_values[playerid][%0] > 10 || saved_values[playerid][%0] - _:%2 > 10) { saved_values[playerid][%0] = _:%2; PlayerSync_Add(playerid, set, %1, _:%2); }

const GAME_TEXT_MONEY = 12;
const GAME_TEXT_NOTICE = 16;
const GAME_TEXT_SUBTITLE = 17;

const VEHICLE_RESPAWN_TIME = 900;
const Float:POS_X = 1798.6000;
const Float:POS_Y = -1881.6550;
const Float:POS_Z = 14.3381;
const PROCESSOR_UPDATE = 1000;

const F_NONE = 0;
const F_LSPD = 1;
const F_FBI = 2;
const F_BIKER = 4;
const F_ARMY_SF = 3;
const F_LCN = 5;
const F_YAKUZA = 6;
const F_GOVERNMENT = 7;
const F_CASINO = 8;
const F_SF_NEWS = 9;
const F_SFPD = 10;
const F_INSTRUCTORS = 11;
const F_BALLAS = 12;
const F_VAGOS = 13;
const F_RUSSIAN_MAFIA = 14;
const F_GROVE = 15;
const F_AZTECAS = 17;
const F_RIFA = 18;
const F_ARMY_LV = 19;
const F_LVPD = 21;
const F_MEDICS = 22;

const NO_HOUSE = -1;
const NO_BUSINESS = -1;
const NO_SLOT_USER = -1;

const GREET_NONE = 0;
const GREET_HELLO = 1;
const GREET_OTHER = 2;
const GREET_SALUTE = 3;
const NO_CALL = -1;
const NO_TARGET = -1;
const MAX_FACTIONS = 23;
const NO_ZONE = -1;
const NO_CAR = -1;
const JOB_NONE = 0;
const JOB_BUS = 1;
const JOB_MECHANIC = 2;
const JOB_HOTDOG = 3;
const JOB_TAXI = 4;
const JOB_PRODUCTS = 5;
const JOB_FOREMAN = 8;
const JOB_TRUCKER = 9;

const FUEL_STATION_COUNT = 16;
const BUSINESS_COUNT = 37;

const PS_COUNT = 107;
