// commands: faction/gangs
#if defined _RLS_CMD_FACTION_GANGS_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_GANGS_INC

// Mafia member with enough rank, target online and within 8 meters. Returns the target or INVALID_PLAYER_ID.
static Mafia_Target(playerid, targetid, minRank, bool:allowSelf)
{
	new member = PlayerInfo[playerid][pMember];

	if (member != 5 && member != 6 && member != 14)
	{
		SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");

		return INVALID_PLAYER_ID;
	}

	if (PlayerInfo[playerid][pRank] < minRank)
	{

		SendClientMessage(playerid, COLOR_GREY, "Вы должны быть %i рангом", minRank);

		return INVALID_PLAYER_ID;
	}

	if (!IsPlayerConnected(targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");

		return INVALID_PLAYER_ID;
	}

	if (!allowSelf && targetid == playerid)
	{
		SendClientMessage(playerid, COLOR_GREY, "Нельзя применить к самому себе!");

		return INVALID_PLAYER_ID;
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами!");

		return INVALID_PLAYER_ID;
	}

	return targetid;
}

// Two lines: one to the target, one to everyone nearby.
static Mafia_Announce(playerid, targetid, const toTarget[], const nearby[])
{
	if (!IsPlayerConnected(targetid))
	{
		return;
	}

	new msg[128];

	SendClientMessage(targetid, 0x6495EDFF, toTarget, PlayerInfo[playerid][pName]);
	format(msg, sizeof msg, nearby, PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
}

flags:gag(CMD_FRAC_MAFIA)
cmd:gag(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /gag [id]");

	if (PlayerInfo[playerid][pRank] >= 3 && IsPlayerConnected(targetid) && gagged[targetid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У него/неё уже вставлен кляп");
	}

	if (Mafia_Target(playerid, targetid, 3, true) == INVALID_PLAYER_ID)
	{
		return 1;
	}

	gagged[targetid] = 1;
	Mafia_Announce(playerid, targetid, "%s вставил вам кляп в рот", "%s вставил кляп в рот %s'у");

	return 1;
}

flags:ungag(CMD_FRAC_MAFIA)
cmd:ungag(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /ungag [id]");

	if (PlayerInfo[playerid][pRank] >= 3 && IsPlayerConnected(targetid) && gagged[targetid] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У него/неё нет кляпа");
	}

	if (Mafia_Target(playerid, targetid, 3, true) == INVALID_PLAYER_ID)
	{
		return 1;
	}

	gagged[targetid] = 0;
	Mafia_Announce(playerid, targetid, "%s вытащил у вас кляп", "%s вытащил кляп у %s'a");

	return 1;
}

flags:takephone(CMD_FRAC_MAFIA)
cmd:takephone(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /takephone [id]");

	if (PlayerInfo[playerid][pRank] >= 3 && IsPlayerConnected(targetid) && phoneTaken[targetid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У него нет телефона");
	}

	if (Mafia_Target(playerid, targetid, 3, false) == INVALID_PLAYER_ID)
	{
		return 1;
	}

	phoneTaken[targetid] = 1;
	Mafia_Announce(playerid, targetid, "%s забрал у Вас мобильный", "%s забрал мобильный у %s");

	return 1;
}

flags:setdebt(CMD_FRAC_MAFIA)
cmd:setdebt(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setdebt [id]");

	if (Mafia_Target(playerid, targetid, 3, false) == INVALID_PLAYER_ID)
	{
		return 1;
	}

	if (PlayerInfo[targetid][pJob] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Данный человек не работает");
	}

	Mafia_Announce(playerid, targetid, "%s предлагает вам Крышу (( Введите: /use debt, чтобы принять ))", "%s предлагает крышу %s'у");
	racketFaction[targetid] = PlayerInfo[playerid][pMember];
	racketOffer[targetid] = playerid;

	return 1;
}

flags:debtors(CMD_FRAC_MAFIA)
cmd:debtors(playerid, params[])
{
	new member = PlayerInfo[playerid][pMember];

	if ((member != 5 && member != 6 && member != 14) || PlayerInfo[playerid][pRank] < 6)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны быть 6 рангом");
	}

	

	SendClientMessage(playerid, COLOR_YELLOW2, "Должники:");

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pRacketFaction] == member && PlayerInfo[i][pMember] == 0)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Должник: %s | Долг: %i", PlayerInfo[i][pName], PlayerInfo[i][pDebt]);
		}
	}

	return 1;
}

// audit cmd-migration: faction commands, batch 5 - gangs (jail keys, weapon list) and news studios

flags:gunlist(CMD_FRAC_GANG)
cmd:gunlist(playerid, params[])
{
	Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Оружие и материалы","- Flowers - 50 матов\n- deagle - 150 матов\n- mp5 - 250 матов\n- shotgun - 250 матов\n- ak47 - 500 матов\n- m4 - 500 матов","Ок","");

	return 1;
}

flags:usekey(CMD_FRAC_GANG)
cmd:usekey(playerid, params[])
{
	if (PlayerInfo[playerid][pJailed] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в тюрьме!");
	}

	if (jailKeys[playerid] <= 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У Вас нет ключа от тюрьмы!");
	}

	jailKeys[playerid] -= 1;
	Player_Teleport(playerid, 0, 1553.4962, -1675.2714, 16.1953, 95.0636);

	return SendClientMessage(playerid, COLOR_YELLOW, "Вы совершили побег из тюрьмы");
}

flags:keys(CMD_FRAC_GANG)
cmd:keys(playerid, params[])
{
	if (jailKeys[playerid] <= 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У Вас нет ключей от тюрьмы!");
	}

	new
		
		msg[64];

	SendClientMessage(playerid, COLOR_YELLOW, "У Вас %i ключей", jailKeys[playerid]);
	format(msg, sizeof msg, "%s достаёт ключи", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

cmd:carm(playerid, params[])
{
	if (PlayerInfo[playerid][pMember] != 19 && proverkaforma[playerid] != 1)
	{
		return 1;
	}

	return Dialog_Open(playerid, Dialog:Dlg_WeaponDelivery, DIALOG_STYLE:DIALOG_STYLE_LIST, "Развозка Оружия", "- Загрузиться\n- Разгрузиться\n- Разгрузить на склад Армии SF\n- Разгрузка в LSPD\n- Разгрузка в FBI\n- Разгрузка в SFPD\n- Разгрузка Бандам\n- Разгрузка в LVPD", "Выбрать", "Отмена");
}

// audit cmd-migration: general commands, batch 17 - military ID, territory capture, mafia businesses

flags:givebil(CMD_FRAC(3) | CMD_FRAC(19))
cmd:givebil(playerid, params[])
{
	extract params -> new string:item[16], player:targetid; else
	{
		SendClientMessage(playerid, COLOR_WHITE, "/givebil [наименование] [id игрока]");

		return SendClientMessage(playerid, COLOR_WHITE, "Наименования: ticket");
	}

	if (strcmp(item, "ticket", true) != 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Наименования: ticket");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Под данным id нет никого в игре");
	}


	
	SendClientMessage(playerid, COLOR_LIGHTBLUE, "Вы выдали %s военный билет", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_LIGHTBLUE, "Вам выдали военный билет");
	PlayerInfo[targetid][pMilitaryId] = 1;

	return 1;
}

cmd:capture(playerid, params[])
{
	new faction = PlayerInfo[playerid][pMember];

	if (faction < 0 || faction >= sizeof(FrakCD))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете захватить территорию");
	}

	if (FrakCD[faction] != 0)
	{
		return SendClientMessage(playerid, -1, "Ваша банда еще не окрепла с момента последнего захвата. Отдыхайте...");
	}

	if (!IsInAllowed(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете захватить территорию");
	}

	for (new i; i < sizeof(GZInfo); i++)
	{
		if (!Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]) || GZInfo[i][gOwnerFaction] == faction || ZoneOnBattle[i] != 0)
		{
			continue;
		}

		new text[144];

		format(text, sizeof text, "%s спровоцировал войну за территорию против банды %s", Name(playerid), GetGangName(GZInfo[i][gOwnerFaction]));
		SendFamilyMessage(faction, 0x00D900C8, text);
		format(text, sizeof text, "[Внимание]: На вашу территорию напала банда %s", GetGangName(faction));
		SendFamilyMessage(GZInfo[i][gOwnerFaction], COLOR_GREEN, text);
		SendFamilyMessage(GZInfo[i][gOwnerFaction], COLOR_WHITE, "Территория будет мигать 2 минуты. Победит банда, которая останется последней");
		SendFamilyMessage(GZInfo[i][gOwnerFaction], COLOR_WHITE, "Территория будет мигать до тех пор, пока на ней не останется 1 банда");
		GangZoneFlashForAll(GZInfo[i][gID], GangZone_ColorOf(faction));
		GZSafeTime[i] = 180;
		FrakCD[faction] = 1800;
		GZInfo[i][gAttack] = faction;
		ZoneTimer[i] = 720;
		ZoneOnBattle[i] = 1;

		break;
	}

	return 1;
}

flags:bizwar(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:bizwar(playerid, params[])
{
	new faction = PlayerInfo[playerid][pMember];

	if (!IsAMafia(playerid) || PlayerInfo[playerid][pRank] < 7)
	{
		return 1;
	}

	if (startwar == 1)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Война уже начата!");
	}

	if (faction >= sizeof(FrakCDm))
	{
		return 1;
	}

	for (new h; h < sizeof(BizzInfo); h++)
	{
		if (!PlayerToPoint(3.0, playerid, BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ]) || BizzInfo[h][bMafia] == faction)
		{
			continue;
		}

		if (war > 0)
		{
			new text[64];

			format(text, sizeof text, "Войну можно начать через %i секунд(ы)", war);

			return SendClientMessage(playerid, -1, "%s", text);
		}

		if (BizzInfo[h][bMafia] == 0)
		{
			BizzInfo[h][bMafia] = faction;

			return SendClientMessage(playerid, COLOR_WHITE, "Бизнес взят под контроль");
		}

		new text[144];

		startwar = 1;
		format(text, sizeof text, "%s назначил стрелу за %s мафии %s", Name(playerid), BizzInfo[h][bMessage], GetMafiaName(BizzInfo[h][bMafia]));
		SendFamilyMessage(faction, COLOR_RED, text);
		format(text, sizeof text, "Бизнес %s захватывает мафия %s", BizzInfo[h][bMessage], GetMafiaName(faction));
		SendFamilyMessage(BizzInfo[h][bMafia], COLOR_RED, text);
		SendFamilyMessage(BizzInfo[h][bMafia], COLOR_WHITE, "Место встречи - Заброшенный аэропорт");
		SendFamilyMessage(BizzInfo[h][bMafia], COLOR_WHITE, "У Вас есть 10 минуты, чтобы отбить бизнес...");
		BizzInfo[h][bCapture] = 1;
		war = 1200;
		MZSafeTime[0] = 600;
		FrakCDm[faction] = 1800;
		MZInfo[0][mNapad] = faction;
		ZoneTimerm[0] = 130;
		ZoneOnBattlem[0] = 1;
		mafiaZoneGangId = GangZoneCreate(328.755706, 2412.644531, 448.755706, 2564.644531);
		GangZoneShowForAll(mafiaZoneGangId, COLOR_NEWS);
		GangZoneFlashForAll(mafiaZoneGangId, COLOR_REDD);

		break;
	}

	return 1;
}

flags:bizlist(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:bizlist(playerid, params[])
{
	new
		faction = PlayerInfo[playerid][pMember];

	SendClientMessage(playerid, COLOR_YELLOW2, "Завоёванные Бизнесы");

	for (new h; h < sizeof(BizzInfo); h++)
	{
		if (BizzInfo[h][bMafia] != faction)
		{
			continue;
		}

		SendClientMessage(playerid, COLOR_YELLOW2, "- %s", BizzInfo[h][bMessage]);
	}

	return 1;
}

flags:carmat(CMD_FRAC(3))
cmd:carmat(playerid, params[])
{
	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 548)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в загрузочном вертолёте!");
	}

	Cp_Set(playerid, -1420.4194, 1485.6796, 11.8084, 14.0);
	SendClientMessage(playerid, COLOR_WHITE, "Отправляйтесь на корабль, для загрузки Оружия");
	VertMats[playerid] = 1;

	return 1;
}

flags:getweapon(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:getweapon(playerid, params[])
{
	if (!PlayerToPoint(4.0, playerid, 1257.1469, -792.7399, 1084.2344))
	{
		return 1;
	}

	if (PlayerInfo[playerid][pRank] <= 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Оружие можно взять с 3 ранга!");
	}

	new const items[] = "- Deagle [70 матов/50 патронов]\n- Shotgun [50 матов/15 патронов]\n- Rifle [100 матов/10 патронов]\n- M4 [500 матов/100 патронов]\n- AK-47 [500 матов/100 патронов]\n- Mp5 [400 матов/200 патронов]\n- Sdpistol [100 матов/100 патронов])";

	switch (PlayerInfo[playerid][pMember])
	{
		case 6: Dialog_Open(playerid, Dialog:Dlg_YakuzaArmory, DIALOG_STYLE:DIALOG_STYLE_LIST, "Взять оружие со склада Yakuza", items, "Выбрать", "Отмена");
		case 5: Dialog_Open(playerid, Dialog:Dlg_LcnArmory, DIALOG_STYLE:DIALOG_STYLE_LIST, "Взять оружие со склада LCN", items, "Выбрать", "Отмена");
		case 14: Dialog_Open(playerid, Dialog:Dlg_RussianMafiaArmory, DIALOG_STYLE:DIALOG_STYLE_LIST, "Взять оружие со склада Русской Мафии", items, "Выбрать", "Отмена");
	}

	return 1;
}

flags:getgun(CMD_FRAC(3) | CMD_FRAC(19))
cmd:getgun(playerid, params[])
{
	new bool:area51 = PlayerInfo[playerid][pMember] == 19;

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 470)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в Хаммере!");
	}

	if ((area51 ? armmatbi : armmatsf) < 500)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "На складе нет оружия!");
	}

	if ((area51 ? PlayerInfo[playerid][pArea51GunTime] : PlayerInfo[playerid][pAirGunTime]) > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы недавно брали оружие, подождите до 30 секунд");
	}

	GivePlayerWeapon(playerid, WEAPON:(area51 ? 30 : 31), 100);
	SetPlayerArmour(playerid, 100);
	SetPlayerHealth(playerid, 100);
	PlayerInfo[playerid][pHP] = 100;
	SetPlayerChatBubble(playerid, "взял оружие из багажника", COLOR_PURPLE, 30.0, 10000);

	if (area51)
	{
		armmatbi -= 500;
		PlayerInfo[playerid][pArea51GunTime] = 60;
		SendClientMessage(playerid, COLOR_ISPOLZUY, "Вы достали из багажника: AK-47 (100), Бронежилет, Сухой паёк");
	}
	else
	{
		armmatsf -= 500;
		PlayerInfo[playerid][pAirGunTime] = 60;
		SendClientMessage(playerid, COLOR_ISPOLZUY, "Вы достали из багажника: M4 (100), Бронежилет, Сухой паёк");
	}

	return 1;
}

cmd:gcontracts(playerid, params[])
{
	if (Works[playerid] == false)
	{
		return SendClientMessage(playerid, COLOR_LIGHTBLUE, "Вы не в рабочей форме");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_SYSTEM, " Команда: /gcontracts [id]");

	if (!IsPlayerConnected(targetid) || !ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_RED, "Этот игрок слишком далеко");
	}

	new
		
		text[96];

	format(text, sizeof text, "%s предлагает вам контракт 50$ за мешок.\nХотите принять?", PlayerInfo[playerid][pName]);
	Prorab[targetid] = playerid;
	Dialog_Open(targetid, Dialog:Dlg_ContractView, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Контракт", text, "Да", "Нет");

	return 1;
}

cmd:gpayday(playerid, params[])
{
	if (Works[playerid] == false)
	{
		return SendClientMessage(playerid, COLOR_RED, "Вы не в рабочей форме");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_SYSTEM, " Команда: /gpayday [id]");

	if (!IsPlayerConnected(targetid) || !ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_RED, "Этот игрок слишком далеко");
	}

	if (Works[targetid] == false)
	{
		return SendClientMessage(playerid, COLOR_LIGHTBLUE, "Этот игрок не в рабочей форме");
	}

	if (ProrabID[targetid] != playerid)
	{
		return SendClientMessage(playerid, COLOR_LIGHTBLUE, "Это не ваш рабочий");
	}

	new

		bags = JobAmmount[targetid];

	// bagCarrySeconds is the seconds of the current carry (999 = never carried) and paid 999 bags to an idle worker; the delivered bags are counted in JobAmmount
	if (bags < 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTBLUE, "Этот игрок ещё не перенёс ни одного мешка");
	}

	GivePlayerMoney(targetid, bags * 350);
	Cash_Add(targetid, bags * 350);
	SendClientMessage(targetid, COLOR_LIGHTBLUE, "Прораб %s заплатил вам за вашу работу", PlayerInfo[playerid][pName]);
	SendClientMessage(targetid, COLOR_SYSTEM, "{FFFAFA}Вы получили {228B22}%i$ {FFFAFA}за {A52A2A}%i {FFFAFA}мешка(ов)", bags * 350, bags);
	SendClientMessage(playerid, COLOR_LIGHTBLUE, "Вы выдали игроку %s зарплату", PlayerInfo[targetid][pName]);
	SendClientMessage(playerid, COLOR_SYSTEM, "{FFFAFA}Вы получили {228B22}%i$ {FFFAFA}за {A52A2A}%i {FFFAFA}мешка(ов) перетащенных игроком %s", bags * 200, bags, PlayerInfo[targetid][pName]);
	GivePlayerMoney(playerid, bags * 200);
	Cash_Add(playerid, bags * 200);
	JobAmmount[targetid] = 0;

	return 1;
}

cmd:gcontract(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (PlayerInfo[playerid][pJob] != 2 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (GetVehicleModel(vehicleid) != 525)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине механика!");
	}

	if (gcontract[playerid] == 1)
	{
		Label_Free(mechanicLabel3d[vehicleid]);
		fuelPrice[playerid] = 0;
		gcontract[playerid] = 0;

		return SendClientMessage(playerid, COLOR_WHITE, "Контракт с заправкой расторгнут!");
	}

	for (new b; b < sizeof(SBizzInfo); b++)
	{
		if (!PlayerToPoint(10.0, playerid, SBizzInfo[b][sbEntranceX], SBizzInfo[b][sbEntranceY], SBizzInfo[b][sbEntranceZ]))
		{
			continue;
		}

		new text[48];

		Label_Free(mechanicLabel3d[vehicleid]);
		gcontract[playerid] = 1;
		fuelPrice[playerid] = SBizzInfo[b][sbProductPrice] / 2;
		format(text, sizeof text, "<< 200 литров\nЦена: %i вирт >>", fuelPrice[playerid]);
		mechanicLabel3d[vehicleid] = Create3DTextLabel(text, COLOR_RED, 9999.0, 9999.0, 9999.0, 30.0, 0, true);
		Attach3DTextLabelToVehicle(mechanicLabel3d[vehicleid], vehicleid, 0, 0, 1.5);
		SendClientMessage(playerid, COLOR_GREEN, "Вы подписали контракт с заправкой");

		break;
	}

	return 1;
}

cmd:sellzone(playerid, params[])
{
	new zone = -1;

	for (new i; i < sizeof(GZInfo); i++)
	{
		if (Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]))
		{
			zone = i;

			break;
		}
	}

	if (zone == -1)
	{
		return 1;
	}

	if (PlayerInfo[playerid][pLeader] != GZInfo[zone][gOwnerFaction])
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не на своей зоне!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sellzone [id] [цена]");

	if (price < 1000 || price > 50000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Цена должна быть: от 1000 до 50000!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Себе  нельзя!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не рядом с вами");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s купить территорию за %i вирт", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "%s предлагает Вам купить территорию за %i вирт. (( Введите: /use zone для покупки))", PlayerInfo[playerid][pName], price);
	ZoneOffer[targetid] = playerid;
	sellzone[targetid] = PlayerInfo[playerid][pMember];
	ZonePrice[targetid] = price;

	return 1;
}
