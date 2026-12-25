// core: vehicle_utils
#if defined _RLS_CORE_VEHICLE_UTILS_INC
	#endinput
#endif
#define _RLS_CORE_VEHICLE_UTILS_INC



stock LockCar(carid)
{
	foreach (new i : Player)
	{
		SetVehicleParamsForPlayer(carid,i,0,1);
		gCarLock[carid] = 1;
	}
}


stock Vehicle_InitLocks(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new c;

		while(c < 265)
		{
			c++;
			if(gCarLock[c] == 1)
			{
				SetVehicleParamsForPlayer(c,playerid,0,1);
			}
		}
	}

	return 1;
}


stock GetNearestVehicle(playerid)
{
	foreach (new i : Vehicle)
	{
		new Float:X,Float:Y,Float:Z;

		GetVehiclePos(i,X,Y,Z);
		if(PlayerToPoint(6.0, playerid, X, Y, Z))return i;
	}

	return -1;
}


stock CarMods_Reset(playerid)
{
	PlayerInfo[playerid][pCarWheels]  = 0;
	PlayerInfo[playerid][pSpoiler] = 0;
	PlayerInfo[playerid][pCarBumper1] = 0;
	PlayerInfo[playerid][pCarBumper2] = 0;
	PlayerInfo[playerid][pCarPaintjob] = 255;
	PlayerInfo[playerid][pCarNitro] = 0;
	PlayerInfo[playerid][pCarHydraulics] = 0;

	return 1;
}


stock RemovePlayerFromVehicleRich(playerid)
{
	RemovePlayerFromVehicle(playerid);
}
