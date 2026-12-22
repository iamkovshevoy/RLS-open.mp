// commands: player/phone
#if defined _RLS_CMD_PLAYER_PHONE_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_PHONE_INC

// audit cmd-migration: general commands, batch 2 - money, phone, SMS
#define NEWS_STUDIOS (3)

// Studios: 0 = LS NEWS, 1 = SF NEWS, 2 = LV NEWS (index = column in FracBank[0][] and faction order below)
static const g_news_code[NEWS_STUDIOS] = {11888, 11555, 11666};

static const g_news_faction[NEWS_STUDIOS] = {16, 9, 20};

static const g_news_title[NEWS_STUDIOS][] = {"LS NEWS", "SF NEWS", "LV NEWS"};

static const g_ringtone_name[][] = {"Diggi", "Dance", "Army", "Race", "Bring", "Gudok", "Rock"};

static const g_ringtone_sound[sizeof g_ringtone_name] = {1062, 1183, 1187, 1097, 1076, 1068, 1185};

static bool:News_SmsEnabled(studio)
{
	switch (studio)
	{
		case 0: return smsls != 0;
		case 1: return smssf != 0;
		case 2: return smslv != 0;
	}

	return false;
}

static News_SmsPrice(studio)
{
	switch (studio)
	{
		case 0: return smsPriceLs;
		case 1: return smsPriceSf;
		case 2: return smsPriceLv;
	}

	return 0;
}

static News_RingPrice(studio)
{
	switch (studio)
	{
		case 0: return ringls;
		case 1: return ringsf;
		case 2: return ringlv;
	}

	return 0;
}

static News_FindByCode(code)
{
	for (new i; i < NEWS_STUDIOS; i++)
	{
		if (g_news_code[i] == code)
		{
			return i;
		}
	}

	return -1;
}

static Phone_ProxText(playerid, const action[], Float:radius = 5.0)
{
	new
				string[96];

	format(string, sizeof string, "%s %s", PlayerInfo[playerid][pName], action);
	ProxDetector(radius, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

cmd:number(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /number [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Человек не найден!!");
	}

	new
		
		string[96];

	format(string, sizeof string, "Владелец: %s. Телефон: %i", PlayerInfo[targetid][pName], PlayerInfo[targetid][pPhoneNumber]);

	return SendClientMessage(playerid, COLOR_WHITE, "%s", string);
}

cmd:togphone(playerid, params[])
{
	if (PlayerInfo[playerid][pDonateRank] < 1 && PlayerInfo[playerid][pAdmin] < 1 && PlayerInfo[playerid][pLeader] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не VIP/Админ/Лидер!");
	}

	if (PhoneOnline[playerid])
	{
		PhoneOnline[playerid] = 0;

		return Phone_ProxText(playerid, "включил телефон", 30.0);
	}

	PhoneOnline[playerid] = 1;

	return Phone_ProxText(playerid, "выключил телефон", 30.0);
}

alias:sms("txt")
cmd:sms(playerid, params[])
{
	if (PlayerInfo[playerid][pMuted] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У вас бан чата!");
	}

	if (phoneTaken[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас нет телефона");
	}

	extract params -> new string:target[24], string:result[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sms [id] [текст]");

	new
		
		string[256];


	// IP-like spam: report to admins and drop
	if (Chat_CountNumbers(params) >= 4)
	{
		format(string, sizeof string, "[SMS]: %s[%i]: %s", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, string, 1);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "[Security] Не спамь!");
	}

	if (Rekl[playerid] == 1 && Chat_HasLink(params))
	{
		format(string, sizeof string, "[БЧ][SMS]: %s[%i]: %s", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, string, 1);
		PlayerInfo[playerid][pMuteTime] = 10800;
		PlayerInfo[playerid][pMuted] = 1;

		return SendClientMessage(playerid, COLOR_LIGHTRED, "Вы получили бан чата на 3 часа. /mm - репорт");
	}

	new studio = News_FindByCode(strval(target));

	if (studio != -1)
	{
		if (!News_SmsEnabled(studio))
		{
			return SendClientMessage(playerid, COLOR_GREY, "Приём SMS отключен");
		}

		if (PlayerInfo[playerid][pPhoneBalance] <= 0)
		{
			format(string, sizeof string, "SMS: %s. Получатель: %s", result, g_news_title[studio]);
			SendClientMessage(playerid, 0xFDE640AA, "%s", string);
			SendClientMessage(playerid, COLOR_GRAD1, "- Сообщение не доставлено, не достаточно средств");

			return Phone_ProxText(playerid, "достаёт мобильник");
		}

		// the text can be a ringtone PlayerInfo[playerid][pName]: it is sold through SMS
		for (new r; r < sizeof g_ringtone_name; r++)
		{
			if (!strcmp(result, g_ringtone_name[r], true))
			{
				new price = News_RingPrice(studio);

				if (PlayerInfo[playerid][pPhoneBalance] < price)
				{
					return SendClientMessage(playerid, COLOR_GRAD1, "- Сообщение не доставлено, не достаточно средств");
				}

				SendClientMessage(playerid, 0xFDE640AA, "SMS: Спасибо за покупку! Установлен рингтон '%s'. Отправитель: %s", g_ringtone_name[r], g_news_title[studio]);
				SendClientMessage(playerid, COLOR_WHITE, "Чтобы прослушать рингтон, введите /play");
				PlayerInfo[playerid][pPhoneCall] = g_ringtone_sound[r];
				PlayerInfo[playerid][pPhoneBalance] -= price;
				FracBank[0][fInfo:studio] += price;

				format(string, sizeof string, "[Рингтон] %s купил(a) рингтон '%s'", PlayerInfo[playerid][pName], g_ringtone_name[r]);
				SendFamilyMessage(g_news_faction[studio], COLOR_YELLOW2, string);

				return 1;
			}
		}

		new price = News_SmsPrice(studio);

		format(string, sizeof string, "[Смс - Эфир] %s. Отправитель: %s[%i]", result, PlayerInfo[playerid][pName], playerid);
		SendFamilyMessage(g_news_faction[studio], COLOR_YELLOW2, string);
		SendClientMessage(playerid, 0xFDE640AA, "SMS: %s. Получатель: %s", result, g_news_title[studio]);
		PlayerInfo[playerid][pPhoneBalance] -= price;
		FracBank[0][fInfo:studio] += price;

		return 1;
	}

	new targetid = Player_FromText(target);

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}



	if (PhoneOnline[targetid] > 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "Телефон абонента выключен...");

		return Phone_ProxText(playerid, "достаёт мобильник");
	}

	if (PlayerInfo[playerid][pPhoneBalance] <= 0)
	{
		SendClientMessage(playerid, 0xFDE640AA, "SMS: %s. Получатель: %s", result, PlayerInfo[targetid][pName]);
		SendClientMessage(playerid, COLOR_GRAD1, "- Сообщение не доставлено, не достаточно средств");

		return Phone_ProxText(playerid, "достаёт мобильник");
	}

	PlayerInfo[playerid][pPhoneBalance] -= 20;

	SendClientMessage(targetid, 0xFDE640AA, "SMS: %s. Отправитель: %s[%i]", result, PlayerInfo[playerid][pName], playerid);
	PlayerPlaySound(targetid, 1052, 0.0, 0.0, 0.0);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);

	SendClientMessage(playerid, 0xFDE640AA, "SMS: %s. Получатель: %s[%i]", result, PlayerInfo[targetid][pName], targetid);

	if (PlayerEx[targetid][VarEx] > 1)
	{
		SendClientMessage(playerid, COLOR_GREY, "- Данный игрок AFK");
	}

	SendClientMessage(playerid, COLOR_WHITE, "- Сообщение доставлено");

	return Phone_ProxText(playerid, "достаёт мобильный телефон");
}

cmd:call(playerid, params[])
{
	if (PlayerInfo[playerid][pPhoneBalance] <= 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "[0] Сумма на вашем счету не достаточна для совершения звонка");

		return Phone_ProxText(playerid, "набирает телефонный номер");
	}

	if (phoneTaken[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас нет телефона");
	}

	extract params -> new phonenumb; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /call [номер]");

	Phone_ProxText(playerid, "достаёт телефон", 30.0);

	if (phonenumb == PlayerInfo[playerid][pPhoneNumber])
	{
		SendClientMessage(playerid, COLOR_GRAD2, "Линия занята");
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:13);

		return 1;
	}

	new studio = News_FindByCode(phonenumb);

	if (studio != -1)
	{
		if (!News_SmsEnabled(studio))
		{
			return SendClientMessage(playerid, COLOR_GREY, "Прямой эфир отключен...");
		}

		new
			string[144],
			price = News_SmsPrice(studio);

		format(string, sizeof string, "[Звонок] В студию звонит %s: Введите /yes [%i], чтобы ответить", PlayerInfo[playerid][pName], playerid);
		SendFamilyMessage(g_news_faction[studio], COLOR_YELLOW2, string);
		SendClientMessage(playerid, COLOR_WHITE, "Чтобы повесить трубку введите /h");
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:11);
		studioCall[playerid] = 1;
		PlayerInfo[playerid][pPhoneBalance] -= price;
		FracBank[0][fInfo:studio] += price;

		return 1;
	}

	if (Mobile[playerid] != NO_PLAYER)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Вы уже разговариваете по телефону ");
	}

	if (phonenumb != 0)
	{
		foreach (new i : Player)
		{
			if (PlayerInfo[i][pPhoneNumber] != phonenumb)
			{
				continue;
			}

			if (PhoneOnline[i] > 0)
			{
				return SendClientMessage(playerid, COLOR_GREY, "Телефон абонента выключен...");
			}

			if (Mobile[i] != NO_PLAYER)
			{
				break;
			}

			new string[96];

			Mobile[playerid] = i;
			SendClientMessage(i, COLOR_YELLOW2, "Входящий звонок от: {FEBC41}%s", PlayerInfo[playerid][pName]);
			SendClientMessage(i, COLOR_WHITE, "Введите /p, чтобы ответить");
			PlayerPlaySound(i, PlayerInfo[i][pPhoneCall], 0.0, 0.0, 0.0);
			format(string, sizeof string, "У %s звонит мобильник", PlayerInfo[i][pName]);
			SendClientMessage(playerid, COLOR_WHITE, "Чтобы завершить звонок введите /h");
			ProxDetector(30.0, i, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
			SetPlayerSpecialAction(playerid, SPECIAL_ACTION:11);
			CellTime[playerid] = 1;

			return 1;
		}
	}

	SendClientMessage(playerid, COLOR_GRAD2, "Ошиблись номером");
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);

	return 1;
}

alias:pickup("p")
cmd:pickup(playerid, params[])
{
	if (Mobile[playerid] != NO_PLAYER)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Вы уже разговариваете...");
	}

	foreach (new i : Player)
	{
		if (Mobile[i] != playerid)
		{
			continue;
		}

		Mobile[playerid] = i;
		SendClientMessage(i, COLOR_GRAD2, "Поднял(а) трубку телефона.");
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_USECELLPHONE);
		Phone_ProxText(playerid, "ответил на звонок", 30.0);
		PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
		break;
	}

	return 1;
}

alias:hangup("h")
cmd:hangup(playerid, params[])
{
	new caller = Mobile[playerid];

	if (caller >= 0 && caller < MAX_PLAYERS && IsPlayerConnected(caller))
	{
		SendClientMessage(caller, COLOR_GRAD2, "Абонент положил(a) трубку");
		SetPlayerSpecialAction(caller, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
		CellTime[caller] = 0;
		Mobile[caller] = NO_PLAYER;
		SendClientMessage(playerid, COLOR_GRAD2, "Вы положили трубку.");
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
		Phone_ProxText(playerid, "положил трубку", 30.0);

		Mobile[playerid] = NO_PLAYER;
		CellTime[playerid] = 0;

		return 1;
	}

	SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
	for (new studio = 0; studio < 3; studio++)
	{
		if (Live_State(playerid, studio) == LIVE_PHONE)
		{
			Live_SetState(playerid, studio, LIVE_NONE);
		}
	}

	studioCall[playerid] = 0;
	Tel[playerid] = 255;

	return 1;
}
