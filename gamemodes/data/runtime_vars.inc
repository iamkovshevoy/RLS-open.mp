// data: runtime_vars
#if defined _RLS_DATA_RUNTIME_VARS_INC
	#endinput
#endif
#define _RLS_DATA_RUNTIME_VARS_INC

//------------------------------------------------------[ Переменные ] ------------
new Masked[MAX_PLAYERS];
new gatemedic; // ВЫ можете по своему я делал для ацтеков
new gatetimeract; // это переменная для таймера…(если вам автоматическое закрытие не нужно не пишите эту строку)
new war = 0;
new cargoJobPickup;
new ReklMSG[8][] = {
	{
		"Это новейшая модель банкомата. Он, как и все остальные, имеет\n"},
	{
		"спутниковую связь с главным сервером. Данная технология\n"},
	{
		"позволяет без труда выполнять переводы со счета на счет,\n"},
	{
		"или оплачивать какие либо услуги.\n\n"},
	{
		"Кроме этого, мы предоставляем рекламные услуги!\n"},
	{
		"Для этого есть некоторые условия:\n\n"},
	{
		"\t1) Проживание в нашем штате не менее 5 лет\n\t2) Иметь на своем счету более $100 000\n\n"},
	{
		"Данная услуга стоит денег, 5000 вирт за объявление!\nВаша реклама / объявление будет отправлена во все банкоматы."}
};
new IPMSG[5][] = {
	{
		"IP проверка обезопасит Ваш аккаунт от взлома!\n"},
	{
		"Если Ваш IP адрес будет изменён, система потребуют ключ безопасности\n\n"},
	{
		"Для того чтобы включить/отключить защиту \n"},
	{
		"Введите /mm - [7] Безопасность\n\n"},
	{
		"Обязательно установите ключ безопасности!\n"}
};
new pName2;
new ChatText[1024] = " ",ChatStat[500];
new startwar = 0;
new parashut;
new dinamic[MAX_PLAYERS];
new apic[MAX_PLAYERS];
new GetChased[MAX_PLAYERS];
new dinamicash[MAX_PLAYERS];
new adEditTarget[MAX_PLAYERS];
new duty[MAX_PLAYERS];
new hitfound = 0;
new legacyHitId = 999;
//--
new GoChase[MAX_PLAYERS];
new tune[MAX_PLAYERS];
new mechanicJob[MAX_PLAYERS];
new repairdvig[MAX_PLAYERS];
new mesto[MAX_PLAYERS];
new pickupex;
new tuneOrdered[MAX_PLAYERS];
new carBumper1[MAX_PLAYERS];
new carBumper2[MAX_PLAYERS];
new carWheels[MAX_PLAYERS];
new carPaintjob[MAX_PLAYERS];
new carColor[MAX_PLAYERS];
new carHydraulics[MAX_PLAYERS];
new carSpoiler[MAX_PLAYERS];
new carNitro[MAX_PLAYERS];
new pickupenter;
//---
new sellzone[MAX_PLAYERS];
new bagCarrySeconds[MAX_PLAYERS];
new usemesh[MAX_PLAYERS];
new play[MAX_PLAYERS];
new PText[MAX_PLAYERS][145]; // last chat line (SA-MP limit 144 + EOS)//в начало
new inZipShop[MAX_PLAYERS];
new trashTrucks[2];
new Flood[MAX_PLAYERS];
new showhelp[MAX_PLAYERS];
new mafiaZoneGangId;
new trashMoney[MAX_PLAYERS];
new umer[MAX_PLAYERS];
new deliveryJobPickup;
new narcoSessionDone[MAX_PLAYERS];
new phoneTaken[MAX_PLAYERS];
new gagged[MAX_PLAYERS];
new med1;
new med2;
new ProposeOffer[MAX_PLAYERS];
new racketFaction[MAX_PLAYERS];
new racketOffer[MAX_PLAYERS];
new CheckStatusTimer;
new ProposedTo[MAX_PLAYERS];
new GotProposedBy[MAX_PLAYERS];
new plateConsent[MAX_PLAYERS];
new chekmatlva[10];
new chekmats[3];
new addd[3];
new adNewsroom[MAX_PLAYERS];
new pepperSprayed[MAX_PLAYERS];
new TicketOffer[MAX_PLAYERS];
new TicketMoney[MAX_PLAYERS];
new g_surf_car[MAX_PLAYERS];      // the vehicle the player drives and guards against car surfing (0 = none)
new g_surf_guard[MAX_VEHICLES];   // guarded vehicles: players surfing on them are pushed off by the single SurfCheck timer
new g_surf_timer;
new Type = 2;
new enterbiz[MAX_PLAYERS];
new changenam[256];
new boxTrainingPoints[MAX_PLAYERS];
new Hptimer;
new gSpectateID[MAX_PLAYERS];
new studioCall[MAX_PLAYERS];
new PlayerDrunk[MAX_PLAYERS];
new send[MAX_PLAYERS];
new alhambraPickup;
new iPlayerAmmo[MAX_PLAYERS];
new iNewPlayerAmmo[MAX_PLAYERS];
new Shot[MAX_PLAYERS];
new workshopPickup[3];
new burger[2];
new pizza[3];
new viaplando;
new tengreen;
new jizzy;
new GotHit[MAX_PLAYERS];
new pigpen;
new Float:trashRoutes[][3] =
{
	{
		2105.2805,-1806.5771,13.5547}, // trash random checkpoint
	{
		-1721.1195,1359.7371,7.1853}, // trash random checkpoint
	{
		-1808.5029,945.5192,24.8906}, // trash random checkpoint
	{
		2083.4275,2224.5137,11.0234}, // trash random checkpoint
	{
		2351.9424,2533.4480,10.8203}, // trash random checkpoint
	{
		2756.7314,2477.3457,11.0625}, // trash random checkpoint
	{
		2638.6826,1849.7474,11.0234}, // trash random checkpoint
	{
		203.3442,-202.2144,1.5781}, // trash random checkpoint
	{
		2332.0339,75.0940,26.6210} // trash random checkpoint
};
//new Payday = 1;
new startnarko[MAX_PLAYERS];
//-------------------Гонки -----------
new raceCheckpointsDone[MAX_PLAYERS];
new arace;
new EndingKartRound = 1;
new KartingPlayers = 0;
new FirstKartWinner = 999;
new PlayerKarting[MAX_PLAYERS];
new SecondKartWinner = 999;
new ThirdKartWinner = 999;
//-------------------Гонки -----------
//------------------------ мото гонки ------------
new motochet[MAX_PLAYERS];
new motorace;
new EndingmotoRound = 1;
new MotoPlayers = 0;
new FirstmotoWinner = 999;
new Playermoto[MAX_PLAYERS];
new SecondmotoWinner = 999;
new ThirdmotoWinner = 999;
//------------------------ мото гонки -------------
//------------ ball ----------
new PaintballPlayers = 0;
new PaintballRound = 1;
new PaintballWinner = 999;
new PaintballWinnerKills = 0;
new PlayerPaintballing[MAX_PLAYERS];
new PlayerPaintballKills[MAX_PLAYERS];
//------------ ball ----------
new PicCP[MAX_PLAYERS];
//---------------------------- [ Автосалон ] --------
//new Text:DRAP;
new createdvehicles[MAX_VEHICLES];
new createdvehs;
new caridhouse[MAX_PLAYERS];
new createdcar;
new carpick;
new carpick2;
new carpick3;
new HitmanPickup;
new HitmanPickupOut;
new world[MAX_PLAYERS];
new world1[MAX_PLAYERS];
new world2[MAX_PLAYERS];
new vcolor1[MAX_PLAYERS];
new vcolor2[MAX_PLAYERS];
new scolor[MAX_PLAYERS];
new scolor1[MAX_PLAYERS];
new VehicleNames[212][] = {
	"Landstalker","Bravura","Buffalo","Linerunner","Pereniel","Sentinel","Dumper","Firetruck","Trashmaster","Stretch","Manana","Infernus",
	"Voodoo","Pony","Mule","Cheetah","Ambulance","Leviathan","Moonbeam","Esperanto","Taxi","Washington","Bobcat","Mr Whoopee","BF Injection",
	"Hunter","Premier","Enforcer","Securicar","Banshee","Predator","Bus","Rhino","Barracks","Hotknife","Trailer","Previon","Coach","Cabbie",
	"Stallion","Rumpo","RC Bandit","Romero","Packer","Monster","Admiral","Squalo","Seasparrow","Pizzaboy","Tram","Trailer","Turismo","Speeder",
	"Reefer","Tropic","Flatbed","Yankee","Caddy","Solair","Berkley's RC Van","Skimmer","PCJ-600","Faggio","Freeway","RC Baron","RC Raider",
	"Glendale","Oceanic","Sanchez","Sparrow","Patriot","Quad","Coastguard","Dinghy","Hermes","Sabre","Rustler","ZR3 50","Walton","Regina",
	"Comet","BMX","Burrito","Camper","Marquis","Baggage","Dozer","Maverick","News Chopper","Rancher","FBI Rancher","Virgo","Greenwood",
	"Jetmax","Hotring","Sandking","Blista Compact","Police Maverick","Boxville","Benson","Mesa","RC Goblin","Hotring A","Hotring B",
	"Bloodring Banger","Rancher","Super GT","Elegant","Journey","Bike","Mountain Bike","Beagle","Cropdust","Stunt","Tanker","RoadTrain",
	"Nebula","Majestic","Buccaneer","Shamal","Hydra","FCR-900","NRG-500","HPV1000","Cement Truck","Tow Truck","Fortune","Cadrona","FBI Truck",
	"Willard","Forklift","Tractor","Combine","Feltzer","Remington","Slamvan","Blade","Freight","Streak","Vortex","Vincent","Bullet","Clover",
	"Sadler","Firetruck","Hustler","Intruder","Primo","Cargobob","Tampa","Sunrise","Merit","Utility","Nevada","Yosemite","Windsor","Monster A",
	"Monster B","Uranus","Jester","Sultan","Stratum","Elegy","Raindance","RC Tiger","Flash","Tahoma","Savanna","Bandito","Freight","Trailer",
	"Kart","Mower","Duneride","Sweeper","Broadway","Tornado","AT-400","DFT-30","Huntley","Stafford","BF-400","Newsvan","Tug","Trailer A","Emperor",
	"Wayfarer","Euros","Hotdog","Club","Trailer B","Trailer C","Andromada","Dodo","RC Cam","Launch","Police Car","Police Car",
	"Police Car","Police Ranger","Picador","S.W.A.T.","Alpha","Phoenix","Glendale","Sadler","L Trailer A","L Trailer B",
	"Stair Trailer","Boxville","Farm Plow","U Trailer" };
//-------------------------------------------------
new JobCarTime[MAX_PLAYERS];
new BusStopTime[MAX_PLAYERS];
new BusStop[MAX_PLAYERS];
new AutoBusJob[MAX_PLAYERS];
new AutoBusCheck[MAX_PLAYERS];
new AutoBusMoney[MAX_PLAYERS];
// /sellgun offers, indexed by the buyer (one pending offer per buyer)
new gunOfferSeller[MAX_PLAYERS] = {INVALID_PLAYER_ID, ...};
new gunOfferSession[MAX_PLAYERS]; // g_auth_session of the seller when the offer was made
new gunOfferWeapon[MAX_PLAYERS];
new gunOfferAmmo[MAX_PLAYERS];
new gunOfferPrice[MAX_PLAYERS];
new PEfir[MAX_PLAYERS];
new Pefir[MAX_PLAYERS];
new robhouse[MAX_PLAYERS];
new BusCP[MAX_PLAYERS];
new TransportDuty[MAX_PLAYERS];
new TransportValue[MAX_PLAYERS];
new TransportMoney[MAX_PLAYERS];
new TransportTime[MAX_PLAYERS];
new TransportCost[MAX_PLAYERS];
new TransportDriver[MAX_PLAYERS];
new WantNickChange[MAX_PLAYERS][MAX_PLAYER_NAME];
new adText[MAX_PLAYERS][128];
// ======== [Коркас спидометра] ======== //
new Text:Box;//переменная главного бокса //
new	Text:Speed;//Переменная текстдрава со словом Speed
new PlayerText:SpeedShow[MAX_PLAYERS];//Переменная показывает скорость автомобиля(отдельна для каждого игрока)
new Text:Fuel;//Переменная текстдрава со словом fuel
new PlayerText:FuelShow[MAX_PLAYERS];//Переменная текстдрава показывающая район(отдельна для каждого игрока)
new Text:Status;//Переменная текстдрава со словом Status
new PlayerText:StatusShow[MAX_PLAYERS];//Переменная текстдрава показывающая status авто(отдельна для каждого игрока)
new PlayerText:KMShow[MAX_PLAYERS];//Переменная текстдрава показывающая status авто(отдельна для каждого игрока)
new str1[64],str2[64];
new g_speedo_cache[MAX_PLAYERS][3]; // last speed, fuel and lock state sent to the speedometer textdraws (-1 = nothing sent yet)
new Float:Fuell[MAX_VEHICLES], Refueling[MAX_PLAYERS], OldFuel[MAX_PLAYERS];
new Text:URL; // one global textdraw for everybody: the global textdraw pool is limited (2048)
//new Text:forum[MAX_PLAYERS];
new Float:RandomSpawn[][4] =
{
	{
		1919.7749, -1760.5482, 13.5469, 10.0},
	{
		1361.9775, -1290.5338, 13.3604, 10.0},
	{
		1137.8004, -1755.2164, 13.5811, 10.0}
};
new STimer[MAX_PLAYERS];
new HealOffer[MAX_PLAYERS];
new HealPrice[MAX_PLAYERS];
new InviteOffer[MAX_PLAYERS];
new logs = 0; // 1 = print every callback name to the console (debug only)
new healServicePrice = 100;
new smsPriceSf = 50;
new smsPriceLs = 50;
new smsPriceLv = 50;
new ringsf = 500;
new ringls = 500;
new ringlv = 500;
new smssf = 0;
new hitpick;
new smsls = 0;
new smslv = 0;
new mask[MAX_PLAYERS];
new gcontract[MAX_PLAYERS];
new fuelPrice[MAX_PLAYERS];
new Text3D:foods[6];
new Text3D:taxiLabel3d[MAX_VEHICLES];
new Text3D:mechanicLabel3d[MAX_VEHICLES];
new Text3D:taxiFareLabel3d[MAX_PLAYERS]; // bus fare label of the driver: indexed by the player only
new jailKeys[MAX_PLAYERS];
new PCash[MAX_PLAYERS];
new DrugOffer[MAX_PLAYERS];
new DrugPrice[MAX_PLAYERS];
new DrugGram[MAX_PLAYERS];
new HotdogOffer[MAX_PLAYERS];
new ZoneOffer[MAX_PLAYERS];
new ZonePrice[MAX_PLAYERS];
new HotdogPrice[MAX_PLAYERS];
new FreeOffer[MAX_PLAYERS];
new SposobOffer[MAX_PLAYERS];
new FreePrice[MAX_PLAYERS];
new cbjstore[128];
new TakingLesson[MAX_PLAYERS];
new vehcreat[MAX_VEHICLES];
new carriesCash[MAX_PLAYERS];
//------------------------------ [ Меню ] ---------------
new Menu:ChoseSkin;
new Menu:bomj[2];
new Menu:skinShopMenu[2];
//------------------------------ [ Меню ] ---------------
new avtopick[MAX_VEHICLES];
// Deleted labels/pickups are forgotten (invalid id), otherwise a second delete would remove a different, newer object with the same id
stock Label_Free(&Text3D:label)
{
	if (label != Text3D:INVALID_3DTEXT_ID)
	{
		Delete3DTextLabel(label);
		label = Text3D:INVALID_3DTEXT_ID;
	}

	return 1;
}

stock Pickup_Free(&pickup)
{
	if (pickup > 0)
	{
		DestroyDynamicPickup(pickup);
		pickup = -1;
	}

	return 1;
}

new startjob[MAX_VEHICLES];
new Text3D:JobText1[MAX_VEHICLES];
new useguns[MAX_PLAYERS];
new golosov[MAX_PLAYERS];
//new VehicleLight[MAX_VEHICLES] = 0;
new clearanim[MAX_PLAYERS];
new ChosenPlayer[MAX_PLAYERS];
new IsLocked[MAX_VEHICLES];
//new Max[MAX_VEHICLES];
new bool:Works[MAX_PLAYERS];
new JobCP[MAX_PLAYERS];
new GruzCP[MAX_PLAYERS];
new usemats[MAX_PLAYERS];
new JobAmmount[MAX_PLAYERS];
new OldSkin[MAX_PLAYERS];
new Employer[MAX_PLAYERS];
new engineStarted[MAX_PLAYERS];
new ProrabID[MAX_PLAYERS];
new Prorab[MAX_PLAYERS];
enum afker
{
	TickEx,
	ChekEx,
	VarEx,
	bool:pSpawnEx,
	bool:AFKEx,
}
new PlayerEx[MAX_PLAYERS][afker];
//new GG
new TT;
new adminAccess[MAX_PLAYERS];
new hasArmyUniform[MAX_PLAYERS];
new proverkaforma[MAX_PLAYERS];
new unban[MAX_PLAYERS];
new Army;
new TieTime[MAX_PLAYERS];
new Rekl[MAX_PLAYERS];
new WantedTime[MAX_PLAYERS];
new Tazer[MAX_PLAYERS];
new TazerTime[MAX_PLAYERS];
new TranPlayer[MAX_PLAYERS];
new Report[MAX_PLAYERS];
new CreatedCars[100];
new CreatedCar = 0;
new SpawnedCar = 0;
new RegistrationStep[MAX_PLAYERS];
new DivorceOffer[MAX_PLAYERS];
new MarriageCeremoney[MAX_PLAYERS];
new incos1;
new incos2;
new incos3;
new incos4;
new incos5;
new incos6;
new arent[MAX_PLAYERS];
new MarryWitness[MAX_PLAYERS];
new MarryWitnessOffer[MAX_PLAYERS];
new PlayerStoned[MAX_PLAYERS];
new MedicCall = 999;
new MedicCallTime[MAX_PLAYERS];
new PoliceCall = 999;
new PoliceCallTime[MAX_PLAYERS];
new MechanicCall = 999;
new MechanicCallTime[MAX_PLAYERS];
new TaxiCall = 999;
new TaxiCallTime[MAX_PLAYERS];
new SpawnChange[MAX_PLAYERS];
new SchoolSpawn[MAX_PLAYERS];
new tutorialTime[MAX_PLAYERS];
new PlayerTazeTime[MAX_PLAYERS];
new ConnectedToPC[MAX_PLAYERS];
new PlayerTied[MAX_PLAYERS];
new PlayerCuffed[MAX_PLAYERS];
new PlayerCuffedTime[MAX_PLAYERS];
new LiveOffer[MAX_PLAYERS];
new LiveOfferls[MAX_PLAYERS];
new LiveOfferlv[MAX_PLAYERS];
new TalkingLive[MAX_PLAYERS];
new TalkingLivels[MAX_PLAYERS];
new TalkingLivelv[MAX_PLAYERS];

// Studio call/interview state per studio (0 = SF, 1 = LS, 2 = LV). The state and the interview partner are separate:
// TalkingLive* used to hold the partner id and was compared with 1/2 as a state, which mixed up players #1/#2 with the states.
#define LIVE_NONE 0
#define LIVE_PHONE 1
#define LIVE_ONAIR 2
new g_live_partner[MAX_PLAYERS][3];
new SelectChar[MAX_PLAYERS];
new SelectCharID[MAX_PLAYERS];
new SelectCharPlace[MAX_PLAYERS];
new CharPrice[MAX_PLAYERS];
new ChosenSkin[MAX_PLAYERS];
new InviteSkin[MAX_PLAYERS];
new CurrentMoney[MAX_PLAYERS];
new CP[MAX_PLAYERS];
new RaceCP[MAX_PLAYERS];
new RepairOffer[MAX_PLAYERS];
new RepairPrice[MAX_PLAYERS];
new RefillOffer[MAX_PLAYERS];
new RefillPrice[MAX_PLAYERS];
new RepairCar[MAX_PLAYERS];
new HouseOffer[MAX_PLAYERS];
new CarOffer[MAX_PLAYERS];
new CarPrice[MAX_PLAYERS];
new HousePrice[MAX_PLAYERS];
new WantedPoints[MAX_PLAYERS];
new WantedLevel[MAX_PLAYERS];
new gPlayerCheckpointStatus[MAX_PLAYERS];
new gPlayerLogged[MAX_PLAYERS];
#define AUTH_PASSWORD_MIN  (6)
#define AUTH_PASSWORD_MAX  (64) // bcrypt only uses the first 72 bytes
#define AUTH_BCRYPT_COST   (BCRYPT_COST)
#define AUTH_SECRET_MIN    (4)
#define AUTH_SECRET_MAX    (32)
#define AUTH_SECRET_PIN    (0) // admin panel PIN
#define AUTH_SECRET_IPKEY  (1) // IP change security key

// What to do once a new password hash is ready
#define AUTH_CHANGE_MENU   (0) // dialog 11: change from the personal menu
#define AUTH_CHANGE_NICK   (1) // dialog 327: new nick approved, password must be re-set

forward Auth_OnRegisterHash(playerid, hashid);
forward Auth_OnRegisterInserted(playerid, session, const hash[]);
forward Auth_OnLoginVerify(playerid, bool:success);
forward Auth_OnLoaded(playerid, session, accountid);
forward Auth_OnChangeHash(playerid, hashid);
forward Auth_OnSecretHash(playerid, hashid);
forward Auth_OnSecretVerify(playerid, bool:success);
forward Acc_OnLookup(playerid, session);

forward bool:Auth_BeginRegister(playerid, const password[]);
forward bool:Auth_BeginLogin(playerid, const password[]);
forward bool:Auth_BeginChange(playerid, const password[], source);
forward bool:Auth_BeginSecretSet(playerid, kind, const secret[]);
forward bool:Auth_BeginSecretCheck(playerid, kind, const secret[]);
forward Auth_ShowPinDialog(playerid);
new MySQL:g_sql = MYSQL_INVALID_HANDLE; // audit mysql: the only database handle
new g_acc_id[MAX_PLAYERS]; // account id of the connected player, 0 = none / not looked up yet
new bool:g_acc_ready[MAX_PLAYERS]; // connect-time account lookup finished
new bool:g_acc_wait_dialog[MAX_PLAYERS]; // login/register dialog is waiting for the lookup
new g_acc_hash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];
new g_acc_pin_hash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];
new g_acc_ipkey_hash[MAX_PLAYERS][BCRYPT_HASH_LENGTH];
