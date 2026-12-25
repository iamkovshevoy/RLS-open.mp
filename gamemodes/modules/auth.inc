// audit bcrypt: authentication on top of MySQL accounts (modules/accounts.inc) with bcrypt for every secret:
// account password, admin panel PIN and the IP-change security key. MD5 is not supported anywhere.
// g_auth_busy / g_auth_session, g_acc_* globals, AUTH_* constants and prototypes are declared in rls.pwn next to gPlayerLogged.

#if defined _RLS_AUTH_INC
	#endinput
#endif
#define _RLS_AUTH_INC

stock bool:Auth_IsBcrypt(const hash[])
{
	return (hash[0] == '$' && hash[1] == '2');
}


stock bool:Auth_PasswordValid(playerid, const password[])
{
	new len = strlen(password);

	if(len < AUTH_PASSWORD_MIN || len > AUTH_PASSWORD_MAX)
	{

		SendClientMessage(playerid, COLOR_GRAD1, "Пароль должен быть от %i до %i символов!", AUTH_PASSWORD_MIN, AUTH_PASSWORD_MAX);

		return false;
	}

	return true;
}


stock bool:Auth_SecretValid(playerid, const secret[])
{
	new len = strlen(secret);

	if(len < AUTH_SECRET_MIN || len > AUTH_SECRET_MAX)
	{

		SendClientMessage(playerid, COLOR_GRAD1, "Ключ должен быть от %i до %i символов!", AUTH_SECRET_MIN, AUTH_SECRET_MAX);

		return false;
	}

	return true;
}

// A callback is applied only to the same connection that started the operation.
stock bool:Auth_SessionOk(playerid, session)
{
	return (playerid >= 0 && playerid < MAX_PLAYERS && IsPlayerConnected(playerid) && g_auth_session[playerid] == session);
}

// Same, and the slot must still hold the same account.
stock bool:Auth_AccountOk(playerid, session, accountid)
{
	return (Auth_SessionOk(playerid, session) && accountid > 0 && g_acc_id[playerid] == accountid);
}


// samp_bcrypt passes custom arguments to its callbacks in an order that differs between bcrypt_hash and bcrypt_verify (seen in a live login),
// so no custom arguments are used: what a callback needs is remembered here, per player, before the call. g_auth_busy keeps one operation per player.
static g_bc_session[MAX_PLAYERS], g_bc_account[MAX_PLAYERS], g_bc_arg[MAX_PLAYERS];

static Bc_Remember(playerid, arg = 0)
{
	g_bc_session[playerid] = g_auth_session[playerid];
	g_bc_account[playerid] = g_acc_id[playerid];
	g_bc_arg[playerid] = arg;
}

// ---- registration ---------------------------------------------------------

// Returns false (and keeps the dialog flow to the caller) if the password was rejected.
stock bool:Auth_BeginRegister(playerid, const password[])
{
	if(g_auth_busy[playerid] || !g_acc_ready[playerid] || g_acc_id[playerid] > 0)
	{
		return false;
	}

	if(!Auth_PasswordValid(playerid, password))
	{
		return false;
	}

	g_auth_busy[playerid] = true;
	printf("[auth] register: hashing started for %i", playerid); // audit auth trace
	Bc_Remember(playerid);
	bcrypt_hash(playerid, "Auth_OnRegisterHash", password, AUTH_BCRYPT_COST);

	return true;
}


public Auth_OnRegisterHash(playerid, hashid)
{
	new session = g_bc_session[playerid];

	printf("[auth] register: hash ready for %i (args: hashid %i, session %i; stored session %i; connected %i)", playerid, hashid, session, g_auth_session[playerid], _:IsPlayerConnected(playerid)); // audit auth trace
	if(!Auth_SessionOk(playerid, session))
	{
		return 0;
	}

	new hash[BCRYPT_HASH_LENGTH], query[256];

	bcrypt_get_hash(hash);

	// INSERT IGNORE: a duplicate nick (race with another connection) gives 0 affected rows instead of an error
	mysql_format(g_sql, query, sizeof query,
		"INSERT IGNORE INTO `"ACC_TABLE"` (`name`, `password_hash`) VALUES ('%e', '%e')", PlayerInfo[playerid][pName], hash);
	mysql_tquery(g_sql, query, "Auth_OnRegisterInserted", "iis", playerid, session, hash);

	return 1;
}


public Auth_OnRegisterInserted(playerid, session, const hash[])
{
	if(!Auth_SessionOk(playerid, session))
	{
		return 0;
	}

	g_auth_busy[playerid] = false;
	printf("[auth] register: insert done for %i, rows %i, id %i", playerid, cache_affected_rows(), cache_insert_id()); // audit auth trace

	if(cache_affected_rows() < 1 || cache_insert_id() <= 0)
	{
		SendClientMessage(playerid, COLOR_LIGHTRED, "Не удалось создать аккаунт: ник уже занят.");
		DelayKick(playerid);

		return 1;
	}

	g_acc_id[playerid] = cache_insert_id();
	g_acc_hash[playerid][0] = EOS;
	strcat(g_acc_hash[playerid], hash, BCRYPT_HASH_LENGTH);
	gPlayerAccount[playerid] = 1;

	OnPlayerRegister(playerid);
	PlayerPlaySound(playerid, 1183, 0.0, 0.0, 0.0);

	static rulesdialog[1300];

	format(rulesdialog, sizeof(rulesdialog), "%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
		RulesMSG[0], RulesMSG[1], RulesMSG[2], RulesMSG[3], RulesMSG[4], RulesMSG[5], RulesMSG[6], RulesMSG[7], RulesMSG[8], RulesMSG[9], RulesMSG[10],
		RulesMSG[11], RulesMSG[12], RulesMSG[13], RulesMSG[14], RulesMSG[15], RulesMSG[16], RulesMSG[17], RulesMSG[18], RulesMSG[19], RulesMSG[20], RulesMSG[21]);
	Dialog_Open(playerid, Dialog:Dlg_RegisterRules, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Правила сервера Samp Role Play", rulesdialog, "Далее >>", "");

	return 1;
}

// ---- login ----------------------------------------------------------------

// Returns false when the attempt was not started. Wrong password / unknown account kicks, as before.
stock bool:Auth_BeginLogin(playerid, const password[])
{
	if(g_auth_busy[playerid])
	{
		return false;
	}

	if(!g_acc_ready[playerid])
	{
		// the account lookup has not finished yet, ask for the password again
		Auth_ShowEntry(playerid);

		return false;
	}

	if(g_acc_id[playerid] <= 0 || !Auth_IsBcrypt(g_acc_hash[playerid]))
	{
		Auth_LoginFailed(playerid);

		return true;
	}

	g_auth_busy[playerid] = true;
	printf("[auth] login: verifying %i (account %i)", playerid, g_acc_id[playerid]); // audit auth trace
	Bc_Remember(playerid);
	bcrypt_verify(playerid, "Auth_OnLoginVerify", password, g_acc_hash[playerid]);

	return true;
}


stock Auth_LoginFailed(playerid)
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_InfoOnly,
		DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
		"Пароль не верный!",
		"{FF6347}Вы были кикнуты с сервера\nПричина: 'Не верный пароль'\nВведите '/q', чтобы выйти",
		"Ок",
		""
	);
	DelayKick(playerid);
}


public Auth_OnLoginVerify(playerid, bool:success)
{
	new session = g_bc_session[playerid], accountid = g_bc_account[playerid];

	printf("[auth] login: verify result %i for %i (args: session %i, account %i; stored session %i, account %i)", _:success, playerid, session, accountid, g_auth_session[playerid], g_acc_id[playerid]); // audit auth trace
	if(!Auth_AccountOk(playerid, session, accountid))
	{
		return 0;
	}

	if(!success)
	{
		g_auth_busy[playerid] = false;
		Auth_LoginFailed(playerid);

		return 1;
	}

	// password is right: load the full account row; g_auth_busy stays set until it arrives
	static query[ACC_SELECT_QUERY_SIZE];

	Acc_LoadQuery(accountid, query, sizeof query);
	mysql_tquery(g_sql, query, "Auth_OnLoaded", "iii", playerid, session, accountid);

	return 1;
}


public Auth_OnLoaded(playerid, session, accountid)
{
	if(!Auth_AccountOk(playerid, session, accountid))
	{
		return 0;
	}

	g_auth_busy[playerid] = false;

	if(cache_num_rows() != 1)
	{
		print("[auth] account row is missing after a successful password check");
		DelayKick(playerid);

		return 1;
	}

	printf("[auth] login: account row loaded for %i", playerid); // audit auth trace
	Acc_Fill(playerid);

	// property keys outside of their tables (old 255 markers, broken rows) mean "nothing": every later index use relies on this
	if(PlayerInfo[playerid][pHouseKey] < 0 || PlayerInfo[playerid][pHouseKey] >= sizeof(HouseInfo))
	{
		PlayerInfo[playerid][pHouseKey] = NO_HOUSE;
	}

	if(!((PlayerInfo[playerid][pBusinessKey] >= 0 && PlayerInfo[playerid][pBusinessKey] < sizeof(BizzInfo)) || (PlayerInfo[playerid][pBusinessKey] >= 100 && PlayerInfo[playerid][pBusinessKey] - 100 < sizeof(SBizzInfo))))
	{
		PlayerInfo[playerid][pBusinessKey] = NO_BUSINESS;
	}

	if(PlayerInfo[playerid][pWorkshopKey] < 0 || PlayerInfo[playerid][pWorkshopKey] >= sizeof(AvtoInfo))
	{
		PlayerInfo[playerid][pWorkshopKey] = NO_WORKSHOP;
	}

	Acc_SyncShadow(playerid);

	new empty[1];

	OnPlayerLogin(playerid, empty);

	return 1;
}

// ---- password change ------------------------------------------------------

stock bool:Auth_BeginChange(playerid, const password[], source)
{
	if(g_auth_busy[playerid] || g_acc_id[playerid] <= 0)
	{
		return false;
	}

	if(!Auth_PasswordValid(playerid, password))
	{
		return false;
	}

	g_auth_busy[playerid] = true;
	Bc_Remember(playerid, source);
	bcrypt_hash(playerid, "Auth_OnChangeHash", password, AUTH_BCRYPT_COST);

	return true;
}


public Auth_OnChangeHash(playerid, hashid)
{
	new session = g_bc_session[playerid], source = g_bc_arg[playerid], accountid = g_bc_account[playerid];

	if(!Auth_AccountOk(playerid, session, accountid))
	{
		return 0;
	}

	g_auth_busy[playerid] = false;

	new hash[BCRYPT_HASH_LENGTH], query[256];

	bcrypt_get_hash(hash);
	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `password_hash` = '%e' WHERE `id` = %i", hash, accountid);

	mysql_tquery(g_sql, query);

	g_acc_hash[playerid][0] = EOS;
	strcat(g_acc_hash[playerid], hash, BCRYPT_HASH_LENGTH);

	if(source == AUTH_CHANGE_NICK)
	{
		OnPlayerUpdateRL(playerid);
		SendClientMessage(playerid, COLOR_YELLOW2, "Пропишите Ваш новый ник в окне Samp");
		SendClientMessage(playerid, COLOR_WHITE, "Введите /q, чтобы выйти!");
		OnPropUpdate();
		format(WantNickChange[playerid], MAX_PLAYER_NAME, "");
		DelayKick(playerid);

		return 1;
	}

	SendClientMessage(playerid, COLOR_GREEN, "Пароль успешно изменён");
	SendClientMessage(playerid, COLOR_GREEN, "Нажмите клавишу F8, чтобы сделать скриншот");

	return 1;
}

// ---- admin PIN and IP security key ----------------------------------------------

stock Auth_ShowPinDialog(playerid)
{
	if(g_acc_pin_hash[playerid][0])
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_AdminPin,
			DIALOG_STYLE:DIALOG_STYLE_INPUT,
			"Доступ администратора",
			"Введите PIN административной панели",
			"Ок",
			"Отмена"
		);
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_AdminPin,
			DIALOG_STYLE:DIALOG_STYLE_INPUT,
			"Доступ администратора",
			"PIN ещё не задан.\nПридумайте PIN (4-32 символа) и введите его:",
			"Ок",
			"Отмена"
		);
	}
}

// Starts hashing of a new PIN / IP key. Returns false if it was refused (busy, no account, bad length).
stock bool:Auth_BeginSecretSet(playerid, kind, const secret[])
{
	if(g_auth_busy[playerid] || g_acc_id[playerid] <= 0)
	{
		return false;
	}

	if(kind != AUTH_SECRET_PIN && kind != AUTH_SECRET_IPKEY)
	{
		return false;
	}

	if(!Auth_SecretValid(playerid, secret))
	{
		return false;
	}

	g_auth_busy[playerid] = true;
	Bc_Remember(playerid, kind);
	bcrypt_hash(playerid, "Auth_OnSecretHash", secret, AUTH_BCRYPT_COST);

	return true;
}


public Auth_OnSecretHash(playerid, hashid)
{
	new session = g_bc_session[playerid], kind = g_bc_arg[playerid], accountid = g_bc_account[playerid];

	if(!Auth_AccountOk(playerid, session, accountid))
	{
		return 0;
	}

	g_auth_busy[playerid] = false;

	new hash[BCRYPT_HASH_LENGTH], query[256];

	bcrypt_get_hash(hash);

	if(kind == AUTH_SECRET_PIN)
	{
		mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `admin_pin_hash` = '%e' WHERE `id` = %i", hash, accountid);

		mysql_tquery(g_sql, query);
		g_acc_pin_hash[playerid][0] = EOS;
		strcat(g_acc_pin_hash[playerid], hash, BCRYPT_HASH_LENGTH);

		if(adminAccess[playerid] != 1 && PlayerInfo[playerid][pAdmin] > 0)
		{
			Auth_PinGranted(playerid);
		}
		else
		{
			SendClientMessage(playerid, COLOR_GREEN, "PIN администратора изменён.");
		}

		return 1;
	}

	mysql_format(g_sql, query, sizeof query, "UPDATE `"ACC_TABLE"` SET `ip_key_hash` = '%e' WHERE `id` = %i", hash, accountid);

	mysql_tquery(g_sql, query);
	g_acc_ipkey_hash[playerid][0] = EOS;
	strcat(g_acc_ipkey_hash[playerid], hash, BCRYPT_HASH_LENGTH);
	PlayerInfo[playerid][pIpCheck] = 1;
	SendClientMessage(playerid, COLOR_GREEN, "Ключ безопасности сохранён. Запомните его, он не отображается.");
	SendClientMessage(playerid, COLOR_WHITE, "Проверка по IP адресу включена!");

	return 1;
}

// Returns false if the check was not started; the caller keeps its own flow in that case.
stock bool:Auth_BeginSecretCheck(playerid, kind, const secret[])
{
	if(g_auth_busy[playerid] || g_acc_id[playerid] <= 0)
	{
		return false;
	}

	if(kind == AUTH_SECRET_PIN && g_acc_pin_hash[playerid][0])
	{
		g_auth_busy[playerid] = true;
		Bc_Remember(playerid, kind);
		bcrypt_verify(playerid, "Auth_OnSecretVerify", secret, g_acc_pin_hash[playerid]);

		return true;
	}

	if(kind == AUTH_SECRET_IPKEY && g_acc_ipkey_hash[playerid][0])
	{
		g_auth_busy[playerid] = true;
		Bc_Remember(playerid, kind);
		bcrypt_verify(playerid, "Auth_OnSecretVerify", secret, g_acc_ipkey_hash[playerid]);

		return true;
	}

	return false;
}


public Auth_OnSecretVerify(playerid, bool:success)
{
	new session = g_bc_session[playerid], kind = g_bc_arg[playerid], accountid = g_bc_account[playerid];

	if(!Auth_AccountOk(playerid, session, accountid))
	{
		return 0;
	}

	g_auth_busy[playerid] = false;

	if(kind == AUTH_SECRET_PIN)
	{
		if(success && PlayerInfo[playerid][pAdmin] > 0)
		{
			Auth_PinGranted(playerid);
		}
		else
		{
			DelayKick(playerid);
		}

		return 1;
	}

	if(!success)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_InfoOnly,
			DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
			"Ошибка",
			"{FF6347}Вы были кикнуты с сервера\nПричина: 'Не верный ключ безопасности'\nВведите '/q', чтобы выйти",
			"Ок",
			""
		);
		DelayKick(playerid);

		return 1;
	}

	// key is right: the current address becomes the trusted one
	new ip[16];

	GetPlayerIp(playerid, ip, sizeof ip);

	Acc_SetStr(PlayerInfo[playerid][pName], "bound_ip", ip);
	gPlayerLogged[playerid] = 1;
	Player_EnterGame(playerid);
	TogglePlayerControllable(playerid, true);

	return 1;
}


stock Auth_PinGranted(playerid)
{
	new pip[16], string[128];

	GetPlayerIp(playerid, pip, sizeof pip);

	adminAccess[playerid] = 1;
	format(string, sizeof string, "[%i] %s авторизовался", playerid, PlayerInfo[playerid][pName]);
	Broadcast_Admin(COLOR_LIGHTRED, string, 1);
	format(string, sizeof string, "- IP: %s | Админ лвл: %i", pip, PlayerInfo[playerid][pAdmin]);
	Broadcast_Admin(COLOR_LIGHTRED, string, 6);
	TogglePlayerControllable(playerid, true);
}

// ---- callback hooks (y_hooks) ---------------------------------------------------

hook OnPlayerConnect(playerid)
{
	g_auth_busy[playerid] = false;
	g_auth_session[playerid]++;

	// the account lookup is started from OnPlayerConnect (core/connect.inc), after every hook, when pName is surely filled

	return 1;
}

forward Heal_OnDisconnect(playerid);

hook OnPlayerDisconnect(playerid, reason)
{
	Cp_Clear(playerid);
	Cp_ClearRace(playerid);
	Cp_Icon_Free(playerid);
	Heal_OnDisconnect(playerid);

	// pending DelayKick() timers of this slot become stale
	Live_End(playerid);
	Live_Clear(playerid);
	KillTimer(loadtimer[playerid]);
	Label_Free(taxiFareLabel3d[playerid]);
	loadtimer[playerid] = 0;
	g_kick_epoch[playerid]++;
	g_kick_pending[playerid] = false;
	g_ping_strikes[playerid] = 0;
	gunOfferSeller[playerid] = INVALID_PLAYER_ID;
	g_name_check_busy[playerid] = false;

	// audit mysql: only the leaving player is saved, together with the time of the last visit
	new year, month, day, hour, minute, second;

	getdate(year, month, day);
	gettime(hour, minute, second);
	PlayerInfo[playerid][pLastLoginDay] = day;
	PlayerInfo[playerid][pLastLoginMonth] = month;
	PlayerInfo[playerid][pLastLoginHour] = hour;
	PlayerInfo[playerid][pLastLoginMinute] = minute;
	OnPlayerUpdateRL(playerid);

	g_auth_busy[playerid] = false;
	g_auth_session[playerid]++;

	return 1;
}
