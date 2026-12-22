// commands: job/taxi
#if defined _RLS_CMD_JOB_TAXI_INC
	#endinput
#endif
#define _RLS_CMD_JOB_TAXI_INC

cmd:route(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вам недоступна данная функция!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (AutoBusJob[playerid] != 0)
	{

		TransportDuty[playerid] = 0;
		AutoBusJob[playerid] = 0;

		Label_Free(taxiFareLabel3d[playerid]);

		SendClientMessage(playerid, 0x6495EDFF, "Вы закончили рабочий день и заработали: %i", TransportMoney[playerid]);
		Cash_Add(playerid, TransportMoney[playerid]);
		TransportValue[playerid] = 0;
		TransportMoney[playerid] = 0;
		Cp_ClearRace(playerid);

		return 1;
	}

	if (vehicleid < bus[0] || vehicleid > bus[24])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы должны находится в служебном транспорте!");
	}

	return Dialog_Open(playerid, Dialog:Dlg_BusRoutePick, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выберите маршрут", "- ВнутриГородской LS\n- Лос Сантос - Сан Фиерро\n- АвтоВокзал - Форт Карсон", "Принять", "Отмена");
}

cmd:fare(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 4)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не таксист / не в машине!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	if (TransportDuty[playerid] > 0)
	{

		if (vehicleid > 0 && vehicleid < MAX_VEHICLES)
		{
			Label_Free(taxiLabel3d[vehicleid]);
		}

		TransportDuty[playerid] = 0;

		return SendClientMessage(playerid, 0x6495EDFF, "Вы закончили рабочий день");
	}

	if (vehicleid < taxicar[0] || vehicleid > taxicar[40])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не на службе!");
	}

	if (GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не таксист / не в машине!");
	}

	extract params -> new price; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /fare [тариф]");

	if (price < 1 || price > 1000)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не меньше 1 и не больше $1000");
	}

	new string[64];

	Label_Free(taxiLabel3d[vehicleid]);
	TransportDuty[playerid] = 1;
	TransportValue[playerid] = price;
	format(string, sizeof string, "<< Тариф: %i вирт >>\nНовичкам: 0 ", price);
	taxiLabel3d[vehicleid] = Create3DTextLabel(string, COLOR_YELLOW, 9999.0, 9999.0, 9999.0, 30.0, 0, true);
	Attach3DTextLabelToVehicle(taxiLabel3d[vehicleid], vehicleid, 0, 0, 1.5);

	return 1;
}

cmd:out(playerid, params[])
{
	if (!IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не в машине!");
	}

	if (!Workshop_Near(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в мастерской!");
	}

	new vehicleid = GetPlayerVehicleID(playerid);

	SetVehicleVirtualWorld(vehicleid, 0);
	tune[playerid] = 0;

	if (Workshop_ReleaseVehicle(vehicleid, mesto[playerid]))
	{
		mesto[playerid] = 999;
	}

	PutPlayerInVehicle(playerid, vehicleid, 0);
	SetCameraBehindPlayer(playerid);
	SetPlayerInterior(playerid, 0);
	LinkVehicleToInterior(vehicleid, 0);

	return 1;
}

// audit cmd-migration: general commands, batch 19 - workshop panel, business locks, drugs
cmd:next(playerid, params[])
{
	if (PlayerInfo[playerid][pJob] != 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не механик!");
	}

	if (!Workshop_Near(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в мастерской!");
	}

	if (IsPlayerInAnyVehicle(playerid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя использовать в машине");
	}

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /next [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(10.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	if (repairdvig[targetid] == 1)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Человек заказывал ремонт двигателя!");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (!IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не в машине!");
	}

	new vehicleid = GetPlayerVehicleID(targetid);

	SendClientMessage(playerid, COLOR_WHITE, "Тюнинг с данным клиентом завершён!");
	SendClientMessage(targetid, COLOR_WHITE, "Тюнинг завершён. Спасибо, что посетили нас!");
	SetVehicleVirtualWorld(vehicleid, 0);
	tune[targetid] = 0;
	SetPlayerVirtualWorld(targetid, 0);
	Workshop_ReleaseVehicle(vehicleid, mechanicJob[playerid]);
	PutPlayerInVehicle(targetid, vehicleid, 0);
	SetCameraBehindPlayer(targetid);
	SetPlayerInterior(targetid, 0);
	LinkVehicleToInterior(vehicleid, 0);
	SetVehicleParamsEx(vehicleid, VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, vehAlarm, vehDoors, VEHICLE_PARAMS_OFF, vehBoot, vehObjective);

	return 1;
}
