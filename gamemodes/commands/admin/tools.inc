// commands: admin/tools
#if defined _RLS_CMD_ADMIN_TOOLS_INC
	#endinput
#endif
#define _RLS_CMD_ADMIN_TOOLS_INC

flags:tes(CMD_ADMIN_6)
cmd:tes(playerid, params[])
{
	new
		Float:angle;

	GetPlayerFacingAngle(playerid, angle);
	SendClientMessage(playerid, COLOR_GREY, "Координаты: %f", angle);

	return 1;
}


flags:edit(CMD_ADMIN_6)
cmd:edit(playerid, params[])
{
	if(PlayerInfo[playerid][pMuted] == 1)
	{
		SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!");

		return 1;
	}

	Dialog_Open(
		playerid,
		Dialog:Dlg_ActionMenu,
		DIALOG_STYLE:DIALOG_STYLE_LIST,
		"Выберите действие",
		"Продать все дома\nУстановить дому интерьер\nРаспределить все дома по классам\n Распределить по интерьерам\n Продать все Бизы\n Убрать дома по 0 вирт\n Распределить цену домов от 599 номера",
		"Ок",
		"Закрыть"
	);

	return 1;
}


flags:showc(CMD_ADMIN_6)
cmd:showc(playerid, params[])
{

	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hCarAngle] <= 0)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Номер Дома: %i | Владелец: %s ", h, HouseInfo[h][hOwner]);
		}
	}

	return 1;
}


flags:showy(CMD_ADMIN_6)
cmd:showy(playerid, params[])
{

	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hCarY] <= 0)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Номер Дома: %i | Владелец: %s ", h, HouseInfo[h][hOwner]);
		}
	}

	return 1;
}


flags:showx(CMD_ADMIN_6)
cmd:showx(playerid, params[])
{

	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(HouseInfo[h][hCarX] <= 0)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Номер Дома: %i | Владелец: %s ", h, HouseInfo[h][hOwner]);
		}
	}

	return 1;
}


flags:noooc(CMD_ADMIN_6)
cmd:noooc(playerid, params[])
{
	if(noooc == 0)
	{
		noooc = 1;
		Broadcast_All(COLOR_WHITE, "Общий чат выключен администратором!");
	}
	else
	{
		noooc = 0;
		Broadcast_All(COLOR_WHITE, "Общий чат включен администратором!");
	}

	return 1;
}


flags:hbject(CMD_ADMIN_5)
cmd:hbject(playerid, params[])
{
	extract params -> new modelid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /hbject [модель]");

	if(modelid < 1 || modelid > 19999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "Неверная модель объекта!");
	}

	new
		Float:x,
		Float:y,
		Float:z,
		line[160],
		File:savefile;

	GetPlayerPos(playerid, x, y, z);
	CreateDynamicObject(modelid, x, y, z, 0.0, 0.0, 250.0);
	format(line, sizeof line, "CreateObject(%i, %f, %f, %f, ,0.00000000,0.00000000,0.00000000, 250.0);\n", modelid, x, y, z);
	SendClientMessage(playerid, 0xFFFFFFAA, "Объект сохранен в файле scriptfiles/object.txt");

	savefile = fopen("object.txt", io_append);

	if(savefile)
	{
		fwrite(savefile, line);
		fclose(savefile);
	}

	return 1;
}


flags:max(CMD_ADMIN_4)
cmd:max(playerid, params[])
{
	extract params -> new player:targetid, string:cmdline[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /max [id] [команда]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не найден!");
	}

	PC_EmulateCommand(targetid, cmdline);
	SendAdminActionToAdmins(playerid, "выполнил команду от имени игрока");

	return 1;
}


flags:buben(CMD_ADMIN_6)
cmd:buben(playerid, params[])
{
	extract params -> new player:targetid; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /buben [id]");

	if(!IsPlayerConnected(targetid))
	{
		return SendClientMessage(playerid, COLOR_GREY, "Игрок не найден!");
	}

	new

		msg[96];

	format(msg, sizeof msg, "%s стучит в бубен", PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(targetid, msg, COLOR_PURPLE, 30.0, 10000);
	ApplyAnimation(targetid, "DANCING", "DAN_Loop_A", 4.1, true, true, true, true, 0, SYNC_ALL);
	SendAdminActionToAdmins(playerid, "включил анимацию игроку");

	return 1;
}


flags:chat(CMD_ADMIN_2)
cmd:chat(playerid, params[])
{
	if(!BigEar[playerid])
	{
		BigEar[playerid] = 1;
		SendClientMessage(playerid, COLOR_GRAD2, "Слушать чат ON");
	}
	else
	{
		BigEar[playerid] = 0;
		SendClientMessage(playerid, COLOR_GRAD2, "Слушать чат OFF");
	}

	return 1;
}


flags:cnn(CMD_ADMIN_2)
cmd:cnn(playerid, params[])
{
	extract params -> new string:text[64]; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /cnn [cnn textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]");

	new

		msg[128];

	format(msg, sizeof msg, "~b~%s: ~w~%s", PlayerInfo[playerid][pName], text);

	foreach (new i : Player)
	{
		GameTextForPlayer(i, msg, 5000, 6);
	}

	return 1;
}


flags:cnnn(CMD_ADMIN_3)
cmd:cnnn(playerid, params[])
{
	extract params -> new txtid, string:text[64]; else return SendClientMessage(playerid, COLOR_GRAD2, "Использование: /cnnn <type> [cnnc textformat ~n~=Newline ~r~=Red ~g~=Green ~b~=Blue ~w~=White ~y~=Yellow]");

	if(txtid < 0 || txtid > 6 || txtid == 2)
	{
		return SendClientMessage(playerid, COLOR_GRAD2, "Тип должен быть 0-6, кроме 2!");
	}

	new msg[96];

	format(msg, sizeof msg, "~w~%s", text);

	foreach (new i : Player)
	{
		GameTextForPlayer(i, msg, 5000, txtid);
	}

	return 1;
}


flags:fstyle(CMD_ADMIN_1)
cmd:fstyle(playerid, params[])
{
	extract params -> new style; else return SendClientMessage(playerid, COLOR_WHITE, "Введите: /fstyle [style 1-4]");

	switch(style)
	{
		case 1:
		{
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_NORMAL);
			SendClientMessage(playerid, COLOR_WHITE, "Обычный стиль");
		}

		case 2:
		{
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_BOXING);
			SendClientMessage(playerid, COLOR_WHITE, "Стиль РМ");
		}

		case 3:
		{
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KUNGFU);
			SendClientMessage(playerid, COLOR_WHITE, "Стиль YAKUZA");
		}

		case 4:
		{
			SetPlayerFightingStyle(playerid, FIGHT_STYLE_KNEEHEAD);
			SendClientMessage(playerid, COLOR_WHITE, "Стиль LCN");
		}

		default: SendClientMessage(playerid, COLOR_WHITE, "Введите: /fstyle [style 1-4]");
	}

	return 1;
}

// Attached flare state per player (0 = none, 1 = flare, 2 = flare + smoke)
static g_flare[MAX_PLAYERS];

static Flare_Clear(playerid)
{
	RemovePlayerAttachedObject(playerid, 1);
	RemovePlayerAttachedObject(playerid, 2);
	g_flare[playerid] = 0;

	return 1;
}


flags:flare(CMD_ADMIN_1)
cmd:flare(playerid, params[])
{
	if(g_flare[playerid] != 0)
	{
		return Flare_Clear(playerid);
	}

	SetPlayerAttachedObject(playerid, 1, 354, 5, 0.1, 0.05, 0.0, 0.0, 90.0, 180.0);
	g_flare[playerid] = 1;

	return 1;
}


flags:flare2(CMD_ADMIN_1)
cmd:flare2(playerid, params[])
{
	if(g_flare[playerid] != 0)
	{
		return Flare_Clear(playerid);
	}

	SetPlayerAttachedObject(playerid, 1, 1672, 5, 0.08, 0.05, 0.0, 0.0, 180.0, 180.0);
	SetPlayerAttachedObject(playerid, 2, 18728, 5, -1.5, 0.0, 0.0, 0.0, 90.0, 180.0);
	g_flare[playerid] = 2;

	return 1;
}
