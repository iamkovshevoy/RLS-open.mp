// dialogs: player_menu
#if defined _RLS_DLG_PLAYER_MENU_INC
	#endinput
#endif
#define _RLS_DLG_PLAYER_MENU_INC

DialogResponse:Dlg_DonateMenu(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext))return  	Dialog_Open(playerid, Dialog:Dlg_DonateMenu, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Samp Role Play: Донат","Введите сумму, которую вы хотите получить:\n- 1000\n- 10000\n- 300000\n- 900000\n-10000000\n- 20000000\n\n- Обратите ВНИМАНИЕ!\n- Других способов пополнение игрового персонажа не существуют!\n- Не ведитесь на мошенников!\n- Подробнее на сайте: Forum.ru", "Ок", "Отмена");
		SendClientMessage(playerid, COLOR_YELLOW,"Информация по платежам");
		SendClientMessage(playerid, COLOR_WHITE," Номер Кошелька Яндекс Деньги : Отсутствует");
		SendClientMessage(playerid, COLOR_WHITE," При отправки денежных средств, необходимо указать свой Логин в игре");
		SendClientMessage(playerid, COLOR_WHITE," Подробнее на сайте: Forum.ru");
		SendClientMessage(playerid, COLOR_YELLOW,"Информация по платежам");
		if(!strcmp(inputtext,"1000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"1000 вирт = 10 руб.");
		}
		else if(!strcmp(inputtext,"10000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"10000 вирт = 50 руб.");
		}
		else if(!strcmp(inputtext,"300000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"300000 вирт = 100 руб.");
		}
		else if(!strcmp(inputtext,"900000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"900 000 вирт = 100 руб.");
		}
		else if(!strcmp(inputtext,"3000000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"3000000 вирт = 100 руб.");
			SendClientMessage(playerid, COLOR_NEWS," + SILVER VIP");
		}
		else if(!strcmp(inputtext,"10000000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"10000000 вирт = 100 руб.");
			SendClientMessage(playerid, COLOR_NEWS," + GOLD VIP");
		}
		else if(!strcmp(inputtext,"20000000",true))
		{
			SendClientMessage(playerid, COLOR_WHITE,"20000000 вирт = 150 руб.");
			SendClientMessage(playerid, COLOR_NEWS," + GOLD VIP");
		}
	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_PersonalMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0: Dialog_Open(playerid, Dialog:Dlg_ServerCommands, DIALOG_STYLE:DIALOG_STYLE_LIST, "Команды сервера", "[0] Поиск команд\n[1] Обычные\n[2] Чат\n[3] Телефон\n[4] Мои команды\n[5] Главным\n[6] Квартира\n[7] Бизнес\n[8] Автомобиль\n[9] Автомастерские", "Выбрать", "<< Назад");
			case 1: ShowStats(playerid,playerid);
			case 2: Dialog_Open(playerid, Dialog:Dlg_AdminReport,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Жалоба администрации","Вы собираетесь отправить жалобу администрации сервера.\nЖалобу сформулируйте чётко и ясно!","Ок","<< Назад");
			case 3:
			{
				static rulesdialog[1300];

				format(rulesdialog,sizeof(rulesdialog), "%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s%s",
					RulesMSG[0],RulesMSG[1],RulesMSG[2],RulesMSG[3],RulesMSG[4],RulesMSG[5],RulesMSG[6],RulesMSG[7],RulesMSG[8],RulesMSG[9],RulesMSG[10],RulesMSG[11],RulesMSG[12],RulesMSG[13],RulesMSG[14],RulesMSG[15],RulesMSG[16],RulesMSG[17],RulesMSG[18],RulesMSG[19],RulesMSG[20],RulesMSG[21]);
				Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Правила сервера Samp Role Play", rulesdialog, "Ок", "");
				return 1;
			}

			case 4: Dialog_Open(playerid, Dialog:Dlg_SettingsMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Настройки", "[0] Отключить чат семьи\n[1] Включить чат семьи\n[2] Сменить пол\n[3] Очистить чат\n[4] Подать заявку на смену ника", "Выбрать", "<< Назад");
			case 5: Dialog_Open(playerid, Dialog:Dlg_MoneyDump,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Слив денег","Если к Вам попали ворованные/читерские деньги\nотправьте их администрации сервера.\nИначе Вы будете забанены как соучастник","Слив","<< Назад");
			case 6:
			{
				if(PlayerInfo[playerid][pIpCheck]== 0) return Dialog_Open(playerid, Dialog:Dlg_SecurityKey,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Ключ безопасности","У Вас не установлен ключ безопасности!\nВведите  ключ безопасности состоящий из 5 - 16 символом","Ок","<< Назад");
				Dialog_Open(
					playerid,
					Dialog:Dlg_SecurityMenu,
					DIALOG_STYLE:DIALOG_STYLE_LIST,
					"Безопасность",
					"[0] Сменить пароль\n[1] INFO\n[2] Вкл./Откл. проверку по IP\n[3] Установить ключ безопасности\n[4] Последний вход\n[5] INFO",
					"Выбрать",
					"<< Назад"
				);
				return 1;
			}

			case 7: Dialog_Open(playerid, Dialog:Dlg_GameAccess,DIALOG_STYLE:DIALOG_STYLE_LIST,"Доступ к игре","[0] Подать заявку на снятие Warna\n[1] Подать заявку на снятие Бана","Ок","<< Назад");
			case 8: Dialog_Open(playerid, Dialog:Dlg_DonateMenu, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Samp Role Play: Донат","Введите сумму, которую вы хотите получить:\n- 1000\n- 10000\n- 300000\n- 900000\n-10000000\n- 20000000\n\n- Обратите ВНИМАНИЕ!\n- Других способов пополнение игрового персонажа не существуют!\n- Не ведитесь на мошенников!\n- Подробнее на форуме: ", "Ок", "Отмена");
		}
	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_SettingsMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				gFam[playerid] = 1; SendClientMessage(playerid, 0x6495EDFF, "Просмотр семейного чата отключён!");
			}

			case 1:
			{
				gFam[playerid] = 0;	SendClientMessage(playerid, 0x6495EDFF, "Просмотр семейного чата включён!"); }

			case 2:
			{
				Dialog_Open(playerid, Dialog:Dlg_GenderMenu,DIALOG_STYLE:DIALOG_STYLE_LIST,"Меню выбора пола","[0] Мужской\n[1] Женский","Выбрать","<< Назад"); }

			case 3:
			{
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
				SendClientMessage(playerid, COLOR_GREY, " ");
			}

			case 4: Dialog_Open(playerid, Dialog:Dlg_NickChangeRequest,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача заявки на смену ника","Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника!","Сменить","<< Назад");
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_MessagePick(playerid, response, listitem, inputtext[])
{
	new string[512];


	if(response)//Если нажал на Левую кнопку
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Без происшествий!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Без происшествий!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 1:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Нужна помощь!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Нужна помощь!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 2:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Замечен нарушитель!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Замечен нарушитель!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 3:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Подтверждаю!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Подтверждаю!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 4:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Накаленная обстановка, вооруженное нападение", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Накаленная обстановка, вооруженное нападение", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 5:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Проникновение!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Проникновение!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}

			case 6:
			{
				if(PlayerInfo[playerid][pMember] == 19)
				{
					format(string, sizeof(string), "[R] %s: Доложите обстановку!", PlayerInfo[playerid][pName]);
					SendRadioMessage(19, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
				else
				{
					format(string, sizeof(string), "[R] %s: Доложите обстановку!", PlayerInfo[playerid][pName]);
					SendRadioMessage(3, 0x6495EDFF, string);
					format(string, sizeof(string), "%s передал сообщение по рации", PlayerInfo[playerid][pName]);
					ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
					return 1;
				}
			}
		}
	}
	else
	{
		return 1;
	}

	return 1;
}


DialogResponse:Dlg_GenderMenu(playerid, response, listitem, inputtext[])
{
	if(response)//Если нажал на Левую кнопку
	{
		switch(listitem)
		{
			case 0:
			{
				PlayerInfo[playerid][pSex]=1;
				SendClientMessage(playerid, COLOR_WHITE, "Вы сменили свой пол на Мужской");
				return 1;
			}

			case 1:
			{
				PlayerInfo[playerid][pSex]=2;
				SendClientMessage(playerid, COLOR_WHITE, "Вы сменили свой пол на Женский");
				return 1;
			}
		}
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}


	return 1;
}
