// data: job_tables
#if defined _RLS_DATA_JOB_TABLES_INC
	#endinput
#endif
#define _RLS_DATA_JOB_TABLES_INC

enum pHaul
{
	pLoad,
};
enum pMater
{
	zLoad,
};
enum sHaul
{
	sLoad,
};
//---------------------------------------[ Фуры]-------------------
enum pMatss
{
	gBallas,
	gVagos,
	gGrove,
	gAztek,
	gRifa,
};

new Furi[1][pMatss];

enum pMat
{
	mCapasity,
	mLoad,
};

new MatHaul[NUMBER_OF_ARMYTRUCKS][pMat];
new PlayerHaul[18][pHaul];
new Mater[6][pMater];
new PlayersHaul[10][sHaul];

enum pCrime
{
	pBplayer[32],
	pAccusing[64], // the reason of /su is up to 63 characters
	pAccusedof[64],
	pVictim[32],
};
new PlayerCrime[MAX_PLAYERS][pCrime];

new JoinPed[126][1] = {
	{
		280},//LSPD1
	{
		281},//LSPD2
	{
		282},//LSPD3
	{
		283},//LSPD4
	{
		284},//LSPD5
	{
		285},//LSPD6
	{
		288},//LSPD7
	{
		76},//LSPD8
	//============
	{
		286},//FBI1
	{
		163},//FBI2
	{
		164},//FBI3
	{
		165},//FBI4
	{
		166},//FBI5
	{
		141},//FBI6
	//============
	{
		287},//armySF1
	{
		191},//armySF2
	//============
	{
		70},//Mediki1
	{
		274},//Mediki2
	{
		275},//Mediki3
	{
		276},//Mediki4
	{
		219},//Mediki5
	//============
	{
		223},//LCN1
	{
		124},//LCN2
	{
		113},//LCN3
	{
		214},//LCN4
	//============
	{
		120},//YAKUZA1
	{
		123},//YAKUZA3
	{
		169},//YAKUZA2
	{
		186},//YAKUZA4
	//============
	{
		57},//Meria1
	{
		150},//Meria2
	{
		98},//Meria3
	{
		187},//Meria4
	{
		147},//Meria5
	//============
	{
		280},//SFPD1
	{
		281},//SFPD2
	{
		282},//SFPD3
	{
		283},//SFPD4
	{
		284},//SFPD5
	{
		285},//SFPD6
	{
		288},//SFPD7
	{
		76},//SFPD8
	//===========
	{
		250},//SF NEWS1
	{
		261},//SF NEWS2
	{
		211},//SF NEWS3
	{
		217},//SF NEWS4
	//===========
	{
		171},//Kazino1
	{
		11},//Kazino2
	//===========
	{
		59},//Instructors1
	{
		172},//Instructors2
	{
		189},//Instructors3
	{
		240},//Instructors4
	//==========
	{
		280},//LVPD1
	{
		281},//LVPD2
	{
		282},//LVPD3
	{
		283},//LVPD4
	{
		284},//LVPD5
	{
		285},//LVPD6
	{
		288},//LVPD7
	{
		76},//LVPD8
	//==========
	{
		112},//Russian mafia1
	{
		111},//Russian mafia2
	{
		125},//Russian mafia4
	{
		272},//Russian mafia3
	{
		214},//Russian mafia5
	//==========
	{
		105},//GROOVE1
	{
		106},//GROOVE2
	{
		107},//GROOVE3
	{
		269},//GROOVE4
	{
		270},//GROOVE5
	{
		271},//GROOVE6
	//==========
	{
		114},//Aztecas1
	{
		115},//Aztecas2
	{
		116},//Aztecas3
	//==========
	{
		102},//BALLAS1
	{
		103},//BALLAS2
	{
		104},//BALLAS3
	//==========
	{
		173},//RIFA2
	{
		174},//RIFA1
	{
		175},//RIFA3
	//==========
	{
		108},//VAGOS1
	{
		109},//vagospic[1]
	{
		110},//VAGOS3
	//==========
	{
		287},//Army LV1
	{
		191},//Army LV2
	//==========
	{
		250},//LS NEWS1
	{
		261},//LS NEWS2
	{
		211},//LS NEWS3
	{
		217},//LS NEWS4
	{
		287},//=========Гермаия
	{
		287},
	{
		191},
	{
		287},
	{
		287},///===========Россия
	{
		191},
	{
		287},
	{
		200},//=========Бомжи мужики
	{
		230},
	{
		77},
	{
		78},
	{
		79},
	{
		78},
	{
		96},///===========Бомжи бабы
	{
		90},
	{
		55},
	{
		30},//хитманы
	{
		48},//хитманы
	{
		180},//хитманы
	{
		184},//хитманы
	{
		294},//хитманы
	{
		60},//street rasers
	{
		60},//street rasers
	{
		47},//street rasers
	{
		217},//street rasers
	{
		67},//street rasers
	{
		240},//street rasers
	{
		170},//street rasers
	{
		29},//street rasers
	{
		98},//охранник казино ричь
	{
		13},//Женский скин Ballas
	{
		41},//Женский скин Rifa
	{
		56},//Женский скин Vagos
	{
		55},//Женский скин Gruv
	{
		226},//Женский скин Aztec
	{
		117},//Якудза
	{
		118}//Якудза
};
new Peds[57][1] = {
	{
		79},
	//CIVILIANS DOWN HERE
	{
		254},{259},{249},{248},{247},{242},{239},{228},//Мужские
	{
		185},{184},{160},{155},{135},{126},{122},{121},{101},//
	{
		100},{96},{82},{83},{84},{294},{94},{73},{67},
	{
		28},{29},{24},{23},{22},{21},
	{
		20},{19},{18},{17},{15},
	{
		7},{2},{299},{297},{296},{293},{46},//Мужские
	{
		198},{197},{196},
	{
		190},{193},{243},{178},{192},{199},{201},{214},
	{
		224}
};
stock BuyHouse()
{
#if defined __DEBUG
	print("BuyHouse");
#endif
	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hOwned] == 0)
		{
			DestroyDynamicMapIcon(HouseInfo[h][hMapIcon]);
			DestroyDynamicPickup(HouseInfo[h][hPickup]);
			CreateDynamicPickup(1273, 23, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 0);
			pickups++;
			HouseInfo[h][hMapIcon] = CreateDynamicMapIcon(HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 31, COLOR_WHITE, 0, -1, -1, 400.0);
		}
		if(HouseInfo[h][hOwned] == 1)
		{
			DestroyDynamicMapIcon(HouseInfo[h][hMapIcon]);
			DestroyDynamicPickup(HouseInfo[h][hPickup]);
			CreateDynamicPickup(1272, 23, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 0);
			pickups++;
			HouseInfo[h][hMapIcon] = CreateDynamicMapIcon(HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 32, COLOR_WHITE, 0, -1, -1, 400.0);
		}
	}

	return 1;
}

//------------------------------------------------------------------------------------------------------

