// commands: shared
#if defined _RLS_CMD_SHARED_INC
	#endinput
#endif
#define _RLS_CMD_SHARED_INC

#define CMD_INFO_LASTVISIT (0)

#define CMD_INFO_LASTIP    (1)

#define CMD_INFO_REGIP     (2)

forward CMD_OnAccountInfo(playerid, session, kind);

new const Float:g_int_table[135][4] =
{
	{-25.884499, -185.868988, 1003.549988, 17.0},
	{6.091180, -29.271898, 1003.549988, 10.0},
	{-30.946699, -89.609596, 1003.549988, 18.0},
	{-25.132599, -139.066986, 1003.549988, 16.0},
	{-27.312300, -29.277599, 1003.549988, 4.0},
	{-26.691599, -55.714897, 1003.549988, 6.0},
	{-1827.147338, 7.207418, 1061.143554, 14.0},
	{2.384830, 33.103397, 1199.849976, 1.0},
	{315.856170, 1024.496459, 1949.797363, 9.0},
	{286.148987, -40.644398, 1001.569946, 1.0},
	{286.800995, -82.547600, 1001.539978, 4.0},
	{296.919983, -108.071999, 1001.569946, 6.0},
	{314.820984, -141.431992, 999.661987, 7.0},
	{316.524994, -167.706985, 999.661987, 6.0},
	{302.292877, -143.139099, 1004.062500, 7.0},
	{235.508994, 1189.169897, 1080.339966, 3.0},
	{225.756989, 1240.000000, 1082.149902, 2.0},
	{223.043991, 1289.259888, 1082.199951, 1.0},
	{225.630997, 1022.479980, 1084.069946, 7.0},
	{295.138977, 1474.469971, 1080.519897, 15.0},
	{328.493988, 1480.589966, 1084.449951, 15.0},
	{385.803986, 1471.769897, 1080.209961, 15.0},
	{375.971985, 1417.269897, 1081.409912, 15.0},
	{490.810974, 1401.489990, 1080.339966, 2.0},
	{447.734985, 1400.439941, 1084.339966, 2.0},
	{227.722992, 1114.389893, 1081.189941, 5.0},
	{260.983978, 1286.549927, 1080.299927, 4.0},
	{221.666992, 1143.389893, 1082.679932, 4.0},
	{27.132700, 1341.149902, 1084.449951, 10.0},
	{-262.601990, 1456.619995, 1084.449951, 4.0},
	{22.778299, 1404.959961, 1084.449951, 5.0},
	{140.278000, 1368.979980, 1083.969971, 5.0},
	{234.045990, 1064.879883, 1084.309937, 6.0},
	{-68.294098, 1353.469971, 1080.279907, 6.0},
	{-285.548981, 1470.979980, 1084.449951, 15.0},
	{-42.581997, 1408.109985, 1084.449951, 8.0},
	{83.345093, 1324.439941, 1083.889893, 9.0},
	{260.941986, 1238.509888, 1084.259888, 9.0},
	{1038.509888, -0.663752, 1001.089966, 3.0},
	{446.622986, 509.318970, 1001.419983, 12.0},
	{2216.339844, -1150.509888, 1025.799927, 15.0},
	{833.818970, 7.418000, 1004.179993, 3.0},
	{-100.325996, -22.816500, 1000.741943, 3.0},
	{964.376953, 2157.329834, 1011.019958, 1.0},
	{-2239.569824, 130.020996, 1035.419922, 6.0},
	{662.641601, -571.398803, 16.343263, 0.0},
	{614.581420, -23.066856, 1004.781250, 1.0},
	{612.508605, -129.236114, 1001.992187, 3.0},
	{-1786.603759, 1215.553466, 28.531250, 0.0},
	{-2048.605957, 162.093444, 28.835937, 1.0},
	{2170.284, 1618.629, 999.9766, 1.0},
	{1889.975, 1018.055, 31.88281, 10.0},
	{-2158.719971, 641.287964, 1052.369995, 1.0},
	{1133.069946, -9.573059, 1000.750000, 12.0},
	{207.737991, -109.019997, 1005.269958, 15.0},
	{204.332993, -166.694992, 1000.578979, 14.0},
	{207.054993, -138.804993, 1003.519958, 3.0},
	{203.778000, -48.492397, 1001.799988, 1.0},
	{226.293991, -7.431530, 1002.259949, 5.0},
	{161.391006, -93.159156, 1001.804687, 18.0},
	{493.390991, -22.722799, 1000.686951, 17.0},
	{501.980988, -69.150200, 998.834961, 11.0},
	{-227.028000, 1401.229980, 27.769798, 18.0},
	{460.099976, -88.428497, 999.621948, 4.0},
	{454.973950, -110.104996, 999.717957, 5.0},
	{452.489990, -18.179699, 1001.179993, 1.0},
	{681.474976, -451.150970, -25.616798, 1.0},
	{366.923980, -72.929359, 1001.507812, 10.0},
	{365.672974, -10.713200, 1001.869995, 9.0},
	{372.351990, -131.650986, 1001.449951, 5.0},
	{377.098999, -192.439987, 1000.643982, 17.0},
	{244.411987, 305.032990, 999.231995, 1.0},
	{271.884979, 306.631989, 999.325989, 2.0},
	{291.282990, 310.031982, 999.154968, 3.0},
	{302.181000, 300.722992, 999.231995, 4.0},
	{322.197998, 302.497986, 999.231995, 5.0},
	{346.870025, 309.259033, 999.155700, 6.0},
	{-959.873962, 1952.000000, 9.044310, 17.0},
	{388.871979, 173.804993, 1008.389954, 3.0},
	{220.4109, 1862.277, 13.147, 0.0},
	{772.112000, -3.898650, 1000.687988, 5.0},
	{774.213989, -48.924297, 1000.687988, 6.0},
	{773.579956, -77.096695, 1000.687988, 7.0},
	{1527.229980, -11.574499, 1002.269958, 3.0},
	{1523.509888, -47.821198, 1002.269958, 2.0},
	{2496.049805, -1693.929932, 1014.750000, 3.0},
	{1263.079956, -785.308960, 1091.959961, 5.0},
	{1291.725341, -788.319885, 96.460937, 0.0},
	{516.650, -18.611898, 1001.459961, 3.0},
	{2464.109863, -1698.659912, 1013.509949, 2.0},
	{2526.459961, -1679.089966, 1015.500000, 1.0},
	{2543.659912, -1303.629883, 1025.069946, 2.0},
	{1212.019897, -28.663099, 1001.089966, 3.0},
	{744.542969, 1437.669922, 1102.739990, 6.0},
	{1204.809937, -11.586800, 1001.089966, 2.0},
	{1204.809937, 13.586800, 1001.089966, 2.0},
	{940.921997, -17.007000, 1001.179993, 3.0},
	{964.106995, -53.205498, 1001.179993, 3.0},
	{-2661.009766, 1415.739990, 923.305969, 3.0},
	{-2637.449951, 1404.629883, 906.457947, 3.0},
	{-735.5619504, 484.351318, 1371.952270, 1.0},
	{-794.8064, 491.6866, 1376.195, 1.0},
	{-835.2504, 500.9161, 1358.305, 1.0},
	{-813.431518, 533.231079, 1390.782958, 1.0},
	{2350.339844, -1181.649902, 1028.000000, 5.0},
	{2807.619873, -1171.899902, 1025.579956, 8.0},
	{318.564972, 1118.209961, 1083.979980, 5.0},
	{1412.639893, -1.787510, 1000.931946, 1.0},
	{1302.519897, -1.787510, 1000.931946, 18.0},
	{2522.0, -1673.383911, 14.8, 0.0},
	{-219.322601, 1410.444824, 27.773437, 18.0},
	{2324.419922, -1147.539917, 1050.719971, 12.0},
	{-972.4957, 1060.983, 1358.914, 10.0},
	{411.625977, -21.433298, 1001.799988, 2.0},
	{418.652985, -82.639793, 1001.959961, 3.0},
	{412.021973, -52.649899, 1001.959961, 12.0},
	{-204.439987, -26.453999, 1002.299988, 16.0},
	{-204.439987, -8.469600, 1002.299988, 17.0},
	{-204.439987, -43.652496, 1002.299988, 3.0},
	{246.783997, 63.900200, 1003.639954, 6.0},
	{246.375992, 109.245995, 1003.279968, 10.0},
	{288.745972, 169.350998, 1007.179993, 3.0},
	{1494.429932, 1305.629883, 1093.289917, 3.0},
	{-2029.719971, -115.067993, 1035.169922, 3.0},
	{420.484985, 2535.589844, 10.020289, 10.0},
	{-2184.751464, 2413.111816, 5.156250, 0.0},
	{-1397.782470, -203.723114, 1051.346801, 7.0},
	{-1398.103515, 933.445434, 1041.531250, 15.0},
	{-1428.809448, -663.595886, 1060.219848, 4.0},
	{-1486.861816, 1642.145996, 1060.671875, 14.0},
	{-1401.830000, 107.051300, 1032.273000, 1.0},
	{1382.615600, 2184.345703, 11.023437, 0.0},
	{297.9414, -64.3876, 1001.5156, 4.0},
	{302.1602, -164.7588, 999.6105, 6.0},
	{614.31, -125.22, 997.99, 3.0}
};

// ---- offline account edits (MySQL accounts) -------------------------------------

// True if the nick is well formed and the account exists. Tells the admin otherwise.
stock bool:CMD_AccountExists(playerid, const acct[])
{
	if (!CMD_IsValidNick(acct) || !Acc_NameExists(acct))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Аккаунт не найден.");

		return false;
	}

	return true;
}

// Asks the database for a few facts about an account (works for offline players too).
stock CMD_QueryAccountInfo(playerid, const acct[], kind)
{
	new query[256];

	mysql_format(g_sql, query, sizeof query,
		"SELECT `name`, `bound_ip`, `reg_ip`, `last_login_day`, `last_login_month`, `last_login_hour`, `last_login_minute` FROM `"ACC_TABLE"` WHERE `name` = '%e' LIMIT 1", acct);
	mysql_tquery(g_sql, query, "CMD_OnAccountInfo", "iii", playerid, g_auth_session[playerid], kind);
}

public CMD_OnAccountInfo(playerid, session, kind)
{
	if (!Auth_SessionOk(playerid, session))
	{
		return 0;
	}

	if (cache_num_rows() < 1)
	{
		return SendClientMessage(playerid, COLOR_RED, "Аккаунт не найден!");
	}

	new
		name[MAX_PLAYER_NAME],
		value[32],
		day,
		month,
		hour,
		minute;

	cache_get_value_name(0, "name", name, sizeof name);

	switch (kind)
	{
		case CMD_INFO_LASTVISIT:
		{
			cache_get_value_name_int(0, "last_login_day", day);
			cache_get_value_name_int(0, "last_login_month", month);
			cache_get_value_name_int(0, "last_login_hour", hour);
			cache_get_value_name_int(0, "last_login_minute", minute);
			SendClientMessage(playerid, COLOR_GREEN, "Последний раз %s заходил(а) %02i.%02i в %02i:%02i", name, day, month, hour, minute);
		}

		case CMD_INFO_LASTIP:
		{
			cache_get_value_name(0, "bound_ip", value, sizeof value);
			SendClientMessage(playerid, COLOR_BLUE, "Ник: %s | IP: %s", name, value);
		}

		case CMD_INFO_REGIP:
		{
			cache_get_value_name(0, "reg_ip", value, sizeof value);
			SendClientMessage(playerid, COLOR_REDD, "Регистрационный IP:");
			SendClientMessage(playerid, COLOR_BLUE, "Ник: %s | IP: %s", name, value);
		}
	}

	return 1;
}

// audit cmd-migration: faction commands, batch 2 - gang / news / mafia banks and the city treasury
// One table drives every bank command, so a new faction bank is one more row (see g_bank_list).
#define BANK_MAX_AMOUNT (100000000)

enum
{
	BANK_FRAC,
	BANK_MAFIA
}

enum E_BANK_ROW
{
	bankFaction,
	bankKind,
	bankSlot,
	bankLabel[24],
	bankWithdrawRank // rank in the faction that may withdraw; -1 = leaders only (pLeader == faction)
}

new const g_bank_list[][E_BANK_ROW] =
{
	{12, BANK_FRAC, _:fBallas, "банды Ballas", 10},
	{13, BANK_FRAC, _:fVagos, "банды Vagos", 11},
	{15, BANK_FRAC, _:fGrove, "банды Grove", 10},
	{17, BANK_FRAC, _:fAztek, "банды Aztec", 10},
	{18, BANK_FRAC, _:fRifa, "банды Rifa", 10},
	{9, BANK_FRAC, _:fSfnews, "SF NEWS", 6},
	{16, BANK_FRAC, _:fLsnews, "LS NEWS", 6},
	{20, BANK_FRAC, _:fLvnews, "LV NEWS", 6},
	{6, BANK_MAFIA, _:nYakuza, "мафии Yakuza", 10},
	{14, BANK_MAFIA, _:nRm, "Русской мафии", 8},
	{5, BANK_MAFIA, _:nLcn, "мафии LCN", 10},
	{7, BANK_FRAC, _:fKazna, "казны Мэрии", -1}
};

Bank_Find(faction)
{
	for (new i = 0; i < sizeof g_bank_list; i++)
	{
		if (g_bank_list[i][bankFaction] == faction)
		{
			return i;
		}
	}

	return -1;
}

// Row of the player's own bank: by membership first, then by leadership (same order as IsACop-style checks).
Bank_FindFor(playerid)
{
	new row = Bank_Find(PlayerInfo[playerid][pMember]);

	if (row == -1)
	{
		row = Bank_Find(PlayerInfo[playerid][pLeader]);
	}

	return row;
}

Bank_Get(row)
{
	if (g_bank_list[row][bankKind] == BANK_MAFIA)
	{
		return MafiaBank[0][nInfo:g_bank_list[row][bankSlot]];
	}

	return FracBank[0][fInfo:g_bank_list[row][bankSlot]];
}

Bank_Add(row, amount)
{
	if (g_bank_list[row][bankKind] == BANK_MAFIA)
	{
		MafiaBank[0][nInfo:g_bank_list[row][bankSlot]] += amount;
		SaveBankMafia();

		return 1;
	}

	FracBank[0][fInfo:g_bank_list[row][bankSlot]] += amount;
	SaveBankFrac();

	return 1;
}

Bank_Show(playerid, bool:treasury)
{
	new row = Bank_FindFor(playerid);

	if (row == -1 || (g_bank_list[row][bankWithdrawRank] == -1) != treasury)
	{
		return 1;
	}

	new msg[96];

	if (treasury)
	{
		SendClientMessage(playerid, COLOR_WHITE, "В казне: %i вирт", Bank_Get(row));

		return 1;
	}

	format(msg, sizeof msg, "В банке %s: %i вирт", g_bank_list[row][bankLabel], Bank_Get(row));

	return SendClientMessage(playerid, 0x6495EDFF, "%s", msg);
}

Bank_Withdraw(playerid, amount)
{
	new row = Bank_Find(PlayerInfo[playerid][pMember]);

	if (row == -1 && PlayerInfo[playerid][pLeader] > 0)
	{
		row = Bank_Find(PlayerInfo[playerid][pLeader]);
	}

	if (row == -1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	new need = g_bank_list[row][bankWithdrawRank];

	if (need == -1 ? PlayerInfo[playerid][pLeader] != g_bank_list[row][bankFaction] : (PlayerInfo[playerid][pMember] != g_bank_list[row][bankFaction] || PlayerInfo[playerid][pRank] != need))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	new msg[96], balance = Bank_Get(row);

	if (balance <= 0)
	{
		format(msg, sizeof msg, "В банке %s нет денег", g_bank_list[row][bankLabel]);

		return SendClientMessage(playerid, COLOR_GREY, "%s", msg);
	}

	if (amount < 1 || amount > BANK_MAX_AMOUNT)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неправильный количество денег!");
	}

	if (balance < amount)
	{
		format(msg, sizeof msg, "В банке %s нет столько денег", g_bank_list[row][bankLabel]);

		return SendClientMessage(playerid, COLOR_GREY, "%s", msg);
	}

	Bank_Add(row, -amount);
	Cash_Add(playerid, amount);
	format(msg, sizeof msg, "Вы сняли с банка %s: %i вирт", g_bank_list[row][bankLabel], amount);

	return SendClientMessage(playerid, 0x6495EDFF, "%s", msg);
}

// called from the OnPlayerDisconnect hook in modules/auth_bcrypt.inc (y_hooks cannot hook one callback twice in this build)
stock Heal_OnDisconnect(playerid)
{
	// an open heal offer is dropped when either side leaves
	HealOffer[playerid] = INVALID_PLAYER_ID;
	HealPrice[playerid] = 0;

	foreach (new i : Player)
	{
		if (HealOffer[i] == playerid)
		{
			HealOffer[i] = INVALID_PLAYER_ID;
			HealPrice[i] = 0;
			Dialog_Close(i, "HealOffer");
		}
	}

	return 1;
}

// audit cmd-migration: faction commands, batch 4 - mafia (LCN 5, Yakuza 6, Russian mafia 14)
#define CMD_FRAC_MAFIA (CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))

#define CMD_FRAC_NEWS (CMD_FRAC(9) | CMD_FRAC(16) | CMD_FRAC(20))

// audit cmd-migration: general commands, batch 1 - chat and info
new const g_month_names[12][] =
{
	"January", "February", "March", "April", "May", "June",
	"July", "August", "September", "October", "November", "December"
};

// Number of digit groups below 255 in the text (IP-like spam detector used by /o).
stock Chat_CountNumbers(const text[])
{
	new
		count,
		pos,
		len = strlen(text);

	while (pos < len)
	{
		if (text[pos] >= '0' && text[pos] <= '9')
		{
			new start = pos;

			while (pos < len && text[pos] >= '0' && text[pos] <= '9')
			{
				pos++;
			}

			if (pos - start <= 3 && strval(text[start]) < 255)
			{
				count++;
			}

			continue;
		}

		pos++;
	}

	return count;
}

stock bool:Chat_HasLink(const text[])
{
	return strfind(text, "www", true) != -1 || strfind(text, ".ru", true) != -1
		|| strfind(text, ".net", true) != -1 || strfind(text, ".com", true) != -1 || strfind(text, "http", true) != -1;
}

// Finds a business whose bar/counter is within radius of the player and returns its index (-1 if none).
stock Menu_FindBar(playerid, Float:radius)
{
	for (new i = 0; i < sizeof(BizzInfo); i++)
	{
		if (PlayerToPoint(radius, playerid, BizzInfo[i][bBarX], BizzInfo[i][bBarY], BizzInfo[i][bBarZ]))
		{
			return i;
		}
	}

	return -1;
}

// audit cmd-migration: general commands, batch 6 - rewritten from bridge style
new const Float:g_hotdog_stand[6][3] =
{
	{1144.8342, -1756.9113, 13.6446},
	{1145.2543, -1754.4446, 13.6446},
	{1414.2671, -1717.9924, 13.5469},
	{1470.9401, -1675.2782, 13.5469},
	{1476.6941, -1675.3403, 13.5469},
	{2182.4678, -2269.3660, 14.3718}
};

// audit cmd-migration: general commands, batch 8 - police, taxi, documents

// Organization names indexed by faction number (0 = civilian)
new const g_org_name[25][] =
{
	"Гражданин", "LSPD", "ФБР", "[Авианосец]", "МЧС Сан Фиерро", "LCN", "Yakuza", "Мэрия", "Casino Rich", "SF NEWS",
	"SFPD", "Инструкторы", "The Ballas Gang", "Los Santos Vagos Gang", "Russian Mafia", "Grove Street Gang", "LS NEWS",
	"Varios Los Aztecas Gang", "The Rifa Gang", "[Зона 51]", "Неизвестно", "LVPD", "МЧС Лос Сантос", "Хитманы", "Street Rasers"
};

// Jail cells: 0 = LSPD, 1 = SFPD, 2 = LVPD
new const Float:g_jail_door[3][3] =
{
	{268.3327, 77.8972, 1001.0391},
	{218.2263, 114.9286, 999.0156},
	{198.3940, 157.9389, 1003.0234}
};

new const Float:g_jail_cell[3][4] =
{
	{264.1425, 77.4712, 1001.0391, 263.0160},
	{219.5400, 109.9767, 999.0156, 1.0},
	{198.3642, 161.8103, 1003.0300, 1.0}
};

// Shared check for "show document to a nearby player" commands; returns the target or INVALID_PLAYER_ID.
Doc_Target(playerid, const params[], const usage[], Float:radius = 8.0)
{
	new targetid;

	if (sscanf(params, "u", targetid) || targetid == INVALID_PLAYER_ID)
	{
		SendClientMessage(playerid, COLOR_WHITE, "%s", usage);

		return INVALID_PLAYER_ID;
	}

	if (!IsPlayerConnected(targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");

		return INVALID_PLAYER_ID;
	}

	if (!ProxDetectorS(radius, playerid, targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "Вы слишком далеко!");

		return INVALID_PLAYER_ID;
	}

	return targetid;
}

new const g_leader_title[25][] =
{
	"", "LSPD", "ФБР", "Армия: Авианосец", "МЧС Сан Фиерро", "LCN", "Yakuza", "Мэрия", "Casino Rich", "SF News",
	"SFPD", "Инструкторы", "The Ballas ", "The Vagos", "Русская мафия", "The Grove", "LS News", "The Aztecas", "The Rifa",
	"Армия: Зона 51", "LV News", "LVPD", "МЧС Лос Сантос", "Хитман", "Street Rasers"
};

// audit cmd-migration: general commands, batch 14 - car sale

// Vehicle model -> sale price (the player gets this amount)
new const g_car_sale[][2] =
{
	{400, 65000},
	{404, 50000},
	{436, 50000},
	{439, 75000},
	{458, 60000},
	{466, 55000},
	{475, 95000},
	{478, 50000},
	{479, 55000},
	{492, 70000},
	{516, 70000},
	{517, 75000},
	{518, 85000},
	{526, 55000},
	{527, 50000},
	{542, 60000},
	{543, 50000},
	{546, 70000},
	{547, 55000},
	{549, 60000},
	{567, 100000},
	{419, 400000},
	{421, 415000},
	{445, 405000},
	{489, 440000},
	{491, 400000},
	{533, 410000},
	{554, 420000},
	{555, 500000},
	{561, 405000},
	{579, 465000},
	{580, 500000},
	{589, 350000},
	{603, 400000},
	{418, 350000},
	{461, 500000},
	{581, 500000},
	{586, 400000},
	{401, 170000},
	{405, 200000},
	{412, 175000},
	{422, 155000},
	{426, 210000},
	{467, 185000},
	{474, 185000},
	{496, 240000},
	{507, 225000},
	{529, 220000},
	{536, 200000},
	{540, 165000},
	{550, 240000},
	{551, 240000},
	{566, 175000},
	{575, 230000},
	{576, 175000},
	{585, 175000},
	{600, 210000},
	{402, 1500000},
	{411, 1500000},
	{415, 1500000},
	{429, 1500000},
	{451, 2000000},
	{506, 1500000},
	{541, 2000000},
	{522, 1500000},
	{434, 1600000},
	{477, 950000},
	{480, 1000000},
	{535, 850000},
	{545, 700000},
	{558, 850000},
	{559, 900000},
	{560, 895000},
	{562, 900000},
	{565, 900000},
	{587, 900000},
	{602, 800000},
	{521, 800000},
	{463, 800000},
	{468, 700000}
};

// current model, next model, virtual world group (0 = world, 1 = world1, 2 = world2), cost
new const g_showroom[][4] =
{
	{400, 404, 0, 320000},
	{404, 436, 0, 100000},
	{436, 439, 0, 150000},
	{439, 458, 0, 120000},
	{458, 466, 0, 110000},
	{466, 475, 0, 190000},
	{475, 478, 0, 100000},
	{478, 479, 0, 110000},
	{479, 492, 0, 140000},
	{492, 516, 0, 140000},
	{516, 517, 0, 150000},
	{517, 518, 0, 170000},
	{518, 526, 0, 110000},
	{526, 527, 0, 100000},
	{527, 542, 0, 120000},
	{542, 543, 0, 100000},
	{543, 546, 0, 140000},
	{546, 547, 0, 110000},
	{547, 549, 0, 120000},
	{549, 567, 0, 200000},
	{567, 400, 0, 130000},
	{419, 421, 1, 300000},
	{421, 445, 1, 310000},
	{445, 489, 1, 380000},
	{489, 491, 1, 300000},
	{491, 533, 1, 320000},
	{533, 534, 1, 360000},
	{534, 554, 1, 440000},
	{554, 555, 1, 500000},
	{555, 561, 1, 490000},
	{561, 579, 1, 445000},
	{579, 580, 1, 400000},
	{580, 589, 1, 370000},
	{589, 603, 1, 350000},
	{603, 418, 1, 300000},
	{418, 461, 1, 400000},
	{461, 581, 1, 450000},
	{581, 586, 1, 400000},
	{586, 401, 1, 340000},
	{401, 405, 1, 400000},
	{405, 412, 1, 390000},
	{412, 422, 1, 310000},
	{422, 426, 1, 420000},
	{426, 467, 1, 390000},
	{467, 474, 1, 370000},
	{474, 496, 1, 480000},
	{496, 507, 1, 450000},
	{507, 529, 1, 440000},
	{529, 536, 1, 400000},
	{536, 540, 1, 330000},
	{540, 550, 1, 480000},
	{550, 551, 1, 480000},
	{551, 566, 1, 340000},
	{566, 575, 1, 460000},
	{575, 576, 1, 350000},
	{576, 585, 1, 360000},
	{585, 600, 1, 420000},
	{600, 419, 1, 300000},
	{402, 411, 2, 3900000},
	{411, 415, 2, 3700000},
	{415, 429, 2, 3600000},
	{429, 451, 2, 4000000},
	{451, 506, 2, 3400000},
	{506, 541, 2, 4000000},
	{541, 522, 2, 3100000},
	{522, 434, 2, 3200000},
	{434, 477, 2, 1900000},
	{477, 480, 2, 2000000},
	{480, 535, 2, 1600000},
	{535, 545, 2, 1550000},
	{545, 558, 2, 1700000},
	{558, 559, 2, 1800000},
	{559, 560, 2, 1850000},
	{560, 562, 2, 1800000},
	{562, 565, 2, 1750000},
	{565, 587, 2, 1750000},
	{587, 602, 2, 1600000},
	{602, 521, 2, 1500000},
	{521, 463, 2, 1600000},
	{463, 468, 2, 1500000},
	{468, 402, 2, 3200000}
};

new const g_showroom_name[][20] =
{
	"PERENNIAL",
	"PREVION",
	"STALLION",
	"SOLAIR",
	"GLENDALE",
	"SABRE",
	"WALTON",
	"REGINA",
	"GREENWOOD",
	"NEBULA",
	"MAJESTIC",
	"BUCCANEER",
	"FORTUNE",
	"CADRONA",
	"CLOVER",
	"SADLER",
	"INTRUDER",
	"PRIMO",
	"TAMPA",
	"SAVANNA",
	"LANDSTALKER",
	"WASHINGTON",
	"ADMIRAL",
	"RANCHER",
	"VIRGO",
	"FELTZER",
	"REMINGTON",
	"YOSEMITE",
	"WINDSOR",
	"STRATUM",
	"HUNTLEY",
	"STAFFORD",
	"CLUB",
	"PHOENIX",
	"MOONBEAM",
	"PCJ-600",
	"BF-400",
	"WAYFARER",
	"BRAVURA",
	"SENTINEL",
	"VOODOO",
	"BOBCAT",
	"PREMIER",
	"OCEANIC",
	"HERMES",
	"BLISTA COMPACT",
	"ELEGANT",
	"WILLARD",
	"BLADE",
	"VINCENT",
	"SUNRISE",
	"MERIT",
	"TAHOMA",
	"BROADWAY",
	"TORNADO",
	"EMPEROR",
	"PICADOR",
	"ESPERANTO",
	"INFERNUS",
	"CHEETAH",
	"BANSHEE",
	"TURISMO",
	"SUPER GT",
	"BULLET",
	"NRG-500",
	"HOTKNIFE",
	"ZR-350",
	"COMET",
	"SLAMVAN",
	"HUSTLER",
	"URANUS",
	"JESTER",
	"SULTAN",
	"ELEGY",
	"FLASH",
	"EUROS",
	"ALPHA",
	"FCR-900",
	"FREEWAY",
	"SANCHEZ",
	"BUFFALO"
};

#assert sizeof g_showroom == sizeof g_showroom_name

// audit cmd-migration: general commands, batch 18 - business account, workshops and tuning

// Where a tuned car is placed when it leaves workshop N: x, y, z, angle
new const Float:g_workshop_exit[][4] =
{
	{1626.6501, 2195.7644, 10.8203, 180.1691},
	{-1773.1368, 1204.6458, 25.1250, 127.5378},
	{831.0037, -609.1404, 16.3359, 352.5133}
};

stock bool:Workshop_Near(playerid)
{
	for (new b; b < sizeof(AvtoInfo); b++)
	{
		if (PlayerToPoint(30.0, playerid, AvtoInfo[b][abPicX], AvtoInfo[b][abPicY], AvtoInfo[b][abPicZ]))
		{
			return true;
		}
	}

	return false;
}

// Sends the vehicle out of workshop `slot`, frees the slot and resets its interior.
stock Workshop_ReleaseVehicle(vehicleid, slot)
{
	if (slot < 0 || slot >= sizeof g_workshop_exit || slot >= sizeof(AvtoInfo))
	{
		return 0;
	}

	SetVehiclePos(vehicleid, g_workshop_exit[slot][0], g_workshop_exit[slot][1], g_workshop_exit[slot][2]);
	SetVehicleZAngle(vehicleid, g_workshop_exit[slot][3]);
	AvtoInfo[slot][abPlaces] = 255;

	return 1;
}

// Gang material storages: faction -> storage amount (-1 = not a gang with storage)
stock Gang_Store(faction)
{
	switch (faction)
	{
		case 12: return ballasmatbi;
		case 13: return vagosmatbi;
		case 15: return groovmatbi;
		case 17: return aztekmatbi;
		case 18: return rifamatbi;
	}

	return -1;
}

stock Gang_StoreAdd(faction, amount)
{
	switch (faction)
	{
		case 12: ballasmatbi += amount;
		case 13: vagosmatbi += amount;
		case 15: groovmatbi += amount;
		case 17: aztekmatbi += amount;
		case 18: rifamatbi += amount;
	}

	return 1;
}

// Van storage: first vehicle id of the faction's van and its slot in Furi
stock Gang_VanBase(faction)
{
	switch (faction)
	{
		case 12: return matsfura[0];
		case 13: return matsfuravagos[0];
		case 15: return matsfuragrove[0];
		case 17: return matsfuraactek[0];
		case 18: return matsfurarifa[0];
	}

	return -1;
}

stock Gang_VanContent(faction, slot)
{
	switch (faction)
	{
		case 12: return Furi[slot][gBallas];
		case 13: return Furi[slot][gVagos];
		case 15: return Furi[slot][gGrove];
		case 17: return Furi[slot][gAztek];
		case 18: return Furi[slot][gRifa];
	}

	return 0;
}

stock Gang_VanAdd(faction, slot, amount)
{
	switch (faction)
	{
		case 12: Furi[slot][gBallas] += amount;
		case 13: Furi[slot][gVagos] += amount;
		case 15: Furi[slot][gGrove] += amount;
		case 17: Furi[slot][gAztek] += amount;
		case 18: Furi[slot][gRifa] += amount;
	}

	return 1;
}

// audit cmd-migration: general commands, batch 22 - misc: stats, fighting style, flares, megaphone, loaders, engine
new const g_stats_org[][] =
{
	"Неизвестно", "LSPD", "ФБР", "Армия: Авианосец", "МЧС San Fierro", "ЛКН", "Yakuza", "Мэрия", "Casino Rich",
	"SF NEWS", "SFPD", "Инструкторы", "The Ballas Gang", "Los Santos Vagos Gang", "Русская Мафия", "Grove Street Gang",
	"LS NEWS", "The Aztecas Gang", "The Rifa Gang", "Армия: Зона 51", "LV NEWS", "LVPD", "МЧС Лос Сантос", "Хитман", "Street Rasers"
};

// audit cmd-migration: general commands, batch 24 - leaders and ranks, admin tools, foreman, fuel

// Starting rank and skin of a new leader by faction (index = faction number)
new const g_leader_start[25][2] =
{
	{0, 0}, {15, 280}, {8, 286}, {16, 287}, {8, 70}, {10, 223}, {10, 120}, {6, 57}, {5, 296}, {6, 250}, {15, 281},
	{8, 59}, {10, 102}, {11, 108}, {8, 111}, {10, 106}, {6, 261}, {10, 115}, {10, 174}, {16, 287}, {6, 261},
	{15, 281}, {8, 70}, {12, 30}, {10, 184}
};

// Sends a freshly recruited player to the skin selection room.
Invite_ToSkinSelect(targetid)
{
	new rand = random(sizeof(gInviteSpawns));

	SetPlayerInterior(targetid, 5);
	SetPlayerVirtualWorld(targetid, 1);
	ShowMenuForPlayer(ChoseSkin, targetid);
	SetPlayerPos(targetid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
	SetPlayerFacingAngle(targetid, gInviteSpawns[rand][3]);
	SetPlayerCameraPos(targetid, gInviteSpawns[rand][0] + 3, gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
	SetPlayerCameraLookAt(targetid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
	TogglePlayerControllable(targetid, false);
	SelectChar[targetid] = 255;
	SelectCharID[targetid] = PlayerInfo[targetid][pMember];
	SelectCharPlace[targetid] = 1;

	return 1;
}

// audit cmd-migration: general commands, batch 25 - workshop tuning, deliveries, admin chat/jail/sales, rules

// Exact-name lookup of an online player (INVALID_PLAYER_ID when offline)
stock Player_FindByName(const name[])
{
	

	foreach (new i : Player)
	{

		if (!strcmp(PlayerInfo[i][pName], name, false))
		{
			return i;
		}
	}

	return INVALID_PLAYER_ID;
}

// audit cmd-migration: general commands, batch 29 - /invite
#define INVITE_NAME_LEN (20)

enum E_INVITE_ROW
{
	inviteFaction,
	inviteRank, // rank of a non-leader member who can also invite
	inviteSkin,
	inviteName[INVITE_NAME_LEN]
};

new const g_invite_rows[][E_INVITE_ROW] =
{
	{1, 14, 280, "LSPD"},
	{2, 7, 286, "ФБР"},
	{3, 15, 287, "Армия: Авианосец"},
	{4, 7, 70, "МЧС"},
	{22, 7, 70, "МЧС"},
	{5, 7, 223, "ЛКН"},
	{23, 12, 30, "Хитман"},
	{24, 10, 184, "Street Rasers"},
	{6, 9, 120, "Якудза"},
	{7, 5, 57, "Мэрия"},
	{8, 4, 171, "Casino Rich"},
	{9, 5, 250, "SF NEWS"},
	{10, 14, 286, "SFPD"},
	{11, 7, 59, "Инструкторы"},
	{12, 9, 102, "The Ballas Gang"},
	{13, 10, 108, "Los Santos Vagos"},
	{14, 7, 111, "Russian Mafia"},
	{15, 9, 106, "Grove Street Gang"},
	{16, 5, 261, "LS NEWS"},
	{17, 9, 115, "Varios Los Aztecas"},
	{18, 9, 174, "The Rifa Gang"},
	{19, 15, 287, "Зона 51"},
	{20, 5, 261, "LV NEWS"},
	{21, 14, 280, "LVPD"}
};

// audit cmd-migration: /uninvite (leaders of any faction, or members of the ranks below)
new const g_uninvite_rank[][2] =
{
	{19, 15},
	{21, 14},
	{10, 14},
	{1, 14},
	{2, 7},
	{5, 7},
	{23, 12},
	{24, 10},
	{6, 7},
	{14, 7},
	{3, 15},
	{12, 9},
	{7, 5},
	{13, 10},
	{15, 9},
	{17, 9},
	{18, 9}
};

// audit cmd-migration: /giverank - the top rank of a faction may change ranks of its members
new const g_rank_cap[][2] =
{
	{1, 14},
	{2, 7},
	{3, 15},
	{4, 7},
	{5, 9},
	{6, 9},
	{7, 5},
	{8, 4},
	{9, 5},
	{10, 14},
	{11, 7},
	{12, 9},
	{13, 10},
	{14, 7},
	{15, 9},
	{16, 5},
	{17, 9},
	{18, 9},
	{19, 15},
	{20, 5},
	{21, 14},
	{23, 12},
	{24, 10}
};
