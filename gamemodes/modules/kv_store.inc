// audit mysql: small server-wide storages in MySQL: named integers (materials, faction / mafia banks, zone owners)
// and gang zone rectangles. Replaces materials.ini, FracBank.cfg, LoadBankMafia.cfg, gangzones.cfg, richzone.ini.
// Schema: sql/004_storage.sql, seed from the old files: sql/005_storage_seed.sql (both run by hand).

#if defined _RLS_KV_STORE_INC
	#endinput
#endif
#define _RLS_KV_STORE_INC

#define STORE_TABLE "server_values"
#define GZ_TABLE "gang_zones"

// Blocking read, used only while the gamemode starts. The variable keeps its value if the key is missing.
stock Store_GetInt(const key[], &value)
{
	if (g_sql == MYSQL_INVALID_HANDLE)
	{
		return 0;
	}

	new query[160];

	mysql_format(g_sql, query, sizeof query, "SELECT `value` FROM `"STORE_TABLE"` WHERE `name` = '%e' LIMIT 1", key);

	new Cache:result = mysql_query(g_sql, query, true), bool:found = (cache_num_rows() > 0);

	if (found)
	{
		cache_get_value_name_int(0, "value", value);
	}

	cache_delete(result);

	return found;
}

stock Store_SetInt(const key[], value)
{
	if (g_sql == MYSQL_INVALID_HANDLE)
	{
		return 0;
	}

	new query[192];

	mysql_format(g_sql, query, sizeof query,
		"INSERT INTO `"STORE_TABLE"` (`name`, `value`) VALUES ('%e', %i) ON DUPLICATE KEY UPDATE `value` = VALUES(`value`)", key, value);
	mysql_tquery(g_sql, query);

	return 1;
}
