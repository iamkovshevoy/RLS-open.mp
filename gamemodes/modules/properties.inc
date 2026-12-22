// audit mysql: houses, businesses, shop businesses and workshops in MySQL (replaces logs/*.cfg).
// Schema: sql/002_properties.sql, seed from the old files: sql/003_properties_seed.sql (both run by hand).
// Column names are snake_case (see g_prop_cols); the enum fields keep their type prefix. `id` is the array index of the record.
// Included right after HouseInfo is declared; needs g_sql from accounts.inc.

#if defined _RLS_PROPERTIES_INC
	#endinput
#endif
#define _RLS_PROPERTIES_INC

enum
{
	PROP_HOUSE,
	PROP_BIZZ,
	PROP_SBIZZ,
	PROP_AVTO,
	PROP_KINDS
}

enum
{
	PROP_INT,
	PROP_FLOAT,
	PROP_STR
}

enum E_PROP_COL
{
	propName[20],
	propKind,
	propType,
	propIdx,
	propLen
}

static const g_prop_cols[][E_PROP_COL] =
{
	{"entrance_x", PROP_HOUSE, PROP_FLOAT, _:hEntranceX, 0},
	{"entrance_y", PROP_HOUSE, PROP_FLOAT, _:hEntranceY, 0},
	{"entrance_z", PROP_HOUSE, PROP_FLOAT, _:hEntranceZ, 0},
	{"exit_x", PROP_HOUSE, PROP_FLOAT, _:hExitX, 0},
	{"exit_y", PROP_HOUSE, PROP_FLOAT, _:hExitY, 0},
	{"exit_z", PROP_HOUSE, PROP_FLOAT, _:hExitZ, 0},
	{"owner", PROP_HOUSE, PROP_STR, _:hOwner, 25},
	{"value", PROP_HOUSE, PROP_INT, _:hValue, 0},
	{"health", PROP_HOUSE, PROP_INT, _:hHealth, 0},
	{"interior", PROP_HOUSE, PROP_INT, _:hInt, 0},
	{"locked", PROP_HOUSE, PROP_INT, _:hLock, 0},
	{"owned", PROP_HOUSE, PROP_INT, _:hOwned, 0},
	{"takings", PROP_HOUSE, PROP_INT, _:hTakings, 0},
	{"vehicle_color_1", PROP_HOUSE, PROP_INT, _:hVehicleColor1, 0},
	{"vehicle_color_2", PROP_HOUSE, PROP_INT, _:hVehicleColor2, 0},
	{"house_class", PROP_HOUSE, PROP_INT, _:hClass, 0},
	{"car_x", PROP_HOUSE, PROP_FLOAT, _:hCarX, 0},
	{"car_y", PROP_HOUSE, PROP_FLOAT, _:hCarY, 0},
	{"car_z", PROP_HOUSE, PROP_FLOAT, _:hCarZ, 0},
	{"car_angle", PROP_HOUSE, PROP_FLOAT, _:hCarAngle, 0},
	{"mats", PROP_HOUSE, PROP_INT, _:hMats, 0},
	{"style", PROP_HOUSE, PROP_INT, _:hStyle, 0},
	{"house_condition", PROP_HOUSE, PROP_INT, _:hCondition, 0},
	{"owned", PROP_BIZZ, PROP_INT, _:bOwned, 0},
	{"owner", PROP_BIZZ, PROP_STR, _:bOwner, 64},
	{"message", PROP_BIZZ, PROP_STR, _:bMessage, 128},
	{"extortion", PROP_BIZZ, PROP_STR, _:bExtortion, 24},
	{"entrance_x", PROP_BIZZ, PROP_FLOAT, _:bEntranceX, 0},
	{"entrance_y", PROP_BIZZ, PROP_FLOAT, _:bEntranceY, 0},
	{"entrance_z", PROP_BIZZ, PROP_FLOAT, _:bEntranceZ, 0},
	{"exit_x", PROP_BIZZ, PROP_FLOAT, _:bExitX, 0},
	{"exit_y", PROP_BIZZ, PROP_FLOAT, _:bExitY, 0},
	{"exit_z", PROP_BIZZ, PROP_FLOAT, _:bExitZ, 0},
	{"buy_price", PROP_BIZZ, PROP_INT, _:bBuyPrice, 0},
	{"entrance_cost", PROP_BIZZ, PROP_INT, _:bEntranceCost, 0},
	{"till", PROP_BIZZ, PROP_INT, _:bTill, 0},
	{"locked", PROP_BIZZ, PROP_INT, _:bLocked, 0},
	{"interior", PROP_BIZZ, PROP_INT, _:bInterior, 0},
	{"products", PROP_BIZZ, PROP_INT, _:bProducts, 0},
	{"till_2", PROP_BIZZ, PROP_INT, _:bTill2, 0},
	{"price", PROP_BIZZ, PROP_INT, _:bPrice, 0},
	{"bar_x", PROP_BIZZ, PROP_FLOAT, _:bBarX, 0},
	{"bar_y", PROP_BIZZ, PROP_FLOAT, _:bBarY, 0},
	{"bar_z", PROP_BIZZ, PROP_FLOAT, _:bBarZ, 0},
	{"mafia", PROP_BIZZ, PROP_INT, _:bMafia, 0},
	{"owned", PROP_SBIZZ, PROP_INT, _:sbOwned, 0},
	{"owner", PROP_SBIZZ, PROP_STR, _:sbOwner, 64},
	{"message", PROP_SBIZZ, PROP_STR, _:sbMessage, 128},
	{"entrance_x", PROP_SBIZZ, PROP_FLOAT, _:sbEntranceX, 0},
	{"entrance_y", PROP_SBIZZ, PROP_FLOAT, _:sbEntranceY, 0},
	{"entrance_z", PROP_SBIZZ, PROP_FLOAT, _:sbEntranceZ, 0},
	{"buy_price", PROP_SBIZZ, PROP_INT, _:sbBuyPrice, 0},
	{"till", PROP_SBIZZ, PROP_INT, _:sbTill, 0},
	{"locked", PROP_SBIZZ, PROP_INT, _:sbLocked, 0},
	{"products", PROP_SBIZZ, PROP_INT, _:sbProducts, 0},
	{"product_price", PROP_SBIZZ, PROP_INT, _:sbProductPrice, 0},
	{"till_2", PROP_SBIZZ, PROP_INT, _:sbTill2, 0},
	{"mafia", PROP_SBIZZ, PROP_INT, _:sbMafia, 0},
	{"owned", PROP_AVTO, PROP_INT, _:abOwned, 0},
	{"owner", PROP_AVTO, PROP_STR, _:abOwner, 64},
	{"message", PROP_AVTO, PROP_STR, _:abMessage, 128},
	{"entrance_x", PROP_AVTO, PROP_FLOAT, _:abEntranceX, 0},
	{"entrance_y", PROP_AVTO, PROP_FLOAT, _:abEntranceY, 0},
	{"entrance_z", PROP_AVTO, PROP_FLOAT, _:abEntranceZ, 0},
	{"exit_x", PROP_AVTO, PROP_FLOAT, _:abExitX, 0},
	{"exit_y", PROP_AVTO, PROP_FLOAT, _:abExitY, 0},
	{"exit_z", PROP_AVTO, PROP_FLOAT, _:abExitZ, 0},
	{"buy_price", PROP_AVTO, PROP_INT, _:abBuyPrice, 0},
	{"world", PROP_AVTO, PROP_INT, _:abWorld, 0},
	{"locked", PROP_AVTO, PROP_INT, _:abLocked, 0},
	{"interior", PROP_AVTO, PROP_INT, _:abInterior, 0},
	{"rent", PROP_AVTO, PROP_INT, _:abRent, 0},
	{"till", PROP_AVTO, PROP_INT, _:abTill, 0},
	{"pic_x", PROP_AVTO, PROP_FLOAT, _:abPicX, 0},
	{"pic_y", PROP_AVTO, PROP_FLOAT, _:abPicY, 0},
	{"pic_z", PROP_AVTO, PROP_FLOAT, _:abPicZ, 0},
	{"salary", PROP_AVTO, PROP_INT, _:abSalary, 0},
	{"workers", PROP_AVTO, PROP_INT, _:abWorkers, 0},
	{"visits", PROP_AVTO, PROP_INT, _:abVisits, 0},
	{"places", PROP_AVTO, PROP_INT, _:abPlaces, 0}
};

#define PROP_COL_COUNT (sizeof g_prop_cols)
#define PROP_QUERY_SIZE (2560)

static g_prop_query[PROP_QUERY_SIZE];
static g_prop_values[PROP_QUERY_SIZE];
static g_prop_fp[PROP_KINDS][690]; // fingerprint of the last stored state, 0 = never stored

stock Prop_Table(kind, dest[], size)
{
	switch (kind)
	{
		case PROP_HOUSE: format(dest, size, "houses");
		case PROP_BIZZ: format(dest, size, "businesses");
		case PROP_SBIZZ: format(dest, size, "shop_businesses");
		case PROP_AVTO: format(dest, size, "workshops");
		default: dest[0] = EOS;
	}
}

stock Prop_Count(kind)
{
	switch (kind)
	{
		case PROP_HOUSE: return sizeof(HouseInfo);
		case PROP_BIZZ: return sizeof(BizzInfo);
		case PROP_SBIZZ: return sizeof(SBizzInfo);
		case PROP_AVTO: return sizeof(AvtoInfo);
	}

	return 0;
}

stock Prop_Cell(kind, row, idx)
{
	switch (kind)
	{
		case PROP_HOUSE: return HouseInfo[row][hInfo:idx];
		case PROP_BIZZ: return BizzInfo[row][bInfo:idx];
		case PROP_SBIZZ: return SBizzInfo[row][sbInfo:idx];
		case PROP_AVTO: return AvtoInfo[row][abInfo:idx];
	}

	return 0;
}

stock Prop_SetCell(kind, row, idx, value)
{
	switch (kind)
	{
		case PROP_HOUSE: HouseInfo[row][hInfo:idx] = value;
		case PROP_BIZZ: BizzInfo[row][bInfo:idx] = value;
		case PROP_SBIZZ: SBizzInfo[row][sbInfo:idx] = value;
		case PROP_AVTO: AvtoInfo[row][abInfo:idx] = value;
	}
}

stock Prop_Fingerprint(kind, row)
{
	new fp = 17;

	for (new c = 0; c < PROP_COL_COUNT; c++)
	{
		if (g_prop_cols[c][propKind] != kind)
		{
			continue;
		}

		new idx = g_prop_cols[c][propIdx];

		if (g_prop_cols[c][propType] != PROP_STR)
		{
			fp = fp * 31 + Prop_Cell(kind, row, idx);

			continue;
		}

		for (new k = 0; k < g_prop_cols[c][propLen]; k++)
		{
			new ch = Prop_Cell(kind, row, idx + k);

			fp = fp * 31 + ch;

			if (!ch)
			{
				break;
			}
		}
	}

	return (fp == 0) ? 1 : fp; // 0 is reserved for "never stored"
}

// Blocking load of one table. Used only while the gamemode starts, the rest of the init needs the data.
stock Prop_Load(kind)
{
	if (g_sql == MYSQL_INVALID_HANDLE)
	{
		return 0;
	}

	new table[24];
	static query[1024], names[900];

	names[0] = EOS;
	Prop_Table(kind, table, sizeof table);

	for (new c = 0; c < PROP_COL_COUNT; c++)
	{
		if (g_prop_cols[c][propKind] == kind)
		{
			new part[32];

			format(part, sizeof part, ", `%s`", g_prop_cols[c][propName]);
			strcat(names, part, sizeof names);
		}
	}

	format(query, sizeof query, "SELECT `id`%s FROM `%s` ORDER BY `id`", names, table);

	new Cache:result = mysql_query(g_sql, query, true);
	new rows = cache_num_rows(), loaded = 0;

	for (new r = 0; r < rows; r++)
	{
		new row = -1;

		cache_get_value_name_int(r, "id", row);

		if (row < 0 || row >= Prop_Count(kind))
		{
			continue;
		}

		for (new c = 0; c < PROP_COL_COUNT; c++)
		{
			if (g_prop_cols[c][propKind] != kind)
			{
				continue;
			}

			new idx = g_prop_cols[c][propIdx];

			switch (g_prop_cols[c][propType])
			{
				case PROP_INT:
				{
					new value;

					cache_get_value_name_int(r, g_prop_cols[c][propName], value);
					Prop_SetCell(kind, row, idx, value);
				}

				case PROP_FLOAT:
				{
					new Float:value;

					cache_get_value_name_float(r, g_prop_cols[c][propName], value);
					Prop_SetCell(kind, row, idx, _:value);
				}

				case PROP_STR:
				{
					new text[128], len = g_prop_cols[c][propLen];

					cache_get_value_name(r, g_prop_cols[c][propName], text, sizeof text);

					for (new k = 0; k < len; k++)
					{
						Prop_SetCell(kind, row, idx + k, text[k]);

						if (!text[k])
						{
							break;
						}
					}

					Prop_SetCell(kind, row, idx + len - 1, EOS);
				}
			}
		}

		g_prop_fp[kind][row] = Prop_Fingerprint(kind, row);
		loaded++;
	}

	cache_delete(result);
	printf("[db] %s: loaded %i of %i rows", table, loaded, Prop_Count(kind));

	return loaded;
}

// Writes records that changed since the last save (or all of them if force is set).
stock Prop_Save(bool:force = false)
{
	if (g_sql == MYSQL_INVALID_HANDLE)
	{
		return 0;
	}

	new written = 0;

	for (new kind = 0; kind < PROP_KINDS; kind++)
	{
		new table[24], count = Prop_Count(kind);

		Prop_Table(kind, table, sizeof table);

		for (new row = 0; row < count; row++)
		{
			new fp = Prop_Fingerprint(kind, row);

			if (!force && g_prop_fp[kind][row] == fp)
			{
				continue;
			}

			static names[600];

			g_prop_values[0] = EOS;
			names[0] = EOS;

			for (new c = 0; c < PROP_COL_COUNT; c++)
			{
				if (g_prop_cols[c][propKind] != kind)
				{
					continue;
				}

				static part[320];

				new idx = g_prop_cols[c][propIdx];

				format(part, sizeof part, ", `%s`", g_prop_cols[c][propName]);
				strcat(names, part, sizeof names);

				switch (g_prop_cols[c][propType])
				{
					case PROP_INT:
					{
						format(part, sizeof part, ", %i", Prop_Cell(kind, row, idx));
					}

					case PROP_FLOAT:
					{
						format(part, sizeof part, ", %f", Float:Prop_Cell(kind, row, idx));
					}

					case PROP_STR:
					{
						static text[128], escaped[260];

						text[0] = EOS;
						text[sizeof text - 1] = EOS;

						for (new k = 0; k < g_prop_cols[c][propLen] && k < sizeof text - 1; k++)
						{
							text[k] = Prop_Cell(kind, row, idx + k);

							if (!text[k])
							{
								break;
							}
						}

						mysql_escape_string(text, escaped, sizeof escaped, g_sql);
						format(part, sizeof part, ", '%s'", escaped);
					}
				}

				strcat(g_prop_values, part, sizeof g_prop_values);
			}

			if (strlen(g_prop_values) + strlen(names) + 80 >= PROP_QUERY_SIZE)
			{
				print("[db] property query is too long, enlarge PROP_QUERY_SIZE");

				continue;
			}

			format(g_prop_query, sizeof g_prop_query, "REPLACE INTO `%s` (`id`%s) VALUES (%i%s)", table, names, row, g_prop_values);
			mysql_tquery(g_sql, g_prop_query);
			g_prop_fp[kind][row] = fp;
			written++;
		}
	}

	return written;
}
