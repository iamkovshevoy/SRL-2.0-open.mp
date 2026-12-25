#if defined _srl_faction_common_included
	#endinput
#endif
#define _srl_faction_common_included

#include <YSI_Coding\y_hooks>



hook OnPlayerPickUpDynPickup(playerid, pickupid)
{
	if(pickupid >= duty_pickup[0])
	{
		if(pickupid <= duty_pickup[7])
		{
			if(player_info[playerid][pd_faction] == F_NONE)
				return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");


			if(!IsPlayerInWorkdayFaction(playerid))
				return 1;

			else if(pickupid == duty_pickup[0] && player_info[playerid][pd_faction] != F_ARMY_SF)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_IN_ARMY_SF);

			else if(pickupid == duty_pickup[1] && player_info[playerid][pd_faction] != F_ARMY_LV)
				return SendClientMessage(playerid, CGRADD, "Вы не состоите в Армии ЛВ");

			else if(pickupid == duty_pickup[2] && player_info[playerid][pd_faction] != F_INSTRUCTORS)
				return SendClientMessage(playerid, CGRADD, "Вы не работаете в автошколе");

			else if(pickupid == duty_pickup[3] && player_info[playerid][pd_faction] != F_GOVERNMENT)
				return SendClientMessage(playerid, CGRADD, "Вы не работаете в мэрии");

			else if(pickupid == duty_pickup[4] && player_info[playerid][pd_faction] != F_MEDICS)
				return SendClientMessage(playerid, CGRADD, "Вы не работаете в МЧС");

			else if(pickupid == duty_pickup[5] && player_info[playerid][pd_faction] != F_SF_NEWS)
				return SendClientMessage(playerid, CGRADD, "Вы не работаете в SA News");

			else if(pickupid == duty_pickup[6] && player_info[playerid][pd_faction] != F_LSPD)
				return SendClientMessage(playerid, CGRADD, "Вы не работаете в LSPD");

			else if(pickupid == duty_pickup[7])
			{
				if(player_info[playerid][pd_faction] != F_FBI)
					return SendClientMessage(playerid, CGRADD, "Вы не работаете в FBI");
			}


			if(!on_duty[playerid])
			{
				return Dialog_Open(
					playerid,
					Dialog:ChangingRoom,
					DIALOG_STYLE_MSGBOX,
					"{30C3F0}Раздевалка:",
					"{FFFFFF}Вы хотите {53FF19}начать {FFFFFF}рабочий день?",
					BUTTON_YES,
					BUTTON_NO
				);
			}
			else
			{
				return Dialog_Open(
					playerid,
					Dialog:ChangingRoom,
					DIALOG_STYLE_MSGBOX,
					"{30C3F0}Раздевалка:",
					"{FFFFFF}Вы хотите {FF0303}завершить {FFFFFF}рабочий день?",
					BUTTON_YES,
					BUTTON_NO
				);
			}
		}
	}

	return 1;
}


hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);

	if(menu == skin_select_menu[0])
	{
		switch(row)
		{
			case 1:
			{
				switch(skin_select_faction[playerid])
				{
					case 1, 10, 21:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 280);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 281);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 282);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 283);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 284);


								skin_select_index[playerid] = 6;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 285);


								skin_select_index[playerid] = 7;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 288);


								skin_select_index[playerid] = 8;
							}

							case 8:
							{
								SetPlayerSkin(playerid, 76);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 2:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 286);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 163);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 164);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 165);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 166);


								skin_select_index[playerid] = 6;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 141);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 3, 19:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 287);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 191);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 4:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 100);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 247);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 246);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 248);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 5:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 223);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 124);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 46);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 298);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 6:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 120);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 123);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 169);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 186);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 117);


								skin_select_index[playerid] = 6;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 118);


								skin_select_index[playerid] = 7;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 208);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 7:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 57);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 150);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 98);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 187);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 147);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 8:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 171);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 11);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 172);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 9:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 250);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 261);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 211);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 217);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 11:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 59);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 150);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 240);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 189);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 12:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 102);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 103);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 104);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 195);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 13:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 108);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 109);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 110);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 190);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 14:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 112);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 111);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 125);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 272);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 192);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 15:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 105);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 106);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 107);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 269);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 270);


								skin_select_index[playerid] = 6;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 271);


								skin_select_index[playerid] = 7;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 56);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 17:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 114);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 115);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 116);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 41);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 18:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 173);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 174);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 175);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 226);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case F_MEDICS:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 276);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 219);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 274);


								skin_select_index[playerid] = 4;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 275);


								skin_select_index[playerid] = 5;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 70);


								skin_select_index[playerid] = 1;
							}
						}
					}
				}


				invite_skin[playerid] = GetPlayerSkin(playerid);


				ShowMenuForPlayer(skin_select_menu[0], playerid);
			}

			case 2:
				ShowMenuForPlayer(skin_select_menu[1], playerid);

			case 3:
			{
				HideMenuForPlayer(skin_select_menu[0], playerid);
				HideMenuForPlayer(skin_select_menu[1], playerid);


				player_info[playerid][pd_uniform_skin] = invite_skin[playerid];
				skin_select_index[playerid] = 0;
				skin_select_faction[playerid] = 0;
				player_info[playerid][pd_job] = JOB_NONE;


				TogglePlayerControllable(playerid, true);


				if(IsPlayerInWorkdayFaction(playerid))
				{
					if(on_duty[playerid])
						SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
				}


				if(IsPlayerInWorkdayFaction(playerid))
				{
					if(!on_duty[playerid])
						SetPlayerActiveSkin(playerid);
				}


				if(!IsPlayerInWorkdayFaction(playerid))
					SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);


				SetPlayerVirtualWorld(playerid, 0);
				SetCameraBehindPlayer(playerid);
				SetPlayerInterior(playerid, 0);


				pickup_checkpoint[playerid] = 0;
				army_uniform[playerid] = false;


				if(invite_spawn[playerid])
				{
					RespawnPlayer(playerid);

					return 1;
				}


				if(GetPlayerInterior(playerid) == 15)
				{
					SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
					SetPlayerFacingAngle(playerid, 348.2888);
				}
				else
				{
					SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
					SetPlayerFacingAngle(playerid, 101.4322);
				}
			}
		}

		return 1;
	}

	else if(menu == skin_select_menu[1])
	{
		switch(row)
		{
			case 1:
			{
				switch(skin_select_faction[playerid])
				{
					case 1, 10, 21:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 280);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 281);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 282);


								skin_select_index[playerid] = 4;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 283);


								skin_select_index[playerid] = 5;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 284);


								skin_select_index[playerid] = 6;
							}

							case 8:
							{
								SetPlayerSkin(playerid, 285);


								skin_select_index[playerid] = 7;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 288);


								skin_select_index[playerid] = 8;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 76);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 2:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 286);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 163);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 164);


								skin_select_index[playerid] = 4;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 165);


								skin_select_index[playerid] = 5;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 166);


								skin_select_index[playerid] = 6;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 141);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 3, 19:
					{
						switch(skin_select_index[playerid])
						{
							case 1:
							{
								SetPlayerSkin(playerid, 287);


								skin_select_index[playerid] = 2;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 191);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 4:
					{
						switch(skin_select_index[playerid])
						{
							case 4:
							{
								SetPlayerSkin(playerid, 246);


								skin_select_index[playerid] = 3;
							}

							case 3:
							{
								SetPlayerSkin(playerid, 100);


								skin_select_index[playerid] = 2;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 247);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 248);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 5:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 223);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 124);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 46);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 298);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 6:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 120);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 123);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 169);


								skin_select_index[playerid] = 4;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 186);


								skin_select_index[playerid] = 5;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 117);


								skin_select_index[playerid] = 6;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 118);


								skin_select_index[playerid] = 7;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 208);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 7:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 57);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 150);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 98);


								skin_select_index[playerid] = 4;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 187);


								skin_select_index[playerid] = 5;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 147);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 8:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 171);


								skin_select_index[playerid] = 2;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 11);


								skin_select_index[playerid] = 3;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 172);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 9:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 250);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 261);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 211);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 217);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 11:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 59);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 150);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 240);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 189);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 12:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 102);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 103);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 104);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 195);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 13:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 108);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 109);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 110);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 190);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 14:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 112);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 111);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 125);


								skin_select_index[playerid] = 4;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 272);


								skin_select_index[playerid] = 5;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 192);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 15:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 105);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 106);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 107);


								skin_select_index[playerid] = 4;
							}

							case 6:
							{
								SetPlayerSkin(playerid, 269);


								skin_select_index[playerid] = 5;
							}

							case 7:
							{
								SetPlayerSkin(playerid, 270);


								skin_select_index[playerid] = 6;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 271);


								skin_select_index[playerid] = 7;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 56);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 17:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 114);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 115);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 116);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 41);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case 18:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 173);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 174);


								skin_select_index[playerid] = 3;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 175);


								skin_select_index[playerid] = 4;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 226);


								skin_select_index[playerid] = 1;
							}
						}
					}

					case F_MEDICS:
					{
						switch(skin_select_index[playerid])
						{
							case 3:
							{
								SetPlayerSkin(playerid, 276);


								skin_select_index[playerid] = 2;
							}

							case 4:
							{
								SetPlayerSkin(playerid, 219);


								skin_select_index[playerid] = 3;
							}

							case 5:
							{
								SetPlayerSkin(playerid, 274);


								skin_select_index[playerid] = 4;
							}

							case 1:
							{
								SetPlayerSkin(playerid, 275);


								skin_select_index[playerid] = 5;
							}

							case 2:
							{
								SetPlayerSkin(playerid, 70);


								skin_select_index[playerid] = 1;
							}
						}
					}
				}


				invite_skin[playerid] = GetPlayerSkin(playerid);


				ShowMenuForPlayer(skin_select_menu[1], playerid);
			}

			case 2:
				ShowMenuForPlayer(skin_select_menu[0], playerid);

			case 3:
			{
				HideMenuForPlayer(skin_select_menu[1], playerid);
				HideMenuForPlayer(skin_select_menu[0], playerid);


				player_info[playerid][pd_uniform_skin] = invite_skin[playerid];
				skin_select_index[playerid] = 0;
				skin_select_faction[playerid] = 0;
				player_info[playerid][pd_job] = JOB_NONE;


				TogglePlayerControllable(playerid, true);


				if(IsPlayerInWorkdayFaction(playerid))
				{
					if(on_duty[playerid])
						SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
				}


				if(IsPlayerInWorkdayFaction(playerid))
				{
					if(!on_duty[playerid])
						SetPlayerActiveSkin(playerid);
				}


				if(!IsPlayerInWorkdayFaction(playerid))
					SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);


				SetPlayerVirtualWorld(playerid, 0);
				SetCameraBehindPlayer(playerid);
				SetPlayerInterior(playerid, 0);


				pickup_checkpoint[playerid] = 0;
				army_uniform[playerid] = false;


				if(invite_spawn[playerid])
				{
					RespawnPlayer(playerid);

					return 1;
				}


				if(GetPlayerInterior(playerid) == 15)
				{
					SetPlayerPosAC(playerid, 2244.3115, -1663.4633, 15.4766);
					SetPlayerFacingAngle(playerid, 348.2888);
				}
				else
				{
					SetPlayerPosAC(playerid, 458.0936, -1501.5496, 31.0372);
					SetPlayerFacingAngle(playerid, 101.4322);
				}
			}
		}
	}

	return 1;
}


hook OnSpawnReset(playerid)
{
	if(skin_select_faction[playerid] != 0)
	{
		HideMenuForPlayer(skin_select_menu[0], playerid);
		HideMenuForPlayer(skin_select_menu[1], playerid);
	}


	skin_select_faction[playerid] = 0;
	invite_spawn[playerid] = false;


	return 1;
}


hook OnPlayerSecond(playerid)
{
	if(player_info[playerid][pd_faction] > 0)
		player_info[playerid][pd_faction_time]++;

	return 1;
}



stock LoadSettings()
{
	ServerData_GetInt("news_advert_price", sfnews_advert_price);
	ServerData_GetInt("raw_materials_0", raw_materials[0]);
	ServerData_GetInt("tax_rate", tax_rate);
	ServerData_GetInt("raw_materials_1", raw_materials[1]);
	ServerData_GetInt("drugs_price", drugs_price);
	ServerData_GetInt("hospital_price", hospital_price);
	ServerData_GetInt("news_call_price", sfnews_call_price);
	ServerData_GetInt("mafia_diplomacy_0", mafia_diplomacy[0]);
	ServerData_GetInt("mafia_diplomacy_1", mafia_diplomacy[1]);
	ServerData_GetInt("mafia_diplomacy_2", mafia_diplomacy[2]);
	ServerData_GetInt("registered_players", registered_player_count);
	print("- settings loaded");

	return 1;
}


stock SaveSettings()
{
	ServerData_SetInt("registered_players", registered_player_count);
	ServerData_SetInt("drugs_price", drugs_price);
	ServerData_SetInt("hospital_price", hospital_price);
	ServerData_SetInt("news_call_price", sfnews_call_price);
	ServerData_SetInt("news_advert_price", sfnews_advert_price);
	ServerData_SetInt("raw_materials_0", raw_materials[0]);
	ServerData_SetInt("tax_rate", tax_rate);
	ServerData_SetInt("raw_materials_1", raw_materials[1]);
	ServerData_SetInt("mafia_diplomacy_0", mafia_diplomacy[0]);
	ServerData_SetInt("mafia_diplomacy_1", mafia_diplomacy[1]);
	ServerData_SetInt("mafia_diplomacy_2", mafia_diplomacy[2]);
	print("- settings saved");

	return 1;
}


stock LoadFactionBanks()
{
	ServerData_GetInt("faction_bank_0", faction_bank[0]);
	ServerData_GetInt("faction_bank_1", faction_bank[1]);
	ServerData_GetInt("faction_bank_2", faction_bank[2]);
	ServerData_GetInt("faction_bank_3", faction_bank[3]);
	ServerData_GetInt("faction_bank_4", faction_bank[4]);
	ServerData_GetInt("faction_bank_5", faction_bank[5]);
	ServerData_GetInt("faction_bank_6", faction_bank[6]);
	ServerData_GetInt("faction_bank_7", faction_bank[7]);
	ServerData_GetInt("faction_bank_8", faction_bank[8]);
	ServerData_GetInt("mafia_bank_0", mafia_bank[0]);
	ServerData_GetInt("mafia_bank_1", mafia_bank[1]);
	ServerData_GetInt("mafia_bank_2", mafia_bank[2]);
	print("- faction banks loaded");

	return 1;
}


stock LoadMaterials()
{
	ServerData_GetInt("materials_13", materials_storage[13]);
	ServerData_GetInt("materials_0", materials_storage[0]);
	ServerData_GetInt("materials_8", materials_storage[8]);
	ServerData_GetInt("materials_9", materials_storage[9]);
	ServerData_GetInt("materials_12", materials_storage[12]);
	ServerData_GetInt("materials_11", materials_storage[11]);
	ServerData_GetInt("materials_10", materials_storage[10]);
	ServerData_GetInt("materials_1", materials_storage[1]);
	ServerData_GetInt("materials_4", materials_storage[4]);
	ServerData_GetInt("materials_5", materials_storage[5]);
	ServerData_GetInt("materials_6", materials_storage[6]);
	ServerData_GetInt("materials_7", materials_storage[7]);
	ServerData_GetInt("materials_2", materials_storage[2]);
	ServerData_GetInt("materials_3", materials_storage[3]);
	ServerData_GetInt("materials_14", materials_storage[14]);
	print("- materials loaded");

	return 1;
}


stock SaveFactionBanks()
{
	ServerData_SetInt("faction_bank_0", faction_bank[0]);
	ServerData_SetInt("faction_bank_1", faction_bank[1]);
	ServerData_SetInt("faction_bank_2", faction_bank[2]);
	ServerData_SetInt("faction_bank_3", faction_bank[3]);
	ServerData_SetInt("faction_bank_4", faction_bank[4]);
	ServerData_SetInt("faction_bank_5", faction_bank[5]);
	ServerData_SetInt("faction_bank_6", faction_bank[6]);
	ServerData_SetInt("faction_bank_7", faction_bank[7]);
	ServerData_SetInt("faction_bank_8", faction_bank[8]);
	ServerData_SetInt("mafia_bank_0", mafia_bank[0]);
	ServerData_SetInt("mafia_bank_1", mafia_bank[1]);
	ServerData_SetInt("mafia_bank_2", mafia_bank[2]);
	print("- faction banks saved");

	return 1;
}


stock SaveMaterials()
{
	ServerData_SetInt("materials_13", materials_storage[13]);
	ServerData_SetInt("materials_0", materials_storage[0]);
	ServerData_SetInt("materials_8", materials_storage[8]);
	ServerData_SetInt("materials_9", materials_storage[9]);
	ServerData_SetInt("materials_12", materials_storage[12]);
	ServerData_SetInt("materials_11", materials_storage[11]);
	ServerData_SetInt("materials_10", materials_storage[10]);
	ServerData_SetInt("materials_1", materials_storage[1]);
	ServerData_SetInt("materials_4", materials_storage[4]);
	ServerData_SetInt("materials_5", materials_storage[5]);
	ServerData_SetInt("materials_6", materials_storage[6]);
	ServerData_SetInt("materials_7", materials_storage[7]);
	ServerData_SetInt("materials_2", materials_storage[2]);
	ServerData_SetInt("materials_3", materials_storage[3]);
	ServerData_SetInt("materials_14", materials_storage[14]);
	print("- materials saved");

	return 1;
}


stock IsPlayerInWorkdayFaction(playerid)
{
	switch(player_info[playerid][pd_faction])
	{
		case 11, 2, 1, 19, 3, 7, 22, 9, 16, 20:
			return 1;
	}

	return 0;
}


stock IsPlayerInStateFaction(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		switch(player_info[playerid][pd_faction])
		{
			case F_LSPD, F_GOVERNMENT, F_FBI, F_SFPD, F_ARMY_LV, F_ARMY_SF, F_LVPD, F_MEDICS, F_INSTRUCTORS:
				return 1;
		}
	}

	return 0;
}


stock GivePlayerRankPoint(playerid)
{
	if(IsPlayerInArmy(playerid))
	{
		if(player_info[playerid][pd_rank] < 3)
		{
			if(player_info[playerid][pd_rank] * 10)
			{
				player_info[playerid][pd_rank_points] += 1;

				GameTextForPlayer(
					playerid,
					"~p~Respect: ~b~%i / %i",
					5000,
					GAME_TEXT_SUBTITLE,
					player_info[playerid][pd_rank_points],
					player_info[playerid][pd_rank] * 10
				);

				if(player_info[playerid][pd_rank_points] >= player_info[playerid][pd_rank] * 10)
				{
					player_info[playerid][pd_rank] += 1;
					player_info[playerid][pd_rank_points] = 0;
				}
			}
		}

		return 1;
	}

	else if(IsPlayerInGang(playerid))
	{
		if(player_info[playerid][pd_rank] < 2)
		{
			if(player_info[playerid][pd_rank] * 10)
			{
				player_info[playerid][pd_rank_points] += 1;

				GameTextForPlayer(
					playerid,
					"~p~Respect: ~b~%i / %i",
					5000,
					GAME_TEXT_SUBTITLE,
					player_info[playerid][pd_rank_points],
					player_info[playerid][pd_rank] * 10
				);

				if(player_info[playerid][pd_rank_points] >= player_info[playerid][pd_rank] * 10)
				{
					player_info[playerid][pd_rank] += 1;
					player_info[playerid][pd_rank_points] = 0;
				}
			}
		}
	}

	return 1;
}


stock SendTeamMessage(color, const string[])
{
	foreach(new i : Player)
	{
		if(IsPlayerInStateFaction(i))
			SendClientMessage(i, color, string);
	}

	return 1;
}


stock SendRadioMessage(faction, color, const string[])
{
	if(faction <= F_NONE || faction >= MAX_FACTIONS)
		return 0;


	foreach(new i : FactionMember[faction])
	{
		if(is_logged_in[i])
			SendClientMessage(i, color, string);
	}


	return 1;
}


stock SendJobMessage(job, color, const string[])
{
	foreach(new i : Player)
	{
		if(player_info[i][pd_job] == JOB_TAXI)
		{
			if(transport_duty[i] == 0)
				continue;
		}


		if(player_info[i][pd_job] == job)
			SendClientMessage(i, color, string);
	}

	return 1;
}


stock SendFactionMessage(faction, color, const string[])
{
	if(faction <= F_NONE || faction >= MAX_FACTIONS)
		return 0;


	foreach(new i : FactionMember[faction])
	{
		if(!is_logged_in[i])
			continue;


		if(faction_chat_disabled[i])
			continue;


		SendClientMessage(i, color, string);
	}


	return 1;
}



DialogResponse:FracInviteVictim(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(response)
	{
		if(invite_offer[playerid] == NO_TARGET)
			return 1;


		ResetPlayerWeaponsAC(playerid);


		player_info[playerid][pd_faction] = invite_offer[playerid];
		player_info[playerid][pd_rank] = 1;
		player_info[playerid][pd_leader] = 0;


		UpdateFactionMember(playerid);
		SendClientMessage(playerid, -1, "Выберите вид своего игрока:");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, 0xFFFF53AA, "Используйте клавишу: {15FF00}'Вверх, Вниз' (W,S по умолчанию)");
		SetPlayerInterior(playerid, 5);


		player_info[playerid][pd_uniform_skin] = invite_skin[playerid];

		SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
		ShowMenuForPlayer(skin_select_menu[0], playerid);
		SetPlayerPosAC(playerid, 222.3489, -8.5845, 1002.2109);
		SetPlayerFacingAngle(playerid, 266.7302);
		SetPlayerCameraPos(playerid, 222.3489 + 3, -8.5845, 1002.2109);
		SetPlayerCameraLookAt(playerid, 222.3489, -8.5845, 1002.2109);
		TogglePlayerControllable(playerid, false);


		invite_spawn[playerid] = true;
		skin_select_faction[playerid] = player_info[playerid][pd_faction];
		skin_select_index[playerid] = 2;

		new skin = 2 + random(100);

		SetPlayerVirtualWorld(playerid, skin);
		SetPlayerArmourAC(playerid, 0);


		return 1;
	}
	else
	{
		invite_skin[playerid] = 0;
		invite_offer[playerid] = NO_TARGET;

		return 1;
	}
}


DialogResponse:ChangingRoom(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(!on_duty[playerid])
	{
		on_duty[playerid] = true;


		SendClientMessage(playerid, CBLUEE, "Рабочий день начат");
		SetPlayerSkin(playerid, player_info[playerid][pd_uniform_skin]);
		RemovePlayerAttachedObject(playerid, 3);
	}
	else
	{
		SendClientMessage(playerid, CBLUEE, "Рабочий день окончен");


		on_duty[playerid] = false;


		if(player_info[playerid][pd_skin][2] == 1)
			SetPlayerSkin(playerid, player_info[playerid][pd_skin][0]);


		if(player_info[playerid][pd_skin][2] == 2)
			SetPlayerSkin(playerid, player_info[playerid][pd_skin][1]);
	}


	return 1;
}


DialogResponse:GetGunStorageA(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		gun,
		ammo;

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(materials_storage[5] < 40)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 24;
			ammo = 14;
			materials_storage[5] -= 40;
		}

		case 1:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[5] < 30)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 25;
			ammo = 25;
			materials_storage[5] -= 30;
		}

		case 2:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[5] < 50)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 33;
			ammo = 10;
			materials_storage[5] -= 50;
		}

		case 3:
		{
			if(player_info[playerid][pd_rank] < 5)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[5] < 300)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 31;
			ammo = 100;
			materials_storage[5] -= 300;
		}

		case 4:
		{
			if(player_info[playerid][pd_rank] < 7)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[5] < 180)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 30;
			ammo = 60;
			materials_storage[5] -= 180;
		}

		case 5:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[5] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 29;
			ammo = 200;
			materials_storage[5] -= 200;
		}

		case 6:
		{
			if(materials_storage[5] < 100)
				return SendClientMessage(playerid, 0xB30000AA, "На складе нет материалов.");


			gun = 23;
			ammo = 100;
			materials_storage[5] -= 100;
		}
	}


	format(string, sizeof string, "%s взял(а) оружие со склада", PlayerName(playerid));
	SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);


	return 1;
}


DialogResponse:GetGunStorageB(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		gun,
		ammo;

	if(!response)
		return 1;


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	switch(listitem)
	{
		case 0:
		{
			if(materials_storage[7] < 40)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 24;
			ammo = 14;
			materials_storage[7] -= 40;
		}

		case 1:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[7] < 30)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 25;
			ammo = 25;
			materials_storage[7] -= 30;
		}

		case 2:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[7] < 50)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 33;
			ammo = 10;
			materials_storage[7] -= 50;
		}

		case 3:
		{
			if(player_info[playerid][pd_rank] < 5)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[7] < 300)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 31;
			ammo = 100;
			materials_storage[7] -= 300;
		}

		case 4:
		{
			if(player_info[playerid][pd_rank] < 7)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[7] < 180)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 30;
			ammo = 60;
			materials_storage[7] -= 180;
		}

		case 5:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[7] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 29;
			ammo = 200;
			materials_storage[7] -= 200;
		}

		case 6:
		{
			if(materials_storage[7] < 100)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 23;
			ammo = 100;
			materials_storage[7] -= 100;
		}
	}


	format(string, sizeof string, "%s взял(а) оружие со склада", PlayerName(playerid));
	SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);


	return 1;
}


DialogResponse:GetGunStorageC(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		gun,
		ammo;

	if(!response)
		return 1;


	if(player_info[playerid][pd_rank] < 2)
		return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


	switch(listitem)
	{
		case 0:
		{
			if(materials_storage[6] < 40)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 24;
			ammo = 14;
			materials_storage[6] -= 40;
		}

		case 1:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[6] < 30)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 25;
			ammo = 25;
			materials_storage[6] -= 30;
		}

		case 2:
		{
			if(player_info[playerid][pd_rank] < 4)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[6] < 50)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 33;
			ammo = 10;
			materials_storage[6] -= 50;
		}

		case 3:
		{
			if(player_info[playerid][pd_rank] < 5)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[6] < 300)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 31;
			ammo = 100;
			materials_storage[6] -= 300;
		}

		case 4:
		{
			if(player_info[playerid][pd_rank] < 7)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[6] < 180)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 30;
			ammo = 60;
			materials_storage[6] -= 180;
		}

		case 5:
		{
			if(player_info[playerid][pd_rank] < 3)
				return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);


			if(materials_storage[6] < 200)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 29;
			ammo = 200;
			materials_storage[6] -= 200;
		}

		case 6:
		{
			if(materials_storage[6] < 100)
				return SendClientMessage(playerid, 0xBB0000AA, "На складе нет материалов.");


			gun = 23;
			ammo = 100;
			materials_storage[6] -= 100;
		}
	}


	format(string, sizeof string, "%s взял(а) оружие со склада", PlayerName(playerid));
	SendFactionMessage(player_info[playerid][pd_faction], 0x0080C0AA, string);
	GivePlayerWeaponAC(playerid, gun, ammo);


	return 1;
}


DialogResponse:FracFire(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		faction,
		leader;

	if(!response)
		return callcmd::lmenu(playerid, "");


	if(isnull(inputtext))
	{
		return Dialog_Open(
			playerid,
			Dialog:FracFire,
			DIALOG_STYLE_INPUT,
			"{30C3F0}Уволить:",
			"{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:",
			BUTTON_OK,
			BUTTON_BACK
		);
	}


	if(player_info[playerid][pd_leader] >= 1)
	{
		new online_name[MAX_PLAYER_NAME];

		foreach(new i : Player)
		{
			GetPlayerName(i, online_name, MAX_PLAYER_NAME);

			if(!strcmp(inputtext, online_name, true))
				return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
		}


		if(Account_Exists(inputtext))
		{
			new account = Account_Open(inputtext);

			Account_GetInt(account, "faction", faction);
			Account_GetInt(account, "leader", leader);
			Account_Close(account);


			if(player_info[playerid][pd_faction] != faction)
				return Dialog_Message(playerid, MSG_ERROR, "{FF6347}Данный игрок не в вашей организации!", BUTTON_HIDE);


			if(leader != 0)
				return Dialog_Message(playerid, MSG_ERROR, "{FF6347}Данный игрок является лидером!", BUTTON_HIDE);


			strmid(offline_dismiss_name[playerid], inputtext, 0, strlen(inputtext), 255);
			format(
				string,
				sizeof string,
				"{FFFFFF}Вы действительно хотите уволить {4BEB23}%s {FFFFFF}из организации?",
				offline_dismiss_name[playerid]
			);
			Dialog_Open(
				playerid,
				Dialog:FracFireWarning,
				DIALOG_STYLE_MSGBOX,
				"{30C3F0}Внимание!",
				string,
				BUTTON_YES,
				BUTTON_NO
			);


			return 1;
		}
		else
		{
			offline_dismiss_name[playerid] = 0;


			Dialog_Open(
				playerid,
				Dialog:FracFire,
				DIALOG_STYLE_INPUT,
				MSG_ERROR,
				"Игрок не найден!\n{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:",
				BUTTON_OK,
				BUTTON_BACK
			);


			return 1;
		}
	}


	return 1;
}


DialogResponse:FracFireWarning(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_leader] >= 1)
	{
		new online_name[MAX_PLAYER_NAME];

		foreach(new i : Player)
		{
			GetPlayerName(i, online_name, MAX_PLAYER_NAME);

			if(!strcmp(offline_dismiss_name[playerid], online_name, true))
				return SendClientMessage(playerid, CGRADD, MSG_PLAYER_ONLINE);
		}


		if(Account_Exists(offline_dismiss_name[playerid]))
		{
			new account = Account_Open(offline_dismiss_name[playerid]);

			Account_SetInt(account, "faction", 0);
			Account_SetInt(account, "leader", 0);
			Account_SetInt(account, "faction_rank", 0);
			Account_SetInt(account, "login_notice", 9);
			Account_SetInt(account, "slot1", 0);
			Account_SetInt(account, "slot2", 0);
			Account_SetInt(account, "slot3", 0);
			Account_SetInt(account, "slot4", 0);
			Account_SetInt(account, "slot5", 0);
			Account_SetInt(account, "slot6", 0);
			Account_SetInt(account, "slot_ammo2", 0);
			Account_SetInt(account, "slot_ammo3", 0);
			Account_SetInt(account, "slot_ammo4", 0);
			Account_SetInt(account, "slot_ammo5", 0);
			Account_SetInt(account, "slot_ammo6", 0);
			Account_Close(account);
			SendClientMessage(playerid, CBLUEE, "Вы уволили %s из организации!", offline_dismiss_name[playerid]);


			offline_dismiss_name[playerid] = 0;


			return 1;
		}
		else
			return offline_dismiss_name[playerid] = 0;
	}


	return 1;
}


DialogCreate:FracInvite(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FracInvite,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Приглашение:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:FracInvite(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new string[256];

	if(!response)
		return callcmd::lmenu(playerid, "");


	new
		target_id = strval(inputtext),
		faction_text[50];

	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:FracInvite);


	if(!IsPlayerNearPlayer(15.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[target_id][pd_business] != NO_BUSINESS)
	{
		if(player_info[playerid][pd_faction] != F_BIKER)
			return SendClientMessage(playerid, CGRADD, "Данный игрок бизнесмен");
	}


	if(player_info[target_id][pd_workshop] != 255)
		return SendClientMessage(playerid, CGRADD, "Данный игрок владеет автомастерской");


	if(player_info[target_id][pd_jailed] != 0)
		return SendClientMessage(playerid, CGRADD, "Данный игрок в тюрьме");


	if(player_info[target_id][pd_warns] >= 1)
		return SendClientMessage(playerid, CGRADD, "Нельзя принять игрока с предупреждениями");


	if(player_info[playerid][pd_faction] == F_FBI)
	{
		if(!IsPlayerInPolice(target_id))
			return SendClientMessage(playerid, CGRADD, "Данный игрок не в полиции.");


		if(player_info[target_id][pd_level] < 3)
			return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


		if(player_info[target_id][pd_leader] > 0)
			return SendClientMessage(playerid, CGRADD, "Данный игрок лидер.");


		if(IsPlayerInPolice(target_id))
		{
			if(player_info[target_id][pd_rank] < 7)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 7 ранг в PD.");
		}


		faction_text = "ФБР";
		invite_skin[target_id] = 286;
		invite_offer[target_id] = player_info[playerid][pd_faction];


		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы пригласили %s присоединиться к %s.",
			PlayerName(target_id),
			faction_text
		);
		format(
			string,
			sizeof string,
			"%s приглашает вас присоединиться к %s\nВы хотите присоединиться к %s?",
			PlayerName(playerid),
			faction_text,
			faction_text
		);
		Dialog_Open(
			target_id,
			Dialog:FracInviteVictim,
			DIALOG_STYLE_MSGBOX,
			"{30C3F0}Приглашение:",
			string,
			BUTTON_YES,
			BUTTON_NO
		);


		return 1;
	}


	if(player_info[target_id][pd_faction] != F_NONE)
		return SendClientMessage(playerid, CGRADD, "Данный игрок уже где-то состоит");


	if(player_info[target_id][pd_leader] != 0)
		return SendClientMessage(playerid, CGRADD, "Человек является лидером организации.");


	switch(player_info[playerid][pd_faction])
	{
		case 1, 10, 21:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Полиция";
			invite_skin[target_id] = 280;
		}

		case 4:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Байкеры";
			invite_skin[target_id] = 100;
		}

		case 5:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "La Cosa Nostra";
			invite_skin[target_id] = 223;
		}

		case 6:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Yakuza";
			invite_skin[target_id] = 120;
		}

		case 7:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Мэрии";
			invite_skin[target_id] = 57;
		}

		case 8:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Казино";
			invite_skin[target_id] = 171;
		}

		case 9:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "SA News";
			invite_skin[target_id] = 250;
		}

		case 11:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "Инструкторам";
			invite_skin[target_id] = 59;
		}

		case 12:
		{
			if(player_info[target_id][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 2 уровень");


			faction_text = "The Ballas Gang";
			invite_skin[target_id] = 102;
		}

		case 13:
		{
			if(player_info[target_id][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 2 уровень");


			faction_text = "The Vagos Gang";
			invite_skin[target_id] = 108;
		}

		case 14:
		{
			if(player_info[target_id][pd_level] < 5)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 5 уровень");


			faction_text = "Русской мафии";
			invite_skin[target_id] = 111;
		}

		case 15:
		{
			if(player_info[target_id][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 2 уровень");


			faction_text = "The Grove";
			invite_skin[target_id] = 106;
		}

		case 17:
		{
			if(player_info[target_id][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 2 уровень");


			faction_text = "The Aztecas Gang";
			invite_skin[target_id] = 115;
		}

		case 18:
		{
			if(player_info[target_id][pd_level] < 2)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 2 уровень");


			faction_text = "The Rifa Gang";
			invite_skin[target_id] = 174;
		}

		case F_MEDICS:
		{
			if(player_info[target_id][pd_level] < 3)
				return SendClientMessage(playerid, CGRADD, "Данному игроку необходим 3 уровень");


			faction_text = "МЧС";
			invite_skin[target_id] = 70;
		}
	}


	invite_offer[target_id] = player_info[playerid][pd_faction];


	SendClientMessage(playerid, CBLUEE, "Вы пригласили %s присоединиться к %s.", PlayerName(target_id), faction_text);
	format(
		string,
		sizeof string,
		"{FFFFFF}%s приглашает вас присоединиться к %s\nВы хотите присоединиться к %s?",
		PlayerName(playerid),
		faction_text,
		faction_text
	);
	Dialog_Open(
		target_id,
		Dialog:FracInviteVictim,
		DIALOG_STYLE_MSGBOX,
		"{30C3F0}Приглашение:",
		string,
		BUTTON_YES,
		BUTTON_NO
	);


	return 1;
}


DialogCreate:FracFireMember(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FracFireMember,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Уволить:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:FracFireMember(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return callcmd::lmenu(playerid, "");


	new target_id = strval(inputtext);

	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:FracFireMember);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[playerid][pd_rank] == player_info[target_id][pd_rank])
		return SendClientMessage(playerid, CGRADD, " Вы не можете уволить игрока с данным рангом.");


	if(target_id == playerid)
	{
		SendClientMessage(playerid, CGRADD, MSG_OWN_ID);

		return 1;
	}


	if(player_info[target_id][pd_leader] >= 1)
	{
		SendClientMessage(playerid, CGRADD, "Вы указали ID лидера");

		return 1;
	}


	if(player_info[playerid][pd_rank] < player_info[target_id][pd_rank])
		return SendClientMessage(playerid, CGRADD, "Ранг указанного игрока выше вашего");


	if(player_info[target_id][pd_faction] != player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Этот человек не в вашей фракции.");


	SendClientMessage(target_id, CBLUEE, "Вы уволены из организации %s.", PlayerName(playerid));
	SendClientMessage(playerid, CBLUEE, "Вы выгнали %s из организации", PlayerName(target_id));
	SetPlayerFightingStyle(target_id, FIGHT_STYLE_NORMAL);


	player_info[target_id][pd_faction] = F_NONE;
	on_duty[target_id] = false;
	player_info[target_id][pd_rank] = 0;
	player_info[target_id][pd_leader] = 0;


	UpdateFactionMember(target_id);


	player_info[target_id][pd_job] = JOB_NONE;


	SetPlayerArmourAC(target_id, 0);


	player_info[target_id][pd_rank_points] = 0;


	ResetPlayerWeaponsAC(target_id);
	RemovePlayerFromVehicleAC(target_id);


	player_info[target_id][pd_reprimands] = 0;


	RespawnPlayer(target_id);


	return 1;
}


DialogCreate:FracRankChange(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FracRankChange,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Повысить / Понизить:",
		MSG_ENTER_PLAYER_ID,
		BUTTON_OK,
		BUTTON_BACK
	);
}

DialogResponse:FracRankChange(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new
		string[160],
		target_id = strval(inputtext);

	if(!response)
		return callcmd::lmenu(playerid, "");


	if(isnull(inputtext))
		return Dialog_Show(playerid, Dialog:FracRankChange);


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_leader] >= 1)
	{
		SendClientMessage(playerid, CGRADD, "Вы указали ID лидера");

		return 1;
	}


	if(player_info[target_id][pd_faction] != player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Этот человек не в вашей фракции.");


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(player_info[playerid][pd_rank] < player_info[target_id][pd_rank])
		return SendClientMessage(playerid, CGRADD, " Ваш ранг ниже указанного игрока.");


	faction_menu_target[playerid] = target_id;


	format(
		string,
		sizeof string,
		"{FFFFFF}Вы собираетесь повысить или понизить: {4BEB23}%s\n{FFFFFF}Введите ранг в строчку ниже:",
		PlayerName(target_id)
	);
	Dialog_Open(
		playerid,
		Dialog:FracRankChangeList,
		DIALOG_STYLE_INPUT,
		"{30C3F0}Повысить / Понизить:",
		string,
		BUTTON_OK,
		BUTTON_BACK
	);


	return 1;
}


DialogResponse:FracRankChangeList(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	new level = strval(inputtext);

	if(!response)
		return callcmd::lmenu(playerid, "");


	if(isnull(inputtext))
	{
		faction_menu_target[playerid] = NO_TARGET;

		return 1;
	}


	if(!IsPlayerConnected(faction_menu_target[playerid]))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	switch(player_info[playerid][pd_faction])
	{
		case 1, 21, 10:
		{
			if(level > 14 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 14.");

				return 1;
			}
		}

		case 3, 19:
		{
			if(level > 15 || level < 3)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 3 и больше 15.");

				return 1;
			}
		}

		case 4:
		{
			if(level > 8 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 8.");

				return 1;
			}
		}

		case 5, 6, 14, 2, 9:
		{
			if(level > 9 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9.");

				return 1;
			}
		}

		case 7:
		{
			if(level > 6 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 6.");

				return 1;
			}
		}

		case 8:
		{
			if(level > 4 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 4.");

				return 1;
			}
		}

		case 11:
		{
			if(level > 7 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 7.");

				return 1;
			}
		}

		case 12, 13, 15, 17, 18:
		{
			if(level > 9 || level < 2)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 2 и больше 9.");

				return 1;
			}
		}

		case 16:
		{
			if(level > 9 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9.");

				return 1;
			}
		}

		case 20:
		{
			if(level > 9 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 9.");

				return 1;
			}
		}

		case F_MEDICS:
		{
			if(level > 8 || level < 1)
			{
				SendClientMessage(playerid, CGRADD, "Нельзя вводить менее 1 и больше 8.");

				return 1;
			}
		}
	}


	if(player_info[faction_menu_target[playerid]][pd_level] < 2)
		return SendClientMessage(playerid, CGRADD, "Повысить/понизить можно игрока выше 1 уровня");


	if(player_info[playerid][pd_rank] == player_info[faction_menu_target[playerid]][pd_rank])
		return SendClientMessage(playerid, CGRADD, "Вы не можете повысить игрок до своего ранга");


	if(player_info[playerid][pd_rank] < player_info[faction_menu_target[playerid]][pd_rank])
		return SendClientMessage(playerid, CGRADD, "Ваш ранг ниже указанного вами игрока");


	if(faction_menu_target[playerid] == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(player_info[faction_menu_target[playerid]][pd_leader] >= 1)
	{
		SendClientMessage(playerid, CGRADD, "Вы указали ID лидера");

		return 1;
	}


	if(player_info[faction_menu_target[playerid]][pd_faction] != player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Этот игрок не в вашей фракции");


	if(player_info[playerid][pd_rank] <= level)
		return SendClientMessage(playerid, CGRADD, "Вы не можете повысить до своего ранга");


	if(level < player_info[faction_menu_target[playerid]][pd_rank])
	{
		SendClientMessage(
			faction_menu_target[playerid],
			CBLUEE,
			"Вы были понижены до %i ранга %s",
			level,
			PlayerName(playerid)
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы понизили %s до %i ранга.",
			PlayerName(faction_menu_target[playerid]),
			level
		);
	}
	else
	{
		switch(player_info[faction_menu_target[playerid]][pd_faction])
		{
			case 3, 19:
			{
				if(player_info[faction_menu_target[playerid]][pd_rank] < 3)
					return SendClientMessage(playerid, CGRADD, "Игрок еще не готов к данному рангу");
			}

			case 12, 13, 15, 17, 18:
			{
				if(player_info[faction_menu_target[playerid]][pd_rank] < 2)
					return SendClientMessage(playerid, CGRADD, "Игрок еще не готов к данному рангу");
			}
		}


		SendClientMessage(
			faction_menu_target[playerid],
			CBLUEE,
			"Вы были повышены до %i ранга %s",
			level,
			PlayerName(playerid)
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы повысили %s до %i ранга.",
			PlayerName(faction_menu_target[playerid]),
			level
		);
	}


	player_info[faction_menu_target[playerid]][pd_rank] = level;
	faction_menu_target[playerid] = NO_TARGET;


	return 1;
}


DialogResponse:EndWorkDay(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	EndBusWork(playerid);


	return 1;
}


DialogCreate:LeaderMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:LeaderMenu,
		DIALOG_STYLE_LIST,
		"{30C3F0}Меню управления:",
		"-. {2380FA}Не в сети: Выгнать игрока\n0. Члены организации On-Line\n1. Пригласить игрока\n2. Выгнать игрока\n3. {19F511}Повысить {FFFFFF}или {F51120}понизить{FFFFFF} ранг игрока",
		BUTTON_OK,
		BUTTON_CANCEL
	);
}

DialogResponse:LeaderMenu(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(player_info[playerid][pd_leader] <= 0)
				return SendClientMessage(playerid, CGRADD, MSG_NOT_LEADER);


			Dialog_Open(
				playerid,
				Dialog:FracFire,
				DIALOG_STYLE_INPUT,
				"{30C3F0}Уволить:",
				"{FFFFFF}Вы собираетесь уволить игрока из организации!\nВведите имя игрока в строчку ниже:",
				BUTTON_OK,
				BUTTON_BACK
			);


			return 1;
		}

		case 1:
			callcmd::members(playerid, "");

		case 2:
		{
			if(IsPlayerArmyLeader(playerid))
			{
				return SendClientMessage(
					playerid,
					CGRADD,
					"Принятие в армию происходит в военкомате: /GPS - Важные места - Военкомат"
				);
			}


			if(IsPlayerInArmy(playerid))
			{
				return SendClientMessage(
					playerid,
					CGRADD,
					"Принятие в армию происходит в военкомате: /GPS - Важные места - Военкомат"
				);
			}


			switch(player_info[playerid][pd_faction])
			{
				case 7:
				{
					if(player_info[playerid][pd_rank] < 5)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 2:
				{
					if(player_info[playerid][pd_rank] < 9)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 3, 19:
				{
					if(player_info[playerid][pd_rank] < 14)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 11:
				{
					if(player_info[playerid][pd_rank] < 7)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 9, 16, 20, F_MEDICS, 4:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 8:
				{
					if(player_info[playerid][pd_rank] < 4)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 12, 13, 15, 17, 18:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 6, 5, 14:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 1, 10, 21:
				{
					if(player_info[playerid][pd_rank] < 13)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
			}


			Dialog_Show(playerid, Dialog:FracInvite);


			return 1;
		}

		case 3:
		{
			switch(player_info[playerid][pd_faction])
			{
				case 7:
				{
					if(player_info[playerid][pd_rank] < 5)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 2:
				{
					if(player_info[playerid][pd_rank] < 9)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 1, 10:
				{
					if(player_info[playerid][pd_rank] < 13)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 3, 19:
				{
					if(player_info[playerid][pd_rank] < 14)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 11:
				{
					if(player_info[playerid][pd_rank] < 7)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 9, 16, 20, F_MEDICS, 4:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 8:
				{
					if(player_info[playerid][pd_rank] < 4)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 12, 13, 15, 17, 18:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 6, 5, 14:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
			}


			Dialog_Show(playerid, Dialog:FracFireMember);
		}

		case 4:
		{
			switch(player_info[playerid][pd_faction])
			{
				case 7:
				{
					if(player_info[playerid][pd_rank] < 5)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 2:
				{
					if(player_info[playerid][pd_rank] < 9)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 1, 10:
				{
					if(player_info[playerid][pd_rank] < 13)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 3, 19:
				{
					if(player_info[playerid][pd_rank] < 14)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 11:
				{
					if(player_info[playerid][pd_rank] < 7)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 9, 16, 20, F_MEDICS, 4:
				{
					if(player_info[playerid][pd_rank] < 8)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 8:
				{
					if(player_info[playerid][pd_rank] < 4)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 12, 13, 15, 17, 18:
				{
					if(player_info[playerid][pd_rank] < 7)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}

				case 6, 5, 14:
				{
					if(player_info[playerid][pd_rank] < 7)
						return SendClientMessage(playerid, CGRADD, MSG_BAD_RANK);
				}
			}


			Dialog_Show(playerid, Dialog:FracRankChange);
		}
	}


	return 1;
}


DialogCreate:MaterialsDelivery(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:MaterialsDelivery,
		DIALOG_STYLE_LIST,
		"{30C3F0}Развозка материалов:",
		"- Загрузить фуру\n- Разгрузить фуру\n- Разгрузить на склад Армии СФ\n- Разгрузка на склад ФБР\n- Разгрузка на складе Полиции LS\n- Разгрузка на складе Полиции SF\n- Разгрузка на складе Полиции LV\n- Разгрузка на территории банд\n- Разгрузка на территории байкеров",
		BUTTON_NEXT,
		BUTTON_CANCEL
	);
}

DialogResponse:MaterialsDelivery(playerid, response, listitem, inputtext[])
{
	PlayDialogSound(playerid, response);

	if(!response)
		return 1;


	if(player_info[playerid][pd_faction] == F_ARMY_LV || uniform_on[playerid] || player_info[playerid][pd_faction] == F_BIKER)
	{
		if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433)
			return SendClientMessage(playerid, CGRADD, "Вы не в матовозе.");


		switch(listitem)
		{
			case 0:
			{
				if(!IsPlayerInSquare(playerid, -49.979476, 1695.982177, 414.020507, 2175.982177))
					return SendClientMessage(playerid, CGRADD, "Вы не на территории армии.");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] >= 5000)
					return SendClientMessage(playerid, CGRADD, "Фура уже загружена");


				SendClientMessage(
					playerid,
					TEAM_GROVE_COLOR,
					"Встаньте на красный маркер, чтобы заполнить грузовик материалами."
				);
				DisablePlayerCP(playerid);
				SetPlayerCP(playerid, 335.9255, 1994.7932, 17.6406, 8.0);


				army_materials_loading[playerid] = 20;
				checkpoint_active[playerid] = false;


				return 1;
			}

			case 1:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "В фуре нет материалов");


				if(!IsPlayerInSquare(playerid, -49.979476, 1695.982177, 414.020507, 2175.982177))
					return SendClientMessage(playerid, CGRADD, "Вы не на территории армии.");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] <= 0)
					return SendClientMessage(playerid, CGRADD, "В матовозе нет материалов.");


				materials_storage[13] += vehicle_army_materials[GetPlayerVehicleID(playerid)];
				vehicle_army_materials[GetPlayerVehicleID(playerid)] = 0;


				SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно выгружены на склад");


				checkpoint_active[playerid] = false;
				army_materials_loading[playerid] = 0;


				DisablePlayerCP(playerid);


				return 1;
			}

			case 2:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				DisablePlayerCP(playerid);
				SetPlayerCP(playerid, -1601.8774, 309.4032, 7.1875, 6.0);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");


				army_materials_loading[playerid] = 21;
				checkpoint_active[playerid] = false;


				return 1;
			}

			case 4:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				DisablePlayerCP(playerid);
				SetPlayerCP(playerid, 1529.8287, -1685.4963, 5.8906, 6.0);


				army_materials_loading[playerid] = 31;
				checkpoint_active[playerid] = false;


				return 1;
			}

			case 3:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, -309.4612, 1537.7129, 75.5625, 6.0);


				army_materials_loading[playerid] = 24;
				checkpoint_active[playerid] = false;


				return 1;
			}

			case 5:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, -1607.2913, 683.5955, -5.2422, 6.0);


				army_materials_loading[playerid] = 35;


				return 1;
			}

			case 7:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				Dialog_Show(playerid, Dialog:MaterialsToGangs);


				return 1;
			}

			case 6:
			{
				if(player_info[playerid][pd_faction] == F_BIKER)
					return SendClientMessage(playerid, CGRADD, "Вам недоступна данная функция");


				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, 2292.0837, 2458.9941, 10.8203, 6.0);


				army_materials_loading[playerid] = 150;


				return 1;
			}

			case 8:
			{
				if(vehicle_army_materials[GetPlayerVehicleID(playerid)] == 0)
					return SendClientMessage(playerid, CGRADD, "Для начала загрузите фуру");


				checkpoint_active[playerid] = false;


				DisablePlayerCP(playerid);
				SendClientMessage(playerid, -1, "Место помечено на карте красной меткой");
				SetPlayerCP(playerid, -300.3926, 1301.1877, 53.6655, 6.0);


				army_materials_loading[playerid] = 160;


				return 1;
			}
		}
	}


	return 1;
}



CMD:lmenu(playerid, const params[])
{
	if(player_info[playerid][pd_faction] == F_NONE)
		return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");


	if(IsPlayerInWorkdayFaction(playerid))
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);
	}


	Dialog_Show(playerid, Dialog:LeaderMenu);


	return 1;
}


CMD:fm(playerid, const params[])
{
	if(IsPlayerInWorkdayFaction(playerid))
	{
		if(!on_duty[playerid])
			return 1;
	}


	if(IsPlayerInMafia(playerid))
		return callcmd::mafmenu(playerid, "");


	return 1;
}


CMD:getgun(playerid, const params[])
{
	new
		string[160],
		target_id;

	if(!IsPlayerInMafia(playerid))
		return 1;


	if(player_info[playerid][pd_rank] < 6)
		return SendClientMessage(playerid, CGRADD, "Передать оружие можно только с 6 ранга");


	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /getgun [ID]");


	if(!IsPlayerNearPlayer(6.0, playerid, target_id))
		return SendClientMessage(playerid, CGRADD, MSG_TOO_FAR);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	switch(player_info[playerid][pd_faction])
	{
		case 6:
		{
			if(GetPlayerVirtualWorld(playerid) == 0)
			{
				if(!IsPlayerInRangeOfPoint(playerid, 6.0, 1257.1469, -792.7399, 1084.2344))
					return SendClientMessage(playerid, CGRADD, "Необходимо находиться у бара на базе мафии");


				if(target_id != playerid)
				{
					format(
						string,
						sizeof string,
						"%s предложил(а) %s взять оружие со склада",
						PlayerName(playerid),
						PlayerName(target_id)
					);
					SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
				}


				Dialog_Open(
					target_id,
					Dialog:GetGunStorageA,
					DIALOG_STYLE_LIST,
					"{30C3F0}Взять оружие со склада:",
					"{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]",
					"Взять",
					BUTTON_CANCEL
				);
			}
		}

		case 5:
		{
			if(!IsPlayerInRangeOfPoint(playerid, 6.0, 968.8635, -46.3682, 1001.1172))
				return SendClientMessage(playerid, CGRADD, "Необходимо находиться у бара на базе мафии");


			if(target_id != playerid)
			{
				format(
					string,
					sizeof string,
					"%s предложил(а) %s взять оружие со склада",
					PlayerName(playerid),
					PlayerName(target_id)
				);
				SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
			}


			Dialog_Open(
				target_id,
				Dialog:GetGunStorageB,
				DIALOG_STYLE_LIST,
				"{30C3F0}Взять оружие со склада:",
				"{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]",
				"Взять",
				BUTTON_CANCEL
			);
		}

		case 14:
		{
			if(GetPlayerVirtualWorld(playerid) == 1)
			{
				if(!IsPlayerInRangeOfPoint(playerid, 6.0, 1257.1469, -792.7399, 1084.2344))
					return SendClientMessage(playerid, CGRADD, "Необходимо находиться у бара на базе мафии");


				if(target_id != playerid)
				{
					format(
						string,
						sizeof string,
						"%s предложил(а) %s взять оружие со склада",
						PlayerName(playerid),
						PlayerName(target_id)
					);
					SendProximityMessage(20.0, playerid, string, CPURPLE, CPURPLE, CPURPLE, CPURPLE, CPURPLE);
				}


				Dialog_Open(
					target_id,
					Dialog:GetGunStorageC,
					DIALOG_STYLE_LIST,
					"{30C3F0}Взять оружие со склада:",
					"{8E948E}- Deagle\t{13F217}[ 14п. - 40м. ]\n{8E948E}- Shotgun\t{13F217}[ 25п. - 30м. ]\n{8E948E}- Rifle\t\t{13F217}[ 10п. - 50м. ]\n{8E948E}- M4\t\t{13F217}[ 100п. - 300м. ]\n{8E948E}- AK-47\t\t{13F217}[ 60п. - 180м. ]\n{8E948E}- MP5\t\t{13F217}[ 200п. - 200м. ]\n{8E948E}- Sdpistol\t{13F217}[ 100п. - 100м. ]",
					"Взять",
					BUTTON_CANCEL
				);
			}
		}
	}


	return 1;
}


CMD:warehouse(playerid, const params[])
{
	new string[160];

	if(player_info[playerid][pd_faction] != F_NONE)
	{
		if(IsPlayerInWorkdayFaction(playerid))
		{
			if(!on_duty[playerid])
				return 1;
		}


		switch(player_info[playerid][pd_faction])
		{
			case 19:
				format(string, sizeof string, "На складе Армии ЛВ: %i из 80000 материалов", materials_storage[13]);

			case 2:
				format(string, sizeof string, "На складе FBI %i материалов", materials_storage[4]);

			case 1:
				format(string, sizeof string, "На складе LSPD%i из 50000 материалов", materials_storage[1]);

			case 10:
				format(string, sizeof string, "На складе SFPD %i из 50000 материалов", materials_storage[2]);

			case 6:
				format(string, sizeof string, "На складе вашей мафии %i из 50000 материалов", materials_storage[5]);

			case 5:
				format(string, sizeof string, "На складе вашей мафии %i из 50000 материалов", materials_storage[7]);

			case 14:
				format(string, sizeof string, "На складе вашей мафии %i из 50000 материалов", materials_storage[6]);

			case 21:
				format(string, sizeof string, "На складе LVPD %i из 50000 материалов", materials_storage[3]);

			case 3:
				format(string, sizeof string, "На складе Армии СФ: %i из 50000 материалов", materials_storage[0]);

			case 12:
				format(string, sizeof string, "На складе вашей банды %i материалов", materials_storage[9]);

			case 13:
				format(string, sizeof string, "На складе вашей банды %i материалов", materials_storage[11]);

			case 15:
				format(string, sizeof string, "На складе вашей банды %i материалов", materials_storage[10]);

			case 17:
				format(string, sizeof string, "На складе вашей банды %i материалов", materials_storage[12]);

			case 18:
				format(string, sizeof string, "На складе вашей банды %i материалов", materials_storage[8]);

			case 4:
				format(string, sizeof string, "На складе Байкеров %i из 50000 материалов", materials_storage[14]);
		}


		SendClientMessage(playerid, CBLUEE, string);
	}

	return 1;
}


CMD:duty(playerid, const params[])
{
	if(player_info[playerid][pd_faction] == F_NONE)
	{
		if(player_info[playerid][pd_job] == JOB_HOTDOG)
		{
			if(!has_hotdog_contract[playerid])
				return SendClientMessage(playerid, CGRADD, "Нельзя работать без контракта");


			if(IsPlayerNearHotDogStand(playerid) || GetVehicleModel(GetPlayerVehicleID(playerid)) == 588)
			{
				if(!hotdog_duty[playerid])
				{
					SendClientMessage(playerid, CBLUEE, "Вы начали рабочий день");


					hotdog_duty[playerid] = true;
				}
				else
				{
					SendClientMessage(playerid, CBLUEE, "Рабочий день завершен. Деньги получите во время зарплаты.");


					hotdog_duty[playerid] = false;


					if(has_hotdog_contract[playerid])
					{
						hotdog_seller_price[playerid] = 0;
						has_hotdog_contract[playerid] = false;


						SendClientMessage(
							playerid,
							CRED,
							"Вы разорвали контракт с {FFFFFF}%s",
							business_info[hotdog_contract[playerid]][bd_name]
						);


						hotdog_contract[playerid] = NO_TARGET;


						return 1;
					}
				}
			}
			else
				return SendClientMessage(playerid, CGRADD, "Вы не у киоска / в машине продажи хотдогов.");
		}
	}

	return 1;
}


CMD:demote(playerid, const params[])
{
	if(!on_duty[playerid])
		return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);


	new target_id;

	if(sscanf(params, "u", target_id))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /demote [ID]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(!is_logged_in[target_id])
		return SendClientMessage(playerid, CGRADD, MSG_NOT_LOGGED_IN);


	if(player_info[target_id][pd_leader] >= 1)
		return SendClientMessage(playerid, CGRADD, "Вы не можете понизить лидера организации.");


	if(player_info[target_id][pd_faction] == F_NONE)
	{
		if(player_info[target_id][pd_rank] == 0)
			return SendClientMessage(playerid, CGRADD, "Игрок нигде состоит.");
	}


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(player_info[playerid][pd_leader] == F_GOVERNMENT)
	{
		if(!IsPlayerInStateFaction(target_id))
			return SendClientMessage(playerid, CGRADD, "Игрок не принадлежит гос. организации");


		if(player_info[target_id][pd_rank] <= 1)
			return SendClientMessage(playerid, CGRADD, "У игрока 1 ранг, увольнение невозможно.");


		player_info[target_id][pd_rank] -= 1;

		SendClientMessage(
			target_id,
			CBLUEE,
			"Вы были понижены до %i ранга Губернатором %s",
			player_info[target_id][pd_rank],
			PlayerName(playerid)
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы понизили %s до %i ранга.",
			PlayerName(target_id),
			player_info[target_id][pd_rank]
		);


		return 1;
	}

	else if(player_info[playerid][pd_faction] == F_FBI && player_info[playerid][pd_rank] >= 8)
	{
		if(player_info[target_id][pd_rank] >= 12)
			return SendClientMessage(playerid, CGRADD, "Нельзя понизить/уволить игрока с 12 и выше рангом.");


		if(player_info[target_id][pd_faction] == F_FBI)
			return SendClientMessage(playerid, CGRADD, "Данный игрок является агентом FBI.");


		if(!IsPlayerInPoliceOrArmy(target_id))
			return SendClientMessage(playerid, CGRADD, "Игрок не армеец или полицейский");


		player_info[target_id][pd_rank] -= 1;


		if(!IsPlayerInArmy(target_id))
		{
			if(player_info[target_id][pd_faction] != F_NONE)
			{
				if(player_info[target_id][pd_rank] <= 1)
				{
					player_info[target_id][pd_uniform_skin] = 287;
					player_info[target_id][pd_rank] = 3;
					player_info[target_id][pd_faction] = F_ARMY_LV;


					UpdateFactionMember(target_id);
					SendClientMessage(target_id, -1, "Вы были перенаправлены в армию.");
					RespawnPlayer(target_id);


					return 1;
				}
			}
		}


		if(player_info[target_id][pd_faction] == F_ARMY_SF && player_info[target_id][pd_rank] <= 1 || player_info[target_id][pd_faction] == F_ARMY_LV && player_info[target_id][pd_rank] <= 1)
		{
			player_info[target_id][pd_faction] = F_NONE;
			player_info[target_id][pd_leader] = 0;


			UpdateFactionMember(target_id);


			player_info[target_id][pd_rank] = 0;


			SetPlayerInterior(target_id, 0);
			SetPlayerArmourAC(target_id, 0);


			on_duty[target_id] = false;
			player_info[target_id][pd_rank_points] = 0;


			ResetPlayerWeaponsAC(target_id);


			player_info[target_id][pd_reprimands] = 0;


			RespawnPlayer(target_id);
			SendClientMessage(target_id, CBLUEE, "Вы были уволены из армии");
			SendClientMessage(playerid, CBLUEE, "%s был(а) уволен(а) из армию", PlayerName(target_id));


			return 1;
		}


		SendClientMessage(
			target_id,
			CBLUEE,
			"Вы были понижены до %i ранга Агентом FBI %s",
			player_info[target_id][pd_rank],
			PlayerName(playerid)
		);
		SendClientMessage(
			playerid,
			CBLUEE,
			"Вы понизили %s до %i ранга.",
			PlayerName(target_id),
			player_info[target_id][pd_rank]
		);


		return 1;
	}

	else
		return SendClientMessage(playerid, CGRADD, "У вас недостаточно полномочий.");
}


CMD:uninviteme(playerid, const params[])
{
	if(player_info[playerid][pd_vip] != 3)
		return SendClientMessage(playerid, CGRADD, "У вас нет статуса GOLD VIP.");


	if(player_info[playerid][pd_faction] == F_NONE)
		return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите.");


	new
		Float:pos_x,
		Float:pos_y,
		Float:pos_z;

	GetPlayerPos(playerid, pos_x, pos_y, pos_z);
	SetPlayerPosAC(playerid, pos_x, pos_y, pos_z + 5);


	player_info[playerid][pd_faction] = F_NONE;
	player_info[playerid][pd_leader] = 0;


	UpdateFactionMember(playerid);


	player_info[playerid][pd_rank] = 0;


	SetPlayerInterior(playerid, 0);
	SetPlayerArmourAC(playerid, 0);
	SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);


	on_duty[playerid] = false;


	ResetPlayerWeaponsAC(playerid);
	RespawnPlayer(playerid);


	player_info[playerid][pd_rank_points] = 0;


	SendClientMessage(playerid, CBLUEE, "Вы добровольно уволились из организации");


	return 1;
}


CMD:giverep(playerid, const params[])
{
	new target_id;

	if(player_info[playerid][pd_leader] == 0)
		return SendClientMessage(playerid, CGRADD, "Вы не лидер");


	new result[64];

	if(sscanf(params, "uS()[64]", target_id, result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverep [ID] [Причина]");


	if(!IsPlayerConnected(target_id))
		return SendClientMessage(playerid, CGRADD, MSG_PLAYER_NOT_FOUND);


	if(player_info[target_id][pd_faction] != player_info[playerid][pd_faction])
		return SendClientMessage(playerid, CGRADD, "Игрок не состоит в вашей организации");


	if(target_id == playerid)
		return SendClientMessage(playerid, CGRADD, MSG_OWN_ID);


	if(isnull(result))
		return SendClientMessage(playerid, 0x00D900C8, "- Подсказка:{FFFFFF} /giverep [ID] [Причина]");


	SendClientMessage(playerid, CBLUEE, "Вы сделали выговор %s. Причина: {FFFFFF} %s", PlayerName(target_id), result);


	player_info[target_id][pd_reprimands] += 1;


	SendClientMessage(
		target_id,
		CBLUEE,
		"Лидер: %s сделал вам выговор. Причина: {FFFFFF} %s",
		PlayerName(playerid),
		result
	);

	if(player_info[target_id][pd_reprimands] >= 3)
	{
		SendClientMessage(target_id, -1, "Вы уволены из организации %s.", PlayerName(playerid));
		SendClientMessage(playerid, -1, "%s был(а) выгнан(а) из организации", PlayerName(target_id));


		player_info[target_id][pd_faction] = F_NONE;
		on_duty[target_id] = false;
		player_info[target_id][pd_rank] = 0;
		player_info[target_id][pd_leader] = 0;


		UpdateFactionMember(target_id);


		player_info[target_id][pd_job] = JOB_NONE;


		SetPlayerArmourAC(target_id, 0);


		player_info[target_id][pd_rank_points] = 0;


		ResetPlayerWeaponsAC(target_id);
		RemovePlayerFromVehicleAC(target_id);


		player_info[target_id][pd_reprimands] = 0;


		RespawnPlayer(target_id);
	}


	return 1;
}


CMD:members(playerid, const params[])
{
	new
		string[160],
		faction_id;

	if(IsPlayerInWorkdayFaction(playerid))
	{
		if(!on_duty[playerid])
			return SendClientMessage(playerid, CGRADD, MSG_START_WORK_FIRST);
	}


	if(player_info[playerid][pd_leader] != 0)
		faction_id = player_info[playerid][pd_leader];

	else if(player_info[playerid][pd_faction] != F_NONE)
		faction_id = player_info[playerid][pd_faction];

	else
		return SendClientMessage(playerid, CGRADD, "Вы нигде не состоите");


	if(faction_id <= F_NONE || faction_id >= MAX_FACTIONS)
		return 1;


	SendClientMessage(playerid, CBLUEE, "Члены организации Online:");

	new found;

	if(IsPlayerInWorkdayFaction(playerid))
	{
		SendClientMessage(playerid, 0xFF8000AA, "На работе:");


		foreach(new i : FactionMember[faction_id])
		{
			if(on_duty[i])
			{
				format(string, sizeof string, "");


				if(player_info[i][pd_leader] == faction_id)
				{
					format(
						string,
						sizeof string,
						"- Лидер: %s [%s] [%i / 3]",
						PlayerName(i),
						FormatDuration(player_info[i][pd_faction_time]),
						player_info[i][pd_reprimands]
					);
				}

				else if(player_info[i][pd_faction] == faction_id)
				{
					format(
						string,
						sizeof string,
						"- %s ранг: %i [%s] [%i / 3]",
						PlayerName(i),
						player_info[i][pd_rank],
						FormatDuration(player_info[i][pd_faction_time]),
						player_info[i][pd_reprimands]
					);
				}


				if(strlen(string) > 1)
					SendClientMessage(playerid, 0xFFA042AA, string);
			}
		}


		SendClientMessage(playerid, -1, "Не на работе:");


		foreach(new i : FactionMember[faction_id])
		{
			if(!on_duty[i])
			{
				format(string, sizeof string, "");


				if(player_info[i][pd_leader] == faction_id)
				{
					format(
						string,
						sizeof string,
						"- Лидер: %s [%s]",
						PlayerName(i),
						FormatDuration(player_info[i][pd_faction_time]),
						player_info[i][pd_reprimands]
					);
				}

				else if(player_info[i][pd_faction] == faction_id)
				{
					format(
						string,
						sizeof string,
						"- %s ранг: %i [%s] [%i / 3]",
						PlayerName(i),
						player_info[i][pd_rank],
						FormatDuration(player_info[i][pd_faction_time]),
						player_info[i][pd_reprimands]
					);
				}


				if(strlen(string) > 1)
					SendClientMessage(playerid, -1, string);
			}
		}
	}
	else
	{
		foreach(new i : FactionMember[faction_id])
		{
			format(string, sizeof string, "");


			if(player_info[i][pd_leader] == faction_id)
			{
				format(
					string,
					sizeof string,
					"- Лидер: %s [%s] [%i / 3]",
					PlayerName(i),
					FormatDuration(player_info[i][pd_faction_time]),
					player_info[i][pd_reprimands]
				);


				found++;
			}

			else if(player_info[i][pd_faction] == faction_id)
			{
				format(
					string,
					sizeof string,
					"- %s ранг: %i [%s] [%i / 3]",
					PlayerName(i),
					player_info[i][pd_rank],
					FormatDuration(player_info[i][pd_faction_time]),
					player_info[i][pd_reprimands]
				);


				found++;
			}


			if(strlen(string) > 1)
				SendClientMessage(playerid, 0xFFA042AA, string);
		}


		SendClientMessage(playerid, -1, "Всего: {F3FF05}%i {FFFFFF}человек(а)", found);
	}


	return 1;
}
