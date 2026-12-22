// commands: vehicle/service
#if defined _RLS_CMD_VEHICLE_SERVICE_INC
	#endinput
#endif
#define _RLS_CMD_VEHICLE_SERVICE_INC

cmd:fillcar(playerid, params[])
{
	if (PlayerInfo[playerid][pFuel] != 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У Вас нет канистры!");
	}

	if (!IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (Fuell[vehicleid] >= 100)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Ваш бак полон!");
	}

	SendClientMessage(playerid, 0x6495EDFF, "Вы заправили Ваш автомобиль 20 литрами бензина");
	Fuell[vehicleid] += 20;
	PlayerInfo[playerid][pFuel] = 0;
	PlayerInfo[playerid][pFuelCar] += 20;

	return 1;
}

cmd:fixcar(playerid, params[])
{
	if (PlayerInfo[playerid][pCash] < 1000)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Не достаточно денег!");
	}

	new house = PlayerInfo[playerid][pHouseKey];

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		return 1;
	}

	new
		vehicleid = GetPlayerVehicleID(playerid),
		plate[32];

	DestroyVehicle(caridhouse[playerid]);
	caridhouse[playerid] = CreateVehicle(PlayerInfo[playerid][pCarModel], HouseInfo[house][hCarX], HouseInfo[house][hCarY], HouseInfo[house][hCarZ], HouseInfo[house][hCarAngle], PlayerInfo[playerid][pCarColor], HouseInfo[house][hVehicleColor2], 5600);
	LockCar(caridhouse[playerid]);
	createdcar = caridhouse[playerid] + 1;
	Fuell[vehicleid] = 50;
	GameTextForPlayer(playerid, "~r~$-1000", 5000, 1);
	Cash_Add(playerid, -(1000));
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	Acc_GetString(playerid, pCarNumber, plate);
	SetVehicleNumberPlate(caridhouse[playerid], plate);
	AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pCarWheels]);
	AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pCarNitro]);
	AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pCarHydraulics]);

	if (PJ(caridhouse[playerid]))
	{
		ChangeVehiclePaintjob(caridhouse[playerid], PlayerInfo[playerid][pCarPaintjob]);
		AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pSpoiler]);
		AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pCarBumper1]);
		AddVehicleComponent(caridhouse[playerid], PlayerInfo[playerid][pCarBumper2]);
	}

	return 1;
}

cmd:unload(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 7 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	for (new h = 0; h < sizeof(HouseInfo); h++)
	{
		if (!PlayerToPoint(10.0, playerid, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ]))
		{
			continue;
		}

		if (GetVehicleModel(vehicleid) != 499)
		{
			return SendClientMessage(playerid, COLOR_GREY, "Вы не в фургоне!");
		}

		new slot = vehicleid - mater[0];

		if (slot < 0 || slot >= sizeof(Mater))
		{
			return SendClientMessage(playerid, COLOR_GREY, "Вы не в фургоне!");
		}

		if (HouseInfo[h][hOwned] == 0)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "У дома нет владельца");
		}

		if (HouseInfo[h][hTakings] <= 1500)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "На счету дома не достаточно денег");
		}

		if (HouseInfo[h][hStyle] == 0)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Владелец дома не заказывал интерьер для дома");
		}

		if (Mater[slot][zLoad] <= 0)
		{
			return SendClientMessage(playerid, COLOR_GREY, "Не достаточно материалов, для разгрузки");
		}

		if (HouseInfo[h][hMats] >= 5000)
		{
			return SendClientMessage(playerid, COLOR_GREY, "Дом уже заполнен материалами");
		}


		SendClientMessage(playerid, COLOR_GREEN, "Строительные материалы успешно выгружены в дом");
		HouseInfo[h][hMats] += Mater[slot][zLoad];
		Mater[slot][zLoad] = 0;
		HouseInfo[h][hTakings] -= 500;
		Cash_Add(playerid, 500);
		SendClientMessage(playerid, 0xFEBC41AA, "Материалы дома: %i", HouseInfo[h][hMats]);

		return 1;
	}

	return 1;
}

cmd:eject(playerid, params[])
{
	if (!IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны быть в машине!");
	}

	if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не водитель!");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /eject [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете выкинуть из машины себя!");
	}

	if (!IsPlayerInVehicle(targetid, GetPlayerVehicleID(playerid)))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не рядом с вами!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы выкинули из машины %s!", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, 0x6495EDFF, "Вас выкинул из машины %s!", PlayerInfo[playerid][pName]);
	RemovePlayerFromVehicleRich(targetid);

	return 1;
}

cmd:repair(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 2)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не механик!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /repair [id] [цена]");

	if (price < 1 || price > 1000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1, и больше 1000!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не на эвакуаторе!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете чинить машину самому себе!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid) || !IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Он не в машине!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s отремонтировать его машину за %i вирт.", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "Механик %s предлагает отремонтировать ваш автомобиль за %i вирт.(Введите /use repair),чтобы совершить починку.", PlayerInfo[playerid][pName], price);
	RepairOffer[targetid] = playerid;
	RepairPrice[targetid] = price;

	return 1;
}

cmd:lock(playerid, params[])
{
	new car = caridhouse[playerid];

	if (car <= 0 || car >= MAX_VEHICLES || car == 299)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет машины!");
	}

	new Float:x, Float:y, Float:z;

	GetVehiclePos(car, x, y, z);

	if (!PlayerToPoint(4.0, playerid, x, y, z))
	{
		return 1;
	}

	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);

	switch (gCarLock[car])
	{
		case 0:
		{
			GameTextForPlayer(playerid, "~r~Locked", 5000, 6);
			LockCar(car);
			SetPlayerChatBubble(playerid, "закрыл(а) автомобиль", COLOR_PURPLE, 30.0, 10000);
			IsLocked[car] = 1;
		}

		case 1:
		{
			GameTextForPlayer(playerid, "~g~Unlocked", 5000, 6);
			SetPlayerChatBubble(playerid, "открыл(а) автомобиль", COLOR_PURPLE, 30.0, 10000);
			gCarLock[car] = 0;
			UnLockCar(car);
			IsLocked[car] = 0;
		}

		default:
		{
			SendClientMessage(playerid, COLOR_RED, "Ошибка!");
		}
	}

	return 1;
}

cmd:refill(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 2)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не механик!");
	}

	if (gcontract[playerid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У Вас не подписан контракт с заправкой!");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /refill [id] [цена]");

	new price = fuelPrice[playerid];

	if (price < 1 || price > 5000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1, и больше 5000!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 525)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не на эвакуаторе!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid) || !IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Он не в машине!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s заправить его машину за %i вирт.", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "Механик %s предлагает заправить вашу машину за %i вирт.(Введите /use refill), чтобы подтвердить заправку.", PlayerInfo[playerid][pName], price);
	RefillOffer[targetid] = playerid;
	RefillPrice[targetid] = price;

	return 1;
}

cmd:get(playerid, params[])
{
	extract params -> new string:item[8]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /get fuel");

	if (strcmp(item, "fuel", true) != 0)
	{
		return 1;
	}

	for (new b; b < sizeof(SBizzInfo); b++)
	{
		if (!PlayerToPoint(10.0, playerid, SBizzInfo[b][sbEntranceX], SBizzInfo[b][sbEntranceY], SBizzInfo[b][sbEntranceZ]))
		{
			continue;
		}

		if (SBizzInfo[b][sbProducts] <= 0)
		{
			SBizzInfo[b][sbProducts] = 0;

			return SendClientMessage(playerid, COLOR_GRAD1, "Заправка не работает!");
		}

		new price = SBizzInfo[b][sbProductPrice] / 2;

		if (PlayerInfo[playerid][pCash] < price)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "У вас не достаточно денег!");
		}

		new text[96];

		SBizzInfo[b][sbTill] += price;
		Cash_Add(playerid, -(price));
		SBizzInfo[b][sbProducts] -= 50;
		PlayerInfo[playerid][pFuel] = 1;
		format(text, sizeof text, "Вы купили 20%% литров бензина канистры за %i вирт", price);

		return SendClientMessage(playerid, 0x6495EDFF, "%s", text);
	}

	return SendClientMessage(playerid, COLOR_GREY, "Вы не на заправке!");
}

cmd:fill(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	for (new b; b < sizeof(SBizzInfo); b++)
	{
		if (!PlayerToPoint(10.0, playerid, SBizzInfo[b][sbEntranceX], SBizzInfo[b][sbEntranceY], SBizzInfo[b][sbEntranceZ]))
		{
			continue;
		}

		if (SBizzInfo[b][sbProducts] <= 0)
		{
			SBizzInfo[b][sbProducts] = 0;

			return SendClientMessage(playerid, COLOR_GRAD1, "Заправка не работает!");
		}

		if (SBizzInfo[b][sbLocked] == 1)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Заправка закрыта!");
		}

		if (vehicleid == 0)
		{
			return SendClientMessage(playerid, COLOR_GRAD2, "Вы не в машине!");
		}

		if (Fuell[vehicleid] >= 100)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Бак заполнен, удачной поездки!");
		}

		if (PlayerInfo[playerid][pCash] < SBizzInfo[b][sbProductPrice])
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Не достаточно денег!");
		}

		SBizzInfo[b][sbTill] += SBizzInfo[b][sbProductPrice];
		Cash_Add(playerid, -(SBizzInfo[b][sbProductPrice]));
		SBizzInfo[b][sbProducts] -= 150;
		Fuell[vehicleid] = 100;

		if (vehicleid == caridhouse[playerid])
		{
			PlayerInfo[playerid][pFuelCar] = 100;
		}

		GameTextForPlayer(playerid, "~w~~n~~n~~n~~n~~n~~n~~n~~n~~n~Please Wait", 2000, 3);

		break;
	}

	return 1;
}
