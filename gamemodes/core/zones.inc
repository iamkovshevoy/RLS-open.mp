// core: zones
#if defined _RLS_CORE_ZONES_INC
	#endinput
#endif
#define _RLS_CORE_ZONES_INC

public LoadGZ()
{
#if defined __DEBUG
	print("LoadGZ");
#endif
	new bool:stored[sizeof(GZInfo)];

	if(g_sql != MYSQL_INVALID_HANDLE)
	{
		new Cache:result = mysql_query(g_sql, "SELECT `id`, `x1`, `y1`, `x2`, `y2`, `faction` FROM `"GZ_TABLE"` ORDER BY `id`", true);
		new rows = cache_num_rows();

		for(new r = 0; r < rows; r++)
		{
			new row = -1;

			cache_get_value_name_int(r, "id", row);
			if(row < 0 || row >= sizeof(GZInfo)) continue;
			cache_get_value_name_float(r, "x1", GZInfo[row][gCoords][0]);
			cache_get_value_name_float(r, "y1", GZInfo[row][gCoords][1]);
			cache_get_value_name_float(r, "x2", GZInfo[row][gCoords][2]);
			cache_get_value_name_float(r, "y2", GZInfo[row][gCoords][3]);
			cache_get_value_name_int(r, "faction", GZInfo[row][gOwnerFaction]);
			stored[row] = true;
		}
		cache_delete(result);
	}
	for(new i = 0; i < sizeof(GZInfo); i++)
	{
		if(!stored[i])
		{
			GZInfo[i][gCoords][0] = STANDARTGangZone[i][0];
			GZInfo[i][gCoords][1] = STANDARTGangZone[i][1];
			GZInfo[i][gCoords][2] = STANDARTGangZone[i][2];
			GZInfo[i][gCoords][3] = STANDARTGangZone[i][3];
			GZInfo[i][gOwnerFaction] = 0;
		}
		if(GZInfo[i][gOwnerFaction] == 0) GZInfo[i][gOwnerFaction] = allowedfactions[random(sizeof(allowedfactions))];
		GZInfo[i][gID] = GangZoneCreate(GZInfo[i][gCoords][0],GZInfo[i][gCoords][1],GZInfo[i][gCoords][2],GZInfo[i][gCoords][3]);
		ZoneOnBattle[i] = 0;
		GZSafeTime[i] = 0;
	}

	return 1;
}


public SaveGZ()
{
#if defined __DEBUG
	print("SaveGZ");
#endif
	if(g_sql == MYSQL_INVALID_HANDLE) return 0;
	new query[256];

	for(new i = 0; i < sizeof(GZInfo); i++)
	{
		mysql_format(g_sql, query, sizeof(query), "REPLACE INTO `"GZ_TABLE"` (`id`, `x1`, `y1`, `x2`, `y2`, `faction`) VALUES (%i, %f, %f, %f, %f, %i)",
			i, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3], GZInfo[i][gOwnerFaction]);
		mysql_tquery(g_sql, query);
	}

	return 1;
}


public MafiaZone_BattleCheck()
{
	for(new i =0;i<sizeof(MZInfo);i++)
	{
		if(ZoneOnBattlem[i] == 1 && MZSafeTime[i] == 0)
		{
			ZoneTimerm[i] -=10;
			if(ZoneTimerm[i] <=0)
			{
				for(new h = 0; h < sizeof(BizzInfo); h++)
				{
					if(BizzInfo[h][bCapture] == 1)
					{
						SendFamilyMessage(BizzInfo[h][bMafia],COLOR_GREEN,"Вам удалось отстоять свой бизнес");
						BizzInfo[h][bCapture] = 0;
					}
				}
				SendFamilyMessage(MZInfo[i][mNapad],COLOR_RED,"Вам не удалось взять под контроль новый бизнес");
				startwar = 0;
				ZoneOnBattlem[i] =0;
				GangZoneStopFlashForAll(mafiaZoneGangId);
				continue; // the time is over: nobody can still win this battle
			}
			foreach (new x : Player)
			{
				if(Player_InRect(x,328.755706, 2412.644531, 448.755706, 2564.644531))
				{
					new factionm;

					if(PlayerInfo[x][pLeader] !=0) {factionm = PlayerInfo[x][pLeader];}
					else { factionm = PlayerInfo[x][pMember];}
					if(factionm >= 0 && factionm < sizeof(OnmZONE[]))
					{
						OnmZONE[i][factionm] ++;
					}
				}
			}
			new asd;

			for(new x =0;x<sizeof(OnmZONE[]);x++)
			{
				if(OnmZONE[i][x] > 0 && IsInAllowedM(x)) asd ++;
			}
			if(asd == 1)
			{
				for(new x =0;x<sizeof(OnmZONE[]);x++)
				{
					if(OnmZONE[i][x] > 0)
					{
						new zx,zl;

						zx = x;
						zl = i;
						if(MZInfo[i][mFrakVlad] == x)
						{
							for(new h = 0; h < sizeof(BizzInfo); h++)
							{
								if(BizzInfo[h][bCapture] == 1)
								{
									SendFamilyMessage(BizzInfo[h][bMafia],COLOR_RED,"Вы отстояли свой бизнес");
									BizzInfo[h][bCapture] = 0;
								}
							}
							startwar = 0;
							SendFamilyMessage(MZInfo[i][mNapad],COLOR_RED,"Вам не удалось завоевать ещё один бизнес");
						}
						else
						{
							startwar = 0;
							SendFamilyMessage(MZInfo[i][mNapad],COLOR_LIGHTGREEN,"Вы завоевали новый бизнес");
							for(new h = 0; h < sizeof(BizzInfo); h++)
							{
								if(BizzInfo[h][bCapture] == 1)
								{
									SendFamilyMessage(BizzInfo[h][bMafia],COLOR_RED,"Вы потеряли контроль над одним из своих бизнесов");
									BizzInfo[h][bMafia] = MZInfo[i][mNapad];
									BizzInfo[h][bCapture] = 0;
								}
							}
						}
						ZoneOnBattlem[zl] =0;
						MZInfo[zl][mFrakVlad] = 0;
						MZInfo[zl][mFrakVlad] = zx;
						GangZoneStopFlashForAll(mafiaZoneGangId);
						GangZoneHideForAll(mafiaZoneGangId);
						GangZoneShowForAll(mafiaZoneGangId,COLOR_NEWS);
						break;
					}
				}
			}
		}
	}
	for(new i =0;i<sizeof(OnmZONE);i++)
	{
		for(new z = 0;z<sizeof(OnmZONE[]);z++)
		{
			OnmZONE[i][z] =0;
		}
	}
}


public GangZone_BattleCheck()
{
	new string[256];

	for(new i =0;i<sizeof(GZInfo);i++)
	{
		if(ZoneOnBattle[i] == 1 && GZSafeTime[i] == 0)
		{
			ZoneTimer[i] -=5;
			if(ZoneTimer[i] <=0)
			{
				SendGangMessage(COLOR_RED,"Время на захват территории вышло");
				ZoneOnBattle[i] =0;
				GangZoneStopFlashForAll(GZInfo[i][gID]);
				SaveGZ();
				continue; // the time is over: nobody can still win this battle
			}
			foreach (new x : Player)
			{
				if(Player_InRect(x,GZInfo[i][gCoords][0], GZInfo[i][gCoords][1],GZInfo[i][gCoords][2],GZInfo[i][gCoords][3])&&IsInAllowed(x))
				{
					new faction;

					if(PlayerInfo[x][pLeader] !=0) {faction = PlayerInfo[x][pLeader];}
					else { faction = PlayerInfo[x][pMember];}
					if(faction >= 0 && faction < sizeof(OnZONE[]))
					{
						OnZONE[i][faction] ++;
					}
				}
			}
			new asd;

			for(new x =0;x<sizeof(OnZONE[]);x++)
			{
				if(OnZONE[i][x] > 0 && IsInAllowedF(x)) asd ++;
			}
			if(asd == 1)
			{
				for(new x =0;x<sizeof(OnZONE[]);x++)
				{
					if(OnZONE[i][x] > 0)
					{
						new zx,zl;

						zx = x;
						zl = i;
						if(GZInfo[i][gOwnerFaction] == x) {format(string,sizeof(string),"Банда %s отстояла свою территорию",GetGangName(zx)); SendGangMessage(COLOR_GREEN,string);}
						else
						{
							format(string,sizeof(string),"Банда %s выигрывает войну за территорию",GetGangName(zx)); SendGangMessage(COLOR_GREEN,string);}
						ZoneOnBattle[zl] =0;
						GZInfo[zl][gAttack] = 0;
						GZInfo[zl][gOwnerFaction] = zx;
						GangZoneStopFlashForAll(GZInfo[zl][gID]);
						GangZoneHideForAll(GZInfo[zl][gID]);
						GangZoneShowForAll(GZInfo[zl][gID],GetGangZoneColor(zl));
						SaveGZ();
						break;
					}
				}
			}
		}
	}
	for(new i =0;i<sizeof(OnZONE);i++)
	{
		for(new z = 0;z<sizeof(OnZONE[]);z++)
		{
			OnZONE[i][z] =0;
		}
	}
}


stock IsInAllowed(playerid)
{
	for(new i =0;i<sizeof(allowedfactions);i++)
	{
		if(PlayerInfo[playerid][pMember] == allowedfactions[i]&&PlayerInfo[playerid][pRank] >= 7) return 1;
	}

	return 0;
}


stock IsInAllowedM(mnumbers)
{
	for(new i =0;i<sizeof(allowedmfactions);i++)
	{
		if(mnumbers == allowedmfactions[i]) return 1;
	}

	return 0;
}


public Player_InRect(playerid,Float:min_x,Float:min_y,Float:max_x,Float:max_y)
{
#if defined __DEBUG
	print("Player_InRect");
#endif
	new Float:xxp,Float:yyp,Float:zzp;

	GetPlayerPos(playerid, xxp, yyp, zzp);
	if((xxp <= max_x && xxp >= min_x) && (yyp <= max_y && yyp >= min_y)) return 1;

	return 0;
}

//----------------------------------------[ цвета гангзон]---------------------
stock GetGangZoneColor(gangzonex)
{
	new zx;

	switch(GZInfo[gangzonex][gOwnerFaction])
	{
		case 12: zx =0xD200FF99;
		case 13: zx = 0xCFBE0899;
		case 15: zx =0x06B50699;
		case 17: zx =0x03C3B899;
		case 18: zx = 0x0076AEAA;
		default: zx = 0xFEFEFEFF;
	}

	return zx;
}


stock GangZone_ColorOf(fnumber)
{
	new zx;

	switch(fnumber)
	{
		case 12: zx =0xD200FF99;
		case 13: zx = 0xCFBE0899;
		case 15: zx =0x06B50699;
		case 17: zx =0x03C3B899;
		case 18: zx = 0x0076AEAA;
		default: zx = 0xFEFEFEFF;
	}

	return zx;
}


stock IsInAllowedF(fnumbers)
{
	for(new i =0;i<sizeof(allowedfactions);i++)
	{
		if(fnumbers == allowedfactions[i]) return 1;
	}

	return 0;
}


stock GetGangName(fnumbwer)
{
	new string[256];

	switch(fnumbwer)
	{
		case 15: format(string,sizeof(string),"Groove Street");
		case 17: format(string,sizeof(string),"Los Aztecas");
		case 12: format(string,sizeof(string),"The Ballas");
		case 18: format(string,sizeof(string),"The Rifa");
		case 13: format(string,sizeof(string),"Los Santos Vagos");
	}

	return string;
}


stock GetMafiaName(fnumbwer)
{
	new string[256];

	switch(fnumbwer)
	{
		case 6: format(string,sizeof(string),"Yakuza");
		case 14: format(string,sizeof(string),"Russian Mafia");
		case 5: format(string,sizeof(string),"LCN");
	}

	return string;
}
