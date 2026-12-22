// commands: faction/members
#if defined _RLS_CMD_FACTION_MEMBERS_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_MEMBERS_INC

cmd:vipuninvite(playerid, params[])
{
	if (PlayerInfo[playerid][pMember] <= 0 || PlayerInfo[playerid][pDonateRank] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не состоите в организации");
	}

	if (PlayerInfo[playerid][pDonateRank] != 3)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У Вас нет статуса {FFA500}VIP GOLD");
	}

	PlayerInfo[playerid][pMember] = 0;
	PlayerInfo[playerid][pRank] = 0;
	PlayerInfo[playerid][pLeader] = 0;
	PlayerInfo[playerid][pJob] = 0;
	SetPlayerArmour(playerid, 0);
	SpawnPlayer(playerid);
	SendClientMessage(playerid, COLOR_BLUE, "Вы были уволены по собственному желанию!");
	SendClientMessage(playerid, COLOR_WHITE, "Перезайдите в игру!");
	DelayKick(playerid);

	return 1;
}

cmd:leaders(playerid, params[])
{
	static list[1024];

	new
				line[96];

	list[0] = EOS;

	foreach (new i : Player)
	{
		new leader = PlayerInfo[i][pLeader];

		if (IsPlayerNPC(i) || leader <= 0 || leader >= sizeof g_leader_title)
		{
			continue;
		}

		format(line, sizeof line, "%s: %s [%i]\n", g_leader_title[leader], PlayerInfo[i][pName], i);

		if (strlen(list) + strlen(line) >= sizeof list)
		{
			break;
		}

		strcat(list, line);
	}

	return Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Лидеры Онлайн:", list, "OK", "Отмена");
}

// audit cmd-migration: general commands, batch 23 - menus, hitman contracts, debts, animations
cmd:hinvite(playerid, params[])
{
	if (!Hitman_CanInvite(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не руководитель Агентства!");
	}

	Dialog_Open(playerid, Dialog:Dlg_HitmanInvite, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Приём в Агентство", "Введите ID игрока", "Выбор", "Отмена");

	return 1;
}

cmd:unhinvite(playerid, params[])
{
	if (!Hitman_CanUninvite(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не руководитель Агентства!");
	}

	Dialog_Open(playerid, Dialog:Dlg_HitmanUninvite, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Увольнение из Агентства", "Введите ID игрока", "Выбор", "Отмена");

	return 1;
}

flags:iinvite(CMD_FRAC(1) | CMD_FRAC(10) | CMD_FRAC(21))
cmd:iinvite(playerid, params[])
{
	new leader = PlayerInfo[playerid][pLeader];

	if (leader != 1 && leader != 10 && leader != 21)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не лидер LSPD/SFPD/LVPD");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /iinvite [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if ((PlayerInfo[targetid][pMember] != 3 && PlayerInfo[targetid][pMember] != 19) || PlayerInfo[targetid][pRank] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У человека нет 3 ранга в армии!");
	}

	new

		department[16];

	switch (leader)
	{
		case 1: strcat(department, "Полиция LSPD", sizeof department);
		case 10: strcat(department, "Полиция SFPD", sizeof department);
		case 21: strcat(department, "Полиция LVPD", sizeof department);
	}

	
	ChosenSkin[targetid] = 285;
	PlayerInfo[targetid][pMember] = PlayerInfo[playerid][pMember];
	PlayerInfo[targetid][pRank] = 1;
	PlayerInfo[targetid][pJob] = 0;
	PlayerInfo[targetid][pModel] = ChosenSkin[targetid];
	SendClientMessage(targetid, 0x6495EDFF, "Лидер %s пригласил Вас присоединиться к %s", PlayerInfo[playerid][pName], department);
	SendClientMessage(playerid, 0x6495EDFF, "Вы пригласили %s присоединиться к %s.", PlayerInfo[targetid][pName], department);
	Invite_ToSkinSelect(targetid);
	OnPlayerUpdateRL(targetid);

	return 1;
}

flags:demote(CMD_FRAC(2))
cmd:demote(playerid, params[])
{
	extract params -> new player:targetid, rank; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /demote [id] [ранг]");

	if (PlayerInfo[playerid][pRank] < 6)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Не достаточно полномочий!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return 1;
	}

	new faction = PlayerInfo[targetid][pMember];

	if (faction != 1 && faction != 3 && faction != 10 && faction != 19 && faction != 21)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Этот человек не армеец!");
	}

	if (rank < 1 || rank > 10)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1 и больше 10!");
	}



	PlayerInfo[targetid][pRank] = rank;
	SendClientMessage(targetid, 0x6495EDFF, "Вы были повышены до %i ранга Агентом FBI %s", rank, PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы повысили %s до %i ранга.", PlayerInfo[targetid][pName], rank);

	return 1;
}

cmd:duty(playerid, params[])
{
	if (PlayerInfo[playerid][pMember] != 11)
	{
		return 1;
	}

	if (!IsPlayerInRangeOfPoint(playerid, 10.0, -2029.7878, -116.4905, 1035.1719))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в автошколе!");
	}

	new
		
		text[96];

	duty[playerid] = duty[playerid] == 0 ? 1 : 0;
	format(text, sizeof text, duty[playerid] ? "Инструктор %s приступил(а) к работе" : "Инструктор %s завершил(а) рабочий день", PlayerInfo[playerid][pName]);
	ProxDetector(25.0, playerid, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

cmd:mduty(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 20)
	{
		return 1;
	}

	if (!IsATrashTruck(GetPlayerVehicleID(playerid)))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в мусоровозе!");
	}

	new rand = random(sizeof(trashRoutes));

	SendClientMessage(playerid, COLOR_LIGHTBLUE, "Следуйте к красному маячку на радаре для загрузки мусора!");
	Cp_Set(playerid, trashRoutes[rand][0], trashRoutes[rand][1], trashRoutes[rand][2], 8.0);
	CP[playerid] = 50;
	trashMoney[playerid] = 0;

	return 1;
}

// audit cmd-migration: general commands, batch 26 - faction and department chat

// Faction chat line template by faction and rank (format args: name, text)
enum E_TITLE
{
	ttDept, // 0 = family (/f), 1 = department (/d), 2 = faction radio (/r)
	ttFaction,
	ttRank, // 0 = used when the rank has no row
	ttText[48]
}

static const g_titles[][E_TITLE] =
{
	{0, 5, 0, "[F] Новицио %s: %s"},
	{0, 5, 1, "[F] Новицио %s: %s"},
	{0, 5, 2, "[F] Ассосиатоёр %s: %s"},
	{0, 5, 3, "[F] Сомбаттенте %s: %s"},
	{0, 5, 4, "[F] Солдато %s: %s"},
	{0, 5, 5, "[F] Боец %s: %s"},
	{0, 5, 6, "[F] Сотто-Капо %s: %s"},
	{0, 5, 7, "[F] Капо %s: %s"},
	{0, 5, 8, "[F] Младший Босс %s: %s"},
	{0, 5, 9, "[F] Консильери %s: %s"},
	{0, 5, 10, "[F] Дон %s: %s"},
	{0, 6, 0, "[F] Вакасю %s: %s"},
	{0, 6, 1, "[F] Вакасю %s: %s"},
	{0, 6, 2, "[F] Кёдай %s: %s"},
	{0, 6, 3, "[F] Сятейгасира %s: %s"},
	{0, 6, 4, "[F] Вакагасира %s: %s"},
	{0, 6, 5, "[F] Со-хобунтё %s: %s"},
	{0, 6, 6, "[F] Камбу %s: %s"},
	{0, 6, 7, "[F] Оядзи %s: %s"},
	{0, 6, 8, "[F] Сайко комон %s: %s"},
	{0, 6, 9, "[F] Оябун-кобун %s: %s"},
	{0, 6, 10, "[F] Кумитё %s: %s"},
	{0, 8, 0, "[F] Чипер %s: %s"},
	{0, 8, 1, "[F] Чипер %s: %s"},
	{0, 8, 2, "[F] Охранник %s: %s"},
	{0, 8, 3, "[F] Крупье %s: %s"},
	{0, 8, 4, "[F] Зам. директора %s: %s"},
	{0, 8, 5, "[F] Директор %s: %s"},
	{0, 9, 0, "[F] Стажер %s: %s"},
	{0, 9, 1, "[F] Стажер %s: %s"},
	{0, 9, 2, "[F] Фотограф %s: %s"},
	{0, 9, 3, "[F] Папарацци %s: %s"},
	{0, 9, 4, "[F] Журналист %s: %s"},
	{0, 9, 5, "[F] Редактор %s: %s"},
	{0, 9, 6, "[F] Главный редактор %s: %s"},
	{0, 11, 0, "[F] Стажёр %s: %s"},
	{0, 11, 1, "[F] Стажёр %s: %s"},
	{0, 11, 2, "[F] Экзаменатор %s: %s"},
	{0, 11, 3, "[F] Инструктор %s: %s"},
	{0, 11, 4, "[F] Координатор %s: %s"},
	{0, 11, 5, "[F] Мл. менеджер %s: %s"},
	{0, 11, 6, "[F] Старший менеджер %s: %s"},
	{0, 11, 7, "[F] Директор %s: %s"},
	{0, 11, 8, "[F] Управляющий %s: %s"},
	{0, 12, 0, "[F] Гун бр %s: %s"},
	{0, 12, 1, "[F] Блайд %s: %s"},
	{0, 12, 2, "[F] Младший Нига %s: %s"},
	{0, 12, 3, "[F] Крэкер  %s: %s"},
	{0, 12, 4, "[F] Гун бро %s: %s"},
	{0, 12, 5, "[F] Ап Бро %s: %s"},
	{0, 12, 6, "[F] Гангстер %s: %s"},
	{0, 12, 7, "[F] Федерал Блок %s: %s"},
	{0, 12, 8, "[F] Фолкс %s: %s"},
	{0, 12, 9, "[F] Райч Нига %s: %s"},
	{0, 12, 10, "[F] Биг Вилли %s: %s"},
	{0, 13, 0, "[F] Новато %s: %s"},
	{0, 13, 1, "[F] Новато %s: %s"},
	{0, 13, 2, "[F] Криминаль %s: %s"},
	{0, 13, 3, "[F] Сольдадо %s: %s"},
	{0, 13, 4, "[F] Эстимадо %s: %s"},
	{0, 13, 5, "[F] Амиго %s: %s"},
	{0, 13, 6, "[F] Ассасино %s: %s"},
	{0, 13, 7, "[F] Авторитарио %s: %s"},
	{0, 13, 8, "[F] Асесор %s: %s"},
	{0, 13, 9, "[F] Лидер V.E.G. %s: %s"},
	{0, 13, 10, "[F] Падрино %s: %s"},
	{0, 13, 11, "[F] Падре %s: %s"},
	{0, 14, 0, "[F] Шнырь %s: %s"},
	{0, 14, 1, "[F] Шнырь %s: %s"},
	{0, 14, 2, "[F] Фраер %s: %s"},
	{0, 14, 3, "[F] Вышибала %s: %s"},
	{0, 14, 4, "[F] Жиган %s: %s"},
	{0, 14, 5, "[F] Вор %s: %s"},
	{0, 14, 6, "[F] Смотрящий %s: %s"},
	{0, 14, 7, "[F] Авторитет %s: %s"},
	{0, 14, 8, "[F] Вор в законе %s: %s"},
	{0, 15, 0, "[F] Плэйя %s: %s"},
	{0, 15, 1, "[F] Плэйя %s: %s"},
	{0, 15, 2, "[F] Хастла %s: %s"},
	{0, 15, 3, "[F] Килла %s: %s"},
	{0, 15, 4, "[F] Юонг %s: %s"},
	{0, 15, 5, "[F] Гангста %s: %s"},
	{0, 15, 6, "[F] О.Г. %s: %s"},
	{0, 15, 7, "[F] Мобста %s: %s"},
	{0, 15, 8, "[F] Де Кинг %s: %s"},
	{0, 15, 9, "[F] Легенд %s: %s"},
	{0, 15, 10, "[F] Мэд Дог %s: %s"},
	{0, 16, 0, "[F] Стажер %s: %s"},
	{0, 16, 1, "[F] Стажер %s: %s"},
	{0, 16, 2, "[F] Фотограф %s: %s"},
	{0, 16, 3, "[F] Папарацци %s: %s"},
	{0, 16, 4, "[F] Журналист %s: %s"},
	{0, 16, 5, "[F] Редактор %s: %s"},
	{0, 16, 6, "[F] Главный редактор %s: %s"},
	{0, 17, 0, "[F] Перро %s: %s"},
	{0, 17, 1, "[F] Перро %s: %s"},
	{0, 17, 2, "[F] Тирадор %s: %s"},
	{0, 17, 3, "[F] Геттор %s: %s"},
	{0, 17, 4, "[F] Лас Геррас %s: %s"},
	{0, 17, 5, "[F] Мирандо %s: %s"},
	{0, 17, 6, "[F] Сабио %s: %s"},
	{0, 17, 7, "[F] Инвасор %s: %s"},
	{0, 17, 8, "[F] Тесосеро %s: %s"},
	{0, 17, 9, "[F] Нестро %s: %s"},
	{0, 17, 10, "[F] Падре %s: %s"},
	{0, 18, 0, "[F] Новато %s: %s"},
	{0, 18, 1, "[F] Новато %s: %s"},
	{0, 18, 2, "[F] Ладрон %s: %s"},
	{0, 18, 3, "[F] Амиго  %s: %s"},
	{0, 18, 4, "[F] Мачо %s: %s"},
	{0, 18, 5, "[F] Джуниор %s: %s"},
	{0, 18, 6, "[F] Эрмано %s: %s"},
	{0, 18, 7, "[F] Бандидо %s: %s"},
	{0, 18, 8, "[F] Ауторидад %s: %s"},
	{0, 18, 9, "[F] Аджунто %s: %s"},
	{0, 18, 10, "[F] Падре %s: %s"},
	{0, 20, 0, "[F] Стажер %s: %s"},
	{0, 20, 1, "[F] Стажер %s: %s"},
	{0, 20, 2, "[F] Фотограф %s: %s"},
	{0, 20, 3, "[F] Папарацци %s: %s"},
	{0, 20, 4, "[F] Журналист %s: %s"},
	{0, 20, 5, "[F] Редактор %s: %s"},
	{0, 20, 6, "[F] Главный редактор %s: %s"},
	{0, 23, 0, "[F] Ученик %s: %s"},
	{0, 23, 1, "[F] Ученик %s: %s"},
	{0, 23, 2, "[F] Мясник %s: %s"},
	{0, 23, 3, "[F] Киллер %s: %s"},
	{0, 23, 4, "[F] Агент %s: %s"},
	{0, 23, 5, "[F] Спец. агент %s: %s"},
	{0, 23, 6, "[F] Тихий убийца %s: %s"},
	{0, 23, 7, "[F] Убийца-одиночка %s: %s"},
	{0, 23, 8, "[F] Серийный убийца %s: %s"},
	{0, 23, 9, "[F] Тестер %s: %s"},
	{0, 23, 10, "[F] Профессионал %s: %s"},
	{0, 23, 11, "[F] Зам. директора %s: %s"},
	{0, 23, 12, "[F] Директор %s: %s"},
	{0, 24, 0, "[F] Изгой %s: %s"},
	{0, 24, 1, "[F] Изгой %s: %s"},
	{0, 24, 2, "[F] Новичок %s: %s"},
	{0, 24, 3, "[F] Водила %s: %s"},
	{0, 24, 4, "[F] Стритрейсер %s: %s"},
	{0, 24, 5, "[F] Опытный Стритрейсер %s: %s"},
	{0, 24, 6, "[F] Профессионал %s: %s"},
	{0, 24, 7, "[F] Тренер %s: %s"},
	{0, 24, 8, "[F] Король драга %s: %s"},
	{0, 24, 9, "[F] Король дрифта %s: %s"},
	{0, 24, 10, "[F] Король улиц %s: %s"},
	{1, 1, 0, "[LSPD] Кадет %s: %s"},
	{1, 1, 1, "[LSPD] Кадет %s: %s"},
	{1, 1, 2, "[LSPD] Офицер %s: %s"},
	{1, 1, 3, "[LSPD] Мл. Сержант %s: %s"},
	{1, 1, 4, "[LSPD] Сержант %s: %s"},
	{1, 1, 5, "[LSPD] Ст. Сержант %s: %s"},
	{1, 1, 6, "[LSPD] Прапорщик %s: %s"},
	{1, 1, 7, "[LSPD] Ст. Прапорщик %s: %s"},
	{1, 1, 8, "[LSPD] Мл. Лейтенант %s: %s"},
	{1, 1, 9, "[LSPD] Лейтенант %s: %s"},
	{1, 1, 10, "[LSPD] Ст. Лейтенант %s: %s"},
	{1, 1, 11, "[LSPD] Капитан %s: %s"},
	{1, 1, 12, "[LSPD] Майор %s: %s"},
	{1, 1, 13, "[LSPD] Подполковник %s: %s."},
	{1, 1, 14, "[LSPD] Полковник %s: %s"},
	{1, 1, 15, "[LSPD] Шериф %s: %s"},
	{1, 2, 0, "[ФБР] Стажёр %s: %s"},
	{1, 2, 1, "[FBI] Стажёр %s: %s"},
	{1, 2, 2, "[FBI] Агент %s: %s"},
	{1, 2, 3, "[FBI] Старший агент %s: %s"},
	{1, 2, 4, "[FBI] Специальный агент %s: %s"},
	{1, 2, 5, "[FBI] Начальник секции %s: %s"},
	{1, 2, 6, "[FBI] Инспектор %s: %s"},
	{1, 2, 7, "[FBI] Зам. директора %s: %s"},
	{1, 2, 8, "[FBI] Директор %s: %s"},
	{1, 3, 0, "[Авианосец] Рядовой %s: %s"},
	{1, 3, 1, "[Авианосец] Рядовой %s: %s"},
	{1, 3, 2, "[Авианосец] Ефрейтор %s: %s"},
	{1, 3, 3, "[Авианосец] Мл.сержант %s: %s"},
	{1, 3, 4, "[Авианосец] Сержант %s: %s"},
	{1, 3, 5, "[Авианосец] Ст.сержант %s: %s"},
	{1, 3, 6, "[Авианосец] Старшина %s: %s"},
	{1, 3, 7, "[Авианосец] Прапорщик %s: %s"},
	{1, 3, 8, "[Авианосец] Ст.прапорщик %s: %s"},
	{1, 3, 9, "[Авианосец] Мл.лейтенант %s: %s"},
	{1, 3, 10, "[Авианосец] Лейтенант %s: %s"},
	{1, 3, 11, "[Авианосец] Ст.лейтенант %s: %s"},
	{1, 3, 12, "[Авианосец] Капитан %s: %s"},
	{1, 3, 13, "[Авианосец] Майор %s: %s"},
	{1, 3, 14, "[Авианосец] Подполковник %s: %s"},
	{1, 3, 15, "[Авианосец] Полковник %s: %s"},
	{1, 3, 16, "[Авианосец] Генерал %s: %s"},
	{1, 4, 0, "[МЧС LS] Интерн %s: %s"},
	{1, 4, 1, "[МЧС SF] Интерн %s: %s"},
	{1, 4, 2, "[МЧС SF] Санитар %s: %s. "},
	{1, 4, 3, "[МЧС SF] Мед.брат %s: %s. "},
	{1, 4, 4, "[МЧС SF] Нарколог %s: %s"},
	{1, 4, 5, "[МЧС SF] Психолог %s: %s"},
	{1, 4, 6, "[МЧС SF] Хирург %s: %s"},
	{1, 4, 7, "[МЧС SF] Зам.Глав.Врача %s: %s"},
	{1, 4, 8, "[МЧС SF] Глав.Врач %s: %s"},
	{1, 7, 0, "[Мэрия] Секретарь %s: %s"},
	{1, 7, 1, "[Мэрия] Секретарь %s: %s"},
	{1, 7, 2, "[Мэрия] Адвокат %s: %s"},
	{1, 7, 3, "[Мэрия] Охранник %s: %s"},
	{1, 7, 4, "[Мэрия] Начальник Охраны %s: %s"},
	{1, 7, 5, "[Мэрия] Зам. мэра %s: %s"},
	{1, 7, 6, "[Мэрия] Мэр %s: %s"},
	{1, 10, 0, "[SFPD] Кадет %s: %s"},
	{1, 10, 1, "[SFPD] Кадет %s: %s"},
	{1, 10, 2, "[SFPD] Офицер %s: %s"},
	{1, 10, 3, "[SFPD] Мл. Сержант %s: %s"},
	{1, 10, 4, "[SFPD] Сержант %s: %s"},
	{1, 10, 5, "[SFPD] Ст. Сержант %s: %s"},
	{1, 10, 6, "[SFPD] Прапорщик %s: %s"},
	{1, 10, 7, "[SFPD] Ст. Прапорщик %s: %s"},
	{1, 10, 8, "[SFPD] Мл. Лейтенант %s: %s"},
	{1, 10, 9, "[SFPD] Лейтенант %s: %s"},
	{1, 10, 10, "[SFPD] Ст. Лейтенант %s: %s"},
	{1, 10, 11, "[SFPD] Капитан %s: %s"},
	{1, 10, 12, "[SFPD] Майор %s: %s"},
	{1, 10, 13, "[SFPD] Подполковник %s: %s."},
	{1, 10, 14, "[SFPD] Полковник %s: %s"},
	{1, 10, 15, "[SFPD] Шериф %s: %s"},
	{1, 19, 0, "[Зона 51] Рядовой %s: %s"},
	{1, 19, 1, "[Зона 51] Рядовой %s: %s"},
	{1, 19, 2, "[Зона 51] Ефрейтор %s: %s"},
	{1, 19, 3, "[Зона 51] Мл.сержант %s: %s"},
	{1, 19, 4, "[Зона 51] Сержант %s: %s"},
	{1, 19, 5, "[Зона 51] Ст.сержант %s: %s"},
	{1, 19, 6, "[Зона 51] Старшина %s: %s"},
	{1, 19, 7, "[Зона 51] Прапорщик %s: %s"},
	{1, 19, 8, "[Зона 51] Ст.прапорщик %s: %s"},
	{1, 19, 9, "[Зона 51] Мл.лейтенант %s: %s"},
	{1, 19, 10, "[Зона 51] Лейтенант %s: %s"},
	{1, 19, 11, "[Зона 51] Ст.лейтенант %s: %s"},
	{1, 19, 12, "[Зона 51] Капитан %s: %s"},
	{1, 19, 13, "[Зона 51] Майор %s: %s"},
	{1, 19, 14, "[Зона 51] Подполковник %s: %s"},
	{1, 19, 15, "[Зона 51] Полковник %s: %s"},
	{1, 19, 16, "[Зона 51] Генерал %s: %s"},
	{1, 21, 0, "[LVPD] Кадет %s: %s"},
	{1, 21, 1, "[LVPD] Кадет %s: %s"},
	{1, 21, 2, "[LVPD] Офицер %s: %s"},
	{1, 21, 3, "[LVPD] Мл. Сержант %s: %s"},
	{1, 21, 4, "[LVPD] Сержант %s: %s"},
	{1, 21, 5, "[LVPD] Ст. Сержант %s: %s"},
	{1, 21, 6, "[LVPD] Прапорщик %s: %s"},
	{1, 21, 7, "[LVPD] Ст. Прапорщик %s: %s"},
	{1, 21, 8, "[LVPD] Мл. Лейтенант %s: %s"},
	{1, 21, 9, "[LVPD] Лейтенант %s: %s"},
	{1, 21, 10, "[LVPD] Ст. Лейтенант %s: %s"},
	{1, 21, 11, "[LVPD] Капитан %s: %s"},
	{1, 21, 12, "[LVPD] Майор %s: %s"},
	{1, 21, 13, "[LVPD] Подполковник %s: %s."},
	{1, 21, 14, "[LVPD] Полковник %s: %s"},
	{1, 21, 15, "[LVPD] Шериф %s: %s"},
	{1, 22, 0, "[МЧС LS] Интерн %s: %s"},
	{1, 22, 1, "[МЧС LS] Интерн %s: %s"},
	{1, 22, 2, "[МЧС LS] Санитар %s: %s. "},
	{1, 22, 3, "[МЧС LS] Мед.брат %s: %s. "},
	{1, 22, 4, "[МЧС LS] Нарколог %s: %s"},
	{1, 22, 5, "[МЧС LS] Психолог %s: %s"},
	{1, 22, 6, "[МЧС LS] Хирург %s: %s"},
	{1, 22, 7, "[МЧС LS] Зам.Глав.Врача %s: %s"},
	{1, 22, 8, "[МЧС LS] Глав.Врач %s: %s"},
	{2, 1, 0, "[R] Кадет %s: %s"},
	{2, 1, 1, "[R] Кадет %s: %s"},
	{2, 1, 2, "[R] Офицер %s: %s"},
	{2, 1, 3, "[R] Мл. Сержант %s: %s"},
	{2, 1, 4, "[R] Сержант %s: %s"},
	{2, 1, 5, "[R] Ст. Сержант %s: %s"},
	{2, 1, 6, "[R] Прапорщик %s: %s"},
	{2, 1, 7, "[R] Ст. Прапорщик %s: %s"},
	{2, 1, 8, "[R] Мл. Лейтенант %s: %s"},
	{2, 1, 9, "[R] Лейтенант %s: %s"},
	{2, 1, 10, "[R] Ст. Лейтенант %s: %s"},
	{2, 1, 11, "[R] Капитан %s: %s"},
	{2, 1, 12, "[R] Майор %s: %s"},
	{2, 1, 13, "[R] Подполковник %s: %s."},
	{2, 1, 14, "[R] Полковник %s: %s"},
	{2, 1, 15, "[R] Шериф %s: %s"},
	{2, 2, 0, "[R] Стажёр %s: %s"},
	{2, 2, 1, "[R] Стажёр %s: %s"},
	{2, 2, 2, "[R] Агент %s: %s"},
	{2, 2, 3, "[R] Старший агент %s: %s"},
	{2, 2, 4, "[R] Специальный агент %s: %s"},
	{2, 2, 5, "[R] Начальник секции %s: %s"},
	{2, 2, 6, "[R] Инспектор %s: %s"},
	{2, 2, 7, "[R] Зам. директора %s: %s"},
	{2, 2, 8, "[R] Директор %s: %s"},
	{2, 3, 0, "[R] Рядовой %s: %s"},
	{2, 3, 1, "[R] Юнга %s: %s"},
	{2, 3, 2, "[R] Матрос %s: %s"},
	{2, 3, 3, "[R] Ст. Матрос %s: %s"},
	{2, 3, 4, "[R] Старшина %s: %s"},
	{2, 3, 5, "[R] Гл. Старшина %s: %s"},
	{2, 3, 6, "[R] Боцман %s: %s"},
	{2, 3, 7, "[R] Прапорщик %s: %s"},
	{2, 3, 8, "[R] Мичман %s: %s"},
	{2, 3, 9, "[R] Ст. Мичман %s: %s"},
	{2, 3, 10, "[R] Мл. Лейтенант %s: %s"},
	{2, 3, 11, "[R] Лейтенант %s: %s"},
	{2, 3, 12, "[R] Ст. Лейтенант %s: %s"},
	{2, 3, 13, "[R] Капитан-лейтенант %s: %s"},
	{2, 3, 14, "[R] Контр-адмирал %s: %s"},
	{2, 3, 15, "[R] Вице-адмирал %s: %s"},
	{2, 3, 16, "[R] Адмирал %s: %s"},
	{2, 4, 0, "[R] Интерн %s: %s"},
	{2, 4, 1, "[R] Интерн %s: %s"},
	{2, 4, 2, "[R] Санитар %s: %s."},
	{2, 4, 3, "[R] Мед.брат %s: %s."},
	{2, 4, 4, "[R] Нарколог %s: %s"},
	{2, 4, 5, "[R] Психолог %s: %s"},
	{2, 4, 6, "[R] Хирург %s: %s"},
	{2, 4, 7, "[R] Зам.Глав.Врача %s: %s"},
	{2, 4, 8, "[R] Глав. Врач %s: %s"},
	{2, 7, 0, "[R] Секретарь %s: %s"},
	{2, 7, 1, "[R] Секретарь %s: %s"},
	{2, 7, 2, "[R] Адвокат %s: %s"},
	{2, 7, 3, "[R] Охранник %s: %s"},
	{2, 7, 4, "[R] Начальник охраны %s: %s"},
	{2, 7, 5, "[R] Зам. мэра %s: %s"},
	{2, 7, 6, "[R] Мэр %s: %s"},
	{2, 10, 0, "[R] Кадет %s: %s"},
	{2, 10, 1, "[R] Кадет %s: %s"},
	{2, 10, 2, "[R] Офицер %s: %s"},
	{2, 10, 3, "[R] Мл. Сержант %s: %s"},
	{2, 10, 4, "[R] Сержант %s: %s"},
	{2, 10, 5, "[R] Ст. Сержант %s: %s"},
	{2, 10, 6, "[R] Прапорщик %s: %s"},
	{2, 10, 7, "[R] Ст. Прапорщик %s: %s"},
	{2, 10, 8, "[R] Мл. Лейтенант %s: %s"},
	{2, 10, 9, "[R] Лейтенант %s: %s"},
	{2, 10, 10, "[R] Ст. Лейтенант %s: %s"},
	{2, 10, 11, "[R] Капитан %s: %s"},
	{2, 10, 12, "[R] Майор %s: %s"},
	{2, 10, 13, "[R] Подполковник %s: %s."},
	{2, 10, 14, "[R] Полковник %s: %s"},
	{2, 10, 15, "[R] Шериф %s: %s"},
	{2, 19, 0, "[R] Рядовой %s: %s"},
	{2, 19, 1, "[R] Рядовой %s: %s"},
	{2, 19, 2, "[R] Ефрейтор %s: %s"},
	{2, 19, 3, "[R] Младший сержант %s: %s"},
	{2, 19, 4, "[R] Сержант %s: %s"},
	{2, 19, 5, "[R] Старший сержант %s: %s"},
	{2, 19, 6, "[R] Старшина %s: %s"},
	{2, 19, 7, "[R] Прапорщик %s: %s"},
	{2, 19, 8, "[R] Старший прапорщик %s: %s"},
	{2, 19, 9, "[R] Младший лейтенант %s: %s"},
	{2, 19, 10, "[R] Лейтенант %s: %s"},
	{2, 19, 11, "[R] Старший лейтенант %s: %s"},
	{2, 19, 12, "[R] Капитан %s: %s"},
	{2, 19, 13, "[R] Майор %s: %s"},
	{2, 19, 14, "[R] Подполковник %s: %s"},
	{2, 19, 15, "[R] Полковник %s: %s"},
	{2, 19, 16, "[R] Генерал %s: %s"},
	{2, 21, 0, "[R] Кадет %s: %s"},
	{2, 21, 1, "[R] Кадет %s: %s"},
	{2, 21, 2, "[R] Офицер %s: %s"},
	{2, 21, 3, "[R] Мл. Сержант %s: %s"},
	{2, 21, 4, "[R] Сержант %s: %s"},
	{2, 21, 5, "[R] Ст. Сержант %s: %s"},
	{2, 21, 6, "[R] Прапорщик %s: %s"},
	{2, 21, 7, "[R] Ст. Прапорщик %s: %s"},
	{2, 21, 8, "[R] Мл. Лейтенант %s: %s"},
	{2, 21, 9, "[R] Лейтенант %s: %s"},
	{2, 21, 10, "[R] Ст. Лейтенант %s: %s"},
	{2, 21, 11, "[R] Капитан %s: %s"},
	{2, 21, 12, "[R] Майор %s: %s"},
	{2, 21, 13, "[R] Подполковник %s: %s."},
	{2, 21, 14, "[R] Полковник %s: %s"},
	{2, 21, 15, "[R] Шериф %s: %s"},
	{2, 22, 0, "[R] Интерн %s: %s"},
	{2, 22, 1, "[R] Интерн %s: %s"},
	{2, 22, 2, "[R] Санитар %s: %s."},
	{2, 22, 3, "[R] Мед.брат %s: %s."},
	{2, 22, 4, "[R] Нарколог %s: %s"},
	{2, 22, 5, "[R] Психолог %s: %s"},
	{2, 22, 6, "[R] Хирург %s: %s"},
	{2, 22, 7, "[R] Зам.Глав.Врача %s: %s"},
	{2, 22, 8, "[R] Глав. Врач %s: %s"}
};

// Chat prefix template of a faction rank ("[F] Rank %s: %s"); false when the faction has no row at all
static Title_Find(dept, faction, rank, out[], size)
{
	new fallback = -1;

	out[0] = EOS;

	for (new i = 0; i < sizeof g_titles; i++)
	{
		if (g_titles[i][ttDept] != dept || g_titles[i][ttFaction] != faction)
		{
			continue;
		}

		if (g_titles[i][ttRank] == rank && rank != 0)
		{
			strmid(out, g_titles[i][ttText], 0, strlen(g_titles[i][ttText]), size);

			return true;
		}

		if (g_titles[i][ttRank] == 0)
		{
			fallback = i;
		}
	}

	if (fallback != -1)
	{
		strmid(out, g_titles[fallback][ttText], 0, strlen(g_titles[fallback][ttText]), size);
	}

	return out[0] != EOS;
}

static Family_Title(faction, rank, out[], size)
{
	return Title_Find(0, faction, rank, out, size);
}

static Dept_Title(faction, rank, out[], size)
{
	return Title_Find(1, faction, rank, out, size);
}


// Department radio line template by faction and rank (format args: name, text)

alias:family("f")
cmd:family(playerid, params[])
{
	if (PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас бан чата!");
	}

	if (gagged[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас кляп, вы не можете говорить!");
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/f)amily [текст]");
	}

	if (Flood[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "Не флуди!");
	}

	new faction = PlayerInfo[playerid][pMember];

	if (faction < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Вы не член какой-либо фракции!");
	}

	if (faction == 11 && duty[playerid] == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вам нужно начать рабочий день в автошколе!");
	}

	new
		template[48],
		result[96],
		text[192];

	Flood[playerid] = 4;

	if (!Family_Title(faction, PlayerInfo[playerid][pRank], template, sizeof template))
	{
		return 1;
	}

	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, template, PlayerInfo[playerid][pName], result);
	SendFamilyMessage(faction, TEAM_AZTECAS_COLOR, text);

	return 1;
}

alias:departments("d")
cmd:departments(playerid, params[])
{
	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/d)epartments [текст]");
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		new text[64];

		format(text, sizeof text, "У Вас бан чата! До снятия: %i секунд(ы)", PlayerInfo[playerid][pMuteTime]);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "%s", text);
	}

	if (PlayerInfo[playerid][pRank] < 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены писать в депортамент!");
	}

	if (!dchat)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Сообщение можно отправить через 30 секунд!");
	}

	new
		template[48],
		result[96],
		text[192];

	if (!Dept_Title(PlayerInfo[playerid][pMember], PlayerInfo[playerid][pRank], template, sizeof template))
	{
		return 1;
	}

	SetTimer("Dchat_Enable", dtimer, false);
	dchat = 0;
	
	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, template, PlayerInfo[playerid][pName], result);
	SendTeamMessage(COLOR_ALLDEPT, text);
	format(text, sizeof text, "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
	ProxDetector(5.0, playerid, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

// Faction radio of the state organisations; /radio is the car radio
cmd:r(playerid, params[])
{
	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /r [текст]");
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас бан чата!");
	}

	if (gagged[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас кляп, вы не можете говорить!");
	}

	if (Flood[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "Не флуди!");
	}

	new
		faction = PlayerInfo[playerid][pMember],
		template[48],
		result[64],
		text[144];

	if (!Title_Find(2, faction, PlayerInfo[playerid][pRank], template, sizeof template))
	{
		faction = PlayerInfo[playerid][pLeader];

		if (!Title_Find(2, faction, PlayerInfo[playerid][pRank], template, sizeof template))
		{
			return SendClientMessage(playerid, COLOR_GRAD2, "У вашей организации нет рации!");
		}
	}

	Flood[playerid] = 4;

	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, template, PlayerInfo[playerid][pName], result);
	SendRadioMessage(faction, TEAM_BLUE_COLOR, text);
	format(text, sizeof text, "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
	ProxDetector(5.0, playerid, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

#define INVITE_FACTION_FBI (2)

// Row of the faction the player may invite for (leader, or member of the required rank); -1 when none
static Invite_Row(playerid)
{
	for (new i; i < sizeof(g_invite_rows); i++)
	{
		if (PlayerInfo[playerid][pLeader] == g_invite_rows[i][inviteFaction] ||
			(PlayerInfo[playerid][pMember] == g_invite_rows[i][inviteFaction] && PlayerInfo[playerid][pRank] == g_invite_rows[i][inviteRank]))
		{
			return i;
		}
	}

	return -1;
}

cmd:invite(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /invite [id]");

	return Faction_Invite(playerid, targetid);
}

// /hinvite: the leader of the Agency or its member of the top rank
stock bool:Hitman_CanInvite(playerid)
{
	new row = Invite_Row(playerid);

	return row != -1 && g_invite_rows[row][inviteFaction] == FACTION_HITMAN;
}

// Checks the target and sends the invitation dialog (/invite, /hinvite)
stock Faction_Invite(playerid, targetid)
{
	new row = Invite_Row(playerid);

	if (row == -1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок в машине!");
	}

	if (PlayerInfo[targetid][pBusinessKey] != NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок бизнесмен!");
	}

	if (PlayerInfo[targetid][pWorkshopKey] != NO_WORKSHOP)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок владеет автомастерской!");
	}

	if (PlayerInfo[targetid][pLevel] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Приём возможен с 1 lvl");
	}

	if (PlayerInfo[targetid][pMember] != 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок уже где то состоит");
	}

	if (g_invite_rows[row][inviteFaction] == INVITE_FACTION_FBI && PlayerInfo[targetid][pMilitaryId] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не служил в армии");
	}

	if (PlayerInfo[targetid][pWarns] >= 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У игрока Warn.");
	}

	new

		dialog[160];

	
	InviteSkin[targetid] = g_invite_rows[row][inviteSkin];
	InviteOffer[targetid] = PlayerInfo[playerid][pMember];
	SendClientMessage(playerid, COLOR_BLUE, "Вы пригласили %s присоединится к %s.", PlayerInfo[targetid][pName], g_invite_rows[row][inviteName]);
	format(dialog, sizeof dialog, "%s приглашает Вас присоединиться к %s\n- Вы согласны?", PlayerInfo[playerid][pName], g_invite_rows[row][inviteName]);
	Dialog_Open(targetid, Dialog:Dlg_FactionInvite, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Приглашение", dialog, "Да", "Нет");

	return 1;
}

static bool:Uninvite_Allowed(playerid, faction)
{
	if (PlayerInfo[playerid][pLeader] >= 1 && PlayerInfo[playerid][pLeader] == faction)
	{
		return true;
	}

	if (PlayerInfo[playerid][pMember] != faction)
	{
		return false;
	}

	for (new i; i < sizeof(g_uninvite_rank); i++)
	{
		if (g_uninvite_rank[i][0] == faction)
		{
			return PlayerInfo[playerid][pRank] >= g_uninvite_rank[i][1];
		}
	}

	return false;
}

cmd:uninvite(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /uninvite [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	if (PlayerInfo[playerid][pMember] < 1 && PlayerInfo[playerid][pLeader] < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");
	}

	new faction = PlayerInfo[targetid][pMember];

	if (faction <= 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Этот человек не в вашей фракции!");
	}

	if (!Uninvite_Allowed(playerid, faction))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Этот человек не в вашей фракции!");
	}

	if (PlayerInfo[targetid][pLeader] >= 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали ID лидера");
	}

	// a member cannot fire a colleague of the same or a higher rank (the leader of the faction can fire anyone)
	if (PlayerInfo[playerid][pLeader] < 1 && PlayerInfo[targetid][pRank] >= PlayerInfo[playerid][pRank])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя уволить сотрудника равного или старшего ранга");
	}

	return Faction_Dismiss(playerid, targetid);
}

// /unhinvite: whoever may use /uninvite for the Agency, and the rcon admin
stock bool:Hitman_CanUninvite(playerid)
{
	return IsPlayerAdmin(playerid) || Uninvite_Allowed(playerid, FACTION_HITMAN);
}

// Takes the target out of the faction; the rights are checked by the caller
stock Faction_Dismiss(playerid, targetid)
{
	if (PlayerInfo[targetid][pMember] == FACTION_HITMAN)
	{
		Hit_Release(targetid);
		ConnectedToPC[targetid] = 0;
	}

	Weapons_Reset(targetid);
	ResetPlayerWeapons(targetid);
	SendClientMessage(targetid, 0x6495EDFF, "Вы уволены из организации %s.", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы выгнали %s из организации", PlayerInfo[targetid][pName]);
	PlayerInfo[targetid][pMember] = 0;
	PlayerInfo[targetid][pRank] = 0;
	PlayerInfo[targetid][pLeader] = 0;
	PlayerInfo[targetid][pJob] = 0;
	SetPlayerArmour(targetid, 0);
	SpawnPlayer(targetid);

	return 1;
}

cmd:giverank(playerid, params[])
{
	extract params -> new player:targetid, rank; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /giverank [id] [ранг]");

	new
		faction = PlayerInfo[playerid][pMember],
		cap;

	for (new i; i < sizeof(g_rank_cap); i++)
	{
		if (g_rank_cap[i][0] == faction)
		{
			cap = g_rank_cap[i][1];

			break;
		}
	}

	if (cap == 0 || PlayerInfo[playerid][pRank] < cap)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете повышать/понижать");
	}

	new text[96];

	if (rank < 1 || rank > cap)
	{
		format(text, sizeof text, "Нельзя меньше 1 и больше %i!", cap);

		return SendClientMessage(playerid, COLOR_GREY, "%s", text);
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	if (PlayerInfo[targetid][pMember] != faction)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Данный игрок не в вашей фракции!");
	}

	if (PlayerInfo[targetid][pLeader] >= 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали ID лидера");
	}

	// ranks of colleagues who are equal to or above the caller cannot be changed
	if (PlayerInfo[playerid][pLeader] < 1 && PlayerInfo[targetid][pRank] >= PlayerInfo[playerid][pRank])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя менять ранг сотрудника равного или старшего ранга");
	}

	PlayerInfo[targetid][pRank] = rank;
	SendClientMessage(targetid, 0x6495EDFF, "Вы были повышены до %i ранга %s", rank, PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы повысили %s до %i ранга.", PlayerInfo[targetid][pName], rank);

	return 1;
}
