// dialogs: commands_list
#if defined _RLS_DLG_COMMANDS_LIST_INC
	#endinput
#endif
#define _RLS_DLG_COMMANDS_LIST_INC

// Shared handler for information-only dialogs (nothing to do on any button)
DialogResponse:Dlg_InfoOnly(playerid, response, listitem, inputtext[])
{
	return 1;
}


DialogResponse:Dlg_AdminHelp(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				SendClientMessage(playerid,0x6495EDFF,"<1> /a /mute /mutelist /kick /aad /pm /cnn ");
				SendClientMessage(playerid,0x6495EDFF,"<1> /alogin - войти в админ панель /hp /geton - последний вход");
			}

			case 1:
			{
				if(PlayerInfo[playerid][pAdmin] >= 2)
				{
					SendClientMessage(playerid,0x6495EDFF,"<2> /getstats /gm /re /goto /skin - сменить скин /alock /clearad");
					SendClientMessage(playerid,0x6495EDFF,"<2> /prison /unprison /adminkey - пароль к админ панели /warn /alock");
				}
			}

			case 2:
			{
				if(PlayerInfo[playerid][pAdmin] >= 3)
				{
					SendClientMessage(playerid,0x6495EDFF,"<3> /skick /banip /gethere /tp /ban /offban");
					SendClientMessage(playerid,0x6495EDFF,"<3> /cnnn /forceskin /sban");
					SendClientMessage(playerid,0x6495EDFF,"<3> /uval /ram  /warehouse - проверить склады");
				}
			}

			case 3:
			{
				if(PlayerInfo[playerid][pAdmin] >= 4)
				{
					SendClientMessage(playerid,0x6495EDFF,"<4> /unbanip /spcar - отправить машину на респ /agetip /agetipreg /makeleader");
					SendClientMessage(playerid,0x6495EDFF,"<4> /getleader - посмотреть лидера фракции оффлайн /pgetip [ip] /spveh");
				}
			}

			case 4:
			{
				if(PlayerInfo[playerid][pAdmin] >= 5)// у уровень
				{
					SendClientMessage(playerid,0x6495EDFF,"<5> /givegun /unbanip /spcar - отправить машину на респ");
					SendClientMessage(playerid,0x6495EDFF,"<5> /sethp /veh /delveh - удалить машину ");
					SendClientMessage(playerid,0x6495EDFF,"<5> /unban /arace /paint /mrace /offleader");
				}
			}

			case 5:
			{
				if(PlayerInfo[playerid][pAdmin] >= 6)
				{
					SendClientMessage(playerid,COLOR_REDD,"<5> /gmx  /del - удалить аккаунт /gzcolor /carfillall - заправить все машины");
					SendClientMessage(playerid,0x6495EDFF,"<5> /sban /setskin /setstat /clearchat /balance - банки фракций");
					SendClientMessage(playerid,0x6495EDFF,"<5> /reloadbans - перезагруз. бан лист /logi - вкл/выкл логи /vipmans /warnmans");
					SendClientMessage(playerid,0x6495EDFF,"<5> /saveall - сохранить всё /givemoney /money /offmoney /offadmin /offip /offallip");
					SendClientMessage(
						playerid,
						COLOR_REDD,
						"<Дома> /setcena - цена дома /setklass - класс /setschet - счет дома /sethousemats /setpos /setposcar"
					);
					SendClientMessage(playerid,COLOR_REDD,"<Дома> /edit - меню /getschet /showc /showy /showx /house");
					SendClientMessage(playerid,0x6495EDFF,"<Маты> /setmats - склады");
					SendClientMessage(playerid,0x6495EDFF,"<Бизы> /setbizcena  /setbizbar /setbizprod /setsbizprod /biz /sbiz /asellbiz /asellsbiz");
					SendClientMessage(playerid,0x6495EDFF,"<Мастерские> /setpic  /mast /setmesto /aselltune");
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

enum E_CMD_LINE
{
	clPage,
	clColor,
	clText[96]
}

static const g_cmd_lines[][E_CMD_LINE] =
{
	{1, COLOR_YELLOW2, "<> /time  /id /gps /viphelp /setrpr /getrpr /play /donate"},
	{1, COLOR_YELLOW2, "<Свадьба> /divorce /propose /witness"},
	{1, COLOR_YELLOW2, "<> /drink /pdd /sellgrib /kiss /atm "},
	{1, COLOR_YELLOW2, "<> /eat /licenses /showlicenses"},
	{1, COLOR_YELLOW2, "<> /eject /buygun /buy /pay /directory /mydebts /repaydebt"},
	{1, COLOR_YELLOW2, "<> /dice /showpass /radio /mystyle /surr - Сдаться копам"},
	{2, COLOR_YELLOW2, "<> (/o)oc - Глобальный чат"},
	{2, COLOR_YELLOW2, "<> (/ad)vertise - Объявление"},
	{2, COLOR_YELLOW2, "<> (/gov)ernment - Государственные новости"},
	{2, COLOR_YELLOW2, "<> (/f)amily - Чат организации"},
	{2, COLOR_YELLOW2, "<> (/s)hout - Крик"},
	{2, COLOR_YELLOW2, "<> (/m)egaphone - Мегафон на служебном транспорте"},
	{2, COLOR_YELLOW2, "<> (/r)adio - Чат государственных организаций (Полиция/ФБР и т.д)"},
	{2, COLOR_YELLOW2, "<> (/d)epartments - Общий чат государственных организаций"},
	{2, COLOR_YELLOW2, "<> (/me) - Действие (Пример: Имя_Фамилия пожал руку)"},
	{3, COLOR_YELLOW2, "<> /call - Позвонить (Номер телефона можно узнать через /number)"},
	{3, COLOR_YELLOW2, "<> /sms - Отправить СМС сообщение"},
	{3, COLOR_YELLOW2, "<> (/p)ickup - Ответить на звонок"},
	{3, COLOR_YELLOW2, "<> (/h)angup - Завершить телефонный разговор"},
	{3, COLOR_YELLOW2, "<> /*100# - Проверить баланс"},
	{3, COLOR_YELLOW2, "<> /number /togphone"},
	{6, COLOR_YELLOW2, "<> /hmenu - Главное меню(Настройки дома)"},
	{6, COLOR_YELLOW2, "<> /home - Поставить метку у дома (GPS)"},
	{6, COLOR_YELLOW2, "<> /changehouse - Продать дом игроку"},
	{6, COLOR_YELLOW2, "<> /healme - Использовать аптечку"},
	{6, COLOR_YELLOW2, "<> /exit или кнопка Alt - выйти из дома"},
	{8, COLOR_YELLOW2, "<> /carpass - посмотреть документы на машину"},
	{8, COLOR_YELLOW2, "<> /showcarpass - показать документы на машину"},
	{8, COLOR_YELLOW2, "<> /sellcar - продать машину"},
	{8, COLOR_YELLOW2, "<> /fixcar - обновить машину"},
	{8, COLOR_YELLOW2, "<> /fill - заправить машину"},
	{8, COLOR_YELLOW2, "<> /changecar - продать машину игроку"},
	{8, COLOR_YELLOW2, "<> /fillcar - заправить машину с канистры"},
	{8, COLOR_YELLOW2, "<> /get fuel - купить канистру"},
	{71, COLOR_YELLOW2, "<> /buybiz - Купить бизнес"},
	{71, COLOR_YELLOW2, "<> /sellbiz - Продать бизнес"},
	{71, COLOR_YELLOW2, "<> /bizlock - Закрыть/Открыть бизнес"},
	{71, COLOR_YELLOW2, "<> /bizstats - Статистика бизнеса"},
	{71, COLOR_YELLOW2, "<> /bizfee - Установить цену бензин"},
	{71, COLOR_YELLOW2, "<> /bizwithdraw - Снять деньги с бизнеса"},
	{71, COLOR_YELLOW2, "<> /bizmafia - Установить крышу"},
	{72, COLOR_YELLOW2, "<> /sellbiz - Продать бизнес"},
	{72, COLOR_YELLOW2, "<> /bizlock - Закрыть/Открыть бизнес"},
	{72, COLOR_YELLOW2, "<> /bizstats - Статистика бизнеса"},
	{72, COLOR_YELLOW2, "<> /bizfee - Установить цену за вход"},
	{72, COLOR_YELLOW2, "<> /bizwithdraw - Снять деньги с бизнеса"},
	{72, COLOR_YELLOW2, "<> /getbizstats - Узнать статистику другого бизнеса"},
	{72, COLOR_YELLOW2, "<> /cena - Установить цену за товар"},
	{9, COLOR_GREY, "Вы не имеете мастерскую!"},
	{9, COLOR_YELLOW2, "<> /selltune - продать автомастерскую"},
	{9, COLOR_YELLOW2, "<> /tinfo - информация"},
	{9, COLOR_YELLOW2, "<> /tpanel - панель управления"},
	{9, COLOR_YELLOW2, "<> /gettunestats - информация о мастерской"}
};

enum E_CMD_JOB
{
	cjJob,
	cjText[80]
}

static const g_cmd_jobs[][E_CMD_JOB] =
{
	{1, "<> Работа: /route"},
	{2, "<> Работа: /repair /refill /gcontract /repairdvig /tupdate /endtune /next"},
	{3, "<> Работа: /sellhotdog /hotdog "},
	{4, "<> Работа: /fare"},
	{5, "<> Работа: /load /sellprodz /loadbenz /sellbenz"},
	{6, "<> Работа: /fgstyle"},
	{7, "<> Работа: /loadz /sloading /houselist /findhouse /unload"},
	{30, "<> Работа: /gpayday /gcontracts"},
	{8, "<> Работа: /bankup"},
	{20, "<> Работа: /mduty"}
};

// Prints one page of the command list
stock CmdPage_Show(playerid, page)
{
	for(new i = 0; i < sizeof g_cmd_lines; i++)
	{
		if(g_cmd_lines[i][clPage] == page)
		{
			SendClientMessage(playerid, g_cmd_lines[i][clColor], "%s", g_cmd_lines[i][clText]);
		}
	}
}

// "Job and faction" page: the line of the player's job, then the lines of his faction
stock Cmds_Faction(playerid)
{
	for(new i = 0; i < sizeof g_cmd_jobs; i++)
	{
		if(g_cmd_jobs[i][cjJob] == PlayerInfo[playerid][pJob])
		{
			SendClientMessage(playerid, COLOR_YELLOW2, "%s", g_cmd_jobs[i][cjText]);

			break;
		}
	}

	if(IsACop(playerid))
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> (/r)adio (/d)epartments (/m)egaphone (/su)spect /healme /arrest  /wanted /cuff  /tazer");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /frisk /take (/gov)ernment  /ram /warehouse /ticket /tah-затащить игрока в тачку /givecopkeys");
	}
	else if(IsAArm(playerid))
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> (/r)adio (/d)epartments (/m)egaphone /cuff  /tazer ");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> (/gov)ernment  /warehouse /camera /showudost /members /getgun");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Маты: /carmat /carm ");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Клавиша 'V' - быстрый ответ ");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /cameraoff /camera /givebil /showbil ");
		return 1;
	}
	else if(PlayerInfo[playerid][pMember] == 23)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /f /portable /hmask /takecontract /mystats");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Руководство: /hinvite /unhinvite");
	}
	else if(PlayerInfo[playerid][pMember] == 24)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /f");
	}
	else if(PlayerInfo[playerid][pMember] == 2)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /demote  /tazerall /bizlock");
	}
	else if(PlayerInfo[playerid][pMember] == 19)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /cameraoff /camera /givebil /showbil");
	}
	else if(PlayerInfo[playerid][pMember] == 4 || PlayerInfo[playerid][pLeader] == 4  || PlayerInfo[playerid][pMember] == 22 || PlayerInfo[playerid][pLeader] == 22)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "МЧС: (/r)adio (/d)epartments /heal /gov /lomka /narkozav /sethpprice /mopen");
	}
	else if(PlayerInfo[playerid][pMember] == 8 || PlayerInfo[playerid][pLeader] == 8)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "Крупье: /f /dice");
	}
	else if(IsAMafia(playerid))
	{
		SendClientMessage(
			playerid,
			COLOR_YELLOW2,
			"(/f)amily  /tie /takephone /untie /getweapon /bizlist /bizwar /mafiabalance /mafiawithdraw /mafiabankput  "
		);
		SendClientMessage(playerid, COLOR_YELLOW2, "/warehouse /gag /ungag /setdebt ID /debtors");
	}
	else if(PlayerInfo[playerid][pMember] == 7 || PlayerInfo[playerid][pLeader] == 7)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "Мэрия: /r  /free /kazna /kaznawithdraw");
	}
	else if(PlayerInfo[playerid][pMember] == 9 || PlayerInfo[playerid][pLeader] == 9)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "SF NEWS: /news  /live (/f)amily /newsbank /newswithdraw \n /yes [id] /off /adgo [id] /editad [id]");
	}
	else if(PlayerInfo[playerid][pMember] == 20 || PlayerInfo[playerid][pLeader] == 20)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "LV NEWS: /news /live (/f)amily /newsbank /newswithdraw \n /yes [id] /off /adgo [id] /editad [id]");
	}
	else if(PlayerInfo[playerid][pMember] == 16 || PlayerInfo[playerid][pLeader] == 16)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "LS NEWS: /news /live (/f)amily /newsbank /newswithdraw \n /yes [id] /off /adgo [id] /editad [id]");
	}
	else if(PlayerInfo[playerid][pMember] == 11 || PlayerInfo[playerid][pLeader] == 11)
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "Инструкторы: (/f)amily Клик меню - выдать лицензии /take /duty");
	}
	else if(IsAGang(playerid))
	{
		SendClientMessage(playerid, COLOR_YELLOW2, "<> (/f)amily  /materialsget /selldrugs /sellzone /mask /gunlist /capture ");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> /materialsput /unloading /getmaterials /putmaterials /usekey /keys");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Замы: /uninvite");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Банк банды: /gbank /gbankput /gbankwithdraw");
		SendClientMessage(playerid, COLOR_YELLOW2, "<> Гетто: /sellgun /robhouse /gbankwithdraw");
	}

	return 1;
}

// "Leader" page
stock Cmds_Leader(playerid)
{
	if(PlayerInfo[playerid][pLeader] == 19)
	{
		SendClientMessage(playerid, COLOR_YELLOW2,"<> /invite /uninvite /giverank ");
	}
	if(PlayerInfo[playerid][pLeader] == 1)
	{
		SendClientMessage(playerid, COLOR_YELLOW2,"Шериф: /iinvite - перевод из армии");
	}
	if(PlayerInfo[playerid][pLeader] >= 1)
	{
		SendClientMessage(playerid, COLOR_YELLOW2,"<> /invite /uninvite /giverank ");
	}
	else
	{
		SendClientMessage(playerid, COLOR_GREY, "Вам еще рано сюда!");
	}
}


DialogResponse:Dlg_ServerCommands(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0: Dialog_Open(playerid, Dialog:Dlg_CommandSearch,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Поиск команд","Введите интересующую Вас команду, и получите её описание","Ок","Отмена");
			case 1, 2, 3, 6, 8: CmdPage_Show(playerid, listitem);
			case 4: Cmds_Faction(playerid);
			case 5: Cmds_Leader(playerid);
			case 7:
			{
				if(PlayerInfo[playerid][pBusinessKey] == NO_BUSINESS) return SendClientMessage(playerid, COLOR_GREY, "Вы не бизнесмен!");
				CmdPage_Show(playerid, PlayerInfo[playerid][pBusinessKey] >= 100 ? 71 : 72);
			}

			case 9:
			{
				if(PlayerInfo[playerid][pWorkshopKey] == NO_WORKSHOP) return SendClientMessage(playerid, COLOR_GREY, "Вы не имеете мастерскую!");
				CmdPage_Show(playerid, 9);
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

enum E_CMD_HELP
{
	chName[16],
	chText[96]
}

static const g_cmd_help[][E_CMD_HELP] =
{
	{"/time", "<> /time  - узнать время"},
	{"/gps", "<> /gps  - навигатор"},
	{"/viphelp", "<> /viphelp  - помощь по Vip функциям"},
	{"/drink", "<> /drink  - выпить"},
	{"/directory", "<> /directory  - справочник"},
	{"/eject", "<> /eject  - выбросить из машины"},
	{"/dice", "<> /dice  - бросить кости"},
	{"/clist", "<> /clist - цвета"},
	{"/usedrugs", "<> /usedrugs - употребить нарко"},
	{"/showpass", "<> /showpass - показать паспорт"},
	{"/hi", "<> /hi - пожать руку"},
	{"/id", "<> /id - узнать id игрока"},
	{"/o", "<> (/o)oc - Глобальный чат"},
	{"/ad", "<> (/ad)vertise - Объявление"},
	{"/gov", "<> (/gov)ernment - Государственные новости"},
	{"/f", "<> (/f)amily - Чат организации"},
	{"/s", "<> (/s)hout - Крик"},
	{"/m", "<> (/m)egaphone - Мегафон на служебном транспорте"},
	{"/r", "<> (/r)adio - Чат государственных организаций (Полиция/ФБР и т.д)"},
	{"/d", "<> (/d)epartments - Общий чат государственных организаций"},
	{"/me", "<> (/me) - Действие (Пример: Имя_Фамилия пожал руку)"},
	{"/call", "<> /call - Позвонить (Номер телефона можно узнать через /number)"},
	{"/sms", "<> /sms - Отправить СМС сообщение"},
	{"/number", "<> /number - узнать номер игрока"},
	{"/h", "<> (/h)angup - Завершить телефонный разговор"},
	{"/p", "<> (/p)ickup - Ответить на звонок"},
	{"/togphone", "<> togphone - выкл. телефон"},
	{"/hmenu", "<> /hmenu - Главное меню(Настройки дома)"},
	{"/home", "<> /home - Поставить метку у дома (GPS)"},
	{"/spawnchange", "<> /spawnchange - Сменить респавн(Возрождение) ДОМ <==> База организации"},
	{"/healme", "<> /healme - Использовать аптечку"},
	{"/buybiz", "<> /buybiz - Купить бизнес"},
	{"/bizstats", "<> /bizstats - Статистика бизнеса"},
	{"/bizwithdraw ", "<> /bizwithdraw - Снять деньги с бизнеса"},
	{"/bizfee", "<> /bizfee - Установить цену за товар"},
	{"/sellbiz", "<> /sellbiz - Продать бизнес"},
	{"/changehouse", "<> /changehouse - Продать дом другому человеку или же совершить обмен."},
	{"/invite", "<> /invite - Пригласить человека во фракцию"},
	{"/hinvite", "<> /hinvite - Принять игрока в Агентство"},
	{"/unhinvite", "<> /unhinvite - Уволить игрока из Агентства"},
	{"/contract", "<> /contract - Заказать игрока"},
	{"/newcontract", "<> /newcontract - Заказать игрока через меню"},
	{"/uninvite", "<> /uninvite - Выгнать человека из фракции"},
	{"/giverank", "<> /giverank - Повысить/Понизить игрока в ранге"},
	{"/tie", "<> /tie - Связать заложника. Доступно только мафиям"},
	{"/untie", "<> /untie - Развязать заложника. Доступно только мафиям"},
	{"/heal", "<> /heal - Вылечить человека в карете скорой помощи. Доступно только медикам"},
	{"/getweapon", "<> /getweapon - Взять оружие со склада мафии"},
	{"/mafiabalance", "<> /mafiabalance - Проверить счёт мафии в банке"},
	{"/mafiawithdraw", "<> /mafiawithdraw - Снять деньги со счёта мафии"},
	{"/mafiabankput", "<> /mafiabankput - Положить деньги на счёт мафии"},
	{"/ram", "<> /ram - Выбить дверь. Только законники"},
	{"/cuff", "<> /cuff - Надеть наручники. Только законники"},
	{"/uncuff", "<> /uncuff - Снять наручники. Только законники"},
	{"/givecopkeys", "<> /givecopkeys - Выдать ключи от полицейского участка"},
	{"/arrest", "<> /arrest - Посадить преступника в камеру. Необходимо находиться в здании тюрьмы"},
	{"/warehouse", "<> /warehouse - Проверить склад организации"},
	{"/take", "<> /take - Отобрать у человека запрещённые предметы. Только законники"},
	{"/frisk", "<> /frisk - Обыскать человека на запрещённые предметы. Только законники"},
	{"/su", "<> /(su)spect - Добавить человека в список разыскиваемых. Только законники"},
	{"/suspect", "<> /(su)spect - Добавить человека в список разыскиваемых. Только законники"},
	{"/tazer", "<> /tazer - Оглушить человека. Только законники"},
	{"/wanted", "<> /wanted - Посмотреть список разыскиваемых. Только законники"},
	{"/demote", "<> /demote - Повысить/Понизить законника. Только для ФБР"},
	{"/gbank", "<> /gbank - Проверить счёт мафии в банке"},
	{"/gbankput", "<> /gbankput - Положить деньги на счёт банды"},
	{"/gbankwithdraw", "<> /gbankwithdraw - Снять деньги со счёта банды"},
	{"/mask", "<> /mask - Одеть маску. Только для бандитов"},
	{"/getbizstats", "<> /getbizstats - Проверить бизнес"},
	{"/bizwar", "<> /bizwar - Назначить стрелу"},
	{"/fare", "<> /fare - Начать работу таксистом"},
	{"/gcontract", "<> /gcontract - Заключить контракт с заправкой. Механики"},
	{"/sellgrib", "<> /sellgrib - Продать грибы"},
	{"/clear", "<> /clear - Снять розыск. Только для законников"},
	{"/refill", "<> /refill - Заправить автомобиль топливом. Для механиков"},
	{"/load", "<> /load - Загрузить продукты. Для развозчиков"},
	{"/repair", "<> /repair - Подчинить повреждённый автомобиль. Для механиков"},
	{"/route", "<> /route - Начать работу водителя автобуса"},
	{"/fixcar", "<> /fixcar - Отбуксировать домашний автомобиль к дому"},
	{"/sellprodz", "<> /sellprodz -  Выгрузить продукты. Для развозчиков"},
	{"/newsbank", "<> /newsbank -  Баланс денежных средств в News"}
};

DialogResponse:Dlg_CommandSearch(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		for(new i = 0; i < sizeof g_cmd_help; i++)
		{
			if(!strcmp(inputtext, g_cmd_help[i][chName], true))
			{
				SendClientMessage(playerid, COLOR_YELLOW2, "%s", g_cmd_help[i][chText]);

				break;
			}
		}

		return 1;
	}
	else
	{
		return 1;
	}

}
