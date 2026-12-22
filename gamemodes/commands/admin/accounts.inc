// commands: admin/accounts
#if defined _RLS_CMD_ADMIN_ACCOUNTS_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_ACCOUNTS_INC

forward CMD_OnGetLeader(playerid, session, num);

// Account-name checks run asynchronously: the admin command only starts the query, the action is applied in NameCheck_Done.
#define NAMECHK_RENAME 0

#define NAMECHK_SETNAME 1

#define NAMECHK_DELETE 2

#define NAMECHK_UNBAN 3

#define NAMECHK_NICKREQ 4

forward NameCheck_Done(playerid, session, targetid, targetsession, action, name[]);

stock bool:NameCheck_Begin(playerid, targetid, const name[], action)
{
	if (g_name_check_busy[playerid])
	{
		SendClientMessage(playerid, COLOR_GREY, "Предыдущая проверка имени ещё выполняется.");

		return false;
	}

	g_name_check_busy[playerid] = true;

	new query[160];

	mysql_format(g_sql, query, sizeof query, "SELECT `id` FROM `"ACC_TABLE"` WHERE `name` = '%e' LIMIT 1", name);
	mysql_tquery(g_sql, query, "NameCheck_Done", "iiiiis", playerid, g_auth_session[playerid], targetid, (targetid == INVALID_PLAYER_ID) ? 0 : g_auth_session[targetid], action, name);

	return true;
}

public NameCheck_Done(playerid, session, targetid, targetsession, action, name[])
{
	if (!Auth_SessionOk(playerid, session))
	{
		return 1;
	}

	g_name_check_busy[playerid] = false;

	new bool:exists = (cache_num_rows() > 0);

	if (action == NAMECHK_UNBAN)
	{
		if (!exists)
		{
			return Dialog_Open(playerid, Dialog:Dlg_UnbanRequest, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Подача заявки на снятие бана", "Введите имя_фамилия аккаунта ( латиницей), с которого Вы хотите снять бан", "Ок", "Отмена");
		}

		new msg[128];

		format(msg, sizeof msg, "[Unban] %s просит снять бан с: {FFFFFF}%s", PlayerInfo[playerid][pName], name);
		Broadcast_Admin(COLOR_LIGHTRED, msg, 1);
		format(msg, sizeof msg, "Ваша заявка на снятие бана: {FFFFFF} %s{FFFFFF} ", name);
		SendClientMessage(playerid, COLOR_LIGHTRED, "%s", msg);
		SendClientMessage(playerid, COLOR_LIGHTRED, "Заявка на снятие бана была отправлена администрации сервера");

		return 1;
	}

	if (action == NAMECHK_NICKREQ)
	{
		if (exists)
		{
			SendClientMessage(playerid, COLOR_GREY, "Ник занят!");

			return Dialog_Open(playerid, Dialog:Dlg_NickChangeRequest, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Подача заявки на смену ника", "Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника", "Сменить", "Отмена");
		}

		new msg[128];

		format(WantNickChange[playerid], MAX_PLAYER_NAME, "%s", name);
		format(msg, sizeof msg, "[Заявка на смену ника] %s[%i] просит сменить ник на [%s]", PlayerInfo[playerid][pName], playerid, name);
		Broadcast_Admin(COLOR_ISPOLZUY, msg, 1);
		format(msg, sizeof msg, "Ваша заявка: {FFFFFF} %s{FFFFFF} ", name);
		SendClientMessage(playerid, COLOR_LIGHTRED, "%s", msg);
		SendClientMessage(playerid, COLOR_LIGHTRED, "Заявка на смену ника была отправлена администрации сервера");

		return 1;
	}

	if (action == NAMECHK_DELETE)
	{
		if (!exists)
		{
			return SendClientMessage(playerid, COLOR_RED, "Такого аккаунта не существует!");
		}

		foreach (new i : Player)
		{
			


			if (!strcmp(PlayerInfo[i][pName], name, true))
			{
				return SendClientMessage(playerid, COLOR_RED, "Игрок онлайн, удалить аккаунт нельзя!");
			}
		}

		new query[128], msg[96];

		mysql_format(g_sql, query, sizeof query, "DELETE FROM `"ACC_TABLE"` WHERE `name` = '%e'", name); // audit mysql
		mysql_tquery(g_sql, query);

		format(msg, sizeof msg, "Аккаунт с именем %s был успешно удален!", name);
		SendClientMessage(playerid, COLOR_YELLOW, "%s", msg);
		SendAdminActionToAdmins(playerid, "удалил аккаунт");

		return 1;
	}

	if (exists)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Ник занят!");
	}

	if (!Auth_SessionOk(targetid, targetsession) || g_acc_id[targetid] <= 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок вышел или аккаунт не загружен!");
	}

	if (action == NAMECHK_RENAME)
	{
		

		OnPlayerUpdateRL(targetid);
		Acc_Rename(g_acc_id[targetid], name); // audit mysql: the account row is renamed, no copy is left under the old nick
		SendClientMessageToAll(COLOR_RED, "%s переименован в %s", PlayerInfo[targetid][pName], name);
		DelayKick(targetid);

		return 1;
	}

	if (strcmp(WantNickChange[targetid], name, true))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок успел передумать, повторите команду.");
	}

	format(changenam, sizeof changenam, "%s", WantNickChange[targetid]);
	SendClientMessage(targetid, COLOR_GREEN, "Ваш ник был одобрен");
	SendClientMessage(targetid, COLOR_REDD, "Обязательно введите новый пароль иначе Вы потеряете доступ к вашему аккаунту!");
	ChangeName(targetid);
	SendAdminActionToAdmins(playerid, "одобрил смену ника игроку");

	return 1;
}

flags:rename(CMD_ADMIN_5)
cmd:rename(playerid, params[])
{
	extract params -> new player:targetid, string:newname[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GRAD2, "Использование: /rename [id] [Новое_имя]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (!CMD_IsValidNick(newname))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Недопустимое имя!");
	}

	if (g_acc_id[targetid] <= 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У игрока нет загруженного аккаунта!");
	}

	NameCheck_Begin(playerid, targetid, newname, NAMECHK_RENAME);

	return 1;
}

static const g_leader_labels[22][20] = { "LSPD", "FBI", "ARMY SF", "MEDICS", "LCN", "YAKUZA", "MARYA", "KAZINO", "SFNEWS", "SFPD", "LICENSERS", "BALLAS", "VAGOS", "RM", "GROVE", "LSNEWS", "AZTEC", "RIFA", "ARMY LV", "LVNEWS", "LVPD", "LOS SANTOS MCHS" };

flags:getleader(CMD_ADMIN_4)
cmd:getleader(playerid, params[])
{
	extract params -> new num; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /getleader [номер фракции]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (num < 1 || num > sizeof(g_leader_labels))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Ошибка");
	}

	new query[160];

	// audit mysql: leaders are read from the accounts table (the old logs/logi/leaders.ini file is gone)
	mysql_format(g_sql, query, sizeof query, "SELECT `name` FROM `"ACC_TABLE"` WHERE `leader` = %i ORDER BY `id` LIMIT 5", num);
	mysql_tquery(g_sql, query, "CMD_OnGetLeader", "iii", playerid, g_auth_session[playerid], num);

	return 1;
}

public CMD_OnGetLeader(playerid, session, num)
{
	if (!Auth_SessionOk(playerid, session) || num < 1 || num > sizeof(g_leader_labels))
	{
		return 0;
	}

	new
		rows = cache_num_rows(),
		value[MAX_PLAYER_NAME];

	if (rows < 1)
	{
		SendClientMessage(playerid, COLOR_WHITE, "%s  -  нет лидера", g_leader_labels[num - 1]);

		return 1;
	}

	for (new i = 0; i < rows; i++)
	{
		cache_get_value_name(i, "name", value, sizeof value);
		SendClientMessage(playerid, COLOR_WHITE, "%s  -  %s", g_leader_labels[num - 1], value);
	}

	return 1;
}

flags:setname(CMD_ADMIN_3)
cmd:setname(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setname [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет такого игрока!");
	}

	if (strlen(WantNickChange[targetid]) < 3 || !CMD_IsValidNick(WantNickChange[targetid]))
	{
		return SendClientMessage(playerid, -1, "Этот игрок не хочет менять ник");
	}

	NameCheck_Begin(playerid, targetid, WantNickChange[targetid], NAMECHK_SETNAME);

	return 1;
}

flags:del(CMD_ADMIN_5)
cmd:del(playerid, params[])
{
	extract params -> new string:account[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GREY, "Введите: /del [name_akkaunt]");

	if (!CMD_IsValidNick(account))
	{
		return SendClientMessage(playerid, COLOR_RED, "Недопустимое имя аккаунта!");
	}

	

	foreach (new i : Player)
	{

		if (!strcmp(PlayerInfo[i][pName], account, true))
		{
			return SendClientMessage(playerid, COLOR_RED, "Игрок онлайн, удалить аккаунт нельзя!");
		}
	}

	NameCheck_Begin(playerid, INVALID_PLAYER_ID, account, NAMECHK_DELETE);

	return 1;
}

flags:offmoney(CMD_ADMIN_6)
cmd:offmoney(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME], amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /offmoney [Ник] [money]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (amount < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Сумма должна быть больше нуля!");
	}

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "donate_money", amount);
	Acc_SetInt(acct, "text", 5); // audit mysql


	SendClientMessage(playerid, COLOR_YELLOW2, "Аккаунт %s. Пополнен на сумму: %i ", acct, amount);
	SendAdminActionToAdmins(playerid, "пополнил оффлайн аккаунт");

	return 1;
}

flags:offleader(CMD_ADMIN_5)
cmd:offleader(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /offleader [ник]");

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "leader", 0);
	Acc_SetInt(acct, "faction", 0);
	Acc_SetInt(acct, "faction_rank", 0);
	Acc_SetInt(acct, "text", 4); // audit mysql

	new
		
		msg[128];

	format(msg, sizeof msg, "[offleader] Администратор %s снял лидерку с %s", PlayerInfo[playerid][pName], acct);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);

	return 1;
}

flags:offadmin(CMD_ADMIN_6)
cmd:offadmin(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /offadmin [ник]");

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "admin_level", 0);
	Acc_SetInt(acct, "donate_rank", 0); // audit mysql


	SendClientMessage(playerid, COLOR_GRAD1, "Админка  с %s снята", acct);
	SendAdminActionToAdmins(playerid, "снял админку оффлайн аккаунту");

	return 1;
}

flags:makeadmin(8 | CMD_RCON_OK)
cmd:makeadmin(playerid, params[])
{
	extract params -> new player:targetid, level; else return SendClientMessage(playerid, COLOR_GRAD2, " Используйте: /makeadmin [ID/часть ника] [Lvl (0-8)]");

	if (level < 0 || level > 8)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Lvl Админки может быть от 0 до 8");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}



	PlayerInfo[targetid][pAdmin] = level;
	printf("%s promoted %s to admin level %i", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], level);
	SendClientMessage(targetid, COLOR_LIGHTBLUE, "Вас назначил %i уровнем админки %s ", level, PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, COLOR_LIGHTBLUE, "Вы назначили %s админом %i уровня.", PlayerInfo[targetid][pName], level);
	SendAdminActionToAdmins(playerid, "назначил админа");

	return 1;
}

flags:makeleader(CMD_ADMIN_4)
cmd:makeleader(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	extract params -> new player:targetid, faction; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /makeleader [id] [Number(1 - 24)]");

	if (faction < 1 || faction >= sizeof g_leader_start)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1 или больше 24!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return 1;
	}

	if (PlayerInfo[targetid][pWarns] >= 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У игрока Warn.");
	}

	new

		text[160];

	
	PlayerInfo[targetid][pLeader] = faction;
	PlayerInfo[targetid][pMember] = faction;
	PlayerInfo[targetid][pJob] = 0;
	PlayerInfo[targetid][pRank] = g_leader_start[faction][0];
	InviteSkin[targetid] = g_leader_start[faction][1];

	if (faction == 3)
	{
		PlayerInfo[targetid][pMilitaryId] = 1;
	}
	else if (faction == 19)
	{
		PlayerInfo[targetid][pMilitaryId] = 2;
	}

	SendClientMessage(targetid, COLOR_REDD, "Используйте клавишу 'Быстрый бег' (пробел по умолчанию)");
	SendClientMessage(targetid, COLOR_REDD, "Используйте клавишу 'Вверх,вниз' (W,S по умолчанию)");
	SendClientMessage(targetid, 0x6495EDFF, "Администратор %s назначил Вас контролировать данную фракцию", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы назначили %s контролировать фракцию номер %i.", PlayerInfo[targetid][pName], faction);
	SendClientMessage(targetid, COLOR_WHITE, "- Заполните заявку на модерацию вашего раздела, на форуме: Forum.ru");
	SendClientMessage(targetid, COLOR_GRAD1, "Если Вы случайно нажали 'Enter' и меню пропало, нажмите 'Enter' еще раз");
	OldSkin[playerid] = GetPlayerSkin(playerid);
	Invite_ToSkinSelect(targetid);
	PlayerInfo[targetid][pModel] = InviteSkin[targetid];
	SetPlayerArmour(targetid, 0);
	SetPlayerHealth(targetid, 100);
	PlayerInfo[targetid][pHP] = 100;
	SetPlayerSkin(targetid, InviteSkin[targetid]);
	format(text, sizeof text, " * %s makeleader %s fract %i.", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], faction);
	Log_Admin(text);
	SendAdminActionToAdmins(playerid, "назначил лидера фракции");
	OnPlayerUpdateRL(targetid);

	return 1;
}

flags:agiverank(CMD_ADMIN_6)
cmd:agiverank(playerid, params[])
{
	extract params -> new player:targetid, rank; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /agiverank [id игрока] [уровень (0 - 23)]");

	if (rank < 0 || rank > 23)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не мене 0 и не более 23!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		text[96];

	
	PlayerInfo[targetid][pRank] = rank;
	SendClientMessage(targetid, 0x6495EDFF, "Вы были повышены в ранге администратором %s", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы повысили %s до %i ранга.", PlayerInfo[targetid][pName], rank);
	format(text, sizeof text, " * %s giverank to %s, rank: %i.", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], rank);
	Log_Admin(text);

	return 1;
}
