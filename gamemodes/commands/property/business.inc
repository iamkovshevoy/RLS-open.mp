// commands: property/business
#if defined _RLS_CMD_PROPERTY_BUSINESS_INC
	#endinput
#endif
#define _RLS_CMD_PROPERTY_BUSINESS_INC

cmd:sellbiz(playerid, params[])
{
	new
		key = PlayerInfo[playerid][pBusinessKey],
		string[96];

	if (key == NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
	}


	if (key >= 100)
	{
		new biz = key - 100;

		if (biz >= sizeof(SBizzInfo) || strcmp(PlayerInfo[playerid][pName], SBizzInfo[biz][sbOwner], true) != 0)
		{
			return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
		}

		if (!PlayerToPoint(3.0, playerid, SBizzInfo[biz][sbEntranceX], SBizzInfo[biz][sbEntranceY], SBizzInfo[biz][sbEntranceZ]))
		{
			return SendClientMessage(playerid, COLOR_GREY, "Вы не у своего бизнеса!");
		}

		PlayerInfo[playerid][pBank] += SBizzInfo[biz][sbTill];
		SBizzInfo[biz][sbLocked] = 1;
		SBizzInfo[biz][sbOwned] = 0;
		SBizzInfo[biz][sbProductPrice] = 0;
		SBizzInfo[biz][sbProducts] = 0;
		strmid(SBizzInfo[biz][sbOwner], "The State", 0, strlen("The State"), 255);
		SendClientMessage(playerid, COLOR_YELLOW2, "Бизнес успешно продан");
		SendClientMessage(playerid, COLOR_WHITE, "- Прибыль с продажи бизнеса: %i вирт", SBizzInfo[biz][sbTill]);
		SendClientMessage(playerid, COLOR_WHITE, "- Новый счёт в банке: %i вирт", PlayerInfo[playerid][pBank]);
		SBizzInfo[biz][sbTill] = 0;
		PlayerInfo[playerid][pBusinessKey] = NO_BUSINESS;
		format(string, sizeof string, "Цена: %i\nБизнес продаётся", SBizzInfo[biz][sbBuyPrice]);
		Update3DTextLabelText(SBizzInfo[biz][sbLabel], COLOR_YELLOW, string);
		OnPropUpdate();
		OnPlayerUpdateRL(playerid);

		return 1;
	}

	if (key >= sizeof(BizzInfo) || strcmp(PlayerInfo[playerid][pName], BizzInfo[key][bOwner], true) != 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
	}

	if (!PlayerToPoint(3.0, playerid, BizzInfo[key][bEntranceX], BizzInfo[key][bEntranceY], BizzInfo[key][bEntranceZ]))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не у своего бизнеса!");
	}

	BizzInfo[key][bLocked] = 1;
	BizzInfo[key][bOwned] = 0;
	BizzInfo[key][bProducts] = 0;
	strmid(BizzInfo[key][bOwner], "The State", 0, strlen("The State"), 255);
	strmid(BizzInfo[key][bExtortion], "No-one", 0, strlen("No-one"), 255);
	PlayerInfo[playerid][pBank] += BizzInfo[key][bTill] / 2;
	PlayerInfo[playerid][pBank] += BizzInfo[key][bTill2];
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_YELLOW2, "Бизнес успешно продан");
	SendClientMessage(playerid, COLOR_WHITE, "- Прибыль с продажи бизнеса: %i вирт", BizzInfo[key][bTill] / 2 + BizzInfo[key][bTill2]);
	SendClientMessage(playerid, COLOR_WHITE, "- Новый счёт в банке: %i вирт", PlayerInfo[playerid][pBank]);
	BizzInfo[key][bTill] = 0;
	BizzInfo[key][bTill2] = 0;
	PlayerInfo[playerid][pBusinessKey] = NO_BUSINESS;
	format(string, sizeof string, "Цена: %i\nБизнес продаётся", BizzInfo[key][bBuyPrice]);
	Update3DTextLabelText(BizzInfo[key][bLabel], COLOR_YELLOW, string);
	OnPropUpdate();
	OnPlayerUpdateRL(playerid);

	return 1;
}

cmd:bizfee(playerid, params[])
{
	new key = PlayerInfo[playerid][pBusinessKey];

	if (key == NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
	}

	extract params -> new price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /bizfee [цена входа/бензина]");

	if (price < 100 || price > 9999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Минимальная цена 100, максимальная 9999 вирт");
	}

	new text[160];

	if (key >= 100)
	{
		new biz = key - 100;

		if (biz >= sizeof(SBizzInfo))
		{
			return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
		}

		SBizzInfo[biz][sbProductPrice] = price;
		format(text, sizeof text, "%s\nВладелец:\n %s\n Цена бензина: %i", SBizzInfo[biz][sbMessage], SBizzInfo[biz][sbOwner], price);
		Update3DTextLabelText(SBizzInfo[biz][sbLabel], TEAM_GROVE_COLOR, text);
		format(text, sizeof text, "Цена бензина: установлена на %i вирт", price);
	}
	else
	{
		if (key >= sizeof(BizzInfo))
		{
			return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
		}

		BizzInfo[key][bEntranceCost] = price;
		format(text, sizeof text, "%s\nВладелец:\n %s", BizzInfo[key][bMessage], BizzInfo[key][bOwner]);
		Update3DTextLabelText(BizzInfo[key][bLabel], TEAM_GROVE_COLOR, text);
		format(text, sizeof text, "Плата за вход %i вирт.", price);
	}

	SendClientMessage(playerid, COLOR_WHITE, "%s", text);
	OnPropUpdate();

	return 1;
}

cmd:bizwithdraw(playerid, params[])
{
	new key = PlayerInfo[playerid][pBusinessKey];

	if (key == NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
	}

	new
		biz = key >= 100 ? key - 100 : key,
		bool:gasStation = key >= 100,
		text[96];

	if (gasStation ? biz >= sizeof(SBizzInfo) : biz >= sizeof(BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
	}

	new till = gasStation ? SBizzInfo[biz][sbTill] : BizzInfo[biz][bTill];

	extract params -> new amount; else
	{
		SendClientMessage(playerid, COLOR_WHITE, "На счету бизнеса %i вирт", till);

		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /bizwithdraw [сумма]");
	}

	if (amount < 1 || amount > till)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "На счету бизнеса нет столько денег!");
	}

	if (gasStation)
	{
		if (!PlayerToPoint(100.0, playerid, SBizzInfo[biz][sbEntranceX], SBizzInfo[biz][sbEntranceY], SBizzInfo[biz][sbEntranceZ]))
		{
			return SendClientMessage(playerid, COLOR_WHITE, "Вы слишком далеко от вашего бизнеса!");
		}

		SBizzInfo[biz][sbTill] -= amount;
		till = SBizzInfo[biz][sbTill];
		format(text, sizeof text, "Вы сняли %i вирт на счёт вашего бизнеса. Остаток: %i вирт ", amount, till);
	}
	else
	{
		if (!PlayerToPoint(100.0, playerid, BizzInfo[biz][bExitX], BizzInfo[biz][bExitY], BizzInfo[biz][bExitZ]))
		{
			return SendClientMessage(playerid, COLOR_GRAD2, "Вам нужно быть внутри бизнеса!");
		}

		BizzInfo[biz][bTill] -= amount;
		till = BizzInfo[biz][bTill];
		format(text, sizeof text, "Вы сняли %i вирт со счёта бизнеса. Остаток: %i вирт", amount, till);
	}

	Cash_Add(playerid, amount);

	return SendClientMessage(playerid, 0x6495EDFF, "%s", text);
}

cmd:tpanel(playerid, params[])
{
	new workshop = PlayerInfo[playerid][pWorkshopKey];

	if (workshop < 0 || workshop >= sizeof(AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У вас нет автомастерской!");
	}

	if (!PlayerToPoint(15.0, playerid, AvtoInfo[workshop][abEntranceX], AvtoInfo[workshop][abEntranceY], AvtoInfo[workshop][abEntranceZ]))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Вы слишком далеко от вашей мастерской!");
	}

	Dialog_Open(playerid, Dialog:Dlg_ControlPanel, DIALOG_STYLE:DIALOG_STYLE_LIST, "Панель управления", "{D1DBD0}[1] Перевести на счёт аренды\n{FEBC41}[2] Пополнить счёт автомастерской\n{D1DBD0}[3] Снять деньги с мастерской\n{D1DBD0}[4] Установить зар. плату", "Выбрать", "Отмена");

	return 1;
}

cmd:bizstats(playerid, params[])
{
	new key = PlayerInfo[playerid][pBusinessKey];

	if (key == NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
	}

	if (key >= 100)
	{
		if (key - 100 >= sizeof(SBizzInfo))
		{
			return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
		}

		PrintSBizInfo(playerid, key - 100);
	}
	else
	{
		if (key >= sizeof(BizzInfo))
		{
			return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
		}

		PrintBizInfo(playerid, key);
	}

	return 1;
}

cmd:bizlock(playerid, params[])
{
	new key = PlayerInfo[playerid][pBusinessKey];

	for (new i; i < sizeof(BizzInfo); i++)
	{
		if (!PlayerToPoint(3.0, playerid, BizzInfo[i][bEntranceX], BizzInfo[i][bEntranceY], BizzInfo[i][bEntranceZ]) && !PlayerToPoint(3.0, playerid, BizzInfo[i][bExitX], BizzInfo[i][bExitY], BizzInfo[i][bExitZ]))
		{
			continue;
		}

		if (key != i && !(PlayerInfo[playerid][pMember] == 2 && PlayerInfo[playerid][pRank] >= 5))
		{
			return SendClientMessage(playerid, COLOR_GRAD1, "Бизнес закрыт");
		}

		BizzInfo[i][bLocked] = BizzInfo[i][bLocked] == 1 ? 0 : 1;
		PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);

		return SendClientMessage(playerid, COLOR_GRAD1, "%s", BizzInfo[i][bLocked] ? "Вы закрыли бизнес" : "Вы открыли бизнес");
	}

	for (new i; i < sizeof(SBizzInfo); i++)
	{
		if (!PlayerToPoint(3.0, playerid, SBizzInfo[i][sbEntranceX], SBizzInfo[i][sbEntranceY], SBizzInfo[i][sbEntranceZ]))
		{
			continue;
		}

		if (key != i + 100)
		{
			return SendClientMessage(playerid, COLOR_WHITE, "Данный бизнес закрыт!");
		}

		SBizzInfo[i][sbLocked] = SBizzInfo[i][sbLocked] == 1 ? 0 : 1;
		PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);

		return SendClientMessage(playerid, COLOR_WHITE, "%s", SBizzInfo[i][sbLocked] ? "Вы закрыли свой бизнес!" : "Вы открыли свой бизнес!");
	}

	return 1;
}

cmd:buybiz(playerid, params[])
{
	if (PlayerInfo[playerid][pBusinessKey] != NO_BUSINESS)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть бизнес, введите /sellbiz чтобы его продать.");
	}

	if (PlayerInfo[playerid][pMember] != 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Бизнесы могут покупать только граждане");
	}

	if (PlayerInfo[playerid][pBusinessLicense] == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У Вас нет лицензии на бизнес");
	}

	for (new b; b < sizeof(SBizzInfo); b++)
	{
		if (!PlayerToPoint(10.0, playerid, SBizzInfo[b][sbEntranceX], SBizzInfo[b][sbEntranceY], SBizzInfo[b][sbEntranceZ]) || SBizzInfo[b][sbOwned] != 0)
		{
			continue;
		}

		if (PlayerInfo[playerid][pBank] < SBizzInfo[b][sbBuyPrice])
		{
			return SendClientMessage(playerid, COLOR_WHITE, "На Вашем счету в банке нет столько денег!");
		}

		new
			
			label[96];

		PlayerInfo[playerid][pBusinessKey] = b + 100;
		PlayerInfo[playerid][pJob] = 0;
		SBizzInfo[b][sbOwned] = 1;
		SBizzInfo[b][sbLocked] = 0;
		SBizzInfo[b][sbProductPrice] = 100;
		SBizzInfo[b][sbProducts] = 0;
		SBizzInfo[b][sbTill] = 0;
		strmid(SBizzInfo[b][sbOwner], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
		PlayerInfo[playerid][pBank] -= SBizzInfo[b][sbBuyPrice];
		SendClientMessage(playerid, COLOR_GREEN, "Бизнес приобретён");
		SendClientMessage(playerid, COLOR_WHITE, "Помощь по бизнесу: /mm - Команды сервера - Бизнес");
		format(label, sizeof label, "%s\nВладелец:\n %s\nЦена бензина: %i вирт", SBizzInfo[b][sbMessage], SBizzInfo[b][sbOwner], SBizzInfo[b][sbProductPrice]);
		Update3DTextLabelText(SBizzInfo[b][sbLabel], TEAM_GROVE_COLOR, label);
		OnPropUpdate();
		OnPlayerUpdateRL(playerid);

		return 1;
	}

	return 1;
}

cmd:bizmafia(playerid, params[])
{
	new key = PlayerInfo[playerid][pBusinessKey];

	if (key < 100 || key - 100 >= sizeof(SBizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не бизнесмен");
	}

	extract params -> new item; else
	{
		SendClientMessage(playerid, COLOR_WHITE, "Введите: /bizmafia [номер]");

		return SendClientMessage(playerid, COLOR_WHITE, "0- Yakuza, 1- RM, 2- LCN, 3 - Нет");
	}

	switch (item)
	{
		case 0:
		{
			SBizzInfo[key - 100][sbMafia] = 6;
			SendClientMessage(playerid, COLOR_YELLOW, "Крыша бизнеса установлена - Yakuza");
		}

		case 1:
		{
			SBizzInfo[key - 100][sbMafia] = 14;
			SendClientMessage(playerid, COLOR_YELLOW, "Крыша бизнеса установлена - RM");
		}

		case 2:
		{
			SBizzInfo[key - 100][sbMafia] = 5;
			SendClientMessage(playerid, COLOR_YELLOW, "Крыша бизнеса установлена - LCN");
		}

		case 3:
		{
			SBizzInfo[key - 100][sbMafia] = 0;
			SendClientMessage(playerid, COLOR_YELLOW, "Крыша бизнеса убрана");
		}

		default: SendClientMessage(playerid, COLOR_WHITE, "0- Yakuza, 1- RM, 2- LCN, 3 - Нет");
	}

	return 1;
}

// audit cmd-migration: general commands, batch 28 - warehouse and /setstat
cmd:warehouse(playerid, params[])
{
	new text[96];

	switch (PlayerInfo[playerid][pMember])
	{
		case 19: format(text, sizeof text, "На складе Зоны 51 армии: %i/50000 матов", armmatbi);
		case 2: format(text, sizeof text, "На складе FBI %i матов", fbimats);
		case 1: format(text, sizeof text, "На складе LSPD %i/50000 матов", lspdmatbi);
		case 10: format(text, sizeof text, "На складе SFPD %i/50000 матов", sfpdmats);
		case 6: format(text, sizeof text, "На складе мафии %i/50000 матов", yakuzamats);
		case 5: format(text, sizeof text, "На складе мафии %i/50000 матов", lcnmats);
		case 14: format(text, sizeof text, "На складе мафии %i/50000 матов", rmmats);
		case 21: format(text, sizeof text, "На складе LVPD %i/50000 матов", lvpdmats);
		case 3: format(text, sizeof text, "На складе Армии SF: %i/50000 матов", armmatsf);
		case 12: format(text, sizeof text, "На складе вашей банды %i матов", ballasmatbi);
		case 13: format(text, sizeof text, "На складе вашей банды %i матов", vagosmatbi);
		case 15: format(text, sizeof text, "На складе вашей банды %i матов", groovmatbi);
		case 17: format(text, sizeof text, "На складе вашей банды %i матов", aztekmatbi);
		case 18: format(text, sizeof text, "На складе вашей банды %i матов", rifamatbi);
	}

	if (text[0] != EOS)
	{
		SendClientMessage(playerid, 0x6495EDFF, "%s", text);

		// legacy: only the Area 51 and FBI members fall through to the admin overview
		if (PlayerInfo[playerid][pMember] != 19 && PlayerInfo[playerid][pMember] != 2)
		{
			return 1;
		}
	}

	if (PlayerInfo[playerid][pAdmin] < 3)
	{
		return 1;
	}

	SendClientMessage(playerid, COLOR_GRAD1, "На складе Зоны 51: %i/50000 матов", armmatbi);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе армии Авианосца: %i/50000 матов", armmatsf);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе FBI %i матов", fbimats);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе LSPD %i/50000 матов", lspdmatbi);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе SFPD %i/50000 матов", sfpdmats);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе LVPD %i/50000 матов", lvpdmats);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе мафии Якудза %i/50000 матов", yakuzamats);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе мафии LCN %i/50000 матов", lcnmats);
	SendClientMessage(playerid, COLOR_GRAD1, "На складе Русской Мафии %i/50000 матов", rmmats);

	return 1;
}
