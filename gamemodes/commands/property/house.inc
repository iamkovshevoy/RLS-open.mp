// commands: property/house
#if defined _RLS_CMD_PROPERTY_HOUSE_INC
	#endinput
#endif
#define _RLS_CMD_PROPERTY_HOUSE_INC

cmd:findhouse(playerid, params[])
{
	if(PlayerInfo[playerid][pJob] != 7)
	{
		return 1;
	}

	extract params -> new house; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /findhouse [дом]");

	if(house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неправильный номер дома!");
	}

	Cp_Set(playerid, HouseInfo[house][hEntranceX], HouseInfo[house][hEntranceY], HouseInfo[house][hEntranceZ], 4.0);
	CP[playerid] = 0;

	return SendClientMessage(playerid, COLOR_WHITE, "Метка на карте установлена");
}


cmd:home(playerid, params[])
{
	new house = PlayerInfo[playerid][pHouseKey];

	if(house < 0 || house >= sizeof(HouseInfo))
	{
		return 1;
	}

	Cp_Set(playerid, HouseInfo[house][hEntranceX], HouseInfo[house][hEntranceY], HouseInfo[house][hEntranceZ], 4.0);
	gPlayerCheckpointStatus[playerid] = CHECKPOINT_HOME;

	return SendClientMessage(playerid, COLOR_WHITE, "Ваш дом обозначен на карте красной меткой");
}


cmd:buyint(playerid, params[])
{
	if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не владеете недвижимостью");
	}

	if(!PlayerToPoint(10.0, playerid, -2032.9701, 161.7156, 29.0461))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не у место заказа!");
	}

	return Dialog_Open(playerid, Dialog:Dlg_HouseBuildInterior, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выберите интерьер для вашего дома", "[1] Деревянный\n[2] Мрамор\n[3] Дворец\n[4] Обычный стиль\n[5] Обычное дерево\n[6] Обычный стиль - 2 \n[7] Красное деверо\n[8] Обычный стиль [3]\n[9] Дешёвый стиль", "Ок", "закрыть");
}


cmd:houselist(playerid, params[])
{
	if(PlayerInfo[playerid][pJob] != 7)
	{
		return 1;
	}


	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hStyle] >= 1)
		{
			SendClientMessage(
				playerid,
				COLOR_WHITE,
				"Номер Дома: %i | Владелец: %s |  Интерьер номер: %i | Доставлено: %i",
				h,
				HouseInfo[h][hOwner],
				HouseInfo[h][hStyle],
				HouseInfo[h][hMats]
			);
		}
	}

	return 1;
}

// House owned by the player when they stand within radius of its exit; -1 and a message otherwise.
static House_OwnedNearExit(playerid, Float:radius)
{
	new
				house = PlayerInfo[playerid][pHouseKey];


	if(house < 0 || house >= sizeof(HouseInfo) || strcmp(PlayerInfo[playerid][pName], HouseInfo[house][hOwner], true) != 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "Вы не владелец квартиры!");

		return -1;
	}

	if(!PlayerToPoint(radius, playerid, HouseInfo[house][hExitX], HouseInfo[house][hExitY], HouseInfo[house][hExitZ]))
	{
		SendClientMessage(playerid, COLOR_GREY, "Вы не у себя в квартире!");

		return -1;
	}

	return house;
}

alias:hmenu("hm")
cmd:hmenu(playerid, params[])
{
	new house = House_OwnedNearExit(playerid, 10.0);

	if(house == -1)
	{
		return 1;
	}

	new string[256];

	format(
		string,
		sizeof string,
		"- Открыть / Закрыть квартиру\n- Продать квартиру\n- На счету квартиры: %i вирт\n- Аптечек [%i]\n- Строительных материалов: [%i/5000]\n- Состояние постройки: [%i/3]\n- Закончить постройку",
		HouseInfo[house][hTakings],
		HouseInfo[house][hHealth],
		HouseInfo[house][hMats],
		HouseInfo[house][hCondition]
	);

	return Dialog_Open(playerid, Dialog:Dlg_HouseInfo, DIALOG_STYLE:DIALOG_STYLE_LIST, "Информация о доме", string, "Выбрать", "Отмена");
}


cmd:healme(playerid, params[])
{
	new house = House_OwnedNearExit(playerid, 3.0);

	if(house == -1)
	{
		return 1;
	}

	if(HouseInfo[house][hHealth] == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нет аптечек!");
	}

	SendClientMessage(playerid, COLOR_BLUE, "Использована 1 аптечка!");
	SendClientMessage(playerid, COLOR_WHITE, "Вы были вылечены до 100 процентов");
	HouseInfo[house][hHealth] -= 1;
	SetPlayerHealth(playerid, 100.0);
	PlayerInfo[playerid][pHP] = 100;
	SetPlayerChatBubble(playerid, "использовал(а) аптечку", COLOR_PURPLE, 30.0, 10000);

	return 1;
}


cmd:robhouse(playerid, params[])
{
	if(!IsAGang(playerid) || !IsInAllowed(playerid))
	{
		return 1;
	}

	new inZone;

	for(new i; i < sizeof(GZInfo); i++)
	{
		if(Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]))
		{
			inZone = 1;

			break;
		}
	}

	if(!inZone)
	{
		return 1;
	}

	for(new h; h < sizeof(HouseInfo); h++)
	{
		if(!PlayerToPoint(8.0, playerid, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ]))
		{
			continue;
		}

		if(robhouse[playerid] != 0)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Вы уже грабили дом в этом часу");
		}

		if(HouseInfo[h][hOwned] == 0)
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "У дома нет владельца");
		}

		new

			string[128];

		SendClientMessage(playerid, COLOR_GREEN, "Вы ограбили дом, на сумму 500 вирт!");
		format(string, sizeof string, "Рация: Сообщает: Неизвестный. Преступление: Ограбление. Подозреваемый: %s", PlayerInfo[playerid][pName]);
		SendClientMessage(playerid, 0xFEBC41AA, "%s", string);
		SendCopsMessage(0xFEBC41AA, string);

		WantedPoints[playerid]++;
		PlayerInfo[playerid][pWantedStars] += 1;
		WantedLevel[playerid] += 1;
		SetPlayerWantedLevel(playerid, WantedLevel[playerid]);
		PlayerInfo[playerid][pLawPoints] -= 1;
		PlayerInfo[playerid][pCrimes] += 1;
		Cash_Add(playerid, 500);
		robhouse[playerid] = 1;
		HouseInfo[h][hTakings] -= 500;

		return 1;
	}

	return 1;
}


cmd:changehouse(playerid, params[])
{
	if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У Вас нет дома!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /changehouse [id] [цена]");

	if(price < 90000 || price > 25000000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 90000, и больше 25000000!");
	}

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете продать самому себе дом!");
	}

	if(!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не рядом с вами!");
	}

	new

		string[160];


	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s купить ваш дом за %i вирт.", PlayerInfo[targetid][pName], price);
	SendClientMessage(
		targetid,
		0x6495EDFF,
		"%s предлагает вам купить его дом за %i вирт.(( Введите /use house,чтобы совершить сделку )).",
		PlayerInfo[playerid][pName],
		price
	);
	format(string, sizeof string, "%s предложил(а) обменяться домами с %s.", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	HouseOffer[targetid] = playerid;
	HousePrice[targetid] = price;

	return 1;
}


cmd:exit(playerid, params[])
{
	if(PlayerToPoint(8.0, playerid, 386.2079, 173.5334, 1008.3828))
	{
		Player_Teleport(playerid, 0, 1480.8832, -1769.0471, 18.7958, 0.3133);
	}
	else if(PlayerToPoint(8.0, playerid, 366.6773, 193.4174, 1008.3828))
	{
		Player_Teleport(playerid, 0, 1411.3784, -1789.9296, 14.5647, 94.6852);
	}

	for(new i; i < sizeof(HouseInfo); i++)
	{
		if(PlayerToPoint(3.0, playerid, HouseInfo[i][hExitX], HouseInfo[i][hExitY], HouseInfo[i][hExitZ]) && GetPlayerVirtualWorld(playerid) == i + 50)
		{
			SetPlayerInterior(playerid, 0);
			SetPlayerVirtualWorld(playerid, 0);
			SetPlayerPos(playerid, HouseInfo[i][hEntranceX], HouseInfo[i][hEntranceY], HouseInfo[i][hEntranceZ]);
			PlayerInfo[playerid][pInterior] = 0;
			PlayerInfo[playerid][pLocation] = NO_LOCAL;
		}
	}

	return 1;
}
