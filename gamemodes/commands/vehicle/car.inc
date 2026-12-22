// commands: vehicle/car
#if defined _RLS_CMD_VEHICLE_CAR_INC
	#endinput
#endif
#define _RLS_CMD_VEHICLE_CAR_INC

cmd:free(playerid, params[])
{
	if (PlayerInfo[playerid][pMember] != 7 || PlayerInfo[playerid][pRank] != 2)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не адвокат!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /free [id] [цена]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (PlayerInfo[targetid][pJailed] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Человек не в тюрьме!");
	}

	if (price < 100 || price > 50000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Цена не может быть меньше 100 и больше 50000!");
	}




	SendClientMessage(playerid, 0x6495EDFF, "[Адвокат] Вы предложили %s выпустить его за %i вирт", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "[Адвокат] Адвокат %s предлагает Вам свободу за %i вирт", PlayerInfo[playerid][pName], price);
	Dialog_Open(targetid, Dialog:Dlg_LawyerServices,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Адвокатские услуги", "Выберите способ оплаты:", "Наличные", "Банк");

	FreeOffer[targetid] = playerid;
	FreePrice[targetid] = price;
	SposobOffer[targetid] = 0;

	return 1;
}

cmd:take(playerid, params[])
{
	if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете использовать данную команду!");
	}

	new listitems[] = "- Отобрать водительские права\n- Отобрать лицензию на полёты \n- Отобрать лицензию на рыбную ловлю\n- Отобрать лицензию на вождение водного транспорта\n- Отобрать лицензия на оружие\n- Наркотики\n- Оружие\n- Материалы";//
	Dialog_Open(playerid, Dialog:Dlg_TakeLicenses, DIALOG_STYLE:DIALOG_STYLE_LIST, "Отобрать лицензии:", listitems, "Ок", "Отмена");

	return 1;
}

// audit cmd-migration: general commands, batch 15 - /use (accepting offers and calls)
#define USE_NO_OFFER 999

static bool:Use_Valid(id)
{
	return id >= 0 && id < MAX_PLAYERS && IsPlayerConnected(id);
}

static Use_Pay(playerid, payee, amount)
{
	Cash_Add(playerid, -(amount));
	Cash_Add(payee, amount);

	return 1;
}

static Use_Witness(playerid)
{
	new asker = MarryWitnessOffer[playerid];

	if (asker >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не предлагали быть свидетелем!");
	}

	if (!Use_Valid(asker))
	{
		MarryWitnessOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	if (!ProxDetectorS(10.0, playerid, asker))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок, который просил, чтобы вы были свидетелем не рядом с вами !");
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы приняли предложение  %s's быть свидетелем на свадьбе", PlayerInfo[asker][pName]);
	SendClientMessage(asker, 0x6495EDFF, "%s согласился быть вашим свидетелем на свадьбе.", PlayerInfo[playerid][pName]);
	MarryWitness[asker] = playerid;
	MarryWitnessOffer[playerid] = USE_NO_OFFER;

	return 1;
}

static Use_Debt(playerid)
{
	new owner = racketOffer[playerid];

	if (owner >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал крышу");
	}

	if (!Use_Valid(owner))
	{
		racketOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "Игрок, предложивший крышу, вышел");
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы приняли крышу от %s'a ", PlayerInfo[owner][pName]);
	SendClientMessage(owner, 0x6495EDFF, "[ОК] %s согласился", PlayerInfo[playerid][pName]);
	racketOffer[playerid] = USE_NO_OFFER;
	PlayerInfo[playerid][pRacketUsed] = 1;
	PlayerInfo[playerid][pRacketFaction] = racketFaction[playerid];

	return 1;
}

static Use_Marriage(playerid)
{
	new proposer = ProposeOffer[playerid];

	if (proposer >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал!");
	}

	if (!PlayerToPoint(10.0, playerid, -1988.6638, 1117.8837, 54.4726))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не у церкви в Сан-Фиерро!");
	}

	if (!Use_Valid(proposer))
	{
		ProposeOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "Жених/Невеста не рядом с Вам!");
	}

	if (!ProxDetectorS(10.0, playerid, proposer))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Жених/Невеста не рядом с Вам!");
	}

	new witness = MarryWitness[proposer];

	if (witness >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У него/неё нет свидетеля!");
	}

	if (!Use_Valid(witness) || !ProxDetectorS(12.0, proposer, witness))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет рядом свидетелей!");
	}

	if (PlayerInfo[proposer][pCash] < 100000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У жениха/невесты не хватает денег на свадьбу!");
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы приняли предложение от %s's", PlayerInfo[proposer][pName]);
	SendClientMessage(proposer, 0x6495EDFF, "%s приняла Ваш запрос быть Вашей Женой.", PlayerInfo[playerid][pName]);
	Acc_SetStr(PlayerInfo[proposer][pName], "married_to", PlayerInfo[playerid][pName]); // audit mysql
	Acc_SetStr(PlayerInfo[playerid][pName], "married_to", PlayerInfo[proposer][pName]);
	SendClientMessageToAll(COLOR_WHITE, "{FC6DEC}Поздравляем! %s и %s теперь муж и жена!", PlayerInfo[playerid][pName], PlayerInfo[proposer][pName]);
	Cash_Add(proposer, -(100000));
	PlayerInfo[playerid][pMarried] = 1;
	PlayerInfo[proposer][pMarried] = 1;
	ProposedTo[playerid] = USE_NO_OFFER;
	MarryWitness[proposer] = USE_NO_OFFER;
	ProposeOffer[playerid] = USE_NO_OFFER;

	return 1;
}

// Accept a service call (taxi, medic, police, mechanic): tell both sides, optionally mark the caller on the map.
static Use_AcceptCall(playerid, &caller, const toDriver[], const toCaller[], bool:checkpoint)
{
	if (caller >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет Вызовов");
	}

	if (!Use_Valid(caller))
	{
		caller = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "Нет Вызовов");
	}

	SendClientMessage(playerid, 0x6495EDFF, toDriver, PlayerInfo[caller][pName]);
	SendClientMessage(caller, COLOR_GREEN, toCaller, PlayerInfo[playerid][pName]);

	if (checkpoint)
	{
		new Float:x, Float:y, Float:z;

		GetPlayerPos(caller, x, y, z);
		Cp_Set(playerid, x, y, z, 5);
	}

	caller = USE_NO_OFFER;

	return 1;
}

static Use_Taxi(playerid)
{
	if (TransportDuty[playerid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не таксист!");
	}

	if (TaxiCallTime[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы уже приняли вызов!");
	}

	return Use_AcceptCall(playerid, TaxiCall, "Вы приняли вызов от %s.", "Водитель такси %s принял ваш вызов, оставайтесь на месте.", false);
}

static Use_Medic(playerid)
{
	new faction = PlayerInfo[playerid][pLeader] != 0 ? PlayerInfo[playerid][pLeader] : PlayerInfo[playerid][pMember];

	if (faction != 4 && faction != 22 && PlayerInfo[playerid][pMember] != 4 && PlayerInfo[playerid][pMember] != 22)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не медик!");
	}

	if (MedicCallTime[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы уже приняли вызов!");
	}

	return Use_AcceptCall(playerid, MedicCall, "Вы приняли запрос от %s.", "Медик %s принял ваш вызов!", true);
}

static Use_Police(playerid)
{
	if (!IsACop(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не полицейский!");
	}

	if (PoliceCallTime[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы уже приняли вызов!");
	}

	return Use_AcceptCall(playerid, PoliceCall, "Вы приняли вызов от %s", "Патрульный %s принял Ваш вызов!", true);
}

static Use_Mechanic(playerid)
{
	if (PlayerInfo[playerid][pJob] != 2)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не механик!");
	}

	if (MechanicCallTime[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы уже приняли вызов!");
	}

	return Use_AcceptCall(playerid, MechanicCall, "Вы приняли вызов от %s", "Механик %s принял Ваш вызов!", true);
}

static Use_Ticket(playerid)
{
	new officer = TicketOffer[playerid];

	if (officer >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не выписывали штраф!");
	}

	if (!Use_Valid(officer))
	{
		TicketOffer[playerid] = USE_NO_OFFER;
		TicketMoney[playerid] = 0;

		return 1;
	}

	if (!ProxDetectorS(5.0, playerid, officer))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Полицейский не рядом с вами!");
	}

	if (TicketMoney[playerid] < 0 || PlayerInfo[playerid][pCash] < TicketMoney[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас не хватает денег!");
	}

	

	SendClientMessage(playerid, COLOR_BLUE, "Вы оплатили штраф в размере %i вирт офицеру %s.", TicketMoney[playerid], PlayerInfo[officer][pName]);
	SendClientMessage(officer, COLOR_BLUE, "%s оплатил штраф в размере %i вирт.", PlayerInfo[playerid][pName], TicketMoney[playerid]);
	Use_Pay(playerid, officer, TicketMoney[playerid]);
	TicketOffer[playerid] = USE_NO_OFFER;
	TicketMoney[playerid] = 0;

	return 1;
}

static Use_Drugs(playerid)
{
	new dealer = DrugOffer[playerid];

	if (dealer >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал купить наркотики!");
	}

	if (!Use_Valid(dealer))
	{
		DrugOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "Продавец вышел");
	}

	if (PlayerInfo[playerid][pCash] < DrugPrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег!");
	}

	if (PlayerInfo[playerid][pDrugs] >= 7)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У Вас и так достаточно наркотиков!");
	}

	if (DrugGram[playerid] < 1 || PlayerInfo[dealer][pDrugs] < DrugGram[playerid])
	{
		DrugOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "У продавца уже нет столько наркотиков!");
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы купили %i грамм наркотиков за %i вирт у %s.", DrugGram[playerid], DrugPrice[playerid], PlayerInfo[dealer][pName]);
	SendClientMessage(dealer, 0x6495EDFF, "%s купил у вас %i грамм наркотиков за %i вирт", PlayerInfo[playerid][pName], DrugGram[playerid], DrugPrice[playerid]);
	Cash_Add(playerid, -(DrugPrice[playerid]));
	Cash_Add(dealer, DrugPrice[playerid]);
	PlayerInfo[playerid][pDrugs] += DrugGram[playerid];
	PlayerInfo[dealer][pDrugs] -= DrugGram[playerid];
	DrugOffer[playerid] = USE_NO_OFFER;

	return 1;
}

static Use_Car(playerid)
{
	new seller = CarOffer[playerid];

	if (seller >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал купить машину!");
	}

	if (!Use_Valid(seller) || !ProxDetectorS(8.0, playerid, seller))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок слишком далеко от вас!");
	}

	if (PlayerInfo[seller][pHouseKey] == NO_HOUSE || GetVehicleModel(caridhouse[seller]) == 462)
	{
		CarOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "У продавца уже нет машины!");
	}

	if (PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Для покупки машины нужен дом!");
	}

	if (PlayerInfo[playerid][pCash] < CarPrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
	}

	PlayerInfo[playerid][pEngineHealth] = PlayerInfo[seller][pEngineHealth];
	PlayerInfo[playerid][pCarModel] = PlayerInfo[seller][pCarModel];
	PlayerInfo[seller][pCarModel] = 462;
	Use_Pay(playerid, seller, CarPrice[playerid]);
	SendClientMessage(seller, 0x6495EDFF, "Вы продали машину %s за %i вирт!", PlayerInfo[playerid][pName], CarPrice[playerid]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы купили машину у %s за %i вирт!", PlayerInfo[seller][pName], CarPrice[playerid]);
	DestroyVehicle(caridhouse[playerid]);
	DestroyVehicle(caridhouse[seller]);
	OnPropUpdate();
	OnPlayerUpdateRL(playerid);
	CarOffer[playerid] = USE_NO_OFFER;
	CarPrice[playerid] = 0;

	return 1;
}

static Use_House(playerid)
{
	new seller = HouseOffer[playerid];

	if (seller >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал купить дом!");
	}

	if (!Use_Valid(seller) || !ProxDetectorS(8.0, playerid, seller))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок слишком далеко от вас!");
	}

	new house = PlayerInfo[seller][pHouseKey];

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		HouseOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "У продавца уже нет дома!");
	}

	if (PlayerInfo[playerid][pHouseKey] != NO_HOUSE)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас уже есть дом!");
	}

	if (PlayerInfo[playerid][pCash] < HousePrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
	}

	

	PlayerInfo[playerid][pHouseKey] = house;
	PlayerInfo[seller][pHouseKey] = NO_HOUSE;
	Use_Pay(playerid, seller, HousePrice[playerid]);

	new refund = House_RefundTakings(seller, house);

	strmid(HouseInfo[house][hOwner], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
	SendClientMessage(seller, 0x6495EDFF, "Вы продали дом %s за %i вирт!", PlayerInfo[playerid][pName], HousePrice[playerid]);
	SendClientMessage(seller, 0x6495EDFF, "Возвращено с домашнего счёта: %i вирт", refund);
	SendClientMessage(playerid, 0x6495EDFF, "Вы купили дом у %s за %i вирт!", PlayerInfo[seller][pName], HousePrice[playerid]);
	SendClientMessage(playerid, 0x6495EDFF, "На домашнем счету: %i вирт. Не забудьте пополнить его в банке", HouseInfo[house][hTakings]);
	SetPlayerInterior(playerid, HouseInfo[house][hInt]);
	SetPlayerPos(playerid, HouseInfo[house][hExitX], HouseInfo[house][hExitY], HouseInfo[house][hExitZ]);
	PlayerInfo[playerid][pInterior] = HouseInfo[house][hInt];
	PlayerInfo[playerid][pLocation] = house;
	DestroyVehicle(caridhouse[playerid]);
	SetPlayerVirtualWorld(playerid, house + 50);
	BuyHouse();
	OnPropUpdate();
	OnPlayerUpdateRL(playerid);
	OnPlayerUpdateRL(seller);
	HouseOffer[playerid] = USE_NO_OFFER;
	HousePrice[playerid] = 0;

	return 1;
}

// Offered interview: studio 0 = SF, 1 = LS, 2 = LV
static Use_Live(playerid, studio)
{
	new reporter;

	switch (studio)
	{
		case 0: reporter = LiveOffer[playerid];
		case 1: reporter = LiveOfferls[playerid];
		default: reporter = LiveOfferlv[playerid];
	}

	if (reporter >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал дать интервью!");
	}

	if (!Use_Valid(reporter))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Репортёр вышел");
	}

	if (!ProxDetectorS(5.0, playerid, reporter))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы далеко от репортёра!");
	}

	SendClientMessage(reporter, COLOR_WHITE, "Введите: /live чтобы закончить интервью");
	if (Live_Partner(reporter, studio) != INVALID_PLAYER_ID || Live_Partner(playerid, studio) != INVALID_PLAYER_ID)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Эфир уже занят!");
	}

	Live_SetState(playerid, studio, LIVE_ONAIR);
	Live_SetState(reporter, studio, LIVE_ONAIR);
	g_live_partner[playerid][studio] = reporter;
	g_live_partner[reporter][studio] = playerid;

	switch (studio)
	{
		case 0: LiveOffer[playerid] = USE_NO_OFFER;
		case 1: LiveOfferls[playerid] = USE_NO_OFFER;
		default: LiveOfferlv[playerid] = USE_NO_OFFER;
	}

	return 1;
}

static Use_Refill(playerid)
{
	new mechanic = RefillOffer[playerid];

	if (mechanic >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не предлагали заправиться!");
	}

	if (!Use_Valid(mechanic))
	{
		RefillOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < RefillPrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (vehicleid == 0 || GetVehicleModel(vehicleid) == 481 || GetVehicleModel(vehicleid) == 509 || GetVehicleModel(vehicleid) == 510)
	{
		return SendClientMessage(playerid, COLOR_YELLOW, ".: Error: You are not in a vehicle or this vehicle does not need fuel :.");
	}

	if (Fuell[vehicleid] >= 100)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Ваш бак полон");
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Механик %s заправил вашу машину на 100 литров за %i вирт.", PlayerInfo[mechanic][pName], RefillPrice[playerid]);
	SendClientMessage(mechanic, 0x6495EDFF, "Вы заправили машину  %s за %i вирт.", PlayerInfo[playerid][pName], RefillPrice[playerid]);
	Use_Pay(playerid, mechanic, RefillPrice[playerid]);
	Fuell[vehicleid] = 200;
	PlayerInfo[playerid][pFuelCar] = 200;
	OldFuel[playerid] = floatround(Fuell[vehicleid]);
	Refueling[playerid] = 0;
	RefillOffer[playerid] = USE_NO_OFFER;

	return 1;
}

static Use_Zone(playerid)
{
	new seller = ZoneOffer[playerid];

	if (seller >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал территорию!");
	}

	if (!Use_Valid(seller))
	{
		ZoneOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < ZonePrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас недостаточно денег!");
	}

	// only a gang member can take over a zone (a civilian would set its owner to faction 0), and the seller must still speak for the faction that offered it
	if (!IsAGang(playerid) || PlayerInfo[seller][pMember] != sellzone[playerid])
	{
		ZoneOffer[playerid] = USE_NO_OFFER;

		return SendClientMessage(playerid, COLOR_GREY, "Сделка по территории недействительна!");
	}

	new zone = -1;

	for (new i; i < sizeof(GZInfo); i++)
	{
		if (Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]))
		{
			zone = i;

			break;
		}
	}

	if (zone == -1 || GZInfo[zone][gOwnerFaction] != sellzone[playerid])
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Вам не предлагали купить эту территорию");
	}

	GZInfo[zone][gOwnerFaction] = PlayerInfo[playerid][pMember];
	GangZoneStopFlashForAll(GZInfo[zone][gID]);
	GangZoneHideForAll(GZInfo[zone][gID]);
	GangZoneShowForAll(GZInfo[zone][gID], GetGangZoneColor(zone));
	SaveGZ();

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы купили территорию у %s за %i вирт.", PlayerInfo[seller][pName], ZonePrice[playerid]);
	SendClientMessage(seller, 0x6495EDFF, "Вы продали территорию %s за %i вирт.", PlayerInfo[playerid][pName], ZonePrice[playerid]);
	Use_Pay(playerid, seller, ZonePrice[playerid]);
	ZoneOffer[playerid] = USE_NO_OFFER;
	ZonePrice[playerid] = 0;
	sellzone[playerid] = 0;

	return 1;
}

static Use_Hotdog(playerid)
{
	new seller = HotdogOffer[playerid];

	if (seller >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал ХотДог!");
	}

	if (!Use_Valid(seller))
	{
		HotdogOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	if (!ProxDetectorS(8.0, playerid, seller))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Продавец слишком далеко от вас!");
	}

	if (PlayerInfo[playerid][pCash] < HotdogPrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас недостаточно денег!");
	}

	

	SetPlayerHealth(playerid, 100.0);
	PlayerInfo[playerid][pHP] += 10;
	SendClientMessage(playerid, 0x6495EDFF, "Вы купили ХотДог у %s за %i вирт.", PlayerInfo[seller][pName], HotdogPrice[playerid]);
	ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0, FORCE_SYNC:1);
	SetPlayerChatBubble(playerid, "съел(a) ХотДог", COLOR_PURPLE, 30.0, 10000);
	SendClientMessage(seller, 0x6495EDFF, " Вы продали ХотДог %s за %i вирт.", PlayerInfo[playerid][pName], HotdogPrice[playerid]);
	Use_Pay(playerid, seller, HotdogPrice[playerid]);
	HotdogOffer[playerid] = USE_NO_OFFER;
	HotdogPrice[playerid] = 0;

	return 1;
}

// Lawyer offer: SposobOffer 0 = pay with cash, 1 = pay from the bank
static Use_Free(playerid)
{
	new lawyer = FreeOffer[playerid];

	if (lawyer >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам никто не предлагал услуги адвоката!");
	}

	if (!Use_Valid(lawyer))
	{
		FreeOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	new price = FreePrice[playerid];

	switch (SposobOffer[playerid])
	{
		case 0:
		{
			if (PlayerInfo[playerid][pCash] < price)
			{
				return SendClientMessage(playerid, COLOR_GREY, "У вас недостаточно денег!");
			}

			Cash_Add(playerid, -(price));
		}

		case 1:
		{
			if (PlayerInfo[playerid][pBank] < price)
			{
				return SendClientMessage(playerid, COLOR_GREY, "У вас недостаточно денег!");
			}

			PlayerInfo[playerid][pBank] -= price;
		}

		default: return 1;
	}

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы приняли услуги адвоката %s за %i вирт.", PlayerInfo[lawyer][pName], price);
	SendClientMessage(lawyer, 0x6495EDFF, " Вы выпустили %s из тюрьмы за %i вирт.", PlayerInfo[playerid][pName], price);
	Cash_Add(lawyer, price);
	FreeOffer[playerid] = USE_NO_OFFER;
	FreePrice[playerid] = 0;
	SposobOffer[playerid] = 0;
	Player_Teleport(playerid, 0, 1553.4962, -1675.2714, 16.1953, 95.0636); // prison exit
	PlayerInfo[playerid][pJailTime] = 0;
	PlayerInfo[playerid][pJailed] = 0;
	PlayerInfo[playerid][pWantedStars] = 0;
	WantedLevel[playerid] = 0;
	WantedTime[playerid] = 0;
	WantedPoints[playerid] = 0;
	SetPlayerWantedLevel(playerid, 0);
	SetPlayerVirtualWorld(playerid, 0);
	SendClientMessage(playerid, COLOR_ISPOLZUY, "Вы заплатили свой долг обществу, теперь вы свободны!");

	return 1;
}

static Use_Repair(playerid)
{
	new mechanic = RepairOffer[playerid];

	if (mechanic >= USE_NO_OFFER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не предлагали чинить машину!");
	}

	if (!Use_Valid(mechanic))
	{
		RepairOffer[playerid] = USE_NO_OFFER;

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < RepairPrice[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас не хватает денег!");
	}

	if (!IsPlayerInAnyVehicle(playerid))
	{
		return 1;
	}

	

	RepairCar[playerid] = GetPlayerVehicleID(playerid);
	SetVehicleHealth(RepairCar[playerid], 1000.0);
	Vehicle_Repair(RepairCar[playerid]);
	SendClientMessage(playerid, 0x6495EDFF, "Механик %s починил вашу машину за %i вирт", PlayerInfo[mechanic][pName], RepairPrice[playerid]);
	SendClientMessage(mechanic, 0x6495EDFF, "Вы починили автомобиль %s за %i вирт", PlayerInfo[playerid][pName], RepairPrice[playerid]);
	Use_Pay(playerid, mechanic, RepairPrice[playerid]);
	RepairOffer[playerid] = USE_NO_OFFER;
	RepairPrice[playerid] = 0;

	return 1;
}

cmd:use(playerid, params[])
{
	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /use [name]");
	}

	new
		item[16],
		space = strfind(params, " ");

	strmid(item, params, 0, space == -1 ? strlen(params) : space, sizeof item);

	if (!strcmp(item, "witness", true)) return Use_Witness(playerid);
	if (!strcmp(item, "debt", true)) return Use_Debt(playerid);
	if (!strcmp(item, "marriage", true)) return Use_Marriage(playerid);
	if (!strcmp(item, "taxi", true)) return Use_Taxi(playerid);
	if (!strcmp(item, "ticket", true)) return Use_Ticket(playerid);
	if (!strcmp(item, "drugs", true)) return Use_Drugs(playerid);
	if (!strcmp(item, "car", true)) return Use_Car(playerid);
	if (!strcmp(item, "house", true)) return Use_House(playerid);
	if (!strcmp(item, "medic", true)) return Use_Medic(playerid);
	if (!strcmp(item, "police", true)) return Use_Police(playerid);
	if (!strcmp(item, "mechanic", true)) return Use_Mechanic(playerid);
	if (!strcmp(item, "livesf", true)) return Use_Live(playerid, 0);
	if (!strcmp(item, "livels", true)) return Use_Live(playerid, 1);
	if (!strcmp(item, "livelv", true)) return Use_Live(playerid, 2);
	if (!strcmp(item, "refill", true)) return Use_Refill(playerid);
	if (!strcmp(item, "zone", true)) return Use_Zone(playerid);
	if (!strcmp(item, "hotdog", true)) return Use_Hotdog(playerid);
	if (!strcmp(item, "free", true)) return Use_Free(playerid);
	if (!strcmp(item, "repair", true)) return Use_Repair(playerid);

	return 1;
}

// audit cmd-migration: general commands, batch 16 - showroom car rotation
#define SHOWROOM_X 		-1655.9785

#define SHOWROOM_Y 		1209.4010

#define SHOWROOM_Z 		20.9879

#define SHOWROOM_ANGLE 	227.2012

static Showroom_World(playerid, group)
{
	switch (group)
	{
		case 0: return world[playerid];
		case 1: return world1[playerid];
	}

	return world2[playerid];
}

cmd:nextcar(playerid, params[])
{
	if (!IsPlayerInRangeOfPoint(playerid, 30.0, SHOWROOM_X, SHOWROOM_Y, SHOWROOM_Z))
	{
		return 1;
	}

	new
		oldVehicle = GetPlayerVehicleID(playerid),
		model = GetVehicleModel(oldVehicle),
		slot = -1;

	for (new i; i < sizeof g_showroom; i++)
	{
		if (g_showroom[i][0] == model)
		{
			slot = i;

			break;
		}
	}

	if (slot == -1)
	{
		return 1;
	}

	DestroyVehicle(oldVehicle);

	new newVehicle = CreateVehicle(g_showroom[slot][1], SHOWROOM_X, SHOWROOM_Y, SHOWROOM_Z, SHOWROOM_ANGLE, 1, 1, 120);

	SetVehicleVirtualWorld(newVehicle, Showroom_World(playerid, g_showroom[slot][2]));
	PutPlayerInVehicle(playerid, newVehicle, 0);
	SetPlayerCameraPos(playerid, -1650.4935, 1210.3818, 23.1794);
	SetPlayerCameraLookAt(playerid, SHOWROOM_X, SHOWROOM_Y, SHOWROOM_Z);

	new text[64];

	format(text, sizeof text, "~n~~n~~n~~n~~n~~n~~g~%s~n~~y~COST : %i", g_showroom_name[slot], g_showroom[slot][3]);
	GameTextForPlayer(playerid, text, 5000, 3);

	return 1;
}
