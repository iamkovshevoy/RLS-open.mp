// commands: admin/server
#if defined _RLS_CMD_ADMIN_SERVER_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_SERVER_INC

// audit cmd-migration: admin commands, batch 1 (moved from OnPlayerCommandText)

flags:cl(CMD_ADMIN_1)
cmd:cl(playerid, params[])
{
	for(new i = 0; i < 101; i++)
	{
		SendClientMessageToAll(0x00000000, "");
	}

	return 1;
}


flags:payday(CMD_ADMIN_6)
cmd:payday(playerid, params[])
{
	PayDay();
	SendAdminActionToAdmins(playerid, "запустил PayDay");

	return 1;
}


flags:clearad(CMD_ADMIN_2)
cmd:clearad(playerid, params[])
{
	ChatText = " ";
	SendClientMessage(playerid, COLOR_YELLOW, "Объявления очищены");

	return 1;
}


flags:clearchat(CMD_ADMIN_5)
cmd:clearchat(playerid, params[])
{
	for(new i = 0; i < 96; i++)
	{
		SendClientMessageToAll(COLOR_WHITE, "");
	}

	return 1;
}


flags:reloadbans(CMD_ADMIN_6)
cmd:reloadbans(playerid, params[])
{
	new

		msg[144];

	SendRconCommand("reloadbans");
	SendClientMessage(playerid, COLOR_WHITE, "Бан-лист перезагружен.");
	format(msg, sizeof msg, " Admin %s reload banlist.", PlayerInfo[playerid][pName]);
	Log_Admin(msg);

	return 1;
}


flags:savehouse(CMD_ADMIN_6)
cmd:savehouse(playerid, params[])
{
	Prop_SaveNow();
	OnPropUpdate();
	SendClientMessage(playerid, COLOR_GRAD1, "Сохранены дома и бизы");

	return 1;
}


flags:rest(CMD_ADMIN_6)
cmd:rest(playerid, params[])
{
	Broadcast_Ooc(COLOR_REDD, "Внимание! Рестарт сервера через 30 секунд!");
	SaveAccounts(true);
	SaveMaterials();
	SaveGZ();
	OnPropUpdate();
	SaveBankMafia();
	SaveBankFrac();
	SendClientMessage(playerid, COLOR_GRAD1, "Сохранено");
	Prop_SaveNow();
	SendClientMessage(playerid, COLOR_GRAD1, "Сохранены дома и бизы");

	return 1;
}


flags:saveall(CMD_ADMIN_6)
cmd:saveall(playerid, params[])
{
	SaveAccounts(true);
	SaveMaterials();
	SaveGZ();
	OnPropUpdate();
	SaveBankMafia();
	SaveBankFrac();
	SendClientMessage(playerid, COLOR_GRAD1, "Сохранено");

	return 1;
}


flags:weather(CMD_ADMIN_3)
cmd:weather(playerid, params[])
{
	extract params -> new weather; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /weather [id погоды]");

	if(weather < 0 || weather > 45)
	{
		return SendClientMessage(playerid, COLOR_GREY, "ID Погоды не может быть меньше 0 и больше 45!");
	}

	SetWeather(weather);
	SendClientMessage(playerid, COLOR_WHITE, "Погода изменена!");
	SendAdminActionToAdmins(playerid, "изменил погоду");

	return 1;
}


flags:settime(CMD_ADMIN_6)
cmd:settime(playerid, params[])
{
	extract params -> new hour; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /settime [час] (0-23)");

	if(hour < 0 || hour > 23)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Час должен быть в пределах 0-23!");
	}

	new msg[64];

	SetWorldTime(hour);
	format(msg, sizeof msg, "Время установлено на %i часов.", hour);
	Broadcast_All(COLOR_WHITE, msg);

	return 1;
}

// audit cmd-migration: admin commands, batch 5 (service / world / vehicles)

flags:logi(CMD_ADMIN_6)
cmd:logi(playerid, params[])
{
	if(logs == 1)
	{
		logs = 0;
		SendClientMessage(playerid, COLOR_REDD, "LOGS отключены!");
	}
	else
	{
		logs = 1;
		SendClientMessage(playerid, COLOR_REDD, "LOGS Включены!");
	}

	return 1;
}


flags:aad(CMD_ADMIN_1)
cmd:aad(playerid, params[])
{
	extract params -> new string:text[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /aad [сообщение]");

	if(!AdminPanelAccess(playerid))
	{
		return 1;
	}

	new

		msg[128];

	format(msg, sizeof msg, "Администратор %s: %s", PlayerInfo[playerid][pName], text);
	Broadcast_Ooc(COLOR_LIGHTRED, msg);

	return 1;
}


flags:gmx(CMD_ADMIN_6)
cmd:gmx(playerid, params[])
{
	if(!AdminPanelAccess(playerid))
	{
		return 1;
	}

	for(new i = 0; i < 20; i++)
	{
		SendClientMessage(playerid, COLOR_GREY, " ");
	}

	SendClientMessageToAll(COLOR_YELLOW2, "{ECF2B6}Внимание! Происходит рестарт сервера, это займёт менее 30 секунд");
	SendClientMessageToAll(COLOR_YELLOW2, "{ECF2B6}Администрация {E1F52F}Samp Role Play {ECF2B6}приносит извинения, за предоставленные неудобства");

	foreach (new i : Player)
	{
		GameTextForPlayer(i, "~r~RESTART", 5000, 0);
	}

	print("/gmx");
	SaveAccounts(true);
	SaveMaterials();
	SaveGZ();
	OnPropUpdate();
	OnPlayerUpdateRL(playerid);
	GameModeExitFunc();

	return 1;
}


flags:alogin(CMD_ADMIN_1)
cmd:alogin(playerid, params[])
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_AdminPin,
		DIALOG_STYLE:DIALOG_STYLE_INPUT,
		"Доступ администратора",
		"Введите пароль от административной панели",
		"Ок",
		"Отмена"
	);

	return 1;
}


flags:serverexit(CMD_ADMIN_6)
cmd:serverexit(playerid, params[])
{
	SendAdminActionToAdmins(playerid, "остановил сервер (exit)");
	SendRconCommand("exit");

	return 1;
}


flags:ahelp(CMD_ADMIN_1)
cmd:ahelp(playerid, params[])
{
	if(PlayerInfo[playerid][pLevel] < 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");
	}

	if(!AdminPanelAccess(playerid))
	{
		return 1;
	}

	Dialog_Open(
		playerid,
		Dialog:Dlg_AdminHelp,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"Команды администратора",
		"- 1 уровень админки\n- 2 уровень админки\n- 3 уровень админки\n- 4 уровень админки\n- 5 уровень админки\n- 6 уровень админки",
		"Выбрать",
		"Отмена"
	);

	return 1;
}


flags:adminkey(CMD_ADMIN_2)
cmd:adminkey(playerid, params[])
{
	extract params -> new string:pin[AUTH_SECRET_MAX + 1]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /adminkey [PIN, 4-32 символа]");

	if(!AdminPanelAccess(playerid))
	{
		return 1;
	}

	// audit bcrypt: the PIN is stored as a bcrypt hash and is never echoed back
	if(!Auth_BeginSecretSet(playerid, AUTH_SECRET_PIN, pin))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "PIN не изменён.");
	}

	return 1;
}


flags:geton(CMD_ADMIN_1)
alias:geton("online")
cmd:geton(playerid, params[])
{
	extract params -> new string:account[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GREY, "Введите: /geton [имя_аккаунта]");

	if(!CMD_IsValidNick(account))
	{
		return SendClientMessage(playerid, COLOR_RED, "Недопустимое имя аккаунта!");
	}

	CMD_QueryAccountInfo(playerid, account, CMD_INFO_LASTVISIT);

	return 1;
}


flags:otvet(CMD_ADMIN_1)
cmd:otvet(playerid, params[])
{
	extract params -> new player:targetid, string:text[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /otvet [id] [Текст]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}



	SendClientMessage(targetid, COLOR_YELLOW, "Вам ответил %s: %s", PlayerInfo[playerid][pName], text);

	return 1;
}

alias:admin("a")
flags:admin(CMD_ADMIN_1)
cmd:admin(playerid, params[])
{
	if(isnull(params))
	{
		return SendClientMessage(playerid, COLOR_GREEN, "Вводите: (/a)dmin [чат]");
	}

	new
		title[64],
		result[64],
		text[192];

	switch(PlayerInfo[playerid][pAdmin])
	{
		case 1: strcat(title, "{bef574}<Админ Чат> {Помощник Модератора}", sizeof title);
		case 2: strcat(title, "{5da130}<Админ Чат> {Мл.Модератор}", sizeof title);
		case 3: strcat(title, "{ff0033}<Админ Чат> {Модератор}", sizeof title);
		case 4: strcat(title, "{ff0033}<Админ Чат> {Гл.Модератор}", sizeof title);
		case 5: strcat(title, "{ff0033}<Админ Чат> {Рп Админ}", sizeof title);
		case 6: strcat(title, "{FFA500}<Админ Чат> {Гл.Пиарщик}", sizeof title);
		case 7: strcat(title, "{ff0033}<Админ Чат> {Вебмастер}", sizeof title);
		case 8: strcat(title, "{ff0033}<Админ Чат> {Скриптёр}", sizeof title);
		case 999: strcat(title, "{ff0033}<Админ Чат> {Зам.Гл Админа}", sizeof title);
		case 9999: strcat(title, "{FFA500}<Админ Чат> {Гл.Админ}", sizeof title);
		default: strcat(title, "Модератор", sizeof title);
	}

	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, "* %s {7fff00}%s  %s", title, PlayerInfo[playerid][pName], result);
	SendAdminMessage(COLOR_RED, text);

	return 1;
}
