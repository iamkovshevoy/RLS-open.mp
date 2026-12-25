// dialogs: faction
#if defined _RLS_DLG_FACTION_INC
	#endinput
#endif
#define _RLS_DLG_FACTION_INC

DialogResponse:Dlg_InviteInput(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);



	if(response)
	{
		// a nickname: the column is VARCHAR(32), a name is up to MAX_PLAYER_NAME characters
		if(strlen(inputtext) > MAX_PLAYER_NAME)
		{
			return Dialog_Open(playerid, Dialog:Dlg_InviteInput,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Приглашение","Ник слишком длинный.\nВведите ник игрока, который пригласил Вас на сервер","Далее >>","Пропуск");
		}

		Acc_SetStr(PlayerInfo[playerid][pName], "drugs_type", inputtext); // audit mysql
		strmid (PlayerInfo[playerid][pDrugsType], inputtext, 0, strlen(inputtext), 255);
		format(
			string,
			256,
			"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Этот аккаунт зарегистрирован\n\nЛогин: %s\nВведите пароль:\n______________________________________",
			PlayerInfo[playerid][pName]
		);
		Dialog_Open(playerid, Dialog:Dlg_AuthLogin,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Авторизация",string,"Войти","Отмена");
		return 1;
	}
	else
	{
		format(
			string,
			256,
			"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Этот аккаунт зарегистрирован\n\nЛогин: %s\nВведите пароль:\n______________________________________",
			PlayerInfo[playerid][pName]
		);
		Dialog_Open(playerid, Dialog:Dlg_AuthLogin,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Авторизация",string,"Войти","Отмена");
		return 1;
	}

}


DialogResponse:Dlg_JobHireInfo(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		useguns[playerid] = 1;
		Dialog_Open(
			playerid,
			Dialog:Dlg_JobHireMenu,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"Устройство на работу",
			"- Водитель автобуса ((1 лвл))\n- Механик (( 2 лвл ))\n- Продавец хотдогов (( 3 лвл ))\n- Таксист (( 2 лвл ))\n- Развозчик продуктов (( 4 лвл ))\n- Тренер (( 5 лвл ))\n- Прораб (( 5 лвл ))\n- Инкассатор (( 3 лвл ))\n- Водитель мусоровоза (( 1 лвл ))",
			"Устроиться",
			"Выход"
		);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_FactionInvite(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		SetPlayerSkin(playerid,InviteSkin[playerid]);
		PlayerInfo[playerid][pMember] = InviteOffer[playerid];
		PlayerInfo[playerid][pRank] = 1;
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Вверх,вниз' (W,S по умолчанию)");
		SendClientMessage(playerid, COLOR_GRAD1, "Если Вы случайно нажали 'Enter' и меню пропало, нажмите 'Enter' еще раз");
		SetPlayerInterior(playerid,5);
		ShowMenuForPlayer(ChoseSkin,playerid);
		new rand = random(sizeof(gInviteSpawns));

		SetPlayerPos(playerid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]); // Warp the player
		SetPlayerFacingAngle(playerid, gInviteSpawns[rand][3]);
		SetPlayerCameraPos(playerid,gInviteSpawns[rand][0] + 3, gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		SetPlayerCameraLookAt(playerid,gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		TogglePlayerControllable(playerid, false);
		SelectChar[playerid] = 255;
		PlayerInfo[playerid][pJob] = 0;
		SelectCharID[playerid] = PlayerInfo[playerid][pMember];
		SelectCharPlace[playerid] = 1;
		PlayerInfo[playerid][pModel] = InviteSkin[playerid];
		new skin =2 + random(100);

		SetPlayerVirtualWorld(playerid,skin);
		OnPlayerUpdateRL(playerid);
		return 1;
	}
	else
	{
		InviteSkin[playerid] = 0;
		InviteOffer[playerid] = 999;
		return 1;
	}

}


DialogResponse:Dlg_JobHireMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		useguns[playerid] = 0;
		if(PlayerInfo[playerid][pMember] != 0) return      SendClientMessage(playerid, COLOR_GRAD1, "Вы состоите в организации");
		if(listitem == 0)
		{
			if(PlayerInfo[playerid][pLevel] < 1) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 1 уровень!");
			PlayerInfo[playerid][pJob] = 1;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу водителя автобуса.");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
		}
		else if(listitem == 1)
		{
			if(PlayerInfo[playerid][pLevel] < 2) return SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 2 уровень!");
			PlayerInfo[playerid][pJob] = 2;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу механика.");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			SendClientMessage(playerid, 0x6495EDFF, "Вы так же можете работать в автомастерских!");
			return 1;
		}
		else if(listitem == 2)
		{
			if(PlayerInfo[playerid][pLevel] < 3) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 3 уровень!");
			PlayerInfo[playerid][pJob] = 3;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу продавца хотдогов.");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 3)
		{
			if(PlayerInfo[playerid][pLevel] < 2) return 	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 2 уровень!");
			PlayerInfo[playerid][pJob] = 4;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу таксиста.");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 4)
		{
			if(PlayerInfo[playerid][pLevel] < 4) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 4 уровень!");
			PlayerInfo[playerid][pJob] = 5;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу развозчика продуктов.");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 5)
		{
			if(PlayerInfo[playerid][pLevel] < 5) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 5 уровень!");
			PlayerInfo[playerid][pJob] = 6;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу тренера");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 6)
		{
			if(PlayerInfo[playerid][pLevel] < 5) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 5 уровень!");
			PlayerInfo[playerid][pJob] = 30;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу прорабом");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 7)
		{
			if(PlayerInfo[playerid][pLevel] < 3) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 3 уровень!");
			PlayerInfo[playerid][pJob] = 8;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу инкассатора");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
		else if(listitem == 8)
		{
			if(PlayerInfo[playerid][pLevel] < 1) return	SendClientMessage(playerid, COLOR_GRAD1, "Вам требуется 1 уровень!");
			PlayerInfo[playerid][pJob] = 20;
			SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу водителя мусоровоза");
			SendClientMessage(playerid, 0x6495EDFF, "Пропишите /mm чтобы посмотреть команды.");
			return 1;
		}
	}
	else
	{
		useguns[playerid] = 0;
		return 1;
	}


	return 1;
}

static const g_gps_bases[][E_GPS_POINT] =
{
	{1545.5001, -1675.1385, 13.5605, 8.0},
	{-2442.0938, 502.4548, 30.0957, 8.0},
	{-1335.7651, 465.9061, 7.1875, 8.0},
	{-2660.6841, 630.5410, 14.4531, 8.0},
	{1448.5858, 750.3677, 11.0234, 8.0},
	{1463.4585, 2772.8022, 10.6719, 8.0},
	{1485.6344, -1742.0349, 13.5469, 8.0},
	{-2044.1437, 468.5223, 35.1719, 8.0},
	{-1587.3979, 717.6944, -5.2422, 8.0},
	{-2027.2679, -97.3975, 35.1641, 8.0},
	{2780.9509, -1617.6494, 10.9219, 8.0},
	{2647.3711, -2023.2561, 13.5469, 8.0},
	{2494.3618, -1676.1915, 13.3381, 8.0},
	{1656.2771, -1698.6410, 15.6094, 8.0},
	{1715.1110, -2119.8770, 13.5469, 8.0},
	{2181.9028, -1805.7299, 13.3713, 8.0},
	{90.3836, 1921.1908, 17.9455, 8.0},
	{2652.5244, 1178.4573, 10.8203, 8.0},
	{2291.0232, 2452.5156, 10.8203, 8.0},
	{2291.0232, 2452.5156, 10.8203, 8.0}
};

DialogResponse:Dlg_FactionBases(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GpsMenu,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"GPS",
			"[1] Важные места\n[2] По работе\n[3] Развлечения\n[4] Автосалоны\n[5] Базы организаций\n[6] Отключить GPS",
			"Выбрать",
			"Отмена"
		);

		return 1;
	}

	return Gps_Mark(playerid, g_gps_bases, sizeof g_gps_bases, listitem);
}
