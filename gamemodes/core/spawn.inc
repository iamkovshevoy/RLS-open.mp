// core: spawn
#if defined _RLS_CORE_SPAWN_INC
	#endinput
#endif
#define _RLS_CORE_SPAWN_INC

//-----------------------------------------------[ оружие ]------------------
public SetPlayerWeapons(playerid)
{
#if defined __DEBUG
	print("SetPlayerWeapons");
#endif
	if(IsPlayerConnected(playerid))
	{
		ResetPlayerWeapons(playerid);
		if (PlayerInfo[playerid][pWeaponSlot2] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot2], PlayerInfo[playerid][pWeaponSlotAmmo2]);
		}
		if (PlayerInfo[playerid][pWeaponSlot3] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot3], PlayerInfo[playerid][pWeaponSlotAmmo3]);
		}
		if (PlayerInfo[playerid][pWeaponSlot4] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot4], PlayerInfo[playerid][pWeaponSlotAmmo4]);
		}
		if (PlayerInfo[playerid][pWeaponSlot5] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot5], PlayerInfo[playerid][pWeaponSlotAmmo5]);
		}
		if (PlayerInfo[playerid][pWeaponSlot6] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot6], PlayerInfo[playerid][pWeaponSlotAmmo6]);
		}
		if (PlayerInfo[playerid][pWeaponSlot7] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot7], PlayerInfo[playerid][pWeaponSlotAmmo7]);
		}
		if (PlayerInfo[playerid][pWeaponSlot8] > 0)
		{
			GivePlayerWeapon(playerid, WEAPON:PlayerInfo[playerid][pWeaponSlot8], PlayerInfo[playerid][pWeaponSlotAmmo8]);
		}
		if(PlayerInfo[playerid][pJailed] < 1)
		{
			if(IsACop(playerid))
			{
				GivePlayerWeapon(playerid, WEAPON:0, 1); //Дубинка
			}
			if(PlayerInfo[playerid][pMember] == 5 || PlayerInfo[playerid][pLeader] == 5)
			{
				GivePlayerWeapon(playerid, WEAPON:2, 1);
			}
			if(PlayerInfo[playerid][pMember] == 24 || PlayerInfo[playerid][pLeader] == 24)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 6 || PlayerInfo[playerid][pLeader] == 6)
			{
				GivePlayerWeapon(playerid, WEAPON:8, 1);
			}
			if(PlayerInfo[playerid][pMember] == 7 && PlayerInfo[playerid][pRank] == 3)
			{
				GivePlayerWeapon(playerid, WEAPON:24, 100);
				SetPlayerArmour(playerid, 100);
			}
			if(PlayerInfo[playerid][pMember] == 7 && PlayerInfo[playerid][pRank] == 4)
			{
				GivePlayerWeapon(playerid, WEAPON:24, 100);
				SetPlayerArmour(playerid, 100);
			}
			if(PlayerInfo[playerid][pMember] == 8 && PlayerInfo[playerid][pRank] == 2)
			{
				GivePlayerWeapon(playerid, WEAPON:24, 100);
				SetPlayerArmour(playerid, 100);
			}
			if(PlayerInfo[playerid][pMember] == 9 || PlayerInfo[playerid][pLeader] == 9)
			{
				GivePlayerWeapon(playerid, WEAPON:43, 30);
			}
			if(PlayerInfo[playerid][pMember] == 10 || PlayerInfo[playerid][pLeader] == 10)
			{
				GivePlayerWeapon(playerid, WEAPON:0, 1);
			}
			if(PlayerInfo[playerid][pMember] == 11 || PlayerInfo[playerid][pLeader] == 11)
			{
				GivePlayerWeapon(playerid, WEAPON:0, 34);
			}
			if(PlayerInfo[playerid][pMember] == 12 || PlayerInfo[playerid][pLeader] == 12)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 13 || PlayerInfo[playerid][pLeader] == 13)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 14 || PlayerInfo[playerid][pLeader] == 14)
			{
				GivePlayerWeapon(playerid, WEAPON:1, 1);
			}
			if(PlayerInfo[playerid][pMember] == 15 || PlayerInfo[playerid][pLeader] == 15)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 16 || PlayerInfo[playerid][pLeader] == 16)
			{
				GivePlayerWeapon(playerid, WEAPON:43, 30);
			}
			if(PlayerInfo[playerid][pMember] == 20 || PlayerInfo[playerid][pLeader] == 20)
			{
				GivePlayerWeapon(playerid, WEAPON:43, 30);
			}
			if(PlayerInfo[playerid][pMember] == 17 || PlayerInfo[playerid][pLeader] == 17)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 18 || PlayerInfo[playerid][pLeader] == 18)
			{
				GivePlayerWeapon(playerid, WEAPON:5, 1);
			}
			if(PlayerInfo[playerid][pMember] == 20 || PlayerInfo[playerid][pLeader] == 20)
			{
				GivePlayerWeapon(playerid, WEAPON:0, 1);
			}
			if(PlayerInfo[playerid][pMember] == 21 || PlayerInfo[playerid][pLeader] == 21)
			{
				GivePlayerWeapon(playerid, WEAPON:0, 1);
			}
		}
	}
	return 1;
}

stock Spawn_Restore(playerid)
{
	if(PlayerInfo[playerid][pHP] > 100)
	{
		PlayerInfo[playerid][pHP] = 100;
	}
	if (PlayerInfo[playerid][pWantedStars] >= 1)
	{
		SetPlayerWantedLevel(playerid,PlayerInfo[playerid][pWantedStars] );
		WantedPoints[playerid]++;
	}


	ResetPlayerWeapons(playerid);
	SetPlayerHealth(playerid, PlayerInfo[playerid][pHP]);
	SetPlayerWeapons(playerid);
}

stock Spawn_Hud(playerid)
{
	TextDrawShowForPlayer(playerid, URL);
	TextDrawHideForPlayer(playerid,Box);
	TextDrawHideForPlayer(playerid,Speed);
	PlayerTextDrawHide(playerid, SpeedShow[playerid]);
	TextDrawHideForPlayer(playerid,Fuel);
	PlayerTextDrawHide(playerid, FuelShow[playerid]);
	TextDrawHideForPlayer(playerid,Status);
	PlayerTextDrawHide(playerid, StatusShow[playerid]);
	PlayerTextDrawHide(playerid, KMShow[playerid]);
	SetPlayerToTeamColor(playerid);
	SetCameraBehindPlayer(playerid);
}

stock Spawn_Tutorial(playerid)
{
	if(PlayerInfo[playerid][pTutorial] == 0)
	{
		SetPlayerInterior(playerid,0);
		SetPlayerHealth(playerid, 100);
		PlayerInfo[playerid][pHP] =100;
		SetPlayerFacingAngle(playerid, 266.9181);
		SetPlayerCameraPos(playerid,-1856.5886,875.8010,198.8736); //Камера вход
		SetPlayerCameraLookAt(playerid,-1856.5886,875.8010,198.8736);
		Dialog_Open(playerid, Dialog:Dlg_LoginSplash,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"   ","Какого пола будет Ваш персонаж:\n","Мужчина","Женщина");
		TogglePlayerControllable(playerid, false);
	}
}

stock Spawn_Member(playerid)
{
	if(PlayerInfo[playerid][pMember] > 0)
	{
		SetPlayerSkin(playerid, PlayerInfo[playerid][pModel]);
	}
	if(PlayerInfo[playerid][pMember] <= 0)
	{
		SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
	}
}

stock Spawn_Paintball(playerid)
{
	if(PlayerPaintballing[playerid] != 0)
	{
		new rand;
		Weapons_Reset(playerid);
		ResetPlayerWeapons(playerid);
		new rands = random(sizeof(paintgun));
		GivePlayerWeapon(playerid, WEAPON:paintgun[rands], 999);
		rand = random(sizeof(PaintballSpawns));
		SetPlayerPos(playerid, PaintballSpawns[rand][0], PaintballSpawns[rand][1], PaintballSpawns[rand][2]);
		SetPlayerColor(playerid, COLOR_REDD);
		return 1;
	}

	return -1;
}

stock Spawn_Jail(playerid)
{
	if(PlayerInfo[playerid][pJailed] == 1)
	{
		if(PlayerInfo[playerid][pJailPlace] == 1)
		{
			Player_Teleport(playerid, 6, 264.1425, 77.4712, 1001.0391, 263.0160);
			return 1;
		}
		if(PlayerInfo[playerid][pJailPlace] == 2)
		{
			Player_Teleport(playerid, 10, 219.5400, 109.9767, 999.0156, 1.0000);
			return 1;
		}
		if(PlayerInfo[playerid][pJailPlace] == 3)
		{
			Player_Teleport(playerid, 3, 198.3642, 161.8103, 1003.0300, 1.0000);
			return 1;
		}
	}
	if(PlayerInfo[playerid][pCheatWarns] == 1)
	{
		Player_Teleport(playerid, 18, -219.7144, 1410.6461, 27.7734, 276.6526, 1);
		SetPlayerSkin(playerid, 134);
		SendClientMessage(playerid, COLOR_LIGHTRED, "Мы Вам крайне рекомендуем удалить чит программу");
		return 1;
	}
	else if(PlayerInfo[playerid][pJailed] == 4)
	{
		SetPlayerInterior(playerid, 0);
		SetPlayerPos(playerid,5508.3706,1244.7594,23.1886);
		SetPlayerSkin(playerid, 62);
		return 1;
	}

	return -1;
}

stock Spawn_House(playerid, house)
{
	if(house != NO_HOUSE)
	{
		if(SpawnChange[playerid]) //If 1, then you get to your house, else spawn somewhere else
		{
			SetPlayerInterior(playerid,HouseInfo[house][hInt]);
			SetPlayerPos(playerid, HouseInfo[house][hExitX], HouseInfo[house][hExitY],HouseInfo[house][hExitZ]); // Warp the player
			PlayerInfo[playerid][pLocation] = house;
			PlayerInfo[playerid][pInterior] = HouseInfo[house][hInt];
			SetPlayerVirtualWorld(playerid, house+50);
			umer[playerid] = 0;
			return 1;
		}
	}

	return -1;
}

enum E_SPAWN_FACTION
{
	sfFaction,
	sfInterior,
	Float:sfX,
	Float:sfY,
	Float:sfZ,
	Float:sfAngle,
	bool:sfHasAngle,
	sfWorld, // -1 = leave the virtual world alone
	sfSavedInt, // value for PlayerInfo[pInterior], -1 = leave alone
	sfUniformSkin // skin worn when hasArmyUniform is set, 0 = none
}

static const g_spawn_faction[][E_SPAWN_FACTION] =
{
	{2, 5, 322.4131, 316.9056, 999.1484, 180.5557, true, -1, 10, 0},
	{3, 0, -1346.2050, 492.3983, 11.2027, 0.0, false, 0, 0, 252},
	{10, 10, 225.1647, 121.0442, 999.0786, 89.0733, true, -1, 10, 0},
	{20, 0, 2652.3223, 1182.2115, 10.8203, 178.0583, true, 0, 0, 0},
	{19, 0, 241.7503, 1852.6790, 8.7578, 0.0, false, 0, 0, 252},
	{21, 3, 211.3636, 184.3113, 1003.0313, 174.3579, true, 122, 122, 0},
	{9, 0, -2050.8962, 460.0262, 35.1719, 0.0, false, 0, 0, 0},
	{16, 0, 1657.8879, -1693.1399, 15.6094, 174.8452, true, 0, 0, 0},
	{6, 5, 1265.7104, -793.7453, 1084.0078, 0.0, false, 0, 5, 0},
	{14, 5, 1265.7104, -793.7453, 1084.0078, 0.0, false, 1, 5, 0},
	{11, 3, -2031.7778, -117.3789, 1035.1719, 268.5241, true, 1, 3, 0},
	{5, 5, 1265.7104, -793.7453, 1084.0078, 0.0, false, 2, 5, 0},
	{23, 0, -382.2714, -1426.0398, 26.1418, 275.7301, true, -1, -1, 0},
	{24, 0, 2291.7449, 2775.3989, 10.8203, 271.9468, true, -1, -1, 0},
	{22, 0, 2034.5505, -1405.2250, 17.2393, 150.1613, true, 0, -1, 0},
	{4, 0, -2661.2966, 631.1146, 14.4531, 177.9590, true, 0, -1, 0},
	{12, 6, -61.2984, 1364.5847, 1080.2109, 100.0, true, 34, 6, 0},
	{18, 18, -223.84, 1410.51, 27.77, 0.0, false, 63, 0, 0},
	{17, 8, -49.7558, 1400.3553, 1084.4297, 90.4248, true, 36, 0, 0},
	{13, 4, 303.63, 309.25, 999.15, 263.0497, true, 75, 0, 0},
	{15, 3, 2496.012939, -1708.923217, 1014.742187, 0.191693, true, 1, 3, 0},
	{8, 0, 1658.60, 2253.22, 11.06, 0.0, true, -1, -1, 0},
	{1, 6, 235.8750, 73.5106, 1005.0391, 0.0, false, 0, 6, 0},
	{7, 3, 358.5969, 207.5322, 1008.3828, 182.7769, true, 0, 3, 0}
};

// Spawn point of a faction member; -1 when the faction has none
stock Spawn_Faction(playerid)
{
	for (new i = 0; i < sizeof g_spawn_faction; i++)
	{
		if (g_spawn_faction[i][sfFaction] != PlayerInfo[playerid][pMember])
		{
			continue;
		}

		if (g_spawn_faction[i][sfUniformSkin] != 0 && hasArmyUniform[playerid] == 1)
		{
			SetPlayerSkin(playerid, g_spawn_faction[i][sfUniformSkin]);
		}

		SetPlayerInterior(playerid, g_spawn_faction[i][sfInterior]);

		if (g_spawn_faction[i][sfWorld] != -1)
		{
			SetPlayerVirtualWorld(playerid, g_spawn_faction[i][sfWorld]);
		}

		SetPlayerPos(playerid, g_spawn_faction[i][sfX], g_spawn_faction[i][sfY], g_spawn_faction[i][sfZ]);

		if (g_spawn_faction[i][sfHasAngle])
		{
			SetPlayerFacingAngle(playerid, g_spawn_faction[i][sfAngle]);
		}

		if (g_spawn_faction[i][sfSavedInt] != -1)
		{
			PlayerInfo[playerid][pInterior] = g_spawn_faction[i][sfSavedInt];
		}

		switch (PlayerInfo[playerid][pMember])
		{
			case 9: gNews[playerid] = 0;
			case 16: lNews[playerid] = 0;
			case 20: LvNews[playerid] = 0;
			case 18: RemovePlayerAttachedObject(playerid, 1);
		}

		return 1;
	}

	return -1;
}

stock Spawn_Level(playerid)
{
	if(PlayerInfo[playerid][pLevel] >= 3 && PlayerInfo[playerid][pLevel] <= 5)
	{
		SetPlayerPos(playerid,-1968.7729,114.3221,27.6875);
		SetPlayerFacingAngle(playerid, 359.5770);
		SetPlayerInterior(playerid,0);
		return 1;
	}
	else if(PlayerInfo[playerid][pLevel] >= 6 && PlayerInfo[playerid][pLevel] <= 100)
	{
		SetPlayerPos(playerid,2853.6133,1291.7916,11.3906);
		SetPlayerFacingAngle(playerid, 90.0);
		SetPlayerInterior(playerid,0);
		PlayerInfo[playerid][pInterior] = 0;
		return 1;
	}
	else if(PlayerInfo[playerid][pLevel] >= 1 && PlayerInfo[playerid][pLevel] <= 2)
	{
		SetPlayerPos(playerid,1154.3717,-1769.2594,16.5938);
		SetPlayerFacingAngle(playerid, 0.6853);
		SetPlayerInterior(playerid,0);
		PlayerInfo[playerid][pInterior] = 0;
		SetPlayerVirtualWorld(playerid, 0);
	}

	return -1;
}

stock Spawn_Hospital(playerid)
{
	if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE && umer[playerid] == 1)//больница
	{
		umer[playerid] = 0;
		SendClientMessage(playerid, COLOR_WHITE, "Вы были вылечены в {FEBC41} Центральной больницы Лос Сантос");
		if(PlayerInfo[playerid][pCash] > 500)
		{
			Cash_Add(playerid, -(100));
			SendClientMessage(playerid, COLOR_WHITE, "Цена лечения вам обошлась в 100 вирт");
		}
		SendClientMessage(playerid, COLOR_WHITE, "Следите за вашим здоровьем...");
	}
}

stock SetPlayerSpawn(playerid)
{
	new ret;

	if(gPlayerLogged[playerid] == 0)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Необходимо авторизоваться!");
		DelayKick(playerid);
		return 1;
	}
	if(IsPlayerConnected(playerid))
	{
		Spawn_Restore(playerid);
		new house = PlayerInfo[playerid][pHouseKey];
		Spawn_Hud(playerid);
		Spawn_Tutorial(playerid);
		Spawn_Member(playerid);
		ret = Spawn_Paintball(playerid);

		if (ret != -1)
		{
			return ret;
		}
		ret = Spawn_Jail(playerid);

		if (ret != -1)
		{
			return ret;
		}
		SetPlayerVirtualWorld(playerid,0);
		ret = Spawn_House(playerid, house);

		if (ret != -1)
		{
			return ret;
		}
		ret = Spawn_Faction(playerid);

		if (ret != -1)
		{
			return ret;
		}
		ret = Spawn_Level(playerid);

		if (ret != -1)
		{
			return ret;
		}
		Spawn_Hospital(playerid);
	}
	return 1;
}

public OnPlayerSpawn(playerid)
{
	Masked[playerid] = 0;
	if(gPlayerLogged[playerid] == 0)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Необходимо авторизоваться!");
		DelayKick(playerid);
		return 1;
	}
	if(PlayerInfo[playerid][pMember] > 0)
	{
		SetPlayerSkin(playerid, PlayerInfo[playerid][pModel]);
	}
	if(PlayerInfo[playerid][pMember] <= 0)
	{
		SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
	}
	SetPlayerSkills(playerid);
	SetPlayerSpawn(playerid);
	return 1;
}
