// dialogs: car_shop
#if defined _RLS_DLG_CAR_SHOP_INC
	#endinput
#endif
#define _RLS_DLG_CAR_SHOP_INC

DialogResponse:Dlg_CarShopD(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		PlayerKarting[playerid] =0;
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,561.7980,-1287.7772,17.2482);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_CarShopE(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1955.7234,297.8658,35.4688);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_CarShopF(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1641.4141,1203.1854,7.2452);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 1;
	}
	else
	{
		return 1;
	}

}

enum E_CARSHOP
{
	csShop, // 0 = A, 1 = B, 2 = C
	csModel,
	csPrice,
	csText[56]
}

static const g_carshop[][E_CARSHOP] =
{
	{0, 400, 130000, "Ваш новый автомобиль - LANDSTALKER"},
	{0, 404, 320000, "Ваш новый автомобиль - PERENNIAL"},
	{0, 436, 100000, "Ваш новый автомобиль - PREVION"},
	{0, 439, 150000, "Ваш новый автомобиль - STALLION"},
	{0, 458, 120000, "Ваш новый автомобиль - SOLAIR"},
	{0, 466, 110000, "Ваш новый автомобиль - GLENDALE"},
	{0, 475, 190000, "Ваш новый автомобиль - SABRE"},
	{0, 478, 100000, "Ваш новый автомобиль - WALTON"},
	{0, 479, 110000, "Ваш новый автомобиль - REGINA"},
	{0, 492, 140000, "Ваш новый автомобиль - GREENWOOD"},
	{0, 516, 140000, "Ваш новый автомобиль - NEBULA"},
	{0, 517, 150000, "Ваш новый автомобиль - MAJESTIC"},
	{0, 518, 170000, "Ваш новый автомобиль - BUCCANEER"},
	{0, 526, 110000, "Ваш новый автомобиль - FORTUNE"},
	{0, 527, 100000, "Ваш новый автомобиль - CADRONA"},
	{0, 542, 120000, "Ваш новый автомобиль - CLOVER"},
	{0, 543, 100000, "Ваш новый автомобиль - SADLER"},
	{0, 546, 140000, "Ваш новый автомобиль - INTRUDER"},
	{0, 547, 110000, "Ваш новый автомобиль - PRIMO"},
	{0, 549, 120000, "Ваш новый автомобиль - TAMPA"},
	{0, 567, 200000, "Ваш новый автомобиль - SAVANNA"},
	{1, 419, 300000, "Ваш новый автомобиль - ESPERANTO"},
	{1, 421, 300000, "Ваш новый автомобиль - WASHINGTON"},
	{1, 445, 310000, "Ваш новый автомобиль - ADMIRAL"},
	{1, 489, 380000, "Ваш новый автомобиль - RANCHER"},
	{1, 491, 300000, "Ваш новый автомобиль - VIRGO"},
	{1, 533, 320000, "Ваш новый автомобиль - FELTZER"},
	{1, 534, 360000, "Ваш новый автомобиль - REMINGTON"},
	{1, 554, 440000, "Ваш новый автомобиль - YOSEMITE"},
	{1, 555, 500000, "Ваш новый автомобиль - WINDSOR"},
	{1, 561, 490000, "Ваш новый автомобиль - STRATUM"},
	{1, 579, 445000, "Ваш новый автомобиль - HUNTLEY"},
	{1, 580, 400000, "Ваш новый автомобиль - STAFFORD"},
	{1, 589, 370000, "Ваш новый автомобиль - CLUB"},
	{1, 603, 350000, "Ваш новый автомобиль - PHOENIX"},
	{1, 418, 300000, "Ваш новый автомобиль - MOONBEAM"},
	{1, 461, 400000, "Ваш новый мотоцикл - PCJ-600"},
	{1, 581, 450000, "Ваш новый мотоцикл - BF-400"},
	{1, 586, 400000, "Ваш новый байк - WAYFARER"},
	{1, 401, 340000, "Ваш новый автомобиль - BRAVURA"},
	{1, 405, 400000, "Ваш новый автомобиль - SENTINEL"},
	{1, 412, 390000, "Ваш новый автомобиль - VOODOO"},
	{1, 422, 310000, "Ваш новый автомобиль - BOBCAT"},
	{1, 426, 420000, "Ваш новый автомобиль - PREMIER"},
	{1, 467, 390000, "Ваш новый автомобиль - OCEANIC"},
	{1, 474, 370000, "Ваш новый автомобиль - HERMES"},
	{1, 496, 480000, "Ваш новый автомобиль - BLISTA COMPACT"},
	{1, 507, 450000, "Ваш новый автомобиль - ELEGANT"},
	{1, 529, 440000, "Ваш новый автомобиль - WILLARD"},
	{1, 536, 400000, "Ваш новый автомобиль - BLADE"},
	{1, 540, 330000, "Ваш новый автомобиль - VINCENT"},
	{1, 550, 480000, "Ваш новый автомобиль - SUNRISE"},
	{1, 551, 480000, "Ваш новый автомобиль - MERIT"},
	{1, 566, 340000, "Ваш новый автомобиль - TAHOMA"},
	{1, 575, 460000, "Ваш новый автомобиль - BROADWAY"},
	{1, 576, 350000, "Ваш новый автомобиль - TORNADO"},
	{1, 585, 360000, "Ваш новый автомобиль - EMPEROR"},
	{1, 600, 420000, "Ваш новый автомобиль - PICADOR"},
	{2, 402, 3200000, "Ваш новый автомобиль - BUFFALO"},
	{2, 411, 3900000, "Ваш новый автомобиль - INFERNUS"},
	{2, 415, 3700000, "Ваш новый автомобиль - CHEETAH"},
	{2, 429, 3600000, "Ваш новый автомобиль - BANSHEE"},
	{2, 451, 4000000, "Ваш новый автомобиль - TURISMO"},
	{2, 506, 3400000, "Ваш новый автомобиль - SUPER GT"},
	{2, 541, 4000000, "Ваш новый автомобиль - BULLET"},
	{2, 522, 3100000, "Ваш новый мотоцикл - NRG-500"},
	{2, 434, 3200000, "Ваш новый автомобиль - HOTKNIFE"},
	{2, 477, 1900000, "Ваш новый автомобиль - ZR-350"},
	{2, 480, 2000000, "Ваш новый автомобиль - COMET"},
	{2, 535, 1600000, "Ваш новый автомобиль - SLAMVAN"},
	{2, 545, 1550000, "Ваш новый автомобиль - HUSTLER"},
	{2, 558, 1700000, "Ваш новый автомобиль - URANUS"},
	{2, 559, 1800000, "Ваш новый автомобиль - JESTER"},
	{2, 560, 1850000, "Ваш новый автомобиль - SULTAN"},
	{2, 562, 1800000, "Ваш новый автомобиль - ELEGY"},
	{2, 565, 1750000, "Ваш новый автомобиль - FLASH"},
	{2, 587, 1750000, "Ваш новый автомобиль - EUROS"},
	{2, 602, 1600000, "Ваш новый автомобиль - ALPHA"},
	{2, 521, 1500000, "Ваш новый мотоцикл - FCR-900"},
	{2, 463, 1600000, "Ваш новый байк - FREEWAY"},
	{2, 468, 1500000, "Ваш новый мотоцикл - SANCHEZ"}
};

// Takes the price of the house vehicle bought in showroom `shop`; false = not enough money (the player was told).
// A model that is not in the table is refused.
static CarShop_Charge(playerid, showroom, model)
{
	for(new i = 0; i < sizeof g_carshop; i++)
	{
		if(g_carshop[i][csShop] != showroom || g_carshop[i][csModel] != model)
		{
			continue;
		}

		if(PlayerInfo[playerid][pCash] < g_carshop[i][csPrice])
		{
			SendClientMessage(playerid, COLOR_WHITE, "У вас недостаточно денег!");

			return false;
		}

		SendClientMessage(playerid, COLOR_WHITE, "%s", g_carshop[i][csText]);
		Cash_Add(playerid, -g_carshop[i][csPrice]);

		return true;
	}

	SendClientMessage(playerid, COLOR_WHITE, "Эта модель недоступна для покупки!");

	return false;
}


DialogResponse:Dlg_CarShopA(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new house = PlayerInfo[playerid][pHouseKey];

		if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
		new kaka = GetPlayerVehicleID(playerid);
		new caren = GetVehicleModel(kaka);

		if(!CarShop_Charge(playerid, 0, caren))
		{
			return 1;
		}
		HouseInfo[house][hVehicleColor1] = scolor[playerid];
		HouseInfo[house][hVehicleColor2] = scolor1[playerid];
		PlayerInfo[playerid][pCarModel] = caren;
		PlayerInfo[playerid][pEngineHealth] = 100;
		OnPropUpdate();
		DestroyVehicle(kaka);
		SetPlayerPos(playerid,561.7980,-1287.7772,17.2482);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		OnPropUpdate();
		SetPlayerVirtualWorld(playerid,0);
	}
	else
	{
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,561.7980,-1287.7772,17.2482);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 0;
	}


	return 1;
}


DialogResponse:Dlg_CarShopB(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new house = PlayerInfo[playerid][pHouseKey];

		if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
		new kaka = GetPlayerVehicleID(playerid);
		new caren = GetVehicleModel(kaka);

		if(!CarShop_Charge(playerid, 1, caren))
		{
			return 1;
		}
		HouseInfo[house][hVehicleColor1] = scolor[playerid];
		HouseInfo[house][hVehicleColor2] = scolor1[playerid];
		PlayerInfo[playerid][pCarModel] = caren;
		PlayerInfo[playerid][pEngineHealth] = 100;
		OnPropUpdate();
		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1955.7234,297.8658,35.4688);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
	}
	else
	{
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1955.7234,297.8658,35.4688);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 0;
	}


	return 1;
}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_CarShopC(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new house = PlayerInfo[playerid][pHouseKey];

		if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
		new kaka = GetPlayerVehicleID(playerid);
		new caren = GetVehicleModel(kaka);

		if(!CarShop_Charge(playerid, 2, caren))
		{
			return 1;
		}
		HouseInfo[house][hVehicleColor1] = scolor[playerid];
		HouseInfo[house][hVehicleColor2] = scolor1[playerid];
		PlayerInfo[playerid][pCarModel] = caren;
		PlayerInfo[playerid][pEngineHealth] = 100;
		PlayerInfo[playerid][pFuelCar] = 50;
		OnPropUpdate();
		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1641.4141,1203.1854,7.2452);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
	}
	else
	{
		new kaka = GetPlayerVehicleID(playerid);

		DestroyVehicle(kaka);
		SetPlayerPos(playerid,-1641.4141,1203.1854,7.2452);
		SetCameraBehindPlayer(playerid);
		TogglePlayerControllable(playerid, true);
		SetPlayerVirtualWorld(playerid,0);
		return 0;
	}


	return 1;
}


DialogResponse:Dlg_CarSaleC(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		world2[playerid] = random(123);
		new mashina;

		mashina = CreateVehicle(541,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina, world2[playerid]);
		SetPlayerVirtualWorld(playerid,world2[playerid]);
		GameTextForPlayer(playerid, "~n~~n~~n~~n~~n~~n~~g~BULLET\n~y~COST : 4000000", 5000, 3);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_CarSaleB(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		world1[playerid] = random(123);
		new mashina;

		mashina = CreateVehicle(419,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina, world1[playerid]);
		SetPlayerVirtualWorld(playerid,world1[playerid]);
		GameTextForPlayer(playerid, "~n~~n~~n~~n~~n~~n~~g~ESPERANTO\n~y~COST : 300000", 5000, 3);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_CarSaleA(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		world[playerid] = random(123);
		new mashina;

		mashina = CreateVehicle(400,-1655.9785,1209.4010,20.9879,227.2012,1,1, 120);
		PutPlayerInVehicle(playerid, mashina, 0);
		TogglePlayerControllable(playerid, false);
		SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
		SetPlayerCameraLookAt(playerid, -1655.9785,1209.4010,20.9879);
		SetVehicleVirtualWorld(mashina, world[playerid]);
		SetPlayerVirtualWorld(playerid,world[playerid]);
		GameTextForPlayer(playerid, "~n~~n~~n~~n~~n~~n~~g~LANDSTALKER\n~y~COST : 130000", 5000, 3);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_CarRent(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(PlayerInfo[playerid][pCash] < 2000)
		{
			SendClientMessage(playerid, COLOR_RED, "Недостаточно денег");
			RemovePlayerFromVehicleRich(playerid);
			TogglePlayerControllable(playerid, true);
			return 1;
		}
		Cash_Add(playerid, -(2000));
		arenda[playerid] = 1;
		TogglePlayerControllable(playerid, true);
		SendClientMessage(playerid, COLOR_GREEN, "Вы арендовали транспорт");
		return 1;
	}
	else
	{
		RemovePlayerFromVehicleRich(playerid);
		TogglePlayerControllable(playerid, true);
		return 1;
	}

}


DialogResponse:Dlg_BusFare(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{

		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_BusFare, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Проезд", "Введите цену за проезд:","Принять", "Отмена");
		new moneys;

		moneys = strval(inputtext);

		if(moneys < 1 || moneys > 1000) return	Dialog_Open(playerid, Dialog:Dlg_BusFare, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Проезд", "Проезд должен быть не меньше 1вирта,\nи не больше 1000 вирт \n\nВведите цену за проезд:", "Принять", "Отмена");

		//
		AutoBusMoney[playerid] = moneys;
		TransportCost[playerid] = moneys;
		AutoBusCheck[playerid] = 0;
		//

		if(AutoBusJob[playerid] == 1)
		{
			format(
				string,
				sizeof(string),
				"Водитель автобуса %s начал маршрут ВнутриГородской LS. Проезд: $%i",
				PlayerInfo[playerid][pName],
				TransportCost[playerid]
			);
			ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
			format(string, sizeof(string), "<< ВнутриГородской LS >>\nЦена за проезд: %i",TransportCost[playerid]);
			Label_Free(taxiFareLabel3d[playerid]); taxiFareLabel3d[playerid] = Create3DTextLabel( string, COLOR_GREEN, 9999.0, 9999.0, 9999.0, 50.0, 0, true );
			Attach3DTextLabelToVehicle( taxiFareLabel3d[playerid], GetPlayerVehicleID(playerid), 0.0, 0.0, 2.25 );
			pAutoBusLS[playerid] = CHECKPOINT_1;
			Cp_SetRace(playerid,CP_TYPE:0,1238.5247,-1832.1951,13.5304,1214.3824,-1842.2007,13.5149,5.0);
			format(string, sizeof(string), "cost: $%i",AutoBusCheck[playerid] * (32 + random(2)));
			GameTextForPlayer(playerid, string, 5000, 4);
			return 1;
		}
		if(AutoBusJob[playerid] == 2)
		{
			format(
				string,
				sizeof(string),
				"Водитель автобуса %s начал маршрут Автошкола СФ. Проезд: $%i",
				PlayerInfo[playerid][pName],
				TransportCost[playerid]
			);
			ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);

			format(string,sizeof(string),"<< Маршрут: АвтоВокзал - ФортКарсон >>\nСтоимость проезда: %i вирт",TransportCost[playerid]);
			Label_Free(taxiFareLabel3d[playerid]); taxiFareLabel3d[playerid] = Create3DTextLabel( string, COLOR_GREEN, 9999.0, 9999.0, 9999.0, 50.0, 0, true );
			Attach3DTextLabelToVehicle( taxiFareLabel3d[playerid], GetPlayerVehicleID(playerid), 0.0, 0.0, 2.25 );

			format(string, sizeof(string), "cost: $%i",AutoBusCheck[playerid] * (32 + random(2)));
			GameTextForPlayer(playerid, string, 5000, 4);
			return 1;
		}
		else
			if(AutoBusJob[playerid] == 3)
		{
			format(
				string,
				sizeof(string),
				"Водитель автобуса %s начал маршрут Автошкола СФ. Проезд: $%i",
				PlayerInfo[playerid][pName],
				TransportCost[playerid]
			);
			ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);

			format(string,sizeof(string),"<< Маршрут: АвтоВокзал - ФортКарсон >>\nСтоимость проезда: %i вирт",TransportCost[playerid]);
			Label_Free(taxiFareLabel3d[playerid]); taxiFareLabel3d[playerid] = Create3DTextLabel( string, COLOR_GREEN, 9999.0, 9999.0, 9999.0, 50.0, 0, true );
			Attach3DTextLabelToVehicle( taxiFareLabel3d[playerid], GetPlayerVehicleID(playerid), 0.0, 0.0, 2.25 );

			format(string, sizeof(string), "cost: $%i",AutoBusCheck[playerid] * (32 + random(2)));
			GameTextForPlayer(playerid, string, 5000, 4);

			return 1;
		}
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_BusRoutePick(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		//new Veh = GetPlayerVehicleID(playerid);
		if(listitem == 0)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 431)
			{
				SendClientMessage(playerid,COLOR_GREY,"Вам нужен внутригородской автобус!");
				RemovePlayerFromVehicleRich(playerid);
				return 1;
			}

			AutoBusJob[playerid] = 1;
			Dialog_Open(playerid, Dialog:Dlg_BusFare, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Цена проезда", "Введите цену за проезд:","Ок", "Отмена");
			return 1;
		}
		else if(listitem == 1)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) == 431)
			{
				RemovePlayerFromVehicleRich(playerid);
				return  SendClientMessage(playerid,COLOR_GREY,"Вам нужен межгородской автобус!");
			}
			AutoBusJob[playerid] = 2;
			RaceCP[playerid] = 110; BusCP[playerid] = 49;
			Cp_SetRace(playerid,CP_TYPE:1,BusRace[0][0],BusRace[0][1],BusRace[0][2], 0.0,0.0,0.0,8.0);
			Dialog_Open(playerid, Dialog:Dlg_BusFare, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Цена проезда", "Введите цену за проезд:","Ок", "Отмена");

			return 1;
		}

		else if(listitem == 2)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 431)
			{
				SendClientMessage(playerid,COLOR_GREY,"Вам нужен внутригородской автобус!");
				RemovePlayerFromVehicleRich(playerid);
				return 1;
			}

			AutoBusJob[playerid] = 3;
			RaceCP[playerid] = 300; BusCP[playerid] = 29;
			Cp_SetRace(playerid,CP_TYPE:1,BusRaceFort[0][0],BusRaceFort[0][1],BusRaceFort[0][2], 0.0,0.0,0.0,8.0);
			Dialog_Open(playerid, Dialog:Dlg_BusFare, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Цена проезда", "Введите цену за проезд:","Ок", "Отмена");

			return 1;
		}
	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_PlateIssue(playerid, response, listitem, inputtext[])
{
	new target = ChosenPlayer[playerid];

	if(target < 0 || target >= MAX_PLAYERS || !IsPlayerConnected(target))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new bool:own = target == playerid; // /numbercar: a VIP changes the plate of their own car

	if(!response)
	{
		plateConsent[target] = 0;

		return 1;
	}

	Dialog_Sanitize(inputtext);

	new length = strlen(inputtext);

	if(length < 1 || length > 31)
	{
		return Dialog_Open(playerid, Dialog:Dlg_PlateIssue, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Автомобильный номер", "Введите номер автомобиля (не длиннее 31 символа)", "Ок", "Отмена");
	}

	if(own)
	{
		if(PlayerInfo[playerid][pDonateRank] < 1) return 1;
	}
	else
	{
		if(PlayerInfo[playerid][pMember] != 11) return 1;

		if(plateConsent[target] == 0) return SendClientMessage(playerid, COLOR_GREY, "Человек не давал согласия на установку номера!");

		if(!ProxDetectorS(5.0, playerid, target)) return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от вас!");
	}

	if(Cash_Get(target) < 16765) return SendClientMessage(playerid, COLOR_GREY, own ? "У вас нет 16765 вирт" : "У человека нет 16765 вирт");

	if(caridhouse[target] == 0) return SendClientMessage(playerid, COLOR_GRAD1, own ? "У вас нет машины!" : "У человека нет машины!");

	if(PlayerInfo[target][pHouseKey] == NO_HOUSE) return SendClientMessage(playerid, COLOR_GRAD1, own ? "У вас нет дома!" : "У человека нет дома!");

	Acc_SetStr(PlayerInfo[target][pName], "car_number", inputtext); // audit mysql
	SetVehicleNumberPlate(caridhouse[target], inputtext);
	plateConsent[target] = 0;
	Cash_Add(target, -16765);

	if(own)
	{
		SendClientMessage(playerid, 0x6495EDFF, "Вы установили новый автомобильный номер: %s", inputtext);
	}
	else
	{
		SendClientMessage(target, 0x6495EDFF, "Инструктор %s установил вам новый автомобильный номер: %s", PlayerInfo[playerid][pName], inputtext);
		SendClientMessage(playerid, 0x6495EDFF, "Вы установили %s новый автомобильный номер: %s", PlayerInfo[target][pName], inputtext);
		Cash_Add(playerid, 1000);
		OnPlayerUpdateRL(target);
	}

	OnPlayerUpdateRL(playerid);

	return 1;
}


DialogResponse:Dlg_PlateConsent(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		plateConsent[playerid] = 1;
		SendClientMessage(playerid, 0x6495EDFF, "Вы согласились на установку нового номера");
		if(PlayerInfo[playerid][pSex] == 1)
		{
			SetPlayerChatBubble(playerid,"согласен",COLOR_PURPLE,30.0,10000);
		}
		if(PlayerInfo[playerid][pSex] == 2)
		{
			SetPlayerChatBubble(playerid,"согласна",COLOR_PURPLE,30.0,10000);
		}
	}
	else
	{
		plateConsent[playerid] = 0;
		return 1;
	}


	return 1;
}
