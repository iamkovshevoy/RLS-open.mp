// commands: player/emotes
#if defined _RLS_CMD_PLAYER_EMOTES_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_EMOTES_INC

// audit cmd-migration: general commands, batch 3 - RP actions, menus, lists
cmd:hi(playerid, params[])
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя использовать в машине");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /hi [id]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if(!ProxDetectorS(2.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	new
		Float:angle,
		string[96];

	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(targetid, angle + 180);

	format(string, sizeof string, "%s пожал(а) руку %s'у", PlayerInfo[playerid][pName], PlayerInfo[targetid][pName]);
	ProxDetector(10.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	ApplyAnimation(playerid, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, FORCE_SYNC:1);
	ApplyAnimation(targetid, "GANGS", "hndshkfa", 4.0, false, false, false, false, 0, FORCE_SYNC:1);

	return 1;
}


cmd:facepalm(playerid, params[])
{
	SetPlayerChatBubble(playerid, "Facepalm", COLOR_PURPLE, 30.0, 10000);
	ApplyAnimation(playerid, "MISC", "plyr_shkhead", 4.0, false, false, false, false, 0, FORCE_SYNC:1);

	return 1;
}


cmd:mask(playerid, params[])
{
	if(!IsAGang(playerid))
	{
		return 1;
	}

	if(mask[playerid] != 0)
	{
		RemovePlayerAttachedObject(playerid, 0);
		mask[playerid] = 0;
		SetPlayerColor(playerid, TEAM_HIT_COLOR);
		SetPlayerChatBubble(playerid, "Снял(а) бандану", COLOR_PURPLE, 30.0, 10000);

		return 1;
	}

	new model = 18912;

	switch(PlayerInfo[playerid][pMember])
	{
		case 12: model = 18915;
		case 13: model = 18916;
		case 18: model = 18917;
		case 15: model = 18918;
	}

	SetPlayerAttachedObject(playerid, 0, model, 2, 0.1, 0.03, -0.005, 90.0, 180.0, 90.0);
	mask[playerid] = 1;
	SetPlayerToTeamColor(playerid);
	SetPlayerChatBubble(playerid, "Надел(а) бандану", COLOR_PURPLE, 30.0, 10000);

	return 1;
}


cmd:eat(playerid, params[])
{
	new biz = Menu_FindBar(playerid, 10.0);

	if(biz == -1)
	{
		return 1;
	}

	new
		interior = GetPlayerInterior(playerid),
		price = BizzInfo[biz][bPrice],
		menu[400];

	if(interior == 10 || interior == 4)
	{
		format(
			menu,
			sizeof menu,
			"Бургер [%i вирт]\nРыбный суп[%i вирт]\nБольшой бургер[%i вирт]\nКотлеты[%i вирт]\nПельмени[%i вирт]\nГамбургер[%i вирт]",
			price,
			price * 2,
			price * 3,
			price * 4,
			price * 5,
			price * 6
		);
		Dialog_Open(playerid, Dialog:Dlg_MainMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Меню", menu, "Выбрать", "Отмена");
	}
	else if(interior == 5 || interior == 9 || interior == 17)
	{
		format(
			menu,
			sizeof menu,
			"Пицца маленькая [%i вирт]\nПицца с грибами суп[%i вирт]\nПицца с сыром [%i вирт]\nПицца большая [%i вирт]\nПицца с ветчиной [%i вирт]\nПицца с куриным мясом [%i вирт]",
			price,
			price * 2,
			price * 3,
			price * 4,
			price * 5,
			price * 6
		);
		Dialog_Open(playerid, Dialog:Dlg_PizzaMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Меню пиццерии", menu, "Выбрать", "Отмена");
	}

	return 1;
}


cmd:drink(playerid, params[])
{
	new biz = Menu_FindBar(playerid, 3.0);

	if(biz == -1)
	{
		return 1;
	}

	new
		price = BizzInfo[biz][bPrice],
		menu[400];

	format(
		menu,
		sizeof menu,
		"Вода [%i вирт]\nСода [%i вирт]\nКока-кола[%i вирт]\nПиво[%i вирт]\nВино[%i вирт]\nАбсент[%i вирт]",
		price,
		price * 2,
		price * 3,
		price * 4,
		price * 5,
		price * 6
	);

	return Dialog_Open(playerid, Dialog:Dlg_BarMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Меню Бара", menu, "Выбрать", "Отмена");
}


cmd:dice(playerid, params[])
{
	if(gDice[playerid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "У Вас нет игральных костей");
	}

	new
		roll = random(12) + 1,
		string[128];

	format(string, sizeof string, "%s бросил(а) игральные кости на стол, выпало %i очков из 12", PlayerInfo[playerid][pName], roll);
	ProxDetector(5.0, playerid, string, COLOR_INDIGO, COLOR_INDIGO, COLOR_INDIGO, COLOR_INDIGO, COLOR_INDIGO);
	format(string, sizeof string, "бросил(а) игральные кости на стол, выпало %i очков из 12", roll);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);

	return 1;
}


cmd:kiss(playerid, params[])
{
	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
	{
		return 1;
	}

	new
		targetid = GetClosestPlayer(playerid),
		Float:angle;

	if(!IsPlayerConnected(targetid) || !ProxDetectorS(4.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нет ни кого рядом");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя поцеловать себя в губы!");
	}

	if(PlayerInfo[targetid][pSex] == PlayerInfo[playerid][pSex])
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нужен человек противоположнего пола!");
	}

	SetPosInFrontOfPlayer(playerid, targetid, 1);
	GetPlayerFacingAngle(playerid, angle);
	SetPlayerFacingAngle(targetid, 180 + angle);
	ApplyAnimation(targetid, "BD_FIRE", "GRLFRD_KISS_03", 4.0, false, false, false, false, 0, FORCE_SYNC:1);
	ApplyAnimation(playerid, "BD_FIRE", "PLAYA_KISS_03", 4.0, false, false, false, false, 0, FORCE_SYNC:1);

	return 1;
}

alias:anim("animlist")
cmd:anim(playerid, params[])
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_AnimList,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"Список анимаций",
		"[1]- Dance 1\n[2]- Dance 2\n[3]- Dance 3\n[4]- Dance 4\n[5]- Руки вверх\n[6]- Курить\n[7]- Возмущение\n[8]- Сесть\n[9]- Лечь [1]\n[10]- Лечь [2]\n[11]- Жест рукой\n[12]- Зевать \n[13]- Dance [5]\n[14]- Dance [6]\n[15]- Dance [7]\n[16]- Dance [8]\n[17]- Dance [9]\n[18]- Dance [10]\n[19]- Сесть [2]\n[20]- Dealer\n[21]- Dealer [2]\n[22]- Dealer [3]\n[23]- Dealer [4]\n[24]- Пьяная походка\n[25] Сесть [2]",
		"Выбрать",
		"Отмена"
	);

	return 1;
}


cmd:play(playerid, params[])
{
	new ringtone = PlayerInfo[playerid][pPhoneCall];

	if(ringtone <= 1000)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У Вас не установлен рингтон!");
	}

	if(play[playerid] == 0)
	{
		PlayerPlaySound(playerid, ringtone, 0.0, 0.0, 0.0);
		play[playerid] = 1;
		SetPlayerChatBubble(playerid, "прослушивает музыку на телефоне", COLOR_PURPLE, 20.0, 10000);

		return 1;
	}

	SendClientMessage(playerid, COLOR_GRAD1, "- Музыка отключена");
	PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
	play[playerid] = 0;

	return 1;
}
