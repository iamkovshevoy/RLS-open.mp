// core: key state events
#if defined _RLS_CORE_KEY_EVENTS_INC
	#endinput
#endif
#define _RLS_CORE_KEY_EVENTS_INC

// Key_FireZone
hook OnPlayerKeyStateChange@0(playerid, KEY:newkeys, KEY:oldkeys)
{
	if( (newkeys & KEY_FIRE) || ( (newkeys & KEY_AIM) && (oldkeys & KEY_AIM) && (newkeys & KEY_SECONDARY_ATTACK) ) )
	{
		if(PlayerToPoint(20.0,playerid,522.4147,-1812.9047,6.5781))//Меняем На Свои.
		{
			SendClientMessage(playerid, 0xFFFFFFAA, "Зелёная Зона ДМ/ДБ Запрещено");
			TogglePlayerControllable(playerid, false);
			SetTimerEx("UnfreezePlayer", 3000, false, "i", playerid);
		}
		return Y_HOOKS_BREAK_RETURN_1;
	}
#if defined __DEBUG
	print("OnPlayerKeyStateChange");
#endif

	return 1;
}

// Key_HouseExit
hook OnPlayerKeyStateChange@1(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:1024)
	{
		// the house is identified by the virtual world (house id + 50): no need to scan all houses
		new house_exit = GetPlayerVirtualWorld(playerid) - 50;

		if(house_exit >= 0 && house_exit < sizeof(HouseInfo) && PlayerToPoint(3, playerid, HouseInfo[house_exit][hExitX], HouseInfo[house_exit][hExitY], HouseInfo[house_exit][hExitZ]))
		{
			Dialog_Open(playerid, Dialog:Dlg_HouseExit,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Выход из дома","Хотите выйти из дома?", "Да", "Нет");
		}
	}

	return 1;
}

// Key_CharSelect
hook OnPlayerKeyStateChange@2(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:16)
	{
		if(SelectCharPlace[playerid] != 0)
		{
			TogglePlayerControllable(playerid, false);
			if(PlayerInfo[playerid][pMember] > 0)
			{
				ShowMenuForPlayer(ChoseSkin,playerid);
			}
			if(PlayerInfo[playerid][pMember] == 0)
			{
				if(PlayerInfo[playerid][pSex] == 1)
				{
					ShowMenuForPlayer(skinShopMenu[0],playerid);
				}
				if(PlayerInfo[playerid][pSex] == 2)
				{
					ShowMenuForPlayer(skinShopMenu[1],playerid);
				}
			}
			if(PlayerInfo[playerid][pTutorial] == 0)
			{
				if(PlayerInfo[playerid][pSex] == 1)
				{
					ShowMenuForPlayer(bomj[0],playerid);
				}
				if(PlayerInfo[playerid][pSex] == 2)
				{
					ShowMenuForPlayer(bomj[1],playerid);
				}
			}
		}
	}

	return 1;
}

// Key_Showroom
hook OnPlayerKeyStateChange@3(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:64)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			callcmd::nextcar(playerid, g_noParams);
		}
	}
	if(newkeys == KEY:16384)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			callcmd::selestcolorhh(playerid, g_noParams);
		}
	}
	if(newkeys == KEY:128)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			callcmd::changecolorss(playerid, g_noParams);
		}
	}
	if(newkeys == KEY:8192)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			callcmd::selestcolorhhss(playerid, g_noParams);
		}
	}
	if(newkeys == KEY:2)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			if(GetPlayerVirtualWorld(playerid) == world[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopD,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы действительно хотите покинуть автосалон?","Да","Нет");//Автосалон 1
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(GetPlayerVirtualWorld(playerid) == world1[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopE,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы действительно хотите покинуть автосалон?","Да","Нет");//Автосалон 2
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(GetPlayerVirtualWorld(playerid) == world2[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopF,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы действительно хотите покинуть автосалон?","Да","Нет");//Автосалон 3
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

// Key_BoxLesson
hook OnPlayerKeyStateChange@4(playerid, KEY:newkeys, KEY:oldkeys)
{
	new string[90];

	if(newkeys & KEY_SECONDARY_ATTACK  || (newkeys & KEY_SUBMISSION  && newkeys & KEY_SECONDARY_ATTACK ))
	{
		if(boxTrainingPoints[playerid] >= 500)
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Урок закончен, чтобы продолжить начните новый урок у тренера");
			ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,FORCE_SYNC:1);
			format(string,sizeof(string), "Устал");
			SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
		}
	}

	return 1;
}

// Key_ShowroomEnter
hook OnPlayerKeyStateChange@5(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:16)
	{
		if(IsPlayerInRangeOfPoint(playerid,30,-1655.9785,1209.4010,20.9879))
		{
			if(GetPlayerVirtualWorld(playerid) == 0)
			{
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(GetPlayerVirtualWorld(playerid) == world[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopA,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы уверены что хотите купить этот транспорт?","Да","Нет");//салон 1
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(GetPlayerVirtualWorld(playerid) == world1[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopB,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы уверены что хотите купить этот транспорт?","Да","Нет");//салон 2
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(GetPlayerVirtualWorld(playerid) == world2[playerid])
			{
				Dialog_Open(playerid, Dialog:Dlg_CarShopC,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Покупка автомобиля","Вы уверены что хотите купить этот транспорт?","Да","Нет");//салон 3
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

// Key_Combat
hook OnPlayerKeyStateChange@6(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_FIRE  || (newkeys & KEY_SPRINT && newkeys & KEY_FIRE ))
	{
		if(IsInAntiDm(playerid))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
#if defined __DEBUG
				print("IsAAntidm");
#endif
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}
	if(newkeys & KEY_SPRINT && newkeys & KEY_SECONDARY_ATTACK)
	{
		if(IsInAntiDm(playerid))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
#if defined __DEBUG
				print("IsAAntidm");
#endif
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

// Key_Crouch
hook OnPlayerKeyStateChange@7(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY_CROUCH)
	{
#if defined __DEBUG
		print("newkeys == KEY_CROUCH)");
#endif
		//-------------мастерская 0
		if(PlayerToPoint(3.0,playerid,1644.0469,2196.9868,10.8203))
		{
			new tmpcar = GetPlayerVehicleID(playerid);

			if(tmpcar == 0 || tmpcar != caridhouse[playerid])
			{
				SendClientMessage(playerid,COLOR_GREY,"Вы не в своей машине...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(IsAPlane(tmpcar))
			{
				SendClientMessage(playerid,COLOR_GREY,"Не допустимый транспорт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCash] < 100000)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас менее 100 000 вирт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCarModel] == 462)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет машины!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет дома!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[0][abPlaces] != 255)
			{
				SendClientMessage(playerid,COLOR_GREY,"Мастерская обслуживает клиента, подождите...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[0][abWorkers] ==0)
			{
				SendClientMessage(playerid,COLOR_GREY,"У мастерской нет рабочих...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			AvtoInfo[0][abPlaces] = 1;
			AvtoInfo[0][abVisits] += 1;
			mesto[playerid] = 0;
			SetVehiclePos(tmpcar, 608.9133,-14.4088,1000.5442);
			SetVehicleZAngle(tmpcar, 335.0551);
			SetPlayerInterior(playerid,AvtoInfo[0][abInterior]);
			SetPlayerVirtualWorld(playerid,AvtoInfo[0][abWorld]);
			LinkVehicleToInterior(tmpcar, AvtoInfo[0][abInterior]);
			SetVehicleVirtualWorld(tmpcar, AvtoInfo[0][abWorld]);
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),VEHICLE_PARAMS_OFF,VEHICLE_PARAMS_OFF,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
			SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины, и закажите тюнинг /buytune");
			SendClientMessage(playerid,COLOR_GRAD1,"Если механиков нет, введите /out");
			if(repairdvig[playerid] >0)
			{
				SendClientMessage(playerid,COLOR_LIGHTGREEN,"Ваша заявка, о ремонте двигателя всё еще активна, сообщите об этом механикам!");
			}
			SetPlayerFacingAngle(playerid, 182.338348);
			SetPlayerCameraPos(playerid,607.4187,-9.2344,1000.9146); //
			SetPlayerCameraLookAt(playerid,608.4196,-14.1343,1000.5436);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		//----------------мастерская 1
		if(PlayerToPoint(3.0,playerid,-1786.8265,1206.1196,25.1250))
		{
			new tmpcar = GetPlayerVehicleID(playerid);

			if(tmpcar == 0 || tmpcar != caridhouse[playerid])
			{
				SendClientMessage(playerid,COLOR_GREY,"Вы не в своей машине...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(IsAPlane(tmpcar))
			{
				SendClientMessage(playerid,COLOR_GREY,"Не допустимый транспорт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCash] < 100000)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас менее 100 000 вирт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCarModel] == 462)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет машины!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет дома!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[1][abPlaces] !=255)
			{
				SendClientMessage(playerid,COLOR_GREY,"Мастерская обслуживает клиента, подождите...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[1][abWorkers] ==0)
			{
				SendClientMessage(playerid,COLOR_GREY,"У мастерской нет рабочих...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			AvtoInfo[1][abPlaces] = 1;
			AvtoInfo[1][abVisits] += 1;
			mesto[playerid] = 1;
			SetVehiclePos(tmpcar, 608.9133,-14.4088,1000.5442);
			SetVehicleZAngle(tmpcar, 335.0551);
			SetPlayerInterior(playerid,AvtoInfo[1][abInterior]);
			SetPlayerVirtualWorld(playerid,AvtoInfo[1][abWorld]);
			LinkVehicleToInterior(tmpcar, AvtoInfo[1][abInterior]);
			SetVehicleVirtualWorld(tmpcar, AvtoInfo[1][abWorld]);
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),VEHICLE_PARAMS_OFF,VEHICLE_PARAMS_OFF,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
			SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины, и закажите тюнинг /buytune");
			SendClientMessage(playerid,COLOR_GRAD1,"Если механиков нет, введите /out");
			if(repairdvig[playerid] >0)
			{
				SendClientMessage(playerid,COLOR_LIGHTGREEN,"Ваша заявка, о ремонте двигателя всё еще активна, сообщите об этом механикам!");
			}
			SetPlayerFacingAngle(playerid, 182.338348);
			SetPlayerCameraPos(playerid,607.4187,-9.2344,1000.9146); //
			SetPlayerCameraLookAt(playerid,608.4196,-14.1343,1000.5436);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		//----------------мастерская 2
		if(PlayerToPoint(3.0,playerid,844.7690,-600.3463,18.4219))
		{
			new tmpcar = GetPlayerVehicleID(playerid);

			if(tmpcar == 0 || tmpcar != caridhouse[playerid])
			{
				SendClientMessage(playerid,COLOR_GREY,"Вы не в своей машине...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(IsAPlane(tmpcar))
			{
				SendClientMessage(playerid,COLOR_GREY,"Не допустимый транспорт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCash] < 100000)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас менее 100 000 вирт...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pCarModel] == 462)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет машины!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
			{
				SendClientMessage(playerid,COLOR_GREY,"У вас нет дома!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[2][abPlaces] !=255)
			{
				SendClientMessage(playerid,COLOR_GREY,"Мастерская обслуживает клиента, подождите...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(AvtoInfo[2][abWorkers] ==0)
			{
				SendClientMessage(playerid,COLOR_GREY,"У мастерской нет рабочих...");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			AvtoInfo[2][abPlaces] = 1;
			AvtoInfo[2][abVisits] += 1;
			mesto[playerid] = 2;
			SetVehiclePos(tmpcar, 608.9133,-14.4088,1000.5442);
			SetVehicleZAngle(tmpcar, 335.0551);
			SetPlayerInterior(playerid,AvtoInfo[2][abInterior]);
			SetPlayerVirtualWorld(playerid,AvtoInfo[2][abWorld]);
			LinkVehicleToInterior(tmpcar, AvtoInfo[2][abInterior]);
			SetVehicleVirtualWorld(tmpcar, AvtoInfo[2][abWorld]);
			SetVehicleParamsEx(GetPlayerVehicleID(playerid),VEHICLE_PARAMS_OFF,VEHICLE_PARAMS_OFF,vehAlarm,vehDoors,VEHICLE_PARAMS_ON,vehBoot,vehObjective);
			SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины, и закажите тюнинг /buytune");
			SendClientMessage(playerid,COLOR_GRAD1,"Если механиков нет, введите /out");
			if(repairdvig[playerid] >0)
			{
				SendClientMessage(playerid,COLOR_LIGHTGREEN,"Ваша заявка, о ремонте двигателя всё еще активна, сообщите об этом механикам!");
			}
			SetPlayerFacingAngle(playerid, 182.338348);
			SetPlayerCameraPos(playerid,607.4187,-9.2344,1000.9146); //
			SetPlayerCameraLookAt(playerid,608.4196,-14.1343,1000.5436);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pMember] == 19 || PlayerInfo[playerid][pLeader] == 19)//сигнал
		{
			if(IsPlayerConnected(playerid))
			{
				if(PlayerToPoint(8.0,playerid,290.2172,1822.6295,17.6406))
				{
					if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
					{
						if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 416 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 432 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 433)
						{
							SendClientMessage(playerid,COLOR_GREY,"Попробуйте в объезд!");
							return Y_HOOKS_BREAK_RETURN_1;
						}
						new tmpcar = GetPlayerVehicleID(playerid);

						SetVehiclePos(tmpcar, 282.0428, 1822.5503, 17.6406);
					}
				}
				else if(PlayerToPoint(8.0,playerid,282.0428,1822.5503,17.6406))
				{
					if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 416 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 432 || GetVehicleModel(GetPlayerVehicleID(playerid)) == 433)
					{
						SendClientMessage(playerid,COLOR_GREY,"Попробуйте в объезд!");
						return Y_HOOKS_BREAK_RETURN_1;
					}
					new tmpcar = GetPlayerVehicleID(playerid);

					SetVehiclePos(tmpcar, 290.2172,1822.6295,17.6406);
					return Y_HOOKS_BREAK_RETURN_1;
				}
			}
		}
	}
	//избиение

	return 1;
}

// Key_MafiaActions
hook OnPlayerKeyStateChange@8(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_HANDBRAKE && newkeys & KEY_SECONDARY_ATTACK && IsAMafia(playerid))
	{
		if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) return Y_HOOKS_BREAK_RETURN_1;

		new giveplayerid = GetClosestPlayer(playerid); // -1 = nobody else is online

		if(giveplayerid != -1 && GetPlayerState(giveplayerid) == PLAYER_STATE_ONFOOT && ProxDetectorS(8.0, playerid, giveplayerid))
		{
			new Float:health;

			GetPlayerHealth(giveplayerid, health);

			new faction = PlayerInfo[playerid][pMember];

			if((faction == 5 || faction == 6 || faction == 14) && racketOffer[giveplayerid] < 999 && health <= 25 && PlayerInfo[giveplayerid][pJob] != 0)
			{
				SendClientMessage(playerid,COLOR_GREEN,"Вы избили должника до 25 хп, крыша была автоматически установлена!");
				PlayerInfo[giveplayerid][pRacketFaction] = faction;
				racketOffer[giveplayerid] = 999;

				return Y_HOOKS_BREAK_RETURN_1;
			}

			//Долг
			new racket = PlayerInfo[giveplayerid][pRacketFaction];

			if((racket == 5 || racket == 6 || racket == 14) && health <= 25 && PlayerInfo[giveplayerid][pRacketUsed] != 0)
			{
				if(PlayerInfo[giveplayerid][pDebt] < 50)
				{
					SendClientMessage(playerid,COLOR_GRAD1,"Он/Она еще ничего не заработал(а)!");
					return Y_HOOKS_BREAK_RETURN_1;
				}

				SendClientMessage(playerid,COLOR_GREEN,"Вы избили должника до 25 хп, долг был выбит");

				switch(racket)
				{
					case 5: MafiaBank[0][nLcn] += PlayerInfo[giveplayerid][pDebt];
					case 6: MafiaBank[0][nYakuza] += PlayerInfo[giveplayerid][pDebt];
					case 14: MafiaBank[0][nRm] += PlayerInfo[giveplayerid][pDebt];
				}

				PlayerInfo[giveplayerid][pDebt] = 0;
				PlayerInfo[giveplayerid][pRacketUsed] = 0;

				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}
	//----------------------------------- [ Тренер ]----------------------------------------

	return 1;
}

// Key_Gym
hook OnPlayerKeyStateChange@9(playerid, KEY:newkeys, KEY:oldkeys)
{
	new string[90];

	if(newkeys & KEY_HANDBRAKE  && newkeys & KEY_SECONDARY_ATTACK )
	{
		if(PlayerToPoint(3.0,playerid,768.5205,-2.8860,1000.7214))
		{
#if defined __DEBUG
			print("if(newkeys & KEY_HANDBRAKE  && newkeys & KEY_SECONDARY_ATTACK ");
#endif
			if(PlayerInfo[playerid][pBoxSkill] >= 5000)
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Вы уже владеете данным стилем искусства");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pBoxStyle] == 1)
			{
				if(PlayerInfo[playerid][pBoxSkill] >= 2500)
				{
					if(PlayerInfo[playerid][pBoxSkill] == 2500)
					{
						SendClientMessage(playerid, COLOR_GREEN, "Ваш навык владения техникой стиля повысился");
					}
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_BOXING);
					PlayerInfo[playerid][pBoxSkill] += 1;
					boxTrainingPoints[playerid] +=2;
					format(string, sizeof(string), "+ %i / 5000 BOX", PlayerInfo[playerid][pBoxSkill]);
					GameTextForPlayer(playerid, string, 2000, 1);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				PlayerInfo[playerid][pBoxSkill] += 1;
				boxTrainingPoints[playerid] +=2;
				format(string, sizeof(string), "~w~+ %i / 5000 BOX", PlayerInfo[playerid][pBoxSkill]);
				GameTextForPlayer(playerid, string, 2000, 1);
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
				return Y_HOOKS_BREAK_RETURN_1;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Тренер не проводил с Вами занятий по Боксу");
				ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
		else if(PlayerToPoint(3.0,playerid,761.1723,11.3122,1001.1639))
		{
			if(PlayerInfo[playerid][pKickboxSkill] >= 5000)
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Вы уже владеете данным стилем искусства");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pKickStyle] == 1)
			{
				if(PlayerInfo[playerid][pKickboxSkill] >= 2500)
				{
					if(PlayerInfo[playerid][pKickboxSkill] == 2500)
					{
						SendClientMessage(playerid, COLOR_GREEN, "Ваш навык владения техникой стиля повысился");
					}
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_KNEEHEAD);
					PlayerInfo[playerid][pKickboxSkill] += 1;
					boxTrainingPoints[playerid] +=2;
					format(string, sizeof(string), "+ %i / 5000 KICKBOX", PlayerInfo[playerid][pKickboxSkill]);
					GameTextForPlayer(playerid, string, 2000, 1);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				PlayerInfo[playerid][pKickboxSkill] += 1;
				boxTrainingPoints[playerid] +=2;
				format(string, sizeof(string), "~w~+ %i / 5000 KICKBOX", PlayerInfo[playerid][pKickboxSkill]);
				GameTextForPlayer(playerid, string, 2000, 1);
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
				return Y_HOOKS_BREAK_RETURN_1;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Тренер не проводил с Вами занятий по Кик - Боксу");
				ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
		else if(PlayerToPoint(3.0,playerid,769.8723,14.4393,1000.6978))
		{
			if(PlayerInfo[playerid][pKungFuSkill] >= 5000)
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Вы уже владеете данным стилем искусства");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerInfo[playerid][pKungFuStyle] == 1 )
			{
				if(PlayerInfo[playerid][pKungFuSkill] >= 2500)
				{
					if(PlayerInfo[playerid][pKungFuSkill] == 2500)
					{
						SendClientMessage(playerid, COLOR_GREEN, "Ваш навык владения техникой стиля повысился");
					}
					PlayerInfo[playerid][pKungFuSkill] += 1;
					boxTrainingPoints[playerid] +=2;
					format(string, sizeof(string), "+ %i / 5000 KONG FU", PlayerInfo[playerid][pKungFuSkill]);
					GameTextForPlayer(playerid, string, 2000, 1);
					SetPlayerFightingStyle (playerid, FIGHT_STYLE_KUNGFU);
					return Y_HOOKS_BREAK_RETURN_1;
				}
				PlayerInfo[playerid][pKungFuSkill] += 1;
				boxTrainingPoints[playerid] +=2;
				format(string, sizeof(string), "~w~+ %i / 5000 KONG FU", PlayerInfo[playerid][pKungFuSkill]);
				GameTextForPlayer(playerid, string, 2000, 1);
				SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
			}
			else
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Тренер не проводил с Вами занятий по Конг - Фу");
				ApplyAnimation(playerid,"FAT","IDLE_tired",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
		if(IsInAntiDm(playerid))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
#if defined __DEBUG
				print("IsAAntidm");
#endif
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}
	else if(newkeys == KEY_SUBMISSION)
	{
#if defined __DEBUG
		print("OnPlayerCommandText(playerid");
#endif
		callcmd::en(playerid, g_noParams);
	}

	return 1;
}

// Key_LoaderJob
hook OnPlayerKeyStateChange@10(playerid, KEY:newkeys, KEY:oldkeys)
{
	if((newkeys & KEY_SPRINT && newkeys & KEY_JUMP))
	{
		if(Works[playerid] == true && JobCP[playerid] == 2)
		{
			bagCarrySeconds[playerid] =1;
			if(IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751)) return Y_HOOKS_BREAK_RETURN_1;
			SendClientMessage(playerid,COLOR_RED,"Вы уронили мешок!");
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			JobCP[playerid] = 1;
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}
	if((newkeys & KEY_JUMP) && !(oldkeys & KEY_JUMP))
	{
		if(Works[playerid] == true && JobCP[playerid] == 2)
		{
			bagCarrySeconds[playerid] =1;
			if(IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751)) return Y_HOOKS_BREAK_RETURN_1;
			SendClientMessage(playerid,COLOR_RED,"Вы уронили мешок!");
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			JobCP[playerid] = 1;

			return Y_HOOKS_BREAK_RETURN_1;
		}
	}
	if(newkeys & KEY_SECONDARY_ATTACK  || (newkeys & KEY_SUBMISSION  && newkeys & KEY_SECONDARY_ATTACK ))
	{
		if(Works[playerid] == true && JobCP[playerid] == 2)
		{
			bagCarrySeconds[playerid] =1;
			if(IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751)) return Y_HOOKS_BREAK_RETURN_1;
			SendClientMessage(playerid,COLOR_RED,"Вы уронили мешок!");
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			JobCP[playerid] = 1;
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}
	if(newkeys & KEY_FIRE)
	{
		if(Works[playerid] == true && JobCP[playerid] == 2)
		{
			bagCarrySeconds[playerid] =1;
			if(IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751)) return Y_HOOKS_BREAK_RETURN_1;
			SendClientMessage(playerid,COLOR_RED,"Вы уронили мешок!");
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			JobCP[playerid] = 1;
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}

// Key_Atm
hook OnPlayerKeyStateChange@11(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:16)
	{
		if(!IsPlayerInAnyVehicle(playerid))
		{
			if(IsABankomat(playerid))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) { return Y_HOOKS_BREAK_RETURN_1; }
				ApplyAnimation(playerid,"CRIB","CRIB_Use_Switch",4.0,false,false,false,false,0);
				new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

				Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(PlayerToPoint(3.0,playerid,2308.8201,-13.2660,26.7422))
			{
				if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT) { return Y_HOOKS_BREAK_RETURN_1; }
				ApplyAnimation(playerid,"CRIB","CRIB_Use_Switch",4.0,false,false,false,false,0);
				new listitems[] = "[1] Снять со счёта\n[2] Положить на счёт\n[3] Информация\n[4] Пополнить счёт бизнеса\n[5] Забрать деньги за дом";

				Dialog_Open(playerid, Dialog:Dlg_BankMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Банковские услуги", listitems, "Выбрать", "Закрыть");
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

// Key_Food
hook OnPlayerKeyStateChange@12(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:16)
	{
		if(IsAFoods(playerid))
		{
			ClearAnimations(playerid, FORCE_SYNC:1);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}
	//----------------------------------------------[ Ящики ]-------------------------

	return 1;
}

// Key_GangMats
hook OnPlayerKeyStateChange@13(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys & KEY_SPRINT && newkeys & KEY_JUMP)
	{
		if(IsAGang(playerid))
		{
			if(usemats[playerid] == 1)
			{
				RemovePlayerAttachedObject(playerid,1);
				SendClientMessage(playerid,COLOR_RED,"Вы уронили Ящик!");
				PlayerInfo[playerid][pMats] = max(PlayerInfo[playerid][pMats] - 250, 0);
				usemats[playerid] = 0;
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}
	if(newkeys == KEY_FIRE)
	{
		if(IsAGang(playerid))
		{
			if(usemats[playerid] == 1)
			{
#if defined __DEBUG
				print("if(newkeys == KEY_FIRE)");
#endif
				RemovePlayerAttachedObject(playerid,1);
				SendClientMessage(playerid,COLOR_RED,"Вы уронили Ящик!");
				PlayerInfo[playerid][pMats] = max(PlayerInfo[playerid][pMats] - 250, 0);
				usemats[playerid] = 0;
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}
	if(newkeys & KEY_SECONDARY_ATTACK  || (newkeys & KEY_SUBMISSION  && newkeys & KEY_SECONDARY_ATTACK ))
	{
		if(IsAGang(playerid))
		{
			if(usemats[playerid] == 1)
			{
				RemovePlayerAttachedObject(playerid,1);
				SendClientMessage(playerid,COLOR_RED,"Вы уронили Ящик!");
				PlayerInfo[playerid][pMats] = max(PlayerInfo[playerid][pMats] - 250, 0);
				usemats[playerid] = 0;
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

// Key_Radio
hook OnPlayerKeyStateChange@14(playerid, KEY:newkeys, KEY:oldkeys)
{
	if(newkeys == KEY:2)// Быстро докладывать по рации
	{
		if(PlayerInfo[playerid][pMember] == 3 || PlayerInfo[playerid][pMember] == 19)
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				Dialog_Open(
					playerid,
					Dialog:Dlg_MessagePick,
					DIALOG_STYLE:DIALOG_STYLE_LIST,
					"Выберите сообщение",
					"- Без происшествий!\n- Нужна помощь!\n- Замечен нарушитель!\n- Подтверждаю!\n- Накаленная обстановка, вооруженное нападение!\n- Проникновение\n- Доложите обстановку!",
					"Выбрать",
					"Отмена"
				);
				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}
