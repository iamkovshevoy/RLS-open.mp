// commands: faction/police
#if defined _RLS_CMD_FACTION_POLICE_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_POLICE_INC

// audit cmd-migration: faction commands, batch 1 - police / FBI / army (moved from OnPlayerCommandText)
// Faction access comes only from flags (CMD_FRAC_*), rank checks that depend on the faction stay in the body.

flags:cuff(CMD_FRAC_ARM)
cmd:cuff(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /cuff [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот игрок в оффлайн!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете надеть наручники на самого себя!");
	}

	if (IsACop(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете надеть наручники на законника !");
	}

	if (PlayerCuffed[targetid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок уже в наручниках !");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Рядом с вами никого нет !");
	}

	new car = GetPlayerVehicleID(playerid);

	if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInVehicle(targetid, car))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не в машине, или вы не водитель !");
	}

	new

		msg[128];

	
	SendClientMessage(targetid, 0x6495EDFF, "На Вас надел наручники %s.", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы надели наручники на %s.", PlayerInfo[targetid][pName]);
	format(msg, sizeof msg, "%s надел(а) на %s наручники.", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	TogglePlayerControllable(targetid, false);
	PlayerCuffed[targetid] = 2;
	PlayerCuffedTime[targetid] = 3600;

	return 1;
}

flags:uncuff(CMD_FRAC_COP)
cmd:uncuff(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /uncuff [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете снять наручники с самого себя!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Рядом с вами никого нет !");
	}

	if (!PlayerCuffed[targetid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот игрок не в наручниках !");
	}



	SendClientMessage(targetid, 0x6495EDFF, "С Вас снял наручники %s.", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы сняли наручники с %s.", PlayerInfo[targetid][pName]);
	TogglePlayerControllable(targetid, true);
	PlayerCuffed[targetid] = 0;

	return 1;
}

flags:tazer(CMD_FRAC_COP | CMD_FRAC(7))
cmd:tazer(playerid, params[])
{
	// faction 7 may use the tazer only with rank 3
	if (!IsACop(playerid) && PlayerInfo[playerid][pRank] != 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if (IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Невозможно использовать в машине!");
	}

	if (Tazer[playerid] == 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Перезарядка тайзера ещё не прошла!");
	}

	new suspect = GetClosestPlayer(playerid);

	if (suspect < 0 || suspect >= MAX_PLAYERS || !IsPlayerConnected(suspect))
	{
		return 1;
	}

	if (PlayerCuffed[suspect] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок уже в наручниках !");
	}

	if (GetDistanceBetweenPlayers(playerid, suspect) >= 5)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Рядом с тобой никого нет!");
	}

	if (IsACop(suspect))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете ударить тазером законника");
	}

	if (IsPlayerInAnyVehicle(suspect))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек в машине!");
	}

	new

		msg[128];

	
	SendClientMessage(suspect, 0x6495EDFF, "Вас обездвижил электрошокером %s на 15 секунд.", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы обездвижили электрошокером %s на 15 секунд.", PlayerInfo[suspect][pName]);
	format(msg, sizeof msg, "%s проводит задержание %s ", PlayerInfo[playerid][pName], PlayerInfo[suspect][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	TogglePlayerControllable(suspect, false);
	SetPlayerSpecialAction(suspect, SPECIAL_ACTION_HANDSUP);
	PlayerCuffed[suspect] = 1;
	PlayerCuffedTime[suspect] = 15;
	Tazer[playerid] = 1;
	TazerTime[playerid] = 10;

	return 1;
}

flags:frisk(CMD_FRAC_COP)
cmd:frisk(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /frisk [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете обыскать себя!");
	}

	if (!ProxDetectorS(3.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этого игрока рядом с вами нет !");
	}

	new

		msg[96];

	
	SendClientMessage(playerid, COLOR_WHITE, "Вещи %s", PlayerInfo[targetid][pName]);
	SendClientMessage(playerid, COLOR_GREY, (PlayerInfo[targetid][pDrugs] > 0) ? ("Наркотики.") : ("Пустой карман."));
	SendClientMessage(playerid, COLOR_GREY, (PlayerInfo[targetid][pMats] > 0) ? ("Материалы.") : ("Пустой карман."));
	format(msg, sizeof msg, "%s обыскал %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	SetPlayerSpecialAction(targetid, SPECIAL_ACTION_HANDSUP);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

flags:clear(CMD_FRAC_COP)
cmd:clear(playerid, params[])
{
	new
		member = PlayerInfo[playerid][pMember],
		model,
		bool:needsDistance = true;

	if (PlayerInfo[playerid][pRank] < 2)
	{
		return 1;
	}

	switch (member)
	{
		case 1: model = 596;
		case 10: model = 597;
		case 21: model = 598;
		case 2:
		{
			model = 490;
			needsDistance = false; // FBI works from range
		}
		default: return 1;
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != model)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, (member == 2) ? ("Вы не в машине FBI") : ("Вы не в полицейской машине"));
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /clear [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (needsDistance && !ProxDetectorS(5.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от вас!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете снять розыск себе!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы сняли уровни розыска у %s.", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, 0x6495EDFF, "Офицер %s снял с Вас уровни розыска.", PlayerInfo[playerid][pName]);
	WantedPoints[targetid] = 0;
	WantedLevel[targetid] = 0;

	if (member == 1)
	{
		PlayerInfo[targetid][pWantedStars] = 0;
	}

	SetPlayerWantedLevel(targetid, 0);

	return 1;
}

// audit cmd-migration: faction commands, batch 3 - police / FBI / army utilities and medics

flags:ram(CMD_FRAC_ARM | CMD_ADMIN_3)
cmd:ram(playerid, params[])
{
	for (new i = 0; i < sizeof(HouseInfo); i++)
	{
		if (PlayerToPoint(3, playerid, HouseInfo[i][hEntranceX], HouseInfo[i][hEntranceY], HouseInfo[i][hEntranceZ]))
		{
			SetPlayerVirtualWorld(playerid, i + 50);
			SetPlayerInterior(playerid, HouseInfo[i][hInt]);
			SetPlayerPos(playerid, HouseInfo[i][hExitX], HouseInfo[i][hExitY], HouseInfo[i][hExitZ]);
			PlayerInfo[playerid][pInterior] = HouseInfo[i][hInt];
			PlayerInfo[playerid][pLocation] = i;

			break;
		}
	}

	return 1;
}

flags:wanted(CMD_FRAC_COP)
cmd:wanted(playerid, params[])
{
	new
				count = 0,
		line[144],
		entry[48];

	SendClientMessage(playerid, COLOR_WHITE, "Внимание, разыскиваются:");

	foreach (new i : Player)
	{
		if (PlayerInfo[i][pWantedStars] < 1)
		{
			continue;
		}

		format(entry, sizeof entry, "%s: %i", PlayerInfo[i][pName], PlayerInfo[i][pWantedStars]);

		if (count > 0)
		{
			strcat(line, ", ", sizeof line);
		}

		strcat(line, entry, sizeof line);
		count++;

		if (count == 4)
		{
			SendClientMessage(playerid, COLOR_YELLOW, "%s", line);
			line[0] = EOS;
			count = 0;
		}
	}

	if (count > 0)
	{
		strcat(line, ".", sizeof line);
		SendClientMessage(playerid, COLOR_SALMON, "%s", line);
	}

	return 1;
}

flags:find(CMD_FRAC_COP)
cmd:find(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /find [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не в сети");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	new Float:x, Float:y, Float:z;

	GetPlayerPos(targetid, x, y, z);
	Cp_Set(playerid, x, y, z, 6);

	return 1;
}

flags:givecopkeys(CMD_FRAC_COP)
cmd:givecopkeys(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /givecopkeys [ид]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не в сети");
	}

	new

		msg[128];

	jailKeys[targetid] = 1;

	format(msg, sizeof msg, "Офицер %s выдал ключи от полицейского участка %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

flags:tazerall(CMD_FRAC(2))
cmd:tazerall(playerid, params[])
{
	if (PlayerInfo[playerid][pRank] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	if (IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Невозможно использовать в машине!");
	}

	new suspect = GetClosestPlayer(playerid);

	if (suspect < 0 || suspect >= MAX_PLAYERS || !IsPlayerConnected(suspect) || !ProxDetectorS(6.0, playerid, suspect))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет ни кого рядом");
	}

	new
		
		msg[96];

	format(msg, sizeof msg, "Агент FBI %s оглушил всех на 15 секунд", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	TogglePlayerControllable(suspect, false);
	SetPlayerSpecialAction(suspect, SPECIAL_ACTION_HANDSUP);
	PlayerCuffed[suspect] = 1;
	PlayerCuffedTime[suspect] = 15;

	return 1;
}

// audit cmd-migration: general commands, batch 7 - mafia ties, house, car commands

flags:tie(CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:tie(playerid, params[])
{
	if (PlayerInfo[playerid][pRank] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны быть 3 рангом");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /tie [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя связать самого себя!");
	}

	if (PlayerTied[targetid] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек уже связан!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (!IsPlayerInAnyVehicle(playerid) || GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !IsPlayerInVehicle(targetid, vehicleid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не в машине!");
	}

	new

		string[96];

	
	SendClientMessage(targetid, 0x6495EDFF, "Вас связал %s.", PlayerInfo[playerid][pName]);
	format(string, sizeof string, "%s связал %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	TogglePlayerControllable(targetid, false);
	TieTime[targetid] = 300;
	PlayerTied[targetid] = 1;

	return 1;
}

flags:untie(CMD_FRAC(2) | CMD_FRAC(5) | CMD_FRAC(6) | CMD_FRAC(14))
cmd:untie(playerid, params[])
{
	if (PlayerInfo[playerid][pRank] < 3)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны быть 3 рангом!");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /untie [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы далеко от этого человека!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя связывать себя!");
	}

	if (!PlayerTied[targetid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот человек не связан!");
	}

	new

		string[96];

	
	SendClientMessage(targetid, 0x6495EDFF, "Вы были развязаны %s.", PlayerInfo[playerid][pName]);
	format(string, sizeof string, "%s развязал %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	TogglePlayerControllable(targetid, true);
	PlayerTied[targetid] = 0;
	TieTime[targetid] = 0;

	return 1;
}

cmd:ticket(playerid, params[])
{
	if (!IsACop(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не полицейский!");
	}

	extract params -> new player:targetid, price, string:reason[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /ticket [id] [цена] [причина]");

	if (price < 1 || price > 10000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Штраф не должен превышать 10000 и не должен быть меньше 0 вирт!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот Человек далеко от вас!");
	}

	if (Cash_Get(targetid) < price)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У этого  нет столько денег!");
	}



	SendClientMessage(playerid, COLOR_BLUE, "Вы выписали штраф в размере %i вирт %s. Причина: %s", price, PlayerInfo[targetid][pName], reason);
	SendClientMessage(targetid, COLOR_BLUE, "Офицер %s выписал вам штраф в размере %i вирт. Причина: %s", PlayerInfo[playerid][pName], price, reason);
	SendClientMessage(targetid, COLOR_WHITE, "(( Введите: /use ticket, чтобы оплатить штраф ))");
	TicketOffer[targetid] = playerid;
	TicketMoney[targetid] = price;

	return 1;
}

static const g_jail_interior[3] = {6, 10, 3};

flags:arrest(CMD_FRAC_COP)
cmd:arrest(playerid, params[])
{
	new place = -1;

	for (new i; i < sizeof g_jail_door; i++)
	{
		if (PlayerToPoint(6.0, playerid, g_jail_door[i][0], g_jail_door[i][1], g_jail_door[i][2]))
		{
			place = i;

			break;
		}
	}

	if (place == -1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы далеко от тюрьмы!");
	}

	extract params -> new minutes; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /arrest [время]");

	if (minutes < 1 || minutes > 20)
	{
		return SendClientMessage(playerid, COLOR_GREY, "От 1 минуты до 20!!");
	}

	new suspect = GetClosestPlayer(playerid);

	if (!IsPlayerConnected(suspect) || suspect == playerid || !ProxDetectorS(4.0, playerid, suspect))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Рядом с вами никого нет!");
	}

	if (IsACop(suspect) || IsAArm(suspect))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя арестовать сотрудника правоохранительных органов!");
	}

	if (PlayerInfo[suspect][pJailed] != 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот человек уже в тюрьме!");
	}

	if (WantedLevel[suspect] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек должен иметь хотя бы один уровень розыска!");
	}

	new

		string[96];

	

	format(string, sizeof string, "Вы арестовали %s", PlayerInfo[suspect][pName]);
	SendClientMessage(playerid, COLOR_WHITE, "%s", string);

	// symbolic $1 fee, only when the suspect really has it (the cash never goes negative)
	if (PlayerInfo[suspect][pCash] >= 1)
	{
		Cash_Add(suspect, -1);
		Cash_Add(playerid, 1);
		GameTextForPlayer(suspect, "~r~+1", 5000, 5);
	}

	Weapons_Reset(suspect);
	ResetPlayerWeapons(suspect);

	new rank = PlayerInfo[playerid][pLeader] != 0 ? PlayerInfo[playerid][pLeader] : PlayerInfo[playerid][pMember];

	if (PlayerInfo[playerid][pMember] == 2 || PlayerInfo[playerid][pLeader] == 2)
	{
		SendClientMessageToAll(COLOR_LIGHTRED, "<< Агент ФБР %s арестовал %s >>", PlayerInfo[playerid][pName], PlayerInfo[suspect][pName]);
	}
	else if (rank == 1 || rank == 10 || rank == 21 || PlayerInfo[playerid][pMember] == 1 || PlayerInfo[playerid][pMember] == 10 || PlayerInfo[playerid][pMember] == 21)
	{
		SendClientMessageToAll(COLOR_LIGHTRED, "<< Офицер %s арестовал %s >>", PlayerInfo[playerid][pName], PlayerInfo[suspect][pName]);
	}

	SetPlayerInterior(suspect, g_jail_interior[place]);
	SetPlayerPos(suspect, g_jail_cell[place][0], g_jail_cell[place][1], g_jail_cell[place][2]);
	SetPlayerFacingAngle(suspect, g_jail_cell[place][3]);
	PlayerInfo[suspect][pJailed] = 1;
	PlayerInfo[suspect][pWantedStars] = 0;
	PlayerInfo[suspect][pJailTime] = minutes * 60;
	PlayerInfo[suspect][pJailPlace] = place + 1;
	WantedPoints[suspect] = -1;
	SetPlayerWantedLevel(suspect, 0);
	WantedLevel[suspect] = 0;

	return 1;
}

flags:suspect(CMD_FRAC(1) | CMD_FRAC(2) | CMD_FRAC(10) | CMD_FRAC(21))
alias:suspect("su")
cmd:suspect(playerid, params[])
{
	extract params -> new player:targetid, string:crime[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/su)spect [id] [преступление]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (PlayerInfo[targetid][pJailed] != 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Этот Человек в тюрьме!");
	}

	if (WantedPoints[targetid] >= 6)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У данного игрока уже 6 уровней розыска!");
	}

	if (IsACop(targetid))
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Вы не можете давать розыск законникам!");
	}

	WantedPoints[targetid]++;
	SetPlayerCriminal(targetid, playerid, crime);

	return 1;
}

flags:showudost(CMD_FRAC_COP)
cmd:showudost(playerid, params[])
{
	new targetid = Doc_Target(playerid, params, "Введите: /showudost [id]");

	if (targetid == INVALID_PLAYER_ID)
	{
		return 1;
	}

	new

		member = PlayerInfo[playerid][pMember],
		string[160];

	

	format(string, sizeof string, "Имя: %s\nТелефон: %i\nВозраст: %i\nПодразделение: %s\nРанг: %i", PlayerInfo[playerid][pName], PlayerInfo[playerid][pPhoneNumber], PlayerInfo[playerid][pLevel], (member >= 0 && member < sizeof g_org_name) ? g_org_name[member] : "-", PlayerInfo[playerid][pRank]);
	Dialog_Open(targetid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Удостоверение", string, "Ок", "");

	format(string, sizeof string, "%s показал своё удостоверение %s'у", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	format(string, sizeof string, "показал своё удостоверение %s'у", PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

	return 1;
}

flags:tah(CMD_FRAC_COP)
cmd:tah(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_GREY, "Используйте: /tah [playerid]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (IsPlayerInAnyVehicle(playerid) || IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы или тот игрок находитесь в тачке!");
	}

	if (PlayerCuffed[targetid] <= 0)
	{
		return 1;
	}

	if (!ProxDetectorS(10.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_RED, "Вы слишком далеко от игрока!");
	}

	new Float:x, Float:y, Float:z;

	GetPlayerPos(playerid, x, y, z);
	SetPlayerPos(targetid, x + 0.5, y + 0.5, z);

	return SendClientMessage(targetid, COLOR_LIGHTRED, "Вас насильно потащили за собой!");
}

alias:megaphone("m")
flags:megaphone(CMD_FRAC_ARM)
cmd:megaphone(playerid, params[])
{
	new
		faction = PlayerInfo[playerid][pMember],
		model = GetVehicleModel(GetPlayerVehicleID(playerid)),
		rank[16],
		vehicleName[24];

	switch (faction)
	{
		case 1: { model = model == 596 ? 0 : -1; strcat(rank, "Полицейский", sizeof rank); strcat(vehicleName, "полицейской машине", sizeof vehicleName); }
		case 10: { model = model == 597 ? 0 : -1; strcat(rank, "Полицейский", sizeof rank); strcat(vehicleName, "полицейской машине", sizeof vehicleName); }
		case 21: { model = model == 598 ? 0 : -1; strcat(rank, "Полицейский", sizeof rank); strcat(vehicleName, "полицейской машине", sizeof vehicleName); }
		case 2: { model = model == 490 ? 0 : -1; strcat(rank, "Агент FBI", sizeof rank); strcat(vehicleName, "машине FBI", sizeof vehicleName); }
		default: return 1;
	}

	if (isnull(params))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: (/m)egaphone [текст ]");
	}

	if (model != 0)
	{
		new text[48];

		format(text, sizeof text, "Вы не в %s", vehicleName);

		return SendClientMessage(playerid, COLOR_GRAD2, "%s", text);
	}

	new
		
		result[64],
		text[144];

	strmid(result, params, 0, strlen(params), sizeof result);
	format(text, sizeof text, "(( %s %s: %s ))", rank, PlayerInfo[playerid][pName], result);
	ProxDetector(80.0, playerid, text, COLOR_YELLOW, COLOR_YELLOW, COLOR_YELLOW, COLOR_YELLOW, COLOR_YELLOW);

	return 1;
}
