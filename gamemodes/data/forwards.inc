// data: forwards
#if defined _RLS_DATA_FORWARDS_INC
	#endinput
#endif
#define _RLS_DATA_FORWARDS_INC

//------------------------------------------------------[ Форварды] ------------
forward UnfreezePlayer(playerid);
forward Gate_CloseMedic(playerid); // в конце это будет пабликом закрытых ворот
forward OnPlayerAmmoChange(playerid, newammo, oldammo);
//forward cheatergun(playerid);
forward StopMusic();
forward CarMods_Reset(playerid);
forward AFKProcessor();
Weapons_Reset(playerid);
forward ClearMarriage(playerid);
forward IsAFoods(playerid);
forward Health_Check();
forward Auth_ShowEntry(playerid);
forward SendFamilyMessage(family, color, const string[]);
forward PrintSBizInfo(playerid,targetid);
forward PrintBizInfo(playerid,targetid);
forward IsATrashTruck(carid);
forward Hit_Search(playerid);
forward PrintAvtoInfo(playerid,targetid);
forward Prop_LoadShops();
forward Prop_LoadWorkshops();
forward Prop_LoadBusinesses();
forward LoadBankMafia();
forward LoadBankFrac();
forward SaveBankMafia();
forward SaveBankFrac();
forward SetPlayerCriminal(playerid,declare,const reason[]);
forward IsAGang(playerid);
forward IsAMafia(playerid);
forward SendJobMessage(job, color, const string[]);
forward IsAMedic(playerid);
forward IsAMayor(playerid);
forward IsTaxExempt(playerid);
forward Menus_Create();
forward PlayerToPoint(Float:radi, playerid, Float:x, Float:y, Float:z);
forward PlayerToPoint(Float:radi, playerid, Float:x, Float:y, Float:z);
//forward GiveGun(playerid);
forward LoadMaterials();
forward SaveMaterials();
forward Prop_LoadHouses();
forward LockCar(carid);
forward Vehicle_EngineCheck();
forward UnLockCar(carid);
forward Timer_Advert();
forward ShowStats(playerid,targetid);
forward OnPropUpdate();
forward Prop_SaveNow();
forward Score_UpdateAll();
forward SetPlayerSpawn(playerid);
//forward SetPlayerSkills(playerid);
forward Broadcast_Admin(color,const string[],level);
forward GetClosestPlayer(p1);
forward SetPlayerUnjail();
forward OtherTimer();
forward Timer_Second();
forward IsAMatsCar(carid);
forward IsAPlane(carid);
forward IsABoat(carid);
forward IsCategoryBVehicle(carid);
forward IsAArm(playerid);
forward IsABus(carid);
forward IsACop(playerid);
forward Float:GetDistanceBetweenPlayers(p1,p2);
forward GameModeExitFunc();
forward SetPlayerWeapons(playerid);
forward SetPlayerToTeamColor(playerid);
//forward GameModeInitExitFunc();
forward split(const strsrc[], strdest[][], delimiter);
forward OnPlayerLogin(playerid,password[]);
forward OnPlayerUpdateRL(playerid);
forward OnPlayerRegister(playerid);
forward ProxDetector(Float:radi, playerid, string[],col1,col2,col3,col4,col5);
forward ProxDetectorS(Float:radi, playerid, targetid);
forward Vehicle_InitLocks(playerid);
//forward SyncTime();
forward Timer_Sync();
forward PayDay();
forward CustomPickups();
forward Time_ShiftHour(hour);
new g_noParams[1]; // empty argument list for direct callcmd:: calls
forward Ads_Enable();
forward Dchat_Enable();
forward Log_Money(string[]);
forward Log_Pay(string[]);
forward Log_Admin(string[]);
//forward Cash_Get(playerid); 													// Вместо GetPlayerMoney
forward CreateVehicles();
forward CreateObjects();
forward LoadGZ();
forward SaveGZ();
forward GangZone_BattleCheck();
forward Acc_SaveNow(playerid);
//---------------------------- paint ball -----------------
forward PaintballEnded();
forward StartPaintball();
//---------------------------- paint ball -----------------
//------------------------- Гонка --------------------
forward RaceEnded();
forward StartRace();
forward StartRaceTwo();
//Таймеры 1,2,3
forward StartRace1();
forward StartRace2();
forward StartRace3();
///
//---------------------  мото гонка -----------------
forward MotoRaceEnded();
forward StartMotoRace();
forward StartMotoRaceTwo();
//Таймеры 1,2,3
forward StartMotoRace1();
forward StartMotoRace2();
forward StartMotoRace3();
forward bool:Hitman_CanInvite(playerid);
forward bool:Hitman_CanUninvite(playerid);
forward bool:Hit_IsOpen(target);
