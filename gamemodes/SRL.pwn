// » Клиент: 0.3x
// » Создатель: Rustamь Rich
// СВЯЗЬ С ОСНОВАТЕЛЕМ:
// » SKYPE: therealrichzhe
// » VK: vk.com/rustam_zhe
// » VK Public: vk.com/rustam_rich_public

#define MAILER_URL 									" url "
#define STRONG_TAGS
//#define SRL_DEBUG_CALLBACKS // uncomment to print every pickup / menu / click callback to the console
#define MAX_PLAYERS 200 // audit open.mp: was const MAX_PLAYERS = 200
#include <open.mp>
#include <crashdetect>
#include <sscanf2>
#include <Pawn.CMD>
#include <mdialog>
#include <streamer>
#include <YSI_Data\y_iterate>
#include <progress2>
#include <a_mysql> // audit mysql
#include <samp_bcrypt> // audit bcrypt
#include <mailer>
#include <mxdate>
#include <mapfix> // audit plugins
#include <gametext_plus> // audit plugins
#include <rustext> // audit plugins: Russian text conversion
#include <rakcheat> // audit plugins: Nex-AC anticheat (rakcheat modification)

// ----- modules -----  the order matters: data first, hooks run in this order
// the path is relative to pawno/include, so the mode compiles from any folder
#include <../../gamemodes/modules/core/colors>
#include <../../gamemodes/modules/core/defines>

#include <../../gamemodes/modules/srl_db>

#include <../../gamemodes/modules/core/data>
#include <../../gamemodes/modules/core/utils>
#include <../../gamemodes/modules/core/streamer>
#include <../../gamemodes/modules/core/anticheat>
#include <../../gamemodes/modules/core/checks>

#include <../../gamemodes/modules/world/objects>
#include <../../gamemodes/modules/world/vehicles>
#include <../../gamemodes/modules/world/pickups>
#include <../../gamemodes/modules/world/labels>

#include <../../gamemodes/modules/player/register>
#include <../../gamemodes/modules/player/save>
#include <../../gamemodes/modules/player/security>
#include <../../gamemodes/modules/player/profile>
#include <../../gamemodes/modules/player/needs>
#include <../../gamemodes/modules/player/spawn>
#include <../../gamemodes/modules/player/gps>

#include <../../gamemodes/modules/admin/access>
#include <../../gamemodes/modules/admin/bans>
#include <../../gamemodes/modules/admin/spectate>
#include <../../gamemodes/modules/admin/commands>
#include <../../gamemodes/modules/admin/panel>
#include <../../gamemodes/modules/admin/objects>
#include <../../gamemodes/modules/admin/accounts>
#include <../../gamemodes/modules/admin/property>

#include <../../gamemodes/modules/vehicle/control>
#include <../../gamemodes/modules/vehicle/speedometer>
#include <../../gamemodes/modules/vehicle/fuel>

#include <../../gamemodes/modules/property/houses>
#include <../../gamemodes/modules/property/business>
#include <../../gamemodes/modules/property/workshops>

#include <../../gamemodes/modules/economy/bank>
#include <../../gamemodes/modules/economy/shops>
#include <../../gamemodes/modules/economy/clothes>
#include <../../gamemodes/modules/economy/autosalon>
#include <../../gamemodes/modules/economy/drugs>
#include <../../gamemodes/modules/economy/donate>
#include <../../gamemodes/modules/economy/payday>

#include <../../gamemodes/modules/activity/paintball>

#include <../../gamemodes/modules/faction/common>
#include <../../gamemodes/modules/faction/police>
#include <../../gamemodes/modules/faction/army>
#include <../../gamemodes/modules/faction/gangs>
#include <../../gamemodes/modules/faction/gangzones>
#include <../../gamemodes/modules/faction/mafia>
#include <../../gamemodes/modules/faction/bikers>
#include <../../gamemodes/modules/faction/medics>
#include <../../gamemodes/modules/faction/news>
#include <../../gamemodes/modules/faction/government>

#include <../../gamemodes/modules/player/antidm>

#include <../../gamemodes/modules/activity/martialarts>
#include <../../gamemodes/modules/activity/casino>

#include <../../gamemodes/modules/job/school>
#include <../../gamemodes/modules/job/bus>
#include <../../gamemodes/modules/job/taxi>
#include <../../gamemodes/modules/job/mechanic>
#include <../../gamemodes/modules/job/hotdog>
#include <../../gamemodes/modules/job/products>
#include <../../gamemodes/modules/job/trucker>
#include <../../gamemodes/modules/job/miner>
#include <../../gamemodes/modules/job/loader>

#include <../../gamemodes/modules/activity/race>

#include <../../gamemodes/modules/world/interact>

#include <../../gamemodes/modules/social/chat>
#include <../../gamemodes/modules/social/phone>
#include <../../gamemodes/modules/social/offers>
#include <../../gamemodes/modules/social/anim>

#include <../../gamemodes/modules/core/timers>
#include <../../gamemodes/modules/core/events>

main()
{
	printf("Creater: Rustam_Rich.");
	printf("Year: 2010 - 2013");
	printf("Name: "NAME_SERVER"");
	printf("Mode: "MOD_VERSION"");
}

//Public 23
public OnGameModeExit()
{
	if(g_ModeLoaded) SaveAll(); // audit save: not after a failed start, nothing was loaded then
	DB_Disconnect(); // audit save: was the first line, so the whole final save was lost
	printf("Отключение мода");
	return true;
}

//Public 24
public OnGameModeInit()
{
	if(!DB_Connect()) // audit mysql
	{
		print("[SRL] MySQL is unavailable, shutting down");
		SendRconCommand("exit");
		return 1;
	}
	Iter_Init(FactionMember);
	AddPlayerClass( 0, 1958.33, 1343.12, 15.36, 269.15, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0 );
	g_MafiaBankWithdrawn[2] = 0;
	g_MafiaBankWithdrawn[1] = 0;
	g_MafiaBankWithdrawn[0] = 0;
	g_SlotMachineUser[0] = NO_SLOT_USER;
	g_SlotMachineUser[1] = NO_SLOT_USER;
	g_SlotMachineUser[2] = NO_SLOT_USER;
	g_SlotMachineUser[3] = NO_SLOT_USER;
	new year, month,day;
	getdate(year, month, day);
	new mins,hour,sec;
	gettime(hour,mins,sec);
	g_CurrentHour = hour; // audit timer: seconds were written here, so every start of the server gave a payday
	printf("[ ЗАПУСК МОДА: %i/%i/%i в  %i:%i]",day,month,year,hour,mins);
	for(new vehicleId=0; vehicleId<MAX_VEHICLES; vehicleId++)
	{
		g_VehicleFuel[vehicleId] = 50;
		g_IsServerVehicle[vehicleId] = true;
	}
	new bool:isWarHour = (hour == 0 || (hour >= 8 && hour % 2 == 0)); // same hours as in RunPayday
	for(new b = 0; b < sizeof(g_CaptureBlocked); b++) { g_CaptureBlocked[b] = !isWarHour; }
	new time = GetTickCount();
	//
	/*Настройки сервера*/
	ManualVehicleEngineAndLights();
	AllowInteriorWeapons(true);
	SetGameModeText(MOD_VERSION);
	SendRconCommand("hostname "NAME_SERVER"");
	SendRconCommand("mapname "NAME_MAP"");
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_STREAMED );//PLAYER_MARKERS_MODE_STREAMED
	LimitPlayerMarkerRadius(20.0);
	ShowNameTags(true);
	AntiDeAMX();
	SetNameTagDrawDistance(15.0);
	EnableStuntBonusForAll(false);
	DisableInteriorEnterExits();
	//

	new weather = random(6);
	SetWeather(weather);
	//
	SetWorldTime(hour);
	if(!g_RealTimeEnabled){ SetWorldTime(g_WorldTime); }

	LoadHouses(); // Дома
	LoadFuelStations(); // Заправки
	LoadWorkshops(); // Автомастерские
	LoadFactionBanks(); // Банки фракций
	LoadVehicles();//создает машины
	LoadObjects();//создает обьекты
	LoadBusinesses(); // бизнесы
	LoadGangZones(); // гангзоны
	LoadMaterials(); // материалы
	LoadSettings(); // настройки
	LoadMapIcons(); // иконки
	Load3DTexts(); // 3d тексты
	LoadMenus(); // загрузка меню
	LoadPickups();// Загрузка пикапов
	LoadTimers(); // Загрузка таймеров
	LoadTextDraws();
	LoadSlotMachines();
	//	LoadDiceGame();
	for(new i = 0; i < sizeof(g_SpeedometerTextDraw); i++) for(new k = 0; k < 8; k++) g_SpeedometerTextDraw[i][k] = INVALID_TEXT_DRAW;
	// audit perf: speedometer textdraws are now created per connected player (was 200 x 8 global textdraws at startup)

	g_ModeLoaded = true;
	printf("[ Мод полностью загружен за %i (ms) ]",GetTickCount() - time);
	return true;
}
