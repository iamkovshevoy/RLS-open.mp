// commands: player/licenses
#if defined _RLS_CMD_PLAYER_LICENSES_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_LICENSES_INC

// Builds the licenses dialog text for the owner; `have` is the word used for a present license.
static Licenses_Text(owner, const have[], text[], size)
{
	new
		driver[20], fly[20], boat[20], fish[20], gun[20], business[20];

	strcat(driver, PlayerInfo[owner][pDriverLicense] ? have : "Отсутствует");
	strcat(fly, PlayerInfo[owner][pFlyLicense] ? have : "Отсутствует");
	strcat(boat, PlayerInfo[owner][pBoatLicense] ? have : "Отсутствует");
	strcat(fish, PlayerInfo[owner][pFishLicense] ? have : "Отсутствует");
	strcat(gun, PlayerInfo[owner][pGunLicense] ? have : "Отсутствует");
	strcat(business, PlayerInfo[owner][pBusinessLicense] ? "В наличии" : "Отсутствует");

	new msg[] = "- Водительские права:\t%s\n\nЛицензии:\n- На полёты: \t%s\n- На лодку: \t%s\n- На рыбалку: \t%s\n- На оружие: \t%s\n- На бизнес: \t%s";

	format(text, size, msg, driver, fly, boat, fish, gun, business);

	return 1;
}


cmd:licenses(playerid, params[])
{
	new

		string[400];

	format(string, sizeof string, "%s смотрит свои лицензии", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	Licenses_Text(playerid, "В наличии", string, sizeof string);

	return Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Лицензии", string, "Ок", "");
}

alias:showlicenses("sl")
cmd:showlicenses(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /showlicenses [id]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if(!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами!");
	}

	new

		string[400];



	Licenses_Text(playerid, "Есть", string, sizeof string);
	Dialog_Open(targetid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Лицензии", string, "Ок", "Отмена");

	format(string, sizeof string, "%s показал свои лицензии %s'у", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	format(string, sizeof string, "показал свои лицензии %s'у", PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

	return 1;
}

static Job_Name(job, name[], size)
{
	switch(job)
	{
		case 1: strcat(name, "Водитель автобуса", size);
		case 2: strcat(name, "Механик", size);
		case 3: strcat(name, "Продавец хотдогов", size);
		case 4: strcat(name, "Таксист", size);
		case 5: strcat(name, "Развозчик продуктов", size);
		case 6: strcat(name, "Тренер", size);
		case 8: strcat(name, "Инкассатор", size);
		default: strcat(name, "Безработный", size);
	}

	return 1;
}

alias:carpass("showcarpass")
cmd:carpass(playerid, params[])
{
	if(!IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Вы не в машине!");
	}

	new
		vehicleid = GetPlayerVehicleID(playerid),
		house = PlayerInfo[playerid][pHouseKey],
		model = GetVehicleModel(vehicleid) - 400;

	if(vehicleid != caridhouse[playerid] || house < 0 || house >= sizeof(HouseInfo) || model < 0 || model >= sizeof(VehicleNames))
	{
		return 1;
	}


	SendClientMessage(playerid, 0x0AA8DAFF, "-------========[ VEHICLE PASSPORT ]========-------");
	SendClientMessage(playerid, 0xC0E1EEFF, "Модель: %s", VehicleNames[model]);
	SendClientMessage(playerid, 0xC0E1EEFF, "Владелец: %s", HouseInfo[house][hOwner]);
	SendClientMessage(playerid, 0xC0E1EEFF, "Состояние: %i", PlayerInfo[playerid][pEngineHealth]);
	SendClientMessage(playerid, 0x0AA8DAFF, "-------========[ VEHICLE PASSPORT ]========-------");
	SetPlayerChatBubble(playerid, "достал(а) документы из бардачка", COLOR_PURPLE, 30.0, 10000);

	return 1;
}


cmd:showpass(playerid, params[])
{
	new targetid = Doc_Target(playerid, params, "Введите: /showpass [id]");

	if(targetid == INVALID_PLAYER_ID)
	{
		return 1;
	}

	new

		org[32],
		job[32],
		military[20],
		string[128],
		member = PlayerInfo[playerid][pMember];



	if(member >= 0 && member < sizeof g_org_name)
	{
		strcat(org, g_org_name[member]);
	}

	Job_Name(PlayerInfo[playerid][pJob], job, sizeof job);

	switch(PlayerInfo[playerid][pMilitaryId])
	{
		case 1: strcat(military, "Армия SF");
		case 2: strcat(military, "Армия LV");
		default: strcat(military, "Не служил(а)");
	}

	SendClientMessage(targetid, COLOR_YELLOW, "====== Паспорт %s ======", PlayerInfo[playerid][pName]);
	SendClientMessage(
		targetid,
		COLOR_YELLOW2,
		"Имя: %s | Телефон: %i | Возраст: %i",
		PlayerInfo[playerid][pName],
		PlayerInfo[playerid][pPhoneNumber],
		PlayerInfo[playerid][pLevel]
	);
	SendClientMessage(targetid, COLOR_YELLOW2, "Организация: %s  | Ранг: %i | Работа: %s", org, PlayerInfo[playerid][pRank], job);
	SendClientMessage(targetid, COLOR_YELLOW2, "Уровень розыска: %i | Законопослушность: %i ", WantedLevel[playerid], PlayerInfo[playerid][pLawPoints]);
	SendClientMessage(targetid, COLOR_YELLOW2, "Военный билет: %s ", military);
	SendClientMessage(targetid, COLOR_YELLOW, "=====================================");

	if(PlayerInfo[playerid][pWantedStars] > 0)
	{
		SendClientMessage(targetid, COLOR_REDD, "Внимание! Это человек в розыске!");
	}

	format(string, sizeof string, "показал свой паспорт %s'у", PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);
	format(string, sizeof string, "%s показал(a) свой паспорт", PlayerInfo[playerid][pName]);
	ProxDetector(10.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}


cmd:showbil(playerid, params[])
{
	new text[96];

	format(text, sizeof text, "Военная служба: %s.", PlayerInfo[playerid][pMilitaryId] ? "В запасе(пройдена)" : "Не пройдена(не призван)");
	SendClientMessage(playerid, COLOR_WHITE, " __________________ Военный билет __________________");
	SendClientMessage(playerid, COLOR_GREY, "%s", text);

	return SendClientMessage(playerid, COLOR_WHITE, " ______________________________________________");
}
