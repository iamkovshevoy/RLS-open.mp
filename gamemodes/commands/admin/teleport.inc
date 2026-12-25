// commands: admin/teleport
#if defined _RLS_CMD_ADMIN_TELEPORT_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_TELEPORT_INC

flags:setpos(CMD_ADMIN_6)
cmd:setpos(playerid, params[])
{
	extract params -> new house; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setpos [ Дом ]");

	if(house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	new Float:x, Float:y, Float:z;

	GetPlayerPos(playerid, x, y, z);
	HouseInfo[house][hEntranceX] = x;
	HouseInfo[house][hEntranceY] = y;
	HouseInfo[house][hEntranceZ] = z;
	BuyHouse();
	SendAdminActionToAdmins(playerid, "изменил вход дома");

	return 1;
}


flags:setposcar(CMD_ADMIN_6)
cmd:setposcar(playerid, params[])
{
	extract params -> new house; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /setposcar [ дом ]");

	if(house < 0 || house >= sizeof(HouseInfo))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверный номер дома!");
	}

	new Float:x, Float:y, Float:z, Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	HouseInfo[house][hCarX] = x;
	HouseInfo[house][hCarY] = y;
	HouseInfo[house][hCarZ] = z;
	HouseInfo[house][hCarAngle] = angle;
	SendClientMessage(playerid, COLOR_GREY, "Координаты машины установлены");
	SendAdminActionToAdmins(playerid, "изменил координаты машины дома");

	return 1;
}

// audit cmd-migration: admin commands, batch 4 (punishments / teleports / player actions)

flags:reoff(CMD_ADMIN_2)
cmd:reoff(playerid, params[])
{
	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING)
	{
		StopSpectate(playerid);
	}

	SetPlayerWeapons(playerid);
	SetPlayerHealth(playerid, 100);

	return 1;
}


flags:mark(CMD_ADMIN_1)
cmd:mark(playerid, params[])
{
	GetPlayerPos(playerid, TeleportDest[playerid][0], TeleportDest[playerid][1], TeleportDest[playerid][2]);
	SendClientMessage(playerid, COLOR_WHITE, "Точка телепортирования установлена!");

	return 1;
}


flags:gotomark(CMD_ADMIN_1)
cmd:gotomark(playerid, params[])
{
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(playerid), TeleportDest[playerid][0], TeleportDest[playerid][1], TeleportDest[playerid][2]);
	}
	else
	{
		SetPlayerPos(playerid, TeleportDest[playerid][0], TeleportDest[playerid][1], TeleportDest[playerid][2]);
	}

	SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы!");
	SetPlayerInterior(playerid, 0);

	return 1;
}


flags:goto(CMD_ADMIN_2)
alias:goto("g")
cmd:goto(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /g(oto) [id]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new tstate = _:GetPlayerState(targetid);

	if(tstate != _:PLAYER_STATE_ONFOOT && tstate != _:PLAYER_STATE_DRIVER && tstate != _:PLAYER_STATE_PASSENGER)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Игрок не вступил в игру!");
	}

	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(targetid, x, y, z);

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(playerid), x, y + 4.0, z);
	}
	else
	{
		SetPlayerPos(playerid, x, y + 2.0, z);
		SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(targetid));
		SetPlayerInterior(playerid, GetPlayerInterior(targetid));
	}

	SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы!");

	return 1;
}


flags:gethere(CMD_ADMIN_3)
cmd:gethere(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /gethere [id]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	new tstate = _:GetPlayerState(targetid);

	if(tstate != _:PLAYER_STATE_ONFOOT && tstate != _:PLAYER_STATE_DRIVER && tstate != _:PLAYER_STATE_PASSENGER)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Игрок не вступил в игру!");
	}

	if(PlayerEx[targetid][VarEx] > 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "- Данный игрок AFK");
	}

	new
		Float:x,
		Float:y,
		Float:z,
		inter = GetPlayerInterior(playerid),
		vworld = GetPlayerVirtualWorld(playerid);

	GetPlayerPos(playerid, x, y, z);

	if(PlayerInfo[playerid][pInterior] > 0)
	{
		SetPlayerInterior(targetid, inter);
		PlayerInfo[targetid][pInterior] = inter;
		PlayerInfo[targetid][pLocation] = PlayerInfo[playerid][pLocation];
		SetPlayerVirtualWorld(targetid, vworld);
	}
	else
	{
		SetPlayerInterior(targetid, inter);
		SetPlayerVirtualWorld(targetid, vworld);

		if(z > 930.0)
		{
			PlayerInfo[targetid][pInterior] = inter;
		}
	}

	if(GetPlayerState(targetid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(targetid), x, y + 4.0, z);
	}
	else
	{
		SetPlayerPos(targetid, x, y + 2.0, z);
	}

	SendClientMessage(targetid, COLOR_WHITE, "Вы были телепортированы администратором Samp Role Play");
	SendAdminActionToAdmins(playerid, "телепортировал игрока к себе");

	return 1;
}


flags:teleport(CMD_ADMIN_3)
alias:teleport("tp")
cmd:teleport(playerid, params[])
{
	if(!AdminPanelAccess(playerid))
	{
		return 1;
	}

	Dialog_Open(
		playerid,
		Dialog:Dlg_TeleportList,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"Teleport List",
		"Автовокзал\nВинивуд\nЦентр СФ\nЦентр ЛВ\nFBI\nРабота грузчиков\nГетто\nАвтошкола\nЛес\nАвтовокзал-2\nМэрия\nМэрия-2\nЗона 51 КПП\nCasino Rich\nAmmo LS\nАвианосец стоянка\nСклад Армии 51\nАвтопарк\nГонки\nAdmin деревня\nАэро ЛС\nPaintBall\nВелогонки\nТюрьма Лс\nТюрьма читеров",
		"Выбрать",
		"Закрыть"
	);

	return 1;
}


flags:recon(CMD_ADMIN_2)
alias:recon("re")
cmd:recon(playerid, params[])
{
	extract params -> new player:specid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /re(con) [id]");

	if(!IsPlayerConnected(specid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не найден!");
	}

	if(specid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Нельзя наблюдать за самим собой!");
	}

	if(PlayerInfo[specid][pAdmin] >= 6)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Наблюдение за администрацией запрещено!");
	}

	if(GetPlayerState(specid) == PLAYER_STATE_SPECTATING && gSpectateID[specid] != INVALID_PLAYER_ID)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Админ в режиме наблюдения");
	}

	new tstate = _:GetPlayerState(specid);

	if(tstate != _:PLAYER_STATE_ONFOOT && tstate != _:PLAYER_STATE_DRIVER && tstate != _:PLAYER_STATE_PASSENGER)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Игрок не вступил в игру!");
	}

	new
		WEAPON:weapon,
		ammo;

	GetPlayerWeaponData(playerid, WEAPON_SLOT:2, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot2] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo2] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:3, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot3] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo3] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:4, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot4] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo4] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:5, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot5] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo5] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:6, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot6] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo6] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:7, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot7] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo7] = ammo;
	GetPlayerWeaponData(playerid, WEAPON_SLOT:8, weapon, ammo);
	PlayerInfo[playerid][pWeaponSlot8] = _:weapon;
	PlayerInfo[playerid][pWeaponSlotAmmo8] = ammo;
	StartSpectate(playerid, specid);

	return 1;
}


flags:int(CMD_ADMIN_6)
cmd:int(playerid, params[])
{
	extract params -> new num; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /int [1-135]");

	if(num < 1 || num > sizeof(g_int_table))
	{
		return SendClientMessage(playerid, COLOR_WHITE, "Введите: /int [1-135]");
	}

	SetPlayerPos(playerid, g_int_table[num - 1][0], g_int_table[num - 1][1], g_int_table[num - 1][2]);
	SetPlayerInterior(playerid, floatround(g_int_table[num - 1][3]));

	return 1;
}
