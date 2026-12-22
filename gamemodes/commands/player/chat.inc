// commands: player/chat
#if defined _RLS_CMD_PLAYER_CHAT_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_CHAT_INC

static bool:Chat_Allowed(playerid)
{
	if (Flood[playerid] > 0)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "Не флуди!");

		return false;
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас бан чата");

		return false;
	}

	return true;
}

cmd:me(playerid, params[])
{
	if (!Chat_Allowed(playerid))
	{
		return 1;
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /me [действие]");
	}

	new
		
		result[64],
		string[128];

	strmid(result, params, 0, strlen(params), sizeof result);
	
	format(string, sizeof string, "%s %s", PlayerInfo[playerid][pName], result);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	SetPlayerChatBubble(playerid, result, COLOR_PURPLE, 30.0, 10000);
	Flood[playerid] = 4;

	return 1;
}

alias:shout("s")
cmd:shout(playerid, params[])
{
	if (!Chat_Allowed(playerid))
	{
		return 1;
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/s)hout [текст]");
	}

	new
		
		result[64],
		string[128];

	strmid(result, params, 0, strlen(params), sizeof result);
	
	format(string, sizeof string, "- %s кричит: %s!", PlayerInfo[playerid][pName], result);
	ProxDetector(60.0, playerid, string, COLOR_WHITE, COLOR_WHITE, COLOR_WHITE, COLOR_FADE1, COLOR_FADE2);
	Flood[playerid] = 4;

	if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		ApplyAnimation(playerid, "ON_LOOKERS", "shout_01", 1000.0, false, false, false, false, 0, FORCE_SYNC:1);
	}

	SetPlayerChatBubble(playerid, result, COLOR_YELLOW, 60.0, 10000);

	return 1;
}

cmd:b(playerid, params[])
{
	if (!Chat_Allowed(playerid))
	{
		return 1;
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /b [сообщение]");
	}

	new
		
		result[64],
		string[128];

	strmid(result, params, 0, strlen(params), sizeof result);

	// same text as the previous chat line: treat it as flood
	new same;

	for (new i; i < strlen(result) && i < sizeof(PText[]); i++)
	{
		if (PText[playerid][i] == result[i])
		{
			same++;
		}
	}

	if (same == strlen(result))
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "Не флуди!");
	}

	format(string, sizeof string, "%s: (( %s ))", PlayerInfo[playerid][pName], result);
	ProxDetector(20.0, playerid, string, COLOR_YELLOW2, COLOR_YELLOW2, COLOR_YELLOW2, COLOR_YELLOW2, COLOR_YELLOW2);
	printf("%s", string);
	Flood[playerid] = 4;

	return 1;
}

alias:ooc("o")
cmd:ooc(playerid, params[])
{
	if (noooc && PlayerInfo[playerid][pAdmin] < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Общий чат выключен администратором!");
	}

	if (PlayerInfo[playerid][pMuted] == 1)
	{
		new string[80];

		format(string, sizeof string, "У Вас бан чата! До снятия: %i секунд(ы)", PlayerInfo[playerid][pMuteTime]);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "%s", string);
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/o)oc [текст]");
	}

	new
		
		result[64],
		string[256];


	// IP-like spam: report to admins, do not broadcast
	if (Chat_CountNumbers(params) >= 4)
	{
		format(string, sizeof string, "В /o | Игрок %s | ID| %i: %s", PlayerInfo[playerid][pName], playerid, params);
		Broadcast_Admin(COLOR_LIGHTRED, string, 1);

		return 1;
	}

	if (Rekl[playerid] == 1 && (strfind(params, "www", true) != -1 || strfind(params, ".ru", true) != -1
		|| strfind(params, ".net", true) != -1 || strfind(params, ".com", true) != -1 || strfind(params, "http", true) != -1))
	{
		format(string, sizeof string, "В /o | Игрок %s| ID | %i | Текст: %s", PlayerInfo[playerid][pName], playerid, params);

		return SendClientMessage(playerid, COLOR_LIGHTRED, "%s", string);
	}

	strmid(result, params, 0, strlen(params), sizeof result);
	format(string, sizeof string, "<< %s[%i]: %s >>", PlayerInfo[playerid][pName], playerid, result);
	Broadcast_Ooc(COLOR_OOC, string);
	printf("%s", string);

	return 1;
}

cmd:id(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /id [id/ник]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new
		
		string[80];

	format(string, sizeof string, "[%i] %s", targetid, PlayerInfo[targetid][pName]);

	return SendClientMessage(playerid, COLOR_WHITE, "%s", string);
}

cmd:time(playerid, params[])
{
	new
		
		string[160],
		year, month, day,
		hour, minute, second;

	if (GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		ApplyAnimation(playerid, "COP_AMBIENT", "Coplook_watch", 4.1, false, false, false, false, 0);
	}

	format(string, sizeof string, "%s взглянул на часы", PlayerInfo[playerid][pName]);
	ProxDetector(25.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	getdate(year, month, day);
	gettime(hour, minute, second);
	Time_ShiftHour(hour);
	hour = shifthour;

	if (month < 1 || month > 12)
	{
		month = 1;
	}

	if (PlayerInfo[playerid][pJailTime] > 0)
	{
		format(string, sizeof string, "~y~%i %s~n~~g~~w~%i:%02i~n~~w~Jail Time Left: %i sec~n~~g~Server 01", day, g_month_names[month - 1], hour, minute, PlayerInfo[playerid][pJailTime]);
	}
	else
	{
		format(string, sizeof string, "~y~%i %s~n~~g~~w~%i:%02i~n~~g~Server 01", day, g_month_names[month - 1], hour, minute);
	}

	GameTextForPlayer(playerid, string, 5000, 1);

	return 1;
}

flags:pm(CMD_ADMIN_1)
alias:pm("ot")
cmd:pm(playerid, params[])
{
	extract params -> new player:targetid, string:text[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /pm [id] [текст]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		string[144];

	

	SendClientMessage(targetid, COLOR_YELLOW, "Ответ от %s: %s", PlayerInfo[playerid][pName], text);
	format(string, sizeof string, "<-Ответ к %s[%i]: %s", PlayerInfo[targetid][pName], targetid, text);
	Broadcast_Admin(0xA85400AA, string, 1);

	return 1;
}

cmd:surr(playerid, params[])
{
	if (PlayerInfo[playerid][pCrimes] < 1)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "Вы не в розыске!");
	}

	if (PlayerCuffed[playerid] > 0)
	{
		return SendClientMessage(playerid, COLOR_LIGHTRED, "Вы не можете поднять руки!");
	}

	new
		
		string[128];

	SendClientMessage(playerid, COLOR_YELLOW2, "Вы подготовились к арресту...");
	format(string, sizeof string, "Диспетчер: %s сдается и ждет арреста. Координаты на GPS , Конец связи", PlayerInfo[playerid][pName]);
	SendRadioMessage(1, COLOR_LIGHTRED, string);
	SendRadioMessage(2, COLOR_LIGHTRED, string);
	SendRadioMessage(3, COLOR_LIGHTRED, string);
	SendRadioMessage(24, COLOR_LIGHTRED, string);
	SendRadioMessage(29, COLOR_LIGHTRED, string);
	SetPlayerColor(playerid, COLOR_WHITE);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_HANDSUP);

	return 1;
}

cmd:radio(playerid, params[])
{
	extract params -> new station; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /radio [0,1,2,3]");

	if (!IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны находиться в машине!");
	}

	switch (station)
	{
		case 0:
		{
			lNews[playerid] = 1;
			gNews[playerid] = 1;
			LvNews[playerid] = 1;
			SendClientMessage(playerid, COLOR_WHITE, "Радио выключено");
		}

		case 1:
		{
			lNews[playerid] = 1;
			gNews[playerid] = 0;
			LvNews[playerid] = 1;
			SendClientMessage(playerid, COLOR_WHITE, "Вы слушаете радио SF News");
		}

		case 2:
		{
			lNews[playerid] = 0;
			gNews[playerid] = 1;
			LvNews[playerid] = 1;
			SendClientMessage(playerid, COLOR_WHITE, "Вы слушаете радио LS News");
		}

		case 3:
		{
			lNews[playerid] = 1;
			gNews[playerid] = 1;
			LvNews[playerid] = 0;
			SendClientMessage(playerid, COLOR_WHITE, "Вы слушаете радио Lv News");
		}

		default: SendClientMessage(playerid, COLOR_WHITE, "Введите: /radio [0,1,2,3]");
	}

	return 1;
}
