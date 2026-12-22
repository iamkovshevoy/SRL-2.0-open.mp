/*
	SRL - social/anim
	Анимации
*/
#if defined _srl_social_anim_included
	#endinput
#endif
#define _srl_social_anim_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY_SPRINT)
	{
		if(g_AnimActive[playerid])
		{
			ClearAnimations(playerid);
			g_AnimActive[playerid] = false;
		}
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	g_AnimActive[playerid] = false;
	return 1;
}

hook OnPlayerSecond(playerid)
{
	if(g_AfkData[playerid][E_AFK_SECONDS] > 0) return 1; // AFK
	if(g_ClearAnimTime[playerid] > 0) { g_ClearAnimTime[playerid] --; }
	if(g_ClearAnimTime[playerid] == 1)
	{
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,SYNC_ALL);
		g_ClearAnimTime[playerid] = 0;
	}
	return 1;
}

alias:AnimList("anim")

DialogCreate:AnimList(playerid)
{
	return Dialog_Open(playerid, Dialog:AnimList, DIALOG_STYLE_LIST, "{30C3F0}Список анимаций:",
		"1. Танцы\n2. Поднять руки вверх\n3. Курить\n4. Мыть руки\n5. Сесть на землю\n6. Лечь на спину\n7. Лечь и приподнять ногу\n8. Читать рэп \n9. Прилечь\n10. Установить бомбу\n11. Поза вратаря\n12. Сложить руки\n13. Плакать (девушка)\n14. Пьяная походка\n15. Голосовать\n16. Поднять руку\n17. Поднять руки\n18. Облокотиться\n19. Смотреть на небо\n20. Махать рукой\n21. Болельщик\n22. Медитация\n23. Facepalm\n24. Заложник",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:AnimList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	callcmd::AnimList(playerid, "");
	GameTextForPlayer(playerid, "~g~~k~~PED_SPRINT~ ~n~~w~cancel the animation", 5000, GAME_TEXT_SUBTITLE);
	g_AnimActive[playerid] = true;
	switch(listitem)
	{
		case 0: Dialog_Show(playerid, Dialog:AnimDances);
		case 1: SetPlayerSpecialAction (playerid, SPECIAL_ACTION_HANDSUP); // руки вверх
		case 2: ApplyAnimation(playerid,"SMOKING","M_smklean_loop",4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 3: ApplyAnimation(playerid,"BD_FIRE","wash_up",4.0,true,false,false,false,0,SYNC_ALL);//мыть руки
		case 4: ApplyAnimation(playerid,"BEACH","ParkSit_M_loop",4.1,true,false,false,false,0,SYNC_ALL);//сесть на землю
		case 5: ApplyAnimation(playerid,"BEACH","SitnWait_loop_W",4.1,true,false,false,false,0,SYNC_ALL);//сесть на землю
		case 6: ApplyAnimation(playerid,"BEACH","Lay_Bac_Loop",4.1,true,false,false,false,0,SYNC_ALL); //лежать
		case 7: ApplyAnimation(playerid,"RAPPING","RAP_A_Loop",4.1,true,false,false,false,0,SYNC_ALL); //читать рэп
		case 8: ApplyAnimation( playerid, "BEACH", "ParkSit_W_Loop", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 9: ApplyAnimation( playerid, "BOMBER", "BOM_Plant", 4.1, false, false, false, false, 0 ,SYNC_ALL);// Установить бомбу
		case 10: ApplyAnimation( playerid, "BSKTBALL", "BBALL_def_loop", 4.1, true, false, false, false, 0 ,SYNC_ALL); // Поза вратаря
		case 11: ApplyAnimation( playerid, "COP_AMBIENT", "Coplook_loop", 4.1, true, false, false, false, 0 ,SYNC_ALL); // Сложить руки
		case 12: ApplyAnimation( playerid, "GRAVEYARD", "mrnF_loop", 4.1, true, false, false, false, 0 ,SYNC_ALL); // Плакать
		case 13: ApplyAnimation( playerid, "RYDER", "RYD_Die_PT1", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 14: ApplyAnimation(playerid,"MISC","Hiker_Pose",4.1,true,false,false,false,0,SYNC_ALL); // Голосовать
		case 15: ApplyAnimation(playerid,"ON_LOOKERS","POINTUP_IN", 4.1, false, false, false, false, 0 ,SYNC_ALL);
		case 16: ApplyAnimation(playerid,"RIOT","RIOT_ANGRY", 4.1, false, false, false, false, 0 ,SYNC_ALL);
		case 17: ApplyAnimation(playerid,"MISC","PLYRLEAN_LOOP", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 18: ApplyAnimation(playerid,"ON_LOOKERS","lkup_loop", 4.1, true, false, false, false, 0 ,SYNC_ALL);// Смотреть на небо
		case 19: ApplyAnimation(playerid,"ON_LOOKERS","wave_loop", 4.1, true, false, false, false, 0 ,SYNC_ALL);//
		case 20: ApplyAnimation(playerid,"ON_LOOKERS","shout_02", 4.1, true, false, false, false, 0 ,SYNC_ALL);// Болельщик
		case 21: ApplyAnimation(playerid,"PARK","Tai_Chi_Loop", 4.1, true, false, false, false, 0 ,SYNC_ALL);// медитация
		case 22: ApplyAnimation(playerid,"MISC","plyr_shkhead",4.0,false,false,false,false,0,SYNC_ALL); // facepalm
		case 23: ApplyAnimation(playerid,"ped","cower",4.1,true,false,false,false,0,SYNC_ALL); //лежать
	}
	return true;
}

DialogCreate:AnimDances(playerid)
{
	return Dialog_Open(playerid, Dialog:AnimDances, DIALOG_STYLE_LIST, "{30C3F0}Танцы",
		"0. Танец - 1\n1. Танец - 2\n2. Танец - 3\n3. Танец - 4\n4. Танец - 5\n5. Танец - 6\n6. Танец - 7\n7. Танец - 8\n8. Танец - 9\n9. Танец - 10",
		BUTTON_NEXT, BUTTON_BACK);
}

DialogResponse:AnimDances(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::AnimList(playerid, "");
	GameTextForPlayer(playerid, "~g~~k~~PED_SPRINT~ ~n~~w~cancel the animation", 5000, GAME_TEXT_SUBTITLE);
	callcmd::AnimList(playerid, "");
	g_AnimActive[playerid] = true;
	switch(listitem)
	{
		case 0: SetPlayerSpecialAction (playerid, SPECIAL_ACTION_DANCE1); //танец... до 4
		case 1: SetPlayerSpecialAction (playerid, SPECIAL_ACTION_DANCE2);
		case 2: SetPlayerSpecialAction (playerid, SPECIAL_ACTION_DANCE3);
		case 3: SetPlayerSpecialAction (playerid, SPECIAL_ACTION_DANCE4);
		case 4: ApplyAnimation( playerid, "DANCING", "dnce_M_b", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 5: ApplyAnimation( playerid, "DANCING", "dnce_M_a", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 6: ApplyAnimation( playerid, "DANCING", "dnce_M_b", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 7: ApplyAnimation( playerid, "DANCING", "DAN_Down_A", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 8: ApplyAnimation( playerid, "DANCING", "DAN_Left_A", 4.1, true, false, false, false, 0 ,SYNC_ALL);
		case 9: ApplyAnimation( playerid, "DANCING", "DAN_Loop_A", 4.1, true, false, false, false, 0 ,SYNC_ALL);
	}
	return true;
}

CMD:AnimList(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_CUFFED] == true) return SendClientMessage(playerid, CGRADD, "Нельзя использовать в наручниках.");
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, CGRADD, "Нельзя использовать в транспорте.");
	if(g_DrugWithdrawal[playerid]) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в данный момент.");
	if(g_JobCheckpoint[playerid] == 2) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в данный момент.");
	if(g_CarryingOre[playerid]) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в данный момент.");
	if(g_CarryingMaterials[playerid]) return  SendClientMessage(playerid, CGRADD, "Нельзя использовать в данный момент.");
	Dialog_Show(playerid, Dialog:AnimList);
	return true;
}
