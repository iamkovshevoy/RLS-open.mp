// core: pickup events
#if defined _RLS_CORE_PICKUP_EVENTS_INC
	#endinput
#endif
#define _RLS_CORE_PICKUP_EVENTS_INC

// Pickup_Intro
hook OnPlayerPickUpDynamicPickup@0(playerid, pickupid)
{
	if(pickupid == cargoJobPickup)
	{
		static rabotadialog[2148];

		format(rabotadialog,sizeof(rabotadialog), "%s%s%s%s%s%s%s%s%s%s%s%s",
			rabotaMSG[0],rabotaMSG[1],rabotaMSG[2],rabotaMSG[3],rabotaMSG[4],rabotaMSG[5],rabotaMSG[6],rabotaMSG[7],rabotaMSG[8],rabotaMSG[9],rabotaMSG[10],rabotaMSG[11]);
		Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Информация о работе", rabotadialog, "Ок", "");
	}
	if(pickupid==pickupenter) //pickupenter это название пикапа
	{
		SetPlayerPos(playerid,269.48,-265.73,1185.87 );
		SetPlayerInterior(playerid,0);
	}
	if(pickupid == dice1)
	{
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		gDice[playerid] = 1;
		SendClientMessage(playerid, COLOR_BLUE,"Вам выдали игральные кости");
		SendClientMessage(playerid, COLOR_WHITE,"(( Введите: /dice, чтобы бросить ))");
	}

	return 1;
}

// Pickup_Activities
hook OnPlayerPickUpDynamicPickup@1(playerid, pickupid)
{
	if(pickupid == parashut)
	{
		GivePlayerWeapon(playerid, WEAPON:46, 100);
	}
	else if(pickupid == deliveryJobPickup)
	{
		static dil[2148];

		format(dil,sizeof(dil), "%s%s%s%s%s%s%s%s%s%s%s",
			dilMSG[0],dilMSG[1],dilMSG[2],dilMSG[3],dilMSG[4],dilMSG[5],dilMSG[6],dilMSG[7],dilMSG[8],dilMSG[9],dilMSG[10]);
		Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Работа: Развозчик материалов", dil, "Ок", "");
	}
	else if(pickupid == paint)
	{
		if(PaintballRound >= 1)
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Регистрация закрыта!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pLevel] <=2 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Участвовать можно с 3-х лет проживания в штате!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pWarns] >=1 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Нельзя участвовать с Warnom!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if( PlayerPaintballing[playerid] == 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"Вы уже зарегистрированы на матч!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		SendClientMessage(playerid, 0x6495EDFF, "Вы зарегистрировались на матч");
		PaintballPlayers += 1;
		PlayerPaintballing[playerid] = 1;
	}
	else if(pickupid == sportzal[0])
	{
		if(PlayerInfo[playerid][pJob] == 6 && PlayerInfo[playerid][pMember] == 0)
		{
			SetPlayerSkin(playerid, 49);
		}
		Player_Teleport(playerid, 5, 771.4412, -2.7885, 1000.7279, 21.2131);
	}
	else if(pickupid == sportzal[1])
	{
		Player_Teleport(playerid, 0, 2227.1162, -1723.1353, 13.5533, 130.5909);
		SetPlayerFightingStyle (playerid, FIGHT_STYLE_NORMAL);
		if(PlayerInfo[playerid][pMember] >=1) {	SetPlayerSkin(playerid,PlayerInfo[playerid][pModel]);}
		if(PlayerInfo[playerid][pMember] ==0) {	SetPlayerSkin(playerid,PlayerInfo[playerid][pSkin]);}
	}

	return 1;
}

// Pickup_Mysti
hook OnPlayerPickUpDynamicPickup@2(playerid, pickupid)
{
	if(pickupid == mysti)
	{
		Player_Teleport(playerid, 0, -2244.3213, -88.3789, 35.3203, 87.1145);
	}

	return 1;
}

// Pickup_Cars
hook OnPlayerPickUpDynamicPickup@3(playerid, pickupid)
{
	if(pickupid==pickupex) //pickupenter это название пикапа
	{
		SetPlayerPos(playerid,1153.72,-1766.81,16.59);
		SetPlayerInterior(playerid,0);
	}
	else if(pickupid == carpick)
	{
		if(PlayerInfo[playerid][pDriverLicense] != 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"У вас нету Лицензии на управление авто");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
		{
			SendClientMessage(playerid,COLOR_RED,"У вас нет дома");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pCarModel] != 462)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_CarSaleA,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Покупка машины",
				" Вы уже имеете автомобиль, при покупке новой, старая машина будет заменена.\n Продолжить покупку?",
				"Да",
				"Нет"
			);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		world[playerid] = random(50);
		new mashina;

		mashina = CreateVehicle(400,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina,world[playerid]); // carid - id авто, 666- id вирт мира
		SetPlayerVirtualWorld(playerid,world[playerid]);
		GameTextForPlayer(playerid, "~n~~n~~n~~n~~n~~n~~g~LANDSTALKER COST : 130000", 10000, 3);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	else if(pickupid == carpick2)
	{
		if(PlayerInfo[playerid][pDriverLicense] != 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"У вас нету Лицензии на управление авто");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
		{
			SendClientMessage(playerid,COLOR_WHITE,"У вас нет дома");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pCarModel] != 462)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_CarSaleB,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Покупка машины",
				" Вы уже имеете автомобиль, при покупке новой, старая машина будет заменена.\n Продолжить покупку?",
				"Да",
				"Нет"
			);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		world1[playerid] = random(50);
		new mashina;

		mashina = CreateVehicle(419,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina, world1[playerid]); // carid - id авто, 666- id вирт мира
		SetPlayerVirtualWorld(playerid,world1[playerid]);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	else if(pickupid == carpick3)
	{
		if(PlayerInfo[playerid][pDriverLicense] != 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"У вас нету Лицензии на управление авто");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
		{
			SendClientMessage(playerid,COLOR_WHITE,"У вас нет дома");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pCarModel] != 462)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_CarSaleC,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Покупка машины",
				" Вы уже имеете автомобиль, при покупке новой, старая машина будет заменена.\n Продолжить покупку?",
				"Да",
				"Нет"
			);
			return Y_HOOKS_BREAK_RETURN_1;
		}
		world2[playerid] = random(50);
		new mashina;

		mashina = CreateVehicle(402,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina, world2[playerid]); // carid - id авто, 666- id вирт мира
		SetPlayerVirtualWorld(playerid,world2[playerid]);
		GameTextForPlayer(playerid, "~n~~n~~n~~n~~n~~n~~g~BUFFALO ~y~COST : 3200000", 10000, 3);
		return Y_HOOKS_BREAK_RETURN_1;
	}
	else if(pickupid == arace)
	{
		if(EndingKartRound >= 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"Регистрация закрыта!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pLevel] <=2 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Участвовать можно с 3-х лет проживания в штате!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pWarns] >=1 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Нельзя участвовать с Warnom!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if( PlayerKarting[playerid] == 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"Вы уже зарегистрированы на гонку!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		SendClientMessage(playerid, 0x6495EDFF, "Вы зарегистрировались на гонку!");
		KartingPlayers += 1;
		PlayerKarting[playerid] = 1;
	}
	else if(pickupid == motorace)
	{
		if(EndingmotoRound >= 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"Регистрация закрыта!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pLevel] < 2 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Участвовать можно с 2-х лет проживания в штате!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(PlayerInfo[playerid][pWarns] >=1 )
		{
			SendClientMessage(playerid,COLOR_GRAD1,"Нельзя участвовать с Warnom!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if( Playermoto[playerid] == 1)
		{
			SendClientMessage(playerid,COLOR_WHITE,"Вы уже зарегистрированы на гонку!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		SendClientMessage(playerid, 0x6495EDFF, "Вы зарегистрировались на гонку!");
		MotoPlayers += 1;
		Playermoto[playerid] = 1;
	}
	else if(pickupid == hitpick)
	{
		if(PlayerInfo[playerid][pMember] == 23)
		{
			GivePlayerWeapon(playerid, WEAPON:24, 35);
			GivePlayerWeapon(playerid, WEAPON:31, 150);
			GivePlayerWeapon(playerid, WEAPON:4, 1);
			GivePlayerWeapon(playerid, WEAPON:34, 30);
			SendClientMessage(playerid, 0x6495EDFF, "Вам выдано оружие");
		}
		else
		{
			SendClientMessage(playerid, 0x6495EDFF, "Вы не хитман!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}

// Pickup_Entrances1
hook OnPlayerPickUpDynamicPickup@4(playerid, pickupid)
{
	if(pickupid == gonkae[0]) //гонка вход
	{
		Player_Teleport(playerid, 3, 831.7769, 6.8750, 1004.1797, 108.1610);
	}
	else if(pickupid == gonkae[1]) //гонка вход
	{
		raceCheckpointsDone[playerid] =0;
		Player_Teleport(playerid, 0, 1952.9702, -2177.6379, 13.5469, 353.8560, 0);
		PlayerKarting[playerid] = 0;
		CP[playerid] = 0;
		KartingPlayers -= 1;
	}
	else if(pickupid == lspic[0]) //
	{
		Player_Teleport(playerid, 0, 1650.9956, -1640.6299, 83.7788, 304.8376);
	}
	else if(pickupid == lspic[1]) //
	{
		Player_Teleport(playerid, 0, 1658.2383, -1693.4553, 15.6094, 175.8234);
	}
	else if(pickupid == pdd)
	{
		GameTextForPlayer(playerid, "~y~/pdd", 1000, 1);
	}
	else if(pickupid == pigpen)
	{
		Player_Teleport(playerid, 0, 2421.7114, -1221.1361, 25.4387, 188.2947);
	}
	else if(pickupid == med1) //mediki Ylica
	{
		Player_Teleport(playerid, 0, -2655.4260, 635.0480, 14.4531, 174.0566);
	}
	else if(pickupid == med2) //Mediki Interier
	{
		Player_Teleport(playerid, 2, 215.0339, -137.7250, 992.7422, 92.4441);
	}
	else if(pickupid == jizzy)
	{
		Player_Teleport(playerid, 0, -2623.5752, 1410.0554, 7.0938, 210.1440);
	}
	else if(pickupid == burger[0]) //
	{
		Player_Teleport(playerid, 0, 1199.2008, -920.0023, 43.1096, 169.1297);
	}
	else if(pickupid == pizza[0]) //
	{
		Player_Teleport(playerid, 0, 2103.1228, -1806.1877, 13.5547, 87.3147);
	}
	else if(pickupid == pizza[1]) //
	{
		Player_Teleport(playerid, 0, -1815.9906, 615.9285, 35.1719, 182.5506);
	}
	else if(pickupid == pizza[2]) //
	{
		Player_Teleport(playerid, 0, 924.3772, -1353.6490, 13.3772, 182.5506);
	}
	else if(pickupid == alhambraPickup) //
	{
		Player_Teleport(playerid, 0, 1833.5907, -1682.9531, 13.4669, 85.5382);
	}
	else if(pickupid == workshopPickup[0]) //
	{
		Player_Teleport(playerid, 0, 1657.9347, 2197.8618, 10.8203, 183.9151, 0);
		RemovePlayerAttachedObject(playerid,0);
	}
	else if(pickupid == workshopPickup[1]) //
	{
		Player_Teleport(playerid, 0, -1800.4135, 1197.5573, 25.1194, 182.3717, 0);
		RemovePlayerAttachedObject(playerid,0);
	}
	else if(pickupid == workshopPickup[2]) //
	{
		Player_Teleport(playerid, 0, 854.0541, -601.7619, 18.4219, 0.6835, 0);
		RemovePlayerAttachedObject(playerid,0);
	}
	else if(pickupid == burger[1]) //
	{
		Player_Teleport(playerid, 0, 813.0128, -1616.3463, 13.5547, 274.2879);
	}
	else if(pickupid == viaplando) //
	{
		Player_Teleport(playerid, 0, 2269.5942, -77.4715, 26.5859, 183.8331);
	}
	else if(pickupid == tengreen) //
	{
		Player_Teleport(playerid, 0, 2307.3132, -1645.9664, 14.8270, 152.2798);
	}
	else if(pickupid == narkoenter) //
	{
		Player_Teleport(playerid, 5, 318.2598, 1118.8209, 1083.8828, 2.7967, 0);
	}
	else if(pickupid == sfpdpic[0]) //
	{
		Player_Teleport(playerid, 0, -2052.4917, 458.5779, 35.1719, 312.1454);
	}
	else if(pickupid == sfpdpic[1]) //
	{
		Player_Teleport(playerid, 0, -2047.0208, 450.5458, 139.7422, 153.7635);
	}
	else if(pickupid == lcnpic[0]) //
	{
		Player_Teleport(playerid, 0, 1451.7043, 749.8376, 11.0234, 89.1102, 0);
	}

	return 1;
}

// Pickup_Entrances2
hook OnPlayerPickUpDynamicPickup@5(playerid, pickupid)
{
	if(pickupid == lcnpic[1]) //
	{
		Player_Teleport(playerid, 5, 1298.6915, -794.2542, 1084.0078, 349.0933, 2);
	}
	else if(pickupid == zip[0]) //виктим
	{
		inZipShop[playerid] = 1;
		Player_Teleport(playerid, 18, 161.6730, -95.5809, 1001.8047, 1.0183);
	}
	else if(pickupid == zip[1]) //
	{
		inZipShop[playerid] = 0;
		Player_Teleport(playerid, 0, -1885.0364, 862.9141, 35.1719, 151.0559);
	}
	else if(pickupid == casino) //
	{
		gDice[playerid] = 0;
		Player_Teleport(playerid, 0, 1658.6047, 2253.2153, 11.0625, 354.6682);
	}
	else if(pickupid == shop[2])
	{
		Player_Teleport(playerid, 0, -1673.5123, 431.4032, 7.1797, 257.8152, 0);
	}
	else if(pickupid == shop[0])
	{
		Player_Teleport(playerid, 0, 1931.2080, -1775.9785, 13.5469, 263.9579, 0);
	}
	else if(pickupid == shop[1]) //
	{
		Player_Teleport(playerid, 0, -81.1964, -1168.3134, 2.2146, 58.5935, 0);
	}
	else if(pickupid == shop[3])
	{
		Player_Teleport(playerid, 0, 998.2327, -920.4987, 42.1797, 104.2105, 0);
	}
	else
		if(pickupid == HitmanPickup)
	{
		if(PlayerInfo[playerid][pMember] == 23)
		{
			Player_Teleport(playerid, 1, 245.551849365234, 304.988159179688, 999.148437, 355.8037, 505);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}

enum E_PICK_PORT
{
	ppPickup,
	ppInterior,
	Float:ppX,
	Float:ppY,
	Float:ppZ,
	Float:ppAngle,
	ppWorld,
	bool:ppCopOnly,
	bool:ppFreeJail, // clears jailKeys on the way out
	ppGameText[24]
}

static g_pick_port[64][E_PICK_PORT];
static g_pick_port_count;
static bool:g_pick_port_ready;

static PickPort_Add(pickupid, interior, Float:x, Float:y, Float:z, Float:angle, virtual_world, cop_only, free_jail, const gametext[])
{
	if(g_pick_port_count >= sizeof g_pick_port)
	{
		return 0;
	}

	g_pick_port[g_pick_port_count][ppPickup] = pickupid;
	g_pick_port[g_pick_port_count][ppInterior] = interior;
	g_pick_port[g_pick_port_count][ppX] = x;
	g_pick_port[g_pick_port_count][ppY] = y;
	g_pick_port[g_pick_port_count][ppZ] = z;
	g_pick_port[g_pick_port_count][ppAngle] = angle;
	g_pick_port[g_pick_port_count][ppWorld] = virtual_world;
	g_pick_port[g_pick_port_count][ppCopOnly] = bool:cop_only;
	g_pick_port[g_pick_port_count][ppFreeJail] = bool:free_jail;
	strmid(g_pick_port[g_pick_port_count][ppGameText], gametext, 0, strlen(gametext), 24);
	g_pick_port_count++;

	return 1;
}

// Interior doors: a pickup id, where it leads and who may use it (filled once, pickups are created in OnGameModeInit)
stock PickPort_Init()
{
	PickPort_Add(victim[0], 5, 225.2378, -8.0487, 1002.2109, 89.5070, -1, 0, 0, "");
	PickPort_Add(victim[1], 0, 458.0936, -1501.5496, 31.0372, 101.4322, -1, 0, 0, "");
	PickPort_Add(narkoexit, 0, 2168.0977, -1673.5548, 15.0826, 217.7220, 0, 0, 0, "");
	PickPort_Add(ammonac[4], 7, 313.7110, -140.3784, 999.6016, 334.2157, 0, 0, 0, "~y~+ /buygun");
	PickPort_Add(ammonac[5], 0, 2156.1997, 943.3864, 10.8203, 81.7582, 0, 0, 0, "");
	PickPort_Add(ammonac[2], 4, 286.8773, -83.5809, 1001.5156, 334.2157, 0, 0, 0, "~y~+ /buygun");
	PickPort_Add(ammonac[3], 0, -2626.6384, 210.3960, 4.5971, 13.1113, 0, 0, 0, "");
	PickPort_Add(ammonac[0], 1, 286.9145, -38.6596, 1001.5156, 329.0564, 0, 0, 0, "~y~+ /buygun");
	PickPort_Add(ammonac[1], 0, 1366.5776, -1279.5397, 13.5469, 89.7301, 0, 0, 0, "");
	PickPort_Add(rmpic[1], 5, 1298.6915, -794.2542, 1084.0078, 349.0933, 1, 0, 0, "");
	PickPort_Add(rmpic[0], 0, 940.2619, 1733.4958, 8.8516, 276.0833, 0, 0, 0, "");
	PickPort_Add(yakexit[1], 5, 1298.6915, -794.2542, 1084.0078, 349.0933, -1, 0, 0, "");
	PickPort_Add(yakexit[0], 0, 1457.5305, 2773.4219, 10.8203, 276.0466, -1, 0, 0, "");
	PickPort_Add(fbi1, 0, -2453.7595, 503.7701, 30.0798, 272.4807, -1, 0, 0, "");
	PickPort_Add(fbi, 5, 322.1685, 304.5911, 999.1484, 6.1412, -1, 0, 0, "");
	PickPort_Add(lspd[4], 0, 1528.010864, -1678.141723, 5.890625, 259.617370, 0, 0, 0, "");
	PickPort_Add(lspd[2], 6, 316.3837, -167.8547, 999.5938, 34.3574, 5, 0, 0, "");
	PickPort_Add(sf[0], 0, -1606.4532, 674.2636, -5.2422, 357.2527, 0, 0, 0, "");
	PickPort_Add(sf[2], 10, 217.3147, 121.3382, 999.0156, 272.8898, -1, 0, 0, "");
	PickPort_Add(lspd[5], 6, 246.5438, 85.7663, 1003.6406, 278.0311, -1, 0, 0, "");
	PickPort_Add(avtosh[0], 3, -2029.7194, -118.0359, 1035.1719, 359.7984, 1, 0, 0, "");
	PickPort_Add(avtosh[1], 0, -2029.9843, -123.2148, 35.2010, 178.4111, 0, 0, 0, "");
	PickPort_Add(ash, 0, -2026.9436, -99.6266, 35.1641, 355.8038, 0, 0, 0, "");
	PickPort_Add(lvpdpic[0], 3, 238.5033, 141.1578, 1003.0234, 359.1617, 122, 0, 0, "");
	PickPort_Add(lvpdpic[1], 0, 2295.1934, 2451.8459, 10.8203, 94.8742, 0, 0, 0, "");
	PickPort_Add(lvpdpic[2], 3, 288.7445, 169.2445, 1007.1719, 9.7598, 122, 0, 0, "");
	PickPort_Add(lvpdpic[3], 0, 2340.1965, 2455.9792, 14.9688, 178.3347, 0, 0, 0, "");
	PickPort_Add(lvpdpic[5], 0, 2293.3225, 2468.6162, 10.8203, 93.6957, 0, 0, 0, "");
	PickPort_Add(lspd[0], 6, 246.6428, 65.8026, 1003.6406, 2.2168, -1, 1, 0, "");
	PickPort_Add(lspd[1], 0, 1547.14, -1675.85, 13.95, 91.8310, 0, 1, 1, "");
	PickPort_Add(sf[4], 6, 316.3837, -167.8547, 999.5938, 34.3574, 1, 1, 0, "");
	PickPort_Add(sf[3], 0, -1590.8289, 716.0479, -5.2422, 269.9364, -1, 1, 0, "");
	PickPort_Add(sf[1], 0, -1590.8289, 716.0479, -5.2422, 269.9364, 0, 1, 0, "");
	PickPort_Add(lspd[3], 0, 1568.6962, -1692.2069, 5.8906, 259.617370, 0, 1, 1, "");
	PickPort_Add(rifa[0], 0, 2185.96, -1811.94, 13.55, 400.0, 0, 0, 0, "");
	PickPort_Add(rifa[1], 18, -226.9188, 1401.3635, 27.7656, 500.0, 63, 0, 0, "");
	PickPort_Add(vagospic[0], 4, 303.2970, 307.1475, 1003.5391, 500.0, 75, 0, 0, "");
	PickPort_Add(vagospic[1], 0, 2774.2017, -1628.0233, 12.1775, 330.4577, 0, 0, 0, "");
	PickPort_Add(grooveenter, 3, 2496.1580, -1694.5743, 1014.7422, 177.8856, 1, 0, 0, "");
	PickPort_Add(grooveexit, 0, 2495.1199, -1688.3727, 13.7653, 4.2929, 0, 0, 0, "");
	PickPort_Add(aztecpic[0], 8, -42.31, 1408.18, 1084.43, 1000.0, 36, 0, 0, "");
	PickPort_Add(aztecpic[1], 0, 1667.4498, -2108.3840, 13.8906, 178.1356, 0, 0, 0, "");
	PickPort_Add(bankpic[0], 0, 2307.6462, -15.7474, 26.7496, 281.2246, -1, 0, 0, "");
	PickPort_Add(ballasvhod[0], 0, 2647.9932, -2021.5747, 13.5469, 100.0, 0, 0, 0, "");
	PickPort_Add(ballasvhod[1], 6, -68.6311, 1353.8743, 1080.2109, 100.0, 34, 0, 0, "");
	PickPort_Add(sklad[1], 0, 338.3804, 1949.1343, 22.0174, 92.2485, -1, 0, 0, "");
	PickPort_Add(sklad[0], 6, 316.9104, -168.6356, 999.5938, 355.8037, -1, 0, 0, "");
}

// true when the pickup is a door of the table (the hook is finished then)
stock PickPort_Use(playerid, pickupid)
{
	if(!g_pick_port_ready)
	{
		g_pick_port_ready = true;
		PickPort_Init();
	}

	for(new i = 0; i < g_pick_port_count; i++)
	{
		if(g_pick_port[i][ppPickup] != pickupid)
		{
			continue;
		}

		if(g_pick_port[i][ppCopOnly] && !(IsAArm(playerid) || IsACop(playerid) || IsAMayor(playerid) || jailKeys[playerid] == 1))
		{
			SendClientMessage(playerid, COLOR_WHITE, "Дверь заперта!");

			return true;
		}

		Player_Teleport(
			playerid,
			g_pick_port[i][ppInterior],
			g_pick_port[i][ppX],
			g_pick_port[i][ppY],
			g_pick_port[i][ppZ],
			g_pick_port[i][ppAngle],
			g_pick_port[i][ppWorld]
		);

		if(g_pick_port[i][ppFreeJail])
		{
			jailKeys[playerid] = 0;
		}

		if(g_pick_port[i][ppGameText][0] != EOS)
		{
			GameTextForPlayer(playerid, g_pick_port[i][ppGameText], 2000, 1);
		}

		return true;
	}

	return false;
}

// Pickup_Interiors
hook OnPlayerPickUpDynamicPickup@6(playerid, pickupid)
{
	if(PickPort_Use(playerid, pickupid))
	{
		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(pickupid == HitmanPickupOut)
	{
		if(PlayerInfo[playerid][pMember] == 23)
		{
			Player_Teleport(playerid, 0, -2044.28100585938, -2524.400390625, 31.0668067932129, 355.8037, 0);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}
	else if(pickupid == autoschool1)//автошкола вход1
	{
		{
			Player_Teleport(playerid, 3, -2029.9407, -105.9314, 1035.1719, 183.1738, 1);
		}
	}

	return 1;
}

// (continued)
// Police / FBI armouries: the pickup is buygunzakon[<table index>]
enum E_ARMOURY
{
	arFaction,
	arWeapon1,
	arAmmo1,
	arWeapon2,
	arAmmo2,
	arWeapon3, // 0 = none
	arAmmo3,
	arNotMember[32],
	arGiven[64]
}

static const g_armoury[4][E_ARMOURY] =
{
	{2, 24, 100, 41, 100, 29, 100, "Вы не агент FBI!", "Вам выдано: Deagle (100),Spray (100),MP5 (100)"},
	{1, 3, 1, 24, 100, 0, 0, "Вы не состоите в LSPD!", "Вам выдано: Дубинка, Deagle (100)"},
	{10, 3, 1, 24, 100, 0, 0, "Вы не состоите в SFPD!", "Вам выдано: Дубинка, Deagle (100)"},
	{21, 3, 1, 24, 100, 0, 0, "Вы не состоите в LVPD!", "Вам выдано: Дубинка, Deagle (100)"}
};

// The stock of each armoury lives in its own variable
static Armoury_Stock(index)
{
	switch(index)
	{
		case 0: return fbimats;
		case 1: return lspdmatbi;
		case 2: return sfpdmats;
		case 3: return lvpdmats;
	}

	return 0;
}

static Armoury_TakeStock(index)
{
	switch(index)
	{
		case 0: fbimats -= 100;
		case 1: lspdmatbi -= 100;
		case 2: sfpdmats -= 100;
		case 3: lvpdmats -= 100;
	}
}

// Y_HOOKS_BREAK_RETURN_1 stops the pickup chain after an error message, 1 lets it go on (as before)
static Armoury_Take(playerid, index)
{
	new faction = g_armoury[index][arFaction];

	if(PlayerInfo[playerid][pLeader] != faction && PlayerInfo[playerid][pMember] != faction)
	{
		SendClientMessage(playerid, COLOR_WHITE, g_armoury[index][arNotMember]);

		return 1;
	}

	// the FBI keeps its own timer, the three police departments share one
	new bool:waiting = index == 0 ? PlayerInfo[playerid][pFbiGunTime] > 0 : PlayerInfo[playerid][pLspdGunTime] > 0;

	if(waiting)
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Вы недавно брали оружие, подождите до 30 секунд");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(Armoury_Stock(index) <= 0)
	{
		SendClientMessage(playerid, COLOR_GRAD1, "На складе нет материалов!");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	GivePlayerWeapon(playerid, WEAPON:g_armoury[index][arWeapon1], g_armoury[index][arAmmo1]);
	GivePlayerWeapon(playerid, WEAPON:g_armoury[index][arWeapon2], g_armoury[index][arAmmo2]);

	if(g_armoury[index][arWeapon3] != 0)
	{
		GivePlayerWeapon(playerid, WEAPON:g_armoury[index][arWeapon3], g_armoury[index][arAmmo3]);
	}

	SetPlayerArmour(playerid, 100);
	SetPlayerHealth(playerid, 100);
	PlayerInfo[playerid][pHP] = 100;
	Armoury_TakeStock(index);

	if(index == 0)
	{
		PlayerInfo[playerid][pFbiGunTime] = 60;
	}
	else
	{
		PlayerInfo[playerid][pLspdGunTime] = 60;
	}

	SendClientMessage(playerid, COLOR_ISPOLZUY, g_armoury[index][arGiven]);

	return 1;
}

// Gang material stores: kind 0 = zone 51, kind 1 = aircraft carrier
static Pick_GangMats(playerid, kind)
{
	if(!IsAGang(playerid))
	{
		SendClientMessage(playerid, COLOR_GREY, "Вы не бандит!");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if((kind == 0 ? armmatbi : armmatsf) <= 0)
	{
		SendClientMessage(playerid, COLOR_GRAD1, "На складе нет материалов!");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(PlayerInfo[playerid][pMats] > 1000)
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Нельзя унести больше");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(kind == 0)
	{
		SendClientMessage(playerid, COLOR_BLUE, "Вы взяли 50 материалов со склада зоны 51!");
		armmatbi -= 50;
		PlayerInfo[playerid][pMats] += 50;
	}
	else
	{
		SendClientMessage(playerid, COLOR_BLUE, "Вы взяли 250 материалов со склада Армии: Авианосец!");
		armmatsf -= 100;
		PlayerInfo[playerid][pMats] += 250;
	}

	return 1;
}

static Pick_Mushroom(playerid)
{
	new string[100];

	format(string, sizeof string, "%s срезал(а) гриб", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	PlayerInfo[playerid][pMushrooms] += 1;
	ApplyAnimation(playerid, "BOMBER", "BOM_Plant", 6.1, false, false, false, false, 0, FORCE_SYNC:1);
	SendClientMessage(playerid, COLOR_GREEN, "Грибов собрано: {ffffff}%i", PlayerInfo[playerid][pMushrooms]);

	return 1;
}

// End of the construction work day at the cash desk
static Pick_JobCash(playerid)
{
	if(Works[playerid] == false)
	{
		SendClientMessage(playerid, 0xFFFFFFFF, "Вы еще не устроились!");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(JobAmmount[playerid] == 0)
	{
		SendClientMessage(playerid, 0xFFFFFFFF, "Ты еще ничего не заработал!");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	if(ProrabID[playerid] != INVALID_PLAYER_ID)
	{
		SendClientMessage(playerid, COLOR_RED, "Вы работаете на прораба, просите зарплату у него");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	SendClientMessage(playerid, COLOR_GREEN, "Вы заработали: {FFFFFF}%i вирт", JobAmmount[playerid] * 50);
	Cash_Add(playerid, JobAmmount[playerid] * 50);
	SendClientMessage(playerid, COLOR_GREEN, "Рабочий день завершён!");
	Works[playerid] = false;
	JobAmmount[playerid] = 0;
	JobCP[playerid] = 0;
	Employer[playerid] = 999;
	SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
	Cp_Clear(playerid);

	return 1;
}


hook OnPlayerPickUpDynamicPickup@7(playerid, pickupid)
{
	if(pickupid == lvpdpic[4])
	{
		Dialog_Open(playerid, Dialog:Dlg_DoorEnterA, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Вход", "Куда Вы хотите войти?", "Склад", "На крышу");
	}
	else if(pickupid == lvpdpic[6])
	{
		Dialog_Open(playerid, Dialog:Dlg_DoorEnterB, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Вход", "Куда Вы хотите войти?", "Склад", "Вниз");
	}
	else if(pickupid >= chekmatlva[0] && pickupid <= chekmatlva[9])
	{
		return Pick_GangMats(playerid, 0);
	}
	else if(pickupid >= chekmats[0] && pickupid <= chekmats[2])
	{
		return Pick_GangMats(playerid, 1);
	}
	else if(pickupid >= grib[0] && pickupid <= grib[52])
	{
		return Pick_Mushroom(playerid);
	}
	else if(pickupid >= serdce[0] && pickupid <= serdce[4])
	{
		if(PlayerInfo[playerid][pLevel] == 1)
		{
			SetPlayerHealth(playerid, 100);
			PlayerInfo[playerid][pHP] = 100;
		}
		else
		{
			SendClientMessage(playerid, COLOR_RED, "Только для новичков! (1 лвл)");
		}
	}
	else if(pickupid == cashs)
	{
		return Pick_JobCash(playerid);
	}
	else if(pickupid == clothes)
	{
		Dialog_Open(playerid, Dialog:Dlg_DressingRoomB, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Раздевалка", "Выберите одежду", "Форма", "Обычная");
	}
	else
	{
		for(new i; i < sizeof buygunzakon; i++)
		{
			if(pickupid == buygunzakon[i])
			{
				return Armoury_Take(playerid, i);
			}
		}
	}

	return 1;
}

// (continued)
// Skin of each faction (index = faction id, 0 = none)
static const g_faction_skin[25] = {0, 59, 286, 287, 70, 223, 120, 57, 171, 250, 280, 59, 102, 108, 111, 106, 250, 114, 173, 287, 250, 280, 70, 30, 184};

enum E_SKINSHOP
{
	ssMenu, // index of skinShopMenu[]
	ssSkin,
	ssPrice,
	ssSound
}

// Booth for men (sex 1) and women (sex 2)
static const g_skinshop[2][E_SKINSHOP] =
{
	{0, 230, 1000, 0},
	{1, 90, 10000, 1185}
};

static Skinshop_Warp(playerid)
{
	new rand = random(sizeof(gInviteSpawns));

	SetPlayerInterior(playerid, 5);
	SetPlayerPos(playerid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]); // Warp the player
	SetPlayerFacingAngle(playerid, gInviteSpawns[rand][3]);
	SetPlayerCameraPos(playerid, gInviteSpawns[rand][0] + 3, gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
	SetPlayerCameraLookAt(playerid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
	TogglePlayerControllable(playerid, false);
	SelectChar[playerid] = 255;
	SelectCharPlace[playerid] = 1;
}

// Always stops the pickup chain, like the old code
static Skinshop_Enter(playerid, sex)
{
	if(PlayerInfo[playerid][pSex] != sex)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Вы ошиблись кабинкой");

		return Y_HOOKS_BREAK_RETURN_1;
	}

	new shop_type = sex - 1;

	if(PlayerInfo[playerid][pMember] == 0)
	{
		OldSkin[playerid] = GetPlayerSkin(playerid);
		ShowMenuForPlayer(skinShopMenu[g_skinshop[shop_type][ssMenu]], playerid);
		SendClientMessage(playerid, COLOR_LIGHTRED, "Используйте клавишу ШИФТ, чтобы выбрать скин");
		SendClientMessage(playerid, COLOR_GRAD1, "Если Вы случайно нажали 'Enter' и меню пропало, нажмите 'Enter' еще раз");
		Skinshop_Warp(playerid);
		ChosenSkin[playerid] = g_skinshop[shop_type][ssSkin];
		PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
		CharPrice[playerid] = g_skinshop[shop_type][ssPrice];
		SetPlayerVirtualWorld(playerid, 2 + random(100));

		if(g_skinshop[shop_type][ssSound] != 0)
		{
			PlayerPlaySound(playerid, g_skinshop[shop_type][ssSound], 0.0, 0.0, 0.0);
		}

		new text[48];

		format(text, sizeof text, "~g~~n~~n~~n~~n~~n~~n~COST: ~y~%i", CharPrice[playerid]);
		GameTextForPlayer(playerid, text, 2000, 3);

		return Y_HOOKS_BREAK_RETURN_1;
	}

	ShowMenuForPlayer(ChoseSkin, playerid);

	new member = PlayerInfo[playerid][pMember];

	if(member < 1 || member >= sizeof g_faction_skin)
	{
		return Y_HOOKS_BREAK_RETURN_1;
	}

	ChosenSkin[playerid] = g_faction_skin[member];
	Skinshop_Warp(playerid);
	SetPlayerVirtualWorld(playerid, 3);
	SelectCharID[playerid] = member;
	PlayerInfo[playerid][pModel] = ChosenSkin[playerid];

	return Y_HOOKS_BREAK_RETURN_1;
}

// Pickup_Shops
hook OnPlayerPickUpDynamicPickup@8(playerid, pickupid)
{
	if(pickupid == skinshop[0] || pickupid == skinshop[2])
	{
		return Skinshop_Enter(playerid, 1);
	}

	return 1;
}


hook OnPlayerPickUpDynamicPickup@9(playerid, pickupid)
{
	if(pickupid == skinshop[1] || pickupid == skinshop[3])
	{
		return Skinshop_Enter(playerid, 2);
	}
	else if(pickupid == marexit)
	{
		Player_Teleport(playerid, 0, 1480.8832, -1769.0471, 18.7958, 0.3133);
		Cp_Clear(playerid);
		PicCP[playerid] = 0;
		CP[playerid] = 0;
	}
	else if(pickupid == marenter[1])
	{
		Player_Teleport(playerid, 0, 1411.3784, -1789.9296, 14.5647, 94.6852);
		Cp_Clear(playerid);
		CP[playerid] = 0;
	}
	else if(pickupid == marenter[2])
	{
		Player_Teleport(playerid, 3, 366.4958, 193.5977, 1008.3828, 91.0948);
		Cp_Set(playerid, 359.8466, 184.7337, 1008.3828, 1.5);
		PicCP[playerid] = 2;
	}
	else if(pickupid == marenter[0])
	{
		Player_Teleport(playerid, 3, 385.9440, 173.6978, 1008.3828, 88.1044);
		Cp_Set(playerid, 359.8466, 184.7337, 1008.3828, 1.5);
		PicCP[playerid] = 2;
	}
	else if(pickupid == bankpic[1]) // the bank exit leads to SF when the player came in from there
	{
		if(ebanksf[playerid] == 1)
		{
			Player_Teleport(playerid, 0, -2169.2756, 251.8620, 35.3314, 267.6245);
			ebanksf[playerid] = 0;

			return Y_HOOKS_BREAK_RETURN_1;
		}

		Player_Teleport(playerid, 0, 1414.14, -1702.78, 13.5395, 209.7472);
	}
	else if(pickupid == banksf)
	{
		ebanksf[playerid] = 1;
		Player_Teleport(playerid, 0, 2307.6462, -15.7474, 26.7496, 281.2246);
	}
	else if(pickupid == gunarm[0])
	{
		if(PlayerInfo[playerid][pMember] != 19)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Вы не солдат Зоны 51!");

			return Y_HOOKS_BREAK_RETURN_1;
		}

		if(PlayerInfo[playerid][pArea51GunTime] > 0)
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Вы недавно брали оружие, подождите до 30 секунд");

			return Y_HOOKS_BREAK_RETURN_1;
		}

		if(armmatbi <= 0)
		{
			SendClientMessage(playerid, COLOR_GRAD1, "На складе нет оружия!");

			return Y_HOOKS_BREAK_RETURN_1;
		}

		GiveRichGun(playerid, 24, 100);
		GiveRichGun(playerid, 31, 200);
		SetPlayerArmour(playerid, 100);
		SetPlayerHealth(playerid, 100);
		PlayerInfo[playerid][pHP] = 100;
		armmatbi -= 100;
		PlayerInfo[playerid][pArea51GunTime] = 60;
		SendClientMessage(playerid, COLOR_ISPOLZUY, "Вам выдано: Deagle (100),M4 (200), Бронежилет, Сухой паёк");
	}

	return 1;
}

// (continued)
hook OnPlayerPickUpDynamicPickup@10(playerid, pickupid)
{
	if(pickupid == gunarm[1])
	{
		if(PlayerInfo[playerid][pLeader] == 3 || PlayerInfo[playerid][pMember] == 3)
		{
			if(PlayerInfo[playerid][pAirGunTime] > 0)
			{
				SendClientMessage(playerid,COLOR_GRAD1,"Вы недавно брали оружие, подождите до 30 секунд");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			if(armmatsf <= 0)
			{
				SendClientMessage(playerid,COLOR_GRAD1,"На складе нет оружия!");
				return Y_HOOKS_BREAK_RETURN_1;
			}
			GiveRichGun(playerid, 24, 100);
			GiveRichGun(playerid, 31, 200);
			SetPlayerArmour(playerid, 100);
			SetPlayerHealth(playerid,100);
			PlayerInfo[playerid][pHP] =100;
			armmatsf -= 100;
			PlayerInfo[playerid][pAirGunTime] = 60;
			SendClientMessage(playerid, COLOR_ISPOLZUY,"Вам выдано: Deagle (100),M4 (200), Бронежилет, Сухой паёк");//Любимый цвет
		}
		else
		{
			SendClientMessage(playerid, COLOR_WHITE,"Вы не солдат Армии SF!");
		}
	}

	return 1;
}

// Pickup_Zones
hook OnPlayerPickUpDynamicPickup@11(playerid, pickupid)
{
	if(pickupid == zonaa) //
	{
		if(PlayerInfo[playerid][pMember] == 19 || jailKeys[playerid] == 1)
		{
			Player_Teleport(playerid, 0, 279.4233, 1835.0087, 17.6481, 17.2727);
		}
		else
		{
			SendClientMessage(playerid, COLOR_WHITE,"У вас нет ключа!");
		}
	}
	else if(pickupid == zona) //
	{
		if( PlayerInfo[playerid][pMember] == 19 || jailKeys[playerid] == 1)
		{
			Player_Teleport(playerid, 0, 291.8297, 1836.4666, 17.6406, 346.3333);
		}
		else
		{
			SendClientMessage(playerid, COLOR_WHITE,"У вас нет ключа!");
		}
	}
	else if(pickupid == plen[0]) //
	{
		Player_Teleport(playerid, 6, 308.0302, -159.7244, 999.5938, 258.2231);
	}
	else if(pickupid == plen[1]) //
	{
		Player_Teleport(playerid, 6, 303.6572, -159.7246, 999.5938, 88.7500);
	}

	return 1;
}

// Pickup_Materials
hook OnPlayerPickUpDynamicPickup@12(playerid, pickupid)
{
	new string[100];

	new newcar = GetPlayerVehicleID(playerid);
	new nearveh = GetNearestVehicle(playerid);

	// GetNearestVehicle() returns -1 when there is no vehicle around; only the material vans have a loading pickup
	if(nearveh >= mater[0] && nearveh - mater[0] < sizeof(mater) && pickupid == avtopick[nearveh])
	{
		if(!IsPlayerAttachedObjectSlotUsed(playerid,1))
		{
			SendClientMessage(playerid, COLOR_GRAD1, "У вас нет мешка!");
			return Y_HOOKS_BREAK_RETURN_1;
		}
		if(!IsPlayerInAnyVehicle(playerid))
		{
			JobAmmount[playerid] ++;
			SendClientMessage(playerid, COLOR_GREEN, "Перенесено мешков: {ffffff}%i",JobAmmount[playerid]);
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,FORCE_SYNC:1);
			JobCP[playerid] = 1;
			Mater[nearveh-mater[0]][zLoad] +=500;
			usemats[playerid] = 1;
			GameTextForPlayer(playerid, "~b~+500", 5000, 1);
			format(string, sizeof(string), "%i/5000",Mater[nearveh-mater[0]][zLoad]);
			Update3DTextLabelText(JobText1[nearveh], COLOR_YELLOW, string);
			ClearAnimations(playerid, FORCE_SYNC:1);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,0,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			GruzCP[playerid] = 1;
		}
		if(Mater[nearveh-mater[0]][zLoad] > 4500)
		{
			SendClientMessage(playerid, COLOR_RED, "Фургон заполнен, садитесь в него!");
			GruzCP[playerid] = 0;
			startjob[newcar] = 0;
			usemats[playerid] = 0;
			Pickup_Free(avtopick[newcar]);
			Label_Free(JobText1[newcar]);
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:0);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			return Y_HOOKS_BREAK_RETURN_1;
		}
	}

	return 1;
}
