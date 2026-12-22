// commands: admin/vehicles
#if defined _RLS_CMD_ADMIN_VEHICLES_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_VEHICLES_INC

flags:spawncars(CMD_ADMIN_1)
cmd:spawncars(playerid, params[])
{
	Vehicle_Repair(GetPlayerVehicleID(playerid));

	foreach (new i : Vehicle)
	{
		SetVehicleToRespawn(i);
	}

	SendAdminActionToAdmins(playerid, "перезапустил весь транспорт");

	return 1;
}

flags:carfillall(CMD_ADMIN_1)
cmd:carfillall(playerid, params[])
{
	for (new i = 0; i < sizeof(Fuell); i++)
	{
		Fuell[i] = 200;
	}

	SendAdminActionToAdmins(playerid, "заправил весь транспорт");

	return 1;
}

flags:spcar(CMD_ADMIN_5)
cmd:spcar(playerid, params[])
{
	SetVehicleToRespawn(GetPlayerVehicleID(playerid));

	return 1;
}

flags:spcars(CMD_ADMIN_5)
cmd:spcars(playerid, params[])
{
	for (new i = 0; i < 2000; i++)
	{
		SetVehicleToRespawn(i);
	}

	SendAdminActionToAdmins(playerid, "обновил весь транспорт");

	return 1;
}

flags:spveh(CMD_ADMIN_4)
cmd:spveh(playerid, params[])
{
	extract params -> new Float:radius; else return SendClientMessage(playerid, COLOR_GRAD2, "Введите: /spveh [радиус]");

	if (radius <= 0.0 || radius > 3000.0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Радиус должен быть в пределах 1-3000!");
	}

	new
		Float:carx,
		Float:cary,
		Float:carz;

	foreach (new veh : Vehicle)
	{
		if (GetVehicleModel(veh) > 399)
		{
			GetVehiclePos(veh, carx, cary, carz);

			if (IsPlayerInRangeOfPoint(playerid, radius, carx, cary, carz))
			{
				SetVehicleToRespawn(veh);
			}
		}
	}

	SendAdminActionToAdmins(playerid, "перезапустил транспорт в радиусе");

	return 1;
}

flags:delveh(CMD_ADMIN_5)
cmd:delveh(playerid, params[])
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (vehicleid <= 0 || vehicleid >= MAX_VEHICLES || vehcreat[vehicleid] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Эту машину удалять нельзя");
	}

	RemovePlayerFromVehicle(playerid);
	DestroyVehicle(vehicleid);
	SendAdminActionToAdmins(playerid, "удалил созданную машину");

	return 1;
}

flags:alock(CMD_ADMIN_2)
cmd:alock(playerid, params[])
{
	new carid = GetNearestVehicle(playerid);

	if (carid <= 0 || carid >= MAX_VEHICLES)
	{
		return 1;
	}

	new
		Float:cx,
		Float:cy,
		Float:cz;

	GetVehiclePos(carid, cx, cy, cz);

	if (PlayerToPoint(4.0, playerid, cx, cy, cz))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Машина открыта!");
		UnLockCar(carid);
		IsLocked[carid] = 0;
	}

	return 1;
}

flags:paint(CMD_ADMIN_5 | CMD_RCON_OK)
cmd:paint(playerid, params[])
{
	if (PaintballRound == 0)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Paint Ball уже начат!");
	}

	Broadcast_Ooc(0x79F200AA, "Внимание! Начало Paint Balla через 5 минут. Регистрация на пляже Los Santos");
	SetTimer("StartPaintball", 300000, false);
	PaintballRound = 0;

	return 1;
}

flags:veh(CMD_ADMIN_5)
cmd:veh(playerid, params[])
{
	extract params -> new car, color1, color2; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /veh [carid] [цвет1] [цвет2]  (522: NRG | 560: Султан)");

	if (car < 400 || car > 611)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Номер машины не может быть меньше 400 и больше чем 611!");
	}

	if (color1 < 0 || color1 > 126 || color2 < 0 || color2 > 126)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Номер цвета не может быть меньше 0 и больше 126!");
	}

	new
		Float:x,
		Float:y,
		Float:z,
		vehicleid;

	GetPlayerPos(playerid, x, y, z);
	vehicleid = CreateVehicle(car, x, y, z, 0.0, color1, color2, 60000);

	if (vehicleid == INVALID_VEHICLE_ID)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не удалось создать машину!");
	}

	createdvehs++;

	if (createdvehs < sizeof(createdvehicles))
	{
		createdvehicles[createdvehs] = vehicleid;
	}

	if (CreatedCar >= 0 && CreatedCar < sizeof(CreatedCars))
	{
		CreatedCars[CreatedCar] = vehicleid;
	}

	vehcreat[vehicleid] = 1;
	Fuell[vehicleid] = 100;
	SpawnedCar++;
	engineStarted[playerid] = 1;

	new
		bool:car_engine,
		bool:car_lights,
		bool:car_alarm,
		bool:car_doors,
		bool:car_bonnet,
		bool:car_boot,
		bool:car_objective;

	GetVehicleParamsEx(vehicleid, car_engine, car_lights, car_alarm, car_doors, car_bonnet, car_boot, car_objective);
	SetVehicleParamsEx(vehicleid, true, true, car_alarm, car_doors, car_bonnet, car_boot, car_objective);
	UnLockCar(vehicleid);
	LinkVehicleToInterior(vehicleid, GetPlayerInterior(playerid));
	PutPlayerInVehicle(playerid, vehicleid, 0);


	SendClientMessage(playerid, COLOR_WHITE, "Машина ID: %i установлена.", vehicleid);

	return 1;
}
