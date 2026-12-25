// core: timers
#if defined _RLS_CORE_TIMERS_INC
	#endinput
#endif
#define _RLS_CORE_TIMERS_INC

public Health_Check()
{
	foreach (new i : Player)
	{
		if(gPlayerLogged[i] != 1)
		{
			continue;
		}

		PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);
		PlayerInfo[i][pArea51GunTime] = 0;
		PlayerInfo[i][pAirGunTime] = 0;
		PlayerInfo[i][pFbiGunTime] = 0;
		PlayerInfo[i][pLspdGunTime] = 0;
		PlayerInfo[i][pDrugTime] = 0;
		PlayerStoned[i] = 0;
		SetPlayerDrunkLevel(i, 0);

		// the slow health drain only touches players who are alive and in the game (not dead, spectating or in class selection)
		new PLAYER_STATE:player_state = GetPlayerState(i);

		if(player_state != PLAYER_STATE_ONFOOT && player_state != PLAYER_STATE_DRIVER && player_state != PLAYER_STATE_PASSENGER)
		{
			continue;
		}

		new Float:health;

		GetPlayerHealth(i, health);

		if(PlayerInfo[i][pTutorial] != 0 && health <= 10.0)
		{
			SendClientMessage(i, COLOR_YELLOW, "У Вас сильно ухудшилось здоровье, вылечитесь у медика!");
		}

		SetPlayerHealth(i, health - 1.0);
		PlayerInfo[i][pHP] -= 1;
	}

	return 1;
}

// One timer for the whole server: a player standing on a guarded vehicle is pushed back
public SurfGuard_Check()
{
	foreach (new i : Player)
	{
		new car = GetPlayerSurfingVehicleID(i);

		if(car > 0 && car < MAX_VEHICLES && g_surf_guard[car])
		{
			new Float:p[3]; GetPlayerPos(i,p[0],p[1],p[2]);

			GetXYInBackOfPlayer(i,p[0],p[1],2.0);
			SetPlayerPos(i,p[0],p[1],p[2]);
		}
	}

	return 1;
}


// One second of a phone call of player i: billing and the ring of an unanswered call
static Phone_Tick(i)
{
	new other = Mobile[i];

	// the other side may be gone or invalid: end the call instead of counting forever
	if(other != NO_PLAYER && (other < 0 || other >= MAX_PLAYERS || !IsPlayerConnected(other)))
	{
		Mobile[i] = NO_PLAYER;
		CellTime[i] = 0;
		SetPlayerSpecialAction(i, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);

		return;
	}

	if(CellTime[i] == cchargetime)
	{
		CellTime[i] = 1;

		if(other != NO_PLAYER && Mobile[other] == i)
		{
			CallCost[i] += callcost;
		}
	}

	CellTime[i]++;

	// nobody answered yet: the called player's phone rings once, after 5 ticks
	if(other != NO_PLAYER && Mobile[other] == NO_PLAYER && CellTime[i] == 5)
	{
		new text[64];

		format(text, sizeof text, "У %s звонит мобильник", PlayerInfo[other][pName]);
		ProxDetector(30.0, other, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	}
}


public OtherTimer()
{
	new string[64];

	foreach (new i : Player)
	{
		if(gPlayerLogged[i] == 1 && SafeTime[i] > 0)
		{
			SafeTime[i]--;
		}

		if(CellTime[i] > 0)
		{
			Phone_Tick(i);
		}

		// the bill of a finished call is charged once the call is over
		if(CellTime[i] == 0 && CallCost[i] > 0)
		{
			format(string, sizeof string, "~w~Phone~n~~r~%i", CallCost[i]);
			Cash_Add(i, -CallCost[i]); // the bill is charged, not paid out
			GameTextForPlayer(i, string, 5000, 1);
			CallCost[i] = 0;
		}
	}

	return 1;
}


stock Timer_Hourly()
{
	new string[300];
	new tmphour;
	new tmpminute;
	new tmpsecond;

	if(war > 0)
	{
		war -=1;
	}
	gettime(tmphour, tmpminute, tmpsecond);
	Time_ShiftHour(tmphour);
	tmphour = shifthour;
	if((tmphour > ghour) || (tmphour == 0 && ghour == 23))
	{
		format(string, sizeof(string), " Сейчас времени %i:00 часов",tmphour);
		Broadcast_All(COLOR_WHITE,string);
		ghour = tmphour;
		PayDay();
		if(realtime)
		{
			SetWorldTime(tmphour);
		}
	}
}


stock Timer_Narko(i, bool:narko_time)
{
	if(narko_time)
	{
		startnarko[i] = 1;
	}
}


stock Timer_JobBag(i)
{
	if(Works[i] == true && JobCP[i] == 2)
	{
		if(usemesh[i] == 1)
		{
			bagCarrySeconds[i] +=1;
		}
	}
}


stock Timer_Counters(i)
{
	if(Flood[i] > 0)
	{
		Flood[i] -=1;
	}
	// clearanim counts seconds: the animation is released once, when the counter reaches 0
	if(clearanim[i] > 0)
	{
		clearanim[i] --;

		if(clearanim[i] == 10)
		{
			ApplyAnimation(i, "PED", "getup_front", 4.1, false, true, true, true, 1, FORCE_SYNC:1);
		}
		else if(clearanim[i] == 0 && PlayerEx[i][VarEx] == 0)
		{
			ApplyAnimation(i,"CARRY","crry_prtial",4.0,false,false,false,false,0,FORCE_SYNC:1);
		}
	}
	if(PlayerInfo[i][pDrugTime] > 0)
	{
		PlayerInfo[i][pDrugTime] = PlayerInfo[i][pDrugTime] - 1;
	}
}


stock Timer_Mute(i)
{
	if(PlayerInfo[i][pMuteTime] > 0 && PlayerInfo[i][pMuted] == 1)
	{
		PlayerInfo[i][pMuteTime] -=1;
		if(PlayerInfo[i][pMuteTime] == 0)
		{
			PlayerInfo[i][pMuted] = 0;
			SendClientMessage(i,COLOR_WHITE,"Вам включили чат. Пожалуйста больше не нарушайте правила");
		}
	}
}


stock Timer_Ping(i)
{
	new string[300];

	if(GetPlayerPing(i) > 500)
	{
		// ping is checked once a second: kick only after 10 seconds in a row
		if(++g_ping_strikes[i] >= 10 && !g_kick_pending[i])
		{
			new PLAYER_STATE:ping_state = GetPlayerState(i);

			if(ping_state == PLAYER_STATE_ONFOOT || ping_state == PLAYER_STATE_DRIVER || ping_state == PLAYER_STATE_PASSENGER)
			{
				SendClientMessage(i, COLOR_WHITE, "[Пинг] Вы были отсоединены от сервера");
				SendClientMessage(i, COLOR_WHITE, "- Для игры на нашем сервере, ваш PING должен быть меньше 500");
				DelayKick(i);
				format(string, sizeof(string), "- Кикнут ID [%i] | Ping",i);
				Broadcast_Admin(COLOR_LIGHTRED,string,6);
			}
		}
	}
	else
	{
		g_ping_strikes[i] = 0;
	}
	// кик пинг
}


stock Timer_Cheat(i)
{
	if(PlayerInfo[i][pCheatWarns] == 1)
	{
		new inters = GetPlayerInterior(i);
		new worlds = GetPlayerVirtualWorld(i);

		if(inters != 18 && worlds != 10)
		{
			if(!PlayerToPoint(6.0,i,-219.7144,1410.6461,27.7734))
			{
				SetPlayerInterior(i, 18);
				SetPlayerPos(i,-219.7144,1410.6461,27.7734);
				SetPlayerFacingAngle(i, 276.6526);
				SetPlayerVirtualWorld(i, 1);
				SetPlayerSkin(i, 134);
			}
		}
	}
}


stock Timer_Jail(i)
{
	new string[300];

	if(PlayerInfo[i][pJailed] > 0)
	{
		if(PlayerInfo[i][pJailTime] > 0)
		{
			PlayerInfo[i][pJailTime]--;
		}
		if(PlayerInfo[i][pJailTime] <= 0)
		{
			if(PlayerInfo[i][pJailed] == 1)
			{
				if(PlayerInfo[i][pJailPlace] == 1)
				{
					SetPlayerInterior(i, 0);
					SetPlayerPos(i,1547.11,-1675.76,13.94);//Тюрьма
					SetPlayerFacingAngle(i, 95.0636);
				}
				if(PlayerInfo[i][pJailPlace] == 2)
				{
					SetPlayerInterior(i, 0);
					SetPlayerPos(i,-1607.1873,721.3649,12.2721);//Тюрьма
					SetPlayerFacingAngle(i, 2.3026);
				}
				if(PlayerInfo[i][pJailPlace] == 3)
				{
					SetPlayerInterior(i, 0);
					SetPlayerPos(i,2334.8467,2454.9456,14.9688);//Тюрьма
					SetPlayerFacingAngle(i, 115.7874);
				}
			}
			else if(PlayerInfo[i][pJailed] == 4)
			{
				SetPlayerWorldBounds(i,20000.0000,-20000.0000,20000.0000,-20000.0000); //
				SetPlayerInterior(i, 0);
				SetPlayerPos(i, 90.2101,1920.4854,17.9422);
			}
			PlayerInfo[i][pJailTime] = 0;
			PlayerInfo[i][pJailed] = 0;
			SendClientMessage(i, COLOR_ISPOLZUY,"Вы заплатили свой долг обществу, теперь вы свободны!");
			PlayerInfo[i][pJailPlace] = 0;
			format(string, sizeof(string), "~g~Freedom");
			WantedLevel[i] = 0;
			WantedTime[i] = 0;
			PlayerInfo[i][pWantedStars] = 0;
			WantedPoints[i] = 0;
			SetPlayerWantedLevel(i, 0);
			SetPlayerVirtualWorld(i, 0);
			GameTextForPlayer(i, string, 5000, 1);
			SetPlayerToTeamColor(i);
		}
	}
}


stock Timer_BusStop(i)
{
	new string[300];

	if(BusStopTime[i] <= 11 && BusStopTime[i] >= 1)
	{
		BusStopTime[i]--;
		format(string,sizeof(string),"~r~%i",BusStopTime[i] - 1);
		GameTextForPlayer(i, string, 2000, 6);
	}
	if(BusStopTime[i] == 1)
	{
		if(AutoBusJob[i] == 1)
		{
			if(BusStop[i] == 1)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_8;
				Cp_SetRace(i, CP_TYPE:0,1147.0249,-1714.6013,13.9146,1280.5072,-1714.8085,13.5162, 5.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 2)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_17;
				Cp_SetRace(i, CP_TYPE:0,1481.3625,-1734.5426,13.5161,1514.0380,-1734.8099,13.5162, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 3)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_24;
				Cp_SetRace(i, CP_TYPE:0,1818.6862,-1681.7240,13.5161,1819.1637,-1768.6271,13.5163, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 4)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_31;
				Cp_SetRace(i, CP_TYPE:0,1958.9994,-2124.9451,13.5161,1958.9464,-2150.8484,13.5161, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 5)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_38;
				Cp_SetRace(i, CP_TYPE:0,2239.5859,-2210.0459,13.4596,2281.9973,-2252.0698,13.6036, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 6)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_55;
				Cp_SetRace(i, CP_TYPE:0,2412.3574,-1253.8340,23.9558,2386.9873,-1253.6946,23.9559, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 7)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_66;
				Cp_SetRace(i, CP_TYPE:0,1658.9194,-1158.1030,23.8722,1596.3362,-1158.4154,24.0396, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 8)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_74;
				Cp_SetRace(i, CP_TYPE:0,1668.5289,-1163.5801,23.7890,1768.7809,-1169.9598,23.7872, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 9)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_88;
				Cp_SetRace(i, CP_TYPE:0,2427.7188,-1259.3298,23.9650,2448.7603,-1273.6116,23.9544, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 10)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_107;
				Cp_SetRace(i, CP_TYPE:0,2248.0229,-2211.1538,13.4549,2183.5237,-2146.8306,13.5025, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 11)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_111;
				Cp_SetRace(i, CP_TYPE:0,1964.3152,-2092.0791,13.5240,1964.3492,-1951.3857,13.8093, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 12)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_125;
				Cp_SetRace(i, CP_TYPE:0,1477.5608,-1729.8918,13.5162,1413.1190,-1729.7999,13.5242, 7.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
			if(BusStop[i] == 13)
			{
				BusStopTime[i] = 0;
				BusStop[i] = 0;
				pAutoBusLS[i] = CHECKPOINT_1;
				Cp_SetRace(i,CP_TYPE:0,1238.5247,-1832.1951,13.5304,1214.3824,-1842.2007,13.5149,5.0);
				SendClientMessage(i, COLOR_GREEN, "Вы можете ехать дальше!");
			}
		}
	}
}


stock Timer_JobCar(i)
{
	new string[300];

	if(JobCarTime[i] <= 16 && JobCarTime[i] >= 1)
	{
		JobCarTime[i]--;
		format(string,sizeof(string),"~r~%i",JobCarTime[i] - 1);
		GameTextForPlayer(i, string, 2000, 6);
	}
	if(JobCarTime[i] == 1)
	{
		if(AutoBusJob[i] == 1)
		{
			new bus_pay = AutoBusCheck[i] * (32 + random(2)); // one roll: the paid sum and the message used two different random() calls

			Cash_Add(i, bus_pay);

			SendClientMessage(i, TEAM_BLUE_COLOR, "Вами заработано: %i вирт.", bus_pay);
			Label_Free(taxiFareLabel3d[i]);
			AutoBusJob[i] = 0;
			AutoBusCheck[i] = 0;
			AutoBusMoney[i] = 0;
			Cp_ClearRace(i);
		}
	}
}


stock Timer_Taze(i)
{
	if(PlayerTazeTime[i] >= 1)
	{
		PlayerTazeTime[i] += 1;
		// one release when the taze window ends; unfreezing every second used to undo handcuffs and other freezes put on the player meanwhile
		if(PlayerTazeTime[i] == 15)
		{
			PlayerTazeTime[i] = 0;

			if(PlayerCuffed[i] == 0)
			{
				TogglePlayerControllable(i, true);
			}
		}
	}
	if(Tazer[i] == 1)
	{
		if(TazerTime[i] <= 0)
		{
			Tazer[i] = 0;
			TogglePlayerControllable(i, true);
		}
		else
		{
			TazerTime[i] -= 1;
		}
	}
}


stock Timer_Cuffs(i)
{
	if(TieTime[i] > 0)
	{
		TieTime[i]--;
	}
	if(PlayerCuffed[i] == 1)
	{
		if(PlayerCuffedTime[i] <= 0)
		{
			TogglePlayerControllable(i, true);
			PlayerCuffed[i] = 0;
			PlayerCuffedTime[i] = 0;
			PlayerTazeTime[i] = 1;
		}
		else
		{
			PlayerCuffedTime[i] -= 1;
		}
	}
	if(PlayerCuffed[i] == 2)
	{
		if(PlayerCuffedTime[i] <= 0)
		{
			TogglePlayerControllable(i, true);
			PlayerCuffed[i] = 0;
			PlayerCuffedTime[i] = 0;
		}
		else
		{
			PlayerCuffedTime[i] -= 1;
		}
	}
}


stock Timer_Logs(hour, minute, second)
{
	if(hour == 00 && minute == 00 && second == 00)
	{
		logs = 0;
		Broadcast_Admin(COLOR_LIGHTRED,"Логи отключены",6);
	}
	if(hour == 10 && minute == 00 && second == 00)
	{
		logs = 1;
		Broadcast_Admin(COLOR_LIGHTRED,"Логи включены",6);
	}
}


stock Timer_Restart(hour, minute, second)
{
	if(hour == 04 && minute == 48 && second == 00)
	{
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"Внимание! Рестарт сервера через 2 минуты!");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		SaveAccounts(true);
		SaveMaterials();
		SaveGZ();
		OnPropUpdate();
		Prop_SaveNow();
		Broadcast_Admin(COLOR_LIGHTRED,"Всё сохранено",6);

	}
	else if(hour == 04 && minute == 50 && second == 00)
	{
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"");
		Broadcast_Ooc(COLOR_REDD,"Внимание! Происходит Рестарт сервера!");
		SaveAccounts(true);
		GameModeExit();
	}
}


stock Timer_Paintball(hour, minute)
{
	new string[300];

	if(hour == 16 && minute == 10  || hour == 13 && minute == 10  || hour == 14 && minute == 10  || hour == 22 && minute == 10 )
	{
		if(PaintballRound == 1)
		{

			format(string, sizeof(string), "Внимание! Начало Paint Balla через 5 минут. Регистрация на пляже Los Santos");
			Broadcast_Ooc(0x79F200AA,string);
			SetTimer("StartPaintball", 300000, false);
			PaintballRound = 0;
		}
	}
}


stock Timer_KartRace(hour, minute)
{
	new string[300];

	if(hour == 15 && minute == 10  || hour == 18 && minute == 10  || hour == 21 && minute == 10  || hour == 12 && minute == 10 || hour == 23 && minute == 10 )
	{
		if(EndingKartRound == 1)
		{
			format(string, sizeof(string), "{EBEB3B}Внимание! Начало гонок через 5 минут. Трасса: 'Пыль и Песок'. Регистрация у Аэропорта Лос - Сантос");
			Broadcast_Ooc(0x00B95CAA,string);
			EndingKartRound = 0;
			SetTimer("StartRaceTwo", 180000, false);
		}
	}
}


stock Timer_MotoRace(hour, minute)
{
	new string[300];

	if(hour == 12 && minute == 30  || hour == 18 && minute == 30  || hour == 21 && minute == 30 )
	{
		if(EndingmotoRound == 1) // 1 = no moto race is running (same convention as /mrace and the kart round)
		{
			format(string, sizeof(string), "Внимание! Начало Вело - Гонок через 5 минут. Трасса: Стадион Лос Сантос. Регистрация на месте");
			Broadcast_Ooc(0x7E00FDAA,string);
			EndingmotoRound = 0;
			SetTimer("StartMotoRaceTwo", 180000, false);
		}
	}
}


public Timer_Second()
{
	AFKProcessor();
	new hour, minute, second;

	gettime(hour, minute, second);
	Timer_Hourly();
	new bool:narko_time = (hour >= 12 && minute == 10 && second == 0);

	foreach (new i : Player)
	{
		Timer_Narko(i, narko_time);
		Timer_JobBag(i);
		Timer_Counters(i);
		Timer_Mute(i);
		Timer_Ping(i);
		Timer_Cheat(i);
		//------------------------------------------------------------------------------
		if(IsPlayerConnected(i))
		{
			Timer_Jail(i);
			Timer_BusStop(i);
			Timer_JobCar(i);
			Timer_Taze(i);
			Timer_Cuffs(i);
		}
	}
	Timer_Logs(hour, minute, second);
	Timer_Restart(hour, minute, second);
	Timer_Paintball(hour, minute);
	Timer_KartRace(hour, minute);
	Timer_MotoRace(hour, minute);

	return 1;
}


public SetPlayerUnjail() //
{
	new hour, minute, second;

	gettime(hour, minute, second);
	new string[300];

	for(new b =0;b<120;b++)
	{
		if(GZSafeTime[b]>0)
		{
			GZSafeTime[b] --;
			if(GZSafeTime[b] == 60 || GZSafeTime[b] == 120)
			{
				format(string,sizeof(string),"%i секунд | До захвата территории",GZSafeTime[b]);
				SendFamilyMessage(GZInfo[b][gAttack],COLOR_GREEN,string);
				SendFamilyMessage(GZInfo[b][gOwnerFaction],COLOR_GREEN,string);
			}
		}
	}
	for(new b =0;b<sizeof(FrakCD);b++)
	{
		if(FrakCD[b] >0)
		{
			FrakCD[b] --;
			if(FrakCD[b] == 0) SendFamilyMessage(b,-1,"Ваша банда снова может участвовать в захвате зон");}
	}
	for(new f =0;f<sizeof(MZSafeTime);f++)
	{
		if(MZSafeTime[f]>0)
		{
			MZSafeTime[f] --;
			if(MZSafeTime[f] == 200 || MZSafeTime[f] == 450)
			{
				format(string,sizeof(string),"У вас осталось %i секунд. Место встречи: Заброшенный аэропорт",MZSafeTime[f]);
				SendFamilyMessage(MZInfo[f][mNapad],COLOR_RED,string);
				for(new h = 0; h < sizeof(BizzInfo); h++)
				{
					if(BizzInfo[h][bCapture] == 1)
					{
						SendFamilyMessage(BizzInfo[h][bMafia],COLOR_RED,string);
					}
				}
			}
		}
	}
	for(new f =0;f<sizeof(FrakCDm);f++)
	{
		if(FrakCDm[f] >0)
		{
			FrakCDm[f] --;
		}
	}
}


public Timer_Sync()
{
#if defined __DEBUG
	print("Timer_Sync");
#endif
	Score_UpdateAll();
}


stock Pay_Level(i)
{

	new exp = PlayerInfo[i][pExp];
	new nxtlevel = PlayerInfo[i][pLevel]+1;
	new expamount = nxtlevel*levelexp;

	if(exp == expamount)
	{
		PlayerInfo[i][pLevel] += 1;
		PlayerInfo[i][pExp] = 0;
	}
	if(armmatbi < 0)
	{
		armmatbi = 0;
	}
	else if(armmatsf < 0)
	{
		armmatsf = 0;
	}
	if(PlayerInfo[i][pWantedStars] >= 1){
		WantedLevel[i] -= 1;
		PlayerInfo[i][pWantedStars] -=1;
	}
}


stock Pay_Bonuses(i)
{
	//==============================================[Зарплата Ацтеков]====================
	//==============================================[Зарплата Грув]====================
	//==============================================[Зарплата Вагос]====================
	//==============================================[Казино рич]====================
	//==============================================[Зарплата Баллас]====================
	//===============================================[Зарплата LSPD]===============================
	//===============================================[Зарплата LVPD]===============================
	//===============================================[Зарплата SFPD]===============================
	//===============================================[Зарплата FBI]======================
	//==============================================[Зарплата Army SF]====================
	//============================================[Зарплата Русским]======================
	if(PlayerInfo[i][pMember] == 19 && PlayerInfo[i][pRank] == 0)
	{
		PlayerInfo[i][pPayCheck] = 0;
	}
	//=========================================[Зарплата Мэрии]============================
	{
	}
	//================[Зарплата МинЗдрав]=========================
	//=========================================[Хитманы]===================
	if(PlayerInfo[i][pMember] == 23 && PlayerInfo[i][pRank] >= 1 && PlayerInfo[i][pRank] <= 12)
	{
		PlayerInfo[i][pPayCheck] += 30000;
	}
	//=========================================[Street Rasers]===================
	if(PlayerInfo[i][pMember] == 24 && PlayerInfo[i][pRank] >= 1 && PlayerInfo[i][pRank] <= 10)
	{
		PlayerInfo[i][pPayCheck] += 30000;
	}
	//==========================================[Зарплата инструкторов]==================
	if(PlayerInfo[i][pMember] == 0 && PlayerInfo[i][pRank] == 0)
	{
		PlayerInfo[i][pPayCheck] = 0;
	}
	if(PlayerInfo[i][pMember] != 0)
	{
		if(FracBank[0][fKazna] <=0)
		{
			PlayerInfo[i][pPayCheck] = 0;
			SendClientMessage(i, COLOR_GRAD1, "[Казна] Казна государства пуста, зарплаты нет...");
		}
	}
	if(PlayerInfo[i][pMember] == 19)
	{
		if(armmatbi <= 0)
		{
			PlayerInfo[i][pPayCheck] = 0;
			SendClientMessage(i, COLOR_GRAD1, "Склад Зоны 51 пуст!");
		}
	}
	if(PlayerInfo[i][pMember] == 3)
	{
		if(armmatsf <= 0)
		{
			PlayerInfo[i][pPayCheck] = 0;
			SendClientMessage(i, COLOR_GRAD1, "Склад Армии SF пуст!");
		}
	}
}


stock Pay_Deductions(i)
{

	if(PlayerInfo[i][pJob] == 1 && PlayerInfo[i][pMember] == 0)
	{
		PlayerInfo[i][pPayCheck] += AutoBusCheck[i];
		AutoBusCheck[i] = 0;
	}
	if(PlayerInfo[i][pDonateRank] >=1)
	{
		SendClientMessage(i, COLOR_NEWS, "--------=== [ КЛИЕНТ БАНКА SA ] ===--------");
	}
	else
	{
		SendClientMessage(i, COLOR_GRAD1, "--------=== [ КЛИЕНТ БАНКА SA ] ===--------");
	}
	if(!IsTaxExempt(i))
	{
		SendClientMessage(i, COLOR_LIGHTRED, "*** Налог государству: -100 вирт");
		PlayerInfo[i][pBank] -= 100;
	}
	if(PlayerInfo[i][pRacketFaction] !=0)
	{
		if(PlayerInfo[i][pBank] > 50)
		{
			PlayerInfo[i][pBank] -=50;
			PlayerInfo[i][pDebt] +=50;
		}
		if(PlayerInfo[i][pCash] > 50)
		{
			Cash_Add(i, -(50));
			PlayerInfo[i][pDebt] +=50;
		}
	}
}


stock Pay_Business(i, bouse)
{
	new string[128];


	if(PlayerInfo[i][pBusinessKey] != NO_BUSINESS)
	{
		SendClientMessage(i, COLOR_WHITE, "- Плата за электричество бизнеса: 100 вирт");
		if(bouse < 100)
		{
			BizzInfo[bouse][bTill] -= 100;
			BizzInfo[bouse][bTill] += BizzInfo[bouse][bTill2];
			BizzInfo[bouse][bTill2] = 0;
			if(BizzInfo[bouse][bMafia] !=0)
			{
				if(BizzInfo[bouse][bTill] > 5000)
				{
					BizzInfo[bouse][bTill] -= 1000;
					if(BizzInfo[bouse][bMafia] == 6)
					{
						MafiaBank[0][nYakuza] +=500;
					}
					if(BizzInfo[bouse][bMafia] == 14)
					{
						MafiaBank[0][nRm] +=500;
					}
					if(BizzInfo[bouse][bMafia] == 5)
					{
						MafiaBank[0][nLcn] +=500;
					}
				}
			}
			if(BizzInfo[bouse][bTill] <= 0)
			{
				BizzInfo[bouse][bLocked] = 1;
				BizzInfo[bouse][bOwned] = 0;
				BizzInfo[bouse][bProducts] = 0;
				strmid(BizzInfo[bouse][bOwner], "The State", 0, strlen("The State"), 255);
				strmid(BizzInfo[bouse][bExtortion], "No-one", 0, strlen("No-one"), 255);
				SendClientMessage(i, COLOR_REDD, "- Ваш бизнес продан, за неуплату электроэнергии");
				BizzInfo[bouse][bTill] = 0;
				BizzInfo[bouse][bTill2] = 0;
				PlayerInfo[i][pBusinessKey] = NO_BUSINESS;
				format(string, sizeof(string), "Цена: %i\nБизнес продаётся",BizzInfo[bouse][bBuyPrice]);
				Update3DTextLabelText(BizzInfo[bouse][bLabel], COLOR_YELLOW, string);
			}
		}
		if(bouse >= 100)
		{
			if(SBizzInfo[bouse-100][sbMafia] !=0)
			{
				if(SBizzInfo[bouse-100][sbTill] > 5000)
				{
					SBizzInfo[bouse-100][sbTill] -= 1000;
					if(SBizzInfo[bouse-100][sbMafia] == 6)
					{
						MafiaBank[0][nYakuza] +=500;
					}
					if(SBizzInfo[bouse-100][sbMafia] == 14)
					{
						MafiaBank[0][nRm] +=500;
					}
					if(SBizzInfo[bouse-100][sbMafia] == 5)
					{
						MafiaBank[0][nLcn] +=500;
					}
				}
			}
			SBizzInfo[bouse-100][sbTill] -= 100;
			SBizzInfo[bouse-100][sbTill] += SBizzInfo[bouse-100][sbTill2];
			SBizzInfo[bouse-100][sbTill2] = 0;
			if(SBizzInfo[bouse-100][sbTill] <= 0)
			{
				SBizzInfo[bouse-100][sbLocked] = 1;
				SBizzInfo[bouse-100][sbOwned] = 0;
				SBizzInfo[bouse-100][sbProducts] = 0;
				strmid(SBizzInfo[bouse-100][sbOwner], "The State", 0, strlen("The State"), 255);
				SendClientMessage(i, COLOR_REDD, "- Ваша заправка продана, за неуплату электроэнергии");
				SBizzInfo[bouse-100][sbTill] = 0;
				SBizzInfo[bouse-100][sbTill2] = 0;
				PlayerInfo[i][pBusinessKey] = NO_BUSINESS;
				format(string, sizeof(string), "Цена: %i\nБизнес продаётся",SBizzInfo[bouse-100][sbBuyPrice]);
				Update3DTextLabelText(SBizzInfo[bouse-100][sbLabel], COLOR_YELLOW, string);
			}
		}
	}
}


stock Pay_Workshop(i)
{
	new string[128];


	if(PlayerInfo[i][pWorkshopKey] != NO_WORKSHOP)
	{
		new avtos = PlayerInfo[i][pWorkshopKey];

		SendClientMessage(i, COLOR_WHITE, "- Плата за аренду помещения мастерской: 500 вирт");
		AvtoInfo[avtos][abRent] -=500;
		if(AvtoInfo[avtos][abRent] <=0)
		{
			SendClientMessage(i, COLOR_REDD, "- Ваша мастерская была продана, за неуплату аренды помещения, деньги со счёта переведены в банк");
			AvtoInfo[avtos][abLocked] = 1;
			PlayerInfo[i][pBank] += AvtoInfo[avtos][abTill];
			AvtoInfo[avtos][abOwned] = 0;
			AvtoInfo[avtos][abTill] = 0;
			AvtoInfo[avtos][abSalary] = 100;
			AvtoInfo[avtos][abWorkers] = 0;
			if(mechanicJob[i] == avtos)
			{
				mechanicJob[i] = 999;
			}
			strmid(AvtoInfo[avtos][abOwner], "The State", 0, strlen("The State"), 255);
			PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
			PlayerInfo[i][pWorkshopKey] = NO_WORKSHOP;
			PlayerInfo[i][pBank] += 255;
			Cash_Add(i, AvtoInfo[avtos][abRent]);
			format(string, sizeof(string), "Автомастерская: %s\nЦена: %i\nПродаётся",AvtoInfo[avtos][abMessage],AvtoInfo[avtos][abBuyPrice]);
			Update3DTextLabelText(AvtoInfo[avtos][abLabel], COLOR_YELLOW, string);
			OnPropUpdate();
			OnPlayerUpdateRL(i);
		}
	}
}


stock Pay_House(i, house)
{


	if(PlayerInfo[i][pHouseKey] != NO_HOUSE)
	{
		if(HouseInfo[house][hClass] == 0)//Классы домов
		{
			SendClientMessage(i, COLOR_WHITE, "- Плата за электричество квартиры: 50 вирт");
		}
		if(HouseInfo[house][hClass] == 1)//Классы домов
		{
			SendClientMessage(i, COLOR_WHITE, "- Плата за электричество квартиры: 100 вирт");
		}
		if(HouseInfo[house][hClass] == 2)//Классы домов
		{
			SendClientMessage(i, COLOR_WHITE, "- Плата за электричество квартиры: 150 вирт");
		}
		if(HouseInfo[house][hClass] == 3)//Классы домов
		{
			SendClientMessage(i, COLOR_WHITE, "- Плата за электричество квартиры: 100 вирт");
		}
		if(HouseInfo[house][hClass] == 4)//Классы домов
		{
			SendClientMessage(i, COLOR_WHITE, "- Плата за электричество квартиры: 50 вирт");
		}
		if(HouseInfo[house][hTakings] <= 0)
		{
			Cash_Add(i, HouseInfo[house][hValue]);
			HouseInfo[house][hHealth] = 0;
			HouseInfo[house][hLock] = 1;
			HouseInfo[house][hOwned] = 0;
			HouseInfo[house][hStyle] = 0;
			HouseInfo[house][hCondition] = 0;
			strmid(HouseInfo[house][hOwner], "The State", 0, strlen("The State"), 255);
			SendClientMessage(i, COLOR_REDD, "- Ваш дом продан, за неуплату электроэнергии!");
			HouseInfo[house][hTakings] = 0;
			PlayerInfo[i][pHouseKey] = NO_HOUSE;
			SetPlayerInterior(i,0);
			SetPlayerVirtualWorld(i, 0);
			SetPlayerPos(i,HouseInfo[house][hEntranceX],HouseInfo[house][hEntranceY],HouseInfo[house][hEntranceZ]);
			PlayerInfo[i][pInterior] = 0;
		}
	}
}


stock Pay_Donate(i)
{
	//////////////////////////////////квартира////////////////////////////
	if(PlayerInfo[i][pDonateRank] >=1)
	{
		SendClientMessage(i, COLOR_NEWS,"--------=== [ КЛИЕНТ БАНКА SA ] ===--------");
	}
	else
	{
		SendClientMessage(i,COLOR_GRAD1,"=====================================");
	}
}


stock Pay_Unwarn(i)
{

	if(PlayerInfo[i][pUnwarns] == 1)
	{
		PlayerInfo[i][pUnwarnTime] += 1;
		SendClientMessage(i, COLOR_LIGHTRED, "- [UNWARN] Автоматическое снятие варна через %i часов", 10 - PlayerInfo[i][pUnwarnTime]);
	}
	if(PlayerInfo[i][pUnwarns] == 1 && PlayerInfo[i][pUnwarnTime] >=10)
	{
		PlayerInfo[i][pUnwarnTime] = 0;
		PlayerInfo[i][pUnwarns] = 0;
		PlayerInfo[i][pWarns] -=1;
		SendClientMessage(i,COLOR_LIGHTRED, "- [UNWARN] С Вас было снято одно предупреждение!");
	}
}


stock Pay_LevelUp(i)
{


	if(PlayerInfo[i][pLevel] >= 2 && PlayerInfo[i][pExp] == 1)
	{
		SendClientMessage(i, COLOR_ISPOLZUY, "Поздравляем, Ваш lvl повысился!");
	}
	if(PlayerInfo[i][pLevel] == 3 && PlayerInfo[i][pExp] == 1)
	{
		new inviter[MAX_PLAYER_NAME];

		Acc_GetString(i, pDrugsType, inviter); // audit mysql
		if(inviter[0])
		{
			Acc_SetInt(inviter, "drug_money", 100000);
			Acc_SetInt(inviter, "text", 3);
		}
	}
}


stock PayDay()
{
	new string[128];

	SaveBankFrac();
	SaveBankMafia();
	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hStyle] >=1 && HouseInfo[h][hMats] >=1000)
		{
			HouseInfo[h][hMats] -=1000;
			if(HouseInfo[h][hCondition] <=3)
			{
				HouseInfo[h][hCondition] +=1;
			}
		}
		// an online owner pays the house upkeep (classes 0..4 cost the same); matched by the exact name, not by a partial nick
		if(HouseInfo[h][hOwned] == 1 && HouseInfo[h][hClass] >= 0 && HouseInfo[h][hClass] <= 4 && Acc_FindOnline(HouseInfo[h][hOwner]) != INVALID_PLAYER_ID)
		{
			HouseInfo[h][hTakings] -= 10;
		}
		if(HouseInfo[h][hTakings] <= 0 && HouseInfo[h][hOwned] == 1)
		{
			new housecash = HouseInfo[h][hValue];

			Acc_SetInt(HouseInfo[h][hOwner], "house_key", NO_HOUSE); // audit mysql
			Acc_SetInt(HouseInfo[h][hOwner], "house_cash", housecash);
			Acc_SetInt(HouseInfo[h][hOwner], "text", 1);
			HouseInfo[h][hHealth] = 0;
			HouseInfo[h][hLock] = 1;
			HouseInfo[h][hOwned] = 0;
			HouseInfo[h][hStyle] = 0;
			HouseInfo[h][hCondition] = 0;
			strmid(HouseInfo[h][hOwner], "The State", 0, strlen("The State"), 255);
		}
	}
	foreach (new i : Player)
	{
		new house = PlayerInfo[i][pHouseKey];

		if(IsPlayerConnected(i))
		{
			if(PlayerInfo[i][pLevel] > 0)
			{
				Pay_Level(i);
				//==============================================[Зарплата Вагос]====================
				PlayerInfo[i][pPayCheck] += Salary_Get(PlayerInfo[i][pMember], PlayerInfo[i][pRank]);
				Pay_Bonuses(i);
				PlayerInfo[i][pExp]++;
				PlayerPlayMusic(i);
				new checks = PlayerInfo[i][pPayCheck];

				format(string, sizeof(string), "~w~PayDay");
				GameTextForPlayer(i, string, 5000, 1);
				//-------------------------- Работам -------------------
				Pay_Deductions(i);
				SendClientMessage(i, COLOR_LIGHTRED, "*** Счёт за телефон: -%i вирт",CallCost[i]);
				SendClientMessage(i, COLOR_WHITE, "- Зарплата %i вирт", checks);
				SendClientMessage(i, COLOR_ORANGERED, " ");
				PlayerInfo[i][pBank] += checks;
				SendClientMessage(i, COLOR_YELLOW2, "- Текущий баланс: %i вирт", PlayerInfo[i][pBank]);
				PlayerInfo[i][pLawPoints] += 1;
				FracBank[0][fKazna] +=100;
				new bouse = PlayerInfo[i][pBusinessKey];

				Pay_Business(i, bouse);
				Pay_Workshop(i);
				Pay_House(i, house);
				Pay_Donate(i);
			}
			Pay_Unwarn(i);
			Pay_LevelUp(i);
			golosov[i] = 0;
			narcoSessionDone[i] = 0;
			robhouse[i] = 0;
			PlayerInfo[i][pPayCheck] = 0;
			PlayerInfo[i][pPaydayHad] += 1;
			OnPlayerUpdateRL(i);
			BuyHouse();
		}
	}
	OnPropUpdate();

	return 1;
}


stock Time_ShiftHour(hour)
{
	hour = timeshift+hour;
	if(hour < 0)
	{
		hour = hour+24;
	}
	else if(hour > 23)
	{
		hour = hour-24;
	}
	shifthour = hour;

	return 1;
}


public Dchat_Enable()
{
	dchat=1;

	return 1;
}


public Ads_Enable()
{
	adds=1;

	return 1;
}


public Timer_Advert()
{
	SaveAccounts();
	SendClientMessageToAll(COLOR_LIGHTGREEN,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	SendClientMessageToAll(COLOR_GREEN," Получение дополнительных денежных средств: Forum.ru/Донат");
	SendClientMessageToAll(COLOR_GREEN," За каждого приглашённого друга, Вы получите 100 000 вирт, укажите ваш ник при регистрации");
	SendClientMessageToAll(COLOR_LIGHTGREEN," Для связи с администрацией введите /mm Далее выберите Репорт");
	SendClientMessageToAll(COLOR_LIGHTGREEN,"~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
}


public Afk_Count()
{
	foreach (new x : Player)
	{
		if(PlayerEx[x][ChekEx] == PlayerEx[x][TickEx])
		{
			if(PlayerEx[x][pSpawnEx] == true)
			{
				PlayerEx[x][AFKEx] = true;
			}
		}
		PlayerEx[x][ChekEx] = PlayerEx[x][TickEx];
	}

	return 1;
}


stock AFKProcessor()
{
	foreach (new x : Player)
	{
		if(PlayerEx[x][ChekEx] < PlayerEx[x][TickEx])
		{
			if(PlayerEx[x][AFKEx] == true)
			{
				PlayerEx[x][VarEx] = 0;
				PlayerEx[x][AFKEx] = false;
			}
		}
		if(PlayerEx[x][AFKEx] == true)
		{
			PlayerEx[x][VarEx]++;
		}
		if(PlayerInfo[x][pAdmin] <= 0)
		{
			if(PlayerEx[x][VarEx] > 300)
			{
				OnPlayerUpdateRL(x);
				SendClientMessage(x,COLOR_REDD,"[AFK]: Вы были отсоединены от сервера");
				DelayKick(x);
				PlayerEx[x][VarEx] = 0;
			}
		}
		if(PlayerEx[x][VarEx] > 1)
		{
			new stringF[50];

			format(stringF,sizeof(stringF),"[AFK] [%s секунд]",Convert(PlayerEx[x][VarEx]));
			SetPlayerChatBubble(x, stringF, COLOR_GREEN, 30.0, 1200);
		}
	}

	return 1;
}

//===========================Ворота==================================
public Gate_CloseMedic (playerid)
{
	MoveObject(gatemedic, -2561.60009766,618.29998779,14.69999981, 2);
	// куда будут двигаться ворота (gateactekos == переменная которой мы обозначили объект в public OnGameModeInit, 1810.90 -1893.91, 15.2 == координаты Y,X,Z куда двигаются ворота,  2 == скорость движения ворот (2 оптимальная))
	KillTimer(gatetimeract);// убивает таймер

	return 1;
}

//==================================================================
public UnfreezePlayer(playerid)
return TogglePlayerControllable(playerid, true);


stock Vehicle_Repair(vehicleid)
{
	foreach (new i : Player)
	{
		if(GetPlayerVehicleID(i) == vehicleid && GetPlayerState(i) == PLAYER_STATE_DRIVER)
		{
		}
	}
	RepairVehicle(vehicleid);

	return 1;
}
