// dialogs: tuning
#if defined _RLS_DLG_TUNING_INC
	#endinput
#endif
#define _RLS_DLG_TUNING_INC

DialogResponse:Dlg_TuneInstall(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				new listitems[] = "[0] Тень [100 000 вирт]\n[1] Мега[200 000 вирт]\n[2] Rimshine[300 000 вирт]\n[3] Провода[400 000 вирт]\n[4] Классические[500 000 вирт]\n[5] Твист[600 000 вирт]\n[6] Резак[700 000 вирт]\n[7] Переключатель[800 000 вирт]\n[8] Роща[900 000 вирт]\n[9] Импорт[1000 000 вирт]\n[10] Доллар[1100 000 вирт]\n[11] Транс[1200 000 вирт]\n[12] Атомный[1300 000 вирт]\n[13] Ахаб[1400 000 вирт]\n[14] Виртуальные[1500 000 вирт]\n[15] Доступ[1600 000 вирт]";

				Dialog_Open(playerid, Dialog:Dlg_TuneWheels, DIALOG_STYLE:DIALOG_STYLE_LIST, "Колёса", listitems, "Выбрать", "<< Назад");
			}

			case 1:
			{
				new listitems[] = "[0] Race [100 000 вирт]\n[1] Победитель][200 000 вирт]\n[2] Drag[300 000 вирт]\n[3] Альфа[400 000 вирт]\n[4] Чемпион[500 000 вирт]\n[5] Гонки[600 000 вирт]\n[6] Worx[700 000 вирт]\n[7] Ярость[800 000 вирт]\n[8] Alien[900 000 вирт][Flash]\n[9] X-Flow[1000 000 вирт] [Flash]\n[10] Alien[1100 000 вирт][Statum]\n[11] X-Flow[1200 000 вирт] [Statum]\n[12] Alien[1300 000 вирт] [Султан]\n[13] X-Flow[1400 000 вирт] [Султан]";

				Dialog_Open(playerid, Dialog:Dlg_TuneSpoilers, DIALOG_STYLE:DIALOG_STYLE_LIST, "Спойлеры", listitems, "Выбрать", "<< Назад");
			}

			case 2://Бампера
			{
				new listitems[] = "[0] Султан\n[1] Элегия\n[2] Flash\n[3] Jester\n[4] Uranus\n[5] Remington\n[6] Бродвей\n[7] Саванна\n[8] Торнадо";

				Dialog_Open(playerid, Dialog:Dlg_TuneSpoilers2, DIALOG_STYLE:DIALOG_STYLE_LIST, "Спойлеры", listitems, "Выбрать", "<< Назад");
			}

			case 3:
			{
				new listitems[] = "[0] Paintjob [100 000 вирт]\n[1] Paintjob [200 000 вирт]\n[2] Paintjob [300 000 вирт]";

				Dialog_Open(
					playerid,
					Dialog:Dlg_TunePaintjob,
					DIALOG_STYLE:DIALOG_STYLE_LIST,
					"Покрасочные работы | Покраску поддерживают не все машины",
					listitems,
					"Выбрать",
					"<< Назад"
				);
			}

			case 4:
			{
				new listitems[] = "[0] Чёрный [100 000 вирт]\n[1] Красный][100 000 вирт]\n[2] Серый[100 000 вирт]\n[3] Белый[100 000 вирт]\n[4] Синий[100 000 вирт]\n[5] Голубой[100 000 вирт]\n[6] Зелёный[100 000 вирт]";

				Dialog_Open(playerid, Dialog:Dlg_TuneColors, DIALOG_STYLE:DIALOG_STYLE_LIST, "Цвета", listitems, "Выбрать", "<< Назад");
			}

			case 5:
			{
				if(PlayerInfo[playerid][pEngineHealth] >= 100) return SendClientMessage(playerid, 0x6495EDFF, "Ремонт двигателя возможен, только если его состояние ниже 100 процентов!");
				if(PlayerInfo[playerid][pCash] < 500000) return SendClientMessage(playerid, COLOR_GRAD1, "Не достаточно денег!");
				repairdvig[playerid] = 1;
				SendClientMessage(playerid, 0x6495EDFF, "Ремонт двигателя заказан!");
				Cash_Add(playerid, -(500000));
			}

			case 6:
			{
				new str[128];
				static sctring[2000];

				sctring[0] = EOS;
				format(str,sizeof(str),"<< Информация по тюнингу >>\n\n");
				strcat(sctring,str);
				format(str,sizeof(str),"В данной мастерской, вы можете установить на свой автомобиль: \".\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Цвет, Покрасочную работу, Колёса, Спойлер, Передний и Задний Бампер,\n");
				strcat(sctring,str);
				format(str,sizeof(str),"а так же отремонтировать двигатель своей машины.\n\n\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Обратите внимание!\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Бампера и Спойлеры,а так же Покрасочные работы подходят не ко всем автомобилям.\n\n\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Список машин, которые поддерживают данные детали:\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Элегия, Jester, Султан, Flash,Remington, Camper, Savanna\n");
				strcat(sctring,str);
				format(str,sizeof(str),"Slamvan, Blade, Uranus, Stratum, Broadway, Tornado");
				strcat(sctring,str);
				Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Информация по тюнингу",sctring,"Ок","");
			}

			case 7:
			{
				Dialog_Open(
					playerid,
					Dialog:Dlg_TuneNitro,
					DIALOG_STYLE:DIALOG_STYLE_LIST,
					"Закись азота",
					"2X [200000]\n5X [300000]\n10X [400000]",
					"Выбрать",
					"<< Назад"
				);
			}

			case 8:
			{
				if(PlayerInfo[playerid][pCash] < 200000) return SendClientMessage(playerid, COLOR_GRAD1, "Не достаточно денег!");
				carHydraulics[playerid] = 1087;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(200000));
				SendClientMessage(playerid, 0x6495EDFF, "[Гидравлика] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}
		}
	}
	else
	{
		return 1;
	}


	return 1;
}

enum E_TUNE_PART
{
	tpPrice,
	tpModel
}

static const g_tune_wheels[][E_TUNE_PART] =
{
	{100000, 1073},
	{200000, 1074},
	{300000, 1075},
	{400000, 1076},
	{500000, 1077},
	{600000, 1078},
	{700000, 1079},
	{800000, 1080},
	{900000, 1081},
	{1000000, 1082},
	{1100000, 1083},
	{1200000, 1084},
	{1300000, 1085},
	{1400000, 1096},
	{1500000, 1097},
	{1600000, 1098}
};

DialogResponse:Dlg_TuneWheels(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}

	if(listitem < 0 || listitem >= sizeof g_tune_wheels)
	{
		return 1;
	}

	if(PlayerInfo[playerid][pCash] < g_tune_wheels[listitem][tpPrice])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
	}

	carWheels[playerid] = g_tune_wheels[listitem][tpModel];
	tuneOrdered[playerid] = 1;
	Cash_Add(playerid, -g_tune_wheels[listitem][tpPrice]);
	SendClientMessage(playerid, 0x6495EDFF, "[Колёса] Заказ принят, садитесь в ваш автомобиль!");
	SetPlayerChatBubble(playerid, "Выполнил(а) заказ", COLOR_PURPLE, 30.0, 10000);

	return 1;
}


DialogResponse:Dlg_TuneSpoilers2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pCarModel] != 560) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] X- Flow [задний] [500000]\n[1] Alien [задний] [600000]\n[2] X-Flow [передний] [500000]\n[3] Alien [передний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperA, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 1:
			{
				if(PlayerInfo[playerid][pCarModel] != 562) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] X- Flow [передний] [500000]\n[1] Alien [передний] [600000]\n[2] X-Flow [задний] [500000]\n[3] Alien [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperB, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 2:
			{
				if(PlayerInfo[playerid][pCarModel] != 565) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] X- Flow [передний] [500000]\n[1] Alien [передний] [600000]\n[2] X-Flow [задний] [500000]\n[3] Alien [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperC, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 3:
			{
				if(PlayerInfo[playerid][pCarModel] != 559) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] Chrome [передний] [500000]\n[1] Alien [передний] [600000]\n[2] X-Flow [задний] [500000]\n[3] Alien [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperD, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 4:
			{
				if(PlayerInfo[playerid][pCarModel] != 558) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] X- Flow [передний] [500000]\n[1] Alien [передний] [600000]\n[2] X-Flow [задний] [500000]\n[3] Alien [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperE, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 5:
			{
				if(PlayerInfo[playerid][pCarModel] != 534) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] Chrome [передний] [500000]\n[1] Slamin [передний] [600000]\n[2] Slamin [задний] [500000]\n[3] Chrome [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperF, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 6:
			{
				if(PlayerInfo[playerid][pCarModel] != 575) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] Chrome [передний] [500000]\n[1] Chrome 2 [передний] [600000]\n[2] Slamin [задний] [500000]\n[3] Slamin 2 [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperG, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 7:
			{
				if(PlayerInfo[playerid][pCarModel] != 567) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] Chrome [передний] [500000]\n[1] Slamin [передний] [600000]\n[2] Slamin [задний] [500000]\n[3] Chrome [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperH, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}

			case 8:
			{
				if(PlayerInfo[playerid][pCarModel] != 576) return SendClientMessage(playerid, COLOR_GRAD1, "Ваша машина не поддерживает данную деталь!");
				new listitems[] = "[0] Chrome [передний] [500000]\n[1] Slamin [передний] [600000]\n[2] Slamin [задний] [500000]\n[3] Chrome [задний] [600000]";

				Dialog_Open(playerid, Dialog:Dlg_TuneBumperI, DIALOG_STYLE:DIALOG_STYLE_LIST, "Бампера", listitems, "Выбрать", "<< Назад");
			}
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_TuneBumperA(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 0, 4);

	return 1;
}

// элегия
DialogResponse:Dlg_TuneBumperB(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 4, 4);

	return 1;
}

// flash
DialogResponse:Dlg_TuneBumperC(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 8, 4);

	return 1;
}

// jester
DialogResponse:Dlg_TuneBumperD(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 12, 4);

	return 1;
}

// Uranus
DialogResponse:Dlg_TuneBumperE(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 16, 4);

	return 1;
}

// reb
DialogResponse:Dlg_TuneBumperF(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 20, 4);

	return 1;
}

// brod
DialogResponse:Dlg_TuneBumperG(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 24, 4);

	return 1;
}

// sava
DialogResponse:Dlg_TuneBumperH(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 28, 4);

	return 1;
}

// tornado
DialogResponse:Dlg_TuneBumperI(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return Tune_ShowInstallMenu(playerid);
	}

	Tune_OrderBumper(playerid, listitem, 32, 4);

	return 1;
}


DialogResponse:Dlg_TunePaintjob(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carPaintjob[playerid] = 0;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Покраска] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 1:
			{
				if(PlayerInfo[playerid][pCash] < 200000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carPaintjob[playerid] = 1;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(200000));
				SendClientMessage(playerid, 0x6495EDFF, "[Покраска] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 2:
			{
				if(PlayerInfo[playerid][pCash] < 300000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carPaintjob[playerid] = 2;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(200000));
				SendClientMessage(playerid, 0x6495EDFF, "[Покраска] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_TuneNitro(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pCash] < 200000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carNitro[playerid] = 1009;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(200000));
				SendClientMessage(playerid, 0x6495EDFF, "[Нитро] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 1:
			{
				if(PlayerInfo[playerid][pCash] < 300000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carNitro[playerid] = 1008;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(300000));
				SendClientMessage(playerid, 0x6495EDFF, "[Нитро] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 2:
			{
				if(PlayerInfo[playerid][pCash] < 400000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carNitro[playerid] = 1010;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(400000));
				SendClientMessage(playerid, 0x6495EDFF, "[Нитро] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_TuneColors(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 0;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 1:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 3;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 2:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 9;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 3:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 1;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 4:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 79;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 5:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 2;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}

			case 6:
			{
				if(PlayerInfo[playerid][pCash] < 100000)return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
				carColor[playerid] = 86;
				tuneOrdered[playerid] = 1;
				Cash_Add(playerid, -(100000));
				SendClientMessage(playerid, 0x6495EDFF, "[Цвет] Заказ принят, садитесь в ваш автомобиль!");
				SetPlayerChatBubble(playerid,"Выполнил(а) заказ",COLOR_PURPLE,30.0,10000);
			}
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}

enum E_TUNE_SPOILER
{
	spPrice,
	spModel,
	spCar // 0 = fits any car, otherwise the only car model it fits
}

static const g_tune_spoilers[][E_TUNE_SPOILER] =
{
	{100000, 1000, 0},
	{200000, 1001, 0},
	{300000, 1002, 0},
	{400000, 1003, 0},
	{500000, 1014, 0},
	{600000, 1015, 0},
	{700000, 1016, 0},
	{800000, 1023, 0},
	{900000, 1049, 565},
	{1000000, 1050, 565},
	{1100000, 1058, 561},
	{1200000, 1060, 561},
	{1300000, 1138, 576},
	{1400000, 1139, 560}
};

DialogResponse:Dlg_TuneSpoilers(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		new listitems[] = "{D1DBD0}[1] Установка колёс\n{FEBC41}[2] Установка спойлера\n{D1DBD0}[3] Установка бампера\n[4] Цветовые работы\n[5] Покраска\n[6] Ремонт двигателя [500 000 вирт]\n[7] INFO\n[8] Закись азота\n[9] Гидравлика [200 000]";

		Dialog_Open(playerid, Dialog:Dlg_TuneInstall, DIALOG_STYLE:DIALOG_STYLE_LIST, "Установка тюнинга", listitems, "Выбрать", "Отмена");
		return 1;
	}

	if(listitem < 0 || listitem >= sizeof g_tune_spoilers)
	{
		return 1;
	}

	if(PlayerInfo[playerid][pCash] < g_tune_spoilers[listitem][spPrice])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
	}

	if(g_tune_spoilers[listitem][spCar] != 0 && PlayerInfo[playerid][pCarModel] != g_tune_spoilers[listitem][spCar])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Ваша машина не поддерживает данную деталь!");
	}

	carSpoiler[playerid] = g_tune_spoilers[listitem][spModel];
	tuneOrdered[playerid] = 1;
	Cash_Add(playerid, -g_tune_spoilers[listitem][spPrice]);
	SendClientMessage(playerid, 0x6495EDFF, "[Спойлер] Заказ принят, садитесь в ваш автомобиль!");
	SetPlayerChatBubble(playerid, "Выполнил(а) заказ", COLOR_PURPLE, 30.0, 10000);

	return 1;
}
