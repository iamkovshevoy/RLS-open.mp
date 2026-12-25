// core: vehicle_events
#if defined _RLS_CORE_VEHICLE_EVENTS_INC
	#endinput
#endif
#define _RLS_CORE_VEHICLE_EVENTS_INC



public OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
#if defined __DEBUG
	print("OnPlayerEnterVehicle");
#endif
	SetVehicleParamsForPlayer(vehicleid, playerid, 0, gCarLock[vehicleid]);
	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	Refueling[playerid] = 0;

	return 1;
}

// State_DriverFlags
// The vehicle the player was in last: on PLAYER_STATE_ONFOOT GetPlayerVehicleID() returns 0
static g_last_vehicle[MAX_PLAYERS];

hook OnPlayerStateChange@0(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	// the speedometer ticks only for a driver
	if(oldstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_DRIVER)
	{
		Speedo_Stop(playerid);
	}
	if(newstate == PLAYER_STATE_DRIVER)
	{
		g_speedo_cache[playerid][0] = -1;
		g_speedo_cache[playerid][1] = -1;
		g_speedo_cache[playerid][2] = -1;
		STimer[playerid] = SetTimerEx("Speedometer_Update", Update, true, "d", playerid);
	}
	if(newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER)
	{
		g_last_vehicle[playerid] = GetPlayerVehicleID(playerid);
	}

	return 1;
}

// State_LeaveVehicle
hook OnPlayerStateChange@1(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(newstate == PLAYER_STATE_DRIVER && Type == 2)
	{
		SurfGuard_Off(playerid);

		new surf_car = GetPlayerVehicleID(playerid);

		if(surf_car > 0 && surf_car < MAX_VEHICLES)
		{
			g_surf_car[playerid] = surf_car;
			g_surf_guard[surf_car] = 1;
		}
	}
	if(oldstate == PLAYER_STATE_DRIVER)
	{
		SurfGuard_Off(playerid);
	}

	return 1;
}

// State_OnFoot
hook OnPlayerStateChange@2(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(newstate == PLAYER_STATE_ONFOOT)
	{
		new Veh = g_last_vehicle[playerid];
		new bool:race_started = RaceCP[playerid] != 0; // a registered player may leave a usual car before the start
		if(TransportDuty[playerid] > 0 && oldstate == PLAYER_STATE_DRIVER && Veh >= taxicar[0] && Veh <= taxicar[40])
		{
			SetVehicleToRespawn(Veh);
		}
		if(PlayerInfo[playerid][pJob]  ==2)
		{
			if(gcontract[playerid] == 1)
			{
				Label_Free(mechanicLabel3d[Veh]);
				gcontract[playerid] = 0;
			}
		}
		if(PlayerKarting[playerid] != 0)
		{
			SendClientMessage(playerid, COLOR_NEWS, "Вы были дисквалифицированы!");
			Cp_ClearRace(playerid);
			if(race_started) DestroyVehicle(Veh);
			RaceCP[playerid] = 0;
			raceCheckpointsDone[playerid] = 0;
			TogglePlayerControllable(playerid, true);
			Player_Teleport(playerid, 3, 831.9918, 1.6614, 1004.1797, 39.0413);
			PlayerKarting[playerid] = 0;
			TextDrawHideForPlayer(playerid,Box);
			TextDrawHideForPlayer(playerid,Speed);
			PlayerTextDrawHide(playerid, SpeedShow[playerid]);
			TextDrawHideForPlayer(playerid,Fuel);
			PlayerTextDrawHide(playerid, FuelShow[playerid]);
			TextDrawHideForPlayer(playerid,Status);
			PlayerTextDrawHide(playerid, StatusShow[playerid]);
			PlayerTextDrawHide(playerid, KMShow[playerid]);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(Playermoto[playerid] != 0)
		{
			SendClientMessage(playerid, COLOR_NEWS, "Вы были дисквалифицированы!");
			Cp_ClearRace(playerid);
			if(race_started) DestroyVehicle(Veh);
			RaceCP[playerid] = 0;
			motochet[playerid] = 0;
			TogglePlayerControllable(playerid, true);
			Player_Teleport(playerid, 0, 2690.2271, -1700.9700, 10.4215, 45.9013);
			Playermoto[playerid] = 0;
			TextDrawHideForPlayer(playerid,Box);
			TextDrawHideForPlayer(playerid,Speed);
			PlayerTextDrawHide(playerid, SpeedShow[playerid]);
			TextDrawHideForPlayer(playerid,Fuel);
			PlayerTextDrawHide(playerid, FuelShow[playerid]);
			TextDrawHideForPlayer(playerid,Status);
			PlayerTextDrawHide(playerid, StatusShow[playerid]);
			PlayerTextDrawHide(playerid, KMShow[playerid]);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(Live_Partner(playerid, 0) != INVALID_PLAYER_ID || Live_Partner(playerid, 1) != INVALID_PLAYER_ID || Live_Partner(playerid, 2) != INVALID_PLAYER_ID)
		{
			Live_End(playerid);

			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(AutoBusJob[playerid] >= 1)
		{
			Label_Free(taxiFareLabel3d[playerid]);
			JobCarTime[playerid] = 16;
			SendClientMessage(playerid, COLOR_WHITE, "У вас есть 15 секунд, чтобы вернуться в транспорт!");
		}
		if(TakingLesson[playerid] == 1)
		{
			SendClientMessage(playerid, COLOR_RED, "Автосдача прекращена, вы покинули автомобиль");
			Cp_ClearRace(playerid); CP[playerid] = 0; /*SweepCP[playerid] = 30;*/
			TakingLesson[playerid] = 0;
			SetVehicleToRespawn(Veh);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}

// State_Speedometer
hook OnPlayerStateChange@3(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	new tacha = GetPlayerVehicleID(playerid);

	if(newstate == PLAYER_STATE_DRIVER)//если входит в авто мы показываем ему текстдрав
	{
		if(PlayerKarting[playerid] == 0)
		{
			if(!IsAPlane(tacha))
			{
				TextDrawShowForPlayer(playerid,Box);
				TextDrawShowForPlayer(playerid,Speed);
				PlayerTextDrawShow(playerid, SpeedShow[playerid]);
				TextDrawShowForPlayer(playerid,Fuel);
				PlayerTextDrawShow(playerid, FuelShow[playerid]);
				TextDrawShowForPlayer(playerid,Status);
				PlayerTextDrawShow(playerid, StatusShow[playerid]);
				PlayerTextDrawShow(playerid, KMShow[playerid]);
			}
		}
	}
	else if(newstate == PLAYER_STATE_ONFOOT)//выходит скрываем
	{
		TextDrawHideForPlayer(playerid,Box);
		TextDrawHideForPlayer(playerid,Speed);
		PlayerTextDrawHide(playerid, SpeedShow[playerid]);
		TextDrawHideForPlayer(playerid,Fuel);
		PlayerTextDrawHide(playerid, FuelShow[playerid]);
		TextDrawHideForPlayer(playerid,Status);
		PlayerTextDrawHide(playerid, StatusShow[playerid]);
		PlayerTextDrawHide(playerid, KMShow[playerid]);
	}

	return 1;
}

// State_DriverEnter
hook OnPlayerStateChange@4(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	new caridi = GetPlayerVehicleID(playerid);

	if(newstate == PLAYER_STATE_DRIVER)
	{
		if(Fuell[caridi] <= 0)
		{
			SendClientMessage(playerid, COLOR_RED, "В автомобиле нет бензина");
			SendClientMessage(playerid, COLOR_GREEN, "{62AD50}Используйте телефон {FFFFFF}(( /call )) {62AD50}вызвать механика / таксиста");
			PlayerInfo[playerid][pFuelCar] = 0;
		}
		if(GetVehicleModel(caridi) != 481 && GetVehicleModel(caridi) != 509 && GetVehicleModel(caridi) != 510)
		{
			if(engineStarted[playerid] == 0)
			{
				SendClientMessage(playerid,COLOR_GREEN,"{26931c}Чтобы завести двигатель нажмите на клавишу {ffffff}'2'{26931c} или введите {ffffff}'/en'");
			}
		}

	}

	return 1;
}

// State_OnFootDone
hook OnPlayerStateChange@5(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	new string[90];

	if(newstate == PLAYER_STATE_ONFOOT)
	{
		new Veh = g_last_vehicle[playerid];

		if(TransportDuty[playerid] > 0)
		{
			TransportDuty[playerid] = 0; // the fare is cleared below, a new shift starts with /fare
			SendClientMessage(playerid, 0x6495EDFF, "Вы закончили рабочий день");
			Label_Free(taxiLabel3d[Veh]);
			RaceCP[playerid] = 0;
			Label_Free(taxiFareLabel3d[playerid]);
			Cp_ClearRace(playerid);
			Cash_Add(playerid, TransportMoney[playerid]);
			TransportValue[playerid] = 0; TransportMoney[playerid] = 0;
		}
		if(TransportCost[playerid] > 0 && TransportDriver[playerid] < 999)
		{
			if(IsPlayerConnected(TransportDriver[playerid]))
			{
				TransportTime[TransportDriver[playerid]] = 0;
				TransportCost[TransportDriver[playerid]] = 0;
				if(PlayerInfo[playerid][pCash] < TransportCost[playerid])
				{
					GameTextForPlayer(TransportDriver[playerid], "~r~ Fail", 5000, 1);
					GameTextForPlayer(playerid, "~r~ Fail", 5000, 1);
					SendClientMessage(TransportDriver[playerid], COLOR_GRAD1, "У пассажира не достаточно денег, чтобы заплатить!");
					SendClientMessage(playerid, COLOR_GRAD1, "У  вас не достаточно денег, чтобы заплатить!");
					TransportCost[playerid] = 0;
					TransportTime[playerid] = 0;
					TransportDriver[playerid] = 999;
					return Y_HOOKS_BREAK_RETURN_1;
				}
				TransportMoney[TransportDriver[playerid]] += TransportCost[playerid];
				Cash_Add(playerid, -(TransportCost[playerid]));
				format(string, sizeof(string), "~r~-%i",TransportCost[playerid]);
				GameTextForPlayer(playerid, string, 5000, 1);
				format(string, sizeof(string), "~g~+%i",TransportCost[playerid]);
				GameTextForPlayer(TransportDriver[playerid], string, 5000, 1);
				TransportCost[playerid] = 0;
				TransportTime[playerid] = 0;
				TransportDriver[playerid] = 999;
			}
		}
	}

	return 1;
}

// State_Passenger
hook OnPlayerStateChange@6(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{

	if(newstate == PLAYER_STATE_PASSENGER) // TAXI & BUSSES
	{
		new vehicleid = GetPlayerVehicleID(playerid);

		foreach (new i : Player)
		{
			if(i == playerid || !IsPlayerInVehicle(i, vehicleid) || GetPlayerState(i) != PLAYER_STATE_DRIVER)
			{
				continue;
			}

			if(TransportDuty[i] > 0)
			{
				if(PlayerInfo[playerid][pLevel] == 1)
				{
					SendClientMessage(playerid, 0x6495EDFF, "Для Вас проезд бесплатный");
					SendClientMessage(i, 0x6495EDFF, "Для %s проезд бесплатный", PlayerInfo[playerid][pName]);
					SendClientMessage(i, COLOR_GREEN, "Отвезите его на работу грузчика");

					return Y_HOOKS_BREAK_RETURN_1;
				}

				if(PlayerInfo[playerid][pCash] < TransportValue[i])
				{
					SendClientMessage(playerid, COLOR_GREEN, "Вам нужно %i вирт, чтобы сесть в такси.", TransportValue[i]);
					RemovePlayerFromVehicleRich(playerid);

					return Y_HOOKS_BREAK_RETURN_1;
				}

				SendClientMessage(playerid, 0x6495EDFF, "Вы заплатили таксисту %i вирт.", TransportValue[i]);
				SendClientMessage(i, 0x6495EDFF, "Пассажир %s сел в ваше такси.", PlayerInfo[playerid][pName]);
				Cash_Add(playerid, -TransportValue[i]);
				Cash_Add(i, TransportValue[i]);

				return Y_HOOKS_BREAK_RETURN_1;
			}

			// the bus fare does not depend on the taxi duty: the driver gets exactly what the passenger pays
			if(AutoBusJob[i] > 0 && AutoBusMoney[i] > 0 && IsABus(vehicleid))
			{
				if(PlayerInfo[playerid][pCash] < AutoBusMoney[i])
				{
					SendClientMessage(playerid, 0x6495EDFF, "Вам необходимо %i вирт, для того чтобы сесть.", AutoBusMoney[i]);
					RemovePlayerFromVehicleRich(playerid);

					return Y_HOOKS_BREAK_RETURN_1;
				}

				SendClientMessage(playerid, 0x6495EDFF, "Вы заплатили %i вирт Водителю автобуса.", AutoBusMoney[i]);
				SendClientMessage(i, 0x6495EDFF, "Пассажир %s вошел в ваш автобус. Вы получили %i вирт.", PlayerInfo[playerid][pName], AutoBusMoney[i]);
				Cash_Add(playerid, -AutoBusMoney[i]);
				Cash_Add(i, AutoBusMoney[i]);

				return Y_HOOKS_BREAK_RETURN_1;
			}
		}
	}

	return 1;
}

enum E_VEH_ACCESS
{
	vaFirst,
	vaLast,
	vaKind, // 0 = leader or member of the faction, 1 = member of the faction, 2 = civilian with this job
	vaValue,
	vaColor,
	vaText[64]
}

static g_veh_access[64][E_VEH_ACCESS];
static g_veh_access_count;

static VehAccess_Add(first, last, kind, value, color, const text[])
{
	if(g_veh_access_count >= sizeof g_veh_access)
	{
		return 0;
	}

	g_veh_access[g_veh_access_count][vaFirst] = first;
	g_veh_access[g_veh_access_count][vaLast] = last;
	g_veh_access[g_veh_access_count][vaKind] = kind;
	g_veh_access[g_veh_access_count][vaValue] = value;
	g_veh_access[g_veh_access_count][vaColor] = color;
	strmid(g_veh_access[g_veh_access_count][vaText], text, 0, strlen(text), 64);
	g_veh_access_count++;

	return 1;
}

// Faction / job restricted vehicles: a row is a vehicle id range and who may drive it
stock VehAccess_Init()
{
	g_veh_access_count = 0;

	VehAccess_Add(hotdogcar[0], hotdogcar[8], 2, 3, COLOR_GREY, "Вы не продавец ХотДогов");
	VehAccess_Add(lsnewscar[0], lsnewscar[5], 0, 16, COLOR_GREY, "Вы не работник Ls News!");
	VehAccess_Add(lvpdcar[0], lvpdcar[14], 0, 21, COLOR_GREY, "Вы не состоите в LVPD!");
	VehAccess_Add(ritch[0], ritch[4], 0, 8, COLOR_GREY, "Вы не работаете в Казино Рич!");
	VehAccess_Add(hitcar[0], hitcar[1], 0, 23, COLOR_GREY, "Вы не состоите в Хитманах!");
	VehAccess_Add(streetcar[0], streetcar[1], 0, 24, COLOR_GREY, "Вы не состоите в Street Rasers!");
	VehAccess_Add(ruscar[0], ruscar[11], 0, 14, COLOR_GREY, "Вы не член Русской мафии!");
	VehAccess_Add(lvnewscar[0], lvnewscar[5], 0, 20, COLOR_GREY, "Вы не работник Lv News!");
	VehAccess_Add(lcncar[0], lcncar[11], 0, 5, COLOR_GREY, "Вы не член La Cosa Nostra!");
	VehAccess_Add(yakcar[0], yakcar[6], 0, 6, COLOR_GREY, "Вы не член Yakuza!");
	VehAccess_Add(govcar[0], govcar[3], 0, 7, COLOR_GREY, "Вы не член Правительства!");
	VehAccess_Add(matsfura[0], matsfura[0], 0, 12, COLOR_GREY, "Вы не член The Ballas Gang!");
	VehAccess_Add(fbicar[0], fbicar[8], 0, 2, COLOR_GRAD1, "Вы не агент FBI!");
	VehAccess_Add(sapdcar[0], sapdcar[26], 0, 1, COLOR_GRAD1, "Вы не состоите в LSPD!");
	VehAccess_Add(medicsls[0], medicsls[5], 0, 22, COLOR_GRAD1, "Вы не медик Лос Сантос!");
	VehAccess_Add(ambu[0], ambu[14], 0, 4, COLOR_GRAD1, "Вы не медик San Fierro!");
	VehAccess_Add(mehanik[0], mehanik[12], 2, 2, COLOR_GRAD1, "Вы не механик! /gps - Мэрия");
	VehAccess_Add(sfpdcar[0], sfpdcar[28], 0, 10, COLOR_GRAD1, "Вы не состоите в SFPD!");
	VehAccess_Add(matsfuragrove[0], matsfuragrove[0], 0, 15, COLOR_GREY, "Вы не член Grove Street Gang!");
	VehAccess_Add(matsfuraactek[0], matsfuraactek[0], 0, 17, COLOR_GREY, "Вы не член Varios Los Aztecas Gang!");
	VehAccess_Add(matsfuravagos[0], matsfuravagos[0], 0, 13, COLOR_GREY, "Вы не член Los Santos Vagos Gang!");
	VehAccess_Add(matsfurarifa[0], matsfurarifa[0], 0, 18, COLOR_GREY, "Вы не член The Rifa Gang!");
	VehAccess_Add(ballascar[0], ballascar[6], 0, 12, COLOR_GREY, "Вы не член The Ballas Gang!");
	VehAccess_Add(grovecar[0], grovecar[4], 0, 15, COLOR_GREY, "Вы не член Grove Street Gang!");
	VehAccess_Add(coronoscar[0], coronoscar[3], 0, 17, COLOR_GREY, "Вы не член Varios Los Aztecas Gang!");
	VehAccess_Add(vagoscar[0], vagoscar[4], 0, 13, COLOR_GREY, "Вы не член Los Santos Vagos Gang!");
	VehAccess_Add(rifacar[0], rifacar[4], 0, 18, COLOR_GREY, "Вы не член The Rifa Gang!");
	VehAccess_Add(armycar[0], armycar[20], 1, 3, COLOR_GRAD1, "Вы не солдат Армии SF!");
}

// Removes the player from a vehicle he is not allowed to drive
stock VehAccess_Check(playerid, vehicleid)
{
	for(new i = 0; i < g_veh_access_count; i++)
	{
		if(vehicleid < g_veh_access[i][vaFirst] || vehicleid > g_veh_access[i][vaLast])
		{
			continue;
		}

		new bool:allowed;

		switch(g_veh_access[i][vaKind])
		{
			case 0:
			{
				allowed = (PlayerInfo[playerid][pLeader] == g_veh_access[i][vaValue] || PlayerInfo[playerid][pMember] == g_veh_access[i][vaValue]);
			}

			case 1:
			{
				allowed = (PlayerInfo[playerid][pMember] == g_veh_access[i][vaValue]);
			}

			default:
			{
				allowed = (PlayerInfo[playerid][pJob] == g_veh_access[i][vaValue] && PlayerInfo[playerid][pMember] == 0);
			}
		}

		if(!allowed)
		{
			SendClientMessage(playerid, g_veh_access[i][vaColor], "%s", g_veh_access[i][vaText]);
			RemovePlayerFromVehicleRich(playerid);
		}
	}
}

// State_DriverMain
stock Drv_Special(playerid, newcar)
{
	new string[90];

	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 548)//
	{
		SendClientMessage(playerid, COLOR_WHITE, "Для загрузки/разгрузки материалов введите: /carmat");

	}
	if(IsAMatsCar(newcar))
	{
		format(string, sizeof(string), "Оружия: %i/%i", MatHaul[newcar-matscar[0]][mLoad],MatHaul[newcar-matscar[0]][mCapasity]);
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "%s", string);
		SendClientMessage(playerid, COLOR_WHITE, "(( Для загрузки/разгрузки Оружия введите: /carm ))");

	}
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 520)//Гидра
	{
		if(PlayerInfo[playerid][pMember] == 3 && PlayerInfo[playerid][pRank] == 16 || PlayerInfo[playerid][pLeader] == 19 && PlayerInfo[playerid][pRank] == 16) { }
		else {
			new Float:slx, Float:sly, Float:slz;

			GetPlayerPos(playerid, slx, sly, slz);
			SetPlayerPos(playerid, slx, sly, slz+5);
			RemovePlayerFromVehicleRich(playerid);
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не генерал армии!");
		}
	}
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 425)//Апач
	{
		if(PlayerInfo[playerid][pMember] == 3 && PlayerInfo[playerid][pRank] == 16|| PlayerInfo[playerid][pLeader] == 19 && PlayerInfo[playerid][pRank] == 16) { }
		else {
			new Float:slx, Float:sly, Float:slz;

			GetPlayerPos(playerid, slx, sly, slz);
			SetPlayerPos(playerid, slx, sly, slz+5);
			RemovePlayerFromVehicleRich(playerid);
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не генерал армии!"); }
	}
	if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 432)//Танк
	{
		if(PlayerInfo[playerid][pMember] == 3 && PlayerInfo[playerid][pRank] == 16|| PlayerInfo[playerid][pLeader] == 19 && PlayerInfo[playerid][pRank] == 16) { }
		else {
			new Float:slx, Float:sly, Float:slz;

			GetPlayerPos(playerid, slx, sly, slz);
			SetPlayerPos(playerid, slx, sly, slz+5);
			RemovePlayerFromVehicleRich(playerid);
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не генерал армии!"); }
	}
}


stock Drv_Licence(playerid, newcar)
{
	if(newcar == mavlic)
	{
		if(PlayerInfo[playerid][pMember] == 11) { }
		else
		{
			SendClientMessage(playerid,COLOR_GREY,"Вы не школьный инструктор!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(newcar >= liccar[0] && newcar <= liccar[9])
	{
		if(PlayerInfo[playerid][pMember] == 11 || TakingLesson[playerid] == 1 ) { }
		else
		{
			SendClientMessage(playerid,COLOR_GREY,"Вы не школьный инструктор!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(IsATrashTruck(newcar))
	{
		if(PlayerInfo[playerid][pJob] == 20){}
		else
		{
			RemovePlayerFromVehicle(playerid);
			SendClientMessage(playerid, COLOR_GREY, " * Вы не мусоровоз!");
		}
	}
	if(newcar >= liccar[0] && newcar <= liccar[9])
	{
		if(PlayerInfo[playerid][pDriverLicense] == 0 && TakingLesson[playerid] == 1)
		{
			if(JobCarTime[playerid] <= 16 && JobCarTime[playerid] >= 1)
			{
				JobCarTime[playerid] = 0;
			}
			pLessonCar[playerid] = CHECKPOINT_1;
			Cp_SetRace(playerid,CP_TYPE:0,-2056.8748,-97.6126,32.9113,-2047.1299,-82.7046,32.9072,5.0);
			static pdddialog[2148];

			format(pdddialog,sizeof(pdddialog), "%s%s%s%s%s%s%s%s%s%s%s%s%s",
				pdddialogMSG[0],pdddialogMSG[1],pdddialogMSG[2],pdddialogMSG[3],pdddialogMSG[4],pdddialogMSG[5],pdddialogMSG[6],pdddialogMSG[7],pdddialogMSG[8],pdddialogMSG[9],pdddialogMSG[10],pdddialogMSG[11],pdddialogMSG[12]);
			Dialog_Open(playerid, Dialog:Dlg_TrafficRules,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Правила дорожного движения", pdddialog, "Ок", "");
		}
	}
}


stock Drv_Rent(playerid, newcar)
{
	if(newcar >= rentcarsf[0] && newcar <= rentcarsf[5])
	{
		if(arenda[playerid] != 1)
		{
			Dialog_Open(playerid, Dialog:Dlg_CarRent,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Аренда машины","Стоимость аренды машины 2000 вирт","Снять","Отмена");
			TogglePlayerControllable(playerid, false);
		}
	}
	if(newcar >= rentcarls[0] && newcar <= rentcarls[5])
	{
		if(arenda[playerid] != 1)
		{
			Dialog_Open(playerid, Dialog:Dlg_CarRent,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Аренда машины","Стоимость аренды машины 2000 вирт","Снять","Отмена");
			TogglePlayerControllable(playerid, false);
		}
	}
	VehAccess_Check(playerid, newcar);
	if(newcar >= taxicar[0] && newcar <= taxicar[40])
	{
		if(PlayerInfo[playerid][pJob] == 4 && PlayerInfo[playerid][pMember] == 0) {SendClientMessage(playerid, COLOR_WHITE, "Введите: /fare - чтобы установить тариф"); }
		else
		{
			SendClientMessage(playerid, COLOR_WHITE, "Вы не таксист! /gps - Мэрия");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
}


stock Drv_Craft(playerid, newcar)
{
	if(IsABoat(newcar))
	{
		if(PlayerInfo[playerid][pBoatLicense] < 1)
		{
			SendClientMessage(playerid, COLOR_WHITE, "(( У Вас нет лицензии на водный транспорт! (/gps - Автошкола ))");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(IsAPlane(newcar))
	{
		if(PlayerInfo[playerid][pFlyLicense] < 1)
		{
			if(TakingLesson[playerid] == 1) { }
			else {
				SendClientMessage(playerid, COLOR_WHITE, "(( У Вас нет лицензии на воздушный транспорт! (/gps - Автошкола ))");
				RemovePlayerFromVehicleRich(playerid); }
		}
	}
	if(IsCategoryBVehicle(newcar))
	{
		if(PlayerInfo[playerid][pDriverLicense] == 0)
		{
			if(TakingLesson[playerid] != 1)
			{
				SendClientMessage(playerid, COLOR_WHITE, "У Вас нет водительских прав! (/gps - Автошкола)");
				RemovePlayerFromVehicleRich(playerid);
			}
		}
	}
	//----------------------------------------------[Ls news cars]--------------------------------------//Проверка на машину фракции
	//======================================(Инкассаторы)============================
}


stock Drv_Incos(playerid)
{
	if(GetPlayerVehicleID(playerid) == incos1)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			if(arent[playerid] == 0)
			{
				SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
				RemovePlayerFromVehicle(playerid);
			}
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	if(GetPlayerVehicleID(playerid) == incos2)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
			RemovePlayerFromVehicle(playerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	if(GetPlayerVehicleID(playerid) == incos3)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
			RemovePlayerFromVehicle(playerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	if(GetPlayerVehicleID(playerid) == incos4)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
			RemovePlayerFromVehicle(playerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	if(GetPlayerVehicleID(playerid) == incos5)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
			RemovePlayerFromVehicle(playerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	if(GetPlayerVehicleID(playerid) == incos6)
	{
		if(PlayerInfo[playerid][pJob] != 8)
		{
			SendClientMessage(playerid,COLOR_RED,"Вы не инкассатор");
			RemovePlayerFromVehicle(playerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		Cp_Set(playerid, 1422.6906, -1715.8539, 2.1657, 10.0);
		SendClientMessage(playerid,COLOR_RED,"Загрузитесь деньгами у банка ЛС");
	}
	//----------------------------------------------[RM Cars]--------------------------------------
	//----------------------------------------------[Lv news cars]--------------------------------------/
	//---------------------------------------[La Cosa Nostra Cars]----------------------------------------
	//------------------------------------[Yakuza Cars]--------------------------------
	//------------------------------------[CNN Cars]--------------------------------

	return -1;
}


stock Drv_Trucks(playerid, newcar)
{
	new string[90];

	if(newcar >= cnncar[0] && newcar <= cnncar[4] || newcar == cnnmav)
	{
		if(PlayerInfo[playerid][pLeader] == 9 || PlayerInfo[playerid][pMember] == 9) { }
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не член SF News!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(newcar >= comptruck[0] && newcar <= comptruck[8])
	{
		if(PlayerInfo[playerid][pJob] == 5 && PlayerInfo[playerid][pMember] == 0 && PlayerInfo[playerid][pBusinessKey] == NO_BUSINESS ) { SendClientMessage(playerid, COLOR_WHITE, " Для загрузки продуктов, введите: /load ");}
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не развозчик продуктов!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(newcar >= mater[0] && newcar <= mater[5])
	{
		if(PlayerInfo[playerid][pJob] == 7 && PlayerInfo[playerid][pMember] == 0)
		{
			format(string, sizeof(string), "- Строительные материалы в фургоне: %i/5000", Mater[newcar-mater[0]][zLoad]);
			SendClientMessage(playerid, TEAM_GROVE_COLOR, "%s", string);
			SendClientMessage(playerid, COLOR_WHITE, "Для загрузки строительных компонентов, введите: /loadz ");
			GruzCP[playerid] = 0;
			usemats[playerid] = 0;
			if(startjob[newcar] == 1 && Mater[newcar-mater[0]][zLoad] < 5000)
			{
				SendClientMessage(playerid, COLOR_GRAD1, "Еще не заполнена!");
				RemovePlayerFromVehicleRich(playerid);
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(startjob[newcar] == 1 && Mater[newcar-mater[0]][zLoad] >= 5000)
			{
				Pickup_Free(avtopick[newcar]);
				Label_Free(JobText1[newcar]);
				Cp_Clear(playerid);
			}
		}
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не развозчик строй-материалов!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(newcar >= benzovoz[0] && newcar <= benzovoz[9])
	{
		if(PlayerInfo[playerid][pJob] == 5 && PlayerInfo[playerid][pMember] == 0 && PlayerInfo[playerid][pBusinessKey] == NO_BUSINESS ) { SendClientMessage(playerid, COLOR_WHITE, " Для загрузки бензина, введите: /loadbenz ");}
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не развозчик продуктов!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	//------------------------------------[City Hall]----------------------------
	//-------------------------------------[Фуры]--------------------------------

	return -1;
}


stock Drv_Bus(playerid, newcar)
{
	new string[90];

	if(newcar >= bus[0] && newcar <= bus[24])
	{
		if(PlayerInfo[playerid][pJob] == 1 && PlayerInfo[playerid][pMember] == 0)
		{
			if(JobCarTime[playerid] <= 16 && JobCarTime[playerid] >= 1)
			{
				if(AutoBusJob[playerid] == 1)
				{
					format(string, sizeof(string), "<< ВнутриГородской LS >>\nЦена за проезд: %i",AutoBusMoney[playerid]);
					Label_Free(taxiFareLabel3d[playerid]); taxiFareLabel3d[playerid] = Create3DTextLabel( string, COLOR_GREEN, 9999.0, 9999.0, 9999.0, 50.0, 0, true );
					Attach3DTextLabelToVehicle( taxiFareLabel3d[playerid], GetPlayerVehicleID(playerid), 0.0, 0.0, 2.25 );
					JobCarTime[playerid] = 0;
				}
			}
		}
		else
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не водитель автобуса! /gps - Мэрия");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	//----------------------------------------------[Ballas Cars]---------------------------------------------
	//--------------------------------------------------[Grove Cars]-----------------------------------------
	//----------------------------------------------[AztecsCars]-----------------------------------------
	//-----------------------------------------[Вагос]-------------------------------------
	//-------------------------------------------[RIFA Cars]--------------------------------
	if(newcar >= matscar[0] && newcar <= matscar[2])
	{
		if(PlayerInfo[playerid][pMember] == 19 || proverkaforma[playerid] == 1) { }
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не солдат Зоны 51!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
	if(newcar >= armcar[0] && newcar <= armcar[24])
	{
		if(PlayerInfo[playerid][pMember] == 19 || jailKeys[playerid] == 1 || proverkaforma[playerid] == 1) { }
		else
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не солдат зоны 51!");
			RemovePlayerFromVehicleRich(playerid);
		}
	}
}


hook OnPlayerStateChange@7(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	new ret;

	if(newstate == PLAYER_STATE_DRIVER) //buggy dont finnish
	{// 38 / 49 / 56 = SS
		new newcar = GetPlayerVehicleID(playerid);

		Drv_Special(playerid, newcar);
		Drv_Licence(playerid, newcar);
		Drv_Rent(playerid, newcar);
		Drv_Craft(playerid, newcar);
		ret = Drv_Incos(playerid);

		if(ret != -1)
		{
			return ret;
		}
		ret = Drv_Trucks(playerid, newcar);

		if(ret != -1)
		{
			return ret;
		}
		Drv_Bus(playerid, newcar);
	}

	return 1;
}

// State_Spawned
hook OnPlayerStateChange@8(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(newstate == PLAYER_STATE_SPAWNED)
	{
		new Float: lwx, Float:lwy, Float:lwz;

		GetPlayerPos(playerid, lwx, lwy, lwz);
		if((lwz > 530.0 && PlayerInfo[playerid][pInterior] == 0) || PlayerToPoint(1000.0, playerid, -1041.9,-1868.4,79.1)) //the highest land point in sa = 526.8
		{
			SetPlayerSpawn(playerid);
		}
		if(WantedPoints[playerid] > 0)
		{
			new diecash = 0;

			while(WantedPoints[playerid] > 0)
			{
				diecash += 500;
				WantedPoints[playerid] --;
			}
			SetPlayerWantedLevel(playerid, 0);
			PlayerInfo[playerid][pWantedKills] += 1;
		}
		WantedPoints[playerid] = 0;
		WantedLevel[playerid] = 0;
		SafeTime[playerid] = 60;
	}

	return 1;
}


public OnPlayerExitVehicle(playerid, vehicleid)
{
	if(PEfir[playerid] != 255)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Вы вышли из прямого эфира");
		PEfir[playerid] = 255;
	}
	if(Pefir[playerid] == 1 || Pefir[playerid] == 2)
	{
		Pefir[playerid] = 0;
		PEfir[playerid] = 255;
		SendClientMessage(playerid, COLOR_WHITE, "Вы вышли из прямого эфира");
	}
	new Veh = GetPlayerVehicleID(playerid);

	if(PlayerKarting[playerid] != 0)
	{
		SendClientMessage(playerid, COLOR_NEWS, "Вы были дисквалифицированы!");
		Cp_ClearRace(playerid);
		DestroyVehicle(Veh);
		RaceCP[playerid] = 0;
		raceCheckpointsDone[playerid] = 0;
		TogglePlayerControllable(playerid, true);
		Player_Teleport(playerid, 3, 831.9918, 1.6614, 1004.1797, 39.0413);
		PlayerKarting[playerid] = 0;
		TextDrawHideForPlayer(playerid,Box);
		TextDrawHideForPlayer(playerid,Speed);
		PlayerTextDrawHide(playerid, SpeedShow[playerid]);
		TextDrawHideForPlayer(playerid,Fuel);
		PlayerTextDrawHide(playerid, FuelShow[playerid]);
		TextDrawHideForPlayer(playerid,Status);
		PlayerTextDrawHide(playerid, StatusShow[playerid]);
		PlayerTextDrawHide(playerid, KMShow[playerid]);
		return 1;
	}
	if(Playermoto[playerid] != 0)
	{
		SendClientMessage(playerid, COLOR_NEWS, "Вы были дисквалифицированы!");
		Cp_ClearRace(playerid);
		DestroyVehicle(Veh);
		RaceCP[playerid] = 0;
		motochet[playerid] = 0;
		TogglePlayerControllable(playerid, true);
		Player_Teleport(playerid, 0, 2690.2271, -1700.9700, 10.4215, 45.9013);
		Playermoto[playerid] = 0;
		TextDrawHideForPlayer(playerid,Box);
		TextDrawHideForPlayer(playerid,Speed);
		PlayerTextDrawHide(playerid, SpeedShow[playerid]);
		TextDrawHideForPlayer(playerid,Fuel);
		PlayerTextDrawHide(playerid, FuelShow[playerid]);
		TextDrawHideForPlayer(playerid,Status);
		PlayerTextDrawHide(playerid, StatusShow[playerid]);
		PlayerTextDrawHide(playerid, KMShow[playerid]);
		return 1;
	}
	if(TransportDuty[playerid] > 0)
	{
		Label_Free(taxiLabel3d[Veh]);
	}

	return 1;
}


public OnVehicleMod(playerid,vehicleid,componentid)
{
	if(!(IsPlayerInRangeOfPoint(playerid,50.0,608.8597,-14.4218,1000.9212)) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new string[128];

		format(string, sizeof(string), "<ADM-CHAT> %s[%i] - Возможно тюнит машину собейтом", PlayerInfo[playerid][pName], playerid);
		SendAdminMessage(COLOR_YELLOW, string);
		RemoveVehicleComponent(vehicleid,componentid);
	}

	return 1;
}


public OnVehicleSpawn(vehicleid)
{
	Fuell[vehicleid] = 50;
	Pickup_Free(avtopick[vehicleid]);
	startjob[vehicleid] = 0;
	Label_Free(JobText1[vehicleid]);

	foreach (new i : Player)
	{
		if(vehicleid == caridhouse[i])
		{
			AddVehicleComponent (caridhouse[i], PlayerInfo[i][pCarWheels]);
			AddVehicleComponent (caridhouse[i], PlayerInfo[i][pCarNitro]);
			AddVehicleComponent (caridhouse[i], PlayerInfo[i][pCarHydraulics]);
			if(PJ(caridhouse[i]))
			{
				ChangeVehiclePaintjob(caridhouse[i], PlayerInfo[i][pCarPaintjob]);
				AddVehicleComponent (caridhouse[i], PlayerInfo[i][pSpoiler]);
				AddVehicleComponent (caridhouse[i], PlayerInfo[i][pCarBumper1]);
				AddVehicleComponent (caridhouse[i], PlayerInfo[i][pCarBumper2]);
			}
		}
	}

	return true;
}


public OnVehicleDamageStatusUpdate(vehicleid, playerid)
{
	new Float: carhp;

	//	new caridpl = GetPlayerVehicleID(playerid);
	GetVehicleHealth(vehicleid, carhp);
	foreach (new i : Player)
	{
		if(GetPlayerVehicleID(playerid) == caridhouse[i])
		{
			new damage;

			if(carhp > 300 && carhp < 500) damage = 2; // дымит

			else if(carhp >= 500 && carhp < 700) damage = 1;

			if(damage > 0)
			{
				PlayerInfo[playerid][pEngineHealth] = max(PlayerInfo[playerid][pEngineHealth] - damage, 0);
			}

			return 1;
		}
	}

	return 1;
}
