// commands: admin/punish
#if defined _RLS_CMD_ADMIN_PUNISH_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_PUNISH_INC

flags:getip(CMD_ADMIN_4)
cmd:getip(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /getip [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new
		
		ip[16];

	GetPlayerIp(targetid, ip, sizeof ip);
	SendClientMessage(playerid, 0x6495EDFF, "[%s] IP: %s", PlayerInfo[targetid][pName], ip);

	return 1;
}

flags:prison(CMD_ADMIN_2)
cmd:prison(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /prison [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}


	
	SendClientMessage(targetid, COLOR_LIGHTRED, "Вы были посажены в тюрьму администратором %s", PlayerInfo[playerid][pName]);

	WantedPoints[targetid] = 0;
	WantedLevel[targetid] = 0;
	PlayerInfo[targetid][pJailed] = 4;
	PlayerInfo[targetid][pJailTime] = 3600;
	SetPlayerInterior(targetid, 0);
	SetPlayerPos(targetid, 5508.3706, 1244.7594, 23.1886);
	Weapons_Reset(targetid);
	ResetPlayerWeapons(targetid);
	SendAdminActionToAdmins(playerid, "посадил игрока в тюрьму");

	return 1;
}

flags:unprison(CMD_ADMIN_2)
cmd:unprison(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /unprison [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}


	
	SendClientMessage(playerid, COLOR_WHITE, "Игрок вытащен из тюрьмы!");
	SendClientMessage(targetid, COLOR_WHITE, "Администратор %s вытащил вас из тюрьмы.", PlayerInfo[playerid][pName]);

	PlayerInfo[targetid][pJailTime] = 0;
	PlayerInfo[targetid][pCheatWarns] = 0;
	PlayerInfo[targetid][pJailed] = 0;
	TogglePlayerControllable(targetid, true);
	SpawnPlayer(targetid);
	SendAdminActionToAdmins(playerid, "освободил игрока из тюрьмы");

	return 1;
}

flags:mute(CMD_ADMIN_1)
cmd:mute(playerid, params[])
{
	extract params -> new player:targetid, mins = 0; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /mute [id] [минуты]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (mins < 0 || mins > 10080)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Время должно быть в пределах 1-10080 минут!");
	}




	if (PlayerInfo[targetid][pMuted] == 0 && mins > 0)
	{
		PlayerInfo[targetid][pMuteTime] = mins * 60;
		PlayerInfo[targetid][pMuted] = 1;
		PlayerInfo[targetid][pRespect] -= 2;
		printf("%s muted %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
		SendClientMessageToAll(COLOR_LIGHTRED, "%s получил бан чата от администратора %s ", PlayerInfo[targetid][pName], PlayerInfo[playerid][pName]);
	}
	else if (PlayerInfo[targetid][pMuted] == 1)
	{
		PlayerInfo[targetid][pMuted] = 0;
		PlayerInfo[targetid][pMuteTime] = 0;
		printf("%s can talk again", PlayerInfo[targetid][pName]);
		SendClientMessageToAll(COLOR_LIGHTRED, "Администратор %s снял бан чата у %s ", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	}
	else
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /mute [id] [минуты]");
	}

	return 1;
}

flags:mutelist(CMD_ADMIN_1)
cmd:mutelist(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	new
				count = 0;

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pMuted] == 1)
		{
			SendClientMessage(playerid, COLOR_LIGHTGREEN, "%s [ID: %i] | %i секунд", PlayerInfo[i][pName], i, PlayerInfo[i][pMuteTime]);
			count++;
		}
	}

	if (count == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нет игроков с баном чата");
	}

	SendClientMessage(playerid, COLOR_ISPOLZUY, "Всего: %i человек!", count);

	return 1;
}

flags:kick(CMD_ADMIN_1)
cmd:kick(playerid, params[])
{
	extract params -> new player:targetid, string:reason[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /kick [id] [причина]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (PlayerInfo[playerid][pLevel] < 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pAdmin] > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Администратор не может быть кикнут!");
	}



	PlayerInfo[targetid][pRespect] -= 5;
	SendClientMessageToAll(COLOR_LIGHTRED, "Администратор %s кикнул %s. Причина: %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], reason);
	DelayKick(targetid);

	return 1;
}

flags:skick(CMD_ADMIN_3)
cmd:skick(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /skick [id]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (PlayerInfo[playerid][pLevel] < 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pAdmin] > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Администратор не может быть кикнут!");
	}

	DelayKick(targetid);
	SendClientMessage(playerid, COLOR_LIGHTRED, "Игрок кикнут");

	return 1;
}

flags:offban(CMD_ADMIN_4)
cmd:offban(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME], string:reason[96]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /offban [Ник] [Причина]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "locked", 1); // audit mysql

	new
		
		msg[160];

	format(msg, sizeof msg, "[OFFBAN] Администратор %s забанил %s. Причина: %s ", PlayerInfo[playerid][pName], acct, reason);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);

	return 1;
}

flags:unban(CMD_ADMIN_3)
cmd:unban(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /unban [ник]");

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "locked", 0); // audit mysql

	new
		
		msg[128];

	format(msg, sizeof msg, "[Разбан] Администратор %s разбанил %s", PlayerInfo[playerid][pName], acct);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);

	return 1;
}

flags:offip(CMD_ADMIN_6)
cmd:offip(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_GRAD1, "Введите: /offip [ник]");

	if (!CMD_AccountExists(playerid, acct))
	{
		return 1;
	}

	Acc_SetInt(acct, "ip_check", 0); // audit mysql


	SendClientMessage(playerid, COLOR_GRAD1, "Proverkaip  с %s снята", acct);
	SendAdminActionToAdmins(playerid, "снял проверку IP оффлайн аккаунту");

	return 1;
}

flags:unwarn(CMD_ADMIN_6)
cmd:unwarn(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /unwarn [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pWarns] <= 0)
	{
		return SendClientMessage(playerid, COLOR_RED, "Варнов нет");
	}


	
	PlayerInfo[targetid][pWarns]--;
	PlayerInfo[targetid][pUnwarnTime] = 0;
	PlayerInfo[targetid][pUnwarns] = 0;
	SendClientMessage(playerid, COLOR_RED, "Предупреждения с %s сняты", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_GREEN, "C Вас снят Warn");
	SendAdminActionToAdmins(playerid, "снял варн игроку");

	return 1;
}

// ---- bans ------------------------------------------------------------------

// Shows the stored registration/last IP of an online target to admins (audit cmd-migration).
stock CMD_ShowBanInfo(targetid)
{
	if (!IsPlayerConnected(targetid))
	{
		return;
	}

	new
		ip[16],
		last_ip[16],
		reg_ip[16],
		msg[160];

	GetPlayerIp(targetid, ip, sizeof ip);
	Acc_GetString(targetid, pBoundIp, last_ip); // audit mysql
	Acc_GetString(targetid, pRegIp, reg_ip);

	format(msg, sizeof msg, "- Ник: [%s] | IP: [%s] | R: [IP: %s] | L: [IP: %s]", PlayerInfo[targetid][pName], ip, reg_ip, last_ip);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);
}

flags:ban(CMD_ADMIN_2)
cmd:ban(playerid, params[])
{
	extract params -> new player:targetid, string:reason[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /ban [id] [причина]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (PlayerInfo[targetid][pAdmin] > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Администратор не может быть забанен!");
	}



	PlayerInfo[targetid][pLocked] = 1;
	PlayerInfo[targetid][pRespect] -= 20;
	SendClientMessageToAll(COLOR_LIGHTRED, "Администратор: %s забанил %s. Причина: %s ", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], reason);
	SendClientMessage(targetid, COLOR_LIGHTRED, "- Ваш аккаунт заблокирован. Подайте заявку на разблокировку на сайте: Forum.ru");
	SendClientMessage(targetid, COLOR_WHITE, "Введите /q, чтобы выйти!");
	CMD_ShowBanInfo(targetid);
	DelayKick(targetid);

	return 1;
}

flags:sban(CMD_ADMIN_3)
cmd:sban(playerid, params[])
{
	extract params -> new player:targetid, string:reason[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sban [id] [причина]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		msg[144];

	
	PlayerInfo[targetid][pLocked] = 1;
	format(msg, sizeof msg, "Sban | Админ: %s забанил игрока: %s | Причина: %s ", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], reason);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);
	CMD_ShowBanInfo(targetid);
	DelayKick(targetid);

	return 1;
}

flags:banip(CMD_ADMIN_3)
cmd:banip(playerid, params[])
{
	extract params -> new string:ip[16]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /banip [IP адрес]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!CMD_IsValidIp(ip))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Неверный формат IP адреса!");
	}

	new
		
		msg[96];

	format(msg, sizeof msg, "banip %s", ip);
	SendRconCommand(msg);
	SendRconCommand("reloadbans");
	
	format(msg, sizeof msg, "%s забанил IP: %s", PlayerInfo[playerid][pName], ip);
	Broadcast_Admin(COLOR_LIGHTRED, msg, 1);
	Log_Admin(msg);

	return 1;
}

flags:unbanip(CMD_ADMIN_5)
cmd:unbanip(playerid, params[])
{
	extract params -> new string:ip[16]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /unbanip [IP адрес]");

	if (!CMD_IsValidIp(ip))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Неверный формат IP адреса!");
	}

	new
		
		msg[96];

	format(msg, sizeof msg, "unbanip %s", ip);
	SendRconCommand(msg);
	SendRconCommand("reloadbans");
	
	format(msg, sizeof msg, "%s разбанил IP: %s", PlayerInfo[playerid][pName], ip);
	Broadcast_Admin(COLOR_GREEN, msg, 1);
	Log_Admin(msg);

	return 1;
}

// ---- lists / ip lookups ------------------------------------------------------

flags:warnmans(CMD_ADMIN_5)
cmd:warnmans(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	new
				count = 0;

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pWarns] >= 1)
		{
			SendClientMessage(playerid, COLOR_LIGHTGREEN, "- %s [ID: %i] | Варнов: %i ", PlayerInfo[i][pName], i, PlayerInfo[i][pWarns]);
			count++;
		}
	}

	if (count == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нет игроков с Варнами");
	}

	SendClientMessage(playerid, COLOR_WHITE, "Всего: %i человек!", count);

	return 1;
}

flags:vipmans(CMD_ADMIN_5)
cmd:vipmans(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	new
				count = 0;

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pDonateRank] >= 1)
		{
			SendClientMessage(playerid, COLOR_LIGHTGREEN, "- %s [ID: %i] | %i ", PlayerInfo[i][pName], i, PlayerInfo[i][pDonateRank]);
			count++;
		}
	}

	if (count == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нет игроков с Вип аккаунтом");
	}

	SendClientMessage(playerid, COLOR_WHITE, "Всего: %i человек!", count);

	return 1;
}

flags:offallip(CMD_ADMIN_5)
cmd:offallip(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pIpCheck] == 1)
		{
			PlayerInfo[i][pIpCheck] = 0;
			SendClientMessage(playerid, COLOR_WHITE, "Выполнено");
		}
	}

	SendAdminActionToAdmins(playerid, "отключил проверку IP всем игрокам");

	return 1;
}

flags:pgetip(CMD_ADMIN_4)
cmd:pgetip(playerid, params[])
{
	extract params -> new string:ip[16]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /pgetip [ip]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	SendClientMessage(playerid, COLOR_REDD, "Игроки с данного IP адреса:");

	new
				playerip[16];

	foreach (new i : Player)
	{
		GetPlayerIp(i, playerip, sizeof playerip);

		if (!strcmp(playerip, ip))
		{
			SendClientMessage(playerid, COLOR_WHITE, "[%i] %s | IP %s", i, PlayerInfo[i][pName], playerip);
		}
	}

	return 1;
}

flags:agetip(CMD_ADMIN_4)
cmd:agetip(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /agetip [Ник]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!CMD_IsValidNick(acct))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Недопустимое имя аккаунта!");
	}

	CMD_QueryAccountInfo(playerid, acct, CMD_INFO_LASTIP);

	return 1;
}

flags:agetipreg(CMD_ADMIN_4)
cmd:agetipreg(playerid, params[])
{
	extract params -> new string:acct[MAX_PLAYER_NAME]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /agetipreg [Ник]");

	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	if (!CMD_IsValidNick(acct))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Недопустимое имя аккаунта!");
	}

	CMD_QueryAccountInfo(playerid, acct, CMD_INFO_REGIP);

	return 1;
}

flags:warn(CMD_ADMIN_2)
cmd:warn(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	extract params -> new player:targetid, string:reason[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /warn [id] [причина]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new

		text[160];

	
	PlayerInfo[targetid][pWarns] += 1;
	PlayerInfo[targetid][pRespect] -= 10;
	PlayerInfo[targetid][pMember] = 0;
	PlayerInfo[targetid][pLeader] = 0;
	PlayerInfo[targetid][pJob] = 0;

	if (PlayerInfo[targetid][pWarns] >= 3)
	{
		new ip[16];

		GetPlayerIp(targetid, ip, sizeof ip);
		PlayerInfo[targetid][pRespect] -= 20;
		PlayerInfo[targetid][pLocked] = 1;
		SendClientMessageToAll(COLOR_LIGHTRED, "Администратор %s забанил %s [3 предупреждения]. Причина: %s ", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], reason);
		format(text, sizeof text, "- Ник: [%s] IP: [%s]", PlayerInfo[targetid][pName], ip);
		Broadcast_Admin(COLOR_LIGHTRED, text, 1);
		DelayKick(targetid);

		return 1;
	}

	SendClientMessageToAll(COLOR_LIGHTRED, "Администратор %s выдал Warn %s. Причина: %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], reason);
	SendClientMessage(targetid, COLOR_LIGHTRED, "- Для снятия Warna подайте заявку в личном меню /mm - [8] Доступ к игре");
	OnPlayerUpdateRL(targetid);
	DelayKick(targetid);

	return 1;
}

flags:jail(CMD_ADMIN_2)
cmd:jail(playerid, params[])
{
	if (!AdminPanelAccess(playerid))
	{
		return 1;
	}

	extract params -> new player:targetid, minutes; else return SendClientMessage(playerid, COLOR_WHITE, "(( Введите: /jail [id] [минуты], /jail id 0 - вытащить из тюрьмы ))");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (minutes < 0 || minutes > 1000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Время: от 0 до 1000 минут");
	}



	if (minutes == 0)
	{
		PlayerInfo[targetid][pJailed] = 0;
		PlayerInfo[targetid][pJailTime] = 0;
		SetPlayerInterior(targetid, 0);
		SetPlayerVirtualWorld(targetid, 0);
		SetPlayerPos(targetid, 1553.4962, -1675.2714, 16.1953);
		SetPlayerFacingAngle(targetid, 95.0636);
		SendClientMessage(targetid, COLOR_LIGHTRED, "Вы были освобождены из тюрьмы администратором");
		SendClientMessage(playerid, COLOR_LIGHTRED, "Вы освободили %s из тюрьмы", PlayerInfo[targetid][pName]);
		SendAdminActionToAdmins(playerid, "освободил игрока из тюрьмы");

		return 1;
	}

	SendClientMessage(playerid, COLOR_LIGHTRED, "Вы посадили %s в тюрьму", PlayerInfo[targetid][pName]);
	Weapons_Reset(targetid);
	ResetPlayerWeapons(targetid);
	WantedPoints[targetid] = 0;
	SetPlayerInterior(targetid, 6);
	SetPlayerPos(targetid, 264.1425, 77.4712, 1001.0391);
	SetPlayerFacingAngle(targetid, 263.0160);
	PlayerInfo[targetid][pJailed] = 1;
	PlayerInfo[targetid][pJailPlace] = 1;
	PlayerInfo[targetid][pJailTime] = minutes * 60;
	SendClientMessage(targetid, COLOR_LIGHTRED, "Вы были посажены в тюрьму администратором на %i минут(ы)", minutes);
	SendAdminActionToAdmins(playerid, "посадил игрока в тюрьму");

	return 1;
}
