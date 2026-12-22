// commands: faction/news
#if defined _RLS_CMD_FACTION_NEWS_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_NEWS_INC

flags:newsbank(CMD_FRAC(9) | CMD_FRAC(16) | CMD_FRAC(20))
cmd:newsbank(playerid, params[])
{
	return Bank_Show(playerid, false);
}

flags:newswithdraw(CMD_FRAC(9) | CMD_FRAC(16) | CMD_FRAC(20))
cmd:newswithdraw(playerid, params[])
{
	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /newswithdraw [количество]");

	return Bank_Withdraw(playerid, amount);
}

flags:yes(CMD_FRAC_NEWS)
cmd:yes(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /yes [id]");

	new member = PlayerInfo[playerid][pMember];

	if (member != 9 && member != 16 && member != 20)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if (!IsPlayerConnected(targetid) || studioCall[targetid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Этот человек не звонил в студию!");
	}


	
	if (Tel[targetid] == 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот человек уже в эфире!");
	}

	SendClientMessage(playerid, COLOR_WHITE, "Вы приняли звонок от %s", PlayerInfo[targetid][pName]);
	Tel[targetid] = 1;
	SendClientMessage(targetid, COLOR_YELLOW, "Вы попали в студию, говорите...");
	// every studio has its own price
	new price = member == 16 ? smsPriceLs : (member == 9 ? smsPriceSf : smsPriceLv);

	PlayerInfo[targetid][pPhoneBalance] -= price;

	switch (member)
	{
		case 16:
		{
			TalkingLivels[targetid] = 1;
			FracBank[0][fLsnews] += price;
		}

		case 9:
		{
			TalkingLive[targetid] = 1;
			FracBank[0][fSfnews] += price;
		}

		case 20:
		{
			TalkingLivelv[targetid] = 1;
			FracBank[0][fLvnews] += price;
		}
	}

	return 1;
}

flags:off(CMD_FRAC_NEWS)
cmd:off(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /off [id]");

	new member = PlayerInfo[playerid][pMember];

	if (member != 9 && member != 16 && member != 20)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if (!IsPlayerConnected(targetid) || studioCall[targetid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Этот человек не звонил в студию!");
	}


	
	SendClientMessage(playerid, COLOR_BLUE, "Вы завершили звонок от %s", PlayerInfo[targetid][pName]);
	SetPlayerSpecialAction(targetid, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
	SendClientMessage(targetid, COLOR_YELLOW, "Звонок завершён...");
	studioCall[targetid] = 0;
	Tel[targetid] = 255;

	switch (member)
	{
		case 16: TalkingLivels[targetid] = LIVE_NONE;
		case 9: TalkingLive[targetid] = LIVE_NONE;
		case 20: TalkingLivelv[targetid] = LIVE_NONE;
	}

	return 1;
}

flags:editad(CMD_FRAC_NEWS)
cmd:editad(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /editad [id]");

	new member = PlayerInfo[playerid][pMember];

	if (member != 9 && member != 16 && member != 20)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if (!IsPlayerConnected(targetid) || adText[targetid][0] == EOS)
	{
		return SendClientMessage(playerid, -1, "Человек не подавал объявление");
	}

	if (adNewsroom[targetid] != member)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Человек не писал в вашу редакцию");
	}

	new
		
		msg[256],
		dialog[MAX_FUNCTION_NAME],
		caption[40];

	switch (member)
	{
		case 16:
		{
			dialog = "Dlg_AdEditLs";
			caption = "Редактор объявлений [11888]";
		}

		case 9:
		{
			dialog = "Dlg_AdEditSf";
			caption = "Редактор объявлений [11555]";
		}

		default:
		{
			dialog = "Dlg_AdEditSf"; // legacy: LV shares the SF dialog
			caption = "Редактор объявлений [11666]";
		}
	}

	format(msg, sizeof msg, "%s \nПрислал(а): %s", adText[targetid], PlayerInfo[targetid][pName]);
	adEditTarget[playerid] = targetid;
	Dialog_Open(playerid, dialog, DIALOG_STYLE:DIALOG_STYLE_INPUT, caption, msg, "Ок", "<< Назад");
	adText[targetid][0] = EOS;

	return 1;
}

flags:camera(CMD_FRAC(19) | CMD_FRAC(20) | CMD_FRAC(21) | CMD_FRAC(22) | CMD_FRAC(23))
cmd:camera(playerid, params[])
{
	if (!PlayerToPoint(2.0, playerid, 212.2816, 1812.2374, 21.8672))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не у точки наблюдения");
	}

	return Dialog_Open(playerid, Dialog:Dlg_CameraPick, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выберите камеру", "Сектор - 1\nСектор - 2\nСектор - 3\nСектор - 4", "Выбрать", "Закрыть");
}

flags:cameraoff(CMD_FRAC(19) | CMD_FRAC(20) | CMD_FRAC(21) | CMD_FRAC(22) | CMD_FRAC(23)) // the same factions as /camera
cmd:cameraoff(playerid, params[])
{
	SetCameraBehindPlayer(playerid);

	return TogglePlayerControllable(playerid, true);
}

flags:n(CMD_FRAC(9) | CMD_FRAC(16) | CMD_FRAC(20))
cmd:n(playerid, params[])
{
	new dialog[MAX_FUNCTION_NAME], title[24];

	switch (PlayerInfo[playerid][pMember])
	{
		case 9:
		{
			dialog = "Dlg_NewsMenuSf";
			title = "Редактор 11555";
		}

		case 16:
		{
			dialog = "Dlg_NewsMenuLs";
			title = "Редактор 11888";
		}

		case 20:
		{
			dialog = "Dlg_NewsMenuLv";
			title = "Редактор 11666";
		}

		default: return 1;
	}

	return Dialog_Open(playerid, dialog, DIALOG_STYLE:DIALOG_STYLE_LIST, title, "- Установить цену за Звонки и SMS\n- Закрыть эфир\n- Открыть эфир\n- Войти в эфир\n- Выйти из эфира\n- Установить цену за объявления\n- Услуга 'Рингтон'\n- Наименования музыки", "Ок", "Отмена");
}

// audit cmd-migration: general commands, batch 12 - news studios

// Studio index by faction: 0 = SF News (9), 1 = LS News (16), 2 = LV News (20); -1 otherwise
static News_StudioOf(playerid)
{
	switch (PlayerInfo[playerid][pMember])
	{
		case 9: return 0;
		case 16: return 1;
		case 20: return 2;
	}

	return -1;
}

static bool:News_InStudioVehicle(playerid, studio)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	switch (studio)
	{
		case 0: return (vehicleid >= cnncar[0] && vehicleid <= cnncar[4]) || vehicleid == cnnmav;
		case 1: return vehicleid >= lsnewscar[0] && vehicleid <= lsnewscar[5];
		case 2: return vehicleid >= lvnewscar[0] && vehicleid <= lvnewscar[5];
	}

	return false;
}

// Reporter checks shared by /news and /live: returns the studio or -1 after an error message.
static News_ReporterStudio(playerid)
{
	new studio = News_StudioOf(playerid);

	if (studio == -1)
	{
		return -1;
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!");

		return -1;
	}

	if (!News_InStudioVehicle(playerid, studio))
	{
		SendClientMessage(playerid, COLOR_GREY, "Вы не в репортёрской машине / вертолёте!");

		return -1;
	}

	return studio;
}

cmd:news(playerid, params[])
{
	new studio = News_ReporterStudio(playerid);

	if (studio == -1)
	{
		return 1;
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /news [текст]");
	}

	new
		
		result[64],
		string[128];

	strmid(result, params, 0, strlen(params), sizeof result);

	switch (studio)
	{
		case 0:
		{
			format(string, sizeof string, "< SF News > %s: %s", PlayerInfo[playerid][pName], result);
			Broadcast_News(COLOR_GREEN, string);
			gNews[playerid] = 0;
		}

		case 1:
		{
			format(string, sizeof string, "< LS News > %s: %s", PlayerInfo[playerid][pName], result);
			Broadcast_LsNews(0x00D3F6AA, string);
			lNews[playerid] = 0;
		}

		case 2:
		{
			format(string, sizeof string, "< LV News > %s: %s", PlayerInfo[playerid][pName], result);
			Broadcast_LvNews(0xC3003AAA, string);
			LvNews[playerid] = 0;
		}
	}

	return 1;
}

alias:live("l")
cmd:live(playerid, params[])
{
	new studio = News_ReporterStudio(playerid);

	if (studio == -1)
	{
		return 1;
	}

	if (Live_Partner(playerid, studio) != INVALID_PLAYER_ID)
	{
		Live_End(playerid);

		return 1;
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /live [id]");

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете брать интервью у себя!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от вас!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s снять интервью", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, 0x6495EDFF, "%s предлагает вам снять интервью", PlayerInfo[playerid][pName]);

	switch (studio)
	{
		case 0:
		{
			SendClientMessage(targetid, COLOR_WHITE, "(( Введите /use livesf, чтобы согласиться ))");
			LiveOffer[targetid] = playerid;
		}

		case 1:
		{
			SendClientMessage(targetid, COLOR_WHITE, "(( Введите /use livels, чтобы согласиться ))");
			LiveOfferls[targetid] = playerid;
		}

		case 2:
		{
			SendClientMessage(targetid, COLOR_WHITE, "(( Введите /use livelv, чтобы согласиться ))");
			LiveOfferlv[targetid] = playerid;
		}
	}

	return 1;
}

// audit cmd-migration: general commands, batch 13 - government announcements

// Title printed before the speaker name in /government, by faction and rank ("" = none).
static Gov_Title(faction, rank, title[], size)
{
	title[0] = EOS;

	switch (faction)
	{
		case 1, 10, 21, 19, 3:
		{
			if (rank >= 5)
			{
				strcat(title, "Новости:", size);
			}
		}

		case 2:
		{
			if (rank >= 8)
			{
				strcat(title, "Директор ФБР", size);
			}
		}

		case 7:
		{
			if (rank == 5)
			{
				strcat(title, "Зам. мэра:", size);
			}
			else if (rank == 6)
			{
				strcat(title, "Мэр:", size);
			}
		}

		case 4:
		{
			if (rank == 8)
			{
				strcat(title, "Глав. врач SF", size);
			}
		}

		case 22:
		{
			if (rank == 8)
			{
				strcat(title, "Глав. врач LS", size);
			}
		}
	}

	return 1;
}

alias:government("gov")
cmd:government(playerid, params[])
{
	if (!IsAArm(playerid) && !IsAMayor(playerid) && !IsAMedic(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не член департамента!");
	}

	if (PlayerInfo[playerid][pRank] < 5)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	new
		
		string[256];

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		format(string, sizeof string, "У Вас бан чата! До снятия: %i секунд(ы)", PlayerInfo[playerid][pMuteTime]);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "%s", string);
	}


	// non-admin spam: IP / forbidden text gives a chat mute and is reported to admins
	if (PlayerInfo[playerid][pAdmin] <= 0 && (IsIP(params) || Text_HasWebsite(params)))
	{
		PlayerInfo[playerid][pMuteTime] = 10800;
		PlayerInfo[playerid][pMuted] = 1;
		format(string, sizeof string, "%s[%i]: %s ", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, string, 1);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "[Security] Вы получили бан чата на 3 часа /mm - репорт");
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/gov)ernment [текст]");
	}

	if (Chat_CountNumbers(params) >= 4)
	{
		format(string, sizeof string, "В /gov| Игрок %s | ID %i | Текст: %s", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, string, 1);

		return 1;
	}

	if (Rekl[playerid] == 1 && Chat_HasLink(params))
	{
		format(string, sizeof string, "В /gov | Игрок %s | ID %i | Текст: %s", PlayerInfo[playerid][pName], playerid, params);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "%s", string);
	}

	new
		faction = PlayerInfo[playerid][pLeader] != 0 ? PlayerInfo[playerid][pLeader] : PlayerInfo[playerid][pMember],
		title[24],
		result[64];

	Gov_Title(faction, PlayerInfo[playerid][pRank], title, sizeof title);
	strmid(result, params, 0, strlen(params), sizeof result);

	SendClientMessageToAll(COLOR_WHITE, "---========== Государственные Новости ==========---");
	SendClientMessageToAll(0x6495EDFF, "%s %s: %s", title, PlayerInfo[playerid][pName], result);

	return 1;
}

flags:reklama(CMD_ADMIN_1)
cmd:reklama(playerid, params[])
{
	Timer_Advert();

	return 1;
}

// audit cmd-migration: general commands, batch 27 - advertisements

// Sends an advertisement to the newsroom of the first enabled radio station.
static Ad_Studio(playerid, &studio, &price, studioName[], size)
{
	studio = 0;
	price = 0;
	studioName[0] = EOS;

	if (lNews[playerid] == 0)
	{
		studio = 16;
		price = addd[0];
		strcat(studioName, "LS", size);
	}
	else if (gNews[playerid] == 0)
	{
		studio = 9;
		price = addd[1];
		strcat(studioName, "SF", size);
	}
	else if (LvNews[playerid] == 0)
	{
		studio = 20;
		price = addd[2];
		strcat(studioName, "LV", size);
	}

	return studio != 0;
}

alias:advertise("ad")
cmd:advertise(playerid, params[])
{
	if (PlayerInfo[playerid][pLevel] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Доступно с 3 Level!");
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/ad)vertise [текст]");
	}

	new
		
		text[192];


	// IP-like spam: report to admins and drop
	if (Chat_CountNumbers(params) >= 4)
	{
		format(text, sizeof text, "В /ad | Игрок %s | ID %i| Текст: %s", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, text, 1);

		return 1;
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У вас бан чата!");
	}

	if (Rekl[playerid] == 1 && Chat_HasLink(params))
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "В /ad | Игрок %s| ID %i| Текст: %s", PlayerInfo[playerid][pName], playerid, params);

		return 1;
	}

	if (!adds)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Сообщение можно отправить через 60 секунд!");
	}

	if (gNews[playerid] == 1 && lNews[playerid] == 1 && LvNews[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У Вас Радио выключено");
	}

	new
		studio,
		price,
		studioName[4];

	Ad_Studio(playerid, studio, price, studioName, sizeof studioName);

	if (PlayerInfo[playerid][pCash] < price)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У Вас не достаточно денег");
	}

	new result[sizeof(adText[])];

	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, "[Объявление]: %s. Прислал: %s[%i]", result, PlayerInfo[playerid][pName], playerid);
	SendFamilyMessage(studio, COLOR_YELLOW, text);
	SendFamilyMessage(studio, COLOR_YELLOW2, "[0] /adgo - пропустить | [1] /editad - отредактировать");
	adNewsroom[playerid] = studio;
	strmid(adText[playerid], result, 0, strlen(result), sizeof(adText[]));
	SendClientMessage(playerid, COLOR_YELLOW2, "Ваше объявление было отправлено в %s NEWS", studioName);
	Cash_Add(playerid, -(price));
	SetTimer("Ads_Enable", addtimer, false);
	adds = 0;

	return 1;
}

// Ad category by keywords. The black-market category exists for LS News only.
static Ad_Category(const text[], bool:blackMarket, category[], size)
{
	category[0] = EOS;

	if (strfind(text, "дом", true) != -1 || strfind(text, "квартира", true) != -1 || strfind(text, "квартиру", true) != -1)
	{
		strcat(category, "Недвижимость", size);
	}
	else if (strfind(text, "машину", true) != -1 || strfind(text, "кар", true) != -1 || strfind(text, "куплю", true) != -1)
	{
		strcat(category, "Рынок", size);
	}
	else if (blackMarket && (strfind(text, "форму", true) != -1 || strfind(text, "маты", true) != -1 || strfind(text, "оружие", true) != -1))
	{
		strcat(category, "Чёрный Рынок", size);
	}
	else if (strfind(text, "познакомлюсь", true) != -1 || strfind(text, "девушку", true) != -1 || strfind(text, "Парня", true) != -1 || strfind(text, "жену", true) != -1 || strfind(text, "мужа", true) != -1)
	{
		strcat(category, "Знакомства", size);
	}
	else
	{
		strcat(category, "Прочее", size);
	}
}

flags:adgo(CMD_FRAC(9) | CMD_FRAC(16) | CMD_FRAC(20))
cmd:adgo(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /adgo [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!");
	}

	if (adText[targetid][0] == EOS)
	{
		return SendClientMessage(playerid, -1, "Человек не подавал объявление");
	}

	new studio = PlayerInfo[playerid][pMember];

	if (adNewsroom[targetid] != studio)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Человек не писал в вашу редакцию");
	}

	new
		studioName[8],
		category[16],
		text[256];

	switch (studio)
	{
		case 16: strcat(studioName, "LS", sizeof studioName);
		case 9: strcat(studioName, "SF", sizeof studioName);
		default: strcat(studioName, "LV", sizeof studioName);
	}

	
	Ad_Category(adText[targetid], studio == 16, category, sizeof category);
	format(text, sizeof text, "- Объявление: [%s]: %s. Прислал: %s. Тел: %i", category, adText[targetid], PlayerInfo[targetid][pName], PlayerInfo[targetid][pPhoneNumber]);
	Broadcast_Ooc(TEAM_GROVE_COLOR, text);
	format(text, sizeof text, "        Проверку произвёл сотрудник %s News: %s  ", studioName, PlayerInfo[playerid][pName]);
	Broadcast_Ooc(TEAM_GROVE_COLOR, text);

	// legacy: only the "other" category pays into the newsroom fund
	if (!strcmp(category, "Прочее"))
	{
		switch (studio)
		{
			case 16: FracBank[0][fLsnews] += addd[0];
			case 9: FracBank[0][fSfnews] += addd[1];
			default: FracBank[0][fLvnews] += addd[2];
		}
	}

	adText[targetid][0] = EOS;
	adNewsroom[targetid] = 0;

	return 1;
}
