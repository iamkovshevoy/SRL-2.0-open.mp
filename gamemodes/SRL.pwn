// » Клиент: 0.3x
// » Создатель: Rustamь Rich
// СВЯЗЬ С ОСНОВАТЕЛЕМ:
// » SKYPE: therealrichzhe
// » VK: vk.com/rustam_zhe
// » VK Public: vk.com/rustam_rich_public

#define MAILER_URL 									" url "
#define STRONG_TAGS

#define MAX_PLAYERS 200
#include <open.mp>
#include <crashdetect>
#include <sscanf2>
#include <Pawn.CMD>
#include <mdialog>
#include <streamer>
#include <YSI_Data\y_iterate>
#include <progress2>
#include <a_mysql>
#include <samp_bcrypt>
#include <mailer>
#include <mxdate>
#include <mapfix>
#include <gametext_plus>
#include <rustext>
#include <rakcheat>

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



public OnGameModeExit()
{
	if(mode_loaded)
		SaveAll();


	DB_Disconnect();
	printf("Отключение мода");


	return 1;
}


public OnGameModeInit()
{
	if(!DB_Connect())
	{
		print("[SRL] MySQL is unavailable, shutting down");
		SendRconCommand("exit");

		return 1;
	}


	Iter_Init(FactionMember);
	AddPlayerClass(0, 1958.33, 1343.12, 15.36, 269.15, WEAPON:0, 0, WEAPON:0, 0, WEAPON:0, 0);


	mafia_bank_withdrawn[2] = 0;
	mafia_bank_withdrawn[1] = 0;
	mafia_bank_withdrawn[0] = 0;
	slot_machine_user[0] = NO_SLOT_USER;
	slot_machine_user[1] = NO_SLOT_USER;
	slot_machine_user[2] = NO_SLOT_USER;
	slot_machine_user[3] = NO_SLOT_USER;

	new
		year,
		month,
		day;

	getdate(year, month, day);

	new
		mins,
		hour,
		sec;

	gettime(hour, mins, sec);


	current_hour = hour;


	printf("[ ЗАПУСК МОДА: %i/%i/%i в  %i:%i]", day, month, year, hour, mins);


	for(new vehicle_id = 0; vehicle_id < MAX_VEHICLES; vehicle_id++)
	{
		vehicle_fuel[vehicle_id] = 50;
		is_server_vehicle[vehicle_id] = true;
	}


	new bool:is_war_hour = (hour == 0 || (hour >= 8 && hour % 2 == 0));

	for(new b = 0; b < sizeof capture_blocked; b++)
		capture_blocked[b] = !is_war_hour;


	new time = GetTickCount();

	ManualVehicleEngineAndLights();
	AllowInteriorWeapons(true);
	SetGameModeText(MOD_VERSION);
	SendRconCommand("hostname "NAME_SERVER"");
	SendRconCommand("mapname "NAME_MAP"");
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_STREAMED);
	LimitPlayerMarkerRadius(20.0);
	ShowNameTags(true);
	AntiDeAMX();
	SetNameTagDrawDistance(15.0);
	EnableStuntBonusForAll(false);
	DisableInteriorEnterExits();

	new weather = random(6);

	SetWeather(weather);
	SetWorldTime(hour);


	if(!real_time_enabled)
		SetWorldTime(world_time);


	LoadHouses();
	LoadFuelStations();
	LoadWorkshops();
	LoadFactionBanks();
	LoadVehicles();
	LoadObjects();
	LoadBusinesses();
	LoadGangZones();
	LoadMaterials();
	LoadSettings();
	LoadMapIcons();
	Load3DTexts();
	LoadMenus();
	LoadPickups();
	LoadTimers();
	LoadTextDraws();
	LoadSlotMachines();


	for(new i = 0; i < sizeof speedometer_text_draw; i++)
	{
		for(new k = 0; k < 8; k++)
			speedometer_text_draw[i][k] = INVALID_TEXT_DRAW;
	}


	mode_loaded = true;


	printf("[ Мод полностью загружен за %i (ms) ]", GetTickCount() - time);


	return 1;
}
