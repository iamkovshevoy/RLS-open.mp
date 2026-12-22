// core: checkpoints on streamer. One normal and one race checkpoint per player, each with a global map icon,
// so the destination stays visible on the radar at any distance (as the old standard checkpoints were).
#if defined _RLS_CORE_CHECKPOINTS_INC
	#endinput
#endif
#define _RLS_CORE_CHECKPOINTS_INC

#define CP_STREAM_DISTANCE (300.0)

static STREAMER_TAG_CP: g_cp[MAX_PLAYERS] = {STREAMER_TAG_CP:0, ...};
static STREAMER_TAG_RACE_CP: g_race_cp[MAX_PLAYERS] = {STREAMER_TAG_RACE_CP:0, ...};
static STREAMER_TAG_MAP_ICON: g_cp_icon[MAX_PLAYERS] = {STREAMER_TAG_MAP_ICON:0, ...};
static Float:g_cp_pos[MAX_PLAYERS][4];
static Float:g_race_pos[MAX_PLAYERS][8];

stock Cp_Icon_Free(playerid)
{
	if (_:g_cp_icon[playerid] != 0)
	{
		DestroyDynamicMapIcon(g_cp_icon[playerid]);
		g_cp_icon[playerid] = STREAMER_TAG_MAP_ICON:0;
	}

	return 1;
}

stock Cp_Clear(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}

	if (_:g_cp[playerid] != 0)
	{
		DestroyDynamicCP(g_cp[playerid]);
		g_cp[playerid] = STREAMER_TAG_CP:0;
	}

	if (_:g_race_cp[playerid] == 0)
	{
		Cp_Icon_Free(playerid);
	}

	return 1;
}

stock Cp_ClearRace(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS)
	{
		return 0;
	}

	if (_:g_race_cp[playerid] != 0)
	{
		DestroyDynamicRaceCP(g_race_cp[playerid]);
		g_race_cp[playerid] = STREAMER_TAG_RACE_CP:0;
	}

	if (_:g_cp[playerid] == 0)
	{
		Cp_Icon_Free(playerid);
	}

	return 1;
}

stock Cp_Set(playerid, Float:x, Float:y, Float:z, Float:size)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid))
	{
		return 0;
	}

	if (_:g_cp[playerid] != 0 && g_cp_pos[playerid][0] == x && g_cp_pos[playerid][1] == y && g_cp_pos[playerid][2] == z && g_cp_pos[playerid][3] == size)
	{
		return 1;
	}

	Cp_Clear(playerid);
	Cp_ClearRace(playerid);
	Cp_Icon_Free(playerid);

	g_cp_pos[playerid][0] = x;
	g_cp_pos[playerid][1] = y;
	g_cp_pos[playerid][2] = z;
	g_cp_pos[playerid][3] = size;
	g_cp[playerid] = CreateDynamicCP(x, y, z, size, -1, -1, playerid, CP_STREAM_DISTANCE);
	g_cp_icon[playerid] = CreateDynamicMapIcon(x, y, z, 0, 0xFF0000FF, -1, -1, playerid, 20000.0, MAPICON_GLOBAL_CHECKPOINT);

	return 1;
}

enum E_GPS_POINT
{
	Float:gpX,
	Float:gpY,
	Float:gpZ,
	Float:gpSize
}

// GPS menus: the chosen row of a table of points becomes the red checkpoint
stock Gps_Mark(playerid, const points[][E_GPS_POINT], count, listitem)
{
	if (listitem < 0 || listitem >= count)
	{
		return 1;
	}

	Cp_Set(playerid, points[listitem][gpX], points[listitem][gpY], points[listitem][gpZ], points[listitem][gpSize]);
	CP[playerid] = 0;
	SendClientMessage(playerid, COLOR_WHITE, "Место на карте помечено красной меткой");

	return 1;
}

stock Cp_SetRace(playerid, CP_TYPE:type, Float:x, Float:y, Float:z, Float:nx, Float:ny, Float:nz, Float:size)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid))
	{
		return 0;
	}

	if (_:g_race_cp[playerid] != 0 && g_race_pos[playerid][0] == x && g_race_pos[playerid][1] == y && g_race_pos[playerid][2] == z
		&& g_race_pos[playerid][3] == nx && g_race_pos[playerid][4] == ny && g_race_pos[playerid][5] == nz && g_race_pos[playerid][6] == size
		&& g_race_pos[playerid][7] == float(_:type))
	{
		return 1;
	}

	Cp_Clear(playerid);
	Cp_ClearRace(playerid);
	Cp_Icon_Free(playerid);

	g_race_pos[playerid][0] = x;
	g_race_pos[playerid][1] = y;
	g_race_pos[playerid][2] = z;
	g_race_pos[playerid][3] = nx;
	g_race_pos[playerid][4] = ny;
	g_race_pos[playerid][5] = nz;
	g_race_pos[playerid][6] = size;
	g_race_pos[playerid][7] = float(_:type);
	g_race_cp[playerid] = CreateDynamicRaceCP(type, x, y, z, nx, ny, nz, size, -1, -1, playerid, CP_STREAM_DISTANCE);
	g_cp_icon[playerid] = CreateDynamicMapIcon(x, y, z, 0, 0xFF0000FF, -1, -1, playerid, 20000.0, MAPICON_GLOBAL_CHECKPOINT);

	return 1;
}

hook OnPlayerEnterDynamicCP(playerid, STREAMER_TAG_CP:checkpointid)
{
	if (_:checkpointid != 0 && checkpointid == g_cp[playerid])
	{
		Cp_OnEnter(playerid);
	}

	return Y_HOOKS_CONTINUE_RETURN_1;
}

hook OnPlayerEnterDynamicRaceCP(playerid, STREAMER_TAG_RACE_CP:checkpointid)
{
	if (_:checkpointid != 0 && checkpointid == g_race_cp[playerid])
	{
		Cp_OnEnterRace(playerid);
	}

	return Y_HOOKS_CONTINUE_RETURN_1;
}
