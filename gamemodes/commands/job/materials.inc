// commands: job/materials
#if defined _RLS_CMD_JOB_MATERIALS_INC
	#endinput
#endif
#define _RLS_CMD_JOB_MATERIALS_INC

static const g_gang_name[][] = {"Ballas", "Vagos", "Grove", "Aztec", "Rifa"};

stock Gang_StoreName(faction, name[], size)
{
	switch (faction)
	{
		case 12: strcat(name, g_gang_name[0], size);
		case 13: strcat(name, g_gang_name[1], size);
		case 15: strcat(name, g_gang_name[2], size);
		case 17: strcat(name, g_gang_name[3], size);
		case 18: strcat(name, g_gang_name[4], size);
	}

	return 1;
}

cmd:materialsput(playerid, params[])
{
	new
		vehicleid = GetPlayerVehicleID(playerid),
		faction = PlayerInfo[playerid][pMember];

	if (GetVehicleModel(vehicleid) != 482)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в фургоне!");
	}

	new base = Gang_VanBase(faction);

	if (base == -1)
	{
		return 1;
	}

	new slot = vehicleid - base;

	if (slot < 0 || slot >= sizeof(Furi))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Это не фургон вашей банды!");
	}

	new text[64];

	if (PlayerInfo[playerid][pMats] < 250)
	{
		SendClientMessage(playerid, COLOR_GRAD1, "У вас нет материалов");
		format(text, sizeof text, "Материалы в фургоне: %i/5000", Gang_VanContent(faction, slot));

		return SendClientMessage(playerid, TEAM_GROVE_COLOR, "%s", text);
	}

	if (Gang_VanContent(faction, slot) >= 5000)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Фургон заполнен");
	}

	SendClientMessage(playerid, COLOR_WHITE, "Вы положили в фургон 250 матов");
	Gang_VanAdd(faction, slot, 250);
	PlayerInfo[playerid][pMats] -= 250;
	usemats[playerid] = 0;
	RemovePlayerAttachedObject(playerid, 1);
	format(text, sizeof text, "Материалы в фургоне: %i/5000", Gang_VanContent(faction, slot));

	return SendClientMessage(playerid, TEAM_GROVE_COLOR, "%s", text);
}

cmd:putmaterials(playerid, params[])
{
	if (!IsATerra(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не на своей базе");
	}

	new
		faction = PlayerInfo[playerid][pMember],
		store = Gang_Store(faction);

	if (store == -1)
	{
		return 1;
	}

	if (PlayerInfo[playerid][pMats] < 250)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У Вас не достаточно матов!");
	}

	if (store >= 50000)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Склад полон!");
	}

	new
		gang[8],
		text[96];

	Gang_StoreName(faction, gang, sizeof gang);
	Gang_StoreAdd(faction, 250);
	PlayerInfo[playerid][pMats] -= 250;
	
	SendClientMessage(playerid, 0x6495EDFF, "Вы положили на склад банды %s 250 матов", gang);
	format(text, sizeof text, "%s положил на склад банды 250 материалов", PlayerInfo[playerid][pName]);
	SendFamilyMessage(faction, COLOR_YELLOW, text);

	return 1;
}

cmd:getmaterials(playerid, params[])
{
	if (!IsATerra(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не на своей базе");
	}

	new
		faction = PlayerInfo[playerid][pMember],
		store = Gang_Store(faction);

	if (store == -1 || PlayerInfo[playerid][pRank] < 3)
	{
		return 1;
	}

	if (store < 500)
	{
		return SendClientMessage(playerid, COLOR_GREY, "На складе нет материалов");
	}

	if (PlayerInfo[playerid][pMats] > 1000)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя взять больше");
	}

	new
		
		text[96];

	Gang_StoreAdd(faction, -500);
	PlayerInfo[playerid][pMats] += 500;
	SendClientMessage(playerid, 0x6495EDFF, "Вы взяли 500 матов со склада банды");
	
	format(text, sizeof text, "%s взял со склада банды 500 материалов", PlayerInfo[playerid][pName]);
	SendFamilyMessage(faction, COLOR_YELLOW2, text);

	return 1;
}

cmd:materialsget(playerid, params[])
{
	if (!IsAGang(playerid))
	{
		return 1;
	}

	new bool:isSf = bool: PlayerToPoint(10.0, playerid, -1290.9072, 501.4489, 11.1953);

	if (!isSf && !PlayerToPoint(10.0, playerid, 316.8127, -167.5395, 999.5938))
	{
		return 1;
	}

	if ((isSf ? armmatsf : armmatbi) < 250)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Склад армии пуст");
	}

	if (PlayerInfo[playerid][pMats] >= 250)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете взять больше");
	}

	SendClientMessage(playerid, 0x6495EDFF, "Вы взяли 250 материалов со склада армии");
	SendClientMessage(playerid, COLOR_WHITE, "Несите ящик в грузовик, используйте /materialsput, чтобы положить маты в фургон");
	PlayerInfo[playerid][pMats] += 250;
	SetPlayerAttachedObject(playerid, 1, 2358, 1, 0.11, 0.36, 0.0, 0.0, 90.0);
	ApplyAnimation(playerid, "CARRY", "crry_prtial", 4.0, true, false, false, true, 1, FORCE_SYNC:1);
	usemats[playerid] = 1;

	if (isSf)
	{
		armmatsf -= 250;
	}
	else
	{
		armmatbi -= 250;
	}

	return 1;
}

cmd:kickbox(playerid, params[])
{
	if (PlayerInfo[playerid][pKickboxSkill] < 5000)
	{
		return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства слишком низок");
	}

	SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);

	return SendClientMessage(playerid, COLOR_WHITE, "КикБокс стиль");
}

cmd:sloading(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 7 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (!PlayerToPoint(15.0, playerid, 2192.8320, -2262.8274, 13.5469))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не у места загрузки!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (GetVehicleModel(vehicleid) != 499)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине с материалами!");
	}

	TogglePlayerControllable(playerid, false);
	SetVehicleParamsEx(vehicleid, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, vehAlarm, vehDoors, vehBonnet, vehBoot, vehObjective);
	SendClientMessage(playerid, COLOR_WHITE, "- Пожалуйста, подождите...");
	KillTimer(loadtimer[playerid]);
	loadtimer[playerid] = SetTimerEx("StartLoading", 7000, false, "d", playerid);

	return 1;
}

cmd:loadz(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 7 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 499)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине с материалами!");
	}

	SendClientMessage(playerid, COLOR_GREEN, "Отправляйтесь к грузчикам, чтобы загрузить строительные материалы!");
	Cp_Set(playerid, 2188.8257, -2259.2314, 13.4804, 5.0);
	CP[playerid] = 123;

	return 1;
}

cmd:load(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 5 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 440)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине развозки продуктов!");
	}

	SendClientMessage(playerid, COLOR_GREEN, "Езжайте на склад, чтобы загрузиться продуктами!");
	Cp_Set(playerid, -56.7245, -224.1406, 5.4297, 5.0);
	MatsArmyCar[playerid] = 1000;
	PicCP[playerid] = 0;

	return 1;
}

cmd:loadbenz(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 5 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 403)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в бензовозе!");
	}

	SendClientMessage(playerid, COLOR_GREEN, "Загрузите бензин, и цепляйте прицеп!");
	Cp_Set(playerid, -1053.1475, -649.7113, 32.0078, 5.0);
	MatsArmyCar[playerid] = 2525;
	PicCP[playerid] = 0;

	return 1;
}

cmd:en(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (vehicleid == INVALID_VEHICLE_ID || vehicleid == 0 || GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
	{
		return 1;
	}

	new engine, lights, alarm, doors, bonnet, boot, objective;

	GetVehicleParamsEx(vehicleid, engine, lights, alarm, doors, bonnet, boot, objective);

	if (engineStarted[playerid] == 0)
	{
		if (Fuell[vehicleid] <= 0)
		{
			return SendClientMessage(playerid, COLOR_REDD, "Вызовите механика или заправьтесь с канистры!");
		}

		SetVehicleParamsEx(vehicleid, VEHICLE_PARAMS_ON, VEHICLE_PARAMS_ON, alarm, doors, bonnet, boot, objective);
		engineStarted[playerid] = 1;
	}
	else
	{
		SetVehicleParamsEx(vehicleid, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, alarm, doors, bonnet, boot, objective);
		engineStarted[playerid] = 0;
	}

	return 1;
}

// Tells the owner (by stored name) about a delivery, if they are online.
static Delivery_NotifyOwner(const owner[], const what[])
{
	new ownerid = Player_FindByName(owner);

	if (ownerid == INVALID_PLAYER_ID)
	{
		return 0;
	}

	SendClientMessage(ownerid, COLOR_YELLOW2, "Доставка продуктов");
	SendClientMessage(ownerid, COLOR_WHITE, "%s", what);
	SendClientMessage(ownerid, COLOR_YELLOW2, "Расчётка");

	return 1;
}

cmd:sellbenz(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (PlayerInfo[playerid][pJob] != 5 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	new slot = vehicleid - benzovoz[0];

	if (GetVehicleModel(vehicleid) != 403 || slot < 0 || slot >= sizeof(PlayersHaul))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине!");
	}

	if (PlayersHaul[slot][sLoad] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет бензина!");
	}

	for (new i; i < sizeof(SBizzInfo); i++)
	{
		if (!PlayerToPoint(15.0, playerid, SBizzInfo[i][sbEntranceX], SBizzInfo[i][sbEntranceY], SBizzInfo[i][sbEntranceZ]))
		{
			continue;
		}

		SBizzInfo[i][sbProducts] += PlayersHaul[slot][sLoad];
		PlayersHaul[slot][sLoad] = 0;
		SendClientMessage(playerid, COLOR_YELLOW2, "Доставка");
		SendClientMessage(playerid, COLOR_WHITE, "- Бензин успешно доставлен");
		SendClientMessage(playerid, COLOR_YELLOW2, "Доставка");
		Delivery_NotifyOwner(SBizzInfo[i][sbOwner], "- Бензин доставлен");
		OnPropUpdate();

		break;
	}

	return 1;
}

cmd:sellprodz(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (PlayerInfo[playerid][pJob] != 5 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	new slot = vehicleid - comptruck[0];

	if (GetVehicleModel(vehicleid) != 440 || slot < 0 || slot >= sizeof(PlayerHaul))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине!");
	}

	if (PlayerHaul[slot][pLoad] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет продуктов в машине!");
	}

	for (new i; i < sizeof(BizzInfo); i++)
	{
		if (!PlayerToPoint(15.0, playerid, BizzInfo[i][bEntranceX], BizzInfo[i][bEntranceY], BizzInfo[i][bEntranceZ]))
		{
			continue;
		}

		BizzInfo[i][bProducts] += PlayerHaul[slot][pLoad];
		PlayerHaul[slot][pLoad] = 0;
		SendClientMessage(playerid, COLOR_YELLOW2, "Доставка");
		SendClientMessage(playerid, COLOR_WHITE, "- Продукты успешно доставлены");
		SendClientMessage(playerid, COLOR_YELLOW2, "Доставка");
		Delivery_NotifyOwner(BizzInfo[i][bOwner], "- Продукты доставлены");
		OnPropUpdate();

		break;
	}

	return 1;
}
