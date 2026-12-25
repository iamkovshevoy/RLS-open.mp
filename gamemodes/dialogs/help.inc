// dialogs: help
#if defined _RLS_DLG_HELP_INC
	#endinput
#endif
#define _RLS_DLG_HELP_INC

DialogResponse:Dlg_HelpShort(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
	 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
		showhelp[playerid] = 1;
	}
	else
	{
		showhelp[playerid] = 0;
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_HelpMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpChat, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Общение",
				"<< Общение >>\n\n \
					Вы можете обращаться с другими игроками через чат в левом верхнем углу.\n \
					Чтобы напечатать сообщение нажмите клавишу \"F6\" или \"T\"(на латинеце).\n \
					Так же с помощью чата используются все команды сервера, к примеру \"/mm\".\n\n\n \
					Используйте \"/mm\" для просмотра команд...\n \
					Более подробное описание вы найдете на нашем сайте: Forum.ru",
				"Далее >>", "Меню");
		}
		if(listitem == 1)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpPlayerList, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Список игроков",
				"<< Список игроков >>\n\n \
					Данный список можно посмотреть нажав клавишу \"TAB\".\n \
					Там вы увидите:\n\n \
					\"ID\" игрока(используется в командах)\n \
					\"Ник(РП имя игрока)\"\n \
					\"Уровень(lvl)\" в графе score(Повышается автоматически каждый отыгранный час)\n \
					\"Пинг\" это не слишком важно, поэтому я не буду нагружать вас лишней информацией.\n\n \
					Для просмотра списка полностью, используйте прокрутку с право.\n \
					Вы в этой табличке всегда отображаетесь первым, независимо от ID.",
				"Далее >>", "Меню");
		}
		if(listitem == 2)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpTransport, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Транспорт",
				"<< Транспорт >>\n\n \
					Я надеюсь вы умеете ездить, но даже если нет, наши Авто Инструкторы вас научат.\n \
					В Автошколу вам придется идти в любом случае, поскольку езда разрешена только\n \
					с правами. Ну а пока вы можете воспользоваться мотороллером,\n \
					Или же общественным транспортом\n\n \
					Для того чтобы сесть на пассажирское место используйте клавишу \"G\"",
				"Далее >>", "Меню");
		}
		if(listitem == 3)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpGeneral, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Общее",
				"<< Общее >>\n\n \
					Играя на сервере ваш лвл повышается автоматически.\n \
					После получения определенного левла открываются новые возможности\n\n \
					Но уровень персонажа не главное! На нашем сервере можно зарабатывать\n \
					деньги, после покупать дома, машины и т.д Можно вступить в банду и воевать за\n \
					территории, тем самым расширяя бизнес. Или стать членом мафии.\n\n \
					Можно работать полицейским защищая гражданских. И это только малая часть доступного!",
				"Далее >>", "Меню");
		}
		if(listitem == 4)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpTransport2, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Транспорт часть 2",
				"<< Транспорт >>\n\n \
					Для управления машиной необходимы водительские права, а пилатирование самолета\n \
					лицензия пилота. Транспорту нужен бензин, которым можно заправиться на любой заправке.\n \
					При нарушении Правил дорожного движения(превышение скорости...), вас могут оштрафовать.\n\n \
					<< Работа >>\n\n \
					Многие профессии доступны каждому гражданскому. Устроиться на работу можно в Мэрии.\n \
					К примеру Водитель автобуса, Таксист, Механик.",
				"Далее >>", "Меню");
		}
		if(listitem == 5)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpWeapons, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Оружие и Убийство",
				"<< Оружие и Убийство >>\n\n \
					Для ношения оружия необходима лицензия, без нее вас не впустят в магазин.\n \
					Но оружие можно достать и другими способами.\n\n \
					За убисйтво человека вы будете объявлены в розыск, как опасный преступник,\n \
					а при аресте вы лишитесь крупной суммы денег и сядете в тюрьму!\n \
					Изначально ваши навыки владения оружием будут малы, но со временем вы сможете\n \
					стать элитным стрелком, и относиться к вам будут с уважением!",
				"Далее >>", "Меню");
		}
		if(listitem == 6)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpRolePlay, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Role Play",
				"Role Play - Ролевая игра, игра по ролям.\n \
					Я объясню более понятно. Вам предоставлены уже готовые роли, к примеру\n \
					Бандит, Полицейский.\n \
					Состоя в банде вы продаете наркотики, оружие. Грабите военные склады и т.п.\n \
					Состоя в Полиции вы следите за порядком, и пытаетесь посадить тех же бандитов.\n \
					Если вам не нравиться выше написанное, то можете стать к примеру репортером, и\n \
					вести собственную передачу по радио.",
				"Далее >>", "Меню");
		}
		if(listitem == 7)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Первые шаги",
				"<< Первые шаги (Первые деньги) >>\n\n \
					Вам потребуются деньги, заработать немного денег вы можете на заводах, работая грузчиком.\n \
					Добраться на завод вы можете на автобусе \'Внутригородской ЛС\' или на такси,\n \
					первый раз таксист отвезет вас бесплатно, просто сядьте в свободное такси.\n \
					Также заметьте, если у вас нет денег, то вы можете ехать на автобусе бесплатно.",
				"Далее >>", "Меню");
		}
		if(listitem == 8)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps2, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Первые шаги часть 2",
				"<< Первые шаги (Водительские права) >>\n\n \
					Как только вы заработаете немного денег, отправляйтесь в автошколу.\n \
					Автошкола находиться в Сан Фиерро (2ой город).\n \
					Стоимость сдачи экзамена состовляет 500 вирт.\n \
					Добраться вы можете на автобусе \'Лос Сантос - Сан Фиерро\'.",
				"Далее >>", "Меню");
		}
		if(listitem == 9)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps3, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Первые шаги часть 3",
				"<< Первые шаги (Постоянная работа) >>\n\n \
					После того как вы заработаете денег и получите права\n \
					вы сможете устроиться на официальную работу.\n \
					Устроиться на работу, и ознакомиться со списком профессий, вы можете в мэрии.\n \
					Добирайтесь на \'Внутригородском ЛС\'",
				"Далее >>", "Меню");
		}
		if(listitem == 10)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpSalary, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Часовая зарплата",
				"<< Часовая зарплата >>\n\n \
					Каждый час в 00 игроки получают банковский чек, в котором указаны все доходы и\n \
					расходы.\n \
					Доходы: Зарплата с работы.\n \
					Расходы: Налог государству(после 5 лвл), Счет за телефон(если вы звонили),\n \
					Кварплата(если вы владелец дома).",
				"Далее >>", "Меню");
		}
		if(listitem == 11)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpSalary2, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Часовая зарплата",
				"<< Зарплата фракции >>\n\n \
					В некоторых фракциях вы получаете Зарплату каждый час от государства.\n \
					В других эта зарплата выдается лидером. Все организации на сервере имеют\n \
					свой заработок. Где то нелегальный бизнес, где то постоянная зарплата.\n\n \
					Банды: Бизнес(Нелегальный), Оружие и Наркотики, Ограбление.\n \
					Репортеры: Бизнес(Легальный), Реклама.\n \
					Мэрия: От адвоката до Управления казной.",
				"Далее >>", "Меню");
		}
		if(listitem == 12)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpBusiness, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Бизнес",
				"<< Бизнес >>\n\n \
					Все клубы, бары, забегаловки являются бизнесами, которые можно арендовать.\n \
					По мимо этого еще есть Бензоправки и Магазины.\n \
					Чтобы заработать на бизнесе нужен начальный капитал. Для лицензии,\n \
					Аренды помещения, Продуктов.",
				"Далее >>", "Меню");
		}
		if(listitem == 13)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpTerrain, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Местность",
				"<< Местность >>\n\n \
					Лос Сантос(1 город) самый опасный город, так как здесь большое количество\n \
					бандитов. Районы банд выделены на карте особыми цветами, но только там\n \
					можно купить оружие по дешевле и ни кто не спросит у вас лицензии\n\n \
					Сан Фиерро(2 город). Если не хотите каждый день сталкиваться с беззаконием,\n \
					то поселитесь в этом городе.\n\n \
					Лас Вентурас(3 город). Город азарта, город богачей. Конечно здесь не такие раскошные\n \
					особняки как на VINEWOOD, но улицы самые красивые.",
				"Далее >>", "Меню");
		}
		if(listitem == 14)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpLawPoints, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Законопослушность",
				"<< Законопослушность >>\n\n \
					У каждого игрока есть индикатор, который показывает как вы относитесь к закону.\n \
					-100 и +100 Минимум и максимум. Узнать можно заглянув в ваш пасспорт \"/showpass [ид]\"\n \
					С плохим отношением к закону вас могут не принять во многии Фракции, но в банду\n \
					попасть легче.\n\n \
					Законопослушность повышается каждый час на 1, однако может резко упасть если\n \
					совершите преступление",
				"Далее >>", "Меню");
		}
		if(listitem == 15)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpHouses, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Дома",
				"<< Дома >>\n\n \
					Вы можете в любой момент купить себе дом, тогда при смерти или входе в игру\n \
					вы будете появляться там. По мимо этого у вас появиться место для парковки машины,\n \
					а значит вы можете купить себе красивое авто.\n \
					Дома поделенны по классам - [Nope] [D] [C] [B] [A]. Класс говорит о цене и красоте\n \
					дома как внутри, так и снаружи.",
				"Далее >>", "Меню");
		}
		if(listitem == 16)
		{
			Dialog_Open(playerid, Dialog:Dlg_HelpHouses2, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Дома часть 2",
				"После покупки дома с вас будут сниматься Кварплата, она зависит от класса дома.\n \
					Важное примечание! Деньги снимаются каждый час даже когда вы оффлайн.\n\n \
					<< Личный транспорт >>\n\n \
					У нас есть несколько Автосалонов, где вы можете приобрести себе машину. Все они\n \
					указаны в \"/GPS\". Транспорт как и дома разделены по классам.\n \
					Чтобы выбрать себе машину, встаньте на пикап в автосалоне. Далее вы\n \
					увидите подсказку по клавишам с правой стороны, а снизу цену и цвет.",
				"Далее >>", "Меню");
		}
	}
	else
	{
		showhelp[playerid] = 0;
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_HelpChat(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Список игроков >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Данный список можно посмотреть нажав клавишу \"TAB\".\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Там вы увидите:\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"\"ID\" игрока(используется в командах)\n");
		strcat(sctring,str);
		format(str,sizeof(str),"\"Ник(РП имя игрока)\"\n");
		strcat(sctring,str);
		format(str,sizeof(str),"\"Уровень(lvl)\" в графе score(Повышается автоматически каждый отыгранный час)\n");
		strcat(sctring,str);
		format(str,sizeof(str),"\"Пинг\" это не слишком важно, поэтому я не буду нагружать вас лишней информацией.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Для просмотра списка полностью, используйте прокрутку с право.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Вы в этой табличке всегда отображаетесь первым, независимо от ID.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpPlayerList,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Список игроков",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpPlayerList(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Транспорт >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Я надеюсь вы умеете ездить, но даже если нет, наши Авто Инструкторы вас научат.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"В Автошколу вам придется идти в любом случае, поскольку езда разрешена только\n");
		strcat(sctring,str);
		format(str,sizeof(str),"с правами. Ну а пока вы можете воспользоваться мотороллером,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Или же общественным транспортом\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Для того чтобы сесть на пассажирское место используйте клавишу \"G\"");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpTransport,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Транспорт",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpTransport(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Общее >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Играя на сервере ваш лвл повышается автоматически.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"После получения определенного уровня открываются новые возможности\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Но уровень персонажа не главное! На нашем сервере можно зарабатывать\n");
		strcat(sctring,str);
		format(str,sizeof(str),"деньги, после покупать дома, машины и т.д Можно вступить в банду и воевать за\n");
		strcat(sctring,str);
		format(str,sizeof(str),"территории, тем самым расширяя бизнес. Или стать членом мафии.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Можно работать полицейским защищая гражданских. И это только малая часть доступного!");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpGeneral,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Общее",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpGeneral(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Транспорт >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Для управления машиной необходимы водительские права, а пилотирование самолета\n");
		strcat(sctring,str);
		format(str,sizeof(str),"лицензия пилота. Транспорту нужен бензин, которым можно заправиться на любой заправке.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"При нарушении Правил дорожного движения(превышение скорости...), вас могут оштрафовать.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"<< Работа >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Многие профессии доступны каждому гражданскому. Устроиться на работу можно в Мэрии.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"К примеру Водитель автобуса, Таксист, Механик.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpTransport2,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Транспорт часть 2",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpTransport2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Оружие и Убийство >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Для ношения оружия необходима лицензия, без нее вас не впустят в магазин.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Но оружие можно достать и другими способами.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"За убийство человека вы будете объявлены в розыск, как опасный преступник,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"а при аресте вы лишитесь крупной суммы денег и сядете в тюрьму!\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Изначально ваши навыки владения оружием будут малы, но со временем вы сможете\n");
		strcat(sctring,str);
		format(str,sizeof(str),"стать элитным стрелком, и относиться к вам будут с уважением!");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpWeapons,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Оружие и Убийство",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpWeapons(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"Role Play - Ролевая игра, игра по ролям.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Я объясню более понятно. Вам предоставлены уже готовые роли, к примеру\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Бандит, Полицейский.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Состоя в банде вы продаете наркотики, оружие. Грабите военные склады и т.п.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Состоя в Полиции вы следите за порядком, и пытаетесь посадить тех же бандитов.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Если вам не нравиться выше написанное, то можете стать к примеру репортером, и\n");
		strcat(sctring,str);
		format(str,sizeof(str),"вести собственную передачу по радио.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpRolePlay,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Role Play",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpRolePlay(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Первые шаги (Первые деньги) >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Вам потребуются деньги, заработать немного денег вы можете на заводах, работая грузчиком.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Добраться на завод вы можете на автобусе \'Внутригородской ЛС\' или на такси,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"первый раз таксист отвезет вас бесплатно, просто сядьте в свободное такси.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Также заметьте, если у вас нет денег, то вы можете ехать на автобусе бесплатно.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Первые шаги",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpFirstSteps(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Первые шаги (Водительские права) >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Как только вы заработаете немного денег, отправляйтесь в автошколу.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Автошкола находиться в Сан Фиерро (2ой город).\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Стоимость сдачи экзамена составляет 500 вирт.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Добраться вы можете на автобусе \'Лос Сантос - Сан Фиерро\'.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps2,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Первые шаги часть 2",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpFirstSteps2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Первые шаги (Постоянная работа) >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"После того как вы заработаете денег и получите права\n");
		strcat(sctring,str);
		format(str,sizeof(str),"вы сможете устроиться на официальную работу.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Устроиться на работу, и ознакомиться со списком профессий, вы можете в мэрии.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Добирайтесь на \'Внутригородском ЛС\'");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpFirstSteps3,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Первые шаги часть 3",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpFirstSteps3(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Часовая зарплата >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Каждый час в 00 игроки получают банковский чек, в котором указаны все доходы и\n");
		strcat(sctring,str);
		format(str,sizeof(str),"расходы.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Доходы: Зарплата с работы.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Расходы: Налог государству(после 5 лвл), Счет за телефон(если вы звонили),\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Кварплата(если вы владелец дома).");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpSalary,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Часовая зарплата",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpSalary(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Зарплата фракции >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"В некоторых фракциях вы получаете Зарплату каждый час от государства.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"В других эта зарплата выдается лидером. Все организации на сервере имеют\n");
		strcat(sctring,str);
		format(str,sizeof(str),"свой заработок. Где то нелегальный бизнес, где то постоянная зарплата.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Банды: Бизнес(Нелегальный), Оружие и Наркотики, Ограбление.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Репортеры: Бизнес(Легальный), Реклама.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Мэрия: От адвоката до Управления казной.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpSalary2,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Часовая зарплата",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpSalary2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Бизнес >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Все клубы, бары, забегаловки являются бизнесами, которые можно арендовать.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Помимо этого еще есть Бензозаправки и Магазины.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Чтобы заработать на бизнесе нужен начальный капитал. Для лицензии,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Аренды помещения, Продуктов.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpBusiness,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Бизнес",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpBusiness(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Местность >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Лос Сантос(1 город) самый опасный город, так как здесь большое количество\n");
		strcat(sctring,str);
		format(str,sizeof(str),"бандитов. Районы банд выделены на карте особыми цветами, но только там\n");
		strcat(sctring,str);
		format(str,sizeof(str),"можно купить оружие подешевле и никто не спросит у вас лицензии\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Сан Фиерро(2 город). Если не хотите каждый день сталкиваться с беззаконием,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"то поселитесь в этом городе.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Лас Вентурас(3 город). Город азарта, город богачей. Конечно здесь не такие раскошные\n");
		strcat(sctring,str);
		format(str,sizeof(str),"особняки как на VINEWOOD, но улицы самые красивые.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpTerrain,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Местность",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpTerrain(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Законопослушность >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"У каждого игрока есть индикатор, который показывает как вы относитесь к закону.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"-100 и +100 Минимум и максимум. Узнать можно заглянув в ваш паспорт \"/showpass [ид]\"\n");
		strcat(sctring,str);
		format(str,sizeof(str),"С плохим отношением к закону вас могут не принять во многие Фракции, но в банду\n");
		strcat(sctring,str);
		format(str,sizeof(str),"попасть легче.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Законопослушность повышается каждый час на 1, однако может резко упасть если\n");
		strcat(sctring,str);
		format(str,sizeof(str),"совершите преступление");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpLawPoints,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Законопослушность",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpLawPoints(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Дома >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Вы можете в любой момент купить себе дом, тогда при смерти или входе в игру\n");
		strcat(sctring,str);
		format(str,sizeof(str),"вы будете появляться там. Помимо этого у вас появится место для парковки машины,\n");
		strcat(sctring,str);
		format(str,sizeof(str),"а значит вы можете купить себе красивое авто.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Дома поделены по классам - [Nope] [D] [C] [B] [A]. Класс говорит о цене и красоте\n");
		strcat(sctring,str);
		format(str,sizeof(str),"дома как внутри, так и снаружи.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpHouses,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Дома",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}


DialogResponse:Dlg_HelpHouses(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"После покупки дома с вас будут сниматься Кварплата, она зависит от класса дома.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Важное примечание! Деньги снимаются каждый час даже когда вы оффлайн.\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"<< Личный транспорт >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"У нас есть несколько Автосалонов, где вы можете приобрести себе машину. Все они\n");
		strcat(sctring,str);
		format(str,sizeof(str),"указаны в \"/GPS\". Транспорт как и дома разделены по классам.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Чтобы выбрать себе машину, встаньте на пикап в автосалоне. Далее вы\n");
		strcat(sctring,str);
		format(str,sizeof(str),"увидите подсказку по клавишам с правой стороны, а снизу цену и цвет.");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpHouses2,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Дома часть 2",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
		showhelp[playerid] = 0;
	}


	return 1;
}


DialogResponse:Dlg_HelpHouses2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new str[128];
		static sctring[2000];

		sctring[0] = EOS;
		format(str,sizeof(str),"<< Общение >>\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Вы можете обращаться с другими игроками через чат в левом верхнем углу.\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Чтобы напечатать сообщение нажмите клавишу \"F6\" или \"T\"(на латинице).\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Так же с помощью чата используются все команды сервера, к примеру \"/mm\".\n\n\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Используйте \"/mm\" для просмотра команд...\n");
		strcat(sctring,str);
		format(str,sizeof(str),"Более подробное описание вы найдете на нашем сайте: Forum.ru");
		strcat(sctring,str);
		Dialog_Open(playerid, Dialog:Dlg_HelpChat,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Общение",sctring,"Далее >>","Меню");
	}
	else
	{
		Dialog_Open(playerid, Dialog:Dlg_HelpMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Помощь","[1] Общение\n[2] Список игроков\n[3] Транспорт\n[4] Общее\n[5] Транспорт часть 2\n[6] Оружие и Убийство\n[7] Role Play\n[8] Первые шаги\n[9] Первые шаги часть 2\n[10] Первые шаги часть 3\n[11] Часовая зарплата\n \
 [12] Зарплата фракции\n[13] Бизнес\n[14] Местность\n[15] Законопослушность\n[16] Дома\n[17] Дом часть 2","Далее >>","Выход");
	}


	return 1;
}
