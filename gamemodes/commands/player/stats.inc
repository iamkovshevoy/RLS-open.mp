// commands: player/stats
#if defined _RLS_CMD_PLAYER_STATS_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_STATS_INC

cmd:admins(playerid, params[])
{
	if(!IsPlayerAdmin(playerid) && PlayerInfo[playerid][pAdmin] < 1 && PlayerInfo[playerid][pDonateRank] < 2)
	{
		return 1;
	}

	SendClientMessage(playerid, COLOR_YELLOW, "Админы Online:");

	foreach (new i : Player)
	{
		new level = PlayerInfo[i][pAdmin];

		if(level < 1)
		{
			continue;
		}



		SendClientMessage(playerid, COLOR_WHITE, "%s | ID:%i | lvl %i", PlayerInfo[i][pName], i, (level > 6) ? 6 : level);
	}

	return 1;
}


cmd:members(playerid, params[])
{
	new teamnumber;

	if(PlayerInfo[playerid][pLeader] != 0)
	{
		teamnumber = PlayerInfo[playerid][pLeader];
	}
	else if(PlayerInfo[playerid][pMember] != 0)
	{
		teamnumber = PlayerInfo[playerid][pMember];
	}
	else
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы ни где не состоите!");
	}

	SendClientMessage(playerid, 0x6495EDFF, "Члены организации Он-лайн:");

	foreach (new i : Player)
	{
		new
					string[96];


		if(PlayerInfo[i][pLeader] == teamnumber)
		{
			format(string, sizeof string, "%s ранг: Лидер", PlayerInfo[i][pName]);
		}
		else if(PlayerInfo[i][pMember] == teamnumber)
		{
			format(string, sizeof string, "%s ранг: %i", PlayerInfo[i][pName], PlayerInfo[i][pRank]);
		}
		else
		{
			continue;
		}

		SendClientMessage(playerid, COLOR_YELLOW2, "%s", string);
	}

	return 1;
}

// audit cmd-migration: general commands, batch 4 - help, licenses, spawn, ATM, dice
cmd:gps(playerid, params[])
{
	Dialog_Open(
		playerid,
		Dialog:Dlg_GpsMenu,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"- GPS -",
		"[1] Важные места\n[2] По работе\n[3] Развлечения\n[4] Автосалоны\n[5] Базы организаций\n[6] Отключить GPS",
		"Выбрать",
		"Отмена"
	);

	return 1;
}


cmd:mystats(playerid, params[])
{
	if(!IsAHit(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не состоите в Агентстве!");
	}

	new text[256];

	new target = GoChase[playerid];

	if(target >= 0 && target < MAX_PLAYERS && IsPlayerConnected(target) && GetChased[target] == playerid)
	{
		format(
			text,
			sizeof text,
			"Выполнено контрактов: %i\nТекущая цель: %s [%i]\nНаграда: $%i",
			PlayerInfo[playerid][pHitmanKills],
			PlayerInfo[target][pName],
			target,
			PlayerInfo[target][pBounty]
		);
	}
	else
	{
		format(text, sizeof text, "Выполнено контрактов: %i\nТекущая цель: нет", PlayerInfo[playerid][pHitmanKills]);
	}

	Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:0, "Статистика", text, "ОК", "");

	return 1;
}


cmd:clist(playerid, params[])
{
	static dialog[556];

	dialog[0] = EOS;
	format(
		dialog,
		sizeof(dialog),
		"[0]Выключить цвет\n[1]Зелёный\n[2]Светло зелёный\n[3]Ярко зелёный\n[4]Бирюзовый\n[5]Жёлто-зелёный\n[6]Тёмно-зелёный\n[7]Серо-зелёный\n[8]Красный\n[9]Ярко-красный\n[10]Оранжевый\n[11]Коричневый\n[12]Тёмно-красный\n[13]Серо-красный\n[14]Жёлто-оранжевый\n[15]Малиновый\n[16]Розовый\n[17]Синий\n[18]Голубой\n[19]Синяя сталь\n[20]Сине-зелёный\n[21]Тёмно-синий\n[22]Фиолетовый\n[23]Индиго\n[24]Серо-синий\n[25]Жёлтый\n[26]Кукурузный\n[27]Золотой\n[28]Старое золото"
	);
	Dialog_Open(playerid, Dialog:Dlg_ColorMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Цвет", dialog, "Выбрать", "Отмена");

	return 1;
}

alias:directory("dir")
cmd:directory(playerid, params[])
{
	if(PlayerInfo[playerid][pDirectory] == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет справочника...");
	}

	Dialog_Open(
		playerid,
		Dialog:Dlg_DirectoryMenu,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"Справочник",
		"[0] Адвокаты\n[1] Таксисты\n[2] Крупье\n[3] Лидеры организаций\n[4] Инструкторы\n[5] Механики\n[6] Медики\n[7] Развозчики продуктов\n[8] Тренеры\n[9] Развозчик строй-материалов",
		"Выбрать",
		"Отмена"
	);

	return 1;
}


cmd:mm(playerid, params[])
{
	new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

	Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
	showhelp[playerid] = 0;

	return 1;
}

alias:mystyle("ms")
cmd:mystyle(playerid, params[])
{
	new
		box = 5000 - PlayerInfo[playerid][pBoxSkill],
		kongfu = 5000 - PlayerInfo[playerid][pKungFuSkill],
		kickbox = 5000 - PlayerInfo[playerid][pKickboxSkill],
		style[512];

	format(style,sizeof(style), "{33CCFF}Боксёрский стиль боя:\n{FFFFFF}- До преобладания стиля осталось %i ударов\n- Для включения стиля: /box\n- Всего набито: %i\n\n{33CCFF}Конг - Фу стиль:\n{FFFFFF}- До преобладания стиля осталось %i ударов\n- Для включения стиля: /kongfu\n- Всего набито: %i\n\n{33CCFF}Кик - боксёрский стиль боя:\n{FFFFFF}- До преобладания стиля осталось %i ударов\n- Для включения стиля: /kickbox\n- Всего набито: %i",
				box,PlayerInfo[playerid][pBoxSkill],kongfu, PlayerInfo[playerid][pKungFuSkill],kickbox,PlayerInfo[playerid][pKickboxSkill]);
	Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Навыки владения стилями боя",style, "Ок", "");

	return 1;
}


cmd:switchskin(playerid, params[])
{
	if(!IsAGang(playerid))
	{
		return 1;
	}

	if(hasArmyUniform[playerid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет формы армейца");
	}

	SetPlayerSkin(playerid, 287);
	SetPlayerColor(playerid, COLOR_GREEN);
	hasArmyUniform[playerid] = 0;
	proverkaforma[playerid] = 1;

	return 1;
}


cmd:myskill(playerid, params[])
{
	new text[512];

	format(text, sizeof text, "SDPistol:\t[%s]%i%%\nDeagle:\t[%s]%i%%\nShotGun:\t[%s]%i%%\nMP5\t\t[%s]%i%%\nAK47:\t\t[%s]%i%%\nM4A1:\t\t[%s]%i%%",
		Skill_BarText(PlayerInfo[playerid][pSilencedPistol], 100 - PlayerInfo[playerid][pSilencedPistol]), PlayerInfo[playerid][pSilencedPistol],
		Skill_BarText(PlayerInfo[playerid][pDesertEagle], 100 - PlayerInfo[playerid][pDesertEagle]), PlayerInfo[playerid][pDesertEagle],
		Skill_BarText(PlayerInfo[playerid][pShotgun], 100 - PlayerInfo[playerid][pShotgun]), PlayerInfo[playerid][pShotgun],
		Skill_BarText(PlayerInfo[playerid][pMP5], 100 - PlayerInfo[playerid][pMP5]), PlayerInfo[playerid][pMP5],
		Skill_BarText(PlayerInfo[playerid][pAK47], 100 - PlayerInfo[playerid][pAK47]), PlayerInfo[playerid][pAK47],
		Skill_BarText(PlayerInfo[playerid][pM4], 100 - PlayerInfo[playerid][pM4]), PlayerInfo[playerid][pM4]);
	Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "<< Навыки владением оружия>>", text, "Готово", "");

	return 1;
}
