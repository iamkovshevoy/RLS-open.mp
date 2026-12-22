// data: player_info
#if defined _RLS_DATA_PLAYER_INFO_INC
	#endinput
#endif
#define _RLS_DATA_PLAYER_INFO_INC

enum pSpec
{
	Float:Coords[3],
	Float:sPx,
	Float:sPy,
	Float:sPz,
	sPint,
	sLocal,
	sCam,
};


enum pInfo
{
	pLevel,
	pEmail,
	pAdmin,
	pJailPlace,
	pPhoneCall,
	pMilitaryId,
	pHouseCash,
	pIpCheck,
	pBounty,
	pText,
	pHP,
	pCarModel,
	Float:pFuelCar,
	pCarNumber[128],
	pEngineHealth,
	pDonateRank,
	pDonateMoney,
	pRespect,
	pReg,
	pMats,
	pSex,
	pMuted,
	pCrimes,
	pExp,
	pCash,
	pWantedKills,
	pHitmanKills, // contracts done by the player as a hitman
	pPayCheck,
	pJailed,
	pCheatWarns,
	pJailTime,
	pDrugs,
	pLeader,
	pMember,
	pRank,
	pSkin,
	pJob,
	Float:pHealth,
	pInterior,
	pLocation,
	pModel,
	pPhoneNumber,
	pDirectory,
	//--------Последний вход
	pLastLoginDay,
	pLastLoginMonth,
	pLastLoginHour,
	pLastLoginMinute,
	//--------
	pDriverLicense,
	pFlyLicense,
	pBoatLicense,
	pFishLicense,
	pGunLicense,
	pBusinessLicense,
	pHouseKey,
	pBusinessKey,
	pWorkshopKey,
	pLawPoints,
	pDrugAddiction,
	//---------------[ Скилы ]-----
	pSilencedPistol,
	pDesertEagle,
	pShotgun,
	pMP5,
	pAK47,
	pM4,
	pPaydayHad,
	pTutorial,
	pWarns,
	pUnwarns,
	pUnwarnTime,
	pFuel,
	pMarried,
	pMarriedTo[128],
	pDrugsType[128],
	pMushrooms,
	pDrugMoney,
	pMuteTime,
	pBank,
	pDonateScore,
	pPhoneBalance,
	pLocked,
	pDebt,
	pRacketFaction,
	pRacketUsed,
	pWantedStars,
	//------------выдача оружия
	pWeaponSlot2,  //Оружие слот 2
	pWeaponSlot3,  //Оружие слот 3
	pWeaponSlot4,  //Оружие слот 4
	pWeaponSlot5,  //Оружие слот 5
	pWeaponSlot6,  //Оружие слот 5
	pWeaponSlot7,  //Оружие слот 5
	pWeaponSlot8,  //Оружие слот 5
	pWeaponSlot9,  //Оружие слот 5
	pWeaponSlotAmmo2,
	pWeaponSlotAmmo3,
	pWeaponSlotAmmo4,
	pWeaponSlotAmmo5,
	pWeaponSlotAmmo6,
	pWeaponSlotAmmo7,
	pWeaponSlotAmmo8,
	pWeaponSlotAmmo9,
	//-------------
	//==========================Оружие
	// 	pGun0,  //Оружие слот 0
	//	pGun1,  //Оружие слот 1
	//	pGun11, //Оружие слот 11
	//	pAmmo0, //Патроны слот 0
	//	pAmmo11,//Патроны слот 11
	pFbiGunTime,
	pArea51GunTime,
	pLspdGunTime,
	pAirGunTime,
	pDrugTime,
	pBoxStyle,
	pKungFuStyle,
	pKickStyle,
	pBoxSkill,
	pKungFuSkill,
	pKickboxSkill,
	//---------- Тюнинг
	pCarWheels,
	pCarPaintjob,
	pSpoiler,
	pCarBumper1,
	pCarBumper2,
	pCarColor,
	pCarNitro,
	pCarHydraulics,
	//------- MySQL account fields
	pRegDate[16],
	pRegIp[16],
	pBoundIp[16],
	pLastIp[16],
	//------- Runtime only (never saved): the in-game nickname, read once in OnPlayerConnect and after a rename
	pName[MAX_PLAYER_NAME + 1]
	//------- Тюнинг
};
new PlayerInfo[MAX_PLAYERS][pInfo];

// Single entry point for changing a player's cash by a delta; the balance saturates instead of wrapping around on overflow.
stock Cash_Add(playerid, amount)
{
	new cash = PlayerInfo[playerid][pCash];

	if (amount > 0 && cash > cellmax - amount)
	{
		cash = cellmax;
	}
	else if (amount < 0 && cash < cellmin - amount)
	{
		cash = cellmin;
	}
	else
	{
		cash += amount;
	}

	PlayerInfo[playerid][pCash] = cash;

	return cash;
}
