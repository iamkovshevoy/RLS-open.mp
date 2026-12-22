// commands: property/tuning
#if defined _RLS_CMD_PROPERTY_TUNING_INC
	#endinput
#endif
#define _RLS_CMD_PROPERTY_TUNING_INC

cmd:selltune(playerid, params[])
{
	if (PlayerInfo[playerid][pWorkshopKey] == NO_WORKSHOP)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Вы не владелец автомастерской!");
	}

	return Dialog_Open(playerid, Dialog:Dlg_WorkshopSell, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Продажа автомастерской", "Вы уверены что хотите продать автомастерскую?\nОт продажи деньги вернутся только со счета аренды!", "Да", "Нет");
}

cmd:gettunestats(playerid, params[])
{
	for (new h; h < sizeof(AvtoInfo); h++)
	{
		if (PlayerToPoint(10.0, playerid, AvtoInfo[h][abEntranceX], AvtoInfo[h][abEntranceY], AvtoInfo[h][abEntranceZ]))
		{
			PrintAvtoInfo(playerid, h);
		}
	}

	return 1;
}

cmd:getbizstats(playerid, params[])
{
	for (new h; h < sizeof(BizzInfo); h++)
	{
		if (PlayerToPoint(10.0, playerid, BizzInfo[h][bEntranceX], BizzInfo[h][bEntranceY], BizzInfo[h][bEntranceZ]))
		{
			PrintBizInfo(playerid, h);
		}
	}

	for (new s; s < sizeof(SBizzInfo); s++)
	{
		if (PlayerToPoint(10.0, playerid, SBizzInfo[s][sbEntranceX], SBizzInfo[s][sbEntranceY], SBizzInfo[s][sbEntranceZ]))
		{
			PrintSBizInfo(playerid, s);
		}
	}

	return 1;
}

cmd:tinfo(playerid, params[])
{
	new workshop = PlayerInfo[playerid][pWorkshopKey];

	if (workshop < 0 || workshop >= sizeof(AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет автомастерской!");
	}

	PrintAvtoInfo(playerid, workshop);

	return 1;
}

cmd:repairdvig(playerid, params[])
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

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /repairdvig [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(8.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	if (targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "[Ошибка] Вы указали свой ID");
	}

	if (!IsPlayerInAnyVehicle(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не в машине!");
	}

	if (repairdvig[targetid] == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек не заказывал ремонт двигателя!");
	}

	if (PlayerInfo[targetid][pEngineHealth] >= 100)
	{
		return 1;
	}

	new workshop = mechanicJob[playerid];

	if (workshop < 0 || workshop >= sizeof(AvtoInfo))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в мастерской!");
	}

	SetVehicleParamsEx(GetPlayerVehicleID(targetid), VEHICLE_PARAMS_OFF, VEHICLE_PARAMS_OFF, vehAlarm, vehDoors, VEHICLE_PARAMS_ON, vehBoot, vehObjective);
	PlayerInfo[targetid][pEngineHealth] += 10;
	SendClientMessage(playerid, COLOR_WHITE, "Двигатель отремонтирован на 10 процентов!");
	SendClientMessage(targetid, COLOR_GREEN, "Двигатель отремонтирован на 10 процентов!");
	ApplyAnimation(playerid, "GANGS", "hndshkba", 4.1, false, true, true, true, 1, FORCE_SYNC:1);
	clearanim[playerid] = 7;
	repairdvig[targetid] = 0;
	AvtoInfo[workshop][abTill] += 1000;

	if (AvtoInfo[workshop][abTill] < AvtoInfo[workshop][abSalary])
	{
		return SendClientMessage(playerid, COLOR_WHITE, "На счету автомастерской нет денег!");
	}

	Cash_Add(playerid, AvtoInfo[workshop][abSalary]);

	return 1;
}

cmd:endtune(playerid, params[])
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

	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /endtune [id]");

	if (!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");
	}

	if (!ProxDetectorS(10.0, playerid, targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Человек далеко от Вас");
	}

	if (tune[targetid] == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Тюнинг еще не был установлен!");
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
	SendClientMessage(targetid, COLOR_GREEN, "Тюнинг завершён. Спасибо, что посетили нас!");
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

cmd:buytune(playerid, params[])
{
	if (!PlayerToPoint(2.0, playerid, 605.2967, -17.4146, 1000.8986))
	{
		return 1;
	}

	if (PlayerInfo[playerid][pCarModel] == 0)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет машины!");
	}

	Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]", "Выбрать", "Отмена");

	return SendClientMessage(playerid, COLOR_WHITE, "Ваши заказы должен установить механик!");
}
