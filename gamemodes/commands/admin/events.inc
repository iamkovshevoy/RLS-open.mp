// commands: admin/events
#if defined _RLS_CMD_ADMIN_EVENTS_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_EVENTS_INC

flags:mrace(CMD_ADMIN_5 | CMD_RCON_OK)
cmd:mrace(playerid, params[])
{
	if (EndingmotoRound == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Вело Гонка уже начата!");
	}

	Broadcast_Ooc(0x7E00FDAA, "Внимание! Начало Вело - Гонок через 5 минут. Трасса: Стадион Лос Сантос. Регистрация на месте");
	EndingmotoRound = 0;
	SetTimer("StartMotoRaceTwo", 180000, false);

	return 1;
}

flags:arace(CMD_ADMIN_5 | CMD_RCON_OK)
cmd:arace(playerid, params[])
{
	if (EndingKartRound == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Гонка уже начата!");
	}

	Broadcast_Ooc(0x00B95CAA, "{EBEB3B}Внимание! Начало гонок через 5 минут. Трасса: 'Пыль и Песок'. Регистрация у Аэропорта Лос - Сантос");
	EndingKartRound = 0;
	SetTimer("StartRaceTwo", 180000, false);

	return 1;
}
