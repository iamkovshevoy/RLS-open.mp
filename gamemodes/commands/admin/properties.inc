// commands: admin/properties
#if defined _RLS_CMD_ADMIN_PROPERTIES_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_PROPERTIES_INC

flags:house(CMD_ADMIN_6)
cmd:house(playerid, params[])
{
	extract params -> new housenum; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /house [housenumber]");

	if (housenum < 0 || housenum >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	SetPlayerPos(playerid, HouseInfo[housenum][hEntranceX], HouseInfo[housenum][hEntranceY], HouseInfo[housenum][hEntranceZ]);
	GameTextForPlayer(playerid, "~w~HOUSE", 5000, 1);

	return 1;
}

flags:sethousemats(CMD_ADMIN_6)
cmd:sethousemats(playerid, params[])
{
	extract params -> new house, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sethousemats [квартира] [маты дома]");

	if (!CMD_IN_RANGE(house, HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	HouseInfo[house][hMats] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Маты дома установлены");
	SendAdminActionToAdmins(playerid, "изменил маты дома");

	return 1;
}

flags:setcena(CMD_ADMIN_6)
cmd:setcena(playerid, params[])
{
	extract params -> new house, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setcena [квартира] [цена]");

	if (!CMD_IN_RANGE(house, HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	HouseInfo[house][hValue] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Цена установлена");
	SendAdminActionToAdmins(playerid, "изменил цену дома");

	return 1;
}

flags:setbizcena(CMD_ADMIN_6)
cmd:setbizcena(playerid, params[])
{
	extract params -> new bizz, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setbizcena [биз] [цена]");

	if (!CMD_IN_RANGE(bizz, BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	BizzInfo[bizz][bBuyPrice] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Цена бизнеса установлена");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил цену бизнеса");

	return 1;
}

flags:setsbizcena(CMD_ADMIN_6)
cmd:setsbizcena(playerid, params[])
{
	extract params -> new bizz, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setsbizcena [биз] [цена]");

	if (!CMD_IN_RANGE(bizz, SBizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	new msg[64];

	SBizzInfo[bizz][sbBuyPrice] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Цена бизнеса установлена");
	format(msg, sizeof msg, "Цена: %i\nБизнес продаётся", SBizzInfo[bizz][sbBuyPrice]);
	Update3DTextLabelText(SBizzInfo[bizz][sbLabel], COLOR_YELLOW, msg);
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил цену бизнеса (SBiz)");

	return 1;
}

flags:setbizprod(CMD_ADMIN_6)
cmd:setbizprod(playerid, params[])
{
	extract params -> new bizz, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setbizprod [биз] [прод]");

	if (!CMD_IN_RANGE(bizz, BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	BizzInfo[bizz][bProducts] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Продукты установлены");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил продукты бизнеса");

	return 1;
}

flags:setsbizprod(CMD_ADMIN_6)
cmd:setsbizprod(playerid, params[])
{
	extract params -> new bizz, value; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setsbizprod [биз] [прод]");

	if (!CMD_IN_RANGE(bizz, SBizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	SBizzInfo[bizz][sbProducts] = value;
	SendClientMessage(playerid, COLOR_WHITE, "Продукты установлены");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил продукты бизнеса (SBiz)");

	return 1;
}

flags:setmesto(CMD_ADMIN_6)
cmd:setmesto(playerid, params[])
{
	extract params -> new biz; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setmesto [ мастерскую ]");

	if (!CMD_IN_RANGE(biz, AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	AvtoInfo[biz][abPlaces] = 255;
	SendClientMessage(playerid, COLOR_GREY, "Место = 255");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил место мастерской");

	return 1;
}

flags:setpic(CMD_ADMIN_6)
cmd:setpic(playerid, params[])
{
	extract params -> new biz; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setpic [мастерская]");

	if (!CMD_IN_RANGE(biz, AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	new Float:x, Float:y, Float:z;

	GetPlayerPos(playerid, x, y, z);
	AvtoInfo[biz][abPicX] = x;
	AvtoInfo[biz][abPicY] = y;
	AvtoInfo[biz][abPicZ] = z;
	apic[playerid] = CreateDynamicCP(AvtoInfo[biz][abPicX], AvtoInfo[biz][abPicY], AvtoInfo[biz][abPicZ], 1.5, AvtoInfo[biz][abWorld], AvtoInfo[biz][abInterior], playerid, 10.0);
	SendClientMessage(playerid, COLOR_GREY, "Координаты пикапа установлены");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил координаты пикапа мастерской");

	return 1;
}

flags:setbizbar(CMD_ADMIN_6)
cmd:setbizbar(playerid, params[])
{
	extract params -> new biz; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setbizbar [бизнес]");

	if (!CMD_IN_RANGE(biz, BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер!");
	}

	new Float:x, Float:y, Float:z;

	GetPlayerPos(playerid, x, y, z);
	BizzInfo[biz][bBarX] = x;
	BizzInfo[biz][bBarY] = y;
	BizzInfo[biz][bBarZ] = z;
	SendClientMessage(playerid, COLOR_GREY, "Координаты бара установлены");
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "изменил координаты бара бизнеса");

	return 1;
}

flags:gzcolor(CMD_ADMIN_6)
cmd:gzcolor(playerid, params[])
{
	extract params -> new gang; else return SendClientMessage(playerid, -1, "Введите: /gzcolor [банда]");

	if (!IsInAllowedF(gang))
	{
		return SendClientMessage(playerid, -1, "Введите: /gzcolor [банда]");
	}

	for (new i = 0; i < sizeof(GZInfo); i++)
	{
		if (Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]))
		{
			GZInfo[i][gOwnerFaction] = gang;
			GangZoneStopFlashForAll(GZInfo[i][gID]);
			GangZoneHideForAll(GZInfo[i][gID]);
			GangZoneShowForAll(GZInfo[i][gID], GetGangZoneColor(i));
			SaveGZ();
			SendAdminActionToAdmins(playerid, "изменил владельца гангзоны");

			return 1;
		}
	}

	return 1;
}

flags:biz(CMD_ADMIN_5)
cmd:biz(playerid, params[])
{
	extract params -> new num; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /biz [biznumber]");

	if (!CMD_IN_RANGE(num, BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер бизнеса!");
	}

	SetPlayerInterior(playerid, BizzInfo[num][bInterior]);
	SetPlayerPos(playerid, BizzInfo[num][bExitX], BizzInfo[num][bExitY], BizzInfo[num][bExitZ]);
	PlayerInfo[playerid][pInterior] = BizzInfo[num][bInterior];
	PlayerInfo[playerid][pLocation] = num + 99;
	SetPlayerVirtualWorld(playerid, 0);

	return 1;
}

flags:mast(CMD_ADMIN_5)
cmd:mast(playerid, params[])
{
	extract params -> new num; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /mast [mast]");

	if (!CMD_IN_RANGE(num, AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер мастерской!");
	}

	SetPlayerInterior(playerid, AvtoInfo[num][abInterior]);
	SetPlayerPos(playerid, AvtoInfo[num][abExitX], AvtoInfo[num][abExitY], AvtoInfo[num][abExitZ]);
	SetPlayerVirtualWorld(playerid, AvtoInfo[num][abWorld]);

	return 1;
}

flags:sbiz(CMD_ADMIN_6)
cmd:sbiz(playerid, params[])
{
	extract params -> new num; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /sbiz [biznumber]");

	if (!CMD_IN_RANGE(num, SBizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер бизнеса!");
	}

	SetPlayerPos(playerid, SBizzInfo[num][sbEntranceX], SBizzInfo[num][sbEntranceY], SBizzInfo[num][sbEntranceZ]);

	return 1;
}

flags:asellsbiz(CMD_ADMIN_6)
cmd:asellsbiz(playerid, params[])
{
	extract params -> new sbiz; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /asellsbiz [sbizid]");

	if (!CMD_IN_RANGE(sbiz, SBizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер бизнеса!");
	}

	new msg[96];

	if (SBizzInfo[sbiz][sbOwned])
	{
		Acc_SetInt(SBizzInfo[sbiz][sbOwner], "business_key", NO_BUSINESS); // audit mysql
	}

	SBizzInfo[sbiz][sbLocked] = 1;
	SBizzInfo[sbiz][sbOwned] = 0;
	strmid(SBizzInfo[sbiz][sbOwner], "The State", 0, strlen("The State"), 255);
	SendClientMessage(playerid, COLOR_WHITE, "Sbizz продан");
	format(msg, sizeof msg, "Цена: %i\nБизнес продаётся", SBizzInfo[sbiz][sbBuyPrice]);
	Update3DTextLabelText(SBizzInfo[sbiz][sbLabel], COLOR_YELLOW, msg);
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "продал SBizz государству");

	return 1;
}

flags:asellhouse(CMD_ADMIN_6)
cmd:asellhouse(playerid, params[])
{
	extract params -> new house; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /asellhouse [houseid]");

	if (!CMD_IN_RANGE(house, HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	new
		
		msg[96];

	if (HouseInfo[house][hOwned])
	{
		Acc_SetInt(HouseInfo[house][hOwner], "house_key", NO_HOUSE); // audit mysql
	}

	HouseInfo[house][hHealth] = 0;
	HouseInfo[house][hLock] = 1;
	HouseInfo[house][hOwned] = 0;
	strmid(HouseInfo[house][hOwner], "The State", 0, strlen("The State"), 255);
	SendClientMessage(playerid, COLOR_GREY, "Квартира продана");
	
	format(msg, sizeof msg, " * Admin %s sell house, House ID: %i", PlayerInfo[playerid][pName], house);
	Log_Admin(msg);
	BuyHouse();

	return 1;
}

flags:setmats(CMD_ADMIN_6)
cmd:setmats(playerid, params[])
{
	extract params -> new stat, amount; else
	{
		SendClientMessage(playerid, COLOR_WHITE, "Введите: /setmats [номер] [количество]");
		SendClientMessage(playerid, COLOR_WHITE, "1 - LVA, 2 - SFA, 3 - FBI, 4 - LSPD, 5 - SFPD, 6 - LVPD");
		SendClientMessage(playerid, COLOR_WHITE, "7 - YAKUZA, 8 - LCN, 9 - РМ");

		return 1;
	}

	new msg[64];

	switch (stat)
	{
		case 1:
		{
			armmatbi = amount;
			format(msg, sizeof msg, "Маты LVA изменены на: %i", amount);
		}
		case 2:
		{
			armmatsf = amount;
			format(msg, sizeof msg, "Маты SFA изменены на: %i", amount);
		}
		case 3:
		{
			fbimats = amount;
			format(msg, sizeof msg, "Маты FBI изменены на: %i", amount);
		}
		case 4:
		{
			lspdmatbi = amount;
			format(msg, sizeof msg, "Маты LSPD изменены на: %i", amount);
		}
		case 5:
		{
			sfpdmats = amount;
			format(msg, sizeof msg, "Маты SFPD изменены на: %i", amount);
		}
		case 6:
		{
			lvpdmats = amount;
			format(msg, sizeof msg, "Маты LVPD изменены на: %i", amount);
		}
		case 7:
		{
			yakuzamats = amount;
			format(msg, sizeof msg, "Маты YAKUZA изменены на: %i", amount);
		}
		case 8:
		{
			lcnmats = amount;
			format(msg, sizeof msg, "Маты LCN изменены на: %i", amount);
		}
		case 9:
		{
			rmmats = amount;
			format(msg, sizeof msg, "Маты РМ изменены на: %i", amount);
		}
		default:
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка]");
		}
	}

	SendClientMessage(playerid, COLOR_GRAD1, "%s", msg);
	SaveMaterials();
	SendAdminActionToAdmins(playerid, "изменил количество материалов фракции");

	return 1;
}

cmd:tupdate(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не механик!");
	}

	if (!Workshop_Near(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в мастерской!");
	}

	if (IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя использовать в машине");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /tupdate [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(10.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (tuneOrdered[targetid] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек ничего не заказывал!");
	}

	if (!IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не в машине!");
	}

	new workshop = mechanicJob[playerid];

	if (workshop < 0 || workshop >= sizeof(AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в мастерской!");
	}

	new vehicleid = GetPlayerVehicleID(targetid);

	ApplyAnimation(playerid, "GANGS", "hndshkba", 4.1, false, true, true, true, 1, FORCE_SYNC:1);
	clearanim[playerid] = 7;

	if (carWheels[targetid] > 0)
	{
		PlayerInfo[targetid][pCarWheels] = carWheels[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Колёса установлены!");
	}

	if (carSpoiler[targetid] > 0)
	{
		PlayerInfo[targetid][pSpoiler] = carSpoiler[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Spoiler установлен!");
	}

	if (carBumper1[targetid] > 0)
	{
		PlayerInfo[targetid][pCarBumper1] = carBumper1[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Передний бампер установлен!");
	}

	if (carBumper2[targetid] > 0)
	{
		PlayerInfo[targetid][pCarBumper2] = carBumper2[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Задний бампер установлен!");
	}

	if (carColor[targetid] < 255)
	{
		PlayerInfo[targetid][pCarColor] = carColor[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Цвет установлен!");
	}

	if (carNitro[targetid] > 0)
	{
		PlayerInfo[targetid][pCarNitro] = carNitro[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Нитро установлено!");
	}

	if (carHydraulics[targetid] > 0)
	{
		PlayerInfo[targetid][pCarHydraulics] = carHydraulics[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Гидравлика установлена!");
	}

	if (repairdvig[targetid] > 0)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Данный клиент еще заказывал ремонт двигателя, введите /repairdvig!");
	}

	tune[targetid] = 1;
	carColor[targetid] = 255;
	carSpoiler[targetid] = 0;
	carWheels[targetid] = 0;
	carBumper1[targetid] = 0;
	carBumper2[targetid] = 0;
	carNitro[targetid] = 0;
	carHydraulics[targetid] = 0;
	SetVehicleToRespawn(vehicleid);
	SetVehiclePos(vehicleid, 608.9133, -14.4088, 1000.5442);
	SetVehicleZAngle(vehicleid, 335.0551);
	PutPlayerInVehicle(targetid, vehicleid, 0);
	ChangeVehicleColours(vehicleid, PlayerInfo[targetid][pCarColor], 1);
	SendClientMessage(targetid, COLOR_GREEN, "Тюнинг установлен!");
	SetPlayerFacingAngle(targetid, 182.338348);
	SetPlayerCameraPos(targetid, 607.4187, -9.2344, 1000.9146);
	SetPlayerCameraLookAt(targetid, 608.4196, -14.1343, 1000.5436);
	tuneOrdered[targetid] = 0;

	if (carPaintjob[targetid] < 255)
	{
		PlayerInfo[targetid][pCarPaintjob] = carPaintjob[targetid];
		SendClientMessage(playerid, COLOR_WHITE, "Покраска установлена!");
		ChangeVehiclePaintjob(caridhouse[targetid], carPaintjob[targetid]);
		carPaintjob[targetid] = 255;
	}

	AvtoInfo[workshop][abTill] += 1000;

	if (AvtoInfo[workshop][abTill] < AvtoInfo[workshop][abSalary])
	{
		SendClientMessage(playerid, COLOR_WHITE, "На счету автомастерской нет денег!");
	}
	else
	{
		Cash_Add(playerid, AvtoInfo[workshop][abSalary]);
	}

	OnPropUpdate();
	OnPlayerUpdateRL(targetid);

	return 1;
}

flags:asellbiz(CMD_ADMIN_5)
cmd:asellbiz(playerid, params[])
{
	extract params -> new biz; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /asellbiz [bizid]");

	if (!CMD_IN_RANGE(biz, BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер бизнеса!");
	}

	new
		owner = Player_FindByName(BizzInfo[biz][bOwner]),
		text[96];

	if (owner != INVALID_PLAYER_ID)
	{
		PlayerInfo[owner][pBusinessKey] = NO_BUSINESS;
	}

	Acc_SetInt(BizzInfo[biz][bOwner], "business_key", NO_BUSINESS); // audit mysql
	BizzInfo[biz][bLocked] = 1;
	BizzInfo[biz][bOwned] = 0;
	strmid(BizzInfo[biz][bOwner], "The State", 0, strlen("The State"), 255);
	strmid(BizzInfo[biz][bExtortion], "No-one", 0, strlen("No-one"), 255);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_GRAD1, "Бизнес продан");
	format(text, sizeof text, "Цена: %i\nБизнес продаётся", BizzInfo[biz][bBuyPrice]);
	Update3DTextLabelText(BizzInfo[biz][bLabel], COLOR_YELLOW, text);
	OnPropUpdate();
	
	format(text, sizeof text, " * Admin %s sell house, Bizz ID: %i", PlayerInfo[playerid][pName], biz);
	Log_Admin(text);
	SendAdminActionToAdmins(playerid, "продал бизнес");

	return 1;
}

flags:aselltune(CMD_ADMIN_5)
cmd:aselltune(playerid, params[])
{
	extract params -> new workshop; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /aselltune [тюн]");

	if (!CMD_IN_RANGE(workshop, AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер мастерской!");
	}

	new
		owner = Player_FindByName(AvtoInfo[workshop][abOwner]),
		text[96];

	if (owner != INVALID_PLAYER_ID)
	{
		PlayerInfo[owner][pWorkshopKey] = NO_WORKSHOP;
	}

	Acc_SetInt(AvtoInfo[workshop][abOwner], "workshop_key", NO_WORKSHOP); // audit mysql
	AvtoInfo[workshop][abLocked] = 1;
	AvtoInfo[workshop][abOwned] = 0;
	AvtoInfo[workshop][abVisits] = 0;
	AvtoInfo[workshop][abWorkers] = 0;
	AvtoInfo[workshop][abTill] = 0;
	AvtoInfo[workshop][abRent] = 0;
	strmid(AvtoInfo[workshop][abOwner], "The State", 0, strlen("The State"), 255);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_GRAD1, "Мастерская продана");
	format(text, sizeof text, "Автомастерская: %s\nЦена: %i\nПродаётся", AvtoInfo[workshop][abMessage], AvtoInfo[workshop][abBuyPrice]);
	Update3DTextLabelText(AvtoInfo[workshop][abLabel], COLOR_YELLOW, text);
	OnPropUpdate();
	SendAdminActionToAdmins(playerid, "продал автомастерскую");

	return 1;
}
