-- Renames all columns and server_data keys to English snake_case.
-- Apply ONCE to a database created before this change (after 005 and 006), with the server stopped and a backup made.
-- A new database does not need 005, 006 and 007: 001-004 already contain the new names.

-- lockpicks were saved to `Keys` but loaded from `pKeys`: keep the larger value in one column
UPDATE `accounts` SET `pKeys` = GREATEST(`pKeys`, `Keys`);
ALTER TABLE `accounts` DROP COLUMN `Keys`;
-- the advert text column was filled with a number by mistake
UPDATE `accounts` SET `Ad` = '' WHERE `Ad` = '0';

ALTER TABLE `accounts`
  CHANGE COLUMN `Ad` `advert` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `AdminLevel` `admin_level` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `AK47` `skill_ak47` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Bamper1` `tuning_front_bumper` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Bamper2` `tuning_rear_bumper` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Bank` `bank` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `BanStatus` `ban_status` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `BanTime` `ban_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `BizLic` `business_license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Bizz` `business` int NOT NULL DEFAULT -1,
  CHANGE COLUMN `BoatLic` `boat_license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Bolnica` `in_hospital` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `BoxSkill` `skill_box` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Car` `car` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Char` `skin` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Char2` `second_skin` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `COLOR1` `car_color1` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `COLOR2` `car_color2` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Crimes` `crimes` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Deaths` `deaths` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Desert` `skill_deagle` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Donatemoney` `donate_balance` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `DonateRank` `vip` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Donateschet` `donate_total` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `doors` `car_doors` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `DpExp` `trucker_exp` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `DpLvl` `trucker_level` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Drugs` `drugs` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `E-mail` `email` varchar(64) NOT NULL DEFAULT '',
  CHANGE COLUMN `EM_Proverka` `email_verified` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `EXHAUST` `tuning_exhaust` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `FlyLic` `fly_license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Fuelcar` `car_fuel` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `GameTime` `game_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Gidravlika` `tuning_hydraulics` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `GunLic` `gun_license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Hijack` `hijack_cooldown` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `HOOD` `tuning_hood` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `House` `house` int NOT NULL DEFAULT -1,
  CHANGE COLUMN `Housecash` `house_refund` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `HP` `health` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `InFrac` `faction_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Jailed` `jailed` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `JailTime` `jail_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Job` `job` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Key` `password_hash` varchar(64) NOT NULL DEFAULT '',
  CHANGE COLUMN `Keyip` `pin_hash` varchar(64) NOT NULL DEFAULT '',
  CHANGE COLUMN `AdminKey` `admin_hash` varchar(64) NOT NULL DEFAULT '',
  CHANGE COLUMN `KickboxSkill` `skill_kickbox` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Kills` `kills` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Kolesa` `tuning_wheels` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Komnata` `hotel_room` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `KongfuSkill` `skill_kongfu` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `LAMPS` `tuning_lamps` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Leader` `leader` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Level` `level` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `lights` `car_lights` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `M4` `skill_m4` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Married` `married` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `MarriedTo` `married_to` varchar(128) NOT NULL DEFAULT '',
  CHANGE COLUMN `Mats` `materials` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Member` `faction` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Mobile` `phone_balance` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Model` `uniform_skin` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Money` `cash` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Muted` `muted` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `MuteTime` `mute_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `NarcoZavisimost` `drug_addiction` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Nitro` `tuning_nitro` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Numbercar` `car_number` varchar(30) NOT NULL DEFAULT '',
  CHANGE COLUMN `Ochko` `rank_points` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `OldNick` `old_name` varchar(24) NOT NULL DEFAULT '',
  CHANGE COLUMN `Online` `last_online` varchar(40) NOT NULL DEFAULT '',
  CHANGE COLUMN `panels` `car_panels` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pArrested` `arrests` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pAvtomas` `workshop` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pbUgon` `cars_stolen` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pDataReg` `register_date` varchar(40) NOT NULL DEFAULT '',
  CHANGE COLUMN `pDirectory` `directory` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pDryg` `referrer` varchar(24) NOT NULL DEFAULT '',
  CHANGE COLUMN `pFstyle` `fight_style` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pGolos` `vote_cooldown` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `PhoneNr` `phone_number` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pIp` `last_ip` varchar(16) NOT NULL DEFAULT '',
  CHANGE COLUMN `pIpReg` `register_ip` varchar(16) NOT NULL DEFAULT '',
  CHANGE COLUMN `pJobZp` `job_salary` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pKeys` `lockpicks` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pLastDonate` `last_donate` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `PlayerBan` `banned_by` varchar(24) NOT NULL DEFAULT '',
  CHANGE COLUMN `pMestoJail` `jail_place` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pNomerMobile` `mobile_number` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pNumbergame` `register_number` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pPhoneBook` `phone_book` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pPolka` `active_skin` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pRobbing` `rob_cooldown` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Proverkaip` `ip_check` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Proz` `car_condition` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pSaveCuff` `cuffed` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pSDPistol` `skill_silenced` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pShotGun` `skill_shotgun` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pSpawnCH` `spawn_at_house` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pTaxiExp` `taxi_exp` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pTaxiSkill` `taxi_level` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pVigovor` `reprimands` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pVIP` `vip_unused` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `pWantedDeaths` `wanted_deaths` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Rank` `faction_rank` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Reason` `ban_reason` varchar(128) NOT NULL DEFAULT '',
  CHANGE COLUMN `Registered` `registered` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Respect` `exp` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `ROOF` `tuning_roof` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Sex` `sex` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `SIDESKIRT` `tuning_side_skirt` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Sitost` `hunger` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot1` `slot1` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot2` `slot2` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot3` `slot3` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot4` `slot4` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot5` `slot5` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slot6` `slot6` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slotammo2` `slot_ammo2` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slotammo3` `slot_ammo3` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slotammo4` `slot_ammo4` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slotammo5` `slot_ammo5` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Slotammo6` `slot_ammo6` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Smg` `skill_smg` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Spoiler` `tuning_spoiler` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Text` `login_notice` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `tires` `car_tires` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Tutorial` `tutorial` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `UnBanTime` `unban_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `unWarns` `warn_expires` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `unWarnstime` `warn_expire_time` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `VENT_LEFT` `tuning_vent_left` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `VENT_RIGHT` `tuning_vent_right` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `VodPrava` `drive_license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Warnings` `warns` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Zakonop` `lawfulness` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `Zvezdi` `wanted_level` int NOT NULL DEFAULT 0;

ALTER TABLE `houses`
  CHANGE COLUMN `hEntrance_0` `entrance_0` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hEntrance_1` `entrance_1` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hEntrance_2` `entrance_2` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hExit_0` `exit_0` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hExit_1` `exit_1` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hExit_2` `exit_2` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hOwner` `owner` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `hValue` `price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hHel` `heal_upgrade` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hInt` `interior` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hLock` `locked` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hOwned` `owned` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hTakings` `account` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hOnline` `owner_online` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hNarko` `drugs` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hOgrablen` `robbed` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hKlass` `class` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hSafe` `safe` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hCarPoc_0` `car_pos_0` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hCarPoc_1` `car_pos_1` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hCarPoc_2` `car_pos_2` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hCarPoc_3` `car_pos_3` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `hCar` `car` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hID` `owner_id` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGun_0` `gun_0` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGun_1` `gun_1` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGun_2` `gun_2` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGun_3` `gun_3` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGun_4` `gun_4` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGunAmmo_0` `gun_ammo_0` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGunAmmo_1` `gun_ammo_1` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGunAmmo_2` `gun_ammo_2` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGunAmmo_3` `gun_ammo_3` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `hGunAmmo_4` `gun_ammo_4` int NOT NULL DEFAULT 0;

ALTER TABLE `garages`
  CHANGE COLUMN `aOwned` `owned` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aOwner` `owner` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `aMessage` `name` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `aEntranceX` `entrance_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aEntranceY` `entrance_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aEntranceZ` `entrance_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aExitX` `exit_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aExitY` `exit_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aExitZ` `exit_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `aBuyPrice` `price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aWorld` `world` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aLocked` `locked` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aClients` `clients` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aPrice` `tuning_price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aArenda` `rent` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aSchet` `balance` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aOnline` `owner_online` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `aMafia` `mafia` int NOT NULL DEFAULT 0;

ALTER TABLE `fillings`
  CHANGE COLUMN `sbOwned` `owned` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbOwner` `owner` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `sbMessage` `name` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `sbEntranceX` `entrance_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbEntranceY` `entrance_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbEntranceZ` `entrance_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbLevelNeeded` `level_needed` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbBuyPrice` `price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbEntranceCost` `entrance_cost` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbTill` `balance` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbLocked` `locked` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sIcon` `map_icon` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbProducts` `stock` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbPriceProd` `liter_price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `s2bTill` `income` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbMafia` `mafia` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbChasi` `closed_hours` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sOplataEnerg` `electricity` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sProdZakaz` `order_cost` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sOplataProds` `order_paid` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sLicenses` `license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `sbOnline` `owner_online` int NOT NULL DEFAULT 0;

ALTER TABLE `businesses`
  CHANGE COLUMN `bOwned` `owned` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bOwner` `owner` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `bMessage` `name` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `bExtortion` `extortion` varchar(255) NOT NULL DEFAULT '',
  CHANGE COLUMN `bEntranceX` `entrance_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bEntranceY` `entrance_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bEntranceZ` `entrance_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bExitX` `exit_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bExitY` `exit_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bExitZ` `exit_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bBuyPrice` `price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bEntranceCost` `entrance_cost` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bTill` `balance` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bLocked` `locked` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bInterior` `interior` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bProducts` `products` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bClients` `clients` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bPriceProd` `product_price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `b2Till` `income` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bCena` `goods_price` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bBarX` `bar_x` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bBarY` `bar_y` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bBarZ` `bar_z` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bMafia` `mafia` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bWorld` `world` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bChasi` `closed_hours` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bOplataEnerg` `electricity` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bLicenses` `license` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `ProdZakaz` `order_cost` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `OplataProds` `order_paid` int NOT NULL DEFAULT 0,
  CHANGE COLUMN `bAgle` `angle` float NOT NULL DEFAULT 0,
  CHANGE COLUMN `bOnline` `owner_online` int NOT NULL DEFAULT 0;

UPDATE `server_data` SET `name` = 'drugs_price' WHERE `name` = 'DrugsPrice';
UPDATE `server_data` SET `name` = 'tax_rate' WHERE `name` = 'Nalog';
UPDATE `server_data` SET `name` = 'news_advert_price' WHERE `name` = 'PriceAdNews';
UPDATE `server_data` SET `name` = 'news_call_price' WHERE `name` = 'PriceSMSandCall';
UPDATE `server_data` SET `name` = 'hospital_price' WHERE `name` = 'healpric';
UPDATE `server_data` SET `name` = 'registered_players' WHERE `name` = 'numbergame';
UPDATE `server_data` SET `name` = 'raw_materials_0' WHERE `name` = 'Sirye_0';
UPDATE `server_data` SET `name` = 'raw_materials_1' WHERE `name` = 'Sirye_1';
UPDATE `server_data` SET `name` = 'faction_bank_0' WHERE `name` = 'FracBank_0';
UPDATE `server_data` SET `name` = 'faction_bank_1' WHERE `name` = 'FracBank_1';
UPDATE `server_data` SET `name` = 'faction_bank_2' WHERE `name` = 'FracBank_2';
UPDATE `server_data` SET `name` = 'faction_bank_3' WHERE `name` = 'FracBank_3';
UPDATE `server_data` SET `name` = 'faction_bank_4' WHERE `name` = 'FracBank_4';
UPDATE `server_data` SET `name` = 'faction_bank_5' WHERE `name` = 'FracBank_5';
UPDATE `server_data` SET `name` = 'faction_bank_6' WHERE `name` = 'FracBank_6';
UPDATE `server_data` SET `name` = 'faction_bank_7' WHERE `name` = 'FracBank_7';
UPDATE `server_data` SET `name` = 'faction_bank_8' WHERE `name` = 'FracBank_8';
UPDATE `server_data` SET `name` = 'mafia_bank_0' WHERE `name` = 'MafiBanks_0';
UPDATE `server_data` SET `name` = 'mafia_diplomacy_0' WHERE `name` = 'diplomatMafii_0';
UPDATE `server_data` SET `name` = 'mafia_bank_1' WHERE `name` = 'MafiBanks_1';
UPDATE `server_data` SET `name` = 'mafia_diplomacy_1' WHERE `name` = 'diplomatMafii_1';
UPDATE `server_data` SET `name` = 'mafia_bank_2' WHERE `name` = 'MafiBanks_2';
UPDATE `server_data` SET `name` = 'mafia_diplomacy_2' WHERE `name` = 'diplomatMafii_2';
UPDATE `server_data` SET `name` = 'materials_0' WHERE `name` = 'MaterialsSklad_0';
UPDATE `server_data` SET `name` = 'materials_1' WHERE `name` = 'MaterialsSklad_1';
UPDATE `server_data` SET `name` = 'materials_2' WHERE `name` = 'MaterialsSklad_2';
UPDATE `server_data` SET `name` = 'materials_3' WHERE `name` = 'MaterialsSklad_3';
UPDATE `server_data` SET `name` = 'materials_4' WHERE `name` = 'MaterialsSklad_4';
UPDATE `server_data` SET `name` = 'materials_5' WHERE `name` = 'MaterialsSklad_5';
UPDATE `server_data` SET `name` = 'materials_6' WHERE `name` = 'MaterialsSklad_6';
UPDATE `server_data` SET `name` = 'materials_7' WHERE `name` = 'MaterialsSklad_7';
UPDATE `server_data` SET `name` = 'materials_8' WHERE `name` = 'MaterialsSklad_8';
UPDATE `server_data` SET `name` = 'materials_9' WHERE `name` = 'MaterialsSklad_9';
UPDATE `server_data` SET `name` = 'materials_10' WHERE `name` = 'MaterialsSklad_10';
UPDATE `server_data` SET `name` = 'materials_11' WHERE `name` = 'MaterialsSklad_11';
UPDATE `server_data` SET `name` = 'materials_12' WHERE `name` = 'MaterialsSklad_12';
UPDATE `server_data` SET `name` = 'materials_13' WHERE `name` = 'MaterialsSklad_13';
UPDATE `server_data` SET `name` = 'materials_14' WHERE `name` = 'MaterialsSklad_14';
