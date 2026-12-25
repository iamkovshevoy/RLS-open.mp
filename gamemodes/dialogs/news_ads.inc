// dialogs: news_ads
#if defined _RLS_DLG_NEWS_ADS_INC
	#endinput
#endif
#define _RLS_DLG_NEWS_ADS_INC

// The three newsrooms share every dialog; index 0 = LS News, 1 = SF News, 2 = LV News (same order as addd[])
#define NEWSROOMS (3)

enum E_NEWSROOM
{
	nrFaction,
	nrNumber, // SMS number of the studio
	nrTag[4],
	nrSuffix[3], // suffix of the dialog handler names
	nrColor, // colour of the studio's internal messages
	nrCaption[12]
}

static const g_newsroom[NEWSROOMS][E_NEWSROOM] =
{
	{16, 11888, "LSN", "Ls", COLOR_BLUE, "LS NEWS"},
	{9, 11555, "SFN", "Sf", COLOR_GREEN, "SF NEWS"},
	{20, 11666, "LVN", "Lv", COLOR_BLUE, "LV NEWS"}
};

// Prices the editor in chief can set from the menu
enum
{
	NEWS_PRICE_RING,
	NEWS_PRICE_SMS,
	NEWS_PRICE_AD
}

enum E_NEWS_PRICE
{
	npName[5], // part of the handler name: Dlg_<name>Price<Ls|Sf|Lv>
	npMax,
	npCaption[28],
	npPrompt[44],
	npText[100]
}

static const g_news_price[][E_NEWS_PRICE] =
{
	{"Ring", 600, "Цена за услугу", "Введите цену за услугу 'Рингтон'", "[%s] Цена за услугу 'Рингтон' в размере %i вирт. установлена Главным редактором %s."},
	{"Sms", 600, "Цена за Звонки и SMS", "Введите сумму", "[%s] Цена за Звонки и SMS, в размере %i вирт. установлена Главным редактором %s."},
	{"Ad", 5000, "Цена за объявления", "Введите сумму", "[%s] Цена за объявления, в размере %i вирт. установлена Главным редактором %s."}
};

static News_RoomOfFaction(faction)
{
	for(new room; room < NEWSROOMS; room++)
	{
		if(g_newsroom[room][nrFaction] == faction)
		{
			return room;
		}
	}

	return -1;
}

static News_SetSms(room, bool:enabled)
{
	switch(room)
	{
		case 0: smsls = enabled;
		case 1: smssf = enabled;
		case 2: smslv = enabled;
	}
}

static News_SetPrice(room, kind, value)
{
	switch(kind)
	{
		case NEWS_PRICE_RING:
		{
			switch(room)
			{

				case 0: ringls = value;
				case 1: ringsf = value;
				case 2: ringlv = value;
			}
		}

		case NEWS_PRICE_SMS:
		{
			switch(room)
			{

				case 0: smsPriceLs = value;
				case 1: smsPriceSf = value;
				case 2: smsPriceLv = value;
			}
		}

		case NEWS_PRICE_AD: addd[room] = value;
	}
}

static bool:News_InCar(room, vehicleid)
{
	switch(room)
	{
		case 0: return vehicleid >= lsnewscar[0] && vehicleid <= lsnewscar[5];
		case 1: return (vehicleid >= cnncar[0] && vehicleid <= cnncar[4]) || vehicleid == cnnmav;
		case 2: return vehicleid >= lvnewscar[0] && vehicleid <= lvnewscar[5];
	}

	return false;
}

static News_OpenPrice(playerid, room, kind)
{
	new
		dialog[MAX_FUNCTION_NAME],
		caption[48];

	format(dialog, sizeof dialog, "Dlg_%sPrice%s", g_news_price[kind][npName], g_newsroom[room][nrSuffix]);

	if(kind == NEWS_PRICE_SMS)
	{
		format(caption, sizeof caption, "%s на номер %i", g_news_price[kind][npCaption], g_newsroom[room][nrNumber]);
	}
	else
	{
		strcat(caption, g_news_price[kind][npCaption]);
	}

	return Dialog_Open(playerid, dialog, DIALOG_STYLE:DIALOG_STYLE_INPUT, caption, g_news_price[kind][npPrompt], "Ок", "Отмена");
}

static News_PriceDialog(playerid, response, inputtext[], room, kind)
{
	if(!response)
	{
		return 1;
	}

	if(PlayerInfo[playerid][pLeader] != g_newsroom[room][nrFaction])
	{
		return 1;
	}

	Dialog_Sanitize(inputtext);

	if(!strlen(inputtext))
	{
		return News_OpenPrice(playerid, room, kind);
	}

	new value = strval(inputtext);

	if(value < 1 || value > g_news_price[kind][npMax])
	{
		SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма - 1, максимальная - %i!", g_news_price[kind][npMax]);

		return News_OpenPrice(playerid, room, kind);
	}

	new string[144];

	format(string, sizeof string, g_news_price[kind][npText], g_newsroom[room][nrTag], value, PlayerInfo[playerid][pName]);
	SendFamilyMessage(g_newsroom[room][nrFaction], COLOR_YELLOW2, string);
	News_SetPrice(room, kind, value);

	return 1;
}

static News_Menu(playerid, response, listitem, room)
{
	if(!response)
	{
		return 1;
	}

	new
		faction = g_newsroom[room][nrFaction],
		bool:leader = PlayerInfo[playerid][pLeader] == faction,
		string[128];

	switch(listitem)
	{
		case 0:
		{
			if(leader)
			{
				News_OpenPrice(playerid, room, NEWS_PRICE_SMS);
			}
		}

		case 1, 2:
		{
			format(
				string,
				sizeof string,
				"[%s] %s %s приём звонков от слушателей",
				g_newsroom[room][nrTag],
				PlayerInfo[playerid][pName],
				listitem == 1 ? "завершил(а)" : "начал(а)"
			);
			SendFamilyMessage(faction, g_newsroom[room][nrColor], string);
			News_SetSms(room, listitem == 2);
		}

		case 3:
		{
			if(!News_InCar(room, GetPlayerVehicleID(playerid)))
			{
				return SendClientMessage(playerid, COLOR_GREY, "Вы не в репортёрской машине / вертолёте!");
			}

			if(PEfir[playerid] == 999)
			{
				return SendClientMessage(playerid, COLOR_WHITE, "Вы уже в эфире");
			}

			PEfir[playerid] = 999;
			format(string, sizeof string, "[%s] %s вошёл(а) в прямой эфир", g_newsroom[room][nrTag], PlayerInfo[playerid][pName]);
			SendFamilyMessage(faction, g_newsroom[room][nrColor], string);
		}

		case 4:
		{
			if(PEfir[playerid] == 255)
			{
				return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в эфире");
			}

			PEfir[playerid] = 255;
			format(string, sizeof string, "[%s] %s вышел(а) из прямого эфира", g_newsroom[room][nrTag], PlayerInfo[playerid][pName]);
			SendFamilyMessage(faction, g_newsroom[room][nrColor], string);
		}

		case 5:
		{
			if(leader)
			{
				News_OpenPrice(playerid, room, NEWS_PRICE_AD);
			}
		}

		case 6:
		{
			if(leader)
			{
				News_OpenPrice(playerid, room, NEWS_PRICE_RING);
			}
		}

		case 7: Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Наименования музыки", "<< Наименования музыки >>\n\n- Rock\n- Diggi\n- Gudok\n- Bring\n- Race\n- Dance\n- Army", "Ок", "");
	}

	return 1;
}

static News_AdSubmit(playerid, response, inputtext[], room)
{
	if(!response)
	{
		return 1;
	}

	Dialog_Sanitize(inputtext);

	if(!strlen(inputtext))
	{
		new dialog[MAX_FUNCTION_NAME], caption[32];

		format(dialog, sizeof dialog, "Dlg_AdSubmit%s", g_newsroom[room][nrSuffix]);
		format(caption, sizeof caption, "Подача объявления: %s", g_newsroom[room][nrCaption]);

		return Dialog_Open(playerid, dialog, DIALOG_STYLE:DIALOG_STYLE_INPUT, caption, "        Введите ваше объявление    ", "Ок", "Отмена");
	}

	if(PlayerInfo[playerid][pLevel] < 3)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Объявление можно подать с 3-х лет проживания!");
	}

	if(PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас бан чата! До снятия: %i секунд(ы)", PlayerInfo[playerid][pMuteTime]);
	}

	if(!adds)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Сообщение можно отправить через 60 секунд!");
	}

	if(PlayerInfo[playerid][pCash] < addd[room])
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У Вас не достаточно денег");
	}

	new
		faction = g_newsroom[room][nrFaction],
		string[128];

	format(string, sizeof string, "[Объявление]: %s. Прислал: %s[%i]", inputtext, PlayerInfo[playerid][pName], playerid);
	SendFamilyMessage(faction, COLOR_YELLOW, string);
	SendFamilyMessage(faction, COLOR_YELLOW2, "[0] /adgo - пропустить | [1] /editad - отредактировать");
	adNewsroom[playerid] = faction;
	strmid(adText[playerid], inputtext, 0, strlen(inputtext), sizeof(adText[]));
	SendClientMessage(playerid, COLOR_YELLOW2, "Ваше объявление было отправлено");
	Cash_Add(playerid, -addd[room]);

	if(PlayerInfo[playerid][pAdmin] < 999999999)
	{
		SetTimer("Ads_Enable", addtimer, false);
		adds = 0;
	}

	return 1;
}

// The editor's own newsroom decides the text, so Dlg_AdEditSf also serves Las Venturas (the /editad command opens it for faction 20)
static News_AdEdit(playerid, response, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	Dialog_Sanitize(inputtext);

	new
		room = News_RoomOfFaction(PlayerInfo[playerid][pMember]),
		target = adEditTarget[playerid];

	if(room == -1)
	{
		return 1;
	}

	adEditTarget[playerid] = 501;

	if(target < 0 || target >= MAX_PLAYERS || !IsPlayerConnected(target))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Автор объявления вышел с сервера");
	}

	new texts[200];

	format(texts, sizeof texts, "- Объявление: %s. Прислал: %s. Тел: %i", inputtext, PlayerInfo[target][pName], PlayerInfo[target][pPhoneNumber]);
	Broadcast_Ooc(TEAM_GROVE_COLOR, texts);
	format(texts, sizeof texts, "        Отредактировал сотрудник %s: %s  ", g_newsroom[room][nrCaption], PlayerInfo[playerid][pName]);
	Broadcast_Ooc(TEAM_GROVE_COLOR, texts);

	return 1;
}


DialogResponse:Dlg_AdEditLs(playerid, response, listitem, inputtext[])
{
	return News_AdEdit(playerid, response, inputtext);
}


DialogResponse:Dlg_AdEditSf(playerid, response, listitem, inputtext[])
{
	return News_AdEdit(playerid, response, inputtext);
}


DialogResponse:Dlg_NewsMenuLs(playerid, response, listitem, inputtext[])
{
	return News_Menu(playerid, response, listitem, 0);
}


DialogResponse:Dlg_NewsMenuSf(playerid, response, listitem, inputtext[])
{
	return News_Menu(playerid, response, listitem, 1);
}


DialogResponse:Dlg_NewsMenuLv(playerid, response, listitem, inputtext[])
{
	return News_Menu(playerid, response, listitem, 2);
}


DialogResponse:Dlg_RingPriceLs(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 0, NEWS_PRICE_RING);
}


DialogResponse:Dlg_RingPriceSf(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 1, NEWS_PRICE_RING);
}


DialogResponse:Dlg_RingPriceLv(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 2, NEWS_PRICE_RING);
}


DialogResponse:Dlg_SmsPriceLs(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 0, NEWS_PRICE_SMS);
}


DialogResponse:Dlg_SmsPriceSf(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 1, NEWS_PRICE_SMS);
}


DialogResponse:Dlg_SmsPriceLv(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 2, NEWS_PRICE_SMS);
}


DialogResponse:Dlg_AdPriceLs(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 0, NEWS_PRICE_AD);
}


DialogResponse:Dlg_AdPriceSf(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 1, NEWS_PRICE_AD);
}


DialogResponse:Dlg_AdPriceLv(playerid, response, listitem, inputtext[])
{
	return News_PriceDialog(playerid, response, inputtext, 2, NEWS_PRICE_AD);
}


DialogResponse:Dlg_AdSubmitLs(playerid, response, listitem, inputtext[])
{
	return News_AdSubmit(playerid, response, inputtext, 0);
}


DialogResponse:Dlg_AdSubmitSf(playerid, response, listitem, inputtext[])
{
	return News_AdSubmit(playerid, response, inputtext, 1);
}


DialogResponse:Dlg_AdSubmitLv(playerid, response, listitem, inputtext[])
{
	return News_AdSubmit(playerid, response, inputtext, 2);
}


DialogResponse:Dlg_NewsStationMenu(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(listitem == 0)
		{
			format(string,sizeof(string), "        Введите ваше объявление    ");
			Dialog_Open(playerid, Dialog:Dlg_AdSubmitLs,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача объявления: LS NEWS",string,"Ок","Отмена");
			return 1;
		}
		if(listitem == 1)
		{
			format(string,sizeof(string), "        Введите ваше объявление    ");
			Dialog_Open(playerid, Dialog:Dlg_AdSubmitSf,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача объявления: SF NEWS",string,"Ок","Отмена");
			return 1;
		}
		if(listitem == 2)
		{
			format(string,sizeof(string), "        Введите ваше объявление    ");
			Dialog_Open(playerid, Dialog:Dlg_AdSubmitLv,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача объявления: LV NEWS",string,"Ок","Отмена");
			return 1;
		}
	}
	else
	{
		new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

		Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_AdBoard(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(PlayerInfo[playerid][pLevel] < 5) return SendClientMessage(playerid, COLOR_GREY, "Подача объявления возможна с 5 лвл'a");
		if(PlayerInfo[playerid][pCash] < 5000) return SendClientMessage(playerid, COLOR_GREY, "У вас нет 5000 вирт!");
		if(PlayerInfo[playerid][pBank] < 100000) return SendClientMessage(playerid, COLOR_GREY, "На вашем счету в банке меньше 100 000 вирт!");
		Dialog_Open(
			playerid,
			Dialog:Dlg_AdSubmit,
			DIALOG_STYLE:1,
			"Подача объявления:",
			"Введите текст объявления\nОбъявление обойдётся вам в: 5000 вирт",
			"Отправить",
			"<< Назад"
		);
		ChatStat[playerid] = 0;
	}
	else
	{
		new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

		Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");
	}


	return 1;
}


DialogResponse:Dlg_AdSubmit(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

		Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");

		return 1;
	}

	Dialog_Sanitize(inputtext);

	if(!strlen(inputtext))
	{
		return Dialog_Open(playerid, Dialog:Dlg_AdBoard, DIALOG_STYLE:0, "Объявления:", ChatText, "Ок", "<< Назад");
	}

	// the board is a shared text; the player may have spent the money since Dlg_AdBoard checked it
	if(PlayerInfo[playerid][pCash] < 5000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет 5000 вирт!");
	}

	new entry[256];

	format(entry, sizeof entry, "\nПрислал(а): %s | %s | Тел: %i", PlayerInfo[playerid][pName], inputtext, PlayerInfo[playerid][pPhoneNumber]);

	// when the board is full the oldest ads are dropped instead of losing the new one
	if(strlen(ChatText) + strlen(entry) >= sizeof ChatText)
	{
		ChatText = " ";
	}

	strcat(ChatText, entry, sizeof ChatText);
	ChatStat[playerid] = 1;
	Cash_Add(playerid, -5000);
	pName2 += 1;

	return Dialog_Open(playerid, Dialog:Dlg_AdBoard, DIALOG_STYLE:0, "Объявления:", ChatText, "Ок", "<< Назад");
}
