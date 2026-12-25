// core: spectate
#if defined _RLS_CORE_SPECTATE_INC
	#endinput
#endif
#define _RLS_CORE_SPECTATE_INC

stock StartSpectate(playerid, specid)
{
	if(!IsPlayerConnected(specid))
	{
		return 1;
	}

	foreach (new x : Player)
	{
		if(GetPlayerState(x) == PLAYER_STATE_SPECTATING && gSpectateID[x] == playerid)
		{
			AdvanceSpectate(x);
		}
	}
	if(IsPlayerInAnyVehicle(specid))
	{
		SetPlayerInterior(playerid,GetPlayerInterior(specid));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(specid));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectateVehicle(playerid, GetPlayerVehicleID(specid));
		gSpectateID[playerid] = specid;
	}
	else
	{
		SetPlayerInterior(playerid,GetPlayerInterior(specid));
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(specid));
		TogglePlayerSpectating(playerid, true);
		PlayerSpectatePlayer(playerid, specid);
		gSpectateID[playerid] = specid;
	}
	new ping = GetPlayerPing(specid);
	new Float:health;

	GetPlayerHealth(specid, health);
	new string[100];
	new lvl = PlayerInfo[specid][pLevel];
	new warns = PlayerInfo[specid][pWarns];

	format(
		string,
		sizeof(string),
		"~n~~n~~n~~n~~n~~n~~n~~w~%s - ID:%i~n~< LVL: %i - Warns: %i >~n~ < HP: %.0f - ~r~PING: %i >",
		PlayerInfo[specid][pName],
		specid,
		lvl,
		warns,
		health,
		ping
	);
	GameTextForPlayer(playerid,string,9999,3);

	return 1;
}


stock StopSpectate(playerid)
{
	TogglePlayerSpectating(playerid, false);
	gSpectateID[playerid] = INVALID_PLAYER_ID;
	GameTextForPlayer(playerid,"~n~~n~~n~~n~~n~~n~~n~~n~~w~Recon off",1000,3);

	return 1;
}


stock AdvanceSpectate(playerid)
{
	if(ConnectedPlayers() == 2) { StopSpectate(playerid); return 1; }
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && gSpectateID[playerid] != INVALID_PLAYER_ID) {
		new x = gSpectateID[playerid];

		for(new tries = 0; tries < MAX_PLAYERS; tries++)
		{
			x = Iter_Next(Player, x);

			if(x == Iter_End(Player))
			{
				x = Iter_First(Player);
			}

			if(x == Iter_End(Player))
			{
				break;
			}

			if(x == playerid)
			{
				continue;
			}

			if(GetPlayerState(x) == PLAYER_STATE_SPECTATING && gSpectateID[x] != INVALID_PLAYER_ID ||
				(GetPlayerState(x) != PLAYER_STATE_ONFOOT && GetPlayerState(x) != PLAYER_STATE_DRIVER && GetPlayerState(x) != PLAYER_STATE_PASSENGER))
			{
				continue;
			}

			StartSpectate(playerid, x);

			break;
		}
	}

	return 1;
}
