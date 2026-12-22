// commands: faction/medic
#if defined _RLS_CMD_FACTION_MEDIC_INC
	#endinput
#endif
#define _RLS_CMD_FACTION_MEDIC_INC

flags:sethpprice(CMD_FRAC(4) | CMD_FRAC(22))
cmd:sethpprice(playerid, params[])
{
	new
		member = PlayerInfo[playerid][pMember];

	if ((member != 4 && member != 22) || PlayerInfo[playerid][pRank] != 8)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам не доступна данная команда!");
	}

	extract params -> new price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sethpprice [сумма]");

	if (price < 1 || price > 1000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете поставить меньше 0 и больше 1000");
	}


	healServicePrice = price;
	
	SendClientMessageToAll(COLOR_WHITE, "---========== Государственные Новости==========---");
	SendClientMessageToAll(0xA52A2AFF, "Цена лечения, в размере %i вирт. установлена Глав. Врачом %s: %s.", healServicePrice, (member == 4) ? ("SF") : ("LS"), PlayerInfo[playerid][pName]);

	return 1;
}

flags:heal(CMD_FRAC_MEDIC)
cmd:heal(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /heal [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не можете вылечить себя!");
	}

	new ambulance = GetPlayerVehicleID(playerid);

	if (!IsAnAmbulance(ambulance) || ambulance != GetPlayerVehicleID(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы и пациент должны находиться в машине скорой помощи!");
	}

	new
		
		msg[96];

	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили вылечить %s за %i вирт.", PlayerInfo[targetid][pName], healServicePrice);
	format(msg, sizeof msg, "Желаете вылечиться за %i вирт?", healServicePrice);
	Dialog_Open(targetid, Dialog:HealOffer, DIALOG_STYLE_MSGBOX, "Лечение", msg, "Да", "Нет");
	HealOffer[targetid] = playerid;
	HealPrice[targetid] = healServicePrice;

	return 1;
}

DialogResponse:HealOffer(playerid, response, listitem, inputtext[])
{
	new doctor = HealOffer[playerid], price = HealPrice[playerid];

	HealOffer[playerid] = INVALID_PLAYER_ID;
	HealPrice[playerid] = 0;

	if (!response)
	{
		return 1;
	}

	if (doctor < 0 || doctor >= MAX_PLAYERS || !IsPlayerConnected(doctor) || price < 1 || price > 1000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Предложение лечения больше не действует");
	}

	if (!ProxDetectorS(10.0, playerid, doctor))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Врач слишком далеко от вас");
	}

	new Float:health;

	GetPlayerHealth(playerid, health);

	if (health >= 100.0)
	{
		return SendClientMessage(doctor, COLOR_GRAD1, "Этот человек здоров!");
	}

	if (PlayerInfo[playerid][pCash] < price)
	{
		return SendClientMessage(doctor, COLOR_GREY, "У этого человека нет столько денег!");
	}



	Cash_Add(doctor, price);
	Cash_Add(playerid, -(price));
	SendClientMessage(playerid, 0x6495EDFF, "Врач %s вылечил вас за %i вирт!", PlayerInfo[doctor][pName], price);
	SendClientMessage(doctor, 0x6495EDFF, "Вы вылечили %s за %i вирт!", PlayerInfo[playerid][pName], price);
	SetPlayerHealth(playerid, 100);
	PlayerInfo[playerid][pHP] = 100;

	return 1;
}

flags:mopen(CMD_FRAC(4))
cmd:mopen(playerid, params[])
{
	if (!PlayerToPoint(25.0, playerid, -2561.60009766, 618.29998779, 14.69999981))
	{
		return 1;
	}

	MoveObject(gatemedic, -2561.59960938, 618.29980469, 1.00000000, 2);
	gatetimeract = SetTimer("Gate_CloseMedic", 20000, false);

	return SendClientMessage(playerid, COLOR_RED, " Ворота открылись. Они будут закрыты через 20 секунд.");
}

flags:narkozav(CMD_FRAC_MEDIC)
cmd:narkozav(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /narkozav [id]");

	if (!PlayerToPoint(30.0, playerid, -2659.1233, 611.1161, 14.4531) && !PlayerToPoint(30.0, playerid, 2033.8335, -1406.4746, 17.2076))
	{
		return 1;
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_RED, "[Ошибка] Человек не найден");
	}

	if (narcoSessionDone[targetid] == 1)
	{
		return SendClientMessage(playerid, COLOR_GREEN, "Следующий сеанс можно провести через час");
	}

	if (PlayerInfo[targetid][pDrugAddiction] <= 100)
	{
		return SendClientMessage(playerid, COLOR_GREEN, "У пациент нет зависимости");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}


	PlayerInfo[targetid][pDrugAddiction] = max(PlayerInfo[targetid][pDrugAddiction] - 500, 0);
	SetPlayerWeather(targetid, 7);

	SendClientMessage(targetid, COLOR_GREEN, "Медик %s провёл с вами сеанс от наркозависимости", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, COLOR_GREEN, "Вы провели сеанс от наркозависимости с %s", PlayerInfo[targetid][pName]);
	narcoSessionDone[targetid] = 1;

	return 1;
}

// audit cmd-migration: general commands, batch 20 - medics, drugs, gang materials

flags:lomka(CMD_FRAC_MEDIC)
cmd:lomka(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /lomka [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_RED, "[Ошибка] Человек не найден");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}


	PlayerStoned[targetid] = 0;
	SetPlayerWeather(targetid, 14);

	SendClientMessage(playerid, COLOR_GREEN, "Вы спасли %s от ломки", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_GREEN, "Медик %s спас вас от ломки", PlayerInfo[playerid][pName]);
	startnarko[targetid] = 0;
	send[targetid] = 0;
	ApplyAnimation(targetid, "CARRY", "crry_prtial", 4.0, false, false, false, false, 0, FORCE_SYNC:1);

	return 1;
}
