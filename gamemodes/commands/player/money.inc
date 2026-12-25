// commands: player/money
#if defined _RLS_CMD_PLAYER_MONEY_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_MONEY_INC

cmd:pay(playerid, params[])
{
	extract params -> new player:targetid, amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /pay [id] [сумма]");

	if(amount < 1 || amount > 100000)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя передать меньше $1 и больше $100000.");
	}

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя передать деньги самому себе!");
	}

	if(!ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы слишком далеко.");
	}

	if(Cash_Get(playerid) < amount)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег");
	}

	new

		string[128];



	Cash_Add(targetid, amount);
	Cash_Add(playerid, -(amount));

	format(string, sizeof string, "Вы передали %s[%i], %i вирт.", PlayerInfo[targetid][pName], targetid, amount);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_GRAD1, "%s", string);

	SendClientMessage(targetid, COLOR_GRAD1, "Вы получили %i вирт от %s[%i].", amount, PlayerInfo[playerid][pName], playerid);
	PlayerPlaySound(targetid, 1052, 0.0, 0.0, 0.0);

	format(
		string,
		sizeof string,
		" - [1] Nick %s Peredal = %i | [2] Nick: %s Poluchil =%i\n",
		PlayerInfo[playerid][pName],
		amount,
		PlayerInfo[targetid][pName],
		amount
	);
	Log_Pay(string);

	format(string, sizeof string, "достал бумажник и передал деньги %s", PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

	return 1;
}


cmd:atm(playerid, params[])
{
	if(!IsABankomat(playerid) || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
	{
		return 1;
	}

	ApplyAnimation(playerid, "CRIB", "CRIB_Use_Switch", 4.0, false, false, false, false, 0);
	new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

	Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");

	return 1;
}


cmd:cena(playerid, params[])
{
	new biz = PlayerInfo[playerid][pBusinessKey];

	if(biz < 0 || biz >= sizeof(BizzInfo))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У вас нет бизнеса!");
	}

	extract params -> new price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /cena [цена]");

	if(price < 50 || price > 5000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Минимальная цена 50, максимальная 5000 вирт.");
	}


	BizzInfo[biz][bPrice] = price;
	SendClientMessage(playerid, COLOR_WHITE, "Цена за товар установлена на %i вирт.", price);
	OnPropUpdate();

	return 1;
}


cmd:buy(playerid, params[])
{
	new interior = GetPlayerInterior(playerid);

	if(interior != 17 && interior != 16 && interior != 10 && interior != 18)
	{
		return 1;
	}

	new biz = Menu_FindBar(playerid, 10.0);

	if(biz == -1)
	{
		return 1;
	}

	new
		price = BizzInfo[biz][bPrice],
		menu[400];

	format(
		menu,
		sizeof menu,
		"- Телефоный номер [%i вирт]\n- Телефонная книга[%i вирт]\n- Справочник [%i вирт]\n- Аптечки [%i вирт]\n- Фотоаппарат [%i вирт]\n- Цветы [%i вирт]\n- Презерватив [%i вирт]\n- Перцовый балончик [%i вирт]",
		price,
		price * 2,
		price * 3,
		price * 4,
		price * 5,
		price * 6,
		price * 7,
		price * 8
	);

	return Dialog_Open(playerid, Dialog:Dlg_Store247Menu, DIALOG_STYLE:DIALOG_STYLE_LIST, "24/7", menu, "Купить", "Отмена");
}


cmd:buygun(playerid, params[])
{
	if(PlayerInfo[playerid][pGunLicense] == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У вас нет лицензии на оружие! /gps - Автошкола!");
	}

	if(PlayerInfo[playerid][pCash] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас не достаточно денег для покупки!");
	}

	if(!PlayerToPoint(23.0, playerid, 286.9145, -38.6596, 1001.5156) && !PlayerToPoint(23.0, playerid, 285.9187, -86.7644, 1001.5229) && !PlayerToPoint(23.0, playerid, 313.7110, -140.3784, 999.6016))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в магазине оружия!");
	}

	return Dialog_Open(playerid, Dialog:Dlg_GunShopMain, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", "- Автоматы\n- Пистолеты\n- Винтовки и дробовики", "Выбрать", "Закрыть");
}


cmd:bankup(playerid, params[])
{
	if(carriesCash[playerid] != 1)
	{
		return SendClientMessage(playerid, COLOR_RED, "У вас нет денег с собой");
	}

	if(!IsPlayerInRangeOfPoint(playerid, 5.0, 1919.7611, -1764.7827, 13.5469) && !IsPlayerInRangeOfPoint(playerid, 5.0, 1366.5021, -1290.1835, 13.5469) && !IsPlayerInRangeOfPoint(playerid, 5.0, 1143.5154, -1763.9359, 13.6426))
	{
		return 1;
	}

	Cash_Add(playerid, 1000);
	RemovePlayerAttachedObject(playerid, 3);
	carriesCash[playerid] = 0;

	return SendClientMessage(playerid, COLOR_GREEN, "Вы успешно вложили деньги в банкомат");
}

// Mafia that holds the racket debt: faction -> short name (empty = none)
static Debt_Name(faction, name[], size)
{
	name[0] = EOS;

	switch(faction)
	{
		case 0: strcat(name, "Нет", size);
		case 5: strcat(name, "LCN", size);
		case 6: strcat(name, "Yakuza", size);
		case 14: strcat(name, "RM", size);
	}

	return 1;
}


cmd:repaydebt(playerid, params[])
{
	new
		faction = PlayerInfo[playerid][pRacketFaction],
		debt = PlayerInfo[playerid][pDebt];

	if(PlayerInfo[playerid][pJob] <= 0 || (faction != 5 && faction != 6 && faction != 14))
	{
		return 1;
	}

	if(debt < 50)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Не достаточная сумма, для возврата долга!");
	}

	new

		text[96];

	switch(faction)
	{
		case 5:
		{
			SendClientMessage(playerid, COLOR_YELLOW, "Долг был возвращён LCN!");
			MafiaBank[0][nLcn] += debt;
		}

		case 6:
		{
			SendClientMessage(playerid, COLOR_YELLOW, "Долг был возвращён мафии Yakuza!");
			MafiaBank[0][nYakuza] += debt;
		}

		case 14:
		{
			SendClientMessage(playerid, COLOR_YELLOW, "Долг был возвращён Русской мафии!");
			MafiaBank[0][nRm] += debt;
		}
	}

	format(text, sizeof text, "%s вернул долг в размере %i вирт", PlayerInfo[playerid][pName], debt);
	SendFamilyMessage(faction, COLOR_YELLOW2, text);
	PlayerInfo[playerid][pDebt] = 0;
	PlayerInfo[playerid][pRespect] += 1;

	return 1;
}

alias:mydebts("md")
cmd:mydebts(playerid, params[])
{
	if(PlayerInfo[playerid][pJob] <= 0)
	{
		return 1;
	}

	new
		mafia[20],
		text[99];

	Debt_Name(PlayerInfo[playerid][pRacketFaction], mafia, sizeof mafia);
	format(text, sizeof text, "Крыша: %s\nRP рейтинг %i\nДолг: %i вирт", mafia, PlayerInfo[playerid][pRespect], PlayerInfo[playerid][pDebt]);
	Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Информация о себе", text, "Ок", "");

	return 1;
}


cmd:donate(playerid, params[])
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_DonateMenu,
		DIALOG_STYLE:DIALOG_STYLE_INPUT,
		"Role Play Moscow Ciy : Донат",
		"Введите сумму, которую вы хотите получить:\n- 1000\n- 10000\n- 100000\n- 500000\n- 1000000\n- 2000000\n- 5000000",
		"Ок",
		"Отмена"
	);

	return 1;
}
