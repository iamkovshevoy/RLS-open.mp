// core: entry, register and login
#if defined _RLS_CORE_ENTRY_INC
	#endinput
#endif
#define _RLS_CORE_ENTRY_INC

public OnPlayerRequestClass(playerid, classid)
{
	// audit f4: the class screen is never wanted; a logged-in player (F4) is put straight back into the game
	if(gPlayerLogged[playerid] == 1)
	{
		SpawnPlayer(playerid);

		return 1;
	}

	return Auth_ShowEntry(playerid);
}


// leaves the login screen: spectating off + spawn info makes the server spawn the player (OnPlayerSpawn follows)
stock Player_EnterGame(playerid)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		SetSpawnInfo(playerid, NO_TEAM, PlayerInfo[playerid][pSkin], 1958.3783, 1343.1572, 1100.3746, 269.1425);
		TogglePlayerSpectating(playerid, false);
	}
	else
	{
		SpawnPlayer(playerid);
	}

	return 1;
}


// login / registration screen; also called again when the account lookup finishes (modules/accounts.inc)
public Auth_ShowEntry(playerid)
{
#if defined __DEBUG
	print("Auth_ShowEntry");
#endif
	printf("[auth] entry screen for %i: ready %i, account %i", playerid, _:g_acc_ready[playerid], gPlayerAccount[playerid]); // audit auth trace
	SetPlayerInterior(playerid,0);
	SetPlayerFacingAngle(playerid, 266.9181);
	SetPlayerCameraPos(playerid,-1856.5886,875.8010,198.8736); //Камера вход
	SetPlayerCameraLookAt(playerid,-1856.5886,875.8010,198.8736);
	TogglePlayerControllable(playerid, false);
	if(RegistrationStep[playerid] == 0 && gPlayerLogged[playerid] != 1)
	{
		if(!g_acc_ready[playerid])
		{
			SendClientMessage(playerid, COLOR_NEWS, " Добро пожаловать на Samp Role Play");
			g_acc_wait_dialog[playerid] = true; // audit mysql: Acc_OnLookup repeats this callback
			return 1;
		}
		static bac[500];



		if(gPlayerAccount[playerid] != 0)
		{
			format(
				bac,
				sizeof(bac),
				"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Этот аккаунт зарегистрирован\n\nЛогин: %s\nВведите пароль:\n______________________________________",
				PlayerInfo[playerid][pName]
			);
			Dialog_Open(playerid, Dialog:Dlg_AuthLogin,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Авторизация",bac,"Войти","Отмена");
			return 1;
		}
		else
		{
			gPlayerAccount[playerid] = 0;
			format(
				bac,
				sizeof(bac),
				"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Регистрация нового персонажа\n\nЛогин: %s{FFFFFF}\nВведите пароль:\n______________________________________",
				PlayerInfo[playerid][pName]
			);
			Dialog_Open(playerid, Dialog:Dlg_AuthRegister,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Регистрация",bac,"Готово","Отмена");
			return 1;
		}
	}

	return 1;
}


public OnPlayerRegister(playerid)
{
	if(IsPlayerConnected(playerid) && g_acc_id[playerid] > 0)
	{
		Acc_Save(playerid); // audit mysql: first save of the default state
		PlayerInfo[playerid][pEngineHealth] = 100;
	}

	return 1;
}


public OnPlayerUpdateRL(playerid)
{
#if defined __DEBUG
	print("OnPlayerUpdateRL");
#endif
	if(IsPlayerConnected(playerid))
	{
		if(gPlayerLogged[playerid] == 1)
		{
			Acc_SaveNow(playerid);
		}
	}

	return 1;
}


stock Login_CheckIp(playerid)
{
	new string[256];

	if(PlayerInfo[playerid][pIpCheck] == 1)
	{
		{
			Acc_GetString(playerid, pBoundIp, string); // audit mysql
			static currentip[30];

			GetPlayerIp(playerid, currentip, sizeof(currentip));
			if(strcmp(currentip, string))
			{
				gPlayerLogged[playerid] = 0;
				SetPlayerInterior(playerid,0);
				SetPlayerFacingAngle(playerid, 266.9181);
				SetPlayerCameraPos(playerid,-1856.5886,875.8010,198.8736); //Камера вход
				SetPlayerCameraLookAt(playerid,-1856.5886,875.8010,198.8736);
				TogglePlayerControllable(playerid, false);
				Dialog_Open(
					playerid,
					Dialog:Dlg_NoticeWarning,
					DIALOG_STYLE:DIALOG_STYLE_INPUT,
					"Внимание!",
					"Ваш IP адрес сменился, Введите Ваш ключ безопасности",
					"Ок",
					"Отмена"
				);
				gPlayerLogged[playerid] = 0;
				return 1;
			}
		}
	}

	return -1;
}


stock Login_Bind(playerid)
{
	static playersip[256];

	if(PlayerInfo[playerid][pMarried] == 0)
	{
		PlayerInfo[playerid][pMarriedTo] = 0;
	}
	if(PlayerInfo[playerid][pIpCheck] == 1)
	{
		gPlayerLogged[playerid] = 1;
	}
	if(PlayerInfo[playerid][pIpCheck] == 0)
	{
		GetPlayerIp(playerid,playersip,sizeof(playersip));
		gPlayerLogged[playerid] = 1;
		Acc_SetStr(PlayerInfo[playerid][pName], "bound_ip", playersip); // audit mysql
	}
	ResetPlayerMoney(playerid);
	if(PlayerInfo[playerid][pCash] <= 0)
	{
		PlayerInfo[playerid][pCash] = 0;
	}
	if(PlayerInfo[playerid][pFuelCar] <= 0)
	{
		PlayerInfo[playerid][pFuelCar] = 0;
	}
	if(PlayerInfo[playerid][pCarModel] == 0)
	{
		PlayerInfo[playerid][pCarModel] = 462;
	}
}


stock Login_HouseCar(playerid)
{
	new string[256];

	if(PlayerInfo[playerid][pHouseKey] != NO_HOUSE)
	{
		new house = PlayerInfo[playerid][pHouseKey];
		caridhouse[playerid] = CreateVehicle(PlayerInfo[playerid][pCarModel], HouseInfo[house][hCarX], HouseInfo[house][hCarY], HouseInfo[house][hCarZ], HouseInfo[house][hCarAngle], PlayerInfo[playerid][pCarColor], HouseInfo[house][hVehicleColor2],5600);
		LockCar(caridhouse[playerid]);
		createdcar = caridhouse[playerid];
		Fuell[caridhouse[playerid]] = PlayerInfo[playerid][pFuelCar];
		createdcar++;
		Acc_GetString(playerid, pCarNumber, string); // audit mysql
		SetVehicleNumberPlate(caridhouse[playerid], string);
		AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pCarWheels]);
		AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pCarNitro]);
		AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pCarHydraulics]);
		if(PJ(caridhouse[playerid]))
		{
			ChangeVehiclePaintjob(caridhouse[playerid], PlayerInfo[playerid][pCarPaintjob]);
			AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pSpoiler]);
			AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pCarBumper1]);
			AddVehicleComponent (caridhouse[playerid], PlayerInfo[playerid][pCarBumper2]);
		}
	}
}


stock Login_NewAccount(playerid)
{
	static playersip[256];

	if(PlayerInfo[playerid][pEngineHealth] <= 0)
	{
		PlayerInfo[playerid][pEngineHealth] = 0;
	}
	if(PlayerInfo[playerid][pSkin] == 0)
	{
		PlayerInfo[playerid][pSkin] = 230;
	}
	if(PlayerInfo[playerid][pReg] == 0)
	{
		PlayerInfo[playerid][pLevel] = 1;
		PlayerInfo[playerid][pAdmin] = 0;
		PlayerInfo[playerid][pHealth] = 100.0;
		PlayerInfo[playerid][pHP] =100;
		PlayerInfo[playerid][pInterior] = 0;
		PlayerInfo[playerid][pLocation] = NO_LOCAL;
		PlayerInfo[playerid][pTutorial] = 0;
		new randphone = 1000 + random(8999);
		PlayerInfo[playerid][pPhoneNumber] = randphone;
		PlayerInfo[playerid][pReg] = 1;
		PlayerInfo[playerid][pBank] = 0;
		PlayerInfo[playerid][pCash] = 0;
		PlayerInfo[playerid][pPhoneBalance] = 0;
		PlayerInfo[playerid][pSkin] = 230;
		PlayerInfo[playerid][pMarriedTo] = 0;
		PlayerInfo[playerid][pLawPoints] = 0;
		PlayerInfo[playerid][pHouseCash] = 0;
		PlayerInfo[playerid][pIpCheck] = 0;
		PlayerInfo[playerid][pWantedStars] = 0;
		Cash_GiveVisual(playerid, 0);
		new year, month,day;

		getdate(year, month, day);
		GetPlayerIp(playerid,playersip,sizeof(playersip));
		static strstre[100];

		format(strstre,sizeof(strstre),"%i/%i/%i",day,month,year);
		Acc_SetStr(PlayerInfo[playerid][pName], "reg_date", strstre); // audit mysql
		Acc_SetStr(PlayerInfo[playerid][pName], "reg_ip", playersip);
		ClearMarriage(playerid);
	}
}


stock Login_Welcome(playerid)
{
	static tmp2[256];
	static string2[64];

	if(PlayerInfo[playerid][pLocked] == 1)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "К сожалению, этот аккаунт заблокирован!");
		SendClientMessage(playerid, COLOR_WHITE, "Введите /q, чтобы выйти!");
		DelayKick(playerid);
	}
	if(PlayerInfo[playerid][pLevel] == 1 && PlayerInfo[playerid][pExp] <=2)
	{
		if(PlayerInfo[playerid][pCash] >= 500000 || PlayerInfo[playerid][pBank] >= 500000)
		{
			format(
				string2,
				sizeof(string2),
				"Nick %s | Cahs = %i | Bank =%i\n",
				PlayerInfo[playerid][pName],
				PlayerInfo[playerid][pCash],
				PlayerInfo[playerid][pBank]
			);
			Broadcast_Admin(COLOR_LIGHTRED,string2,6);
			PlayerInfo[playerid][pCash] = 0;
			PlayerInfo[playerid][pBank] = 0;
			Log_Money(string2);
		}
	}
	SetPlayerHealth(playerid, PlayerInfo[playerid][pHP]);
	if(PlayerInfo[playerid][pDonateRank] > 0)
	{
		SendClientMessage(playerid, 0xFEBC41AA,"Здравствуйте VIP игрок!");
		format(tmp2, sizeof(tmp2), "~w~welcome~n~~b~%s", PlayerInfo[playerid][pName]);
		GameTextForPlayer(playerid, tmp2, 5000, 1);
	}
	else
	{
		GameTextForPlayer(playerid, "~w~welcome", 5000, 1);
	}
}


stock Login_Notices(playerid)
{
	static tmp2[256];

	if(PlayerInfo[playerid][pText] == 5)//Донат
	{
		format(tmp2, sizeof(tmp2), "donation applied: %s", PlayerInfo[playerid][pName]);
		Log_Money(tmp2);
		SendClientMessage(playerid, COLOR_NEWS,"Пополнение игрового аккаунта");
		SendClientMessage(playerid, COLOR_WHITE, "- Аккаунт пополнен на сумму: %i вирт", PlayerInfo[playerid][pDonateMoney]);
		PlayerInfo[playerid][pDonateScore] += PlayerInfo[playerid][pDonateMoney];
		SendClientMessage(playerid, COLOR_WHITE, "- Донат счётчик: %i вирт", PlayerInfo[playerid][pDonateScore]);
		if(PlayerInfo[playerid][pDonateScore] >= 1000000)
		{
			SendClientMessage(playerid, COLOR_YELLOW, "- Вы получили статус: {FFA500}BRONZE VIP");
			PlayerInfo[playerid][pDonateRank] = 1;
		}
		if(PlayerInfo[playerid][pDonateScore] >= 10000000)
		{
			SendClientMessage(playerid, COLOR_YELLOW, "- Вы получили статус: {FFA500}GOLD VIP");
			PlayerInfo[playerid][pDonateRank] = 2;
		}
		SendClientMessage(playerid, COLOR_NEWS,"Пополнение игрового аккаунта");
		Cash_Add(playerid, PlayerInfo[playerid][pDonateMoney]);
		PlayerInfo[playerid][pDonateMoney] = 0;
		PlayerInfo[playerid][pText] = 0;
	}
	if(PlayerInfo[playerid][pText] == 4)
	{
		SendClientMessage(playerid, COLOR_RED,"С Вас была снята лидерка организации");
		PlayerInfo[playerid][pText] = 0;
	}
	if(PlayerInfo[playerid][pText] == 3)
	{
		PlayerInfo[playerid][pText] = 0;
		SendClientMessage(playerid, COLOR_NEWS,"Вы получили 100 000 вирт, за приглашённого друга");
		Cash_Add(playerid, 100000);
		PlayerInfo[playerid][pDrugMoney] = 0;
	}
	if(PlayerInfo[playerid][pIpCheck] == 0)
	{
		SendClientMessage(playerid, COLOR_WHITE,"У Вас не включена защита по IP адресу! {FFFF1F} Введите /mm - [7] Безопасность");
		SendClientMessage(playerid, COLOR_WHITE,"Уважаемый игрок! IP привязка обезопасит Ваш аккаунт от взлома!");
	}
	if(PlayerInfo[playerid][pText] == 1)
	{
		SendClientMessage(playerid, COLOR_YELLOW,"Ваш дом был продан государству за неуплату электроэнергии");
		SendClientMessage(playerid, COLOR_WHITE,"Получить деньги за него, Вы можете в банке, в банковском меню");
	}
	if(PlayerInfo[playerid][pText] == 2)
	{
		SendClientMessage(playerid, COLOR_YELLOW,"Ваш бизнес был продан государству за неуплату электроэнергии");
		PlayerInfo[playerid][pText] = 0;
	}
}


public OnPlayerLogin(playerid,password[])
{
	new ret;

	ret = Login_CheckIp(playerid);

	if(ret != -1)
	{
		return ret;
	}
	Login_Bind(playerid);
	Login_HouseCar(playerid);
	Login_NewAccount(playerid);
	Login_Welcome(playerid);
	Login_Notices(playerid);
	if(PlayerInfo[playerid][pAdmin] >= 1)
	{
		TogglePlayerControllable(playerid, false);
		Auth_ShowPinDialog(playerid); // audit bcrypt
	}
	Player_EnterGame(playerid);
	Vehicle_InitLocks(playerid);
	if(gPlayerLogged[playerid] == 0)
	{
		DelayKick(playerid);
	}
	PlayerEx[playerid][pSpawnEx] = true;
	GangZoneShowForPlayer(playerid, Army, COLOR_YELLOW2);
	PEfir[playerid] = 255;
	Pefir[playerid] = 999;
	SetPlayerWeapons(playerid);
	OnPlayerUpdateRL(playerid);

	return 1;
}
