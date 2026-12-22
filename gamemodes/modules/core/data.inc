/*
	SRL - core/data
	Общие данные: переменные, которые используют несколько модулей
*/
#if defined _srl_core_data_included
	#endinput
#endif
#define _srl_core_data_included

new g_VehicleEngine, g_VehicleLights, g_VehicleAlarm, g_VehicleDoors, g_VehicleBonnet, g_VehicleBoot, g_VehicleObjective; // audit CarStatus inlined: shared vehicle params scratch
new g_SavedValues[MAX_PLAYERS][PS_COUNT];
new bool:g_SavedValuesReady[MAX_PLAYERS];
/* ПЕРЕМЕННЫЕ */

new bool:g_ModeLoaded; // audit save: set at the end of OnGameModeInit

/* ИТЕРАТОРЫ */
new Iterator:Admin<MAX_PLAYERS>; // админы в сети: UpdateAdminMember
new Iterator:FactionMember[MAX_FACTIONS]<MAX_PLAYERS>; // члены и лидеры фракций в сети: UpdateFactionMember
new Iterator:RacePlayer<MAX_PLAYERS>; // участники гонки
new Iterator:RaceVehicle<MAX_VEHICLES>; // машины гонки: удалять через RemoveVehicle
new Iterator:PaintballPlayer<MAX_PLAYERS>; // участники пейнтбола
new g_ConnectChecks[MAX_PLAYERS char];
new g_MinimapObjects[22];
new g_FightPlayerCount = 0;
new g_EditedProperty[MAX_PLAYERS];
new g_MinimapTimer;
new g_RcVehicle[MAX_PLAYERS];
new g_CurrentHour;
new g_SelectedVehicleColors[MAX_PLAYERS][2];
new g_AdminLoginAttempts[MAX_PLAYERS];
new g_RestartTime = 0;
//------------------------------------------
new g_CountdownTimer;
new g_HospitalHealTime[MAX_PLAYERS];
new g_PissTime[MAX_PLAYERS];
new g_EmailCode[MAX_PLAYERS];
new g_NewNickname[256];
new g_VehicleRemoveTimer[MAX_PLAYERS];
new g_TaxiDriver[MAX_PLAYERS];
new g_RatedTaxiDriver[MAX_PLAYERS];
new g_TaxiClientCount[MAX_PLAYERS];
new g_MafiaBankWithdrawn[3];
new g_MedicineCount[MAX_PLAYERS];
new g_GangZoneCount[5];
new bool:g_MafiaWarBlocked = false;
new bool:g_ElectionActive = false;
new g_MafiaDiplomacy[3];
new g_MinerPickup[2];
new g_MinerOreAmount[MAX_PLAYERS];
new g_WantedTime[MAX_PLAYERS];
new g_OreDeliveredTotal[MAX_PLAYERS];
new g_LoginAttempts[MAX_PLAYERS];
new g_ProcessorTimer;
new g_FactoryPrices[12];
new g_GangZoneTimer;
new g_CaptureTimer;
/*3d text*/
new g_MiscLabels[87];
new g_CargoLabels[8];
new g_JobLabels[MAX_PLAYERS][3];
new g_RobbedVehicleLabel[MAX_VEHICLES];
new Text: g_SpeedometerTextDraw[200][8];//[6] свободен
new Text: g_LogoTextDraw;
new g_VehicleFuel[MAX_VEHICLES];
new g_FuelTick[MAX_PLAYERS];
new g_SpeedometerTimer[MAX_PLAYERS]; // Таймер спидометра

new bool: g_IsHouseVehicle[MAX_VEHICLES];
new bool: g_IsStolenVehicle[MAX_VEHICLES];
new g_PaintballTimer,g_RaceTimer;
new bool: g_CaptureBlocked[20];
new g_LoginWaitTime[MAX_PLAYERS];
//new GribsPlayer[MAX_PLAYERS];
new g_Barriers[4];
new g_CapturedBusiness;
new g_AdvertCost[MAX_PLAYERS];
new g_PatrolOffer[MAX_PLAYERS];
new g_AllowedWeapons[MAX_PLAYERS][47];
new bool: g_NewsLineBusy;
new bool: g_InNewsCall[MAX_PLAYERS];
new g_FactionMenuTarget[MAX_PLAYERS];
new g_EditedAccountName[MAX_PLAYERS];
new g_OfflineDismissName[MAX_PLAYERS];
new g_VehicleHitCount[MAX_PLAYERS];
new g_TruckHitCount[MAX_PLAYERS];
new g_WeaponCheckDelay[MAX_PLAYERS];
new g_TeleportGraceTime[MAX_PLAYERS];
//-------------------------------------------------------------------------
/* МАСТЕРСКИЕ */
//-------------------------------------------------------------------------
/* РЕКОН */
new g_SpectateTarget[MAX_PLAYERS];
new Float:g_SpectateReturnPos[MAX_PLAYERS][3];
/* Прочее */
new g_ZoneSellerGang[MAX_PLAYERS];
new g_DrugsTimer[MAX_PLAYERS];
new bool:g_IsServerVehicle[MAX_VEHICLES];
new bool:g_IsRobbedVehicle[MAX_VEHICLES];
new g_VehicleGangMaterials[MAX_VEHICLES];
new g_VehicleArmyMaterials[MAX_VEHICLES];
new g_HelicopterMaterials[MAX_VEHICLES];
new g_FuelTruckLoad[MAX_VEHICLES];
new g_ProductVehicleLoad[MAX_VEHICLES];
new g_ProposeOffer[MAX_PLAYERS];
//new Krisha[MAX_PLAYERS];
//new KrishaOffer[MAX_PLAYERS];
new g_ForemanOffer[MAX_PLAYERS];
new g_ArmyMaterialsPickup[10];
new g_ArmySfMaterialsPickup[3];
new g_NewsAdvertPrice = 10;
new g_TicketOffer[MAX_PLAYERS];
new g_TicketAmount[MAX_PLAYERS];
new g_FightHitCount[MAX_PLAYERS];
new g_SpectateID[MAX_PLAYERS];
//-------------------------------------------------------------------------
/* ГОНКИ */
new g_RaceCheckpointCount[MAX_PLAYERS];
new g_EventRegisterPickup[2];
new g_RacePlayerCount = 0;
new g_RacePrize = 0;
new g_EventPlaceNumber[MAX_PLAYERS];
//-------------------------------------------------------------------------
/* PANINTBALL */
new g_PaintballPlayerCount = 0;
//-------------------------------------------------------------------------
/* АВТОСАЛОН */
//new caridhouse[2000];
new g_CarShopPickup[3];
new g_PaintballGunPickup[10];
new g_PlayerWorlds[MAX_PLAYERS][3];
//-------------------------------------------------
new g_GunSaleData[5];
new g_OnAirState[MAX_PLAYERS];
new g_RequestedNickname[MAX_PLAYERS][MAX_PLAYER_NAME];
new g_InviteOffer[MAX_PLAYERS];
new g_HospitalPrice = 300;
new g_DrugsPrice = 35;
new g_NewsCallPrice = 50;
new g_NewsCallState = 0;
new g_FuelStationContract[MAX_PLAYERS];
new g_HotdogContract[MAX_PLAYERS];
new g_HotdogSellerPrice[MAX_PLAYERS];
new g_DrugsOffer[MAX_PLAYERS];
new g_DrugsOfferPrice[MAX_PLAYERS];
new g_DrugsOfferAmount[MAX_PLAYERS];
//---------- Для ключей -----------
new g_LockpicksOffer[MAX_PLAYERS];
new g_LockpicksOfferPrice[MAX_PLAYERS];
new g_LockpicksOfferAmount[MAX_PLAYERS];
//---------------------------------
new g_HotdogOffer[MAX_PLAYERS];
new g_ZoneOffer[MAX_PLAYERS];
new g_ZoneOfferPrice[MAX_PLAYERS];
new g_HotdogOfferPrice[MAX_PLAYERS];
new g_FreeOffer[MAX_PLAYERS];
new g_FreeOfferMethod[MAX_PLAYERS];
new g_FreeOfferPrice[MAX_PLAYERS];
//------------------------------ [ Меню ] ---------------
new Menu:g_SkinSelectMenu[2];
new Menu:g_ClothesShopMenu[3];
new Menu:g_SpectateMenu;
new Menu:g_WardrobeMenu;
new Menu:g_CarShopMenu;
//------------------------------ [ Меню ] ---------------
new g_ClearAnimTime[MAX_PLAYERS];
new g_SelectedPlayer[MAX_PLAYERS];
new bool: g_VehicleLockIndicator[MAX_VEHICLES];
new g_MinerCheckpointState[MAX_PLAYERS];
new g_LoaderBagCount[MAX_PLAYERS];
new g_JobForeman[MAX_PLAYERS];
new g_PreviousSkin[MAX_PLAYERS];
enum E_AFK_DATA
{
	E_AFK_UPDATE_TICK,
	E_AFK_CHECKED_TICK,
	E_AFK_SECONDS,
	bool: E_AFK_SPAWNED,
	bool: E_AFK_ACTIVE,
}

new g_SlotMachineBet[MAX_PLAYERS];
new g_SlotMachineUser[4];
//new Text:DiceText[3];
//---------------------------------
new g_AfkData[MAX_PLAYERS][E_AFK_DATA];
//----------------------------------------- Зоны-------------------------------
new g_ArmyLvZone,g_ArmySfZone,g_GroveZone,g_BallasZone,g_VagosZone,g_AztecasZone,g_RifaZone;
new g_MarryWitness[MAX_PLAYERS];
new g_MarryWitnessOffer[MAX_PLAYERS];
new g_StonedLevel[MAX_PLAYERS];
new g_MedicCaller = NO_TARGET;
new g_PoliceCaller = NO_TARGET;
new g_MechanicCaller = NO_TARGET;
new g_FbiCaller = NO_TARGET;
new g_TaxiCaller = NO_TARGET;
new g_TiedState[MAX_PLAYERS];
new g_CuffedTime[MAX_PLAYERS];
new g_InterviewOffer[MAX_PLAYERS][3];
new g_InterviewState[MAX_PLAYERS];
new g_SkinSelectFaction[MAX_PLAYERS];
new g_SkinSelectIndex[MAX_PLAYERS];
new g_InviteSkin[MAX_PLAYERS];
new g_RaceStage[MAX_PLAYERS];
new g_RepairOffer[MAX_PLAYERS];
new g_RepairOfferPrice[MAX_PLAYERS];
new g_RefillOffer[MAX_PLAYERS];
new g_RefillOfferPrice[MAX_PLAYERS];
new g_RepairVehicle[MAX_PLAYERS];
new g_HouseOffer[MAX_PLAYERS];
new g_CarOffer[MAX_PLAYERS];
new g_CarOfferPrice[MAX_PLAYERS];
new g_HouseOfferPrice[MAX_PLAYERS];
new bool: g_IsLoggedIn[MAX_PLAYERS];
new bool: g_FactionChatDisabled[MAX_PLAYERS];
new g_AdminHearsAll[MAX_PLAYERS];
new g_CallTime[MAX_PLAYERS];
new g_NewsCallTime[MAX_PLAYERS];
new g_PhonePartner[MAX_PLAYERS];
new g_CallCost[MAX_PLAYERS];
new bool: g_IsVehicleLocked[MAX_VEHICLES];
new bool: g_OocDisabled = true;
new g_RealTimeEnabled = 1;
new g_WorldTime = 15;
new g_LevelExp = 4;
//-----------------------------Дальнобойщики--------------------------------
new g_TruckerCargoType[MAX_PLAYERS];
new g_TruckerCargoWeight[MAX_PLAYERS];
new g_TruckerTrailer[MAX_PLAYERS];
new g_TruckerCargoCost[MAX_PLAYERS];
new g_TruckerCargoIncome[MAX_PLAYERS];
new g_RawMaterials[2];
new g_TaxRate;
new g_MaterialsStorage[15];// 														Материалы на складах
new g_RegisteredPlayerCount;
//new nouncar[9];
new g_FuelTruckVehicles[10],g_ProductVehicles[9],g_LvpdVehicles[19];
new g_GangMaterialsVehicles[5];// 0 Вагос, 1 Грув, 2 Азтек, 3 Рифа, 4 Баллас
new g_SchoolVehicles[11],g_HotdogVehicles[7],g_TaxiVehicles [62],g_MechanicVehicles[13],g_RentVehiclesSfLv[16],g_RentVehiclesLs[6],g_MedicVehicles[11];
new g_LspdVehicles[27],g_TruckerVehicles[9], g_BikerVehicles[17],g_FbiVehicles[14],g_NewsVehicles[6],g_SfpdVehicles[29],g_ArmySfVehicles[32], g_YakuzaVehicles[8],g_RussianMafiaVehicles[12],g_GovernmentVehicles[4], g_LcnVehicles[9], g_ArmyLvVehicles[37], g_ArmyMaterialsVehicles[3], g_GroveVehicles[6], g_BallasVehicles[6], g_AztecasVehicles[6], g_VagosVehicles[5],g_RifaVehicles[6],g_BusVehicles[22];
//----------------------------------Пикапы---------------------------------------
new g_MainPickup[53];
new g_DutyPickup[8];
new g_FittingRoomPickup;
new g_BikerGunPickup[2];
new g_NewsPickup[2],g_MedicsPickup[2],g_ShopPickup[4],g_BincoPickup[2],g_VictimPickup[2],g_GymPickup[4],g_RacePickup[2],g_PaintballPickup[2],g_AmmunationPickup[6],g_RussianMafiaPickup[2],g_DrugsPickup[2],g_LcnPickup[2];
new g_PoliceGunPickup[4],g_YakuzaPickup[2],g_FbiPickup[4];
new g_DrivingSchoolPickup[4],g_LvpdPickup[7],g_SfpdPickup[4],g_LspdPickup[6];
new g_GovernmentPickup[4];
new g_AztecasPickup[2],g_VagosPickup[2],g_BallasPickup[2],g_GrovePickup[2],g_RifaPickup[2],g_RecruitOfficePickup[4];
new g_Area69Pickup[2],g_ArmyGunPickup[2],g_SkinShopPickup[3],g_SkyscraperPickup[3],g_MiscPickup[14];
new g_BusinessWarTimer,g_BikerZone[2];
//---------------------------Bанки----------------------------------------------
new g_MafiaBank[3];//0 LCN " 1 Yakuzza @ 2 Rm
new g_FactionBank[9];//0 fLsnews " 1 fSfnews @ 2 fLvnews /3fBallas /4fVagos /5fGrove /6fAztek /7fRifa /8fKazna
/*****************************************************************************************************************************/
/*new Float:BusCityLV[][] = {
	{2827.7122,1287.5374,10.4960, 2828.5979,1349.7295,10.4851},
	{2828.5979,1349.7295,10.4851, 2830.2490,1453.5867,10.4380},
	{2830.2490,1453.5867,10.4380, 2810.9434,1475.6493,10.4112},
	{2810.9434,1475.6493,10.4112, 2701.4114,1475.5786,13.2682},
	{2701.4114,1475.5786,13.2682, 2565.3254,1475.9387,10.5693},
	{2565.3254,1475.9387,10.5693, 2425.1672,1458.8348,10.3990},
	{2425.1672,1458.8348,10.3990, 2425.0232,1388.2212,10.3990},
	{2425.0232,1388.2212,10.3990, 2402.9827,1375.8306,10.3990}, ////////
	{2402.9827,1375.8306,10.3990, 2328.8313,1375.2654,10.4004},
	{2328.8313,1375.2654,10.4004, 2227.2595,1375.5146,10.5165},
	{2227.2595,1375.5146,10.5165, 2141.0669,1375.8522,10.3990},
	{2141.0669,1375.8522,10.3990, 2069.4941,1412.9413,10.3990}, ////////////
	{2069.4941,1412.9413,10.3990, 2069.3545,1555.6749,10.3985},
	{2069.3545,1555.6749,10.3985, 2074.2522,1691.2032,10.3990},
	{2074.2522,1691.2032,10.3990, 2083.3120,1731.3164,10.3990},
	{2083.3120,1731.3164,10.3990, 2137.4177,1838.8073,10.3990},
	{2137.4177,1838.8073,10.3990, 2149.4041,1949.7141,10.4067},
	{2149.4041,1949.7141,10.4067, 2154.9656,2006.7346,10.3990},
	{2154.9656,2006.7346,10.3990, 2149.2458,2047.8812,10.4067}, ///////////////////
	{2149.2458,2047.8812,10.4067, 2150.0891,2212.5806,10.3990},
	{2150.0891,2212.5806,10.3990, 2198.8176,2333.1411,10.3990},
	{2198.8176,2333.1411,10.3990, 2229.5842,2400.6025,10.3990},
	{2229.5842,2400.6025,10.3990, 2229.9485,2442.6384,10.4123},
	{2229.9485,2442.6384,10.4123, 2083.1667,2455.8521,10.399},
	{2083.1667,2455.8521,10.399, 2040.5520,2455.6323,10.3989}, /////////////
	{2040.5520,2455.6323,10.3989, 2025.2017,2409.2336,10.4048},
	{2025.2017,2409.2336,10.4048, 2010.3225,2395.3706,10.3990},
	{2010.3225,2395.3706,10.3990, 1939.4858,2395.5569,10.3990},
	{1939.4858,2395.5569,10.3990, 1925.0082,2362.3936,10.3990},
	{1925.0082,2362.3936,10.3990, 1924.9097,2314.9290,10.3990},
	{1924.9097,2314.9290,10.3990, 1925.1405,2190.0247,10.4048},
	{1925.1405,2190.0247,10.4048, 1924.7076,2116.0227,10.4982},
	{1924.7076,2116.0227,10.4982, 1924.9579,2054.0154,10.3990}, /////////////
	{1924.9579,2054.0154,10.3990, 1901.8656,2044.4187,10.3990},
	{1901.8656,2044.4187,10.3990, 1841.7213,2055.7852,10.5195},
	{1841.7213,2055.7852,10.5195, 1716.1443,2055.5381,10.4394},
	{1716.1443,2055.5381,10.4394, 1704.8038,2030.0398,10.4049},
	{1704.8038,2030.0398,10.4049, 1705.0792,1965.8193,10.3990},
	{1705.0792,1965.8193,10.3990, 1705.4348,1884.1003,10.3990},
	{1705.4348,1884.1003,10.3990, 1660.3359,1875.4397,10.3990},
	{1660.3359,1875.4397,10.3990, 1644.6434,1817.6515,10.4047},
	{1644.6434,1817.6515,10.4047, 1645.2438,1726.5471,10.3990}, /////////////////
	{1645.2438,1726.5471,10.3990, 1705.5009,1711.1305,10.3990},
	{1705.5009,1711.1305,10.3990, 1727.8558,1663.9143,9.7931},
	{1727.8558,1663.9143,9.7931, 1730.0469,1611.1600,9.5889},
	{1730.0469,1611.1600,9.5889, 1727.0743,1543.9349,10.3989},
	{1727.0743,1543.9349,10.3989, 1712.6594,1454.8257,10.4624},
	{1712.6594,1454.8257,10.4624, 1720.0021,1380.0167,10.2193},
	{1720.0021,1380.0167,10.2193, 1726.6637,1288.2371,10.3990},
	{1726.6637,1288.2371,10.3990, 1756.3873,1271.1761,11.7470},
	{1756.3873,1271.1761,11.7470, 1882.8234,1270.9567,10.3994},
	{1882.8234,1270.9567,10.3994, 2032.3241,1270.8514,10.3990},
	{2032.3241,1270.8514,10.3990, 2040.4423,1155.8553,10.3990}, ///////////////
	{2040.4423,1155.8553,10.3990, 2045.7813,1094.8022,10.3990},
	{2045.7813,1094.8022,10.3990, 2051.9490,980.1622,10.3478},
	{2051.9490,980.1622,10.3478, 2103.6660,970.9399,10.3455},
	{2103.6660,970.9399,10.3990, 2145.1384,925.0372,10.3989},
	{2145.1384,925.0372,10.3989, 2144.9375,721.4338,10.4355},
	{2144.9375,721.4338,10.4355, 2179.9919,710.7172,10.3990},
	{2179.9919,710.7172,10.3990, 2274.3362,711.1173,10.3990},
	{2274.3362,711.1173,10.3990, 2376.8376,710.9398,10.3990},
	{2376.8376,710.9398,10.3990, 2417.7654,710.7748,10.4140},
	{2417.7654,710.7748,10.4140, 2430.0789,737.1588,10.3990},
	{2430.0789,737.1588,10.3990, 2463.8088,770.4927,10.3990},
	{2463.8088,770.4927,10.3990, 2533.7329,770.6903,10.4068}, //////////////////
	{2533.7329,770.6903,10.4068, 2549.5715,813.9160,11.1068},
	{2549.5715,813.9160,11.1068, 2549.5967,941.5245,10.4065},
	{2549.5967,941.5245,10.4065, 2549.2029,1001.5764,10.3978},
	{2549.2029,1001.5764,10.3978, 2573.9358,1010.4851,10.4699},
	{2573.9358,1010.4851,10.4699, 2609.8220,1048.8676,10.3990},
	{2609.8220,1048.8676,10.3990, 2610.5010,1122.4563,10.3990},
	{2610.5010,1122.4563,10.3990, 2609.2266,1239.9553,10.3990}, ////////////////////////
	{2609.2266,1239.9553,10.3990, 2629.4099,1298.8424,10.3990},
	{2629.4099,1298.8424,10.3990, 2673.0471,1311.2069,11.5071},
	{2673.0471,1311.2069,11.5071, 2792.4287,1310.6711,10.4771},
	{2792.4287,1310.6711,10.4771, 2785.6804,1275.5779,10.4771},
	{2785.6804,1275.5779,10.4771, 2764.9609,1234.9835,10.4771},
	{2764.9609,1234.9835,10.4771, 2800.6440,1230.2970,10.4977},
	{2800.6440,1230.2970,10.4977, 2827.7122,1287.5374,10.4960},
	{2827.7122,1287.5374,10.4960, 0.0, 0.0, 0.0}
};*/



/*new Float:BusLS[][] = {
	{1808.7693,-1889.6619,13.5441, 1824.0190,-1874.4978,13.4840},
	{1824.0190,-1874.4978,13.4840, 1824.0060,-1773.2596,13.5162},
	{1824.0060,-1773.2596,13.5162, 1824.0614,-1635.0193,13.5162},
	{1824.0614,-1635.0193,13.5162, 1844.6427,-1520.9193,13.5105},
	{1844.6427,-1520.9193,13.5105, 1853.1488,-1389.1710,13.5240},
	{1853.1488,-1389.1710,13.5240, 1852.5815,-1201.0886,22.2652},
	{1852.5815,-1201.0886,22.2652, 0.0,0.0,0.0},
	{1828.0586,-1178.4015,23.7647, 1743.3359,-1159.2402,23.7648},
	{1743.3359,-1159.2402,23.7648, 1657.0310,-1158.5968,23.9014},
	{1657.0310,-1158.5968,23.9014, 1557.1129,-1158.6820,24.0388}, /////////////////
	{1557.1129,-1158.6820,24.0388, 1437.4683,-1158.1476,23.7897},
	{1437.4683,-1158.1476,23.7897, 1376.5890,-1138.8882,23.7887},
	{1376.5890,-1138.8882,23.7887, 1360.5190,-1121.9950,23.8286},
	{1360.5190,-1121.9950,23.8286, 1378.7158,-965.2871,33.8278},
	{1378.7158,-965.2871,33.8278, 1395.1383,-950.7330,34.7365},
	{1395.1383,-950.7330,34.7365, 1482.0538,-975.8360,36.9147},
	{1482.0538,-975.8360,36.9147, 1588.9043,-991.8221,47.5224},
	{1588.9043,-991.8221,47.5224, 1690.7782,-925.4719,52.2945},
	{1690.7782,-925.4719,52.2945, 1710.1456,-811.7196,56.6823},
	{1710.1456,-811.7196,56.6823, 1715.7312,-658.3969,42.8951},
	{1715.7312,-658.3969,42.8951, 1703.9282,-455.4938,33.5071},
	{1703.9282,-455.4938,33.5071, 1677.1586,-251.9822,43.3416},
	{1677.1586,-251.9822,43.3416, 1654.6398,-33.1713,36.6220},
	{1654.6398,-33.1713,36.6220, 1626.1002,136.1207,36.2453},
	{1626.1002,136.1207,36.2453, 1702.3450,390.6835,30.3718},
	{1702.3450,390.6835,30.3718, 1778.0345,612.6203,21.4697},
	{1778.0345,612.6203,21.4697, 1806.4822,812.1041,11.0276},
	{1806.4822,812.1041,11.0276, 1767.3173,852.2102,10.4838},
	{1767.3173,852.2102,10.4838, 1619.8535,852.7777,6.8647},
	{1619.8535,852.7777,6.8647, 1423.8711,863.6336,6.9534},
	{1423.8711,863.6336,6.9534, 1259.5035,935.0343,14.0343},
	{1259.5035,935.0343,14.0343, 1108.6045,837.5462,10.8190},
	{1108.6045,837.5462,10.8190, 951.2515,750.0100,10.8096},
	{951.2515,750.0100,10.8096, 780.5138,689.3925,11.4581},
	{780.5138,689.3925,11.4581, 559.9733,696.3895,3.4388},
	{559.9733,696.3895,3.4388, 367.5167,783.2415,6.5434},
	{367.5167,783.2415,6.5434, 272.1324,877.9490,21.3849},
	{272.1324,877.9490,21.3849, 235.9642,956.7602,28.0319},
	{235.9642,956.7602,28.0319, 244.9654,975.6467,28.3250},
	{244.9654,975.6467,28.3250, 397.9491,1016.9831,28.5701},
	{397.9491,1016.9831,28.5701, 564.1965,1060.3011,28.5695},
	{564.1965,1060.3011,28.5695, 718.3242,1101.9430,28.5811},
	{718.3242,1101.9430,28.5811, 802.7499,1132.6182,28.5613},
	{802.7499,1132.6182,28.5613, 832.3854,1119.7511,29.9747},
	{832.3854,1119.7511,29.9747, 914.5725,941.4826,13.3511},
	{914.5725,941.4826,13.3511, 832.3351,854.2448,12.4807},
	{832.3351,854.2448,12.4807, 890.7936,891.7736,13.4848}, //////////////////
	{890.7936,891.7736,13.4848, 887.9802,1028.9658,16.6697},
	{887.9802,1028.9658,16.6697, 827.2870,1127.1987,30.0681},
	{827.2870,1127.1987,30.0681, 797.9722,1136.6748,28.4726},
	{797.9722,1136.6748,28.4726, 622.5432,1083.0826,28.4664},
	{622.5432,1083.0826,28.4664, 430.2862,1031.9989,28.4727},
	{430.2862,1031.9989,28.4727, 239.7596,980.1387,28.3301},
	{239.7596,980.1387,28.3301, 229.4479,955.5310,28.0652},
	{229.4479,955.5310,28.0652, 299.3630,797.7305,14.8966},
	{299.3630,797.7305,14.8966, 426.2678,601.2230,19.0801},
	{426.2678,601.2230,19.0801, 512.9183,478.3800,19.0631},
	{512.9183,478.3800,19.0631, 615.2172,326.4894,19.7042},
	{615.2172,326.4894,19.7042, 605.2267,308.3843,19.6450},
	{605.2267,308.3843,19.6450, 522.1287,247.3229,14.6816},
	{522.1287,247.3229,14.6816, 511.1678,212.9783,14.1755},
	{511.1678,212.9783,14.1755, 524.8848,55.7221,20.7846},
	{524.8848,55.7221,20.7846, 525.1271,-117.4125,37.5993},
	{525.1271,-117.4125,37.5993, 543.7299,-144.9373,37.3545},
	{543.7299,-144.9373,37.3545, 742.2243,-164.6572,19.2261},
	{742.2243,-164.6572,19.2261, 937.1564,-180.5933,11.0567},
	{937.1564,-180.5933,11.0567, 1089.0780,-190.0154,40.2116},
	{1089.0780,-190.0154,40.2116, 1187.1486,-185.4979,39.7762},
	{1187.1486,-185.4979,39.7762, 1251.4387,-354.2089,4.3749},
	{1251.4387,-354.2089,4.3749, 1228.0728,-559.8834,42.2943},
	{1228.0728,-559.8834,42.2943, 1154.3828,-773.3051,58.0512},
	{1154.3828,-773.3051,58.0512, 1156.1265,-925.4431,43.0940},
	{1156.1265,-925.4431,43.0940, 1180.6953,-953.1128,42.7677},
	{1180.6953,-953.1128,42.7677, 1268.9562,-936.8261,42.3414},
	{1268.9562,-936.8261,42.3414, 1347.3760,-943.0712,34.9112},
	{1347.3760,-943.0712,34.9112, 1359.3085,-961.2700,33.8680},
	{1359.3085,-961.2700,33.8680, 1340.5586,-1122.0743,23.8279},
	{1340.5586,-1122.0743,23.8279, 1358.0342,-1143.0795,23.8027},
	{1358.0342,-1143.0795,23.8027, 1436.1731,-1162.8156,23.7961},
	{1436.1731,-1162.8156,23.7961, 1498.9742,-1163.6650,24.0570},
	{1498.9742,-1163.6650,24.0570, 1656.2780,-1163.5833,23.9116},
	{1656.2780,-1163.5833,23.9116, 1728.9275,-1163.5092,23.7771}, ///////////
	{1728.9275,-1163.5092,23.7771, 1828.8960,-1183.5767,23.7642},
	{1828.8960,-1183.5767,23.7642, 1845.8003,-1200.4696,22.3763},
	{1845.8003,-1200.4696,22.3763, 1846.0093,-1298.4708,13.5051},
	{1846.0093,-1298.4708,13.5051, 1846.3126,-1443.3279,13.5332},
	{1846.3126,-1443.3279,13.5332, 1819.3213,-1590.4891,13.4889},
	{1819.3213,-1590.4891,13.4889, 1819.3759,-1711.7463,13.5161},
	{1819.3759,-1711.7463,13.5161, 1819.2158,-1848.1592,13.5477},
	{1819.2158,-1848.1592,13.5477, 1811.9922,-1888.8358,13.5436},
	{1811.9922,-1888.8358,13.5436, 1788.8031,-1905.1083,13.5291},
	{1788.8031,-1905.1083,13.5291, 0.0, 0.0, 0.0}
};*/




enum E_PLAYER_TEMP
{
	E_TEMP_SESSION_TIME,
	E_TEMP_TAX,
	E_TEMP_LAST_IP[30],
	E_TEMP_REGISTER_DATE[30],
	E_TEMP_REGISTER_IP[30],
	E_TEMP_EMAIL[30],
	E_TEMP_LAST_ONLINE[30],
	E_TEMP_PASS_FACTION,
	bool: E_TEMP_ACCOUNT_EXISTS
}
new g_PlayerTemp[MAX_PLAYERS][E_PLAYER_TEMP];
//----------------------------- БИЗНЕСЫ -------------------------------------
enum E_BUSINESS_DATA
{
	E_BUSINESS_OWNED,
	E_BUSINESS_OWNER[64],
	E_BUSINESS_NAME[50],
	E_BUSINESS_EXTORTION[MAX_PLAYER_NAME],
	Float:E_BUSINESS_ENTRANCE_X,
	Float:E_BUSINESS_ENTRANCE_Y,
	Float:E_BUSINESS_ENTRANCE_Z,
	Float:E_BUSINESS_EXIT_X,
	Float:E_BUSINESS_EXIT_Y,
	Float:E_BUSINESS_EXIT_Z,
	Float:E_BUSINESS_ANGLE,
	E_BUSINESS_PRICE,
	E_BUSINESS_ENTRANCE_COST,
	E_BUSINESS_BALANCE,
	E_BUSINESS_LOCKED,
	E_BUSINESS_INTERIOR,
	E_BUSINESS_PRODUCTS,
	E_BUSINESS_CLIENTS,
	E_BUSINESS_PRODUCT_PRICE,
	E_BUSINESS_LABEL,
	E_BUSINESS_INCOME,
	E_BUSINESS_GOODS_PRICE,
	Float:E_BUSINESS_BAR_X,
	Float:E_BUSINESS_BAR_Y,
	Float:E_BUSINESS_BAR_Z,
	E_BUSINESS_MAFIA,
	E_BUSINESS_UNDER_ATTACK,
	E_BUSINESS_WORLD,
	E_BUSINESS_CLOSED_HOURS,
	E_BUSINESS_ELECTRICITY,
	E_BUSINESS_LICENSE,
	E_BUSINESS_ORDER_COST,
	E_BUSINESS_ORDER_PAID,
	E_BUSINESS_OWNER_ONLINE
};
new g_BusinessInfo[BUSINESS_COUNT][E_BUSINESS_DATA];

//----------------------------- ЗАПРАВКИ -------------------------------------
enum E_FUEL_STATION_DATA
{
	E_FUEL_OWNED,
	E_FUEL_OWNER[64],
	E_FUEL_NAME[128],
	Float:E_FUEL_ENTRANCE_X,
	Float:E_FUEL_ENTRANCE_Y,
	Float:E_FUEL_ENTRANCE_Z,
	E_FUEL_LEVEL_NEEDED,
	E_FUEL_PRICE,
	E_FUEL_ENTRANCE_COST,
	E_FUEL_BALANCE,
	E_FUEL_INCOME,
	E_FUEL_LOCKED,
	E_FUEL_MAP_ICON,
	E_FUEL_STOCK,
	E_FUEL_MAFIA,
	E_FUEL_LITER_PRICE,
	E_FUEL_LABEL,
	E_FUEL_CLOSED_HOURS,
	E_FUEL_ELECTRICITY,
	E_FUEL_ORDER_COST,
	E_FUEL_ORDER_PAID,
	E_FUEL_LICENSE,
	E_FUEL_OWNER_ONLINE
};
new g_FuelStationInfo[FUEL_STATION_COUNT][E_FUEL_STATION_DATA];
//----------------------------- МАСТЕРСКИЕ -------------------------------------
enum E_WORKSHOP_DATA
{
	E_WORKSHOP_OWNED,
	E_WORKSHOP_OWNER[64],
	E_WORKSHOP_NAME[128],
	Float:E_WORKSHOP_ENTRANCE_X,
	Float:E_WORKSHOP_ENTRANCE_Y,
	Float:E_WORKSHOP_ENTRANCE_Z,
	Float:E_WORKSHOP_EXIT_X,
	Float:E_WORKSHOP_EXIT_Y,
	Float:E_WORKSHOP_EXIT_Z,
	E_WORKSHOP_PRICE,
	E_WORKSHOP_WORLD,
	E_WORKSHOP_LOCKED,
	E_WORKSHOP_CLIENTS,
	E_WORKSHOP_TUNING_PRICE,
	E_WORKSHOP_RENT,
	E_WORKSHOP_BALANCE,
	E_WORKSHOP_LABEL,
	E_WORKSHOP_OWNER_ONLINE,
	E_WORKSHOP_MAFIA,
};

new g_WorkshopInfo[3][E_WORKSHOP_DATA];
//----------------------------- АККАУНТ ----------------------------------------
enum E_PLAYER_DATA
{
	E_PLAYER_NAME[MAX_PLAYER_NAME],
	E_PLAYER_LEVEL,
	E_PLAYER_ADMIN_LEVEL,
	E_PLAYER_MOBILE_NUMBER,
	E_PLAYER_JAIL_PLACE,
	E_PLAYER_HOUSE_REFUND,
	bool:E_PLAYER_IP_CHECK,
	bool:E_PLAYER_EMAIL_VERIFIED,
	E_PLAYER_LOGIN_NOTICE,
	bool:E_PLAYER_CUFFED,
	Float: E_PLAYER_HEALTH,
	E_PLAYER_CAR[2],
	E_PLAYER_CAR_FUEL,
	E_PLAYER_CAR_CONDITION,
	E_PLAYER_VIP,
	E_PLAYER_DONATE_BALANCE,
	bool:E_PLAYER_REGISTERED,
	E_PLAYER_MATERIALS,
	E_PLAYER_SEX,
	E_PLAYER_ARRESTS,
	bool:E_PLAYER_MUTED,
	E_PLAYER_CRIMES,
	E_PLAYER_EXP,
	E_PLAYER_CASH,
	E_PLAYER_KILLS,
	E_PLAYER_DEATHS,
	E_PLAYER_WANTED_DEATHS,
	E_PLAYER_PAYCHECK,
	E_PLAYER_JOB_SALARY,
	E_PLAYER_JAILED,
	E_PLAYER_REGISTER_NUMBER,
	E_PLAYER_JAIL_TIME,
	E_PLAYER_DRUGS,
	E_PLAYER_LEADER,
	E_PLAYER_FACTION,
	E_PLAYER_RANK,
	E_PLAYER_SKIN[3],
	E_PLAYER_JOB,
	E_PLAYER_UNIFORM_SKIN,
	E_PLAYER_PHONE_NUMBER,
	bool:E_PLAYER_PHONE_BOOK,
	bool:E_PLAYER_DIRECTORY,
	bool:E_PLAYER_DRIVE_LICENSE,
	bool:E_PLAYER_FLY_LICENSE,
	bool:E_PLAYER_BOAT_LICENSE,
	bool:E_PLAYER_GUN_LICENSE,
	bool:E_PLAYER_BUSINESS_LICENSE,
	E_PLAYER_HOUSE,
	E_PLAYER_BUSINESS,
	E_PLAYER_WORKSHOP,
	E_PLAYER_LAWFULNESS,
	E_PLAYER_DRUG_ADDICTION,
	E_PLAYER_GUN_SKILL[6], // Скиллы оружия
	bool:E_PLAYER_TUTORIAL,
	E_PLAYER_WARNS,
	bool:E_PLAYER_WARN_EXPIRES,
	E_PLAYER_WARN_EXPIRE_TIME,
	E_PLAYER_MARRIED,
	E_PLAYER_MUTE_TIME,
	E_PLAYER_BANK,
	E_PLAYER_DONATE_TOTAL,
	E_PLAYER_LAST_DONATE,
	E_PLAYER_PHONE_BALANCE,
	E_PLAYER_WANTED_LEVEL,
	E_PLAYER_FIGHT_SKILL[3],
	E_PLAYER_CAR_TUNING[15],
	E_PLAYER_LOCKPICKS,
	E_PLAYER_ROB_COOLDOWN,
	E_PLAYER_TRUCKER_LEVEL,//Дальнобой
	E_PLAYER_TRUCKER_EXP,//Дальнобой
	E_PLAYER_VOTE_COOLDOWN,
	E_PLAYER_FIGHT_STYLE,
	E_PLAYER_TAXI_LEVEL,
	E_PLAYER_TAXI_EXP,
	E_PLAYER_HUNGER,
	E_PLAYER_CAR_DAMAGE[4],
	E_PLAYER_HOTEL_ROOM,
	E_PLAYER_RANK_POINTS,
	E_PLAYER_HIJACK_COOLDOWN,
	E_PLAYER_FACTION_TIME,
	bool:E_PLAYER_IN_HOSPITAL,
	E_PLAYER_CARS_STOLEN,
	bool:E_PLAYER_SPAWN_AT_HOUSE,
	E_PLAYER_REPRIMANDS,
	E_PLAYER_GAME_TIME
};
new g_PlayerInfo[MAX_PLAYERS][E_PLAYER_DATA];

//----------------------------- ДОМ ------------------------------------------
enum E_HOUSE_DATA
{
	Float:E_HOUSE_ENTRANCE[3],
	Float:E_HOUSE_EXIT[3],
	Float:E_HOUSE_CAR_POS[4],
	E_HOUSE_OWNER[MAX_PLAYER_NAME],
	E_HOUSE_PRICE,
	E_HOUSE_HEAL_UPGRADE,
	E_HOUSE_INTERIOR,
	E_HOUSE_LOCKED,
	E_HOUSE_OWNED,
	E_HOUSE_ACCOUNT,
	E_HOUSE_CLASS,
	E_HOUSE_OWNER_ONLINE,
	E_HOUSE_DRUGS,
	E_HOUSE_ROBBED,
	E_HOUSE_PICKUP,
	E_HOUSE_MAP_ICON,
	E_HOUSE_SAFE,
	E_HOUSE_CAR,
	E_HOUSE_OWNER_ID,
	E_HOUSE_GUN[5],
	E_HOUSE_GUN_AMMO[5],
};

new g_HouseInfo[667][E_HOUSE_DATA];
new Iterator:HouseCar<sizeof(g_HouseInfo)>; // дома, у которых сейчас есть машина: SetHouseCar

enum E_CRIME_DATA
{
	E_CRIME_VICTIM[32],
	E_CRIME_REASON[100],
};
new g_PlayerCrime[MAX_PLAYERS][E_CRIME_DATA];

new Menu:g_BuyClothesMenu;
new g_ShopSkinIndex[MAX_PLAYERS];//Переменная для смены скинa
new g_StarterSkinIndex[MAX_PLAYERS];//Переменная для смены скинa
new const g_RulesFullText[] = "\
	{37C2F0}1. Игровой процесс\n\
	{F20C32}Запрещено:\n\
	{FFFFFF}Использование любых программ скриптов читов и т.п. дающие нечестное преимущество в игре.\n\
	Использование багов (Ошибок, Неисправностей мода).\n\
	Использовать ESC в целях ухода от погони/смерти.\n\
	Убивать игроков на спавне (Место возрождения, базы организаций).\n\
	Убивать игроков при помощи транспорта (Давить, Стрелять с водительского места).\n\
	Убийство/нанесение физического вреда игрокам без причины (ДМ - Death Match).\n\
	Злоупотребление игровыми возможностями для создания неудобств игрокам.\n\n\
	{37C2F0}2. Ник в игре\n\
	{FFFFFF}Ник должен состоять из Имени_Фамилии с заглавных букв.\n\
	Запрещено использовать чужие (уже кем-то занятые ники).\n\
	Запрещено использовать ники, содержащие оскорбительные и/или нецензурные слова.\n\n\
	{37C2F0}3. Чат\n\
	{F20C32}Запрещено:\n\
	{FFFFFF}Ругательство, оскорбления или нецензурная речь.\n\
	Угрозы игрокам (Не относящиеся к игровому процессу).\n\
	Писать сообщения в верхнем регистре (Caps Lock).\n\
	Писать в чат объявлений сообщения не относящихся к Role Play.\n\
	Использование OOC информации в IC (Mеtagаming).\n\
	Писать одно и тоже сообщение слишком часто.\n\
	Обсуждать, критиковать действия администрации.\n\
	Реклама сторонних ресурсов.\n\n";
new const g_RulesShortText[] = "\
	{37C2F0}4. Администрация сервера\n\
	{FFFFFF}Запрещено препятствовать администрации в работе.\n\
	Необходимо сообщать администрации о каких либо нарушениях из данных правил (/menu  > Report).\n\
	Администрация самостоятельно выбирает штрафные санкции для каждого из случаев.\n\
	Решение администрации является окончательным и не подлежит обсуждению.\n\
	Штрафные санкции могут применяться как непосредственно после нарушения, так и через некоторое время.\n\
	Незнание правил не освобождает вас от ответственности!\n\n\
	{37C2F0}5. Внутриигровая торговля.\n\
	{FFFFFF}Запрещены любые денежные махинации.\n\
	Запрещена продажа / покупка чего либо, за реальные деньги.\n\
	Запрещен обмен внеигровых предметов в любой форме, на игровые.\n\
	Запрещен обмен чего либо между игровыми серверами.\n\
	Запрещена продажа / передача аккаунтов.";
new g_BusinessWarTime;
new g_BusinessWarAttacker;
new g_CaptureFactions[] = { 12,13,15,17,18};
enum E_GANGZONE_DATA
{
	E_GANGZONE_ID,
	Float:E_GANGZONE_COORDS[4],
	E_GANGZONE_OWNER,
	E_GANGZONE_ATTACKER,
}
new g_GangZoneInfo[86][E_GANGZONE_DATA];

// ----- состояние игрока -----  сбрасывается при входе и выходе
new
	bool:g_AdminAccess[MAX_PLAYERS],
	bool:g_AnimActive[MAX_PLAYERS],
	bool:g_AntiDmButton[MAX_PLAYERS],
	g_ArmyMaterialsLoading[MAX_PLAYERS],
	bool:g_ArmyUniform[MAX_PLAYERS],
	bool:g_BallotTaken[MAX_PLAYERS],
	bool:g_BoxTraining[MAX_PLAYERS],
	g_BusEarnings[MAX_PLAYERS],
	g_BusJobState[MAX_PLAYERS],
	bool:g_BusinessEntered[MAX_PLAYERS],
	bool:g_BuyingClothes[MAX_PLAYERS],
	g_CallState[MAX_PLAYERS],
	g_CalledService[MAX_PLAYERS],
	bool:g_CarryingOre[MAX_PLAYERS],
	bool:g_CheckpointActive[MAX_PLAYERS],
	bool:g_ClothesMenuOpen[MAX_PLAYERS],
	g_CommandFloodDelay[MAX_PLAYERS],
	bool:g_Tazed[MAX_PLAYERS],
	bool:g_DiceBetDone[MAX_PLAYERS],
	bool:g_DiceOpen[MAX_PLAYERS],
	bool:g_DrugWithdrawal[MAX_PLAYERS],
	bool:g_DeathHandled[MAX_PLAYERS],
	bool:g_FightRegistered[MAX_PLAYERS],
	g_FloodDelay[MAX_PLAYERS],
	bool:g_FuelContract[MAX_PLAYERS],
	bool:g_Gagged[MAX_PLAYERS],
	g_GunTakeDelay[MAX_PLAYERS],
	g_HelicopterMissionStage[MAX_PLAYERS],
	bool:g_HijackMission[MAX_PLAYERS],
	bool:g_HospitalQueue[MAX_PLAYERS],
	bool:g_HasHotdogContract[MAX_PLAYERS],
	bool:g_HotdogDuty[MAX_PLAYERS],
	g_HousePickupDelay[MAX_PLAYERS],
	bool:g_InTuning[MAX_PLAYERS],
	bool:g_InviteSpawn[MAX_PLAYERS],
	bool:g_Jerrycan[MAX_PLAYERS],
	g_JobCheckpoint[MAX_PLAYERS],
	bool:g_KeepCheckpoint[MAX_PLAYERS],
	bool:g_KickboxTraining[MAX_PLAYERS],
	bool:g_KongfuTraining[MAX_PLAYERS],
	bool:g_LessonCar[MAX_PLAYERS],
	bool:g_LoaderJob[MAX_PLAYERS],
	bool:g_MapPointSet[MAX_PLAYERS],
	bool:g_MinerJob[MAX_PLAYERS],
	bool:g_MiningStarted[MAX_PLAYERS],
	g_OfferType[MAX_PLAYERS],
	bool:g_OnDuty[MAX_PLAYERS],
	bool:g_OnPatrol[MAX_PLAYERS],
	bool:g_PatrolAccepted[MAX_PLAYERS],
	g_PickupCheckpoint[MAX_PLAYERS],
	g_PickupDelay[MAX_PLAYERS],
	bool:g_MinerPointActive[MAX_PLAYERS],
	g_RentedVehicle[MAX_PLAYERS],
	g_ReportFloodDelay[MAX_PLAYERS],
	bool:g_Seatbelt[MAX_PLAYERS],
	bool:g_SlotBetDone[MAX_PLAYERS],
	bool:g_SlotMachineOpen[MAX_PLAYERS],
	bool:g_SprayCan[MAX_PLAYERS],
	bool:g_TakingLesson[MAX_PLAYERS],
	bool:g_TrainingStarted[MAX_PLAYERS],
	g_TransportDuty[MAX_PLAYERS],
	g_TuningShop[MAX_PLAYERS],
	bool:g_UniformOn[MAX_PLAYERS],
	bool:g_CarryingMaterials[MAX_PLAYERS];

stock ResetPlayerState(playerid)
{
	Dialog_Close(playerid, "", false); // mdialog keeps its "dialog is open" flag after a disconnect
	g_AdminAccess[playerid] = false;
	g_AnimActive[playerid] = false;
	g_AntiDmButton[playerid] = false;
	g_ArmyMaterialsLoading[playerid] = 0;
	g_ArmyUniform[playerid] = false;
	g_BallotTaken[playerid] = false;
	g_BoxTraining[playerid] = false;
	g_BusEarnings[playerid] = 0;
	g_BusJobState[playerid] = 0;
	g_BusinessEntered[playerid] = false;
	g_BuyingClothes[playerid] = false;
	g_CallState[playerid] = 0;
	g_CalledService[playerid] = 0;
	g_CarryingOre[playerid] = false;
	g_CheckpointActive[playerid] = false;
	g_ClothesMenuOpen[playerid] = false;
	g_CommandFloodDelay[playerid] = 0;
	g_Tazed[playerid] = false;
	g_DiceBetDone[playerid] = false;
	g_DiceOpen[playerid] = false;
	g_DrugWithdrawal[playerid] = false;
	g_DeathHandled[playerid] = false;
	g_FightRegistered[playerid] = false;
	g_FloodDelay[playerid] = 0;
	g_FuelContract[playerid] = false;
	g_Gagged[playerid] = false;
	g_GunTakeDelay[playerid] = 0;
	g_HelicopterMissionStage[playerid] = 0;
	g_HijackMission[playerid] = false;
	g_HospitalQueue[playerid] = false;
	g_HasHotdogContract[playerid] = false;
	g_HotdogDuty[playerid] = false;
	g_HousePickupDelay[playerid] = 0;
	Iter_Remove(RacePlayer, playerid);
	g_InTuning[playerid] = false;
	g_InviteSpawn[playerid] = false;
	g_Jerrycan[playerid] = false;
	g_JobCheckpoint[playerid] = 0;
	g_KeepCheckpoint[playerid] = false;
	g_KickboxTraining[playerid] = false;
	g_KongfuTraining[playerid] = false;
	g_LessonCar[playerid] = false;
	g_LoaderJob[playerid] = false;
	g_MapPointSet[playerid] = false;
	g_MinerJob[playerid] = false;
	g_MiningStarted[playerid] = false;
	g_OfferType[playerid] = 0;
	g_OnDuty[playerid] = false;
	g_OnPatrol[playerid] = false;
	g_PatrolAccepted[playerid] = false;
	g_PickupCheckpoint[playerid] = 0;
	g_PickupDelay[playerid] = 0;
	g_MinerPointActive[playerid] = false;
	g_RentedVehicle[playerid] = 0;
	g_ReportFloodDelay[playerid] = 0;
	g_Seatbelt[playerid] = false;
	g_SlotBetDone[playerid] = false;
	g_SlotMachineOpen[playerid] = false;
	g_SprayCan[playerid] = false;
	g_TakingLesson[playerid] = false;
	g_TrainingStarted[playerid] = false;
	g_TransportDuty[playerid] = 0;
	g_TuningShop[playerid] = 0;
	g_UniformOn[playerid] = false;
	g_CarryingMaterials[playerid] = false;
	return 1;
}
