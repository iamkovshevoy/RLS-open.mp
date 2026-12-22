# Stage A: DB-facing names (enum fields = SQL column names)

Format: `old -> new`. Entries marked `?` are my reading of the transliteration; please correct them before I apply.
Everything not listed stays as is. After approval: one whole-word replace in rls.pwn, commands/, modules/,
regenerated `sql/001_accounts.sql`, `sql/002_properties.sql`, seed files, and no DB data exists yet to migrate.

## pInfo (accounts)
pMestoJail -> pJailPlace ?
pZvonok -> pPhoneCall ?
pVoennik -> pMilitaryId ?
pIpReg -> pRegIpLegacy  (duplicate of pRegIp, I will check and merge)
pHousecash -> pHouseCash
pProverkaip -> pIpCheck
pHeadValue -> pBounty ?
pKeyip -> pIpKey
pDataReg -> pRegDay ?   pMes -> pRegMonth   pGod -> pRegYear
pOgran -> pRobberyCooldown ?
pNumbercar -> pCarNumber
pProz -> pLoginCount ?  (please tell me what it really is)
pBeg -> pRun ?
pDonatemoney -> pDonateMoney   pDonatechet -> pDonateScore ?
pWantedDeaths -> pWantedKills ?
pPayCheck -> pPayCheck (ok)
pCheat -> pCheatWarns ?
pAlcoholPerk -> pAlcoholPerk (ok)
pVodPrava -> pDriverLicense   pFlyLic -> pFlyLicense   pBoatLic -> pBoatLicense   pFishLic -> pFishLicense   pGunLic -> pGunLicense   pBizLic -> pBusinessLicense
pPhousekey -> pHouseKey   pPbiskey -> pBusinessKey   pAvtomas -> pWorkshopKey ?
pZakonp -> pLawPoints ?
pNarcoZavisimost -> pDrugAddiction   pNarcoLomka -> pDrugWithdrawal
pSDPistol -> pSilencedPistol   pDesertEagle -> pDesertEagle (ok)  pShotGun -> pShotgun
pPayDay -> pPayday   pPayDayHad -> pPaydayHad
pTut -> pTutorial ?
punWarns -> pUnwarns ?  punWarnstime -> pUnwarnTime
pMarried / pMarriedTo -> ok
pDrug -> pDrugsType ?   pGrib -> pMushrooms   pDrugmoney -> pDrugMoney
pMuteTime ok   pDolg -> pDebt   pKrisha -> pRacketFaction ?   pUseKrisha -> pRacketUsed ?
pZvezdi -> pWantedStars   pDostup -> pAdminAccess ?
pSlot1..11 -> pWeaponSlot1..11   pSlotammo1..11 -> pWeaponSlotAmmo1..11
pGun2..10 -> pWeapon2..10   pAmmo1..10 -> pWeaponAmmo1..10
pVhoddata -> pLastLoginDay   pVhodMes -> pLastLoginMonth   pVhodchas -> pLastLoginHour   pVhodminute -> pLastLoginMinute
pGunfbiTime -> pFbiGunTime   pGun51Time -> pArea51GunTime   pGunlspdTime -> pLspdGunTime   pGunaviaTime -> pAirGunTime
pDrugtime -> pDrugTime   pBoxstyle -> pBoxStyle   pKstyle -> pKungFuStyle   pKickstyle -> pKickStyle
pBoxSkill ok  pKongfuSkill -> pKungFuSkill  pKickboxSkill -> pKickboxSkill
pKolesocar -> pCarWheels   pPokraska -> pCarPaintjob   pSpoiler ok  pBamper1/2 -> pCarBumper1/2
pCvet -> pCarColor   pNitro -> pCarNitro   pGidra -> pCarHydraulics
pPnumber -> pPhoneNumber   pPhoneBook ok  pDirectory ok  pSHealth -> pStartHealth ?
pPlayerid -> pPlayerId

## hInfo (houses)
hHel -> hHealth ?   hKlass -> hClass   hVec -> hVehicleModel   hVcol1/2 -> hVehicleColor1/2
hVehSost -> hVehicleCondition ?   hSost -> hCondition ?   hMIcon -> hMapIcon   hCarx.. -> hCarX..

## bInfo / sbInfo / abInfo
bCena -> bPrice   bPriceProd -> bProductPrice   b2Till -> bTill2   bZahvat -> bCapture
sbCena -> sbPrice  sbPriceProd -> sbProductPrice  s2bTill -> sbTill2
abArenda -> abRent   abZp -> abSalary   Rab -> abWorkers   Poset -> abVisits   Mesto -> abPlaces ?   abWorld ok
GzoneInfo: gFrakVlad -> gOwnerFaction   gNapad -> gAttack   gCoords ok

Stage B (after A): translit globals and public functions (e.g. SendFamilyMessage ok, zavodis, smspricesf, healpric, PlayerCuffed ok ...),
done in batches with a printed map for each batch.
