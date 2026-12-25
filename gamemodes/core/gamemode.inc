// core: gamemode
#if defined _RLS_CORE_GAMEMODE_INC
	#endinput
#endif
#define _RLS_CORE_GAMEMODE_INC


public OnRconCommand(cmd[])
{
	return 1;
}


public OnRconLoginAttempt(ip[], password[], success)
{
#if defined __DEBUG
	print("OnRconLoginAttempt");
#endif
	if(!success) //If the password was incorrect
	{
		printf("FAILED RCON LOGIN BY IP %s",ip);
		new pip[16];

		new string[64];

		foreach (new i : Player) //Loop through all players
		{
			GetPlayerIp(i, pip, sizeof(pip));
			if(!strcmp(ip, pip, true)) //If a player's IP is the IP that failed the login
			{
				format(string,64,"[Защита] %s забанен за попытку взлома RCON.",PlayerInfo[i][pName]);
				GetPlayerIp(i,pip,sizeof(pip));
				format(string,sizeof(string),"- ID: %i | IP: %s",i,pip);
				Broadcast_Admin(COLOR_LIGHTRED,string,1);
				PlayerInfo[i][pLocked] = 1;
				BanEx(i, string);
				return 1;
			}
		}
	}

	return 1;
}


public GameModeExitFunc()
{
#if defined __DEBUG
	print("GameModeExitFunc");
#endif
	KillTimer(synctimer);
	KillTimer(unjailtimer);
	KillTimer(othtimer);
	KillTimer(Hptimer);
	KillTimer(pickuptimer);
	KillTimer(reklamatimer);
	KillTimer(TT);
	KillTimer(CheckStatusTimer);
	KillTimer(g_surf_timer);
	GameModeExit();

	return 1;
}


public OnGameModeExit()
{
	OnPropUpdate();
	SaveMaterials();
	DB_Disconnect(); // audit mysql

	return 1;
}


stock Prop_LoadBusinesses()
{
	Prop_Load(PROP_BIZZ); // audit mysql: see modules/properties.inc

	return 1;
}


stock Prop_LoadShops()
{
	Prop_Load(PROP_SBIZZ); // audit mysql: see modules/properties.inc

	return 1;
}


stock Prop_LoadWorkshops()
{
	Prop_Load(PROP_AVTO); // audit mysql: see modules/properties.inc

	return 1;
}


stock Prop_LoadHouses()
{
	Prop_Load(PROP_HOUSE); // audit mysql: see modules/properties.inc

	return 1;
}



//------------------------------------------------------------------------------------------------------
// Init_Settings
hook OnGameModeInit@0()
{
	pName2 = 0;
	SetGameModeText("Samp Role Play");
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_GLOBAL);
	ShowNameTags(true);
	SetNameTagDrawDistance(15.0);
	EnableStuntBonusForAll(false);
	DisableInteriorEnterExits();
	SetWeather(10);
	new tmphour, tmpminute, tmpsecond;

	gettime(tmphour, tmpminute, tmpsecond);
	Time_ShiftHour(tmphour);
	tmphour = shifthour;
	ghour = tmphour;
	SetWorldTime(tmphour);
	Prop_LoadBusinesses();
	LoadGZ();
	logs =1;
	Menus_Create();
	addd[0] = 250;
	addd[1] = 250;
	addd[2] = 250;
	LoadMaterials();
	// [hitman
	CheckStatusTimer = SetTimer("Vehicle_EngineCheck", 500, true);
	g_surf_timer = SetTimer("SurfGuard_Check", 500, true);

	return 1;
}

// Init_TextDraws
hook OnGameModeInit@1()
{
	//-----------------------------------------
	URL = TextDrawCreate(536.000000, 2.000000, "~b~Samp Role Play");
	TextDrawFont(URL, TEXT_DRAW_FONT:0);
	TextDrawColour(URL,COLOR_BLUE);
	TextDrawLetterSize(URL, 0.3600, 1.400000);
	TextDrawSetOutline(URL, 1);
	Box = TextDrawCreate(425.000000,380.000000,"______");//бокс
	TextDrawLetterSize(Speed,0.399999,1.010000); //размер текста Speed:
	TextDrawFont(Speed,TEXT_DRAW_FONT:1); //стиль
	TextDrawBackgroundColour(Speed,COLOR_BLACK); //обводка текста
	TextDrawColour(Speed,COLOR_BBLUE); //цвет текста
	TextDrawSetOutline(Speed,1); //размер обводки
	TextDrawSetProportional(Speed,true);
	TextDrawSetShadow(Speed,1); //тень
	//-----------------------------------------
	/*Для бокса*/
	TextDrawUseBox(Box, true);//устанавливаем полоску TextDraw'a
	TextDrawBoxColour(Box, COLOR_BOX);//Цвет бокса
	TextDrawTextSize(Box, 0.0, 160.0);//Размер бокса
	TextDrawLetterSize(Box, 0.0, 6.7); //Устанавливаем размер TextDraw'а
	TextDrawAlignment(Box, TEXT_DRAW_ALIGN:2); // функция для выравнивания TextDraw'а
	burger[0] = _:CreateDynamicPickup(1318, 23, 362.9606, -75.2571, 1001.5078, 0);//
	burger[1] = _:CreateDynamicPickup(1318, 23, 460.5558, -88.6921, 999.5547, 0);//
	pizza[0] = _:CreateDynamicPickup(1318, 23, 372.3208, -133.5208, 1001.4922, 0);//
	pizza[1] = _:CreateDynamicPickup(1318, 23, 364.9203, -11.7854, 1001.8516, 0);//
	pizza[2] = _:CreateDynamicPickup(1318, 23, 377.0486, -193.3056, 1000.6328, 0);//
	viaplando = _:CreateDynamicPickup(1318, 23, -794.9402, 489.2831, 1376.1953, 0);//
	tengreen = _:CreateDynamicPickup(1318, 23, 502.0838, -67.5646, 998.7578, 0);//
	jizzy = _:CreateDynamicPickup(1318, 23, -2636.7566, 1402.4591, 906.4609, 0);//
	pigpen = _:CreateDynamicPickup(1318, 23, 1204.9016, -13.5486, 1000.9219, 0);//
	dice1 = _:CreateDynamicPickup(219, 23, 1119.0272, -1.7690, 1000.6910, 0);
	parashut = _:CreateDynamicPickup(1274, 23, 2428.0544, -741.8817, 1422.5161, 0);

	return 1;
}

// Init_Mushrooms
hook OnGameModeInit@2()
{
	//========================================[ГРИБЫ]========================================
	grib[0] = _:CreateDynamicPickup(1603, 2, -332.3008, -1987.6200, 26.1051, 0); //
	grib[1] = _:CreateDynamicPickup(1603, 2, -375.2895, -2004.4412, 28.4262, 0); //
	grib[2] = _:CreateDynamicPickup(1603, 2, -420.7345, -1962.1367, 20.7989, 0); //
	grib[3] = _:CreateDynamicPickup(1603, 2, -370.9467, -2049.1355, 28.5462, 0); //
	grib[4] = _:CreateDynamicPickup(1603, 2, -448.5980, -2072.9041, 80.6654, 0); //
	grib[5] = _:CreateDynamicPickup(1603, 2, -490.3048, -2121.0930, 89.5054, 0); //
	grib[6] = _:CreateDynamicPickup(1603, 2, -515.2039, -2223.6245, 42.7538, 0); //
	grib[7] = _:CreateDynamicPickup(1603, 2, -556.2787, -2223.5444, 34.8664, 0); //
	grib[8] = _:CreateDynamicPickup(1603, 2, -653.4810, -2185.8540, 14.6571, 0); //
	grib[9] = _:CreateDynamicPickup(1603, 2, -697.4235, -2144.5728, 24.7645, 0); //
	grib[10] = _:CreateDynamicPickup(1603, 2, -913.5545, -2281.5803, 45.6804, 0); //
	grib[11] = _:CreateDynamicPickup(1603, 2, -924.2963, -2392.5601, 63.9710, 0); //
	grib[12] = _:CreateDynamicPickup(1603, 2, -921.2469, -2419.2676, 73.1529, 0); //
	grib[13] = _:CreateDynamicPickup(1603, 2, -928.6000, -2452.7974, 90.8816, 0); //
	grib[14] = _:CreateDynamicPickup(1603, 2, -1092.1782, -2576.2622, 77.2730, 0); //
	grib[15] = _:CreateDynamicPickup(1603, 2, -1114.4218, -2326.8787, 44.7146, 0); //
	grib[16] = _:CreateDynamicPickup(1603, 2, -1095.8896, -2317.7642, 51.1427, 0); //
	grib[17] = _:CreateDynamicPickup(1603, 2, -1036.0745, -2331.6079, 60.0633, 0); //
	grib[18] = _:CreateDynamicPickup(1603, 2, -1823.0471, -2169.1082, 77.6051, 0); //
	grib[19] = _:CreateDynamicPickup(1603, 2, -1745.4077, -2018.1677, 74.5071, 0); //
	grib[20] = _:CreateDynamicPickup(1603, 2, -1943.8130, -2144.5457, 76.9309, 0); //
	grib[21] = _:CreateDynamicPickup(1603, 2, -1955.9766, -2162.8020, 75.9688, 0); //
	grib[22] = _:CreateDynamicPickup(1603, 2, -1685.1254, -2385.9275, 99.3290, 0); //
	grib[23] = _:CreateDynamicPickup(1603, 2, -1643.7135, -2411.9897, 95.7691, 0); //
	grib[24] = _:CreateDynamicPickup(1603, 2, -1551.1573, -2505.1743, 90.8708, 0); //
	grib[25] = _:CreateDynamicPickup(1603, 2, -1465.4910, -2556.2893, 63.7663, 0); //
	grib[26] = _:CreateDynamicPickup(1603, 2, -1435.4855, -2544.3879, 60.4281, 0); //
	grib[27] = _:CreateDynamicPickup(1603, 2, -1401.0656, -2548.1582, 55.9067, 0); //
	grib[28] = _:CreateDynamicPickup(1603, 2, -1347.5752, -2507.9780, 37.0068, 0); //
	grib[29] = _:CreateDynamicPickup(1603, 2, -1328.0197, -2467.7183, 27.8259, 0); //
	grib[30] = _:CreateDynamicPickup(1603, 2, -1290.3135, -2479.8984, 16.9108, 0); //
	grib[31] = _:CreateDynamicPickup(1603, 2, -1277.4055, -2498.1367, 11.4951, 0); //
	grib[32] = _:CreateDynamicPickup(1603, 2, -568.3260, -2276.3220, 27.5938, 0);
	grib[33] = _:CreateDynamicPickup(1603, 2, -653.1019, -2255.4465, 23.3936, 0);
	grib[34] = _:CreateDynamicPickup(1603, 2, -614.5738, -2398.0959, 28.0911, 0);
	grib[35] = _:CreateDynamicPickup(1603, 2, -620.2932, -2477.4644, 52.8450, 0);
	grib[36] = _:CreateDynamicPickup(1603, 2, -673.6429, -2562.6052, 58.4840, 0);
	grib[37] = _:CreateDynamicPickup(1603, 2, -797.0350, -2611.4380, 85.9543, 0);
	grib[38] = _:CreateDynamicPickup(1603, 2, -814.8298, -2713.2485, 90.4954, 0);
	grib[39] = _:CreateDynamicPickup(1603, 2, -900.3575, -2635.6716, 96.5351, 0);
	grib[40] = _:CreateDynamicPickup(1603, 2, -908.8201, -2450.1675, 86.1361, 0);
	grib[41] = _:CreateDynamicPickup(1603, 2, -564.7324, -2000.7518, 48.2172, 0);
	grib[42] = _:CreateDynamicPickup(1603, 2, -514.0831, -1990.8127, 46.7821, 0);
	grib[43] = _:CreateDynamicPickup(1603, 2, -386.3437, -1968.6517, 25.7109, 0);
	grib[44] = _:CreateDynamicPickup(1603, 2, -285.8642, -2063.6074, 34.5075, 0);
	grib[45] = _:CreateDynamicPickup(1603, 2, -1735.6969, -2501.1594, 10.1409, 0);
	grib[46] = _:CreateDynamicPickup(1603, 2, -1840.7139, -2382.2207, 29.1400, 0);
	grib[47] = _:CreateDynamicPickup(1603, 2, -1906.1353, -2212.6089, 77.4492, 0);
	grib[48] = _:CreateDynamicPickup(1603, 2, -1874.5731, -1969.2981, 87.2874, 0);
	grib[49] = _:CreateDynamicPickup(1603, 2, -1739.6145, -1950.4650, 98.8599, 0);
	grib[50] = _:CreateDynamicPickup(1603, 2, -1613.4684, -1867.4391, 86.1701, 0);
	grib[51] = _:CreateDynamicPickup(1603, 2, -1868.5590, -1894.4634, 88.9713, 0);
	grib[52] = _:CreateDynamicPickup(1603, 2, -2005.6901, -1937.4910, 77.0140, 0);
	pickupenter = _:CreateDynamicPickup(1318, 1, 1154.02, -1772.57, 16.60, 0);
	pickupex = _:CreateDynamicPickup(1318, 1, 263.96, -261.76, 1185.87, 0);
	//======================[Ворота]=======================
	gatemedic = CreateObject(8378,-2561.60009766,618.29998779,14.69999981,0.00000000,0.00000000,0.00000000,90);
	//========================================[ГРИБЫ]========================================
	sportzal[0] = _:CreateDynamicPickup(1318, 23, 2229.7566, -1721.5988, 13.5646, 0);//спортзал ЛС
	sportzal[1] = _:CreateDynamicPickup(1318, 23, 772.4290, -5.0806, 1000.7289, 0);//gym
	lspic[0] = _:CreateDynamicPickup(1318, 23, 1658.6239, -1691.3878, 15.6094, 0);//Ls news
	lspic[1] = _:CreateDynamicPickup(1318, 23, 1648.8322, -1641.8181, 83.7813, 0);//
	foods[0] = Create3DTextLabel( "Не работает", COLOR_REDD, 1144.8342,-1756.9113,13.6446, 8.0, 0 );
	foods[1] = Create3DTextLabel( "Не работает", COLOR_REDD, 1145.2543,-1754.4446,13.6446, 8.0, 0 );
	foods[2] = Create3DTextLabel( "Не работает", COLOR_REDD, 1414.2671,-1717.9924,13.5469, 8.0, 0 );
	foods[3] = Create3DTextLabel( "Не работает", COLOR_REDD, 1470.9401,-1675.2782,13.5469, 8.0, 0 );
	foods[4] = Create3DTextLabel( "Не работает", COLOR_REDD, 1476.6941,-1675.3403,13.5469, 8.0, 0 );
	foods[5] = Create3DTextLabel( "Не работает", COLOR_REDD, 2182.4678,-2269.3660,14.3718, 8.0, 0 );
	cargoJobPickup = _:CreateDynamicPickup(1239, 23, 2226.1624, -2214.5242, 13.2982, 0);//Груз
	// АВИАНОСец
	chekmats[0] = _:CreateDynamicPickup(1239, 2, -1297.3777, 505.1444, 11.1953, 0); // пикап1
	chekmats[1] = _:CreateDynamicPickup(1239, 2, -1405.5594, 502.5779, 11.1953, 0); // пикап1
	chekmats[2] = _:CreateDynamicPickup(1239, 2, -1336.0455, 500.4789, 11.3047, 0); // пикап1
	serdce[0] = _:CreateDynamicPickup(1240, 23, 1351.8060, -1818.1082, 14.3244, 0);//сердечко в аш
	serdce[1] = _:CreateDynamicPickup(1240, 23, 1753.4606, -1916.4948, 13.5698, 0);//сердечко в ав законка
	serdce[2] = _:CreateDynamicPickup(1240, 23, -2022.4574, -118.4710, 1035.1719, 1);//сердечко в аш
	serdce[3] = _:CreateDynamicPickup(1240, 23, 359.51, 188.21, 1008.38, 0);//сердечко в мерии
	serdce[4] = _:CreateDynamicPickup(1240, 23, 2131.47, -2283.91, 20.67, 0);//сердечко на грузчиках
	clothes = _:CreateDynamicPickup(1275, 23, 2137.9661, -2282.2017, 20.6719, -1);
	cashs = _:CreateDynamicPickup(1274, 23, 2127.5701, -2275.1938, 20.6719, -1);
	gunarm[1] = _:CreateDynamicPickup(353, 23, -1341.7183, 491.6123, 11.1953, 0);//Оружие Армии
	gunarm[0] = _:CreateDynamicPickup(353, 23, 245.6338, 1859.2839, 14.0840, 0);//Оружие Армии
	skinshop[0] = _:CreateDynamicPickup(1275, 23, 206.0302, -3.5463, 1001.2109, 0);//скиншоп
	skinshop[1] = _:CreateDynamicPickup(1275, 23, 205.9253, -12.9991, 1001.2178, 0);//скиншо
	skinshop[2] = _:CreateDynamicPickup(1275, 23, 181.3787, -86.4860, 1002.0234, 0);//скиншо
	skinshop[3] = _:CreateDynamicPickup(1275, 23, 181.5291, -89.3950, 1002.0307, 0);//скиншо
	Army = GangZoneCreate(-49.979476, 1695.982177, 414.020507, 2175.982177);
	alhambraPickup = _:CreateDynamicPickup(1318, 23, 493.4969, -24.9614, 1000.6719, 0);//
	workshopPickup[0] = _:CreateDynamicPickup(1318, 23, 613.4505, 3.7427, 1000.9219, 0);//
	workshopPickup[1] = _:CreateDynamicPickup(1318, 23, 613.4505, 3.7427, 1000.9219, 1);//
	workshopPickup[2] = _:CreateDynamicPickup(1318, 23, 613.4505, 3.7427, 1000.9219, 2);//

	return 1;
}

// Init_Labels3d
hook OnGameModeInit@3()
{
	//-------------------------------------------[ 3d тексты]-----------------------------------------------
	Create3DTextLabel("Введите /hmask чтобы переодеться",COLOR_GREEN,-382.8813,-1438.8696,26.3302,10.0,0,true);
	Create3DTextLabel("Мэрия",COLOR_GREEN,1481.1272,-1771.6830,18.7958,10.0,0,true);
	Create3DTextLabel("Банк Лос Сантос",COLOR_GREEN,1411.5004,-1699.6112,13.5395,10.0,0,true);
	Create3DTextLabel("Банк Сан Фиерро",COLOR_GREEN,-2172.0627,252.1688,35.3385,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~~~\nАвтосдача на\nВодительские права\n~~~~~~~~~~~~~~~~~",COLOR_GREEN,-2026.6854,-114.3436,1035.1719,10.0,1,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~~~\nПриём на\nработу\n~~~~~~~~~~~~~~~~~",COLOR_YELLOW,359.8466,184.7337,1008.3828,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~~~\n/buydrugs [кол-во]\nКупить наркотики\n~~~~~~~~~~~~~~~~~",COLOR_YELLOW,323.0342,1118.5804,1083.8828,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nРегистрация\nна гонку\n~~~~~~~~~~~~~~~",COLOR_GREEN,822.3992,2.7049,1004.1797,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nРегистрация\nна ВелоГонку\n~~~~~~~~~~~~~~~",COLOR_GREEN,2695.5076,-1704.6638,11.8438,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nРазгрузочная\nзона\n~~~~~~~~~~~~~~~",COLOR_GREEN,334.9307,1962.9658,17.6406,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nВыдача\nигральных костей\n~~~~~~~~~~~~~~~",COLOR_INDIGO,1119.0272,-1.7690,1000.6910,10.0,0,true);
	Create3DTextLabel("{D8E63E}=== [ {188037}Помощь{D8E63E} ] ====",COLOR_GREEN,1159.3130,-1771.3904,16.5938,10.0,0,true);
	//---
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто разгрузки\nРусской мафии\n~~~~~~~~~~~~~~~",COLOR_GREEN,967.3965,1684.1112,8.8516,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто разгрузки\nЯкудза\n~~~~~~~~~~~~~~~",COLOR_GREEN,1460.3116,2763.8110,10.8203,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто разгрузки\nЛКН\n~~~~~~~~~~~~~~~",COLOR_GREEN,1454.3406,758.1638,11.0234,10.0,0,true);
	//---
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто в очереди\nсигнал (H)\n~~~~~~~~~~~~~~~",COLOR_GREEN,1644.0469,2196.9868,10.8203,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто в очереди\nсигнал (H)\n~~~~~~~~~~~~~~~",COLOR_GREEN,-1786.8265,1206.1196,25.1250,10.0,0,true);
	Create3DTextLabel("~~~~~~~~~~~~~~~\nМесто в очереди\nсигнал (H)\n~~~~~~~~~~~~~~~",COLOR_GREEN,844.7690,-600.3463,18.4219,10.0,0,true);
	//---
	Create3DTextLabel("Введите: \"/EXIT\"",COLOR_YELLOW,390.1618,173.8988,1008.3828,20.0,0,true);
	Create3DTextLabel("Введите: \"/EXIT\"",COLOR_YELLOW,368.4153,194.0033,1008.3828,20.0,0,true);
	Create3DTextLabel("{FFFFFF}Точка наблюдения\n/camera",0xFFA500FF,212.2816,1812.2374,21.8672,10.0,0,false);
	Create3DTextLabel("{FFFFFF}Сигнал (H)",0xFFA500FF,291.6807,1825.3950,17.6406,10.0,0,false);
	Create3DTextLabel("Банковские услуги\nнажмите 'Enter'",COLOR_YELLOW,2308.8201,-13.2660,26.7422,5.0,0,false);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,1142.8103,-1764.0710,15.5082,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-1676.34570312,434.01806641,8.08183193,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-2033.32604980,159.50723267,29.94120598,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,2236.16186523,-1665.79772949,26.27980804,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,1367.56359863,-1290.13696289,14.44901943,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,1142.44287109,-1763.92932129,14.59816360,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,847.58093262,-1799.19348145,14.71945286,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-78.74282837,-1171.64892578,2.95329499,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-1551.53637695,-2737.33691406,49.64560318,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,661.71307373,-576.21777344,17.25428581,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,557.32824707,-1294.28137207,18.24994087,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-2035.70605469,-102.35491180,36.07402039,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,1919.78381348,-1766.21813965,14.44901943,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,2843.30444336,1286.17187500,12.29276943,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,2187.36035156,2478.89160156,12.14433193,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,1587.30920410,2218.34838867,11.96464443,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,2174.20336914,1402.93469238,11.96464443,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-818.55200195,1567.63708496,28.01933098,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,91.92106628,1180.56555176,19.56620598,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-1282.38098145,2715.18652344,51.16842651,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-2452.32275391,2252.62988281,5.87058449,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-2621.31445312,1415.23510742,7.88521862,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-1648.57336426,1213.76684570,8.12228298,7.0,0,true);
	Create3DTextLabel("Нажмите: \"ENTER\"\nВведите /atm",COLOR_GREEN,-2421.45410156,958.35540771,46.18632126,7.0,0,true);

	return 1;
}

// Init_Pickups
hook OnGameModeInit@4()
{
	//------------------------------------------------------------[Пикапы входы/выходы]--------------------------------------------------
	///=============ЧЕКПОИНТЫ МАТОВ на 51
	chekmatlva[0] = _:CreateDynamicPickup(1239, 2, 223.8502, 1931.5122, 17.6406, 0); // пикап1
	chekmatlva[1] = _:CreateDynamicPickup(1239, 2, 190.7502, 1931.7085, 17.6406, 0); // пикап1
	chekmatlva[2] = _:CreateDynamicPickup(1239, 2, 155.8935, 1903.3306, 18.6603, 0); // пикап3
	chekmatlva[3] = _:CreateDynamicPickup(1239, 2, 137.4635, 1880.8014, 17.8359, 0); // пикап4
	chekmatlva[4] = _:CreateDynamicPickup(1239, 2, 117.9774, 1869.8710, 17.8359, 0); // пикап5
	chekmatlva[5] = _:CreateDynamicPickup(1239, 2, 112.7323, 1875.2440, 17.8359, 0); // пикап6
	chekmatlva[6] = _:CreateDynamicPickup(1239, 2, 153.5131, 1845.9530, 17.6406, 0); // пикап7
	chekmatlva[7] = _:CreateDynamicPickup(1239, 2, 171.9801, 1834.7606, 17.6406, 0); // пикап8
	chekmatlva[8] = _:CreateDynamicPickup(1239, 2, 176.9783, 1841.3126, 17.6406, 0); // пикап9
	chekmatlva[9]= _:CreateDynamicPickup(1239, 2, 233.3041, 1842.0875, 17.6406, 0); // пикап10
	arace = _:CreateDynamicPickup(1314, 23, 822.3992, 2.7049, 1004.1797, 0); //
	motorace = _:CreateDynamicPickup(219, 23, 2695.5076, -1704.6638, 11.8438, 0); //
	paint = _:CreateDynamicPickup(353, 23, 523.9487, -1812.9863, 6.5781, 0); //
	hitpick = _:CreateDynamicPickup(1239, 23, -384.7849, -1418.3722, 25.7266, 0);
	carpick = _:CreateDynamicPickup(1239, 23, 562.4449, -1291.9125, 17.2482, 0);
	carpick2 = _:CreateDynamicPickup(1239, 23, -1952.2794, 297.8026, 35.4688, 0);
	carpick3 = _:CreateDynamicPickup(1239, 23, -1656.6951, 1210.4526, 7.2500, 0);
	gonkae[0] = _:CreateDynamicPickup(1318, 23, 1956.7323, -2183.6260, 13.5469, 0);
	gonkae[1] = _:CreateDynamicPickup(1318, 23, 834.6671, 7.2752, 1004.1870, 0);//
	victim[0] = _:CreateDynamicPickup(1318, 23, 461.7025, -1500.7941, 31.0454, 0);// магаз одежды стрелка
	victim[1] = _:CreateDynamicPickup(1318, 23, 227.5632, -8.0904, 1002.2109, 0);
	mysti = _:CreateDynamicPickup(1318, 23, 1212.0931, -25.8776, 1000.9531, 0);
	zip[0] = _:CreateDynamicPickup(1318, 23, -1882.5100, 866.3918, 35.1719, 0);
	zip[1] = _:CreateDynamicPickup(1318, 23, 161.3232, -97.1035, 1001.8047, 0);
	shop[0] = _:CreateDynamicPickup(1318, 23, -25.8496, -141.5474, 1003.5469, 0);
	shop[1] = _:CreateDynamicPickup(1318, 23, -25.9730, -188.2542, 1003.5469, 0);
	shop[3] = _:CreateDynamicPickup(1318, 23, -31.0230, -92.0109, 1003.5469, 0);
	shop[2] = _:CreateDynamicPickup(1318, 23, 6.0346, -31.6810, 1003.5494, 0);
	casino = _:CreateDynamicPickup(1318, 23, 1133.0715, -15.8281, 1000.6797, 0);
	pdd = _:CreateDynamicPickup(1239, 23, -2032.8153, -115.7249, 1035.1719, 1);//
	buygunzakon[0] = _:CreateDynamicPickup(353, 23, 326.0734, 306.7083, 999.1484, 0); //gun FBI
	buygunzakon[1] = _:CreateDynamicPickup(353, 23, 311.9774, -165.2273, 999.6010, 5); //gun Police
	buygunzakon[2] = _:CreateDynamicPickup(353, 23, 311.9774, -165.2273, 999.6010, 1); //gun Police
	buygunzakon[3] = _:CreateDynamicPickup(353, 23, 302.5668, -127.6718, 1004.0625, 15); //gun Police
	lspd[0] = _:CreateDynamicPickup(1318, 23, 1549.38, -1675.65, 14.94, 0);//Lspd вход
	lspd[1] = _:CreateDynamicPickup(1318, 23, 246.7096, 62.8786, 1003.6406, 0);//Lspd выход
	lspd[4] = _:CreateDynamicPickup(1318, 23, 316.6778, -170.0422, 999.5938, 5);//Lspd вых из аммо
	lspd[2] = _:CreateDynamicPickup(1318, 23, 1524.486938, -1677.990844, 6.218750, 0);//Lspd Вход
	lspd[5] = _:CreateDynamicPickup(1318, 23, 1568.6144, -1689.9901, 6.2188, 0);//Lspd Вход из гаража
	lspd[3] = _:CreateDynamicPickup(1318, 23, 246.4416, 87.6784, 1003.6406, 0);//Lspd выход в гараже
	sf[4]  = _:CreateDynamicPickup(1318, 23, -1606.4298, 672.0637, -4.9063, 0);//Lspd выход в гараже
	sf[0]  = _:CreateDynamicPickup(1318, 23, 316.3047, -170.2971, 999.5938, 1);//Lspd выход в гараже
	sf[1]  = _:CreateDynamicPickup(1318, 23, 213.9762, 120.8990, 999.0156, 0);//Lspd выход в гараже
	sf[2] = _:CreateDynamicPickup(1318, 23, -1594.2096, 716.1803, -4.9063, 0);//sfpd
	sf[3] = _:CreateDynamicPickup(1318, 23, 246.4636, 107.2969, 1003.2188, 0);//сфпд
	lvpdpic[0] = _:CreateDynamicPickup(1318, 23, 2297.1138, 2451.4346, 10.8203, 0);//lvpd вход с гаража
	lvpdpic[1] = _:CreateDynamicPickup(1318, 23, 238.7510, 138.6254, 1003.0234, 122);//lvpd вход в гараж
	lvpdpic[2] = _:CreateDynamicPickup(1318, 23, 2337.1335, 2459.3105, 14.9742, 0);//Центральный вход
	lvpdpic[3] = _:CreateDynamicPickup(1318, 23, 288.8456, 166.9235, 1007.1719, 122);//Центральный выход
	lvpdpic[4] = _:CreateDynamicPickup(1318, 23, 2297.1165, 2468.6892, 10.8203, 0);//lvpd оружие вход
	lvpdpic[5] = _:CreateDynamicPickup(1318, 23, 299.9460, -141.8767, 1004.0625, 15);//lvpd оружие выход
	lvpdpic[6] = _:CreateDynamicPickup(1318, 23, 2278.3835, 2458.0950, 38.6837, 0);//крыша
	sfpdpic[1] = _:CreateDynamicPickup(1318, 23, -2056.5552, 454.0199, 35.1719, 0);//
	sfpdpic[0] = _:CreateDynamicPickup(1318, 23, -2046.4412, 453.8438, 139.7422, 0);//
	rmpic[0] = _:CreateDynamicPickup(1318, 23, 1298.7498, -797.0133, 1084.0078, 1);//
	yakexit[0] = _:CreateDynamicPickup(1318, 23, 1298.7498, -797.0133, 1084.0078, 0);//
	yakexit[1] = _:CreateDynamicPickup(1318, 23, 1456.1324, 2773.4790, 10.8203, 0);//
	fbi1 = _:CreateDynamicPickup(1318, 23, 322.1946, 302.3625, 999.1484, 0);//fbi
	fbi = _:CreateDynamicPickup(1318, 23, -2456.1270, 503.7910, 30.0781, 0);//fbi вход
	lcnpic[0] = _:CreateDynamicPickup(1318, 23, 1298.7498, -797.0133, 1084.0078, 2);//
	lcnpic[1] = _:CreateDynamicPickup(1318, 23, 1455.8972, 751.4310, 11.0234, 0);//lcn вход
	rmpic[1] = _:CreateDynamicPickup(1318, 23, 937.0892, 1733.2124, 8.8516, 0);//RM вход
	ammonac[0] = _:CreateDynamicPickup(1318, 23, 1368.9360, -1279.7216, 13.5469, 0);//
	ammonac[1] = _:CreateDynamicPickup(1318, 23, 285.4752, -41.7966, 1001.5156, 0);//
	ammonac[2] = _:CreateDynamicPickup(1318, 23, -2625.8296, 208.2379, 4.8125, 0);//
	ammonac[3] = _:CreateDynamicPickup(1318, 23, 285.9187, -86.7644, 1001.5229, 0);//
	ammonac[4] = _:CreateDynamicPickup(1318, 23, 2159.5449, 943.2165, 10.8203, 0);//
	ammonac[5] = _:CreateDynamicPickup(1318, 23, 315.8831, -143.6591, 999.6016, 0);//
	narkoexit = _:CreateDynamicPickup(1318, 23, 318.6952, 1114.5037, 1083.8828, 0);//наркопритон
	narkoenter =  _:CreateDynamicPickup(1318, 23, 2166.0068, -1671.3362, 15.0734, 0);//наркопритон
	ash = _:CreateDynamicPickup(1318, 23, -2026.8085, -103.6107, 1035.1798, 1);//autoschool1
	autoschool1 = _:CreateDynamicPickup(1318, 23, -2026.5902, -101.8477, 35.1641, 0);//autoschool1
	avtosh[0] = _:CreateDynamicPickup(1318, 23, -2029.6637, -120.8377, 35.1728, 0);//autoschool2
	avtosh[1] = _:CreateDynamicPickup(1318, 23, -2029.6525, -119.6210, 1035.1719, 1);//autoschool2
	autoschool1 = _:CreateDynamicPickup(1318, 23, -2026.5902, -101.8477, 35.1641, 0);//Автошкола 1 вход
	marenter[0] = _:CreateDynamicPickup(1318, 23, 1481.1272, -1771.6830, 18.7958, 0);//Мэрия
	marenter[1]  = _:CreateDynamicPickup(1318, 23, 368.4153, 194.0033, 1008.3828, 0);//2выход у мэрии
	marenter[2]  = _:CreateDynamicPickup(1318, 23, 1413.2067, -1790.5966, 15.4356, 0);//
	marexit = _:CreateDynamicPickup(1318, 23, 390.1618, 173.8988, 1008.3828, 0);//city hall
	bankpic[0] = _:CreateDynamicPickup(1318, 23, 1411.5004, -1699.6112, 13.5395, 0);//Банк вход
	bankpic[1] = _:CreateDynamicPickup(1318, 23, 2304.6968, -16.1388, 26.7422, 0);//Банк выход
	banksf = _:CreateDynamicPickup(1318, 23, -2172.0627, 252.1688, 35.3385, 0);//Банк  sf выход
	ballasvhod[0] = _:CreateDynamicPickup(1318, 23, -68.8021, 1351.1979, 1080.2109, 34);//Ballas на улицу
	ballasvhod[1] = _:CreateDynamicPickup(1318, 23, 2650.6992, -2021.8175, 14.1766, 0);//Ballas в интерьр
	rifa[0] = _:CreateDynamicPickup(1318, 23, -229.29, 1401.13, 27.77, 63);//Рифа вход на улицу
	rifa[1] = _:CreateDynamicPickup(1318, 23, 2185.8225, -1815.2219, 13.5469, 0);//Рифа вход
	vagospic[0] = _:CreateDynamicPickup(1318, 23, 2770.7471, -1628.7227, 12.1775, 0);//Vagos вход
	vagospic[1] = _:CreateDynamicPickup(1318, 23, 300.4915, 305.8677, 1003.5391, 75);//Vagos выход
	aztecpic[0] = _:CreateDynamicPickup(1318, 23, 1667.52, -2106.94, 14.07, 0);//Aztec вход
	aztecpic[1] = _:CreateDynamicPickup(1318, 23, -42.5856, 1405.4747, 1084.4297, 36);//Aztec выход
	grooveexit = _:CreateDynamicPickup(1318, 23, 2495.7993, -1692.4044, 1014.7422, 1);//grove spawn выход
	grooveenter = _:CreateDynamicPickup(1318, 23, 2495.3271, -1690.9893, 14.7656, 0);//Дом грув
	CreateDynamicMapIcon(2233.9912,1714.6836,1012.3828,44,0); // Casino LV
	med2 = _:CreateDynamicPickup(1318, 23, -2655.1057128906, 639.49499511719, 13.95302772522, 0);
	med1 = _:CreateDynamicPickup(1318, 23, 217.853179, -137.695770, 992.742187, 0);
	//----------------------------------------------------------------------[ Русская ]----------------------------------------
	plen[0] = _:CreateDynamicPickup(1318, 23, 305.6964, -159.2085, 999.5938, 0);//стрелка1
	plen[1] = _:CreateDynamicPickup(1318, 23, 306.4392, -159.2731, 999.5938, 0);//стрелка2
	zona = _:CreateDynamicPickup(1318, 23, 279.2340, 1833.1393, 18.0874, 0);//стрелка1
	zonaa = _:CreateDynamicPickup(1318, 23, 291.8918, 1833.7253, 18.1027, 0);//стрелка2
	sklad[0] = _:CreateDynamicPickup(1318, 23, 340.5722, 1949.2020, 22.0172, 0);//стрелка3
	sklad[1] = _:CreateDynamicPickup(1318, 23, 316.3806, -170.2857, 999.5938, 0);//стрелка4


	HitmanPickup = _:CreateDynamicPickup(1318, 23, -2045.38110351563, -2523.06469726563, 31.0668067932129, 0);
	HitmanPickupOut = _:CreateDynamicPickup(1318, 23, 243.806350708008, 304.958282470703, 999.1484375, 505);

	return 1;
}

// Init_World
hook OnGameModeInit@5()
{
	for(new c=0;c<CAR_AMOUNT;c++)
	{
	}
	Prop_LoadHouses();
	Prop_LoadShops();
	Prop_LoadWorkshops();
	LoadBankMafia();
	LoadBankFrac();
	CreateVehicles();//создает машины
	CreateObjects();//создает обьекты
	Furi[0][gBallas] = 0;
	Furi[0][gVagos] = 0;
	Furi[0][gGrove] = 0;
	Furi[0][gAztek] = 0;
	Furi[0][gRifa] = 0;
	PlayerHaul[0][pLoad] = 0;
	Mater[0][zLoad] = 0;
	Mater[1][zLoad] = 0;
	Mater[2][zLoad] = 0;
	Mater[3][zLoad] = 0;
	Mater[4][zLoad] = 0;
	Mater[5][zLoad] = 0;
	PlayersHaul[0][sLoad] = 0;
	MatHaul[0][mCapasity] = 5000;
	MatHaul[1][mCapasity] = 5000;
	MatHaul[2][mCapasity] = 5000;
	gettime(ghour, gminute, gsecond);
	Time_ShiftHour(ghour);
	ghour = shifthour;
	if(!realtime)
	{
		SetWorldTime(wtime);
	}
	LimitPlayerMarkerRadius(100.0);
	ManualVehicleEngineAndLights();
	AllowInteriorWeapons(true);
	AllowAdminTeleport(true);
	for(new i = 0; i < sizeof(CreatedCars); i++)
	{
		CreatedCars[i] = 0;
	}
	for(new i = 0; i <= sizeof(Peds)-1; i++)
	{
		AddPlayerClass(Peds[i][0],1958.3783,1343.1572,1100.3746,269.1425);
	}

	return 1;
}

// Init_MapIcons
hook OnGameModeInit@6()
{
	//-------------------------[ Респы банд ] -------------------------
	CreateDynamicMapIcon(2648.8896,-2021.3033,13.5469,59,0);  // баллас
	CreateDynamicMapIcon(2774.1741,-1627.7917,12.1775,60,0);  // вагос
	CreateDynamicMapIcon(2495.3684,-1688.0365,13.5553,62,0);  // грув
	CreateDynamicMapIcon(1804.1624,-2124.8953,13.9424,58,0);  // ацтек
	CreateDynamicMapIcon(2185.9600,-1811.9399,13.5469,61,0);  // рифа
	CreateDynamicMapIcon(523.9487,-1812.9863,6.5781,19,0);
	//------------------------ Иконки на карте - ///// map icon --
	CreateDynamicMapIcon(-2.9803,-363.4466,5.4297,51,0); //
	CreateDynamicMapIcon(-1882.5100,866.3918,35.1719,45,0); //clothes sf
	CreateDynamicMapIcon(472.4380,-1515.5332,40.5726,45,0); //clothes ls
	CreateDynamicMapIcon(542.1437,-1272.3624,51.3059,55,0); //Car ls
	CreateDynamicMapIcon(-1948.4501,278.1562,68.9698,55,0); //Car sf
	CreateDynamicMapIcon(-1638.6560,1206.3889,68.9698,55,0); //car sf
	CreateDynamicMapIcon(1657.0205,2254.5571,10.8203,25,0); //Сasino RIch
	CreateDynamicMapIcon(1481.2144,-1756.5200,17.5313,56,0); //
	CreateDynamicMapIcon(1552.8314,-1675.9022,16.1953,30,0); //
	CreateDynamicMapIcon(-2243.8826,-87.9706,35.3203,49,0); //мисти
	CreateDynamicMapIcon(2312.4189,-1641.4185,22.3378,49,0); //бар
	CreateDynamicMapIcon(1414.0972,-1701.0652,13.5395,52,0);// банк лс
	CreateDynamicMapIcon(-2172.0627,252.1688,35.3385,52,0);// банк сф
	CreateDynamicMapIcon(2421.2842,-1221.6509,25.4070,49,0); //пиг пен
	CreateDynamicMapIcon(1834.7672,-1682.3358,13.4178,49,0); //альхамбра
	CreateDynamicMapIcon(-2623.7166,1410.6890,7.0938,49,0); //джизз
	CreateDynamicMapIcon(1365.6863,-1279.8872,13.5469,18,0); //Аммо лс
	CreateDynamicMapIcon(-2026.9664,-100.3766,35.1641,36,0); //АШ
	CreateDynamicMapIcon(1365.6863,-1279.8872,13.5469,18,0); //Аммо лс
	CreateDynamicMapIcon(-2626.6384,210.3960,4.5971,18,0); //Аммо сф
	CreateDynamicMapIcon(2159.5449,943.2165,10.8203,18,0); //Аммо лв
	CreateDynamicMapIcon(2228.5789,-1721.7820,13.5654,54,0);  // спортзал лс
	CreateDynamicMapIcon(-2270.6406,-155.9734,35.3203,54,0);  // спортзал сф
	CreateDynamicMapIcon(1961.8124,-2189.2671,13.5469,53,0); //Гонка
	//----------------------------- зона 51 -----------------------------
	CreateDynamicMapIcon(212.2816,1812.2374,21.8672,56,0); //точка наблюдения
	///-------------------------------Пицерии и Бургеры------------
	CreateDynamicMapIcon(-1816.5311,618.6709,35.1719,29,0); //pizza
	CreateDynamicMapIcon(-1911.7004,828.8093,35.1719,10,0); //burger
	CreateDynamicMapIcon(-2336.1675,-168.1730,35.3203,10,0); //burger
	CreateDynamicMapIcon(-2671.7808,257.9283,4.6328,29,0); //pizza
	CreateDynamicMapIcon(2102.0913,-1808.8442,38.0027,29,0); //pizza
	CreateDynamicMapIcon(2397.4641,-1903.6409,38.0027,29,0); //pizza
	CreateDynamicMapIcon(800.9893,-1619.9106,38.0027,10,0); //burger
	CreateDynamicMapIcon(932.5351,-1381.1470,32.0997,29,0); //pizza
	CreateDynamicMapIcon(183.6340,1175.7919,22.6676,29,0); //pizza
	CreateDynamicMapIcon(2420.4573,-1508.2711,24.0000,14,0); //pizza
	CreateDynamicMapIcon(1204.3881,-915.2735,66.4264,10,0); //burger
	CreateDynamicMapIcon(2391.6345,2041.7228,40.0850,14,0); //pizza
	CreateDynamicMapIcon(1163.3766,2079.7026,40.0850,10,0); //burger

	return 1;
}

// Init_Properties
hook OnGameModeInit@7()
{
	new string2[100];

	for(new h = 0; h < sizeof(BizzInfo); h++)
	{
		if(BizzInfo[h][bOwned] == 0)
		{
			CreateDynamicPickup(1318, 23, BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ], 0);
			pickups++;
			format(string2, sizeof(string2), "Цена: %i\nБизнес продаётся",BizzInfo[h][bBuyPrice]);
			BizzInfo[h][bLocked] = 1;
			BizzInfo[h][bLabel] = Create3DTextLabel("~~~~~~~~~~~~~~~~~\nИспользуйте команду\nв данном месте\n~~~~~~~~~~~~~~~~~",COLOR_YELLOW,BizzInfo[h][bBarX],BizzInfo[h][bBarY],BizzInfo[h][bBarZ],20.0,0,true);
			BizzInfo[h][bLabel] = Create3DTextLabel(string2,COLOR_YELLOW,BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ],20.0,0,true);
		}
		if(BizzInfo[h][bOwned] == 1)
		{
			CreateDynamicPickup(1318, 23, BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ], 0);
			pickups++;
			format(string2,sizeof(string2), "%s\nВладелец:\n %s", BizzInfo[h][bMessage], BizzInfo[h][bOwner]);
			BizzInfo[h][bLabel] = Create3DTextLabel(string2,TEAM_GROVE_COLOR,BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ],20.0,0,true);
		}
	}
	for(new h = 0; h < sizeof(AvtoInfo); h ++)
	{
		CreateDynamicObject(18728, AvtoInfo[h][abPicX],AvtoInfo[h][abPicY],AvtoInfo[h][abPicZ], 0.0000, 0.0000, 100.000);
		AvtoInfo[h][abLabel] = Create3DTextLabel("~~~~~~~~~~~~~~~~~\nЗаказ\nтюнинга\n/buytune\n~~~~~~~~~~~~~~~~~",COLOR_YELLOW,AvtoInfo[h][abPicX],AvtoInfo[h][abPicY],AvtoInfo[h][abPicZ],20.0,AvtoInfo[h][abWorld],true);
		AvtoInfo[h][abWorkers] = 0;
		AvtoInfo[h][abPlaces] = 255;
		if(AvtoInfo[h][abOwned] == 0)
		{
			CreateDynamicPickup(1318, 23, AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ], 0);
			format(string2, sizeof(string2), "Автомастерская: %s\nЦена: %i\nПродаётся",AvtoInfo[h][abMessage],AvtoInfo[h][abBuyPrice]);
			AvtoInfo[h][abLocked] = 1;
			AvtoInfo[h][abLabel] = Create3DTextLabel(string2,COLOR_YELLOW,AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ],20.0,0,true);
		}
		if(AvtoInfo[h][abOwned] == 1)
		{
			CreateDynamicPickup(1318, 23, AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ], 0);
			format(string2,sizeof(string2), "Автомастерская:%s\nВладелец:\n %s", AvtoInfo[h][abMessage], AvtoInfo[h][abOwner]);
			AvtoInfo[h][abLabel] = Create3DTextLabel(string2,TEAM_GROVE_COLOR,AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ],20.0,0,true);
		}
		CreateDynamicMapIcon(AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ],27,0);
	}
	for(new h = 0; h < sizeof(SBizzInfo); h++)
	{
		if(SBizzInfo[h][sbOwned] == 0)
		{
			format(string2, sizeof(string2), "Цена: %i\nБизнес продаётся",SBizzInfo[h][sbBuyPrice]);
			SBizzInfo[h][sbLocked] = 1;
			SBizzInfo[h][sbLabel] = Create3DTextLabel(string2,COLOR_YELLOW,SBizzInfo[h][sbEntranceX], SBizzInfo[h][sbEntranceY], SBizzInfo[h][sbEntranceZ],20.0,0,true);
		}
		if(SBizzInfo[h][sbOwned] == 1)
		{
			format(
				string2,
				sizeof(string2),
				"%s\nВладелец:\n %s\nЦена бензина: %i вирт",
				SBizzInfo[h][sbMessage],
				SBizzInfo[h][sbOwner],
				SBizzInfo[h][sbProductPrice]
			);
			SBizzInfo[h][sbLabel] = Create3DTextLabel(string2,TEAM_GROVE_COLOR,SBizzInfo[h][sbEntranceX], SBizzInfo[h][sbEntranceY], SBizzInfo[h][sbEntranceZ],5.0,0,true);
		}
		CreateDynamicMapIcon(SBizzInfo[h][sbEntranceX], SBizzInfo[h][sbEntranceY], SBizzInfo[h][sbEntranceZ],56,0);
	}
	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hOwned] == 0)
		{
			HouseInfo[h][hPickup] = _:CreateDynamicPickup(1273, 23, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], -1);
			pickups++;
			HouseInfo[h][hMapIcon] = CreateDynamicMapIcon(HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 31, COLOR_WHITE, 0, -1, -1, 400.0);
		}
		if(HouseInfo[h][hOwned] == 1)
		{
			HouseInfo[h][hPickup] = _:CreateDynamicPickup(1272, 23, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], -1);
			pickups++;
			HouseInfo[h][hMapIcon] = CreateDynamicMapIcon(HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ], 32, COLOR_WHITE, 0, -1, -1, 400.0);
		}
	}
	for(new i = 0, max_slots = GetMaxPlayers(); i < max_slots; i++)
	{
		dinamic[i] = CreateDynamicCP(1159.3130,-1771.3904,16.5938,1.5, 0, 0, i,10.0);
		dinamicash[i] = CreateDynamicCP(-2026.6854,-114.3436,1035.1719,1.5, 1, 3, i,5.0);
	}

	return 1;
}

// Init_Timers
hook OnGameModeInit@8()
{
	//----------------------------[ Таймеры ]----------------------------------------------------------------------------------
	synctimer = SetTimer("Timer_Sync", 60000, true);
	unjailtimer = SetTimer("SetPlayerUnjail", 1000, true);
	reklamatimer = SetTimer("Timer_Advert",200000,true);
	SetTimer("Timer_Second",1000,true);
	TT = SetTimer("Afk_Count", 5000,true);
	othtimer = SetTimer("OtherTimer", 3000, true);
	Hptimer = SetTimer("Health_Check", 30000, true);
	pickuptimer = SetTimer("CustomPickups", 1600, true);
	SetTimer("GangZone_BattleCheck",5000,true);
	SetTimer("MafiaZone_BattleCheck",10000,true);
	for(new Vehicles = 0; Vehicles < sizeof(Fuell); Vehicles++)
	{
		taxiLabel3d[Vehicles] = mechanicLabel3d[Vehicles] = JobText1[Vehicles] = Text3D:INVALID_3DTEXT_ID;
		avtopick[Vehicles] = -1;
		Fuell[Vehicles] = 50;
		vehcreat[Vehicles] = 0;
	}
	for(new p = 0; p < sizeof(taxiFareLabel3d); p++)
	{
		taxiFareLabel3d[p] = Text3D:INVALID_3DTEXT_ID;
	}
	foreach (new vehicleid : Vehicle)
	{
		SetVehicleNumberPlate(vehicleid, "Role Play");
	}

	return 1;
}




// full = true writes every column of every account (planned save before a restart); otherwise only changed columns are written
stock SaveAccounts(bool:full = false)
{
	foreach (new i : Player)
	{
		if(gPlayerLogged[i] == 1)
		{
			Acc_Save(i, full);
		}
	}
}


stock Acc_SaveNow(playerid)
{
	return Acc_Save(playerid); // audit mysql: whole PlayerInfo row, see modules/accounts.inc
}


stock Prop_SaveNow()
{
	Prop_Save(true); // audit mysql: see modules/properties.inc

	return 1;
}


public OnPropUpdate()
{
	Prop_Save(false); // audit mysql: see modules/properties.inc

	return 1;
}
