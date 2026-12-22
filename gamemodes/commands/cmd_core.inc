// audit cmd-migration: Pawn.CMD infrastructure (flags, access check, admin action log)
// Command flags: low 4 bits = minimal admin level (PlayerInfo[][pAdmin]).
// Bits 8..30: faction access, bit (7 + n) allows members and leaders of faction n (1..23).

#if defined _RLS_CMD_CORE_INC
	#endinput
#endif
#define _RLS_CMD_CORE_INC

#define CMD_ADMIN_MASK (0xF)
#define CMD_ADMIN_1    (1)
#define CMD_ADMIN_2    (2)
#define CMD_ADMIN_3    (3)
#define CMD_ADMIN_4    (4)
#define CMD_ADMIN_5    (5)
#define CMD_ADMIN_6    (6)

// Command is also allowed for rcon admins (IsPlayerAdmin) regardless of level.
#define CMD_RCON_OK    (0x10)

// Faction access: a command is allowed for members/leaders of any listed faction (CMD_FRAC(1) | CMD_FRAC(2)).
// When admin level and faction bits are both set, either one is enough.
#define CMD_FRAC(%0)   (1 << (7 + (%0)))
#define CMD_FRAC_MASK  (0x7FFFFF00)
#define CMD_FRAC_COP   (CMD_FRAC(1) | CMD_FRAC(2) | CMD_FRAC(10) | CMD_FRAC(21))
#define CMD_FRAC_ARM   (CMD_FRAC_COP | CMD_FRAC(3) | CMD_FRAC(19))
#define CMD_FRAC_MEDIC (CMD_FRAC(4) | CMD_FRAC(22))
#define CMD_FRAC_GANG  (CMD_FRAC(12) | CMD_FRAC(13) | CMD_FRAC(15) | CMD_FRAC(17) | CMD_FRAC(18))

// Index guard for table-style arrays: both bounds (audit cmd-migration)
#define CMD_IN_RANGE(%0,%1) ((%0) >= 0 && (%0) < sizeof(%1))

forward OnPlayerCommandReceived(playerid, cmd[], params[], flags);

stock SendAdminActionToAdmins(playerid, const action[])
{
	new
		
		msg[144];

	format(msg, sizeof msg, "[Админ] %s: %s", PlayerInfo[playerid][pName], action);
	Broadcast_Admin(COLOR_GRAD1, msg, 1);

	return 1;
}

// Account name used as a file name: reject anything that could escape the working directory.
stock bool:CMD_IsValidNick(const account[])
{
	new len = strlen(account);

	if (len < 3 || len >= MAX_PLAYER_NAME)
	{
		return false;
	}

	for (new i = 0; i < len; i++)
	{
		new c = account[i];

		if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_' || c == '[' || c == ']' || c == '.' || c == '$' || c == '=' || c == '@' || c == '(' || c == ')'))
		{
			return false;
		}
	}

	return true;
}

// Only digits, dots and '*' wildcards: the text goes to SendRconCommand.
stock bool:CMD_IsValidIp(const ip[])
{
	new len = strlen(ip);

	if (len < 7 || len > 15)
	{
		return false;
	}

	for (new i = 0; i < len; i++)
	{
		if (!((ip[i] >= '0' && ip[i] <= '9') || ip[i] == '.' || ip[i] == '*'))
		{
			return false;
		}
	}

	return true;
}

// Second-factor gate used by some admin commands (admin panel PIN, bcrypt, see dialog 2934).
// This is not a permission level, so it stays outside of flags.
stock bool:AdminPanelAccess(playerid)
{
	if (adminAccess[playerid] == 1)
	{
		return true;
	}

	Auth_ShowPinDialog(playerid);

	return false;
}

public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	if (gPlayerLogged[playerid] == 0)
	{
		return 0;
	}

	if (logs == 1)
	{

		
		printf("Command: /%s | %s", cmd, PlayerInfo[playerid][pName]);
	}

	new
		need = flags & CMD_ADMIN_MASK,
		fraction = flags & CMD_FRAC_MASK;

	if (need == 0 && fraction == 0)
	{
		return 1;
	}

	if (need > 0 && PlayerInfo[playerid][pAdmin] >= need)
	{
		return 1;
	}

	if ((flags & CMD_RCON_OK) && IsPlayerAdmin(playerid))
	{
		return 1;
	}

	if (fraction != 0)
	{
		new
			member = PlayerInfo[playerid][pMember],
			leader = PlayerInfo[playerid][pLeader];

		if ((member >= 1 && member <= 23 && (fraction & CMD_FRAC(member))) || (leader >= 1 && leader <= 23 && (fraction & CMD_FRAC(leader))))
		{
			return 1;
		}

		SendClientMessage(playerid, COLOR_GRAD1, "Вам не доступна данная команда!");

		return 0;
	}

	SendClientMessage(playerid, COLOR_GRAD1, "Вы не уполномочены использовать эту команду!");

	return 0;
}
