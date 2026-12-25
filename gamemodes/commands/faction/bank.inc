// commands: faction/bank
#if defined _RLS_CMD_FACTION_BANK_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_BANK_INC

static Bank_Put(playerid, amount)
{
	new row = Bank_Find(PlayerInfo[playerid][pMember]);

	if(row == -1 || g_bank_list[row][bankWithdrawRank] == -1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if(amount < 1 || amount > BANK_MAX_AMOUNT)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неправильный количество денег!");
	}

	if(PlayerInfo[playerid][pCash] < amount)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег!");
	}

	new msg[96];

	Cash_Add(playerid, -(amount));
	Bank_Add(row, amount);
	format(msg, sizeof msg, "Вы положили в банк %s: %i вирт", g_bank_list[row][bankLabel], amount);
	SendClientMessage(playerid, 0x6495EDFF, "%s", msg);

	if(g_bank_list[row][bankKind] == BANK_MAFIA)
	{
		format(msg, sizeof msg, "%s положил в банк мафии %i вирт", PlayerInfo[playerid][pName], amount);
		SendFamilyMessage(g_bank_list[row][bankFaction], COLOR_YELLOW2, msg);
	}

	return 1;
}


flags:gbank(CMD_FRAC_GANG)
cmd:gbank(playerid, params[])
{
	return Bank_Show(playerid, false);
}


flags:gbankwithdraw(CMD_FRAC_GANG)
cmd:gbankwithdraw(playerid, params[])
{
	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /gbankwithdraw [количество]");

	return Bank_Withdraw(playerid, amount);
}


flags:gbankput(CMD_FRAC_GANG)
cmd:gbankput(playerid, params[])
{
	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /gbankput [количество]");

	return Bank_Put(playerid, amount);
}


flags:mafiabalance(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:mafiabalance(playerid, params[])
{
	return Bank_Show(playerid, false);
}


flags:mafiawithdraw(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:mafiawithdraw(playerid, params[])
{
	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /mafiawithdraw [количество]");

	return Bank_Withdraw(playerid, amount);
}


flags:mafiabankput(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:mafiabankput(playerid, params[])
{
	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /mafiabankput [количество]");

	return Bank_Put(playerid, amount);
}


flags:kazna(CMD_FRAC(7))
cmd:kazna(playerid, params[])
{
	return Bank_Show(playerid, true);
}


flags:kaznawithdraw(CMD_FRAC(7))
cmd:kaznawithdraw(playerid, params[])
{
	if(PlayerInfo[playerid][pLeader] != 7)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не мэр!");
	}

	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /kaznawithdraw [сумма]");

	return Bank_Withdraw(playerid, amount);
}
