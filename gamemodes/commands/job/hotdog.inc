// commands: job/hotdog
#if defined _RLS_CMD_JOB_HOTDOG_INC
	#endinput
#endif
#define _RLS_CMD_JOB_HOTDOG_INC

// audit cmd-migration: general commands, batch 5 - jobs, lawyer, skins, business price
cmd:hotdog(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 3 || PlayerInfo[playerid][pMember] != 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не продавец ХотДогов!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /hotdog [id] [цена]");

	if (price < 10 || price > 999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Цена должна быть: от 10 до 999!");
	}

	if (GetVehicleModel(GetPlayerVehicleID(playerid)) != 588)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине продажи хотдого!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами");
	}




	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s ХотДог за %i вирт", PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "%s предлагает Вам ХотДог за %i вирт. (( Введите: /use hotdog для покупки ХотДога ))", PlayerInfo[playerid][pName], price);

	HotdogOffer[targetid] = playerid;
	HotdogPrice[targetid] = price;

	return 1;
}

cmd:sellhotdog(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 3 || PlayerInfo[playerid][pMember] != 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не продавец ХотДогов!");
	}

	extract params -> new player:targetid, price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /sellhotdog [id] [цена]");

	if (price < 10 || price > 999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Цена должна быть: от 10 до 999!");
	}

	if (!IsAHotDog(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не у киоска продажи ХотДогов");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не рядом с вами");
	}

	new

		string[144];

	

	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s ХотДог за %i вирт", PlayerInfo[targetid][pName], price);
	format(string, sizeof string, "%s предлагает Вам ХотДог за %i вирт. (( Введите: /use hotdog для покупки ХотДога ))", PlayerInfo[playerid][pName], price);
	SendClientMessage(targetid, 0x6495EDFF, "%s", string);

	HotdogOffer[targetid] = playerid;
	HotdogPrice[targetid] = price;

	for (new i; i < sizeof g_hotdog_stand; i++)
	{
		if (PlayerToPoint(2.0, playerid, g_hotdog_stand[i][0], g_hotdog_stand[i][1], g_hotdog_stand[i][2]))
		{
			format(string, sizeof string, "Цена ХотДога: %i вирт", price);
			Update3DTextLabelText(foods[i], COLOR_GREEN, string);

			break;
		}
	}

	return 1;
}
