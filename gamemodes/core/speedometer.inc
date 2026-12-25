// core: speedometer
#if defined _RLS_CORE_SPEEDOMETER_INC
	#endinput
#endif
#define _RLS_CORE_SPEEDOMETER_INC


stock SurfGuard_Off(playerid)
{
	new car = g_surf_car[playerid];

	if(car > 0 && car < MAX_VEHICLES)
	{
		g_surf_guard[car] = 0;
	}

	g_surf_car[playerid] = 0;

	return 1;
}


stock Speedo_Stop(playerid)
{
	if(STimer[playerid] != 0)
	{
		KillTimer(STimer[playerid]);
		STimer[playerid] = 0;
	}

	return 1;
}


stock SpeedVehicle(playerid)//Функция с помощью которой мы получаем скорость автомобиля
{
	new Float:ST[4];

	if(IsPlayerInAnyVehicle(playerid))
		GetVehicleVelocity(GetPlayerVehicleID(playerid),ST[0],ST[1],ST[2]);
	else GetPlayerVelocity(playerid,ST[0],ST[1],ST[2]);
	ST[3] = floatsqroot(floatpower(floatabs(ST[0]), 2.0) + floatpower(floatabs(ST[1]), 2.0) + floatpower(floatabs(ST[2]), 2.0)) * 100.3;

	return floatround(ST[3]);
}


public Speedometer_Update(playerid)//updated 10 times a second; textdraw strings are sent only when the value changed
{
	// only the driver has the speedometer, burns fuel and is checked for speed; passengers are not kicked for the driver's speed
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
	{
		return 1;
	}

	new vehicleid = GetPlayerVehicleID(playerid);
	new speed = SpeedVehicle(playerid);

	if(PlayerInfo[playerid][pAdmin] == 0 && speed >= 150 && !IsAPlane(vehicleid) && !g_kick_pending[playerid])
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "Вы были кикнуты по подозрению в читерстве. (Код ошибки: 2888)");
		SendClientMessage(playerid, COLOR_LIGHTRED, "Удалите чит программу, чтобы продолжить игру на сервере");
		DelayKick(playerid);
	}

	GetVehicleParamsEx(vehicleid,vehEngine,vehLights,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);

	// fuel use: engine running, engine running while moving, and super cars while moving
	new drain = 0;

	if(engineStarted[playerid] == 1)
	{
		drain += (speed != 0) ? 2 : 1;
	}

	if(SuperGt(vehicleid) && speed != 0)
	{
		drain++;
	}

	if(drain)
	{
		Fuell[vehicleid] -= 0.001 * drain;

		if(vehicleid == caridhouse[playerid])
		{
			PlayerInfo[playerid][pFuelCar] -= 0.001 * drain;
		}
	}

	new fuel = floatround(Fuell[vehicleid]), locked = (IsLocked[vehicleid] == 1) ? 1 : 0;

	if(g_speedo_cache[playerid][0] == -1)
	{
		PlayerTextDrawSetString(playerid, KMShow[playerid], "KM/H");
	}

	if(g_speedo_cache[playerid][0] != speed)
	{
		g_speedo_cache[playerid][0] = speed;
		format(str1, sizeof(str1), "%i", speed);
		PlayerTextDrawSetString(playerid, SpeedShow[playerid], str1);
	}

	if(g_speedo_cache[playerid][1] != fuel)
	{
		g_speedo_cache[playerid][1] = fuel;
		format(str2, sizeof(str2), "~r~Fuel: ~w~%.0f", Fuell[vehicleid]);
		PlayerTextDrawSetString(playerid, FuelShow[playerid], str2);
	}

	if(g_speedo_cache[playerid][2] != locked)
	{
		g_speedo_cache[playerid][2] = locked;
		PlayerTextDrawSetString(playerid, StatusShow[playerid], locked ? "~R~Lock" : "~g~Unlock");
	}

	return 1;
}
