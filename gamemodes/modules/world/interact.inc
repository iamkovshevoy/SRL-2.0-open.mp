#if defined _srl_world_interact_included
	#endinput
#endif
#define _srl_world_interact_included

#include <YSI_Coding\y_hooks>



hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY_SECONDARY_ATTACK)
	{
		if(!IsPlayerInAnyVehicle(playerid))
		{
			for(new i = 0; i < sizeof business_info; i++)
			{
				if(IsPlayerInRangeOfPoint(playerid, 10.0, business_info[i][bd_bar_x], business_info[i][bd_bar_y], business_info[i][bd_bar_z]))
				{
					switch(i)
					{
						case 12, 13, 14, 15:
							callcmd::buy(playerid, "");

						case 0, 1, 2, 3, 4, 23, 5, 34, 35, 28, 6, 36:
							callcmd::drink(playerid, "");

						default:
							callcmd::eat(playerid, "");
					}
				}
			}


			if(IsPlayerNearAtm(playerid))
				return (callcmd::atm(playerid, ""), Y_HOOKS_BREAK_RETURN_1);


			if(IsPlayerInRangeOfPoint(playerid, 6.0, 1004.0712, 1002.5718, 2000.7999))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::n(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 10.0, 295.8657, -38.5147, 1001.5156) || IsPlayerInRangeOfPoint(playerid, 10.0, 308.2420, -141.4641, 999.6016) || IsPlayerInRangeOfPoint(playerid, 10.0, 295.2202, -80.8106, 1001.5156))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::buygun(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 6.0, 362.5350, 171.4528, 1025.7891))
			{
				if(!on_duty[playerid])
					return (SendClientMessage(playerid, CGRADD, "Начните рабочий день"), Y_HOOKS_BREAK_RETURN_1);


				if(player_info[playerid][pd_faction] == F_GOVERNMENT)
					return (Dialog_Show(playerid, Dialog:CityHallMenu), Y_HOOKS_BREAK_RETURN_1);


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, -2236.9150, 130.1768, 1035.4141))
			{
				callcmd::buygam(playerid, "");

				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, -71.5424, 1366.1405, 1080.2185))
			{
				if(player_info[playerid][pd_faction] != F_BALLAS)
					return (SendClientMessage(playerid, CGRADD, "Вы не состоите в Ballas Gang"), Y_HOOKS_BREAK_RETURN_1);


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::gangmenu(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 300.4796, 305.7785, 1003.5391))
			{
				if(player_info[playerid][pd_faction] != F_VAGOS)
					return (SendClientMessage(playerid, CGRADD, "Вы не состоите в Vagos Gang"), Y_HOOKS_BREAK_RETURN_1);


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::gangmenu(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 2492.0986, -1710.9407, 1014.7422))
			{
				if(player_info[playerid][pd_faction] != F_GROVE)
					return (SendClientMessage(playerid, CGRADD, "Вы не состоите в Grove Gang"), Y_HOOKS_BREAK_RETURN_1);


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::gangmenu(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, -45.9193, 1401.2159, 1084.4370))
			{
				if(player_info[playerid][pd_faction] != F_AZTECAS)
					return (SendClientMessage(playerid, CGRADD, "Вы не состоите в AZTEC Gang"), Y_HOOKS_BREAK_RETURN_1);


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::gangmenu(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 2818.5454, -1173.1067, 1025.5703))
			{
				if(player_info[playerid][pd_faction] != F_RIFA)
					return (SendClientMessage(playerid, CGRADD, "Вы не состоите в Rifa Gang"), Y_HOOKS_BREAK_RETURN_1);


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				callcmd::gangmenu(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 2308.8201, -13.2660, 26.7422))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0, SYNC_ALL);
				callcmd::atmbank(playerid, "");


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 355.2626, 154.1548, 1025.7891))
			{
				if(!election_active)
					return Y_HOOKS_BREAK_RETURN_1;


				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				if(player_info[playerid][pd_vote_cooldown] > gettime())
					return (SendClientMessage(playerid, CGRADD, "Вы уже голосовали. Повторное голосование невозможно"), Y_HOOKS_BREAK_RETURN_1);


				if(!ballot_taken[playerid])
					return (SendClientMessage(playerid, CGRADD, "Вы не взяли бюллетень. Пройдите в первую комнату"), Y_HOOKS_BREAK_RETURN_1);


				callcmd::candidates(playerid, "");
				ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0, SYNC_ALL);


				return Y_HOOKS_BREAK_RETURN_1;
			}


			if(IsPlayerInRangeOfPoint(playerid, 3.0, 362.9060, 154.0013, 1025.7964))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				if(!election_active)
					return Y_HOOKS_BREAK_RETURN_1;


				if(player_info[playerid][pd_level] < 3)
					return (SendClientMessage(playerid, CGRADD, "Для участия в голосование необходим третий уровень"), Y_HOOKS_BREAK_RETURN_1);


				if(player_info[playerid][pd_vote_cooldown] > gettime())
					return (SendClientMessage(playerid, CGRADD, "Вы уже голосовали. Повторное голосование невозможно"), Y_HOOKS_BREAK_RETURN_1);


				if(ballot_taken[playerid])
					return (SendClientMessage(playerid, CGRADD, "Вы уже взяли бюллетень. Пройдите в следующую комнату для голосования"), Y_HOOKS_BREAK_RETURN_1);


				ballot_taken[playerid] = true;


				ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0, SYNC_ALL);
				SetPlayerAttachedObject(
					playerid,
					0,
					2953,
					5,
					0.047262,
					0.033149,
					0.000000,
					0.000000,
					0.000000,
					0.000000,
					1.000000,
					1.000000,
					1.000000
				);
				SendClientMessage(
					playerid,
					CBLUEE,
					"Вы взяли бюллетень, проходите в следующую комнату для голосования в выборах"
				);


				return Y_HOOKS_BREAK_RETURN_1;
			}

			else if(IsPlayerInRangeOfPoint(playerid, 5.0, 2308.8757, -2.2228, 26.7422))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
					return Y_HOOKS_BREAK_RETURN_1;


				if(player_info[playerid][pd_business] == NO_BUSINESS)
					return (SendClientMessage(playerid, CGRADD, MSG_NO_BUSINESS), Y_HOOKS_BREAK_RETURN_1);


				Dialog_Open(
					playerid,
					Dialog:PayElectricity,
					DIALOG_STYLE_INPUT,
					"{30C3F0}Пополнить банк:",
					"Введите сумму, которую вы хотите перевести:",
					"Ok",
					BUTTON_CANCEL
				);


				return Y_HOOKS_BREAK_RETURN_1;
			}

			else if(IsPlayerInRangeOfPoint(playerid, 2.0, 2309.1899, -8.5410, 26.7422))
			{
				if(player_info[playerid][pd_house_refund] <= 0)
					return (SendClientMessage(playerid, CGRADD, "Нет денег за ваш дом."), Y_HOOKS_BREAK_RETURN_1);


				GivePlayerMoneyAC(playerid, player_info[playerid][pd_house_refund]);
				SendClientMessage(
					playerid,
					CYELLOW,
					"Банк вернул вам $%i за ваш дом!",
					player_info[playerid][pd_house_refund]
				);


				player_info[playerid][pd_house_refund] = 0;
				player_info[playerid][pd_login_notice] = 0;


				SavePlayer(playerid);


				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}
