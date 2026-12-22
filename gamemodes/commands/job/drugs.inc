// commands: job/drugs
#if defined _RLS_CMD_JOB_DRUGS_INC
	#endinput
#endif
#define _RLS_CMD_JOB_DRUGS_INC

cmd:sellgrib(playerid, params[])
{
	if (PlayerInfo[playerid][pMushrooms] == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "У Вас нет грибов");
	}

	new interior = GetPlayerInterior(playerid);

	if (interior != 10 && interior != 4 && interior != 5 && interior != 9 && interior != 17)
	{
		return 1;
	}

	if (Menu_FindBar(playerid, 10.0) == -1)
	{
		return 1;
	}

	new
		payment = PlayerInfo[playerid][pMushrooms] * 25,
		string[64];

	Cash_Add(playerid, payment);
	PlayerInfo[playerid][pMushrooms] = 0;
	format(string, sizeof string, "Вы получили: {ffffff}%i вирт", payment);

	return SendClientMessage(playerid, COLOR_GREEN, "%s", string);
}

cmd:selldrugs(playerid, params[])
{
	if (!IsAGang(playerid))
	{
		return 1;
	}

	new zone = -1;

	for (new i; i < sizeof(GZInfo); i++)
	{
		if (Player_InRect(playerid, GZInfo[i][gCoords][0], GZInfo[i][gCoords][1], GZInfo[i][gCoords][2], GZInfo[i][gCoords][3]))
		{
			zone = i;

			break;
		}
	}

	if (zone == -1)
	{
		return 1;
	}

	if (PlayerInfo[playerid][pMember] != GZInfo[zone][gOwnerFaction])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не на своей территории!");
	}

	extract params -> new player:targetid, grams, price; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /selldrugs [id] [Число] [Цена]");

	if (grams < 1 || grams > 150)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вес не может быть меньше 1 и больше 150!");
	}

	if (price < 1 || price > 5000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Цена не может быть меньше 1 и больше $5000!");
	}

	if (grams > PlayerInfo[playerid][pDrugs])
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нету столько наркотиков!");
	}

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не можете продать себе наркотики!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Этот Человек далеко от вас!");
	}



	SendClientMessage(playerid, 0x6495EDFF, "Вы предложили %s купить %i грамм наркоты за %i вирт", PlayerInfo[targetid][pName], grams, price);
	SendClientMessage(targetid, 0x6495EDFF, "%s предлагает вам купить %i грам наркоты за %i вирт. ((Введите /use drugs для покупки ))", PlayerInfo[playerid][pName], grams, price);
	DrugOffer[targetid] = playerid;
	DrugPrice[targetid] = price;
	DrugGram[targetid] = grams;

	return 1;
}

cmd:buydrugs(playerid, params[])
{
	if (!IsAGang(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не бандит!");
	}

	extract params -> new amount; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /buydrugs [количество]");

	if (!PlayerToPoint(3.0, playerid, 322.1280, 1118.8314, 1083.8828))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в притоне!");
	}

	if (PlayerInfo[playerid][pDrugs] >= 100)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя купить больше");
	}

	if (amount < 1 || amount > 100)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя меньше 1 или больше 100!");
	}

	if (PlayerInfo[playerid][pCash] < amount * 35)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег!");
	}

	new text[96];

	Cash_Add(playerid, -(amount * 35));
	PlayerInfo[playerid][pDrugs] += amount;
	format(text, sizeof text, "Вы купили %i грамм наркотиков за %i вирт", amount, amount * 35);

	return SendClientMessage(playerid, 0x6495EDFF, "%s", text);
}

cmd:usedrugs(playerid, params[])
{
	if (PlayerInfo[playerid][pDrugs] < 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно наркотиков!");
	}

	if (PlayerInfo[playerid][pDrugTime] > 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Употребить наркотик можно через 30 секунд");
	}

	new Float:health;

	GetPlayerHealth(playerid, health);

	if (health >= 120.0)
	{
		SetPlayerWeather(playerid, -68);
		PlayerStoned[playerid] = 0;
	}

	if (PlayerInfo[playerid][pHP] >= 120)
	{
		return 1;
	}

	SetPlayerHealth(playerid, health + 20.0);
	PlayerInfo[playerid][pHP] += 20;
	SetPlayerTime(playerid, 17, 0);
	SetPlayerWeather(playerid, -68);
	PlayerStoned[playerid] += 1;
	PlayerInfo[playerid][pDrugs] -= 1;
	PlayerInfo[playerid][pKungFuSkill] = max(PlayerInfo[playerid][pKungFuSkill] - 50, 0);
	PlayerInfo[playerid][pBoxSkill] = max(PlayerInfo[playerid][pBoxSkill] - 50, 0);
	PlayerInfo[playerid][pKickboxSkill] = max(PlayerInfo[playerid][pKickboxSkill] - 50, 0);
	PlayerInfo[playerid][pDrugTime] = 30; // the "once per 30 seconds" message was never backed by a cooldown
	SetPlayerDrunkLevel(playerid, 3000);
	ApplyAnimation(playerid, "SMOKING", "M_smk_drag", 4.1, false, false, false, false, 0, FORCE_SYNC:1);
	SetPlayerChatBubble(playerid, "употребил(a) наркотики", COLOR_PURPLE, 30.0, 10000);

	if (startnarko[playerid] == 1)
	{
		startnarko[playerid] = 0;
		send[playerid] = 0;
	}

	PlayerInfo[playerid][pDrugAddiction] += 10;

	return 1;
}
