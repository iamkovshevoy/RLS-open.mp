// core: duty
#if defined _RLS_CORE_DUTY_INC
	#endinput
#endif
#define _RLS_CORE_DUTY_INC

// Number of logged-in police members online, excluding `except` (the caller)
stock Police_Online(except = INVALID_PLAYER_ID)
{
	new count;

	foreach (new i : Player)
	{
		if (i != except && gPlayerLogged[i] == 1 && IsACop(i))
		{
			count++;
		}
	}

	return count;
}


// Medics online (factions 4 and 22), not dead
stock Medics_Online()
{
	new count;

	foreach (new i : Player)
	{
		if (gPlayerLogged[i] == 1 && (PlayerInfo[i][pMember] == 4 || PlayerInfo[i][pMember] == 22) && GetPlayerState(i) != PLAYER_STATE_WASTED)
		{
			count++;
		}
	}

	return count;
}


// Taxi drivers on duty
stock Taxi_OnDuty()
{
	new count;

	foreach (new i : Player)
	{
		if (gPlayerLogged[i] == 1 && TransportDuty[i] == 1)
		{
			count++;
		}
	}

	return count;
}


// Mechanics online (job 2): they all receive the dispatcher call
stock Mechanics_OnDuty()
{
	new count;

	foreach (new i : Player)
	{
		if (gPlayerLogged[i] == 1 && PlayerInfo[i][pJob] == 2)
		{
			count++;
		}
	}

	return count;
}
