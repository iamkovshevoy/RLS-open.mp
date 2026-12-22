// core: connect and disconnect
#if defined _RLS_CORE_CONNECT_INC
	#endinput
#endif
#define _RLS_CORE_CONNECT_INC

// The nickname is read once here; the code uses PlayerInfo[playerid][pName] instead of GetPlayerName
hook OnPlayerConnect@0(playerid)
{
	GetPlayerName(playerid, PlayerInfo[playerid][pName], MAX_PLAYER_NAME + 1);

	return 1;
}

stock Connect_ResetState(playerid)
{
	ProrabID[playerid] = INVALID_PLAYER_ID;
	Prorab[playerid] = INVALID_PLAYER_ID;
	bagCarrySeconds[playerid] = 999;
	usemesh[playerid] = 0;
	TransportDuty[playerid] = 0;
	ResetPlayerWeapons(playerid);
	tune[playerid] = 0;
	duty[playerid] =0;
	ZoneOffer[playerid] = 999;
	ZonePrice[playerid] = 0;
	GoChase[playerid] = 999;
	SetPlayerHealth(playerid, 100);
	trashMoney[playerid] = 0;
	showhelp[playerid] = 0;
	play[playerid] = 0;
	TextDrawHideForPlayer(playerid,Box);
	TextDrawHideForPlayer(playerid,Speed);
	PlayerTextDrawHide(playerid, SpeedShow[playerid]);
	TextDrawHideForPlayer(playerid,Fuel);
	PlayerTextDrawHide(playerid, FuelShow[playerid]);
	TextDrawHideForPlayer(playerid,Status);
	PlayerTextDrawHide(playerid, StatusShow[playerid]);
	PlayerTextDrawHide(playerid, KMShow[playerid]);
	carPaintjob[playerid] = 255;
	HotdogOffer[playerid] = 999;
	HotdogPrice[playerid] = 999;
	carColor[playerid] = 255;
	carSpoiler[playerid] = 0;
	carWheels[playerid] = 0;
	carBumper1[playerid] = 0;
	carBumper2[playerid] = 0;
	carNitro[playerid] = 0;
	carHydraulics[playerid] = 0;
	DrugOffer[playerid] = 999;
	DrugPrice[playerid]= 999;
	DrugGram[playerid]= 999;
	ZoneOffer[playerid]= 999;
	ZonePrice[playerid]= 999;
	FreeOffer[playerid]= 999;
	PlayerEx[playerid][pSpawnEx] = false;
	PlayerEx[playerid][AFKEx] = false;
	TicketOffer[playerid] = 999; TicketMoney[playerid] = 0;
	ClearMarriage(playerid);
	ProposeOffer[playerid] = 999; MarryWitness[playerid] = 999; MarryWitnessOffer[playerid] = 999; InviteOffer[playerid] = 999; MarriageCeremoney[playerid] = 0; ProposedTo[playerid] = 999; GotProposedBy[playerid] = 999; DivorceOffer[playerid] = 999;
	SetPlayerMapIcon(playerid,47,1414.0972,-1701.0652,13.5395,52,0);//банк
	boxTrainingPoints[playerid] = 0;
	mechanicJob[playerid] = 999;
	GetChased[playerid] = 999;
	mesto[playerid] = 999;
	TextDrawShowForPlayer(playerid, URL);
	TextDrawHideForPlayer(playerid, Box);
	if ( playerid > maxPlayerID ) maxPlayerID = playerid;
	STimer[playerid] = 0; // the speedometer timer runs only while the player drives (OnPlayerStateChange)
}

stock Connect_Textdraws(playerid)
{
	SpeedShow[playerid] = CreatePlayerTextDraw(playerid, 355.000000,400.000000,"0"); //сам Text Draw km/h
	PlayerTextDrawBackgroundColour(playerid, SpeedShow[playerid],COLOR_BLACK);//обводка текста
	PlayerTextDrawLetterSize(playerid, SpeedShow[playerid],0.399999,2.010000);//размер текста
	PlayerTextDrawFont(playerid, SpeedShow[playerid],TEXT_DRAW_FONT:3);//стиль
	PlayerTextDrawColour(playerid, SpeedShow[playerid],COLOR_BLUE);//цвет текста
	PlayerTextDrawSetOutline(playerid, SpeedShow[playerid],1);//размер обводки
	PlayerTextDrawSetProportional(playerid, SpeedShow[playerid],true);
	PlayerTextDrawSetShadow(playerid, SpeedShow[playerid],1);//тень

	StatusShow[playerid] = CreatePlayerTextDraw(playerid, 425.000000,420.000000, "_");//сам Text Draw Status
	PlayerTextDrawBackgroundColour(playerid, StatusShow[playerid], COLOR_BLACK);//обводка текста
	PlayerTextDrawLetterSize(playerid, StatusShow[playerid],0.399999,1.010000);//размер текста
	PlayerTextDrawFont(playerid, StatusShow[playerid], TEXT_DRAW_FONT:1);//стиль
	PlayerTextDrawColour(playerid, StatusShow[playerid], COLOR_GREEN);//цвет текста
	PlayerTextDrawSetOutline(playerid, StatusShow[playerid], 1);//размер обводки
	PlayerTextDrawSetProportional(playerid, StatusShow[playerid],true);
	PlayerTextDrawSetShadow(playerid, StatusShow[playerid],1);//тень

	g_speedo_cache[playerid][0] = -1;
	g_speedo_cache[playerid][1] = -1;
	g_speedo_cache[playerid][2] = -1;
	KMShow[playerid] = CreatePlayerTextDraw(playerid, 385.000000,410.000000, "_");//сам Text Draw Status
	PlayerTextDrawBackgroundColour(playerid, KMShow[playerid], COLOR_BLACK);//обводка текста
	PlayerTextDrawLetterSize(playerid, KMShow[playerid],0.399999,1.010000);//размер текста
	PlayerTextDrawFont(playerid, KMShow[playerid], TEXT_DRAW_FONT:1);//стиль
	PlayerTextDrawColour(playerid, KMShow[playerid], 0x6495EDFF);//цвет текста
	PlayerTextDrawSetOutline(playerid, KMShow[playerid], 1);//размер обводки
	PlayerTextDrawSetProportional(playerid, KMShow[playerid],true);
	PlayerTextDrawSetShadow(playerid, KMShow[playerid],1);//тень

	FuelShow[playerid] = CreatePlayerTextDraw(playerid, 425.000000,390.000000, "_");//сам Text Draw fuel
	PlayerTextDrawBackgroundColour(playerid, FuelShow[playerid], COLOR_BLACK);//обводка текста
	PlayerTextDrawLetterSize(playerid, FuelShow[playerid],0.399999,1.010000);//размер текста
	PlayerTextDrawFont(playerid, FuelShow[playerid], TEXT_DRAW_FONT:1);//стиль
	PlayerTextDrawColour(playerid, FuelShow[playerid], COLOR_RED);//цвет текста
	PlayerTextDrawSetOutline(playerid, FuelShow[playerid], 1);//размер обводки
	PlayerTextDrawSetProportional(playerid, FuelShow[playerid],true);
	PlayerTextDrawSetShadow(playerid, FuelShow[playerid],1);//тень
}

stock Connect_Counters(playerid)
{
	for(new i =0;i<120;i++)
	{
		GangZoneShowForPlayer(playerid,GZInfo[i][gID],GetGangZoneColor(i));
	}
}

stock Connect_ResetJobs(playerid)
{
	MatsArmyCar[playerid]=0;
	AutoBusJob[playerid] = 0 ;AutoBusCheck[playerid] = 0; AutoBusMoney[playerid] = 0;
	BusStop[playerid] = 0; JobCarTime[playerid] = 0; BusStopTime[playerid] = 0;

	SpawnChange[playerid] = 1;
	CharPrice[playerid] = 0;
	SelectCharID[playerid] = 0;
	raceCheckpointsDone[playerid] = 0;
	RaceCP[playerid] = 0;
	PicCP[playerid] = 0;
	SelectChar[playerid] = 0;
	PhoneOnline[playerid] = 0;
	ChosenSkin[playerid] = 0;
	InviteSkin[playerid] = 0;
	PEfir[playerid] = 255; Pefir[playerid] = 0;
	TransportValue[playerid] = 0; TransportMoney[playerid] = 0; TransportTime[playerid] = 0; TransportCost[playerid] = 0; TransportDriver[playerid] = 999;
	SchoolSpawn[playerid] = 0;
	Works[playerid] = false;
	JobCP[playerid] = 0;
	GruzCP[playerid] = 0;
	JobAmmount[playerid] = 0;
	OldSkin[playerid] = 320;
	TakingLesson[playerid] = 0;
	Employer[playerid] = 999;
	CurrentMoney[playerid] = 0; CP[playerid] = 0; RaceCP[playerid] = 0; SpawnChange[playerid] = 1;
	Live_Clear(playerid); LiveOffer[playerid] = 999;LiveOfferlv[playerid] = 999; LiveOfferls[playerid] = 999;
	TranPlayer[playerid] = 999;
	RepairOffer[playerid] = 999; RepairPrice[playerid] = 0; HouseOffer[playerid] = 999; HousePrice[playerid] = 0;CarOffer[playerid] = 999; CarPrice[playerid] = 0;RepairCar[playerid] = 0; TieTime[playerid] = 0;
	RefillOffer[playerid] = 999; RefillPrice[playerid] = 0;
	PlayerCuffed[playerid] = 0; PlayerCuffedTime[playerid] = 0;
	RegistrationStep[playerid] = 0; DrugGram[playerid] = 0; ConnectedToPC[playerid] = 0;
	WantedPoints[playerid] = 0;
	WantedLevel[playerid] = 0;
	SafeTime[playerid] = 60;  PlayerTied[playerid] = 0;
	Mobile[playerid] = NO_PLAYER;
	Tel[playerid] = 255;
	WantedTime[playerid] = 0;
	Rekl[playerid] = 1;
	Report[playerid] = 0;
	gOoc[playerid] = 0; gNews[playerid] = 1;lNews[playerid] = 0; LvNews[playerid] = 1; BigEar[playerid] = 0; gDice[playerid] = 0; gFam[playerid] = 0;
	gPlayerLogged[playerid] = 0; gPlayerAccount[playerid] = 0; 
	PlayerTazeTime[playerid] = 0; PlayerStoned[playerid] = 0;
	tutorialTime[playerid] = 0;
	/*narko[playerid] = 0;*/
	PlayerDrunk[playerid] = 0;
	MarryWitness[playerid] = 999; MarryWitnessOffer[playerid] = 999; MarriageCeremoney[playerid] = 0; racketOffer[playerid] = 999;
}

stock Connect_ResetAccount(playerid)
{
	Cash_GiveVisual(playerid,PlayerInfo[playerid][pCash]);
	PlayerInfo[playerid][pDrugAddiction] = 0;//нарко  зависимость
	PlayerInfo[playerid][pLevel] = 0;
	PlayerInfo[playerid][pAdmin] = 0;
	PlayerInfo[playerid][pHouseCash] = 0;
	PlayerInfo[playerid][pIpCheck] = 0;
	PlayerInfo[playerid][pDirectory] = 0;
	PlayerInfo[playerid][pJob] = 0;
	PlayerInfo[playerid][pDriverLicense] = 0;
	PlayerInfo[playerid][pBusinessLicense] = 0;
	PlayerInfo[playerid][pFlyLicense] = 0;
	PlayerInfo[playerid][pBoatLicense] = 0;
	PlayerInfo[playerid][pFishLicense] = 0;
	PlayerInfo[playerid][pGunLicense] = 0;
	PlayerInfo[playerid][pMats] = 0;
	PlayerInfo[playerid][pHouseKey] = NO_HOUSE;
	PlayerInfo[playerid][pBusinessKey] = NO_BUSINESS;
	PlayerInfo[playerid][pWorkshopKey] = NO_WORKSHOP;
	PlayerInfo[playerid][pDonateRank] = 0;
	PlayerInfo[playerid][pRespect] = 0;
	PlayerInfo[playerid][pReg] = 0;
	PlayerInfo[playerid][pSex] = 0;
	PlayerInfo[playerid][pSkin] = 90;
	OldSkin[playerid] = GetPlayerSkin(playerid);
	ChosenSkin[playerid] = OldSkin[playerid];
	InviteSkin[playerid] = OldSkin[playerid];
	PlayerInfo[playerid][pExp] = 1;
	PlayerInfo[playerid][pFbiGunTime] = 0; //таймер оружия
	PlayerInfo[playerid][pArea51GunTime] = 0;
	PlayerInfo[playerid][pLspdGunTime] = 0;
	PlayerInfo[playerid][pAirGunTime] = 0;
	PlayerInfo[playerid][pDrugTime] = 0;
	Weapons_Reset(playerid);
	PlayerInfo[playerid][pSilencedPistol] = 0;
	PlayerInfo[playerid][pDesertEagle] = 0;
	PlayerInfo[playerid][pShotgun] = 0;
	PlayerInfo[playerid][pMP5] = 0;
	PlayerInfo[playerid][pAK47] = 0;
	PlayerInfo[playerid][pM4] = 0;
	PlayerInfo[playerid][pWantedKills] = 0;
	PlayerInfo[playerid][pHitmanKills] = 0;
	PlayerInfo[playerid][pPayCheck] = 0;
	PlayerInfo[playerid][pJailed] = 0;
	PlayerInfo[playerid][pCheatWarns] = 0;
	PlayerInfo[playerid][pJailTime] = 0;
	PlayerInfo[playerid][pDrugs] = 0;
	PlayerInfo[playerid][pLeader] = 0;
	PlayerInfo[playerid][pMember] = 0;
	PlayerInfo[playerid][pHealth] = 100.0;
	PlayerInfo[playerid][pInterior] = 0;
	PlayerInfo[playerid][pLocation] = NO_LOCAL;
	PlayerInfo[playerid][pModel] = 230;
	PlayerInfo[playerid][pPaydayHad] = 1;
	PlayerInfo[playerid][pTutorial] = 0;
	PlayerInfo[playerid][pWarns] = 0;
	PlayerInfo[playerid][pLocked] = 0;
	PlayerInfo[playerid][pBank] = 0;
	PlayerInfo[playerid][pDonateScore] = 0;
	PlayerInfo[playerid][pBoxSkill] = 0;
	PlayerInfo[playerid][pKungFuSkill] = 0;
	PlayerInfo[playerid][pKickboxSkill] = 0;
	PlayerInfo[playerid][pCarModel] = 0;
	PlayerInfo[playerid][pMuteTime] = 0;
	PlayerInfo[playerid][pPhoneBalance] = 0;
	PlayerInfo[playerid][pMushrooms] = 0;
	PlayerInfo[playerid][pFuel] = 0;
	GotHit[playerid] = 0;
	PlayerArmor[playerid] = 0;
	SetPlayerArmour(playerid,0);
	SetPlayerColor(playerid,COLOR_WHITE);
}

public OnPlayerConnect(playerid)
{
#if defined __DEBUG
	print("OnPlayerConnect");
#endif
	Connect_ResetState(playerid);
	Connect_Textdraws(playerid);
	Connect_Counters(playerid);
	Connect_ResetJobs(playerid);
	Connect_ResetAccount(playerid);
	//-------------------------------------
	// Логотип
	TextDrawShowForPlayer(playerid, URL);
	// форум

	// audit f4: no class screen (Spawn / arrows): the player waits in spectating mode until login
	TogglePlayerSpectating(playerid, true);
	Acc_Lookup(playerid); // audit mysql: here, not in a hook, so pName is already set
	Auth_ShowEntry(playerid);

	return 1;
}

//-------------------------------- Конец диалога -----------------------------------
stock Disc_Vehicles(playerid)
{
	if(PlayerInfo[playerid][pJob]  ==2)
	{
		if(gcontract[playerid] == 1)
		{
			Label_Free(mechanicLabel3d[GetPlayerVehicleID(playerid)]);
			gcontract[playerid] = 0;
		}
	}
	if(gPlayerLogged[playerid] == 1 && PlayerInfo[playerid][pHouseKey] != NO_HOUSE && caridhouse[playerid] > 0)
	{
		DestroyVehicle(caridhouse[playerid]);
		caridhouse[playerid] = 0;

		if(createdcar > 0)
		{
			createdcar -=1;
		}
	}
}

stock Disc_Jobs(playerid)
{
	inZipShop[playerid] = 0;
	if (mechanicJob[playerid] >= 0 && mechanicJob[playerid] < 3)
	{
		AvtoInfo[mechanicJob[playerid]][abWorkers] -= 1;

		if (AvtoInfo[mechanicJob[playerid]][abWorkers] < 0)
		{
			AvtoInfo[mechanicJob[playerid]][abWorkers] = 0;
		}
	}
	mechanicJob[playerid] = 999;
	format(WantNickChange[playerid],MAX_PLAYER_NAME,"");
	if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
	ebanksf[playerid] = 0;
	if(PlayerInfo[playerid][pJob] == 7)
	{
		PlayerInfo[playerid][pJob] = 0;
	}
	if(SelectChar[playerid] == 255)
	{
		SetPlayerSkin(playerid, OldSkin[playerid]);
		PlayerInfo[playerid][pSkin] = OldSkin[playerid];
		SelectChar[playerid] = 0;
	}
}

stock Disc_Places(playerid)
{
	tune[playerid] = 0;
	trashMoney[playerid] = 0;
	showhelp[playerid] = 0;
	Flood[playerid] = 0;
	plateConsent[playerid] = 0;
	if (mesto[playerid] >= 0 && mesto[playerid] < 3)
	{
		AvtoInfo[mesto[playerid]][abPlaces] = 255;
	}
}

stock Disc_Hunted(playerid)
{
	Hit_Release(playerid);

	if(GotHit[playerid] > 0)
	{
		if(GetChased[playerid] < 999)
		{
			if(IsPlayerConnected(GetChased[playerid]))
			{
				SendClientMessage(GetChased[playerid], COLOR_YELLOW,  " * Ваша цель покинула сервер.");
				GoChase[GetChased[playerid]] = 999;
			}
		}
	}
}

stock Disc_Reset(playerid)
{
	SelectCharPlace[playerid] = 0;
	CharPrice[playerid] = 0;
	SelectCharID[playerid] = 0;
	SelectChar[playerid] = 0;
	PicCP[playerid] = 0;
	repairdvig[playerid] = 0;
	phoneTaken[playerid] = 0;
	gagged[playerid] = 0;
}

stock Disc_AdminLeave(playerid)
{
	new string[128];

	if(PlayerInfo[playerid][pAdmin] > 0)
	{
		adminAccess[playerid] = 0;
		format(string, sizeof(string), "[%i] %s вышел",playerid,PlayerInfo[playerid][pName]);
		Broadcast_Admin(COLOR_LIGHTRED,string,1);
		format(string, sizeof(string), "- Админ лвл: %i",PlayerInfo[playerid][pAdmin]);
		Broadcast_Admin(COLOR_LIGHTRED,string,6);
	}
}

stock Disc_Cleanup(playerid)
{
	umer[playerid] = 0;
	PlayerKarting[playerid] = 0;
	PicCP[playerid] = 0;
	pepperSprayed[playerid] =0;
	motochet[playerid] = 0;
	enterbiz[playerid] = 0;
	PlayerEx[playerid][VarEx] = 0;
	SurfGuard_Off(playerid);
	PlayerTextDrawDestroy(playerid, SpeedShow[playerid]);
	PlayerTextDrawDestroy(playerid, FuelShow[playerid]);
	PlayerTextDrawDestroy(playerid, StatusShow[playerid]);
	PlayerTextDrawDestroy(playerid, KMShow[playerid]);
	Speedo_Stop(playerid);
	PlayerPaintballing[playerid] = 0;
	arenda[playerid] = 0;
	raceCheckpointsDone[playerid] =0;
	arenda[playerid] = 0;
	PlayerInfo[playerid][pDrugTime] = 0;
	hasArmyUniform[playerid] = 0;
	proverkaforma[playerid] = 0;
	PlayerInfo[playerid][pMushrooms] = 0;
	jailKeys[playerid] = 0;
	SetPlayerSkills(playerid);
	SelectCharPlace[playerid] = 0;
	CharPrice[playerid] = 0;
	SelectCharID[playerid] = 0;
	SelectChar[playerid] = 0;
	OnPlayerUpdateRL(playerid);
}

// Whoever was talking to (or dialling) the leaving player gets the line cut, so the id is not inherited by the next player
stock Disc_Phone(playerid)
{
	foreach (new i : Player)
	{
		if (i != playerid && Mobile[i] == playerid)
		{
			Mobile[i] = NO_PLAYER;
			CellTime[i] = 0;
			SetPlayerSpecialAction(i, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
			SendClientMessage(i, COLOR_GRAD2, "Абонент положил(a) трубку");
		}
	}

	Mobile[playerid] = NO_PLAYER;
	CellTime[playerid] = 0;
}

stock Disc_Transport(playerid)
{
	new string[128];

	if(TransportCost[playerid] > 0 && TransportDriver[playerid] < 999)
	{
		if(IsPlayerConnected(TransportDriver[playerid]))
		{
			TransportMoney[TransportDriver[playerid]] += TransportCost[playerid];
			format(string, sizeof(string), "~g~+%i",TransportCost[playerid]);
			TransportTime[TransportDriver[playerid]] = 0;
			TransportCost[TransportDriver[playerid]] = 0;
			GameTextForPlayer(TransportDriver[playerid], string, 5000, 1);
		}
	}
}

// Forget every pending offer made BY the leaving player, so a new player who takes the same slot cannot be "accepted" by a stale /use.
static Disc_Offers(playerid)
{
	foreach (new i : Player)
	{
		if (ProposeOffer[i] == playerid) ProposeOffer[i] = 999;
		if (racketOffer[i] == playerid) racketOffer[i] = 999;
		if (TicketOffer[i] == playerid) TicketOffer[i] = 999;
		if (HealOffer[i] == playerid) HealOffer[i] = INVALID_PLAYER_ID;
		if (DrugOffer[i] == playerid) DrugOffer[i] = 999;
		if (HotdogOffer[i] == playerid) HotdogOffer[i] = 999;
		if (ZoneOffer[i] == playerid) ZoneOffer[i] = 999;
		if (FreeOffer[i] == playerid) FreeOffer[i] = 999;
		if (MarryWitnessOffer[i] == playerid) MarryWitnessOffer[i] = 999;
		if (LiveOffer[i] == playerid) LiveOffer[i] = 999;
		if (LiveOfferls[i] == playerid) LiveOfferls[i] = 999;
		if (LiveOfferlv[i] == playerid) LiveOfferlv[i] = 999;
		if (RepairOffer[i] == playerid) RepairOffer[i] = 999;
		if (RefillOffer[i] == playerid) RefillOffer[i] = 999;
		if (HouseOffer[i] == playerid) HouseOffer[i] = 999;
		if (CarOffer[i] == playerid) CarOffer[i] = 999;
	}
}

public OnPlayerDisconnect(playerid, reason)
{
	adText[playerid][0] = EOS;

	Disc_Vehicles(playerid);
	Disc_Jobs(playerid);
	Disc_Places(playerid);
	Disc_Hunted(playerid);
	Disc_Reset(playerid);
	Disc_AdminLeave(playerid);
	Disc_Cleanup(playerid);
	Disc_Transport(playerid);
	Disc_Phone(playerid);
	Disc_Offers(playerid);
	return 1;
}
