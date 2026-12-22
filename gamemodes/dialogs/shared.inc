// dialogs: shared
#if defined _RLS_DLG_SHARED_INC
	#endinput
#endif
#define _RLS_DLG_SHARED_INC

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)

// Removes "%s" and "%" + next char from dialog input (format-string injection guard, as the old OnDialogResponse did)
stock Dialog_Sanitize(inputtext[])
{
	new pos;

	while ((pos = strfind(inputtext, "%s", true)) != -1)
	{
		strdel(inputtext, pos, pos + 2);
	}

	while ((pos = strfind(inputtext, "%", true)) != -1)
	{
		strdel(inputtext, pos, pos + 2);
	}
}

// Parses a player id typed into a dialog; accepts only a connected player other than the caller (and, when range > 0, one standing nearby)
stock Dialog_ReadTarget(playerid, const inputtext[], &targetid, Float:range = 0.0)
{
	if (!strlen(inputtext) || (inputtext[0] != '-' && !('0' <= inputtext[0] <= '9')))
	{
		SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Введите ID игрока!");

		return 0;
	}

	targetid = strval(inputtext);

	if (targetid < 0 || targetid >= MAX_PLAYERS || !IsPlayerConnected(targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Человек не найден!");

		return 0;
	}

	if (range > 0.0 && !ProxDetectorS(range, playerid, targetid))
	{
		SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Не рядом с вами!");

		return 0;
	}

	return 1;
}

// Parses a house id typed into a dialog; accepts only a valid index of HouseInfo
stock Dialog_ReadHouse(playerid, const inputtext[], &houseid)
{
	if (!strlen(inputtext) || !('0' <= inputtext[0] <= '9'))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Введите номер дома");

		return 0;
	}

	houseid = strval(inputtext);

	if (houseid < 0 || houseid >= sizeof(HouseInfo))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Такого дома не существует");

		return 0;
	}

	return 1;
}

// Interior choices of /edit (admin): interior id and exit point
new const g_house_interior_id[] = { 4, 6, 5, 5, 10, 4, 2, 2, 10 };

new const Float:g_house_interior_exit[][3] =
{
	{-261.9759, 1456.8844, 1084.3672}, // Wood
	{234.1571, 1064.9569, 1084.2104}, // Marble
	{140.9131, 1367.9713, 1083.8621}, // Palace
	{22.7783, 1404.9600, 1084.4297}, // Plain
	{23.8334, 1340.4812, 1084.3750}, // PlainWood
	{261.0654, 1284.2991, 1080.2578}, // Plain2
	{491.0190, 1399.0691, 1080.2578}, // RedWood
	{225.9761, 1239.9126, 1082.1406}, // Plain3
	{2261.3103, -1136.4467, 1050.6328} // Poor
};

// Interior orders of /buildhouse: required house value, price, style id
new const g_house_styles[][3] =
{
	{6000000, 1000000, 1}, // Wood
	{6000000, 1000000, 2}, // Marble
	{6000000, 1000000, 3}, // Palace
	{500000, 100000, 4}, // Plain
	{300000, 150000, 5}, // PlainWood
	{300000, 150000, 6}, // Plain2
	{6000000, 1000000, 7}, // RedWood
	{200000, 50000, 8}, // Plain3
	{90000, 10000, 9} // Poor
};

stock House_ApplyInterior(playerid, const inputtext[], index)
{
	new house;

	if (index < 0 || index >= sizeof(g_house_interior_id) || !Dialog_ReadHouse(playerid, inputtext, house))
	{
		return 0;
	}

	HouseInfo[house][hInt] = g_house_interior_id[index];
	HouseInfo[house][hExitX] = g_house_interior_exit[index][0];
	HouseInfo[house][hExitY] = g_house_interior_exit[index][1];
	HouseInfo[house][hExitZ] = g_house_interior_exit[index][2];
	SendClientMessage(playerid, COLOR_GREEN, "Интерьер дома изменен");

	return 1;
}

stock House_OrderStyle(playerid, const inputtext[], index)
{
	new house;

	if (index < 0 || index >= sizeof(g_house_styles) || !Dialog_ReadHouse(playerid, inputtext, house))
	{
		return 0;
	}

	if (house != PlayerInfo[playerid][pHouseKey] || HouseInfo[house][hOwned] != 1)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы ввели не свой номер дома");
	}

	if (HouseInfo[house][hValue] < g_house_styles[index][0])
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "К сожалению, этот интерьер не подходит для вашего дома...");
	}

	if (PlayerInfo[playerid][pCash] < g_house_styles[index][1])
	{
		new msg[48];

		format(msg, sizeof msg, "У Вас нет %i вирт...", g_house_styles[index][1]);

		return SendClientMessage(playerid, COLOR_GRAD1, "%s", msg);
	}

	Cash_Add(playerid, -g_house_styles[index][1]);
	HouseInfo[house][hStyle] = g_house_styles[index][2];
	SendClientMessage(playerid, COLOR_GREEN, "Ваш заказ встал в очередь...");

	new  msg[96];

	format(msg, sizeof msg, "[Заказ] %s заказал(а) интерьер номер: %i, для своего дома", PlayerInfo[playerid][pName], g_house_styles[index][2]);
	SendJobMessage(7, COLOR_YELLOW2, msg);

	return 1;
}

// Bumper orders of the tuning workshop: price, bumper slot (1/2), component model
new const g_bumper_orders[][3] =
{
	{500000, 2, 1140},
	{600000, 2, 1141},
	{500000, 1, 1170},
	{600000, 1, 1169},
	{500000, 1, 1172},
	{600000, 1, 1171},
	{500000, 2, 1148},
	{600000, 2, 1149},
	{500000, 1, 1152},
	{600000, 1, 1153},
	{500000, 2, 1151},
	{600000, 2, 1150},
	{500000, 1, 1174},
	{600000, 1, 1160},
	{500000, 2, 1161},
	{600000, 2, 1159},
	{500000, 1, 1165},
	{600000, 1, 1166},
	{500000, 2, 1167},
	{600000, 2, 1168},
	{500000, 1, 1179},
	{600000, 1, 1185},
	{500000, 2, 1184},
	{600000, 2, 1183},
	{500000, 1, 1176},
	{600000, 1, 1174},
	{500000, 2, 1175},
	{600000, 2, 1177},
	{500000, 1, 1189},
	{600000, 1, 1188},
	{500000, 2, 1187},
	{600000, 2, 1186},
	{500000, 1, 1191},
	{600000, 1, 1190},
	{500000, 2, 1192},
	{600000, 2, 1193}
};

stock Tune_ShowInstallMenu(playerid)
{
	new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";
	return Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
}

// Handles one bumper list: rows [first, first + count) of g_bumper_orders, picked by listitem
stock Tune_OrderBumper(playerid, listitem, first, count)
{
	if (listitem < 0 || listitem >= count || first < 0 || first + count > sizeof(g_bumper_orders))
	{
		return 0;
	}

	new row = first + listitem;

	if (PlayerInfo[playerid][pCash] < g_bumper_orders[row][0])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
	}

	if (g_bumper_orders[row][1] == 1)
	{
		carBumper1[playerid] = g_bumper_orders[row][2];
	}
	else
	{
		carBumper2[playerid] = g_bumper_orders[row][2];
	}

	tuneOrdered[playerid] = 1;
	Cash_Add(playerid, -g_bumper_orders[row][0]);
	SendClientMessage(playerid, 0x6495EDFF, "[Бампер] Заказ принят, садитесь в ваш автомобиль!");

	SetPlayerChatBubble(playerid, "Выполнил(а) заказ", COLOR_PURPLE, 30.0, 10000);

	return 1;
}
