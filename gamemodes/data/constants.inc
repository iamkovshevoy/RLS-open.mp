// data: colors, sentinels, small globals and the delayed kick helper
#if defined _RLS_DATA_CONSTANTS_INC
	#endinput
#endif
#define _RLS_DATA_CONSTANTS_INC

// Delayed kick: the client gets the last message before the connection closes (Kick() right after a message often drops it)
#define KICK_DELAY_MS 300

new g_kick_epoch[MAX_PLAYERS];
new bool:g_kick_pending[MAX_PLAYERS];
new g_ping_strikes[MAX_PLAYERS]; // consecutive seconds with ping above the limit
new bool:g_name_check_busy[MAX_PLAYERS]; // an async account-name check is in progress for this admin

forward DelayKick_Do(playerid, epoch);

stock DelayKick(playerid)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid))
	{
		return 0;
	}

	if (!g_kick_pending[playerid])
	{
		g_kick_pending[playerid] = true;
		SetTimerEx("DelayKick_Do", KICK_DELAY_MS, false, "ii", playerid, g_kick_epoch[playerid]);
	}

	return 1;
}

public DelayKick_Do(playerid, epoch)
{
	if (IsPlayerConnected(playerid) && g_kick_epoch[playerid] == epoch)
	{
		Kick(playerid);
	}

	return 1;
}

// vehicle param globals (formerly from inc.inc); untagged on purpose, legacy code relies on it
new vehEngine, vehLights, vehAlarm, vehDoors, vehBonnet, vehBoot, vehObjective;
// GetPlayerWeaponData with plain cells: the legacy code stores weapon ids in untagged variables / enum fields
stock GetWeaponSlotData(playerid, slot, &weapon, &ammo)
{
	new WEAPON:id;
	new bool:result = GetPlayerWeaponData(playerid, WEAPON_SLOT:slot, id, ammo);

	weapon = _:id;

	return result;
}
#define COLOR_YELLOW 0xFFFF00AA
#define COLOR_BOX   0x00000050
#define COLOR_BBLUE 0x20A9FFFF
#define Update 100
#define CAR_AMOUNT 1000
#define COLOR_ORANGE 	0xFF9900AA
#define COLOR_ORANGERED 0xFF4500AA
#define VEHICLE_PARAMS_OFF  0
#define VEHICLE_PARAMS_ON   1

// "nothing" markers. They must never be a valid index: the server can hold up to MAX_PLAYERS (1000) players and HouseInfo has 690 records,
// so 255 is a real house and a real player id. See sql/006_no_key_sentinels.sql for the accounts that store these markers.
#define NO_HOUSE (-1)
#define NO_BUSINESS (-1)
#define NO_WORKSHOP (-1)
#define NO_LOCAL (-1)
#define NO_PLAYER INVALID_PLAYER_ID
#define CHECKPOINT_NONE 0
#define CHECKPOINT_HOME 12
#define COLOR_ISPOLZUY 0x7FB151FF
#define COLOR_GRAD1 0xB4B5B7FF
#define COLOR_BLUE 0x33AAFFFF
#define COLOR_SALMON 0xFA8072AA
#define COLOR_SYSTEM 0xEFEFF7AA
#define COLOR_TEAL 0x008080FF
#define COLOR_GRAD2 0xBFC0C2FF
#define COLOR_INDIGO 0x4B00B0AA
#define COLOR_TEAL 0x008080FF
#define COLOR_GRAD3 0xCBCCCEFF
#define COLOR_GRAD4 0xD8D8D8FF
#define COLOR_GRAD6 0xF0F0F0FF
#define COLOR_BLACK 0x000000AA
#define COLOR_GREY 0xAFAFAFAA
#define COLOR_GREEN 0x33AA33AA
#define COLOR_ORANGE 0xFF9900AA
#define COLOR_RED 0xAA3333AA
#define COLOR_LIGHTRED 0xFF6347AA
#define COLOR_LIGHTBLUE 0x33CCFFAA
#define COLOR_LIGHTGREEN 0x9ACD32AA
#define COLOR_YELLOW 0xFFFF00AA
#define COLOR_YELLOW2 0xF5DEB3AA
#define COLOR_WHITE 0xFFFFFFAA
#define COLOR_REDD 0xFF0000AA
#define COLOR_FADE1 0xE6E6E6E6
#define COLOR_FADE2 0xC8C8C8C8
#define COLOR_FADE3 0xAAAAAAAA
#define COLOR_FADE4 0x8C8C8C8C
#define COLOR_FADE5 0x6E6E6E6E
#define COLOR_PURPLE 0xC2A2DAAA
#define COLOR_DBLUE 0x2641FEAA
#define COLOR_ALLDEPT 0xFF8282AA
#define COLOR_NEWS 0xFFA500AA
#define COLOR_OOC 0xE0FFFFAA
#define TEAM_HIT_COLOR 0xFFFFFF00
#define TEAM_BLUE_COLOR 0x8D8DFF00
#define TEAM_GROVE_COLOR 0x00D900C8
#define TEAM_AZTECAS_COLOR 0x01FCFFC8
#define TEAM_CYAN_COLOR 0xFF8282AA
#define NUMBER_OF_ARMYTRUCKS 3
#define COLOR_RED 0xAA3333AA //это для цвета
//new bool:IsSpawnedPlayer[MAX_PLAYERS];
#define FACTION_HITMAN (23)
