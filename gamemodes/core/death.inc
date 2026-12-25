// core: death
#if defined _RLS_CORE_DEATH_INC
	#endinput
#endif
#define _RLS_CORE_DEATH_INC

// Death_Job
hook OnPlayerDeath@1(playerid, killerid, WEAPON:reason)
{
	// killerid is INVALID_PLAYER_ID when nobody killed the player (fall, drowning, explosion...): every PlayerInfo[killerid][pName] branch below needs a real player
	new bool:has_killer = (killerid >= 0 && killerid < MAX_PLAYERS && IsPlayerConnected(killerid));

	new string[256];

	if(PlayerInfo[playerid][pJob]  ==2)
	{
		if(gcontract[playerid] == 1)
		{
			Label_Free(mechanicLabel3d[GetPlayerVehicleID(playerid)]);
			gcontract[playerid] = 0;
		}
	}
	if(PlayerInfo[playerid][pBounty] > 0)
	{
		if(has_killer)
		{
			if(/*gTeam[killerid] == 10 || */PlayerInfo[killerid][pLeader] == FACTION_HITMAN || PlayerInfo[killerid][pMember] == FACTION_HITMAN)
			{
				if(GoChase[killerid] == playerid)
				{

					Cash_Add(killerid, PlayerInfo[playerid][pBounty]); // the hitman who made the kill is paid, not the victim
					format(
						string,
						128,
						"<< Наемник %s выполнил контракт на %s и получил $%i >>",
						PlayerInfo[killerid][pName],
						PlayerInfo[playerid][pName],
						PlayerInfo[playerid][pBounty]
					);
					SendFamilyMessage(FACTION_HITMAN, COLOR_YELLOW, string);
					SendClientMessage(playerid, COLOR_LIGHTRED," * Вы были убиты хитманом по заказу!");
					PlayerInfo[playerid][pBounty] = 0;
					GotHit[playerid] = 0;
					GetChased[playerid] = 999;
					GoChase[killerid] = 999;
					PlayerInfo[killerid][pHitmanKills]++;
					OnPlayerUpdateRL(killerid);
				}
			}
		}
	}
	SetPlayerHealth(playerid, 100.0);
	//	new name[MAX_PLAYER_NAME];
	//	new string[100];
	PlayerInfo[playerid][pHP] = 50;
	inZipShop[playerid] = 0;
	bagCarrySeconds[playerid] = 999;
	usemesh[playerid] = 0;
	ebanksf[playerid] = 0;
	enterbiz[playerid] = 0;
	boxTrainingPoints[playerid] = 0;
	Weapons_Reset(playerid);

	return 1;
}

// Death_Mechanic
hook OnPlayerDeath@2(playerid, killerid, WEAPON:reason)
{
	if(mechanicJob[playerid] ==0)
	{
		AvtoInfo[0][abWorkers] -=1;
		if( AvtoInfo[0][abWorkers] <0)
		{
			AvtoInfo[0][abWorkers] = 0;
		}
	}
	if(mechanicJob[playerid] ==1)
	{
		AvtoInfo[1][abWorkers] -=1;
		if( AvtoInfo[1][abWorkers] <0)
		{
			AvtoInfo[1][abWorkers] = 0;
		}
	}
	if(mechanicJob[playerid] ==2)
	{
		AvtoInfo[2][abWorkers] -=1;
		if( AvtoInfo[2][abWorkers] <0)
		{
			AvtoInfo[2][abWorkers] = 0;
		}
	}
	mechanicJob[playerid] = 999;
	Playermoto[playerid] = 0;
	RemovePlayerAttachedObject(playerid,1);
	RemovePlayerAttachedObject(playerid,2);
	RemovePlayerAttachedObject(playerid,3);
	RemovePlayerAttachedObject(playerid,4);
	RemovePlayerAttachedObject(playerid,0);
	arenda[playerid] = 0;
	showhelp[playerid] = 0;
	phoneTaken[playerid] = 0;
	gagged[playerid] = 0;
	pepperSprayed[playerid] =0;
	usemats[playerid] = 0;
	if(mesto[playerid]==0)
	{
		AvtoInfo[0][abPlaces] = 255;
		DestroyVehicle(GetPlayerVehicleID(playerid));
	}
	if(mesto[playerid]==1)
	{
		AvtoInfo[1][abPlaces] = 255;
		DestroyVehicle(GetPlayerVehicleID(playerid));
	}
	if(mesto[playerid]==2)
	{
		AvtoInfo[2][abPlaces] = 255;
		DestroyVehicle(GetPlayerVehicleID(playerid));
	}

	return 1;
}

// Death_Weapons
hook OnPlayerDeath@3(playerid, killerid, WEAPON:reason)
{

	if(SelectChar[playerid] == 255)
	{
		SetPlayerSkin(playerid, OldSkin[playerid]);
		PlayerInfo[playerid][pSkin] = OldSkin[playerid];
		SelectChar[playerid] = 0;
	}
	if(PlayerInfo[playerid][pJob] == 7)
	{
		PlayerInfo[playerid][pJob] = 0;
	}
	//---------- Ганы
	new weaponid;
	new gunname[25];

	GetWeaponName(WEAPON:weaponid, gunname, sizeof(gunname));
	Weapons_Reset(playerid);
	//-----------
	PlayerEx[playerid][pSpawnEx] = false;
	PlayerInfo[playerid][pDrugTime] = 0;
	hasArmyUniform[playerid] = 0;
	proverkaforma[playerid] = 0;
	new Float:px,Float:py,Float:pz;

	PlayerInfo[playerid][pLocation] = NO_LOCAL;
	GetPlayerPos(playerid, px, py, pz);
	Cp_Clear(playerid);
	jailKeys[playerid] = 0;

	return 1;
}

// Death_Tutorial
hook OnPlayerDeath@4(playerid, killerid, WEAPON:reason)
{
	if(PlayerInfo[playerid][pMember] == 0)
	{
		umer[playerid] = 1;
	}
	LiveOffer[playerid] = 999;
	Live_End(playerid);
	Live_Clear(playerid);
	LiveOfferls[playerid] = 999;
	LiveOfferlv[playerid] = 999;
	Tel[playerid] = 255;
	SurfGuard_Off(playerid);
	if(PlayerInfo[playerid][pTutorial] != 0)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "Вы погибли...");
	}

	return 1;
}

// Death_Wanted
hook OnPlayerDeath@5(playerid, killerid, WEAPON:reason)
{
	// killerid is INVALID_PLAYER_ID when nobody killed the player (fall, drowning, explosion...): every killer branch below needs a real player
	new bool:has_killer = (killerid >= 0 && killerid < MAX_PLAYERS && IsPlayerConnected(killerid));

	if(has_killer)
	{
		PlayerInfo[killerid][pLawPoints] -= 2;
	}
	if(WantedLevel[playerid] > 0)
	{
		if(has_killer && IsACop(killerid))
		{
			PlayerInfo[playerid][pJailPlace] = 1;
			if(PlayerInfo[playerid][pWantedStars] == 1)
			{
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 600;
				PlayerInfo[playerid][pWantedStars] =0;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 600 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 600 секунд!");
				SpawnPlayer(playerid);
			}
			else if(PlayerInfo[playerid][pWantedStars] == 2)
			{
				GivePlayerMoney(killerid,0);
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 1200;
				PlayerInfo[playerid][pWantedStars] =0;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 1200 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 1200 секунд!");
				SpawnPlayer(playerid);
			}
			else if(PlayerInfo[playerid][pWantedStars] == 3)
			{
				GivePlayerMoney(killerid,0);
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 1800;
				PlayerInfo[playerid][pWantedStars] =0;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 1800 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 1800 секунд!");
			}
			else if(PlayerInfo[playerid][pWantedStars] == 4)
			{
				GivePlayerMoney(killerid,0);
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 2400;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 2400 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 2400 секунд!");
				SpawnPlayer(playerid);
			}
			else if(PlayerInfo[playerid][pWantedStars] == 5)
			{
				GivePlayerMoney(killerid,0);
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 3000;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 3000 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 3000 секунд!");
				SpawnPlayer(playerid);
			}
			else if(PlayerInfo[playerid][pWantedStars] >= 6)
			{
				GivePlayerMoney(killerid,0);
				Weapons_Reset(playerid);
				ResetPlayerWeapons(playerid);
				PlayerInfo[playerid][pJailed] = 1;
				PlayerInfo[playerid][pJailTime] = 3600;
				SetPlayerInterior(playerid, 6);
				SetPlayerPos(playerid, 264.6288,77.5742,1001.0391);
				SendClientMessage(playerid,COLOR_LIGHTRED," Вы посажены в тюрьму на 3600 секунд!");
				SendClientMessage(killerid,0x6495EDFF," Вы посадили преступника на 3600 секунд!");
				SpawnPlayer(playerid);
			}
		}
		PlayerInfo[playerid][pWantedStars] = 0;
	}
	//----------------------------------[ Навыки ] -----------------------------------------------------------------------

	//---------------------------------------------------------------------------------------------------------------------------------------------

	return 1;
}

// Death_Zones
hook OnPlayerDeath@6(playerid, killerid, WEAPON:reason)
{
	// killerid is INVALID_PLAYER_ID when nobody killed the player (fall, drowning, explosion...): every killer branch below needs a real player
	new bool:has_killer = (killerid >= 0 && killerid < MAX_PLAYERS && IsPlayerConnected(killerid));

	new string[256];

	for(new i =0;i<120;i++)
	{
		if(Player_InRect(playerid,GZInfo[i][gCoords][0], GZInfo[i][gCoords][1],GZInfo[i][gCoords][2],GZInfo[i][gCoords][3]))
		{
			if(PlayerInfo[playerid][pMember] == GZInfo[i][gOwnerFaction])
			{
				format(string,sizeof(string),"На своей территории был убит %s",Name(playerid));
				SendFamilyMessage(PlayerInfo[playerid][pMember],COLOR_LIGHTRED,string);
			}
		}
	}
	if(has_killer && (!IsAArm(killerid)|| !IsACop(killerid) || PlayerPaintballing[killerid] != 1))
	{
		if(PlayerInfo[killerid][pJailed] > 0 || !IsAArm(killerid)|| !IsACop(killerid) || PlayerPaintballing[killerid] != 1)
		{}
		else {
			SetPlayerCriminal(killerid, INVALID_PLAYER_ID, "Убийство человека");
		}
	}
	if(has_killer)
	{
		if(GetPlayerState(killerid) == PLAYER_STATE_DRIVER)
		{
			SendClientMessage(killerid, COLOR_LIGHTRED, "Убийство с водительского места запрещено на сервере!");
			SendClientMessage(killerid, COLOR_LIGHTRED, "Вы были кикнуты!");
			PlayerInfo[killerid][pWantedStars] +=3;
			DelayKick(killerid);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}

// Death_Phone
hook OnPlayerDeath@7(playerid, killerid, WEAPON:reason)
{
	if(gPlayerCheckpointStatus[playerid] > 4 && gPlayerCheckpointStatus[playerid] < 11)
	{
		Cp_Clear(playerid);
		gPlayerCheckpointStatus[playerid] = CHECKPOINT_NONE;
	}
	new caller = Mobile[playerid];

	if(caller != NO_PLAYER)
	{
		if(caller >= 0 && caller < MAX_PLAYERS)
		{
			SendClientMessage(caller,  COLOR_GRAD2, "Связь оборвалась...");
			CellTime[caller] = 0;
			CellTime[playerid] = 0;
			Mobile[caller] = NO_PLAYER;
		}
		Mobile[playerid] = NO_PLAYER;
		CellTime[playerid] = 0;
	}

	return 1;
}

// Death_Paintball
hook OnPlayerDeath@8(playerid, killerid, WEAPON:reason)
{
	// killerid is INVALID_PLAYER_ID when nobody killed the player (fall, drowning, explosion...): every PlayerInfo[killerid][pName] branch below needs a real player
	new bool:has_killer = (killerid >= 0 && killerid < MAX_PLAYERS && IsPlayerConnected(killerid));

	if(PlayerPaintballing[playerid] != 0)
	{
		if(has_killer)
		{
		PlayerPaintballKills[killerid] ++;
		if(PlayerPaintballKills[killerid] > PaintballWinnerKills)
		{

			PaintballWinner = killerid;
			PaintballWinnerKills = PlayerPaintballKills[killerid];

			foreach (new i : Player)
			{
				if(PlayerPaintballing[i] != 0)
				{
					SendClientMessage(i, COLOR_YELLOW, "%s выигрывает с %i убийствами.",PlayerInfo[killerid][pName],PaintballWinnerKills);
				}
			}
		}
		}
		return Y_HOOKS_BREAK_RETURN_1;
	}

	return 1;
}

// Death_Killer
hook OnPlayerDeath@9(playerid, killerid, WEAPON:reason)
{
	// killerid is INVALID_PLAYER_ID when nobody killed the player (fall, drowning, explosion...): every PlayerInfo[killerid][pName] branch below needs a real player
	new bool:has_killer = (killerid >= 0 && killerid < MAX_PLAYERS && IsPlayerConnected(killerid));

	new string[256];

	if(!has_killer)
	{
		Cp_Clear(playerid);

		return Y_HOOKS_BREAK_RETURN_1;
	}



	if(IsAGang(killerid))
	{
		if(PlayerInfo[playerid][pMember] == 19 || PlayerInfo[playerid][pMember] == 3)
		{
			for(new i =0;i<sizeof(GZInfo);i++)
			{
				if(Player_InRect(playerid,GZInfo[i][gCoords][0], GZInfo[i][gCoords][1],GZInfo[i][gCoords][2],GZInfo[i][gCoords][3]))
				{
					hasArmyUniform[killerid] = 1;
					PlayerInfo[playerid][pModel] =252;
					SendClientMessage(playerid,  COLOR_YELLOW, "Вы потеряли армейскую форму");
					SendClientMessage(killerid,  COLOR_YELLOW2, "Вы сняли с армейца форму, введите /switchskin, чтобы переодеться");
					PlayerInfo[killerid][pLawPoints] -= 2;
					format(string, sizeof(string), "%s потерял армейскую форму", PlayerInfo[playerid][pName]);
					SendFamilyMessage(19,COLOR_YELLOW2, string);
					SendFamilyMessage(3,COLOR_YELLOW2, string);
					SpawnPlayer(playerid);
				}
			}
		}
	}
	if(IsAGang(killerid))
	{
		if(IsACop(playerid))
		{
			for(new i =0;i<sizeof(GZInfo);i++)
			{
				if(Player_InRect(playerid,GZInfo[i][gCoords][0], GZInfo[i][gCoords][1],GZInfo[i][gCoords][2],GZInfo[i][gCoords][3]))
				{
					jailKeys[killerid] += 1;
					SendClientMessage(playerid,  COLOR_YELLOW, "Вы потеряли ключи от камеры!");
					SendClientMessage(killerid,  COLOR_YELLOW, "Вы забрали у полицейского ключи от камеры!");
					PlayerInfo[killerid][pLawPoints] -= 2;
					format(string, sizeof(string), "Полицейский %s потерял ключи от камеры", PlayerInfo[playerid][pName]);
					SendFamilyMessage(1,COLOR_YELLOW2, string);
					SendFamilyMessage(10,COLOR_YELLOW2, string);
					SendFamilyMessage(21,COLOR_YELLOW2, string);
				}
			}
		}
	}
	if(gPlayerCheckpointStatus[playerid] > 4 && gPlayerCheckpointStatus[playerid] < 11)
	{
		Cp_Clear(playerid);
		gPlayerCheckpointStatus[playerid] = CHECKPOINT_NONE;
	}
	Cp_Clear(playerid);

	return 1;
}
