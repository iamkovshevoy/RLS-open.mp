// commands: player/fighting
#if defined _RLS_CMD_PLAYER_FIGHTING_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_FIGHTING_INC

cmd:box(playerid, params[])
{
	if (PlayerInfo[playerid][pBoxSkill] < 5000)
	{
		return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства слишком низок");
	}

	SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);

	return SendClientMessage(playerid, COLOR_WHITE, "Боксёрский стиль");
}

cmd:kongfu(playerid, params[])
{
	if (PlayerInfo[playerid][pKungFuSkill] < 5000)
	{
		return SendClientMessage(playerid, 0x8C7447AA, "Ваш навык владения данным видом боевого искусства слишком низок");
	}

	SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);

	return SendClientMessage(playerid, COLOR_WHITE, "Конг - Фу стиль");
}

cmd:fgstyle(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 6 || PlayerInfo[playerid][pMember] != 0)
	{
		return 1;
	}

	if (!PlayerToPoint(30.0, playerid, 768.1588, 6.5715, 1000.7144))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в спортзале...");
	}

	return Dialog_Open(playerid, Dialog:Dlg_MartialMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Уроки боевых искусств", "[0] Начать урок по стилю BOX\n[1] Начать урок по стилю KONGFU\n[2] Начать урок по стилю KickBox\n[3] Завершить урок BOX\n[4] Завершить урок KONGFU\n[5] Завершить урок KickBox", "Выбрать", "Отмена");
}
