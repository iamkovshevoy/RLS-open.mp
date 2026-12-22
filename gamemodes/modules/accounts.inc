// audit mysql: account storage in MySQL (replaces the per-account .ini files).
// Schema: sql/001_accounts.sql (run by hand, the gamemode never creates or migrates tables).
// Globals (g_acc_*, g_sql) are declared in rls.pwn next to the AUTH_* block because they are used before this include.

#if defined _RLS_ACCOUNTS_INC
	#endinput
#endif
#define _RLS_ACCOUNTS_INC

#define ACC_TABLE "accounts"

enum
{
	ACC_INT,
	ACC_FLOAT,
	ACC_STR
}

enum E_ACC_COL
{
	accName[20],
	accType,
	accIdx,
	accLen
}

// One row per persisted PlayerInfo field. Column name == enum field name.
static const g_acc_cols[][E_ACC_COL] =
{
	{"level", ACC_INT, _:pLevel, 0},
	{"house_key", ACC_INT, _:pHouseKey, 0},
	{"business_key", ACC_INT, _:pBusinessKey, 0},
	{"admin_level", ACC_INT, _:pAdmin, 0},
	{"text", ACC_INT, _:pText, 0},
	{"hp", ACC_INT, _:pHP, 0},
	{"ip_check", ACC_INT, _:pIpCheck, 0},
	{"directory", ACC_INT, _:pDirectory, 0},
	{"car_model", ACC_INT, _:pCarModel, 0},
	{"donate_score", ACC_INT, _:pDonateScore, 0},
	{"donate_money", ACC_INT, _:pDonateMoney, 0},
	{"donate_rank", ACC_INT, _:pDonateRank, 0},
	{"reg_state", ACC_INT, _:pReg, 0},
	{"tutorial", ACC_INT, _:pTutorial, 0},
	{"bounty", ACC_INT, _:pBounty, 0},
	{"wanted_kills", ACC_INT, _:pWantedKills, 0},
	{"hitman_kills", ACC_INT, _:pHitmanKills, 0},
	{"fbi_gun_time", ACC_INT, _:pFbiGunTime, 0},
	{"area51_gun_time", ACC_INT, _:pArea51GunTime, 0},
	{"lspd_gun_time", ACC_INT, _:pLspdGunTime, 0},
	{"air_gun_time", ACC_INT, _:pAirGunTime, 0},
	{"drug_time", ACC_INT, _:pDrugTime, 0},
	{"box_style", ACC_INT, _:pBoxStyle, 0},
	{"kung_fu_style", ACC_INT, _:pKungFuStyle, 0},
	{"kick_style", ACC_INT, _:pKickStyle, 0},
	{"sex", ACC_INT, _:pSex, 0},
	{"muted", ACC_INT, _:pMuted, 0},
	{"crimes", ACC_INT, _:pCrimes, 0},
	{"exp", ACC_INT, _:pExp, 0},
	{"cash", ACC_INT, _:pCash, 0},
	{"pay_check", ACC_INT, _:pPayCheck, 0},
	{"jailed", ACC_INT, _:pJailed, 0},
	{"cheat_warns", ACC_INT, _:pCheatWarns, 0},
	{"jail_time", ACC_INT, _:pJailTime, 0},
	{"mats", ACC_INT, _:pMats, 0},
	{"drugs", ACC_INT, _:pDrugs, 0},
	{"leader", ACC_INT, _:pLeader, 0},
	{"faction", ACC_INT, _:pMember, 0},
	{"faction_rank", ACC_INT, _:pRank, 0},
	{"job", ACC_INT, _:pJob, 0},
	{"driver_license", ACC_INT, _:pDriverLicense, 0},
	{"business_license", ACC_INT, _:pBusinessLicense, 0},
	{"fly_license", ACC_INT, _:pFlyLicense, 0},
	{"boat_license", ACC_INT, _:pBoatLicense, 0},
	{"fish_license", ACC_INT, _:pFishLicense, 0},
	{"gun_license", ACC_INT, _:pGunLicense, 0},
	{"weapon_slot_2", ACC_INT, _:pWeaponSlot2, 0},
	{"weapon_slot_3", ACC_INT, _:pWeaponSlot3, 0},
	{"weapon_slot_4", ACC_INT, _:pWeaponSlot4, 0},
	{"weapon_slot_5", ACC_INT, _:pWeaponSlot5, 0},
	{"weapon_slot_6", ACC_INT, _:pWeaponSlot6, 0},
	{"weapon_slot_7", ACC_INT, _:pWeaponSlot7, 0},
	{"weapon_slot_8", ACC_INT, _:pWeaponSlot8, 0},
	{"weapon_slot_9", ACC_INT, _:pWeaponSlot9, 0},
	{"weapon_slot_ammo_2", ACC_INT, _:pWeaponSlotAmmo2, 0},
	{"weapon_slot_ammo_3", ACC_INT, _:pWeaponSlotAmmo3, 0},
	{"weapon_slot_ammo_4", ACC_INT, _:pWeaponSlotAmmo4, 0},
	{"weapon_slot_ammo_5", ACC_INT, _:pWeaponSlotAmmo5, 0},
	{"weapon_slot_ammo_6", ACC_INT, _:pWeaponSlotAmmo6, 0},
	{"weapon_slot_ammo_7", ACC_INT, _:pWeaponSlotAmmo7, 0},
	{"weapon_slot_ammo_8", ACC_INT, _:pWeaponSlotAmmo8, 0},
	{"weapon_slot_ammo_9", ACC_INT, _:pWeaponSlotAmmo9, 0},
	{"silenced_pistol", ACC_INT, _:pSilencedPistol, 0},
	{"desert_eagle", ACC_INT, _:pDesertEagle, 0},
	{"shotgun", ACC_INT, _:pShotgun, 0},
	{"mp5", ACC_INT, _:pMP5, 0},
	{"ak47", ACC_INT, _:pAK47, 0},
	{"m4", ACC_INT, _:pM4, 0},
	{"skin", ACC_INT, _:pSkin, 0},
	{"interior", ACC_INT, _:pInterior, 0},
	{"location", ACC_INT, _:pLocation, 0},
	{"model", ACC_INT, _:pModel, 0},
	{"phone_number", ACC_INT, _:pPhoneNumber, 0},
	{"payday_had", ACC_INT, _:pPaydayHad, 0},
	{"warns", ACC_INT, _:pWarns, 0},
	{"unwarns", ACC_INT, _:pUnwarns, 0},
	{"unwarn_time", ACC_INT, _:pUnwarnTime, 0},
	{"fuel", ACC_INT, _:pFuel, 0},
	{"married", ACC_INT, _:pMarried, 0},
	{"drug_money", ACC_INT, _:pDrugMoney, 0},
	{"mushrooms", ACC_INT, _:pMushrooms, 0},
	{"mute_time", ACC_INT, _:pMuteTime, 0},
	{"phone_balance", ACC_INT, _:pPhoneBalance, 0},
	{"bank", ACC_INT, _:pBank, 0},
	{"locked", ACC_INT, _:pLocked, 0},
	{"racket_faction", ACC_INT, _:pRacketFaction, 0},
	{"racket_used", ACC_INT, _:pRacketUsed, 0},
	{"debt", ACC_INT, _:pDebt, 0},
	{"box_skill", ACC_INT, _:pBoxSkill, 0},
	{"kung_fu_skill", ACC_INT, _:pKungFuSkill, 0},
	{"kickbox_skill", ACC_INT, _:pKickboxSkill, 0},
	{"respect", ACC_INT, _:pRespect, 0},
	{"law_points", ACC_INT, _:pLawPoints, 0},
	{"engine_health", ACC_INT, _:pEngineHealth, 0},
	{"car_wheels", ACC_INT, _:pCarWheels, 0},
	{"car_paintjob", ACC_INT, _:pCarPaintjob, 0},
	{"spoiler", ACC_INT, _:pSpoiler, 0},
	{"car_bumper_1", ACC_INT, _:pCarBumper1, 0},
	{"car_bumper_2", ACC_INT, _:pCarBumper2, 0},
	{"car_color", ACC_INT, _:pCarColor, 0},
	{"car_nitro", ACC_INT, _:pCarNitro, 0},
	{"car_hydraulics", ACC_INT, _:pCarHydraulics, 0},
	{"workshop_key", ACC_INT, _:pWorkshopKey, 0},
	{"jail_place", ACC_INT, _:pJailPlace, 0},
	{"military_id", ACC_INT, _:pMilitaryId, 0},
	{"phone_call", ACC_INT, _:pPhoneCall, 0},
	{"wanted_stars", ACC_INT, _:pWantedStars, 0},
	{"house_cash", ACC_INT, _:pHouseCash, 0},
	{"drug_addiction", ACC_INT, _:pDrugAddiction, 0},
	{"last_login_day", ACC_INT, _:pLastLoginDay, 0},
	{"last_login_month", ACC_INT, _:pLastLoginMonth, 0},
	{"last_login_hour", ACC_INT, _:pLastLoginHour, 0},
	{"last_login_minute", ACC_INT, _:pLastLoginMinute, 0},
	{"car_fuel", ACC_FLOAT, _:pFuelCar, 0},
	{"health", ACC_FLOAT, _:pHealth, 0},
	{"drugs_type", ACC_STR, _:pDrugsType, 128},
	{"married_to", ACC_STR, _:pMarriedTo, 128},
	{"car_number", ACC_STR, _:pCarNumber, 128},
	{"reg_date", ACC_STR, _:pRegDate, 16},
	{"reg_ip", ACC_STR, _:pRegIp, 16},
	{"bound_ip", ACC_STR, _:pBoundIp, 16},
	{"last_ip", ACC_STR, _:pLastIp, 16}
};

#define ACC_COL_COUNT (sizeof g_acc_cols)
#define ACC_QUERY_SIZE (7168)
#define ACC_SELECT_QUERY_SIZE (4352)

static g_acc_query[ACC_QUERY_SIZE];
// Copy of the last row known to be in the database (loaded or saved), used to find the columns that really changed.
static g_acc_shadow[MAX_PLAYERS][pInfo];
static bool:g_acc_shadow_ok[MAX_PLAYERS];

forward Acc_OnSaved(playerid, session);
static g_acc_select[4096];

// ---- connection ------------------------------------------------------------

stock bool:DB_Connect()
{
	mysql_log(ERROR | WARNING);
	g_sql = mysql_connect_file("mysql.ini");

	if (g_sql == MYSQL_INVALID_HANDLE || mysql_errno(g_sql) != 0)
	{
		print("[db] could not connect to MySQL, check mysql.ini");

		return false;
	}

	mysql_set_charset("cp1251", g_sql);

	// Column list used by the full account load
	g_acc_select[0] = EOS;

	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		new part[32];

		format(part, sizeof part, "%s`%s`", i ? ", " : "", g_acc_cols[i][accName]);
		strcat(g_acc_select, part, sizeof g_acc_select);
	}

	print("[db] MySQL connected");

	return true;
}

stock DB_Disconnect()
{
	if (g_sql != MYSQL_INVALID_HANDLE)
	{
		mysql_close(g_sql);
		g_sql = MYSQL_INVALID_HANDLE;
	}
}

hook OnGameModeInit()
{
	DB_Connect();

	return 1;
}

public OnQueryError(errorid, const error[], const callback[], const query[], MySQL:handle)
{
	printf("[db] query error %i: %s (callback '%s')", errorid, error, callback);

	return 1;
}

stock Acc_LoadQuery(accountid, query[], size)
{
	mysql_format(g_sql, query, size, "SELECT %s FROM `"ACC_TABLE"` WHERE `id` = %i LIMIT 1", g_acc_select, accountid);
}

// ---- helpers ----------------------------------------------------------------

stock Acc_ColumnIndex(const column[])
{
	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		if (!strcmp(g_acc_cols[i][accName], column, false))
		{
			return i;
		}
	}

	return -1;
}

stock Acc_FindOnline(const name[])
{
	

	foreach (new i : Player)
	{

		if (!strcmp(PlayerInfo[i][pName], name, true))
		{
			return i;
		}
	}

	return INVALID_PLAYER_ID;
}

stock Acc_Reset(playerid)
{
	g_acc_id[playerid] = 0;
	g_acc_ready[playerid] = false;
	g_acc_shadow_ok[playerid] = false;
	g_acc_wait_dialog[playerid] = false;
	g_acc_hash[playerid][0] = EOS;
	g_acc_pin_hash[playerid][0] = EOS;
	g_acc_ipkey_hash[playerid][0] = EOS;
}

// Blocking existence check. Only for rare admin / dialog flows, never for per-tick or login paths.
stock bool:Acc_NameExists(const name[])
{
	new query[128];

	mysql_format(g_sql, query, sizeof query, "SELECT `id` FROM `"ACC_TABLE"` WHERE `name` = '%e' LIMIT 1", name);

	new Cache:result = mysql_query(g_sql, query, true);
	new bool:found = (cache_num_rows() > 0);

	cache_delete(result);

	return found;
}

// Copies a string field of PlayerInfo (pDrugsType, pMarriedTo, pCarNumber, ...) into a normal string.
stock Acc_GetString(playerid, pInfo:field, dest[], size = sizeof dest)
{
	new len = 0;

	dest[0] = EOS;

	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		if (g_acc_cols[i][accType] == ACC_STR && g_acc_cols[i][accIdx] == _:field)
		{
			len = g_acc_cols[i][accLen];

			break;
		}
	}

	for (new k = 0; k < len && k < size - 1; k++)
	{
		dest[k] = PlayerInfo[playerid][pInfo:(_:field + k)];

		if (!dest[k])
		{
			break;
		}

		dest[k + 1] = EOS;
	}
}

stock Acc_Rename(accountid, const newname[])
{
	new query[160];

	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `name` = '%e' WHERE `id` = %i", newname, accountid);
	mysql_tquery(g_sql, query);
}

// ---- row <-> PlayerInfo -------------------------------------------------------

// Reads row 0 of the active cache into PlayerInfo[playerid].
stock Acc_Fill(playerid)
{
	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		new idx = g_acc_cols[i][accIdx];

		switch (g_acc_cols[i][accType])
		{
			case ACC_INT:
			{
				new value;

				cache_get_value_name_int(0, g_acc_cols[i][accName], value);
				PlayerInfo[playerid][pInfo:idx] = value;
			}

			case ACC_FLOAT:
			{
				new Float:value;

				cache_get_value_name_float(0, g_acc_cols[i][accName], value);
				PlayerInfo[playerid][pInfo:idx] = _:value;
			}

			case ACC_STR:
			{
				new text[128], len = g_acc_cols[i][accLen];

				cache_get_value_name(0, g_acc_cols[i][accName], text, sizeof text);

				for (new k = 0; k < len; k++)
				{
					PlayerInfo[playerid][pInfo:(idx + k)] = text[k];

					if (!text[k])
					{
						break;
					}
				}

				PlayerInfo[playerid][pInfo:(idx + len - 1)] = EOS;
			}
		}
	}
}

// Remembers the loaded row as "what the database holds".
stock Acc_SyncShadow(playerid)
{
	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		Acc_ShadowCopy(playerid, i);
	}

	g_acc_shadow_ok[playerid] = true;
}

stock Acc_ShadowCopy(playerid, col)
{
	new idx = g_acc_cols[col][accIdx];

	if (g_acc_cols[col][accType] != ACC_STR)
	{
		g_acc_shadow[playerid][pInfo:idx] = PlayerInfo[playerid][pInfo:idx];

		return;
	}

	for (new k = 0; k < g_acc_cols[col][accLen]; k++)
	{
		g_acc_shadow[playerid][pInfo:(idx + k)] = PlayerInfo[playerid][pInfo:(idx + k)];

		if (!PlayerInfo[playerid][pInfo:(idx + k)])
		{
			break;
		}
	}
}

stock bool:Acc_ColumnChanged(playerid, col)
{
	new idx = g_acc_cols[col][accIdx];

	if (g_acc_cols[col][accType] != ACC_STR)
	{
		return (g_acc_shadow[playerid][pInfo:idx] != PlayerInfo[playerid][pInfo:idx]);
	}

	for (new k = 0; k < g_acc_cols[col][accLen]; k++)
	{
		new current = PlayerInfo[playerid][pInfo:(idx + k)];

		if (g_acc_shadow[playerid][pInfo:(idx + k)] != current)
		{
			return true;
		}

		if (!current)
		{
			break;
		}
	}

	return false;
}

// Writes only the columns that differ from the last known database row. full = true writes every column (planned save before a restart).
stock Acc_Save(playerid, bool:full = false)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || g_acc_id[playerid] <= 0)
	{
		return 0;
	}

	new ip[16];

	GetPlayerIp(playerid, ip, sizeof ip);
	PlayerInfo[playerid][pCash] = Cash_Get(playerid);
	GetPlayerHealth(playerid, PlayerInfo[playerid][pHealth]);

	// pLastIp keeps the address of the last visit
	for (new k = 0; k < sizeof ip; k++)
	{
		PlayerInfo[playerid][pInfo:(_:pLastIp + k)] = ip[k];

		if (!ip[k])
		{
			break;
		}
	}

	new bool:everything = (full || !g_acc_shadow_ok[playerid]);
	static bool:changed[ACC_COL_COUNT];
	new count = 0;

	g_acc_query[0] = EOS;
	strcat(g_acc_query, "UPDATE `"ACC_TABLE"` SET ", sizeof g_acc_query);

	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		changed[i] = (everything || Acc_ColumnChanged(playerid, i));

		if (!changed[i])
		{
			continue;
		}

		new part[192], idx = g_acc_cols[i][accIdx];

		switch (g_acc_cols[i][accType])
		{
			case ACC_INT:
			{
				format(part, sizeof part, "%s`%s` = %i", count ? ", " : "", g_acc_cols[i][accName], PlayerInfo[playerid][pInfo:idx]);
			}

			case ACC_FLOAT:
			{
				format(part, sizeof part, "%s`%s` = %f", count ? ", " : "", g_acc_cols[i][accName], Float:PlayerInfo[playerid][pInfo:idx]);
			}

			case ACC_STR:
			{
				new text[128], escaped[260];

				for (new k = 0; k < g_acc_cols[i][accLen]; k++)
				{
					text[k] = PlayerInfo[playerid][pInfo:(idx + k)];

					if (!text[k])
					{
						break;
					}
				}

				text[sizeof text - 1] = EOS;
				mysql_escape_string(text, escaped, sizeof escaped, g_sql);
				format(part, sizeof part, "%s`%s` = '%s'", count ? ", " : "", g_acc_cols[i][accName], escaped);
			}
		}

		strcat(g_acc_query, part, sizeof g_acc_query);
		count++;
	}

	if (!count)
	{
		return 1;
	}

	new tail[48];

	format(tail, sizeof tail, " WHERE `id` = %i", g_acc_id[playerid]);
	strcat(g_acc_query, tail, sizeof g_acc_query);

	if (strlen(g_acc_query) >= ACC_QUERY_SIZE - 64)
	{
		print("[db] account save query is too long, enlarge ACC_QUERY_SIZE");

		return 0;
	}

	// the shadow follows only what was queued; a failed query invalidates it (Acc_OnSaved) so the next save writes everything
	for (new i = 0; i < ACC_COL_COUNT; i++)
	{
		if (changed[i])
		{
			Acc_ShadowCopy(playerid, i);
		}
	}

	g_acc_shadow_ok[playerid] = true;
	mysql_tquery(g_sql, g_acc_query, "Acc_OnSaved", "ii", playerid, g_auth_session[playerid]);

	return 1;
}

public Acc_OnSaved(playerid, session)
{
	if (mysql_errno(g_sql) == 0)
	{
		return 1;
	}

	printf("[db] account save failed, errno %i", mysql_errno(g_sql));

	if (playerid >= 0 && playerid < MAX_PLAYERS && IsPlayerConnected(playerid) && g_auth_session[playerid] == session)
	{
		g_acc_shadow_ok[playerid] = false;
	}

	return 1;
}

// ---- connect-time lookup ----------------------------------------------------------

stock Acc_Lookup(playerid)
{
	new  query[256];

	Acc_Reset(playerid);

	if (g_sql == MYSQL_INVALID_HANDLE)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "База данных недоступна, зайдите позже.");
		DelayKick(playerid);

		return;
	}
	
	printf("[auth] account lookup for %i: '%s'", playerid, PlayerInfo[playerid][pName]); // audit auth trace
	mysql_format(g_sql, query, sizeof query,
		"SELECT `id`, `password_hash`, `admin_pin_hash`, `ip_key_hash` FROM `"ACC_TABLE"` WHERE `name` = '%e' LIMIT 1", PlayerInfo[playerid][pName]);
	mysql_tquery(g_sql, query, "Acc_OnLookup", "ii", playerid, g_auth_session[playerid]);
}

public Acc_OnLookup(playerid, session)
{
	if (playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid) || g_auth_session[playerid] != session)
	{
		return 0;
	}

	g_acc_ready[playerid] = true;
	gPlayerAccount[playerid] = 0;

	if (cache_num_rows() > 0)
	{
		cache_get_value_name_int(0, "id", g_acc_id[playerid]);
		cache_get_value_name(0, "password_hash", g_acc_hash[playerid], BCRYPT_HASH_LENGTH);
		cache_get_value_name(0, "admin_pin_hash", g_acc_pin_hash[playerid], BCRYPT_HASH_LENGTH);
		cache_get_value_name(0, "ip_key_hash", g_acc_ipkey_hash[playerid], BCRYPT_HASH_LENGTH);
		gPlayerAccount[playerid] = 1;
	}

	if (g_acc_wait_dialog[playerid])
	{
		g_acc_wait_dialog[playerid] = false;
		Auth_ShowEntry(playerid);
	}

	return 1;
}

// ---- writes to other (possibly offline) accounts -------------------------------------

// Sets one integer column of a named account. An online owner is updated in memory too,
// otherwise his next autosave would overwrite the change.
stock bool:Acc_SetInt(const name[], const column[], value)
{
	new col = Acc_ColumnIndex(column);

	if (col == -1 || g_acc_cols[col][accType] != ACC_INT)
	{
		return false;
	}

	new online = Acc_FindOnline(name);

	if (online != INVALID_PLAYER_ID && g_acc_id[online] > 0)
	{
		PlayerInfo[online][pInfo:g_acc_cols[col][accIdx]] = value;
	}

	new query[192];

	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `%s` = %i WHERE `name` = '%e'", g_acc_cols[col][accName], value, name);
	mysql_tquery(g_sql, query);

	return true;
}

stock bool:Acc_SetStr(const name[], const column[], const value[])
{
	new col = Acc_ColumnIndex(column);

	if (col == -1 || g_acc_cols[col][accType] != ACC_STR)
	{
		return false;
	}

	new online = Acc_FindOnline(name);

	if (online != INVALID_PLAYER_ID && g_acc_id[online] > 0)
	{
		new idx = g_acc_cols[col][accIdx];

		for (new k = 0; k < g_acc_cols[col][accLen]; k++)
		{
			PlayerInfo[online][pInfo:(idx + k)] = value[k];

			if (!value[k])
			{
				break;
			}
		}

		PlayerInfo[online][pInfo:(idx + g_acc_cols[col][accLen] - 1)] = EOS;
	}

	new query[320];

	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `%s` = '%e' WHERE `name` = '%e'", g_acc_cols[col][accName], value, name);
	mysql_tquery(g_sql, query);

	return true;
}

stock Acc_SetEmail(playerid, const email[])
{
	if (g_acc_id[playerid] <= 0)
	{
		return 0;
	}

	new query[192];

	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `email` = '%e' WHERE `id` = %i", email, g_acc_id[playerid]);
	mysql_tquery(g_sql, query);

	return 1;
}
