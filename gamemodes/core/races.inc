// core: races
#if defined _RLS_CORE_RACES_INC
	#endinput
#endif
#define _RLS_CORE_RACES_INC


//------------------------------------- paint ball --------------------

// How many online players take part (the *Players counters are not decreased when somebody leaves the server)
static Race_Count(const racing[])
{
	new total;

	foreach (new i : Player)
	{
		if(racing[i] != 0)
		{
			total++;
		}
	}

	return total;
}

// Takes a player out of a cancelled / finished race: the race vehicle is removed, the checkpoint is cleared
static Race_Release(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	RaceCP[playerid] = 0;
	Cp_ClearRace(playerid);
	TogglePlayerControllable(playerid, true);

	if(vehicleid != 0)
	{
		DestroyVehicle(vehicleid);
	}

	return 1;
}


public StartPaintball()
{
#if defined __DEBUG
	print("StartPaintball");
#endif
	new string[256];

	PaintballRound = 1;
	PaintballWinner = 999;
	PaintballWinnerKills = 0;
	if(Race_Count(PlayerPaintballing) < 2)
	{
		foreach (new i : Player)
		{
			PlayerPaintballing[i] = 0;
		}

		PaintballPlayers = 0;
		format(string, sizeof(string), "Матч по пейнтболу отменен из - за не достаточного количества участников");
		Broadcast_Ooc(0x79F200AA,string);

		return 1;
	}
	format(string, sizeof(string), "Внимание! Матч по пейнтболу стартовал. Длительность - 3 минуты");
	Broadcast_Ooc(0x79F200AA,string);
	foreach (new i : Player)
	{
		if(PlayerPaintballing[i] != 0)
		{
			PlayerPaintballing[i] = 1;
			PlayerPaintballKills[i] = 0;
			new rand;

			PaintballPlayers = 0;
			SetPlayerArmour(i, 100);
			Weapons_Reset(i);
			ResetPlayerWeapons(i);
			SetPlayerColor(i, COLOR_REDD);
			new rands = random(sizeof(paintgun));

			GivePlayerWeapon(i, WEAPON:paintgun[rands], 999);
			rand = random(sizeof(PaintballSpawns));
			SetPlayerPos(i, PaintballSpawns[rand][0], PaintballSpawns[rand][1], PaintballSpawns[rand][2]);
		}
	}
	SetTimer("PaintballEnded", 180000, false);

	return 1;
}


public PaintballEnded()
{
	new string[256];

	format(string, sizeof(string), "Матч по Paint Ball завершён");
	Broadcast_Ooc(0x79F200AA,string);
#if defined __DEBUG
	print("PaintballEnded");
#endif
	// one prize for the winner; the old code paid the player whose id was equal to the number of kills, once per participant
	if(IsPlayerConnected(PaintballWinner))
	{
		Cash_Add(PaintballWinner, 5000);
	}

	foreach (new i : Player)
	{
		if(PlayerPaintballing[i] != 0)
		{
			if(IsPlayerConnected(PaintballWinner))
			{

				SendClientMessage(i, COLOR_YELLOW2, "%s выиграл матч по пейнтболу с %i убийствами",PlayerInfo[PaintballWinner][pName],PaintballWinnerKills);
			}
			Weapons_Reset(i);
			ResetPlayerWeapons(i);
			PlayerPaintballing[i] = 0;
			SetPlayerPos(i, 521.1257,-1814.5043,6.5781);
			SetPlayerToTeamColor(i);
			Cash_Add(i, 2000);
		}
	}
	PaintballWinnerKills = 0;
	PaintballRound = 1;

	return 1;
}

//------------------------------------- paint ball --------------------
//----------------- мото гонки-------
public StartMotoRaceTwo()
{
#if defined __DEBUG
	print("StartMotoRaceTwo");
#endif
	new string[256];

	format(string, sizeof(string), "Внимание! Начало Вело - Гонок через 2 минуты. Трасса: Стадион Лос Сантос. Регистрация на месте");
	Broadcast_Ooc(0x7E00FDAA,string);
	EndingmotoRound = 0; // the registration stays open until the start
	SetTimer("StartMotoRace1", 120000, false);

	return 1;
}


public StartMotoRace1()
{
	new string[256];

	EndingmotoRound = 0;
	foreach (new i : Player)
	{
		if(Playermoto[i] != 0)
		{
			new rands = random(sizeof(velo));

			format(string, sizeof(string), "1");
			GameTextForPlayer(i, string, 1000, 3);
			new rand;

			rand = random(sizeof(VeloSpawns));
			new carid = CreateVehicle(velo[rands], VeloSpawns[rand][0],VeloSpawns[rand][1],VeloSpawns[rand][2],36.8526, 3, 3, 60000);

			PutPlayerInVehicle(i, carid, 0);
			CreatedCars[CreatedCar] = carid;
			TogglePlayerControllable(i, false);
			SetPlayerInterior(i,4);
			LinkVehicleToInterior(carid, 4);
		}
	}
	SetTimer("StartMotoRace2", 1000, false);

	return 1;
}


public StartMotoRace2()
{
	new string[256];

	EndingmotoRound = 0;
	foreach (new i : Player)
	{
		if(Playermoto[i] != 0)
		{
			format(string, sizeof(string), "2");
			GameTextForPlayer(i, string, 1000, 3);
		}
	}
	SetTimer("StartMotoRace3", 1000, false);

	return 1;
}


public StartMotoRace3()
{
	new string[256];

	EndingmotoRound = 0;
	foreach (new i : Player)
	{
		if(Playermoto[i] != 0)
		{
			format(string, sizeof(string), "3");
			GameTextForPlayer(i, string, 1000, 3);
		}
	}
	SetTimer("StartMotoRace", 1000, false);

	return 1;
}


public StartMotoRace()
{
	new string[256];

	if(Race_Count(Playermoto) < 2)
	{
		foreach (new i : Player)
		{
			if(Playermoto[i] != 0)
			{
				Playermoto[i] = 0;
				motochet[i] = 0;
				Race_Release(i);
				Player_Teleport(i, 0, 2690.2271, -1700.9700, 10.4215, 45.9013);
			}
		}

		format(string, sizeof(string), "Вело - Гонка отменена из-за не достаточного количества участников!");
		Broadcast_Ooc(0x7E00FDAA,string);
		EndingmotoRound = 1;
		MotoPlayers = 0;

		return 1;
	}

	foreach (new i : Player)
	{
		FirstmotoWinner = 999;
		SecondmotoWinner = 999;
		ThirdmotoWinner = 999;
		if(IsPlayerConnected(i))
		{
			if(Playermoto[i] != 0)
			{
				RaceCP[i] = 50;
				GameTextForPlayer(i, "~r~GO! GO! GO!", 5000, 3);
				PlayerPlaySound(i, 1057, 0.0, 0.0, 0.0);
				motochet[i] +=1;
				Cp_SetRace(i,CP_TYPE:1,velogonka[0][0],velogonka[0][1],velogonka[0][2], velogonka[1][0],velogonka[1][1],velogonka[1][2],8.0);
				TogglePlayerControllable(i, true);
				Playermoto[i] = 1;
				SetVehicleParamsEx(GetPlayerVehicleID(i) ,VEHICLE_PARAMS_ON,VEHICLE_PARAMS_ON,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
				Fuell[GetPlayerVehicleID(i)] = 100;
				engineStarted[i] = 1;
			}
		}
	}
	format(string, sizeof(string),"Внимание! Вело - Гонка началась. Трасса: Стадион Лос Сантос");
	Broadcast_Ooc(0x7E00FDAA,string);
	SetTimer("MotoRaceEnded", 360000, false);
	EndingmotoRound = 1;
	MotoPlayers = 0;

	return 1;
}


public MotoRaceEnded()
{
	foreach (new i : Player)
	{
		if(Playermoto[i] != 0)
		{
			Playermoto[i] = 0;
			motochet[i] = 0;
			Race_Release(i);
			Player_Teleport(i, 0, 2690.2271, -1700.9700, 10.4215, 45.9013);
		}
	}

	Broadcast_Ooc(0x7E00FDAA, "Вело - Гонка завершена! Победители получили свои призы");
	EndingmotoRound = 1;
	MotoPlayers = 0;

	return 1;
}

//------------------------------------- Для гонок -------------------------------
public StartRaceTwo()
{
#if defined __DEBUG
	print("StartRaceTwo");
#endif
	new string[256];

	format(string, sizeof(string), "{EBEB3B}Внимание! Начало гонок через 2 минуты! Трасса: 'Пыль и Песок'. Регистрация у Аэропорта Лос - Сантос");
	Broadcast_Ooc(0x00B95CAA,string);
	EndingKartRound = 0;
	SetTimer("StartRace1", 120000, false);

	return 1;
}


public StartRace1()
{
	new string[256];

	EndingKartRound = 0;
	foreach (new i : Player)
	{
		if(PlayerKarting[i] != 0)
		{
			new rands = random(sizeof(tachki));

			format(string, sizeof(string), "1");
			GameTextForPlayer(i, string, 1000, 3);
			new rand = random(sizeof(RaceSpawns));
			new carid = CreateVehicle(tachki[rands], RaceSpawns[rand][0],RaceSpawns[rand][1],RaceSpawns[rand][2],134.6449, 3, 3, 60000);

			PutPlayerInVehicle(i, carid, 0);
			CreatedCars[CreatedCar] = carid;
			TogglePlayerControllable(i, false);
			AddVehicleComponent(GetPlayerVehicleID(i),1010); // Adding nitro
			SetPlayerInterior(i,0);
		}
	}
	SetTimer("StartRace2", 1000, false);

	return 1;
}


public StartRace2()
{
	new string[256];

	EndingKartRound = 0;
	foreach (new i : Player)
	{
		if(PlayerKarting[i] != 0)
		{
			format(string, sizeof(string), "2");
			GameTextForPlayer(i, string, 1000, 3);
		}
	}
	SetTimer("StartRace3", 1000, false);

	return 1;
}


public StartRace3()
{
	new string[256];

	EndingKartRound = 0;
	foreach (new i : Player)
	{
		if(PlayerKarting[i] != 0)
		{
			format(string, sizeof(string), "3");
			GameTextForPlayer(i, string, 1000, 3);
		}
	}
	SetTimer("StartRace", 1000, false);

	return 1;
}


public StartRace()
{
	new string[256];

	if(Race_Count(PlayerKarting) < 2)
	{
		foreach (new i : Player)
		{
			if(PlayerKarting[i] != 0)
			{
				PlayerKarting[i] = 0;
				raceCheckpointsDone[i] = 0;
				Race_Release(i);
				Player_Teleport(i, 3, 831.9918, 1.6614, 1004.1797, 39.0413);
			}
		}

		format(string, sizeof(string), "{EBEB3B}Гонка отменена из-за не достаточного количества участников!");
		Broadcast_Ooc(0x00B95CAA,string);
		EndingKartRound = 1;
		KartingPlayers = 0;

		return 1;
	}

	foreach (new i : Player)
	{
		FirstKartWinner = 999;
		SecondKartWinner = 999;
		ThirdKartWinner = 999;
		if(IsPlayerConnected(i))
		{
			if(PlayerKarting[i] != 0)
			{
				RaceCP[i] = 10;
				GameTextForPlayer(i, "~r~GO! GO! GO!", 5000, 3);
				PlayerPlaySound(i, 1057, 0.0, 0.0, 0.0);
				raceCheckpointsDone[i] +=1;
				Cp_SetRace(i,CP_TYPE:1,gonka[0][0],gonka[0][1],gonka[0][2], gonka[1][0],gonka[1][1],gonka[1][2],8.0);
				TogglePlayerControllable(i, true);
				PlayerKarting[i] = 1;
				SetVehicleParamsEx(GetPlayerVehicleID(i) ,VEHICLE_PARAMS_ON,VEHICLE_PARAMS_ON,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
				SendClientMessage(i,COLOR_YELLOW2,"Используйте 'Огонь' для использования нитро");
				engineStarted[i] = 1;
			}
		}
	}
	format(string, sizeof(string),"{EBEB3B}Внимание! Гонка началась. Трасса: 'Пыль и Песок'");
	Broadcast_Ooc(0x00B95CAA,string);
	SetTimer("RaceEnded", 360000, false);
	EndingKartRound = 1;
	KartingPlayers = 0;

	return 1;
}


public RaceEnded()
{
	foreach (new i : Player)
	{
		if(PlayerKarting[i] != 0)
		{
			PlayerKarting[i] = 0;
			raceCheckpointsDone[i] = 0;
			Race_Release(i);
			Player_Teleport(i, 3, 831.9918, 1.6614, 1004.1797, 39.0413);
		}
	}

	Broadcast_Ooc(0x00B95CAA, "{EBEB3B}Гонка завершена! Победители получили свои призы");
	EndingKartRound = 1;
	KartingPlayers = 0;

	return 1;
}
