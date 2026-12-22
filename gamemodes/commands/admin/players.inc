// commands: admin/players
#if defined _RLS_CMD_ADMIN_PLAYERS_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_PLAYERS_INC

flags:hpall(CMD_ADMIN_4)
cmd:hpall(playerid, params[])
{
	foreach (new i : Player)
	{
		SetPlayerHealth(i, 100);
	}

	SendClientMessageToAll(COLOR_LIGHTBLUE, " Админ пополнил вам здоровье.");
	SendAdminActionToAdmins(playerid, "пополнил здоровье всем игрокам");

	return 1;
}

flags:setklass(CMD_ADMIN_6)
cmd:setklass(playerid, params[])
{
	extract params -> new house, klass; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setklass [квартира] [класс]");

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	HouseInfo[house][hClass] = klass;
	SendClientMessage(playerid, COLOR_WHITE, "Класс установлен");
	SendAdminActionToAdmins(playerid, "изменил класс дома");

	return 1;
}

flags:getschet(CMD_ADMIN_6)
cmd:getschet(playerid, params[])
{
	extract params -> new house; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /getschet [квартира]");

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}


	SendClientMessage(playerid, COLOR_WHITE, "Счёт домашний: %i", HouseInfo[house][hTakings]);

	return 1;
}

flags:setschet(CMD_ADMIN_6)
cmd:setschet(playerid, params[])
{
	extract params -> new house, cena; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setschet [квартира] [счет дома]");

	if (house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	HouseInfo[house][hTakings] = cena;
	SendClientMessage(playerid, COLOR_WHITE, "Счет дома установлен");
	SendAdminActionToAdmins(playerid, "изменил счёт дома");

	return 1;
}

// audit cmd-migration: admin commands, batch 2 (houses / businesses / misc)

flags:balance(CMD_ADMIN_6)
cmd:balance(playerid, params[])
{

	SendClientMessage(playerid, COLOR_WHITE, "Якудза: %i вирт", MafiaBank[0][nYakuza]);
	SendClientMessage(playerid, COLOR_WHITE, "Русская мафия: %i вирт", MafiaBank[0][nRm]);
	SendClientMessage(playerid, COLOR_WHITE, "LCN: %i вирт", MafiaBank[0][nLcn]);
	SendClientMessage(playerid, COLOR_WHITE, "LS NEWS: %i вирт", FracBank[0][fLsnews]);
	SendClientMessage(playerid, COLOR_WHITE, "SF NEWS: %i вирт", FracBank[0][fSfnews]);
	SendClientMessage(playerid, COLOR_WHITE, "LV NEWS: %i вирт", FracBank[0][fLvnews]);
	SendClientMessage(playerid, COLOR_WHITE, "Казна: %i вирт", FracBank[0][fKazna]);

	return 1;
}

// audit cmd-migration: admin commands, batch 3 (players / vehicles / world)

flags:skin(CMD_ADMIN_2)
cmd:skin(playerid, params[])
{
	extract params -> new skinid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /skin [id скина]");

	if (skinid < 1 || skinid > 299)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неправильный ID скина!");
	}

	PlayerInfo[playerid][pModel] = skinid;
	PlayerInfo[playerid][pSkin] = skinid;
	SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
	PlayerPlaySound(playerid, 1132, 0.0, 0.0, 0.0);

	return 1;
}

flags:hp(CMD_ADMIN_1)
cmd:hp(playerid, params[])
{
	if (IsPlayerInAnyVehicle(playerid))
	{
		new vehicleid = GetPlayerVehicleID(playerid);

		Vehicle_Repair(vehicleid);
		Fuell[vehicleid] = 100;
		PlayerInfo[playerid][pFuelCar] = 100;
		SendClientMessage(playerid, COLOR_WHITE, "Машина отремонтирована!");
	}

	SetPlayerHealth(playerid, 255.0);
	PlayerInfo[playerid][pHP] = 255;

	return 1;
}

flags:givegun(CMD_ADMIN_5)
cmd:givegun(playerid, params[])
{
	extract params -> new player:targetid, gun, ammo; else return SendClientMessage(playerid, COLOR_WHITE, "Используйте: /givegun [id] [id оружия] [патроны]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (gun < 1 || gun > 46)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Неверный ID оружия!");
	}

	if (ammo < 1 || ammo > 9999)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя меньше 1 или больше 9999 патронов!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	GivePlayerWeapon(targetid, WEAPON:gun, ammo);
	SendClientMessage(playerid, COLOR_GRAD1, "Оружие Выдано");
	SendAdminActionToAdmins(playerid, "выдал оружие игроку");

	return 1;
}

flags:givemoney(CMD_ADMIN_6)
cmd:givemoney(playerid, params[])
{
	extract params -> new player:targetid, money; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /givemoney [ид] [сумма]");

	if (money < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Сумма должна быть больше нуля!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}


	SendClientMessage(playerid, COLOR_WHITE, "- %i вирт переведены на счёт игроку", money);

	Cash_Add(targetid, money);
	PlayerInfo[targetid][pDonateScore] += money;

	SendClientMessage(targetid, COLOR_NEWS, "Пополнение игрового аккаунта");
	SendClientMessage(targetid, 0xFEBC41AA, "- Донат счётчик: %i/10000000 вирт", PlayerInfo[targetid][pDonateScore]);
	SendClientMessage(targetid, COLOR_WHITE, "- Пополнение счёта на сумму: %i вирт", money);
	SendClientMessage(targetid, COLOR_WHITE, "- Ваши наличные: %i вирт", PlayerInfo[targetid][pCash]);

	if (PlayerInfo[targetid][pDonateScore] >= 1000000)
	{
		SendClientMessage(targetid, COLOR_WHITE, "- Вы получили статус: {FFA500}BRONZE VIP");
		PlayerInfo[targetid][pDonateRank] = 1;
	}

	if (PlayerInfo[targetid][pDonateScore] >= 10000000)
	{
		SendClientMessage(targetid, COLOR_WHITE, "- Вы получили статус: {FFA500}GOLD VIP");
		PlayerInfo[targetid][pDonateRank] = 2;
	}

	SendClientMessage(targetid, COLOR_NEWS, "Пополнение игрового аккаунта");
	SendAdminActionToAdmins(playerid, "выдал деньги игроку");

	return 1;
}

flags:gm(CMD_ADMIN_2)
cmd:gm(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /gm [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "[Ошибка] Игрок не найден!");
	}

	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(targetid, x, y, z);
	CreateExplosion(x, y, z, 5, 0.5);

	printf("Admin %s used GMtest on player %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	SendAdminActionToAdmins(playerid, "использовал GMtest на игроке");

	return 1;
}

flags:freeze(CMD_ADMIN_2)
cmd:freeze(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /freeze [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pAdmin] > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Администратор не может быть заморожен!");
	}

	new

		msg[128];

	
	TogglePlayerControllable(targetid, false);
	printf("Admin %s froze %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	format(msg, sizeof msg, "%s был заморожен администратором %s", PlayerInfo[targetid][pName], PlayerInfo[playerid][pName]);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);

	return 1;
}

flags:unfreeze(CMD_ADMIN_2)
cmd:unfreeze(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /unfreeze [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		msg[128];

	
	TogglePlayerControllable(targetid, true);
	printf("Admin %s unfroze %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	format(msg, sizeof msg, "Администратор %s разморозил %s ", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);

	return 1;
}

flags:forceskin(CMD_ADMIN_3)
cmd:forceskin(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /forceskin [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pMember] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек ни где не состоит");
	}

	new
		
		string[96],
		spawn = random(sizeof(gInviteSpawns));

	SendClientMessage(targetid, 0x6495EDFF, "Вы были допущены к изменению скина администратором сервера");
	SendClientMessage(playerid, 0x6495EDFF, "Вы допустили %s к изменению скина", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_LIGHTRED, "Используйте клавишу ШИФТ для выбора скина");

	ShowMenuForPlayer(ChoseSkin, targetid);
	SetPlayerInterior(targetid, 5);
	OldSkin[targetid] = GetPlayerSkin(targetid);
	ChosenSkin[targetid] = OldSkin[targetid];
	SetPlayerVirtualWorld(targetid, 2 + random(100));
	SetPlayerPos(targetid, gInviteSpawns[spawn][0], gInviteSpawns[spawn][1], gInviteSpawns[spawn][2]);
	SetPlayerFacingAngle(targetid, gInviteSpawns[spawn][3]);
	SetPlayerCameraPos(targetid, gInviteSpawns[spawn][0] + 3, gInviteSpawns[spawn][1], gInviteSpawns[spawn][2]);
	SetPlayerCameraLookAt(targetid, gInviteSpawns[spawn][0], gInviteSpawns[spawn][1], gInviteSpawns[spawn][2]);
	TogglePlayerControllable(targetid, false);
	SelectChar[targetid] = 255;
	SelectCharID[targetid] = PlayerInfo[targetid][pMember];
	SelectCharPlace[targetid] = 1;
	PlayerInfo[targetid][pSkin] = ChosenSkin[targetid];

	format(string, sizeof string, "/forceskin %s", PlayerInfo[targetid][pName]);
	SendAdminActionToAdmins(playerid, string);

	return 1;
}

flags:setskin(CMD_ADMIN_6)
cmd:setskin(playerid, params[])
{
	extract params -> new player:targetid, skin; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setskin [id игрока/ник] [id скина]");

	if (skin > 299 || skin < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неправильный ID скина!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		string[96];

	
	PlayerInfo[targetid][pSkin] = skin;
	SetPlayerSkin(targetid, skin);

	SendClientMessage(targetid, 0x6495EDFF, "Ваш скин был изменен администратором %s ", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы изменили скин %s на номер: %i.", PlayerInfo[targetid][pName], skin);

	format(string, sizeof string, "/setskin %s %i", PlayerInfo[targetid][pName], skin);
	SendAdminActionToAdmins(playerid, string);

	return 1;
}

static const g_stats_vip[][] = {"Нет", "SILVER VIP", "BRONZE VIP", "GOLD VIP"};

flags:getstats(CMD_ADMIN_2)
cmd:getstats(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /getstats [id]");

	if (adminAccess[playerid] != 1)
	{
		Auth_ShowPinDialog(playerid);

		return 1;
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Человек не найден!");
	}

	new
		faction = PlayerInfo[targetid][pLeader] != 0 ? PlayerInfo[targetid][pLeader] : PlayerInfo[targetid][pMember],
		vip = PlayerInfo[targetid][pDonateRank],
		married[MAX_PLAYER_NAME];

	static text[640];

	text[0] = EOS;

	if (faction < 0 || faction >= sizeof g_stats_org)
	{
		faction = 0;
	}

	if (vip < 0 || vip >= sizeof g_stats_vip)
	{
		vip = 0;
	}

	Acc_GetString(targetid, pMarriedTo, married); // audit mysql
	format(text, sizeof text,
		"Имя:\t\t\t\t\t%s\n\nУровень:\t\t\t\t%i\nExp:\t\t\t\t\t%i/%i\nДеньги:\t\t\t\t\t%i\nБанк:\t\t\t\t\t%i\nТелефон:\t\t\t\t%i\nWarns:\t\t\t\t\t%i\nНаркотики:\t\t\t\t%i\nМатериалы:\t\t\t\t%i\nДонат счёт:\t\t\t\t%i\nМобильный:\t\t\t\t%i\nМашина:\t\t\t\t\t%i\nБизнес:\t\t\t\t\t%i\nДом:\t\t\t\t\t%i\nАвтомастерская:\t\t\t%i\n\nОрганизация:\t\t\t\t%s\nРанг:\t\t\t\t\t%i\nVIP:\t\t\t\t\t%s\nЖена/Муж:\t\t\t\t%s\nПол:\t\t\t\t\t%s",
		PlayerInfo[targetid][pName], PlayerInfo[targetid][pLevel], PlayerInfo[targetid][pExp], (PlayerInfo[targetid][pLevel] + 1) * levelexp,
		PlayerInfo[targetid][pCash], PlayerInfo[targetid][pBank], PlayerInfo[targetid][pPhoneNumber], PlayerInfo[targetid][pWarns],
		PlayerInfo[targetid][pDrugs], PlayerInfo[targetid][pMats], PlayerInfo[targetid][pDonateScore], PlayerInfo[targetid][pPhoneBalance],
		PlayerInfo[targetid][pCarModel], PlayerInfo[targetid][pBusinessKey], PlayerInfo[targetid][pHouseKey], PlayerInfo[targetid][pWorkshopKey],
		g_stats_org[faction], PlayerInfo[targetid][pRank], g_stats_vip[vip], married,
		PlayerInfo[targetid][pSex] == 2 ? "Женщина" : "Мужчина");
	Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Статистика персонажа", text, "Ок", "");

	return 1;
}

flags:uval(CMD_ADMIN_3)
cmd:uval(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /uval [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Игрок не найден!");
	}

	if (PlayerInfo[targetid][pMember] <= 0)
	{
		return 1;
	}



	SendClientMessage(targetid, 0x6495EDFF, "Вы уволены из организации администратором %s", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы выгнали %s из организации", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_WHITE, "Теперь вы обычный гражданин...");
	PlayerInfo[targetid][pMember] = 0;
	PlayerInfo[targetid][pLeader] = 0;
	PlayerInfo[targetid][pRank] = 0;
	SetPlayerInterior(targetid, 0);
	PlayerInfo[targetid][pInterior] = 0;
	SetPlayerArmour(targetid, 0);
	Weapons_Reset(targetid);
	ResetPlayerWeapons(targetid);
	SpawnPlayer(targetid);
	SendAdminActionToAdmins(playerid, "уволил игрока из организации");

	return 1;
}

flags:sethp(CMD_ADMIN_5)
cmd:sethp(playerid, params[])
{
	extract params -> new player:targetid, health; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sethp [id] [уровень hp]");

	if (!IsPlayerConnected(targetid) || health < 0 || health > 200)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный игрок или hp (0 - 200)");
	}

	SetPlayerHealth(targetid, float(health));
	PlayerInfo[targetid][pHP] = health;
	SendAdminActionToAdmins(playerid, "изменил hp игрока");

	return SendClientMessage(playerid, COLOR_WHITE, "Уровень hp игроку установлен");
}

flags:money(CMD_ADMIN_6)
cmd:money(playerid, params[])
{
	extract params -> new player:targetid, amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /money [ид] [сумма]");

	if (!IsPlayerConnected(targetid) || amount == 0 || amount < -1000000000 || amount > 1000000000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный игрок или сумма");
	}


	
	SendClientMessage(playerid, COLOR_WHITE, " %i вирт переведены на счёт игроку %s", amount, PlayerInfo[targetid][pName]);
	PlayerInfo[targetid][pBank] += amount;
	SendClientMessage(targetid, COLOR_WHITE, "- Пополнение счёта на сумму: %i вирт", amount);
	SendClientMessage(targetid, COLOR_WHITE, "- Новый баланс в банке: %i вирт", PlayerInfo[targetid][pBank]);
	SendAdminActionToAdmins(playerid, "выдал деньги на счёт");

	return 1;
}

static Setstat_ShowUsage(playerid)
{
	SendClientMessage(playerid, COLOR_WHITE, "Введите: /setstat [id] [номер] [количество]");
	SendClientMessage(playerid, COLOR_GRAD4, "[1] Уровень | [2] Законопослушность |[3] Материалы | [4] Скин");
	SendClientMessage(playerid, COLOR_GRAD3, "[6] Номер телефона | [7] Exp | [8] Ключ от дома | [9] Бизнес");
	SendClientMessage(playerid, COLOR_GRAD2, "[10] VIP [1-3] | [11] Работа игрока | [13] Деньги в банке");
	SendClientMessage(playerid, COLOR_GRAD2, "[14] Мобильный | [15] Деньги | [16] Варны | [17] Наркотики");
	SendClientMessage(playerid, COLOR_GRAD2, "[18] Член орг. [19] Донат счётчик");
	SendClientMessage(playerid, COLOR_GRAD2, "[21] Box | [22] Kong-Fu | [23] Kick Box | [24] Уважение");
	SendClientMessage(playerid, COLOR_GRAD2, "[26] Машина | [27] Цвет авто 1 | [28] Цвет авто 2 | [29] Наркозависимость");
	SendClientMessage(playerid, COLOR_GRAD2, "[31] model | [32] Муж/Жена | [33] Проценты Авто | [34] Мастерская");

	return 1;
}

// Business key: 0..n-1 regular business, 100.. petrol station, -1 none
static bool:Setstat_BizKeyValid(key)
{
	return key == NO_BUSINESS || (key >= 0 && key < sizeof(BizzInfo)) || (key >= 100 && key - 100 < sizeof(SBizzInfo));
}

// Applies the stat; returns false (and fills text with the reason) when the value is out of range.
enum E_SETSTAT
{
	ssStat,
	ssMin,
	ssMax,
	ssField, // PlayerInfo field index
	ssText[64]
}

static const g_setstat[][E_SETSTAT] =
{
	{1, 1, 1000, _:pLevel, "Уровень игрока изменён на: %i"},
	{2, -1000000, 1000000, _:pLawPoints, "Законопослушность игрока изменена на: %i"},
	{3, 0, 1000000, _:pMats, "Материалы игрока изменены на: %i"},
	{4, 0, 311, _:pSkin, "Скин игрока установлен на: %i"},
	{6, 0, 99999999, _:pPhoneNumber, "Номер телефона игрока изменён на: %i"},
	{7, 0, 1000000, _:pExp, "EXP игрока изменены на: %i"},
	{10, 0, 3, _:pDonateRank, "VIP аккаунт уровня: %i"},
	{11, 0, 30, _:pJob, "Работа: %i"},
	{13, 0, 1000000000, _:pBank, "Деньги в банке изменены на: %i вирт"},
	{14, 0, 1000000000, _:pPhoneBalance, "Счёт мобильного: %i вирт"},
	{15, 0, 1000000000, _:pCash, "Деньги изменены на: %i вирт"},
	{16, 0, 10, _:pWarns, "Количество Варнов изменено на: %i"},
	{17, 0, 1000000, _:pDrugs, "Количество наркотиков изменено на: %i"},
	{19, 0, 1000000000, _:pDonateScore, "Донат счётчик изменён на: %i вирт"},
	{21, 0, 1000000, _:pBoxSkill, "Уровень боевых искусств Box: %i"},
	{22, 0, 1000000, _:pKungFuSkill, "Уровень боевых искусств Kong-Fu: %i"},
	{23, 0, 1000000, _:pKickboxSkill, "Уровень боевых искусств Kick Box: %i"},
	{24, 0, 1000000000, _:pRespect, "Уважение: %i"},
	{26, 0, 10000, _:pCarModel, "Машина: %i"},
	{29, 0, 1000, _:pDrugAddiction, "Зависимость: %i"},
	{31, 0, 311, _:pModel, "model: %i"},
	{33, 0, 1000, _:pEngineHealth, "Проценты Авто: %i"}
};

static bool:Setstat_Apply(targetid, stat, amount, text[], size)
{
	new bool:ok = true;

	// plain "set a numeric field within a range" stats
	for (new i = 0; i < sizeof g_setstat; i++)
	{
		if (g_setstat[i][ssStat] != stat)
		{
			continue;
		}

		if (amount < g_setstat[i][ssMin] || amount > g_setstat[i][ssMax])
		{
			format(text, size, "[Ошибка] Значение вне допустимого диапазона");

			return false;
		}

		PlayerInfo[targetid][pInfo:g_setstat[i][ssField]] = amount;
		format(text, size, g_setstat[i][ssText], amount);

		return true;
	}

	switch (stat)
	{

		case 8:
		{
			if (amount == 255)
			{
				amount = NO_HOUSE; // 255 is still accepted as "no house"
			}

			ok = amount == NO_HOUSE || (amount >= 0 && amount < sizeof(HouseInfo));

			if (ok)
			{
				PlayerInfo[targetid][pHouseKey] = amount;
				format(text, size, "Дом игрока изменён на: %i", amount);
			}
		}

		case 9:
		{
			if (amount == 255)
			{
				amount = NO_BUSINESS; // 255 is still accepted as "no business"
			}

			ok = Setstat_BizKeyValid(amount);

			if (ok)
			{
				PlayerInfo[targetid][pBusinessKey] = amount;
				format(text, size, "Бизнес игрока изменён на: %i", amount);
			}
		}

		case 18:
		{
			ok = amount >= 0 && amount <= 24;

			if (ok)
			{
				PlayerInfo[targetid][pMember] = amount;
				PlayerInfo[targetid][pRank] = 1;
				format(text, size, "Член организации №: %i.", amount);
			}
		}

		case 27, 28:
		{
			new house = PlayerInfo[targetid][pHouseKey];

			ok = amount >= 0 && amount <= 255 && house >= 0 && house < sizeof(HouseInfo);

			if (ok)
			{
				if (stat == 27)
				{
					HouseInfo[house][hVehicleColor1] = amount;
				}
				else
				{
					HouseInfo[house][hVehicleColor2] = amount;
				}

				format(text, size, "Цвет %i: %i", stat - 26, amount);
			}
		}

		case 32:
		{
			ok = amount >= 0 && amount <= 1000000000;

			if (ok)
			{
				PlayerInfo[targetid][pMarriedTo] = amount;
				ClearMarriage(targetid);
				format(text, size, "married_to: %i", amount);
			}
		}

		case 34:
		{
			if (amount == 255)
			{
				amount = NO_WORKSHOP; // 255 is still accepted as "no workshop"
			}

			ok = amount == NO_WORKSHOP || (amount >= 0 && amount < sizeof(AvtoInfo));

			if (ok)
			{
				PlayerInfo[targetid][pWorkshopKey] = amount;
				format(text, size, "Автомастерская: %i", amount);
			}
		}

		default:
		{
			format(text, size, "[Ошибка] Неизвестный номер параметра");

			return false;
		}
	}

	if (!ok)
	{
		format(text, size, "[Ошибка] Значение вне допустимого диапазона");
	}

	return ok;
}

flags:setstat(CMD_ADMIN_6)
cmd:setstat(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	extract params -> new player:targetid, stat, amount; else return Setstat_ShowUsage(playerid);

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new text[96];

	if (Setstat_Apply(targetid, stat, amount, text, sizeof text))
	{
		SendAdminActionToAdmins(playerid, "изменил параметр игрока (/setstat)");
		OnPlayerUpdateRL(targetid);
	}

	return SendClientMessage(playerid, COLOR_GRAD1, "%s", text);
}
