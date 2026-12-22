/*
	SRL - faction/common
	Фракции: состав, склады, раздевалка, рация фракций
*/
#if defined _srl_faction_common_included
	#endinput
#endif
#define _srl_faction_common_included

#include <YSI_Coding\y_hooks>

// ----- события -----
hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid >= g_DutyPickup[0] && pickupid <= g_DutyPickup[7])
	{
		if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");
		if(!IsPlayerInWorkdayFaction(playerid)) return true;
		else if(pickupid == g_DutyPickup[0] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_ARMY_SF) return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_ARMY_SF);
		else if(pickupid == g_DutyPickup[1] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_ARMY_LV) return SendClientMessage(playerid, CGRADD, "Вы не состоите в Армии ЛВ");
		else if(pickupid == g_DutyPickup[2] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_INSTRUCTORS) return SendClientMessage(playerid, CGRADD, "Вы не работаете в автошколе");
		else if(pickupid == g_DutyPickup[3] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_GOVERNMENT) return SendClientMessage(playerid, CGRADD, "Вы не работаете в мэрии");
		else if(pickupid == g_DutyPickup[4] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_MEDICS) return SendClientMessage(playerid, CGRADD, "Вы не работаете в МЧС");
		else if(pickupid == g_DutyPickup[5] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_SF_NEWS) return SendClientMessage(playerid, CGRADD, "Вы не работаете в SA News");
		else if(pickupid == g_DutyPickup[6] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_LSPD) return SendClientMessage(playerid, CGRADD, "Вы не работаете в LSPD");
		else if(pickupid == g_DutyPickup[7] && g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_FBI) return SendClientMessage(playerid, CGRADD, "Вы не работаете в FBI");
		if(!g_OnDuty[playerid]) return Dialog_Open(playerid, Dialog:ChangingRoom, DIALOG_STYLE_MSGBOX, "{30C3F0}Раздевалка:", "{FFFFFF}Вы хотите {53FF19}начать {FFFFFF}рабочий день?", BUTTON_YES, BUTTON_NO);
		else return Dialog_Open(playerid, Dialog:ChangingRoom, DIALOG_STYLE_MSGBOX, "{30C3F0}Раздевалка:", "{FFFFFF}Вы хотите {FF0303}завершить {FFFFFF}рабочий день?", BUTTON_YES, BUTTON_NO);
	}
	return 1;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	if(menu == g_SkinSelectMenu[0])
	{
		switch(row)
		{
			case 1:
				{
					switch (g_SkinSelectFaction[playerid])
					{
						case 1,10,21: //LSPD, LVPD, SFPD
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 280); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 281); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 282); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 283); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 284); g_SkinSelectIndex[playerid] = 6;  }
									case 6: { SetPlayerSkin(playerid, 285); g_SkinSelectIndex[playerid] = 7;  }
									case 7: { SetPlayerSkin(playerid, 288); g_SkinSelectIndex[playerid] = 8;  }
									case 8: { SetPlayerSkin(playerid, 76); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 2: //FBI
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 286); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 163); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 164); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 165); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 166); g_SkinSelectIndex[playerid] = 6;  }
									case 6: { SetPlayerSkin(playerid, 141); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 3,19: //Армии
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 287); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 191); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 4: //baikers
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 100); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 247); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 246); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 248); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 5: //La Cosa Nostra
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 223); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 124); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 46); g_SkinSelectIndex[playerid] = 4;   }
									case 4: { SetPlayerSkin(playerid, 298); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 6: //Yakuza
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 120); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 123); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 169); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 186); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 117); g_SkinSelectIndex[playerid] = 6;  }
									case 6: { SetPlayerSkin(playerid, 118); g_SkinSelectIndex[playerid] = 7;  }
									case 7: { SetPlayerSkin(playerid, 208); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 7: //МЭР
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 57);  g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 150); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 98);  g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 187); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 147); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 8: // Крупье
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 171); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 11); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 172); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 9: //NEWS
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 250); g_SkinSelectIndex[playerid] = 2; }
									case 2: { SetPlayerSkin(playerid, 261); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 211); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 217); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 11: //Instructors
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 59); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 150); g_SkinSelectIndex[playerid] = 3; }
									case 3: { SetPlayerSkin(playerid, 240); g_SkinSelectIndex[playerid] = 4; }
									case 4: { SetPlayerSkin(playerid, 189); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 12://Баллас
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 102); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 103); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 104); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 195); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 13:
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 108); g_SkinSelectIndex[playerid] = 2; }
									case 2: { SetPlayerSkin(playerid, 109); g_SkinSelectIndex[playerid] = 3; }
									case 3: { SetPlayerSkin(playerid, 110); g_SkinSelectIndex[playerid] = 4; }
									case 4: { SetPlayerSkin(playerid, 190); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 14://RM
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 112); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 111); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 125); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 272); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 192); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 15://Грув
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 105); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 106); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 107); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 269); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 270); g_SkinSelectIndex[playerid] = 6;  }
									case 6: { SetPlayerSkin(playerid, 271); g_SkinSelectIndex[playerid] = 7;  }
									case 7: { SetPlayerSkin(playerid, 56); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 17://азтек
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 114); g_SkinSelectIndex[playerid] = 2; }
									case 2: { SetPlayerSkin(playerid, 115); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 116); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 41); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 18://Рифа
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 173); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 174); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 175); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 226); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case F_MEDICS: //Mediki
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 276); g_SkinSelectIndex[playerid] = 2; }
									case 2: { SetPlayerSkin(playerid, 219); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 274); g_SkinSelectIndex[playerid] = 4;  }
									case 4: { SetPlayerSkin(playerid, 275); g_SkinSelectIndex[playerid] = 5;  }
									case 5: { SetPlayerSkin(playerid, 70); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
					}
					g_InviteSkin[playerid] = GetPlayerSkin(playerid);
					ShowMenuForPlayer(g_SkinSelectMenu[0],playerid);
				//	ApplyAnimation(playerid,"CLOTHES","CLO_Pose_Torso",4.1,0,0,0,0,0,1);
				}
			case 2: ShowMenuForPlayer(g_SkinSelectMenu[1],playerid);
			case 3:
				{
					HideMenuForPlayer(g_SkinSelectMenu[0], playerid);
					HideMenuForPlayer(g_SkinSelectMenu[1], playerid);
					g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[playerid];
					g_SkinSelectIndex[playerid] = 0;
					g_SkinSelectFaction[playerid] = 0;
					g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
					TogglePlayerControllable(playerid,true);
					if(IsPlayerInWorkdayFaction(playerid) && g_OnDuty[playerid]) { SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]); }
					if(IsPlayerInWorkdayFaction(playerid) && !g_OnDuty[playerid]) { SetPlayerActiveSkin(playerid); }
					if(!IsPlayerInWorkdayFaction(playerid)) { SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]); }
					SetPlayerVirtualWorld(playerid,0);
					SetCameraBehindPlayer(playerid);
					SetPlayerInterior(playerid,0);
					g_PickupCheckpoint[playerid] = 0;
					g_ArmyUniform[playerid] = false;
					if(g_InviteSpawn[playerid]) { RespawnPlayer(playerid); return true; }
					if(GetPlayerInterior(playerid) == 15)
					{
						SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
						SetPlayerFacingAngle(playerid, 348.2888);
					}
					else
					{
						SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
						SetPlayerFacingAngle(playerid, 101.4322);
					}
				}
		}
		return true;
	}
	else if(menu == g_SkinSelectMenu[1])
	{
		switch(row)
		{
			case 1:
				{
					switch (g_SkinSelectFaction[playerid])
					{
						case 1,10,21: //LSPD, LVPD, SFPD
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 280); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 281); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 282); g_SkinSelectIndex[playerid] = 4;  }
									case 6: { SetPlayerSkin(playerid, 283); g_SkinSelectIndex[playerid] = 5;  }
									case 7: { SetPlayerSkin(playerid, 284); g_SkinSelectIndex[playerid] = 6;  }
									case 8: { SetPlayerSkin(playerid, 285); g_SkinSelectIndex[playerid] = 7;  }
									case 1: { SetPlayerSkin(playerid, 288); g_SkinSelectIndex[playerid] = 8;  }
									case 2: { SetPlayerSkin(playerid, 76); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 2: //FBI
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 286); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 163); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 164); g_SkinSelectIndex[playerid] = 4;  }
									case 6: { SetPlayerSkin(playerid, 165); g_SkinSelectIndex[playerid] = 5;  }
									case 1: { SetPlayerSkin(playerid, 166); g_SkinSelectIndex[playerid] = 6;  }
									case 2: { SetPlayerSkin(playerid, 141); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 3,19: //Армии
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 1: { SetPlayerSkin(playerid, 287); g_SkinSelectIndex[playerid] = 2;  }
									case 2: { SetPlayerSkin(playerid, 191); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 4: //baikers
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 4: { SetPlayerSkin(playerid, 246); g_SkinSelectIndex[playerid] = 3;  }
									case 3: { SetPlayerSkin(playerid, 100); g_SkinSelectIndex[playerid] = 2;  }
									case 1: { SetPlayerSkin(playerid, 247); g_SkinSelectIndex[playerid] = 4;  }
									case 2: { SetPlayerSkin(playerid, 248); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 5: //La Cosa Nostra
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 223); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 124); g_SkinSelectIndex[playerid] = 3;  }
									case 1: { SetPlayerSkin(playerid, 46); g_SkinSelectIndex[playerid] = 4;   }
									case 2: { SetPlayerSkin(playerid, 298); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 6: //Yakuza
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 120); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 123); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 169); g_SkinSelectIndex[playerid] = 4;  }
									case 6: { SetPlayerSkin(playerid, 186); g_SkinSelectIndex[playerid] = 5;  }
									case 7: { SetPlayerSkin(playerid, 117); g_SkinSelectIndex[playerid] = 6;  }
									case 1: { SetPlayerSkin(playerid, 118); g_SkinSelectIndex[playerid] = 7;  }
									case 2: { SetPlayerSkin(playerid, 208); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 7: //МЭР
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 57);  g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 150); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 98);  g_SkinSelectIndex[playerid] = 4;  }
									case 1: { SetPlayerSkin(playerid, 187); g_SkinSelectIndex[playerid] = 5;  }
									case 2: { SetPlayerSkin(playerid, 147); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 8: // Крупье
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 171); g_SkinSelectIndex[playerid] = 2;  }
									case 1: { SetPlayerSkin(playerid, 11); g_SkinSelectIndex[playerid] = 3;  }
									case 2: { SetPlayerSkin(playerid, 172); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 9: //NEWS
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 250); g_SkinSelectIndex[playerid] = 2; }
									case 4: { SetPlayerSkin(playerid, 261); g_SkinSelectIndex[playerid] = 3;  }
									case 1: { SetPlayerSkin(playerid, 211); g_SkinSelectIndex[playerid] = 4;  }
									case 2: { SetPlayerSkin(playerid, 217); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 11: //Instructors
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 59); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 150); g_SkinSelectIndex[playerid] = 3; }
									case 1: { SetPlayerSkin(playerid, 240); g_SkinSelectIndex[playerid] = 4; }
									case 2: { SetPlayerSkin(playerid, 189); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 12://Баллас
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 102); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 103); g_SkinSelectIndex[playerid] = 3;  }
									case 1: { SetPlayerSkin(playerid, 104); g_SkinSelectIndex[playerid] = 4;  }
									case 2: { SetPlayerSkin(playerid, 195); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 13:
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 108); g_SkinSelectIndex[playerid] = 2; }
									case 4: { SetPlayerSkin(playerid, 109); g_SkinSelectIndex[playerid] = 3; }
									case 1: { SetPlayerSkin(playerid, 110); g_SkinSelectIndex[playerid] = 4; }
									case 2: { SetPlayerSkin(playerid, 190); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 14://RM
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 112); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 111); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 125); g_SkinSelectIndex[playerid] = 4;  }
									case 1: { SetPlayerSkin(playerid, 272); g_SkinSelectIndex[playerid] = 5;  }
									case 2: { SetPlayerSkin(playerid, 192); g_SkinSelectIndex[playerid] = 1; }
								}
							}
						case 15://Грув
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 105); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 106); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 107); g_SkinSelectIndex[playerid] = 4;  }
									case 6: { SetPlayerSkin(playerid, 269); g_SkinSelectIndex[playerid] = 5;  }
									case 7: { SetPlayerSkin(playerid, 270); g_SkinSelectIndex[playerid] = 6;  }
									case 1: { SetPlayerSkin(playerid, 271); g_SkinSelectIndex[playerid] = 7;  }
									case 2: { SetPlayerSkin(playerid, 56); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 17://азтек
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 114); g_SkinSelectIndex[playerid] = 2; }
									case 4: { SetPlayerSkin(playerid, 115); g_SkinSelectIndex[playerid] = 3;  }
									case 1: { SetPlayerSkin(playerid, 116); g_SkinSelectIndex[playerid] = 4;  }
									case 2: { SetPlayerSkin(playerid, 41); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case 18://Рифа
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 173); g_SkinSelectIndex[playerid] = 2;  }
									case 4: { SetPlayerSkin(playerid, 174); g_SkinSelectIndex[playerid] = 3;  }
									case 1: { SetPlayerSkin(playerid, 175); g_SkinSelectIndex[playerid] = 4;  }
									case 2: { SetPlayerSkin(playerid, 226); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
						case F_MEDICS: //Mediki
							{
								switch(g_SkinSelectIndex[playerid])
								{
									case 3: { SetPlayerSkin(playerid, 276); g_SkinSelectIndex[playerid] = 2; }
									case 4: { SetPlayerSkin(playerid, 219); g_SkinSelectIndex[playerid] = 3;  }
									case 5: { SetPlayerSkin(playerid, 274); g_SkinSelectIndex[playerid] = 4;  }
									case 1: { SetPlayerSkin(playerid, 275); g_SkinSelectIndex[playerid] = 5;  }
									case 2: { SetPlayerSkin(playerid, 70); g_SkinSelectIndex[playerid] = 1;  }
								}
							}
					}
					g_InviteSkin[playerid] = GetPlayerSkin(playerid);
					ShowMenuForPlayer(g_SkinSelectMenu[1],playerid);
				//ApplyAnimation(playerid,"CLOTHES","CLO_Pose_Torso",4.1,0,0,0,0,0,1);
				}
			case 2: ShowMenuForPlayer(g_SkinSelectMenu[0],playerid);
			case 3:
				{
					HideMenuForPlayer(g_SkinSelectMenu[1], playerid);
					HideMenuForPlayer(g_SkinSelectMenu[0], playerid);
					g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[playerid];
					g_SkinSelectIndex[playerid] = 0;
					g_SkinSelectFaction[playerid] = 0;
					g_PlayerInfo[playerid][E_PLAYER_JOB] = JOB_NONE;
					TogglePlayerControllable(playerid,true);
					if(IsPlayerInWorkdayFaction(playerid) && g_OnDuty[playerid]) { SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]); }
					if(IsPlayerInWorkdayFaction(playerid) && !g_OnDuty[playerid]) { SetPlayerActiveSkin(playerid); }
					if(!IsPlayerInWorkdayFaction(playerid)) { SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]); }
					SetPlayerVirtualWorld(playerid,0);
					SetCameraBehindPlayer(playerid);
					SetPlayerInterior(playerid,0);
					g_PickupCheckpoint[playerid] = 0;
					g_ArmyUniform[playerid] = false;
					if(g_InviteSpawn[playerid]) { RespawnPlayer(playerid); return true; }
					if(GetPlayerInterior(playerid) == 15)
					{
						SetPlayerPosAC(playerid, 2244.3115,-1663.4633,15.4766);
						SetPlayerFacingAngle(playerid, 348.2888);
					}
					else
					{
						SetPlayerPosAC(playerid, 458.0936,-1501.5496,31.0372);
						SetPlayerFacingAngle(playerid, 101.4322);
					}
				}
		}
	}
	return 1;
}

hook OnSpawnReset(playerid)
{
	if(g_SkinSelectFaction[playerid] != 0) { HideMenuForPlayer(g_SkinSelectMenu[0], playerid); HideMenuForPlayer(g_SkinSelectMenu[1], playerid); }
	g_SkinSelectFaction[playerid] = 0;
	g_InviteSpawn[playerid] = false;
	return 1;
}

hook OnPlayerSecond(playerid)
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] > 0) { g_PlayerInfo[playerid][E_PLAYER_FACTION_TIME] ++; }
	return 1;
}

DialogResponse:FracInviteVictim(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(response)
	{
		if(g_InviteOffer[playerid] == NO_TARGET) return true;
		ResetPlayerWeaponsAC(playerid);
		g_PlayerInfo[playerid][E_PLAYER_FACTION] = g_InviteOffer[playerid];
		g_PlayerInfo[playerid][E_PLAYER_RANK] = 1;
		g_PlayerInfo[playerid][E_PLAYER_LEADER] = 0;
		UpdateFactionMember(playerid);
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
		SetPlayerInterior(playerid,5);
		g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN] = g_InviteSkin[playerid];
		SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
		ShowMenuForPlayer(g_SkinSelectMenu[0],playerid);
		SetPlayerPosAC(playerid, 222.3489,-8.5845,1002.2109);
		SetPlayerFacingAngle(playerid, 266.7302);
		SetPlayerCameraPos(playerid,222.3489 + 3, -8.5845,1002.2109);
		SetPlayerCameraLookAt(playerid,222.3489,-8.5845,1002.2109);
		TogglePlayerControllable(playerid, false);
		g_InviteSpawn[playerid] = true;
		g_SkinSelectFaction[playerid] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
		g_SkinSelectIndex[playerid] = 2;
		new skin =2 + random(100);
		SetPlayerVirtualWorld(playerid,skin);
		SetPlayerArmourAC(playerid, 0);
		return true;
	}
	else
	{
		g_InviteSkin[playerid] = 0;
		g_InviteOffer[playerid] = NO_TARGET;
		return true;
	}
}

DialogResponse:ChangingRoom(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(!g_OnDuty[playerid])
	{
		g_OnDuty[playerid] = true;
		SendClientMessage(playerid,CBLUEE,"Рабочий день начат");
		SetPlayerSkin(playerid,g_PlayerInfo[playerid][E_PLAYER_UNIFORM_SKIN]);
		RemovePlayerAttachedObject(playerid,3);
	}
	else
	{
		SendClientMessage(playerid,CBLUEE,"Рабочий день окончен");
		g_OnDuty[playerid] = false;
		if(g_PlayerInfo[playerid][E_PLAYER_SKIN][2] == 1) { SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][0]); }
		if(g_PlayerInfo[playerid][E_PLAYER_SKIN][2] == 2) { SetPlayerSkin(playerid, g_PlayerInfo[playerid][E_PLAYER_SKIN][1]); }
	}
	return true;
}

DialogResponse:GetGunStorageA(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new gun;
	new ammo;
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if(g_MaterialsStorage[5] < 40)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //дигл
				gun = 24; ammo = 14;
				g_MaterialsStorage[5] -= 40;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[5] < 30)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //шотган
				gun = 25; ammo = 25;
				g_MaterialsStorage[5] -= 30;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[5] < 50)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //riфл
				gun = 33; ammo = 10;
				g_MaterialsStorage[5] -= 50;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[5] < 300)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");//m4
				gun = 31; ammo = 100;
				g_MaterialsStorage[5] -= 300;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[5] < 180)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //AK47
				gun = 30; ammo = 60;
				g_MaterialsStorage[5] -= 180;
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[5] < 200)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //mp5
				gun = 29; ammo = 200;
				g_MaterialsStorage[5] -= 200;
			}
		case 6:
			{
				if(g_MaterialsStorage[5] < 100)return SendClientMessage(playerid,0xB30000AA,"На складе нет материалов."); //sdpistol
				gun = 23; ammo = 100; g_MaterialsStorage[5] -= 100;
			}
	}
	format(string, sizeof(string), "%s взял(а) оружие со склада",PLAYER_NAME(playerid));
	SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);
	return true;
}

DialogResponse:GetGunStorageB(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new gun;
	new ammo;
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	switch(listitem)
	{
		case 0:
			{
				if(g_MaterialsStorage[7] < 40)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //дигл
				gun = 24; ammo = 14;
				g_MaterialsStorage[7] -= 40;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[7] < 30)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //шотган
				gun = 25; ammo = 25;
				g_MaterialsStorage[7] -= 30;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[7] < 50)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //riфл
				gun = 33; ammo = 10;
				g_MaterialsStorage[7] -= 50;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[7] < 300)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");//m4
				gun = 31; ammo = 100;
				g_MaterialsStorage[7] -= 300;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[7] < 180)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //AK47
				gun = 30; ammo = 60;
				g_MaterialsStorage[7] -= 180;
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[7] < 200)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //mp5
				gun = 29; ammo = 200;
				g_MaterialsStorage[7] -= 200;
			}
		case 6:
			{
				if(g_MaterialsStorage[7] < 100)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //sdpistol
				gun = 23; ammo = 100; g_MaterialsStorage[7] -= 100;
			}
	}
	format(string, sizeof(string), "%s взял(а) оружие со склада",PLAYER_NAME(playerid));
	SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);
	return true;
}

DialogResponse:GetGunStorageC(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new gun;
	new ammo;
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
	switch(listitem)
	{
		case 0:
			{
				if(g_MaterialsStorage[6] < 40)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //дигл
				gun = 24; ammo = 14;
				g_MaterialsStorage[6] -= 40;
			}
		case 1:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[6] < 30)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //шотган
				gun = 25; ammo = 25;
				g_MaterialsStorage[6] -= 30;
			}
		case 2:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[6] < 50)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //riфл
				gun = 33; ammo = 10;
				g_MaterialsStorage[6] -= 50;
			}
		case 3:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[6] < 300)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов.");//m4
				gun = 31; ammo = 100;
				g_MaterialsStorage[6] -= 300;
			}
		case 4:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[6] < 180)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //AK47
				gun = 30; ammo = 60;
				g_MaterialsStorage[6] -= 180;
			}
		case 5:
			{
				if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3) return SendClientMessage(playerid,CGRADD,MSG_BAD_RANK);
				if(g_MaterialsStorage[6] < 200)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //mp5
				gun = 29; ammo = 200;
				g_MaterialsStorage[6] -= 200;
			}
		case 6:
			{
				if(g_MaterialsStorage[6] < 100)return SendClientMessage(playerid,0xBB0000AA,"На складе нет материалов."); //sdpistol
				gun = 23; ammo = 100; g_MaterialsStorage[6] -= 100;
			}
	}
	format(string, sizeof(string), "%s взял(а) оружие со склада",PLAYER_NAME(playerid));
	SendFactionMessage(g_PlayerInfo[playerid][E_PLAYER_FACTION], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);
	return true;
}

DialogResponse:FracFire(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new faction,leader;
	if(!response) return callcmd::lmenu(playerid, "");
	if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:FracFire, DIALOG_STYLE_INPUT, "{30C3F0}Уволить:", "{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:", BUTTON_OK, BUTTON_BACK);
	if(g_PlayerInfo[playerid][E_PLAYER_LEADER] >=1)
	{
		new onlineName[MAX_PLAYER_NAME];
		foreach(new i : Player)
		{
			GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
			if(!strcmp(inputtext,onlineName,true)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
		}
		if(Account_Exists(inputtext))
		{
			new account = Account_Open(inputtext);
			Account_GetInt(account,"faction",faction);
			Account_GetInt(account,"leader",leader);
			Account_Close(account);
			if(g_PlayerInfo[playerid][E_PLAYER_FACTION] != faction) return Dialog_Message(playerid, MSG_ERROR, "{FF6347}Данный игрок не в вашей организации!", BUTTON_HIDE);
			if(leader != 0) return Dialog_Message(playerid, MSG_ERROR, "{FF6347}Данный игрок является лидером!", BUTTON_HIDE);
			strmid(g_OfflineDismissName[playerid], inputtext, 0, strlen(inputtext), 255);
			format(string, sizeof(string), "{FFFFFF}Вы действительно хотите уволить {4BEB23}%s {FFFFFF}из организации?", g_OfflineDismissName[playerid]);
			Dialog_Open(playerid, Dialog:FracFireWarning, DIALOG_STYLE_MSGBOX, "{30C3F0}Внимание!", string, BUTTON_YES, BUTTON_NO);
			return true;
		}
		else
		{
			g_OfflineDismissName[playerid] = 0;
			Dialog_Open(playerid, Dialog:FracFire, DIALOG_STYLE_INPUT, MSG_ERROR, "Игрок не найден!\n{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:", BUTTON_OK, BUTTON_BACK);
			return true;
		}
	}
	return 1;
}

DialogResponse:FracFireWarning(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_LEADER] >=1)
	{
		new onlineName[MAX_PLAYER_NAME];
		foreach(new i : Player)
		{
			GetPlayerName(i,onlineName,MAX_PLAYER_NAME);
			if(!strcmp(g_OfflineDismissName[playerid],onlineName,true)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
		}
		if(Account_Exists(g_OfflineDismissName[playerid]))
		{
			new account = Account_Open(g_OfflineDismissName[playerid]);
			Account_SetInt(account,"faction",0);
			Account_SetInt(account,"leader",0);
			Account_SetInt(account,"faction_rank",0);
			Account_SetInt(account,"login_notice",9);
			Account_SetInt(account,"slot1", 0);
			Account_SetInt(account,"slot2", 0);
			Account_SetInt(account,"slot3", 0);
			Account_SetInt(account,"slot4", 0);
			Account_SetInt(account,"slot5", 0);
			Account_SetInt(account,"slot6", 0);
			Account_SetInt(account,"slot_ammo2", 0);
			Account_SetInt(account,"slot_ammo3", 0);
			Account_SetInt(account,"slot_ammo4", 0);
			Account_SetInt(account,"slot_ammo5", 0);
			Account_SetInt(account,"slot_ammo6", 0);
			Account_Close(account);
			SendClientMessage(playerid, CBLUEE, "Вы уволили %s из организации!", g_OfflineDismissName[playerid]);
			g_OfflineDismissName[playerid] = 0;
			return true;
		}
		else return g_OfflineDismissName[playerid] = 0;
	}
	return true;
}

DialogCreate:FracInvite(playerid)
{
	return Dialog_Open(playerid, Dialog:FracInvite, DIALOG_STYLE_INPUT, "{30C3F0}Приглашение:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:FracInvite(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[256];
	if(!response) return callcmd::lmenu(playerid, "");
	new targetId = strval(inputtext);
	new factionText[50];
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:FracInvite);
	if(!IsPlayerNearPlayer(15.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if (g_PlayerInfo[targetId][E_PLAYER_BUSINESS] !=NO_BUSINESS && g_PlayerInfo[playerid][E_PLAYER_FACTION]!= F_BIKER) return   SendClientMessage(playerid, CGRADD, "Данный игрок бизнесмен");
	if (g_PlayerInfo[targetId][E_PLAYER_WORKSHOP] !=255) return   SendClientMessage(playerid, CGRADD, "Данный игрок владеет автомастерской");
	if(g_PlayerInfo[targetId][E_PLAYER_JAILED] != 0) return SendClientMessage(playerid, CGRADD, "Данный игрок в тюрьме");
	if(g_PlayerInfo[targetId][E_PLAYER_WARNS] >= 1) return SendClientMessage(playerid, CGRADD,"Нельзя принять игрока с предупреждениями");
	if (g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI)
	{
		if(!IsPlayerInPolice(targetId)) return SendClientMessage(playerid, CGRADD,"Данный игрок не в полиции.");
		if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");
		if(g_PlayerInfo[targetId][E_PLAYER_LEADER] > 0) return SendClientMessage(playerid, CGRADD,"Данный игрок лидер.");
		if(IsPlayerInPolice(targetId) && g_PlayerInfo[targetId][E_PLAYER_RANK] < 7) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 7 ранг в PD.");
		factionText = "ФБР";  g_InviteSkin[targetId] = 286;
		g_InviteOffer[targetId] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
		SendClientMessage(playerid, CBLUEE, "Вы пригласили %s присоединиться к %s.", PLAYER_NAME(targetId),factionText);
		format(string,sizeof(string), "%s приглашает вас присоединиться к %s\nВы хотите присоединиться к %s?",PLAYER_NAME(playerid),factionText,factionText);
		Dialog_Open(targetId, Dialog:FracInviteVictim, DIALOG_STYLE_MSGBOX, "{30C3F0}Приглашение:", string, BUTTON_YES, BUTTON_NO);
		return true;
	}
	if (g_PlayerInfo[targetId][E_PLAYER_FACTION] != F_NONE) return SendClientMessage(playerid, CGRADD, "Данный игрок уже где-то состоит");
	if (g_PlayerInfo[targetId][E_PLAYER_LEADER] != 0) return 	SendClientMessage(playerid, CGRADD, "Человек является лидером организации.");
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 1,10,21:
			{
				if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");
				factionText = "Полиция"; g_InviteSkin[targetId] = 280;
			}
		case 4:
			{
				if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");
				factionText = "Байкеры"; g_InviteSkin[targetId] = 100;
			}
		case 5:
			{
				if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");
				factionText = "La Cosa Nostra"; g_InviteSkin[targetId] = 223;
			}
		case 6: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень"); factionText = "Yakuza"; g_InviteSkin[targetId] = 120;}
		case 7: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень"); factionText = "Мэрии"; g_InviteSkin[targetId] = 57;}
		case 8: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень"); factionText = "Казино"; g_InviteSkin[targetId] = 171;}
		case 9: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень"); factionText = "SA News"; g_InviteSkin[targetId] = 250;}
		case 11: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");factionText = "Инструкторам"; g_InviteSkin[targetId] = 59;}
		case 12: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 2 уровень");factionText = "The Ballas Gang"; g_InviteSkin[targetId] = 102;}
		case 13: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 2 уровень");factionText = "The Vagos Gang"; g_InviteSkin[targetId] = 108;}
		case 14: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 5) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 5 уровень"); factionText = "Русской мафии"; g_InviteSkin[targetId] = 111;}
		case 15: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 2 уровень"); factionText = "The Grove"; g_InviteSkin[targetId] = 106;}
		case 17: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 2 уровень");factionText = "The Aztecas Gang"; g_InviteSkin[targetId] = 115;}
		case 18: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 2 уровень");factionText = "The Rifa Gang"; g_InviteSkin[targetId] = 174;}
		case F_MEDICS: { if(g_PlayerInfo[targetId][E_PLAYER_LEVEL] < 3) return SendClientMessage(playerid, CGRADD,"Данному игроку необходим 3 уровень");factionText = "МЧС"; g_InviteSkin[targetId] = 70;}
	}
	g_InviteOffer[targetId] = g_PlayerInfo[playerid][E_PLAYER_FACTION];
	SendClientMessage(playerid, CBLUEE,"Вы пригласили %s присоединиться к %s.", PLAYER_NAME(targetId),factionText);
	format(string,sizeof(string), "{FFFFFF}%s приглашает вас присоединиться к %s\nВы хотите присоединиться к %s?",PLAYER_NAME(playerid),factionText,factionText);
	Dialog_Open(targetId, Dialog:FracInviteVictim, DIALOG_STYLE_MSGBOX, "{30C3F0}Приглашение:", string, BUTTON_YES, BUTTON_NO);
	return true;
}

DialogCreate:FracFireMember(playerid)
{
	return Dialog_Open(playerid, Dialog:FracFireMember, DIALOG_STYLE_INPUT, "{30C3F0}Уволить:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:FracFireMember(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return callcmd::lmenu(playerid, "");
	new targetId = strval(inputtext);
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:FracFireMember);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND); // audit bug: typed ID used as an index
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] == g_PlayerInfo[targetId][E_PLAYER_RANK]) return SendClientMessage(playerid, CGRADD, " Вы не можете уволить игрока с данным рангом.");
	if(targetId == playerid) { SendClientMessage(playerid, CGRADD, MSG_OWN_ID); return true; }
	if (g_PlayerInfo[targetId][E_PLAYER_LEADER] >= 1) { SendClientMessage(playerid, CGRADD, "Вы указали ID лидера"); return true; }
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < g_PlayerInfo[targetId][E_PLAYER_RANK]) return SendClientMessage(playerid, CGRADD, "Ранг указанного игрока выше вашего");
	if (g_PlayerInfo[targetId][E_PLAYER_FACTION] != g_PlayerInfo[playerid][E_PLAYER_FACTION]) return  SendClientMessage(playerid, CGRADD, "Этот человек не в вашей фракции.");
	SendClientMessage(targetId, CBLUEE,  "Вы уволены из организации %s.",PLAYER_NAME(playerid));
	SendClientMessage(playerid, CBLUEE,"Вы выгнали %s из организации", PLAYER_NAME(targetId));
	SetPlayerFightingStyle (targetId, FIGHT_STYLE_NORMAL);
	g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
	g_OnDuty[targetId] = false;
	g_PlayerInfo[targetId][E_PLAYER_RANK] = 0;
	g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
	UpdateFactionMember(targetId);
	g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
	SetPlayerArmourAC(targetId,0);
	g_PlayerInfo[targetId][E_PLAYER_RANK_POINTS] = 0;
	ResetPlayerWeaponsAC(targetId);
	RemovePlayerFromVehicleAC(targetId);
	g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] = 0;
	RespawnPlayer(targetId);
	return true;
}

DialogCreate:FracRankChange(playerid)
{
	return Dialog_Open(playerid, Dialog:FracRankChange, DIALOG_STYLE_INPUT, "{30C3F0}Повысить / Понизить:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK, BUTTON_BACK);
}

DialogResponse:FracRankChange(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new string[160];
	new targetId = strval(inputtext);
	if(!response) return callcmd::lmenu(playerid, "");
	if(!strlen(inputtext)) return Dialog_Show(playerid, Dialog:FracRankChange);
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if (g_PlayerInfo[targetId][E_PLAYER_LEADER] >= 1) { SendClientMessage(playerid, CGRADD, "Вы указали ID лидера"); return true; }
	if (g_PlayerInfo[targetId][E_PLAYER_FACTION] != g_PlayerInfo[playerid][E_PLAYER_FACTION]) return  SendClientMessage(playerid, CGRADD, "Этот человек не в вашей фракции.");
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < g_PlayerInfo[targetId][E_PLAYER_RANK]) return SendClientMessage(playerid, CGRADD, " Ваш ранг ниже указанного игрока.");
	g_FactionMenuTarget[playerid] = targetId;
	format(string, sizeof(string),"{FFFFFF}Вы собираетесь повысить или понизить: {4BEB23}%s\n{FFFFFF}Введите ранг в строчку ниже:", PLAYER_NAME(targetId));
	Dialog_Open(playerid, Dialog:FracRankChangeList, DIALOG_STYLE_INPUT, "{30C3F0}Повысить / Понизить:", string, BUTTON_OK, BUTTON_BACK);
	return true;
}

DialogResponse:FracRankChangeList(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	new level = strval(inputtext);
	if(!response) return callcmd::lmenu(playerid, "");
	if(!strlen(inputtext)) { g_FactionMenuTarget[playerid] = NO_TARGET; return true; } // audit bug: was a comparison
	if(!IsPlayerConnected(g_FactionMenuTarget[playerid])) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND); // audit bug: checked before it is an index
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 1,21,10: { if(level > 14 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 14."); return true; } }
		case 3,19: { if(level > 15 || level < 3) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 3 и больше 15."); return true; } }
		case 4: { if(level > 8 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 8."); return true; } }
		case 5,6,14,2,9: { if(level > 9 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9."); return true; } }
		case 7: { if(level > 6 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 6."); return true; } }
		case 8: { if(level > 4 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 4."); return true; } }
		case 11: { if(level > 7 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 7."); return true; } }
		case 12,13,15,17,18: { if(level > 9 || level < 2) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 2 и больше 9."); return true; } }
		case 16: { if(level > 9 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9."); return true; } }
		case 20: { if(level > 9 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9."); return true; } }
		case F_MEDICS: { if(level > 8 || level < 1) { SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 8."); return true; } }
	}
	if(g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_LEVEL] < 2) return SendClientMessage(playerid, CGRADD, "Повысить/понизить можно игрока выше 1 уровня");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] == g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK]) return SendClientMessage(playerid, CGRADD, "Вы не можете повысить игрок до своего ранга");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK]) return SendClientMessage(playerid, CGRADD, "Ваш ранг ниже указанного вами игрока");
	if(g_FactionMenuTarget[playerid] == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if (g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_LEADER] >= 1) { SendClientMessage(playerid, CGRADD, "Вы указали ID лидера"); return true; }
	if (g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_FACTION] != g_PlayerInfo[playerid][E_PLAYER_FACTION]) return  SendClientMessage(playerid, CGRADD, "Этот игрок не в вашей фракции");
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] <= level) return SendClientMessage(playerid, CGRADD, "Вы не можете повысить до своего ранга");
	if(level < g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK])
	{
		SendClientMessage(g_FactionMenuTarget[playerid], CBLUEE, "Вы были понижены до %i ранга %s",level, PLAYER_NAME(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы понизили %s до %i ранга.",  PLAYER_NAME(g_FactionMenuTarget[playerid]),level);
	}
	else
	{
		switch(g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_FACTION])
		{
			case 3,19: if(g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK] < 3) return SendClientMessage(playerid, CGRADD, "Игрок еще не готов к данному рангу");
			case 12,13,15,17,18: if(g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK] < 2) return SendClientMessage(playerid, CGRADD, "Игрок еще не готов к данному рангу");
		}
		SendClientMessage(g_FactionMenuTarget[playerid], CBLUEE, "Вы были повышены до %i ранга %s",level, PLAYER_NAME(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы повысили %s до %i ранга.",  PLAYER_NAME(g_FactionMenuTarget[playerid]),level);
	}
	g_PlayerInfo[g_FactionMenuTarget[playerid]][E_PLAYER_RANK] = level;
	g_FactionMenuTarget[playerid] = NO_TARGET;
	return true;
}

DialogResponse:EndWorkDay(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	EndBusWork(playerid);
	return true;
}

DialogCreate:LeaderMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:LeaderMenu, DIALOG_STYLE_LIST, "{30C3F0}Меню управления:",
		"-. {2380FA}Не в сети: Выгнать игрока\n0. Члены организации On-Line\n1. Пригласить игрока\n2. Выгнать игрока\n3. {19F511}Повысить {FFFFFF}или {F51120}понизить{FFFFFF} ранг игрока",
		BUTTON_OK, BUTTON_CANCEL);
}

DialogResponse:LeaderMenu(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	switch(listitem)
	{
		case 0:
			{
				if (g_PlayerInfo[playerid][E_PLAYER_LEADER] <=0) return   SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);
				Dialog_Open(playerid, Dialog:FracFire, DIALOG_STYLE_INPUT, "{30C3F0}Уволить:", "{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:", BUTTON_OK, BUTTON_BACK);
				return true;
			}
		case 1: callcmd::members(playerid, "");
		case 2:
			{
				if(IsPlayerArmyLeader(playerid)) return SendClientMessage(playerid, CGRADD, "Принятие в армию происходит в военкомате: /GPS - Важные места - Военкомат");
				if(IsPlayerInArmy(playerid)) return SendClientMessage(playerid, CGRADD, "Принятие в армию происходит в военкомате: /GPS - Важные места - Военкомат");
				switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
				{
					case 7:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 2:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 9) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 3,19:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 14) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 11:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 9,16,20,F_MEDICS,4:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 8:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 12,13,15,17,18: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 6,5,14: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 1,10,21: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 13) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
			//if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LSPD || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_LVPD || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_SFPD) return SendMe(playerid, CGRADD,"Вам недоступна данная функция, принять из армии /iinvite");
				Dialog_Show(playerid, Dialog:FracInvite);
				return true;
			}
		case 3:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
				{
					case 7:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 2:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 9) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 1,10:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 13) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 3,19:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 14) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 11:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 9,16,20,F_MEDICS,4:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 8:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 12,13,15,17,18: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 6,5,14: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
				Dialog_Show(playerid, Dialog:FracFireMember);
			}
		case 4:
			{
				switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
				{
					case 7:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 5) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 2:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 9) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 1,10:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 13) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 3,19:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 14) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 11:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 9,16,20,F_MEDICS,4:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 8) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 8:  if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 4) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 12,13,15,17,18: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
					case 6,5,14: if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 7) return   SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
				Dialog_Show(playerid, Dialog:FracRankChange);
			}
	}
	return true;
}

DialogCreate:MaterialsDelivery(playerid)
{
	return Dialog_Open(playerid, Dialog:MaterialsDelivery, DIALOG_STYLE_LIST, "{30C3F0}Развозка материалов:",
		"- Загрузить фуру\n- Разгрузить фуру\n- Разгрузить на склад Армии СФ\n- Разгрузка на склад ФБР\n- Разгрузка на складе Полиции LS\n- Разгрузка на складе Полиции SF\n- Разгрузка на складе Полиции LV\n- Разгрузка на территории банд\n- Разгрузка на территории байкеров",
		BUTTON_NEXT, BUTTON_CANCEL);
}

DialogResponse:MaterialsDelivery(playerid, response, listitem, inputtext[]) // audit mdialog
{
	PlayDialogSound(playerid, response);
	if(!response) return true;
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_ARMY_LV || g_UniformOn[playerid] || g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER)
	{
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433) return    SendClientMessage(playerid,CGRADD,"Вы не в матовозе.");
		switch(listitem)
		{
			case 0:
				{
				//if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendMe(playerid,CGRADD,"Вам недоступна данная функция");
					if(!IsPlayerInSquare(playerid,-49.979476, 1695.982177, 414.020507, 2175.982177)) return    SendClientMessage(playerid,CGRADD,"Вы не на территории армии.");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] >=5000) return    SendClientMessage(playerid,CGRADD,"Фура уже загружена");
					SendClientMessage(playerid,TEAM_GROVE_COLOR,"Встаньте на красный маркер, чтобы заполнить грузовик материалами.");
					DisablePlayerCP(playerid);
					SetPlayerCP(playerid,335.9255,1994.7932,17.6406,8.0);
					g_ArmyMaterialsLoading[playerid] = 20;
					g_CheckpointActive[playerid] = false;
					return true;
				}
			case 1:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"В фуре нет материалов");
					if(!IsPlayerInSquare(playerid,-49.979476, 1695.982177, 414.020507, 2175.982177)) return    SendClientMessage(playerid,CGRADD,"Вы не на территории армии.");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] <= 0) return SendClientMessage(playerid, CGRADD, "В матовозе нет материалов.");
					g_MaterialsStorage[13] += g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)];//
					g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] =0;
					SendClientMessage(playerid, TEAM_GROVE_COLOR,"Материалы успешно выгружены на склад");
					g_CheckpointActive[playerid] = false;
					g_ArmyMaterialsLoading[playerid] = 0;
					DisablePlayerCP(playerid);
					return true;
				}
			case 2:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					DisablePlayerCP(playerid);
					SetPlayerCP(playerid,-1601.8774,309.4032,7.1875,6.0);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					g_ArmyMaterialsLoading[playerid] = 21;
					g_CheckpointActive[playerid] = false;
					return true;
				}
			case 4:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					DisablePlayerCP(playerid);
					SetPlayerCP(playerid,1529.8287,-1685.4963,5.8906,6.0);
					g_ArmyMaterialsLoading[playerid] = 31;
					g_CheckpointActive[playerid] = false;
					return true;
				}
			case 3:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,-309.4612,1537.7129,75.5625,6.0);
					g_ArmyMaterialsLoading[playerid] = 24;
					g_CheckpointActive[playerid] = false;
					return true;
				}//fbi
			case 5:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,-1607.2913,683.5955,-5.2422,6.0);
					g_ArmyMaterialsLoading[playerid] = 35;
					return true;
				}//sfpd
			case 7:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					Dialog_Show(playerid, Dialog:MaterialsToGangs);
					return true;
				}
			case 6:
				{
					if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_BIKER) return SendClientMessage(playerid,CGRADD,"Вам недоступна данная функция");
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,2292.0837,2458.9941,10.8203,6.0);
					g_ArmyMaterialsLoading[playerid] = 150;
					return true;
				}
			case 8:// Байкерам
				{
					if(g_VehicleArmyMaterials[GetPlayerVehicleID(playerid)] == 0) return    SendClientMessage(playerid,CGRADD,"Для начала загрузите фуру");
					g_CheckpointActive[playerid] = false;
					DisablePlayerCP(playerid);
					SendClientMessage(playerid, -1,"Место помечено на карте красной меткой");
					SetPlayerCP(playerid,-300.3926,1301.1877,53.6655,6.0);
					g_ArmyMaterialsLoading[playerid] = 160;
					return true;
				}
		}
	}
	return true;
}

CMD:lmenu(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE) return   SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");
	if(IsPlayerInWorkdayFaction(playerid)) { if(!g_OnDuty[playerid]) return SendClientMessage (playerid, CGRADD,  MSG_START_WORK_FIRST); }
	Dialog_Show(playerid, Dialog:LeaderMenu);
	return true;
}

CMD:fm(playerid, const params[]) // audit pawn.cmd
{
	if(IsPlayerInWorkdayFaction(playerid)) { if(!g_OnDuty[playerid]) return true;}
	if(IsPlayerInMafia(playerid)) return  callcmd::mafmenu(playerid, "");
	return true;
}

CMD:getgun(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new targetId;
	if(!IsPlayerInMafia(playerid))  return true;
	if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 6) return SendClientMessage(playerid,CGRADD,"Передать оружие можно только с 6 ранга");
	if(sscanf(params, "u", targetId)) return SendClientMessage(playerid,0x00D900C8, "- Подсказка:{FFFFFF} /getgun [ID]");
	if(!IsPlayerNearPlayer(6.0, playerid, targetId)) return	SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
	{
		case 6:
			{
				if (GetPlayerVirtualWorld(playerid) == 0)
				{
					if(!IsPlayerInRangeOfPoint(playerid, 6.0, 1257.1469, -792.7399, 1084.2344)) return SendClientMessage(playerid,CGRADD, "Необходимо находиться у бара на базе мафии");
					if(targetId!=playerid)
					{
						format(string, sizeof(string), "%s предложил(а) %s взять оружие со склада",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
						SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
					}
					Dialog_Open(targetId, Dialog:GetGunStorageA, DIALOG_STYLE_LIST, "{30C3F0}Взять оружие со склада:", "{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]", "Взять", BUTTON_CANCEL);
				}
			}
		case 5:
			{
				if(!IsPlayerInRangeOfPoint(playerid, 6.0, 968.8635, -46.3682, 1001.1172)) return SendClientMessage(playerid,CGRADD, "Необходимо находиться у бара на базе мафии");
				if(targetId!=playerid)
				{
					format(string, sizeof(string), "%s предложил(а) %s взять оружие со склада",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
					SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
				}
				Dialog_Open(targetId, Dialog:GetGunStorageB, DIALOG_STYLE_LIST, "{30C3F0}Взять оружие со склада:", "{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]", "Взять", BUTTON_CANCEL);
			}
		case 14:
			{
				if (GetPlayerVirtualWorld(playerid) == 1)// РМ
				{
					if(!IsPlayerInRangeOfPoint(playerid, 6.0, 1257.1469, -792.7399, 1084.2344)) return SendClientMessage(playerid,CGRADD, "Необходимо находиться у бара на базе мафии");
					if(targetId!=playerid)
					{
						format(string, sizeof(string), "%s предложил(а) %s взять оружие со склада",PLAYER_NAME(playerid) ,PLAYER_NAME(targetId));
						SendProximityMessage(20.0, playerid, string, CPURPLE,CPURPLE,CPURPLE,CPURPLE,CPURPLE);
					}
					Dialog_Open(targetId, Dialog:GetGunStorageC, DIALOG_STYLE_LIST, "{30C3F0}Взять оружие со склада:", "{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]", "Взять", BUTTON_CANCEL);
				}
			}
	}
	return true;
}

CMD:warehouse(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] !=F_NONE)
	{
		if(IsPlayerInWorkdayFaction(playerid)) { if(!g_OnDuty[playerid]) return true;}
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION])
		{
			case 19: format(string, sizeof(string), "На складе Армии ЛВ: %i из 80000 материалов", g_MaterialsStorage[13]);
			case 2: format(string, sizeof(string), "На складе FBI %i материалов", g_MaterialsStorage[4]);
			case 1: format(string, sizeof(string), "На складе LSPD%i из 50000 материалов", g_MaterialsStorage[1]);
			case 10: format(string, sizeof(string), "На складе SFPD %i из 50000 материалов", g_MaterialsStorage[2]);
			case 6: format(string, sizeof(string), "На складе вашей мафии %i из 50000 материалов", g_MaterialsStorage[5]);
			case 5: format(string, sizeof(string), "На складе вашей мафии %i из 50000 материалов", g_MaterialsStorage[7]);
			case 14: format(string, sizeof(string), "На складе вашей мафии %i из 50000 материалов", g_MaterialsStorage[6]);
			case 21: format(string, sizeof(string), "На складе LVPD %i из 50000 материалов", g_MaterialsStorage[3]);
			case 3: format(string, sizeof(string), "На складе Армии СФ: %i из 50000 материалов", g_MaterialsStorage[0]);
			case 12: format(string, sizeof(string), "На складе вашей банды %i материалов", g_MaterialsStorage[9]);
			case 13: format(string, sizeof(string), "На складе вашей банды %i материалов", g_MaterialsStorage[11]);
			case 15: format(string, sizeof(string), "На складе вашей банды %i материалов", g_MaterialsStorage[10]);
			case 17: format(string, sizeof(string), "На складе вашей банды %i материалов", g_MaterialsStorage[12]);
			case 18: format(string, sizeof(string), "На складе вашей банды %i материалов", g_MaterialsStorage[8]);
			case 4: format(string, sizeof(string), "На складе Байкеров %i из 50000 материалов", g_MaterialsStorage[14]);
		}
		SendClientMessage(playerid, CBLUEE, string);
	}
	return true;
}

CMD:duty(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[playerid][E_PLAYER_JOB] == JOB_HOTDOG)
	{
		if(!g_HasHotdogContract[playerid]) return SendClientMessage(playerid, CGRADD, "Нельзя работать без контракта");
		if(IsPlayerNearHotDogStand(playerid) || GetVehicleModel(GetPlayerVehicleID(playerid)) == 588)
		{
			if(!g_HotdogDuty[playerid])
			{
				SendClientMessage(playerid,CBLUEE,"Вы начали рабочий день");
				g_HotdogDuty[playerid] = true;
			}
			else
			{
				SendClientMessage(playerid,CBLUEE,"Рабочий день завершен. Деньги получите во время зарплаты.");
				g_HotdogDuty[playerid] = false;
				if(g_HasHotdogContract[playerid])
				{
					g_HotdogSellerPrice[playerid] = 0;
					g_HasHotdogContract[playerid] = false;
					SendClientMessage(playerid,CRED,"Вы разорвали контракт с {FFFFFF}%s",g_BusinessInfo[g_HotdogContract[playerid]][E_BUSINESS_NAME]);
					g_HotdogContract[playerid] = NO_TARGET;
					return true;
				}
			}
		}
		else return SendClientMessage(playerid,CGRADD,"Вы не у киоска / в машине продажи хотдогов.");
	}
	return true;
}

CMD:demote(playerid, const params[]) // audit pawn.cmd
{
	if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST);
	new targetId;
	if(sscanf(params, "u", targetId)) return  SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /demote [ID]");
	if(!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_IsLoggedIn[targetId] == false) return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);
	if(g_PlayerInfo[targetId][E_PLAYER_LEADER] >=1) return SendClientMessage(playerid, CGRADD, "Вы не можете понизить лидера организации.");
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_NONE && g_PlayerInfo[targetId][E_PLAYER_RANK] ==0) return SendClientMessage(playerid, CGRADD, "Игрок нигде состоит.");
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(g_PlayerInfo[playerid][E_PLAYER_LEADER] == F_GOVERNMENT)
	{
		if(!IsPlayerInStateFaction(targetId)) return SendClientMessage(playerid, CGRADD, "Игрок не принадлежит гос. организации");
		if(g_PlayerInfo[targetId][E_PLAYER_RANK] <=1) return SendClientMessage(playerid, CGRADD, "У игрока 1 ранг, увольнение невозможно.");
		g_PlayerInfo[targetId][E_PLAYER_RANK] -=1;
		SendClientMessage(targetId, CBLUEE, "Вы были понижены до %i ранга Губернатором %s",g_PlayerInfo[targetId][E_PLAYER_RANK],PLAYER_NAME(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы понизили %s до %i ранга.", PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_RANK]);
		return true;
	}
	else if(g_PlayerInfo[playerid][E_PLAYER_FACTION] == F_FBI  && g_PlayerInfo[playerid][E_PLAYER_RANK] >= 8)
	{
		if(g_PlayerInfo[targetId][E_PLAYER_RANK] >=12) return SendClientMessage(playerid, CGRADD, "Нельзя понизить/уволить игрока с 12 и выше рангом.");
		if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_FBI)  return SendClientMessage(playerid, CGRADD, "Данный игрок является агентом FBI.");
		if(!IsPlayerInPoliceOrArmy(targetId)) return SendClientMessage(playerid, CGRADD, "Игрок не армеец или полицейский");
		g_PlayerInfo[targetId][E_PLAYER_RANK] -=1;
		if(!IsPlayerInArmy(targetId))
		{
			if(g_PlayerInfo[targetId][E_PLAYER_FACTION] !=F_NONE && g_PlayerInfo[targetId][E_PLAYER_RANK] <=1)
			{
				g_PlayerInfo[targetId][E_PLAYER_UNIFORM_SKIN] = 287;
				g_PlayerInfo[targetId][E_PLAYER_RANK] = 3;
				g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_ARMY_LV;
				UpdateFactionMember(targetId);
				SendClientMessage(targetId, -1, "Вы были перенаправлены в армию.");
				RespawnPlayer(targetId);
				return true;
			}
		}
		if(g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_ARMY_SF && g_PlayerInfo[targetId][E_PLAYER_RANK] <=1 || g_PlayerInfo[targetId][E_PLAYER_FACTION] == F_ARMY_LV && g_PlayerInfo[targetId][E_PLAYER_RANK] <=1)
		{
			g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
			g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
			UpdateFactionMember(targetId);
			g_PlayerInfo[targetId][E_PLAYER_RANK] = 0;
			SetPlayerInterior(targetId, 0);
			SetPlayerArmourAC(targetId,0);
			g_OnDuty[targetId] = false;
			g_PlayerInfo[targetId][E_PLAYER_RANK_POINTS] = 0;
			ResetPlayerWeaponsAC(targetId);
			g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] = 0;
			RespawnPlayer(targetId);
			SendClientMessage(targetId, CBLUEE, "Вы были уволены из армии");
			SendClientMessage(playerid, CBLUEE, "%s был(а) уволен(а) из армию",PLAYER_NAME(targetId));
			return true;
		}
		SendClientMessage(targetId, CBLUEE, "Вы были понижены до %i ранга Агентом FBI %s",g_PlayerInfo[targetId][E_PLAYER_RANK],PLAYER_NAME(playerid));
		SendClientMessage(playerid, CBLUEE, "Вы понизили %s до %i ранга.", PLAYER_NAME(targetId),g_PlayerInfo[targetId][E_PLAYER_RANK]);
		return true;
	}
	else return SendClientMessage(playerid, CGRADD, "У вас недостаточно полномочий.");
}

CMD:uninviteme(playerid, const params[]) // audit pawn.cmd
{
	if(g_PlayerInfo[playerid][E_PLAYER_VIP] !=3) return SendClientMessage(playerid, CGRADD, "У вас нет статуса GOLD VIP.");
	if(g_PlayerInfo[playerid][E_PLAYER_FACTION] ==F_NONE) return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");
	new Float:posX, Float:posY, Float:posZ;
	GetPlayerPos(playerid, posX, posY, posZ);
	SetPlayerPosAC(playerid, posX, posY, posZ+5);
	g_PlayerInfo[playerid][E_PLAYER_FACTION] = F_NONE;
	g_PlayerInfo[playerid][E_PLAYER_LEADER] = 0;
	UpdateFactionMember(playerid);
	g_PlayerInfo[playerid][E_PLAYER_RANK] = 0;
	SetPlayerInterior(playerid, 0);
	SetPlayerArmourAC(playerid,0);
	SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
	g_OnDuty[playerid] = false;
	ResetPlayerWeaponsAC(playerid);
	RespawnPlayer(playerid);
	g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
	SendClientMessage(playerid, CBLUEE, "Вы добровольно уволились из организации");
	return true;
}

CMD:giverep(playerid, const params[]) // audit pawn.cmd
{
	new targetId;
	if (g_PlayerInfo[playerid][E_PLAYER_LEADER] == 0) return SendClientMessage(playerid, CGRADD, "Вы не лидер");
	new result[64];
	if(sscanf(params, "uS()[64]", targetId, result)) return	SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverep [ID] [Причина]");
	if (!IsPlayerConnected(targetId)) return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);
	if(g_PlayerInfo[targetId][E_PLAYER_FACTION] != g_PlayerInfo[playerid][E_PLAYER_FACTION]) return SendClientMessage(playerid, CGRADD, "Игрок не состоит в вашей организации");
	if(targetId == playerid) return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);
	if(!strlen(result)) return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverep [ID] [Причина]");
	SendClientMessage(playerid, CBLUEE, "Вы сделали выговор %s. Причина: {FFFFFF} %s",PLAYER_NAME(targetId),result);
	g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] +=1;
	SendClientMessage(targetId, CBLUEE, "Лидер: %s сделал вам выговор. Причина: {FFFFFF} %s",PLAYER_NAME(playerid),result);
	if(g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] >=3)
	{
		SendClientMessage(targetId, -1,  "Вы уволены из организации %s.",PLAYER_NAME(playerid));
		SendClientMessage(playerid, -1,"%s был(а) выгнан(а) из организации", PLAYER_NAME(targetId));
		g_PlayerInfo[targetId][E_PLAYER_FACTION] = F_NONE;
		g_OnDuty[targetId] = false;
		g_PlayerInfo[targetId][E_PLAYER_RANK] = 0;
		g_PlayerInfo[targetId][E_PLAYER_LEADER] = 0;
		UpdateFactionMember(targetId);
		g_PlayerInfo[targetId][E_PLAYER_JOB] = JOB_NONE;
		SetPlayerArmourAC(targetId,0);
		g_PlayerInfo[targetId][E_PLAYER_RANK_POINTS] = 0;
		ResetPlayerWeaponsAC(targetId);
		RemovePlayerFromVehicleAC(targetId);
		g_PlayerInfo[targetId][E_PLAYER_REPRIMANDS] = 0;
		RespawnPlayer(targetId);
	}
	return true;
}

CMD:members(playerid, const params[]) // audit pawn.cmd
{
	new string[160];
	new factionId;
	if(IsPlayerInWorkdayFaction(playerid)) { if(!g_OnDuty[playerid]) return SendClientMessage(playerid, CGRADD,  MSG_START_WORK_FIRST); }
	if (g_PlayerInfo[playerid][E_PLAYER_LEADER] != 0) factionId = g_PlayerInfo[playerid][E_PLAYER_LEADER];
	else if (g_PlayerInfo[playerid][E_PLAYER_FACTION] != F_NONE) factionId = g_PlayerInfo[playerid][E_PLAYER_FACTION];
	else return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");
	if(factionId <= F_NONE || factionId >= MAX_FACTIONS) return true;
	SendClientMessage(playerid, CBLUEE, "Члены организации Online:");
	new found;
	if(IsPlayerInWorkdayFaction(playerid))
	{
		SendClientMessage(playerid, 0xFF8000AA, "На работе:");
		foreach (new i : FactionMember[factionId])
		{
			if(g_OnDuty[i])
			{
				format(string, sizeof(string), "");
				if (g_PlayerInfo[i][E_PLAYER_LEADER] == factionId) format(string, sizeof(string), "- Лидер: %s [%s] [%i / 3]",PLAYER_NAME(i),FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]);
				else if (g_PlayerInfo[i][E_PLAYER_FACTION] == factionId)  format(string, sizeof(string), "- %s ранг: %i [%s] [%i / 3]",PLAYER_NAME(i), g_PlayerInfo[i][E_PLAYER_RANK],FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]);
				if (strlen(string) > 1) SendClientMessage(playerid, 0xFFA042AA, string);
			}
		}
		SendClientMessage(playerid, -1, "Не на работе:");
		foreach (new i : FactionMember[factionId])
		{
			if(!g_OnDuty[i])
			{
				format(string, sizeof(string), "");
				if (g_PlayerInfo[i][E_PLAYER_LEADER] == factionId) format(string, sizeof(string), "- Лидер: %s [%s]",PLAYER_NAME(i),FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]);
				else if (g_PlayerInfo[i][E_PLAYER_FACTION] == factionId) format(string, sizeof(string), "- %s ранг: %i [%s] [%i / 3]",PLAYER_NAME(i), g_PlayerInfo[i][E_PLAYER_RANK],FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]);
				if (strlen(string) > 1) SendClientMessage(playerid, -1, string);
			}
		}
	}
	else
	{
		foreach (new i : FactionMember[factionId])
		{
			format(string, sizeof(string), "");
			if (g_PlayerInfo[i][E_PLAYER_LEADER] == factionId) { format(string, sizeof(string), "- Лидер: %s [%s] [%i / 3]",PLAYER_NAME(i),FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]); found++;}
			else if (g_PlayerInfo[i][E_PLAYER_FACTION] == factionId) { format(string, sizeof(string), "- %s ранг: %i [%s] [%i / 3]",PLAYER_NAME(i), g_PlayerInfo[i][E_PLAYER_RANK],FormatDuration(g_PlayerInfo[i][E_PLAYER_FACTION_TIME]),g_PlayerInfo[i][E_PLAYER_REPRIMANDS]); found++;}
			if (strlen(string) > 1) SendClientMessage(playerid, 0xFFA042AA, string);
		}
		SendClientMessage(playerid, -1, "Всего: {F3FF05}%i {FFFFFF}человек(а)",found);
	}
	return true;
}

//-------------------------------------------- Работа с файлами ----------------
stock LoadSettings() // audit mysql
{
	ServerData_GetInt("news_advert_price", g_NewsAdvertPrice);
	ServerData_GetInt("raw_materials_0", g_RawMaterials[0]);
	ServerData_GetInt("tax_rate", g_TaxRate);
	ServerData_GetInt("raw_materials_1", g_RawMaterials[1]);
	ServerData_GetInt("drugs_price", g_DrugsPrice);
	ServerData_GetInt("hospital_price", g_HospitalPrice);
	ServerData_GetInt("news_call_price", g_NewsCallPrice);
	ServerData_GetInt("mafia_diplomacy_0", g_MafiaDiplomacy[0]);
	ServerData_GetInt("mafia_diplomacy_1", g_MafiaDiplomacy[1]);
	ServerData_GetInt("mafia_diplomacy_2", g_MafiaDiplomacy[2]);
	ServerData_GetInt("registered_players", g_RegisteredPlayerCount);
	print("- settings loaded");
	return true;
}

stock SaveSettings() // audit mysql
{
	ServerData_SetInt("registered_players", g_RegisteredPlayerCount);
	ServerData_SetInt("drugs_price", g_DrugsPrice);
	ServerData_SetInt("hospital_price", g_HospitalPrice);
	ServerData_SetInt("news_call_price", g_NewsCallPrice);
	ServerData_SetInt("news_advert_price", g_NewsAdvertPrice);
	ServerData_SetInt("raw_materials_0", g_RawMaterials[0]);
	ServerData_SetInt("tax_rate", g_TaxRate);
	ServerData_SetInt("raw_materials_1", g_RawMaterials[1]);
	ServerData_SetInt("mafia_diplomacy_0", g_MafiaDiplomacy[0]);
	ServerData_SetInt("mafia_diplomacy_1", g_MafiaDiplomacy[1]);
	ServerData_SetInt("mafia_diplomacy_2", g_MafiaDiplomacy[2]);
	print("- settings saved");
	return true;
}

stock LoadFactionBanks() // audit mysql
{
	ServerData_GetInt("faction_bank_0", g_FactionBank[0]);
	ServerData_GetInt("faction_bank_1", g_FactionBank[1]);
	ServerData_GetInt("faction_bank_2", g_FactionBank[2]);
	ServerData_GetInt("faction_bank_3", g_FactionBank[3]);
	ServerData_GetInt("faction_bank_4", g_FactionBank[4]);
	ServerData_GetInt("faction_bank_5", g_FactionBank[5]);
	ServerData_GetInt("faction_bank_6", g_FactionBank[6]);
	ServerData_GetInt("faction_bank_7", g_FactionBank[7]);
	ServerData_GetInt("faction_bank_8", g_FactionBank[8]);
	ServerData_GetInt("mafia_bank_0", g_MafiaBank[0]);
	ServerData_GetInt("mafia_bank_1", g_MafiaBank[1]);
	ServerData_GetInt("mafia_bank_2", g_MafiaBank[2]);
	print("- faction banks loaded");
	return true;
}

stock LoadMaterials() // audit mysql
{
	ServerData_GetInt("materials_13", g_MaterialsStorage[13]);
	ServerData_GetInt("materials_0", g_MaterialsStorage[0]);
	ServerData_GetInt("materials_8", g_MaterialsStorage[8]);
	ServerData_GetInt("materials_9", g_MaterialsStorage[9]);
	ServerData_GetInt("materials_12", g_MaterialsStorage[12]);
	ServerData_GetInt("materials_11", g_MaterialsStorage[11]);
	ServerData_GetInt("materials_10", g_MaterialsStorage[10]);
	ServerData_GetInt("materials_1", g_MaterialsStorage[1]);
	ServerData_GetInt("materials_4", g_MaterialsStorage[4]);
	ServerData_GetInt("materials_5", g_MaterialsStorage[5]);
	ServerData_GetInt("materials_6", g_MaterialsStorage[6]);
	ServerData_GetInt("materials_7", g_MaterialsStorage[7]);
	ServerData_GetInt("materials_2", g_MaterialsStorage[2]);
	ServerData_GetInt("materials_3", g_MaterialsStorage[3]);
	ServerData_GetInt("materials_14", g_MaterialsStorage[14]);
	print("- materials loaded");
	return true;
}

stock SaveFactionBanks() // audit mysql
{
	ServerData_SetInt("faction_bank_0", g_FactionBank[0]);
	ServerData_SetInt("faction_bank_1", g_FactionBank[1]);
	ServerData_SetInt("faction_bank_2", g_FactionBank[2]);
	ServerData_SetInt("faction_bank_3", g_FactionBank[3]);
	ServerData_SetInt("faction_bank_4", g_FactionBank[4]);
	ServerData_SetInt("faction_bank_5", g_FactionBank[5]);
	ServerData_SetInt("faction_bank_6", g_FactionBank[6]);
	ServerData_SetInt("faction_bank_7", g_FactionBank[7]);
	ServerData_SetInt("faction_bank_8", g_FactionBank[8]);
	ServerData_SetInt("mafia_bank_0", g_MafiaBank[0]);
	ServerData_SetInt("mafia_bank_1", g_MafiaBank[1]);
	ServerData_SetInt("mafia_bank_2", g_MafiaBank[2]);
	print("- faction banks saved");
	return true;
}

stock SaveMaterials() // audit mysql
{
	ServerData_SetInt("materials_13", g_MaterialsStorage[13]);
	ServerData_SetInt("materials_0", g_MaterialsStorage[0]);
	ServerData_SetInt("materials_8", g_MaterialsStorage[8]);
	ServerData_SetInt("materials_9", g_MaterialsStorage[9]);
	ServerData_SetInt("materials_12", g_MaterialsStorage[12]);
	ServerData_SetInt("materials_11", g_MaterialsStorage[11]);
	ServerData_SetInt("materials_10", g_MaterialsStorage[10]);
	ServerData_SetInt("materials_1", g_MaterialsStorage[1]);
	ServerData_SetInt("materials_4", g_MaterialsStorage[4]);
	ServerData_SetInt("materials_5", g_MaterialsStorage[5]);
	ServerData_SetInt("materials_6", g_MaterialsStorage[6]);
	ServerData_SetInt("materials_7", g_MaterialsStorage[7]);
	ServerData_SetInt("materials_2", g_MaterialsStorage[2]);
	ServerData_SetInt("materials_3", g_MaterialsStorage[3]);
	ServerData_SetInt("materials_14", g_MaterialsStorage[14]);
	print("- materials saved");
	return true;
}

stock IsPlayerInWorkdayFaction(playerid)
{
	switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case 11 ,2,1,19 ,3,7,22,9,16,20: return true;  }
	return false;
}

stock IsPlayerInStateFaction(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(g_PlayerInfo[playerid][E_PLAYER_FACTION]) { case F_LSPD , F_GOVERNMENT, F_FBI,F_SFPD ,F_ARMY_LV,F_ARMY_SF,F_LVPD,F_MEDICS,F_INSTRUCTORS: return true;  }
	}
	return false;
}

stock GivePlayerRankPoint(playerid)
{
	if(IsPlayerInArmy(playerid))
	{
		if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 3 && g_PlayerInfo[playerid][E_PLAYER_RANK] * 10)
		{
			g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] +=1;
			GameTextForPlayer(playerid, "~p~Respect: ~b~%i / %i", 5000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS], g_PlayerInfo[playerid][E_PLAYER_RANK] * 10);
			if(g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] >=g_PlayerInfo[playerid][E_PLAYER_RANK] * 10)
			{
				g_PlayerInfo[playerid][E_PLAYER_RANK] +=1;
				g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
			}
		}
		return true;
	}
	else if(IsPlayerInGang(playerid))
	{
		if(g_PlayerInfo[playerid][E_PLAYER_RANK] < 2 && g_PlayerInfo[playerid][E_PLAYER_RANK] * 10)
		{
			g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] +=1;
			GameTextForPlayer(playerid, "~p~Respect: ~b~%i / %i", 5000, GAME_TEXT_SUBTITLE, g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS], g_PlayerInfo[playerid][E_PLAYER_RANK] * 10);
			if(g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] >=g_PlayerInfo[playerid][E_PLAYER_RANK] * 10)
			{
				g_PlayerInfo[playerid][E_PLAYER_RANK] +=1;
				g_PlayerInfo[playerid][E_PLAYER_RANK_POINTS] = 0;
			}
		}
	}
	return true;
}

stock SendTeamMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(IsPlayerInStateFaction(i))
		{
			SendClientMessage(i, color, string);
		}
	}
	return true;
}

stock SendRadioMessage(faction, color, const string[])
{
	if(faction <= F_NONE || faction >= MAX_FACTIONS) return false;
	foreach (new i : FactionMember[faction])
	{
		if(g_IsLoggedIn[i]) SendClientMessage(i, color, string);
	}
	return true;
}

stock SendJobMessage(job, color, const string[])
{
	foreach (new i : Player)
	{
		if(g_PlayerInfo[i][E_PLAYER_JOB] == JOB_TAXI && g_TransportDuty[i] == 0) continue;
		if(g_PlayerInfo[i][E_PLAYER_JOB] == job)
		{
			SendClientMessage(i, color, string);
		}
	}
	return true;
}

stock SendFactionMessage(faction, color, const string[])
{
	if(faction <= F_NONE || faction >= MAX_FACTIONS) return false;
	foreach (new i : FactionMember[faction])
	{
		if(g_IsLoggedIn[i] && !g_FactionChatDisabled[i]) SendClientMessage(i, color, string);
	}
	return true;
}
