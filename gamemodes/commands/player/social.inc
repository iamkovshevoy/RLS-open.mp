// commands: player/social
#if defined _RLS_CMD_PLAYER_SOCIAL_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_SOCIAL_INC

cmd:divorce(playerid, params[])
{
	if (PlayerInfo[playerid][pMarried] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не женаты (замужем) !");
	}

	SendClientMessage(playerid, COLOR_GREY, "Вы развелись, ваш(а) супруг(а) должна сделать тоже самое");
	ClearMarriage(playerid);

	return 1;
}

// audit cmd-migration: general commands, batch 10 - marriage, deals, gangs, documents
cmd:propose(playerid, params[])
{
	if (PlayerInfo[playerid][pCash] < 100000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам нужно 100 000 на свадьбу!");
	}

	if (PlayerInfo[playerid][pMarried] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы уже женаты/замужем!");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /propose [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	if (PlayerInfo[targetid][pMarried] > 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек уже состоит в браке!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили руку и сердце %s.", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_BLUE, "%s предлагает вам руку и сердце. (( Введите: /use marriage, чтобы принять )).", PlayerInfo[playerid][pName]);
	ProposeOffer[targetid] = playerid;

	return 1;
}

cmd:witness(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /witness [id]");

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
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с Вами!");
	}



	SendClientMessage(playerid, COLOR_BLUE, "Вы предложили %s быть свидетелем на вашей свадьбе.", PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_BLUE, "%s предлагает Вам быть свидетелем на его/её свадьбе.(( Введите /use witness, чтобы принять )).", PlayerInfo[playerid][pName]);
	MarryWitnessOffer[targetid] = playerid;

	return 1;
}

// audit cmd-migration: general commands, batch 11 - contracts, radio, drugs, business sale
cmd:iznas(playerid, params[])
{
	if (IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя использовать в машине");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /iznas [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	if (PlayerInfo[playerid][pHP] < 10)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Ваши силы исчерпаны");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	new Float:health;

	GetPlayerHealth(playerid, health);
	SetPlayerHealth(playerid, health - 5.0);
	PlayerInfo[playerid][pHP] -= 5;

	if (pepperSprayed[targetid] == 1)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "В Вас брызнули перцовым балончиком");
	}

	new
		Float:angle,
		string[96];

	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(targetid, angle + 180);

	SendClientMessage(targetid, COLOR_REDD, "Вас изнасиловали!");
	format(string, sizeof string, "%s изнасиловал(а) %s", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(10.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	ApplyAnimation(targetid, "SNM", "SPANKINGW", 4.1, false, true, true, true, 1, FORCE_SYNC:1);
	ApplyAnimation(playerid, "SNM", "SPANKEDW", 4.1, false, true, true, true, 1, FORCE_SYNC:1);

	return 1;
}
