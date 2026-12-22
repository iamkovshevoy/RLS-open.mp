// data: world_vars
#if defined _RLS_DATA_WORLD_VARS_INC
	#endinput
#endif
#define _RLS_DATA_WORLD_VARS_INC

new CallCost[MAX_PLAYERS];
new gPlayerAccount[MAX_PLAYERS];
new gCarLock[MAX_VEHICLES];
new noooc = 1;
new adds = 1;
new dchat = 1;
new addtimer = 60000;
new dtimer = 30000;
new ghour = 0;
new gminute = 0;
new gsecond = 0;
new realtime = 1;
new wtime = 15;
new callcost = 10; //20 seconds
new realchat = 1;
new timeshift = 0;
new shifthour;
new othtimer;
new synctimer;
new loadtimer[MAX_PLAYERS]; // per player: a shared timer made the second loader cancel the first one
new unjailtimer;
new pickuptimer;
//new spectatetimer;
new levelexp = 4;
new cchargetime = 60;
//############################Система повозки матов#################################
new MatsArmyCar[MAX_PLAYERS];
new VertMats[MAX_PLAYERS];// переменная
new vertmatbi = 0;// Маты в вертолёте
//============================[Склады ]===========================
new armmatbi = 50000;// 51
new armmatsf = 50000;// Склад армии сф
new lspdmatbi = 50000;// Склад ЛСПД
new sfpdmats = 50000;// Склад sfpd
new lvpdmats = 50000;// Склад lvpd
new fbimats = 50000;// Склад FBI
new yakuzamats = 50000;// Склад як
new rmmats = 50000;// Склад rm
new lcnmats = 50000;// Склад lcn
//-------------------------Банды-----------------------
new rifamatbi = 50000;// Склад Рифа
new ballasmatbi = 50000;// Склад Баллас
new groovmatbi = 50000;// Склад Грув
new vagosmatbi = 50000;// Склад Вагос
new aztekmatbi = 50000;// Склад Ацтеков
new pickups;
new Float:TeleportDest[MAX_PLAYERS][3];

//------------------------------------[ Фуры ] -------------------
new benzovoz[10],comptruck[9],mater[6];
new matsfuravagos[1],matsfuragrove[1], matsfuraactek[1],matsfurarifa[1],matsfura[1];
new lsnewscar[6],lvnewscar[6],lvpdcar[15];
new liccar[10],hotdogcar[9],taxicar [42], bus[25],mehanik[13],rentcarsf[6],rentcarls[6],medicsls[6];
new sapdcar[27], fbicar[9],cnncar[5],sfpdcar[29],medmav,mavlic,cnnmav,armycar[21], yakcar[7],ruscar[12],govcar[4], lcncar[12],ambu[15], armcar[25], matscar[NUMBER_OF_ARMYTRUCKS], grovecar[5], ballascar[7], coronoscar[5], vagoscar[5],rifacar[5];
new arenda[MAX_PLAYERS];
new hitcar[2];
new streetcar[2];
new ritch[5];
//-------------------------------------------------------------[ Пикапы ] ------
new banksf;
new ebanksf[MAX_PLAYERS];
new mysti;
new dice1;
new casino;
new paint;
new shop[4];
new victim[2];
new sportzal[2];
new gonkae[2];
new ammonac[6];
new lspic[2];
new rmpic[2];
new narkoenter;
new narkoexit;
new lcnpic[2];
new yakexit[2];
new sfpdpic[2];
new pdd;
new buygunzakon[4];
new fbi;
new fbi1;
new lspd[6];
//===============sFPD
new sf[5];
//=================
new lvpdpic[7];
//================
new autoschool1;
new ash;
new avtosh[2];
//-
new marenter[3];
new marexit;
new bankpic[2];
new serdce[5];
new ballasvhod[2];
new rifa[2];
new vagospic[2];
new aztecpic[2];
new grooveexit;
new grooveenter;
new clothes,cashs;
new grib[53];
new skinshop[4];
new gunarm[2];
new zip[2];
new plen[2];
new zona;
new zonaa;
new sklad[2];
new Float: PlayerArmor[MAX_PLAYERS];
new reklamatimer;

