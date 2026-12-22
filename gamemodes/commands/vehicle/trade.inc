// commands: vehicle/trade
#if defined _RLS_CMD_VEHICLE_TRADE_INC
	#endinput
#endif
#define _RLS_CMD_VEHICLE_TRADE_INC

cmd:changecar(playerid, params[])
{
	if (GetVehicleModel(caridhouse[playerid]) == 462)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У Вас мопед");
	}

	if (PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
	{
		return SendClientMessage(playerid, COLOR_RED, "У вас нет дома");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /changecar [id] [цена]");

	if (price < 1 || price > 1000000000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1, и больше 1000000000!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете продать самому себе машину!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не рядом с вами!");
	}

	new

		string[160];

	
	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s купить вашу машину за %i вирт.", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "%s предлагает вам купить его машину за %i вирт.(( Введите /use car,чтобы совершить сделку )).", PlayerInfo[playerid][pName], price);
	format(string, sizeof string, "%s предложил(а) %s купить его машину", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	CarOffer[targetid] = playerid;
	CarPrice[targetid] = price;

	return 1;
}

static Car_SalePrice(model)
{
	for (new i; i < sizeof g_car_sale; i++)
	{
		if (g_car_sale[i][0] == model)
		{
			return g_car_sale[i][1];
		}
	}

	return 0;
}

cmd:sellcar(playerid, params[])
{
	new
		house = PlayerInfo[playerid][pHouseKey],
		model = PlayerInfo[playerid][pCarModel];

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_RED, "У вас нет дома");
	}

	if (model == 462)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете продать мопед");
	}

	new price = Car_SalePrice(model);

	if (price == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Эту машину нельзя продать");
	}

	Cash_Add(playerid, price);
	CarMods_Reset(playerid);
	PlayerInfo[playerid][pCarWheels] = 0;
	PlayerInfo[playerid][pSpoiler] = 0;
	PlayerInfo[playerid][pCarBumper1] = 0;
	PlayerInfo[playerid][pCarBumper2] = 0;
	PlayerInfo[playerid][pCarPaintjob] = 255;
	PlayerInfo[playerid][pCarNitro] = 0;
	PlayerInfo[playerid][pCarHydraulics] = 0;
	SendClientMessage(playerid, COLOR_WHITE, "Вы продали свой автомобиль!");
	PlayerInfo[playerid][pCarModel] = 462;
	OnPropUpdate();
	DestroyVehicle(caridhouse[playerid]);
	caridhouse[playerid] = CreateVehicle(PlayerInfo[playerid][pCarModel], HouseInfo[house][hCarX], HouseInfo[house][hCarY], HouseInfo[house][hCarZ], HouseInfo[house][hCarAngle], HouseInfo[house][hVehicleColor1], HouseInfo[house][hVehicleColor2], 3600);
	PlayerInfo[playerid][pFuelCar] = 100;
	Fuell[caridhouse[playerid]] = 100;
	OnPlayerUpdateRL(playerid);

	return 1;
}

cmd:numbercar(playerid, params[])
{
	if (!IsPlayerInAnyVehicle(playerid) || PlayerInfo[playerid][pDonateRank] < 1)
	{
		return 1;
	}

	ChosenPlayer[playerid] = playerid; // the player's own car
	Dialog_Open(playerid, Dialog:Dlg_PlateIssue, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Смена номера автомобиля", "Введите новый номер автомобиля\nСтоимость: 16765 вирт", "Готово", "Отмена");

	return 1;
}

// audit cmd-migration: general commands, batch 21 - gun sales, mafia/gang warehouses, reputation

// Weapons a gang may sell with /sellgun
static const g_sellgun_id[] = {24, 25, 29, 23, 30, 31, 33};

static const g_sellgun_name[][] = {"Deagle", "ShotGun", "nSMG", "Sdpistol", "Ak47", "M4A1", "Rifle"};

#assert sizeof g_sellgun_id == sizeof g_sellgun_name

cmd:sellgun(playerid, params[])
{
	if (!IsAGang(playerid))
	{
		return 1;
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

	if (zone == -1 || PlayerInfo[playerid][pMember] != GZInfo[zone][gOwnerFaction])
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не на своей территории!");
	}

	extract params -> new player:targetid, gun, ammo, price; else
	{
		SendClientMessage(playerid, COLOR_WHITE, "Введите: /sellgun [id] [ID оружие] [патроны] [цена]");
		SendClientMessage(playerid, COLOR_GREY, "ID: 24 | 25 | 29 | 23 | 30 | 31 | 33");

		return SendClientMessage(playerid, COLOR_GREY, "Пиши не меньше 5 вирт!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не правильный id");
	}

	new slot = -1;

	for (new i; i < sizeof g_sellgun_id; i++)
	{
		if (g_sellgun_id[i] == gun)
		{
			slot = i;

			break;
		}
	}

	if (slot == -1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "24 | 25 | 29 | 23 | 30 | 31 | 33");
	}

	if (ammo < 1 || ammo > 999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не правильное количество патронов");
	}

	if (price < 5 || price > 1000000)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Введите: /sellgun [id] [ID оружие] [патроны] [цена]");

		return SendClientMessage(playerid, COLOR_GREY, "Пиши не меньше 5 вирт!");
	}

	if (!ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Человек должен быть рядом с вами");
	}

	if (PlayerInfo[playerid][pMats] < 2 * ammo)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У вас недостаточно материалов");
	}

	new text[160];

	gunOfferSeller[targetid] = playerid;
	gunOfferSession[targetid] = g_auth_session[playerid];
	gunOfferWeapon[targetid] = gun;
	gunOfferAmmo[targetid] = ammo;
	gunOfferPrice[targetid] = price;
	format(text, sizeof text, "Вам предложили купить оружие:\n- %s\n- Стоимость %i\n- Патроны %i", g_sellgun_name[slot], price, ammo);
	Dialog_Open(targetid, Dialog:Dlg_GunBuyConfirm, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Покупка оружия", text, "Купить", "Отмена");

	return SendClientMessage(playerid, 0x6495EDFF, "Вы предложили купить оружие!");
}

// Unload a van into a mafia warehouse. Returns true when the position matched one of them.
static bool:Unloading_Mafia(playerid, amount, slot, faction)
{
	new
		text[96],
		bool:done = true;

	if (PlayerToPoint(6.0, playerid, 1454.3406, 758.1638, 11.0234))
	{
		lcnmats += amount;
		Gang_VanAdd(faction, slot, -amount);
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы разгружены! В фургоне: %i/5000 матов", Gang_VanContent(faction, slot));
		format(text, sizeof text, "Склад мафии LCN: %i/50000", lcnmats);
	}
	else if (PlayerToPoint(6.0, playerid, 967.3965, 1684.1112, 8.8516))
	{
		rmmats += amount;
		Gang_VanAdd(faction, slot, -amount);
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы разгружены! В фургоне: %i/5000 матов", Gang_VanContent(faction, slot));
		format(text, sizeof text, "Склад Русской мафии: %i/50000", rmmats);
	}
	else if (PlayerToPoint(6.0, playerid, 1460.3116, 2763.8110, 10.8203))
	{
		yakuzamats += amount;
		Gang_VanAdd(faction, slot, -amount);
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы разгружены! В фургоне: %i/5000 матов", Gang_VanContent(faction, slot));
		format(text, sizeof text, "Склад Якудза: %i/50000", yakuzamats);
	}
	else
	{
		done = false;
	}

	if (done)
	{
		SendClientMessage(playerid, COLOR_WHITE, "%s", text);
	}

	return done;
}

cmd:unloading(playerid, params[])
{
	new
		vehicleid = GetPlayerVehicleID(playerid),
		faction = PlayerInfo[playerid][pMember];

	if (GetVehicleModel(vehicleid) != 482)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в фургоне!");
	}

	new base = Gang_VanBase(faction);

	if (base == -1 || PlayerInfo[playerid][pRank] < 3)
	{
		return 1;
	}

	new slot = vehicleid - base;

	if (slot < 0 || slot >= sizeof(Furi))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Это не фургон вашей банды!");
	}

	new amount = Gang_VanContent(faction, slot);

	if (amount <= 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно материалов, для разгрузки");
	}

	if (Unloading_Mafia(playerid, amount, slot, faction))
	{
		SaveMaterials();

		return 1;
	}

	if (!IsATerra(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не на своей базе");
	}

	if (Gang_Store(faction) > 50000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Склад заполнен");
	}

	Gang_StoreAdd(faction, amount);
	Gang_VanAdd(faction, slot, -amount);
	SendClientMessage(playerid, COLOR_GREEN, "Материалы разгружены");
	SaveMaterials();

	return 1;
}

cmd:setrpr(playerid, params[])
{
	extract params -> new player:targetid, amount; else
	{
		new text[48];

		format(text, sizeof text, "Ваш рейтинг: %i", PlayerInfo[playerid][pRespect]);
		SendClientMessage(playerid, 0x6495EDFF, "%s", text);

		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setrpr [id] [Уважение]");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете голосовать за себя");
	}

	if (amount < -PlayerInfo[targetid][pLevel] || amount > PlayerInfo[targetid][pLevel])
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Лвл игрока ниже указанного вами репутацией");
	}

	if (PlayerInfo[playerid][pRespect] <= -1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете голосовать, ваша репутация слишком мала");
	}

	if (golosov[playerid] >= 5)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы уже голосовали больше 5 раз");
	}

	new
		
		text[96];

	PlayerInfo[targetid][pRespect] += amount;
	golosov[playerid]++;
	
	SendClientMessage(playerid, COLOR_YELLOW2, "Ваш голос за игрока: %i", amount);
	format(text, sizeof text, "Ваш РП рейтинг изменил(а) %s на %i", PlayerInfo[playerid][pName], amount);

	return SendClientMessage(targetid, COLOR_GREEN, "%s", text);
}

cmd:getrpr(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /getrpr [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	new
		
		text[96];

	format(text, sizeof text, "%s | Рейтинг: %i", PlayerInfo[targetid][pName], PlayerInfo[targetid][pRespect]);

	return SendClientMessage(playerid, 0x6495EDFF, "%s", text);
}
