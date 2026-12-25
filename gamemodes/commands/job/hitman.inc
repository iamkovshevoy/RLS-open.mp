// commands: job/hitman
#if defined _RLS_CMD_JOB_HITMAN_INC
	#endinput
#endif
#define _RLS_CMD_JOB_HITMAN_INC

flags:hmask(CMD_FRAC(23))
cmd:hmask(playerid, params[])
{
	if(!IsPlayerInRangeOfPoint(playerid, 7.0, -384.8364, -1438.8953, 26.3203))
	{
		return SendClientMessage(playerid, -1, "Ты не в раздевалке");
	}

	return Dialog_Open(playerid, Dialog:Dlg_MaskMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Маскировка", "Строитель\nПолицейский\nФБР\nСват\nМедик\nЯкудза\nПрохожий\nВагос\nГрув\nБаллас\nЭль Коронос\n", "Выбрать", "Отмена");
}


flags:portable(CMD_FRAC(23))
cmd:portable(playerid, params[])
{
	if(ConnectedToPC[playerid] == 255)
	{
		ConnectedToPC[playerid] = 0;

		return SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Вы закрыли свой ноутбук.");
	}

	SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Вы открыли свой ноутбук и зашли в базу данных Агентства.");
	SendClientMessage(playerid, COLOR_WHITE, "|___ Агентство___|");
	SendClientMessage(playerid, COLOR_YELLOW2, "|");
	SendClientMessage(playerid, COLOR_YELLOW2, "| - Contracts");
	SendClientMessage(playerid, COLOR_YELLOW2, "| - Givehit");
	SendClientMessage(playerid, COLOR_YELLOW2, "| - Ranks");
	SendClientMessage(playerid, COLOR_YELLOW2, "| - Logout");
	SendClientMessage(playerid, COLOR_WHITE, "|______________|00:00|");
	ConnectedToPC[playerid] = 255;

	return 1;
}


cmd:contract(playerid, params[])
{
	extract params -> new player:targetid, amount; else return SendClientMessage(playerid, COLOR_GRAD1, " * Использование: /contract [playerid/PartOfName] [amount]");

	return Contract_Place(playerid, targetid, amount);
}

#define CONTRACT_COP_MIN (3000)

// Checks both players and puts the contract (/contract, /newcontract)
stock Contract_Place(playerid, targetid, amount)
{
	if(amount < 1000 || amount > 100000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "   Сумма контрактов должна быть минимум $1000, и максимум $100000!");
	}

	if(PlayerInfo[playerid][pLevel] < 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, " * Вы должны быть 1 уровня, чтобы класть контракты.");
	}

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "   Это не активный игрок.");
	}

	// the bounty of a player who has not logged in yet would be overwritten by the account load
	if(gPlayerLogged[targetid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "   Этот игрок ещё не вошёл в игру.");
	}

	new
		targetAgent = (PlayerInfo[targetid][pMember] == 23 || PlayerInfo[targetid][pLeader] == 23),
		ownAgent = (PlayerInfo[playerid][pMember] == 23);

	if(targetAgent && ownAgent)
	{
		return SendClientMessage(playerid, COLOR_GREY, " * Нельзя заказать контракт на члена вашего агентства!");
	}

	if(targetAgent)
	{
		return SendClientMessage(playerid, COLOR_GREY, " * Вы не можете заказать этого человека!");
	}

	if(ownAgent)
	{
		return SendClientMessage(playerid, COLOR_GREY, " * Эта команда вам недоступна!");
	}

	if(IsACop(targetid) && amount < CONTRACT_COP_MIN)
	{
		return SendClientMessage(playerid, COLOR_GREY, " * Контракт на копа должен быть не меньше $3000!");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, " * Вы не можете заказать себя!");
	}

	if(PlayerInfo[playerid][pCash] < amount)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, " * У вас не хватает денег!");
	}

	new

		string[128];


	Cash_Add(playerid, -(amount));
	PlayerInfo[targetid][pBounty] += amount;
	format(string, sizeof string, " * %s положил контракт за голову %s на сумму $%i.", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName], amount);
	SendFamilyMessage(FACTION_HITMAN, COLOR_YELLOW, string);
	SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Вы положили контракт на %s за $%i.", PlayerInfo[targetid][pName], amount);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	OnPlayerUpdateRL(playerid);
	OnPlayerUpdateRL(targetid);

	return 1;
}


cmd:newcontract(playerid, params[])
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_ContractTarget,
		DIALOG_STYLE:DIALOG_STYLE_INPUT,
		"Новый контракт",
		"Введите ID игрока, которого хотите заказать",
		"Далее",
		"Отмена"
	);

	return 1;
}


cmd:takecontract(playerid, params[])
{
	if(!IsAHit(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не состоите в Агентстве!");
	}

	// the same rank as for "Contracts" in /portable
	if(PlayerInfo[playerid][pRank] < 2)
	{
		return SendClientMessage(playerid, COLOR_GREY, "  Хитман 2 или выше рангом может просматривать контракты!");
	}

	return Hit_ShowContracts(playerid);
}
