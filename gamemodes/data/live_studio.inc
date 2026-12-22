// data: live_studio
#if defined _RLS_DATA_LIVE_STUDIO_INC
	#endinput
#endif
#define _RLS_DATA_LIVE_STUDIO_INC

stock Live_State(playerid, studio)
{
	switch (studio)
	{
		case 0: return TalkingLive[playerid];
		case 1: return TalkingLivels[playerid];
		case 2: return TalkingLivelv[playerid];
	}

	return LIVE_NONE;
}

stock Live_SetState(playerid, studio, value)
{
	switch (studio)
	{
		case 0: TalkingLive[playerid] = value;
		case 1: TalkingLivels[playerid] = value;
		case 2: TalkingLivelv[playerid] = value;
	}

	return 1;
}

// Interview partner of the player in the studio, INVALID_PLAYER_ID when there is no interview.
stock Live_Partner(playerid, studio)
{
	if (studio < 0 || studio > 2 || Live_State(playerid, studio) != LIVE_ONAIR)
	{
		return INVALID_PLAYER_ID;
	}

	return g_live_partner[playerid][studio];
}

// Forget the player's studio states (reset on connect, death, hang up). Does not touch the partner.
stock Live_Clear(playerid)
{
	for (new studio = 0; studio < sizeof(g_live_partner[]); studio++)
	{
		Live_SetState(playerid, studio, LIVE_NONE);
		g_live_partner[playerid][studio] = INVALID_PLAYER_ID;
	}

	return 1;
}

// End every running interview of the player and release the partners.
stock Live_End(playerid)
{
	for (new studio = 0; studio < sizeof(g_live_partner[]); studio++)
	{
		new partner = Live_Partner(playerid, studio);

		if (partner == INVALID_PLAYER_ID)
		{
			continue;
		}

		Live_SetState(playerid, studio, LIVE_NONE);
		g_live_partner[playerid][studio] = INVALID_PLAYER_ID;
		SendClientMessage(playerid, 0x6495EDFF, "Прямой эфир завершён");
		TogglePlayerControllable(playerid, true);

		if (partner >= 0 && partner < MAX_PLAYERS && IsPlayerConnected(partner) && Live_Partner(partner, studio) == playerid)
		{
			Live_SetState(partner, studio, LIVE_NONE);
			g_live_partner[partner][studio] = INVALID_PLAYER_ID;
			SendClientMessage(partner, 0x6495EDFF, "Прямой эфир завершён");
			TogglePlayerControllable(partner, true);
		}
	}

	return 1;
}
