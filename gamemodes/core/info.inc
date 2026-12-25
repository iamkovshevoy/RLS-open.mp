// core: info
#if defined _RLS_CORE_INFO_INC
	#endinput
#endif
#define _RLS_CORE_INFO_INC

stock PrintSBizInfo(playerid,targetid)
{
	if(IsPlayerConnected(playerid))
	{
		new elektrich = SBizzInfo[targetid][sbBuyPrice] / 1000;
		new mafiatext[20];

		if(SBizzInfo[targetid][sbMafia] == 6) { mafiatext = "Yakuza"; }

		else if(SBizzInfo[targetid][sbMafia] == 14) { mafiatext = "RM"; }

		else if(SBizzInfo[targetid][sbMafia] == 5) { mafiatext = "LCN"; }

		else if(SBizzInfo[targetid][sbMafia] == 0) { mafiatext = "Нет"; }
		new text1[20],text2[20];

		if(SBizzInfo[targetid][sbLocked]) { text1 = "Закрыт"; } else { text1 = "Открыт"; }
		if(PlayerInfo[playerid][pBusinessLicense]) { text2 = "Есть"; } else { text2 = "Отсутствует"; }
		new bizinfo[250];

		format(bizinfo,sizeof(bizinfo),"Бизнес: %s\nНа счету бизнеса: %i вирт\tВ этом часу заработано: %i вирт\nЦена бензина: %i вирт\nПлата за электричество: %i вирт\nЛицензия на бизнес: %s\nКрыша: %s\n\nСостояние открытия: %s\nПродукты: %i / 50000",
			SBizzInfo[targetid][sbMessage],SBizzInfo[targetid][sbTill],SBizzInfo[targetid][sbTill2],SBizzInfo[targetid][sbProductPrice],elektrich,text2,mafiatext,text1,SBizzInfo[targetid][sbProducts]);
		Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Состояние бизнеса",bizinfo,"Ок","");
	}
}


stock PrintBizInfo(playerid,targetid)
{
	if(IsPlayerConnected(playerid))
	{
		for(new h = 0; h < sizeof(BizzInfo); h++)
		{
			new mafiatext[20];

			if(BizzInfo[targetid][bMafia] == 6) { mafiatext = "Yakuza"; }

			else if(BizzInfo[targetid][bMafia] == 14) { mafiatext = "RM"; }

			else if(BizzInfo[targetid][bMafia] == 5) { mafiatext = "LCN"; }

			else if(BizzInfo[targetid][bMafia] == 0) { mafiatext = "Нет"; }
			new elektrich = BizzInfo[targetid][bBuyPrice] / 1000;
			new text1[20],text2[20];

			if(BizzInfo[targetid][bLocked]) { text1 = "Закрыт"; } else { text1 = "Открыт"; }
			if(PlayerInfo[playerid][pBusinessLicense]) { text2 = "Есть"; } else { text2 = "Отсутствует"; }
			new bizinfo[250];

			format(bizinfo,sizeof(bizinfo),"Бизнес: %s\nНа счету бизнеса: %i вирт\tВ этом часу заработано: %i вирт\nЦена входа: %i вирт\nПлата за электричество: %i вирт\nЛицензия на бизнес: %s\nЦена за товар: %i\nКрыша: %s \n\nСостояние открытия: %s\nПродукты: %i / 100000",
				BizzInfo[targetid][bMessage],BizzInfo[targetid][bTill],BizzInfo[targetid][bTill2],BizzInfo[targetid][bEntranceCost],elektrich,text2,BizzInfo[targetid][bPrice],mafiatext,text1,BizzInfo[targetid][bProducts]);
			Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Состояние бизнеса",bizinfo,"Ок","");
		}
	}
}


stock PrintAvtoInfo(playerid,targetid)
{
	if(IsPlayerConnected(playerid))
	{
		for(new h = 0; h < sizeof(AvtoInfo); h++)
		{
			new text1[20];

			if(AvtoInfo[targetid][abLocked]) { text1 = "Закрыта"; } else { text1 = "Открыта"; }
			new bizinfo[250];

			format(bizinfo,sizeof(bizinfo),"Автомастерская: %s\nНа счету: %i вирт\nПлата за аренду помещения [в час]: 500 вирт\n\nСостояние открытия: %s\nНа счету аренды: %i вирт\n\n{FA7A1E}Зар. плата рабочим: %i вирт\nРабочих: %i человек(а)\nПосетителей: %i человек(а)",
				AvtoInfo[targetid][abMessage],AvtoInfo[targetid][abTill],text1,AvtoInfo[targetid][abRent],AvtoInfo[targetid][abSalary],AvtoInfo[targetid][abWorkers],AvtoInfo[targetid][abVisits]);
			Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Состояние автомастерской",bizinfo,"Ок","");
		}
	}
}

// Names for the /stats dialog (audit stats): faction by number (index 0 = none), ranks and jobs by table
enum E_STATS_RANK
{
	srMember,
	srRank,
	srName[24]
}

static const g_stats_faction[][24] =
{
	"Неизвестно",
	"LSPD",
	"ФБР",
	"Авианосец",
	"МЧС Сан Фиерро",
	"ЛКН",
	"Yakuza",
	"Мэрия",
	"Casino Rich",
	"SF NEWS",
	"SFPD",
	"Инструкторы",
	"The Ballas",
	"Vagos Gang",
	"Русская Мафия",
	"Grove Street",
	"LS NEWS",
	"The Aztecas",
	"The Rifa",
	"Зона 51",
	"LV NEWS",
	"LVPD",
	"МЧС Лос Сантос",
	"Хитман",
	"Street Racers"
};

static const g_stats_ranks[][E_STATS_RANK] =
{
	{0, 0, "Нет"},
	{5, 10, "Дон"},
	{5, 9, "Консильери"},
	{5, 8, "Младший Босс"},
	{5, 7, "Капо"},
	{5, 6, "Сотто-Капо"},
	{5, 5, "Боец"},
	{5, 4, "Солдато"},
	{5, 3, "Сомбаттенте"},
	{5, 2, "Ассосиато"},
	{5, 1, "Новицио"},
	{23, 12, "Директора"},
	{23, 11, "Зам. директора"},
	{23, 10, "Профессионал"},
	{23, 9, "Тестер"},
	{23, 8, "Серийный убийца"},
	{23, 7, "Убийца-одиночка"},
	{23, 6, "Тихий убийца"},
	{23, 5, "Спец. агент"},
	{23, 4, "Агент"},
	{23, 3, "Киллер"},
	{23, 2, "Мясник"},
	{23, 1, "Ученик"},
	{24, 10, "Король улиц"},
	{24, 9, "Король дрифта"},
	{24, 8, "Король драга"},
	{24, 7, "Тренер"},
	{24, 6, "Профессионал"},
	{24, 5, "Опытный Стритрейсер"},
	{24, 4, "Стритрейсер"},
	{24, 3, "Водила"},
	{24, 2, "Новичок"},
	{24, 1, "Изгой"},
	{11, 8, "Управляющий"},
	{11, 7, "Директор"},
	{11, 6, "Старший менеджер"},
	{11, 5, "Мл. менеджер"},
	{11, 4, "Координатор"},
	{11, 3, "Инструктор"},
	{11, 2, "Экзаменатор"},
	{11, 1, "Стажёр"},
	{12, 10, "Биг Вилли"},
	{12, 9, "Райч Нига"},
	{12, 8, "Фолкс"},
	{12, 7, "Федерал Блок"},
	{12, 6, "Гангстер"},
	{12, 5, "Ап Бро"},
	{12, 4, "Гун бро"},
	{12, 3, "Крэкер"},
	{12, 2, "Младший Нига"},
	{12, 1, "Блайд"},
	{17, 10, "Падре"},
	{17, 9, "Нестро"},
	{17, 8, "Тесосеро"},
	{17, 7, "Инвасор"},
	{17, 6, "Сабио"},
	{17, 5, "Мирандо"},
	{17, 4, "Лас Геррас"},
	{17, 3, "Геттор"},
	{17, 2, "Тирадор"},
	{17, 1, "Перро"},
	{18, 10, "Падре"},
	{18, 9, "Аджунто"},
	{18, 8, "Ауторидад"},
	{18, 7, "Бандидо"},
	{18, 6, "Эрмано"},
	{18, 5, "Джуниор"},
	{18, 4, "Мачо"},
	{18, 3, "Амиго"},
	{18, 2, "Ладрон"},
	{18, 1, "Новато"},
	{13, 11, "Падре"},
	{13, 10, "Падрино"},
	{13, 9, "Лидер V.E.G."},
	{13, 8, "Асесор"},
	{13, 7, "Авторитарио"},
	{13, 6, "Ассасино"},
	{13, 5, "Амиго"},
	{13, 4, "Эстимадо"},
	{13, 3, "Сольдадо"},
	{13, 2, "Криминаль"},
	{13, 1, "Новато"},
	{15, 10, "Мэд Дог"},
	{15, 9, "Легенд"},
	{15, 8, "Де Кинг"},
	{15, 7, "Мобста"},
	{15, 6, "О.Г."},
	{15, 5, "Гангста"},
	{15, 4, "Юонг"},
	{15, 3, "Килла"},
	{15, 2, "Хастла"},
	{15, 1, "Плэйя"},
	{14, 8, "Вор в законе"},
	{14, 7, "Авторитет"},
	{14, 6, "Смотрящи"},
	{14, 5, "Вор"},
	{14, 4, "Жиган"},
	{14, 3, "Вышибала"},
	{14, 2, "Фраер"},
	{14, 1, "Шнырь"},
	{6, 10, "Кумитё"},
	{6, 9, "Оябун-кобун"},
	{6, 8, "Сайко комон"},
	{6, 7, "Оядзи"},
	{6, 6, "Камбу"},
	{6, 5, "Со-хобунтё"},
	{6, 4, "Вакагасира"},
	{6, 3, "Сятейгасира"},
	{6, 2, "Кёдай"},
	{6, 1, "Вакасю"},
	{9, 6, "Главный редактор"},
	{16, 6, "Главный редактор"},
	{20, 6, "Главный редактор"},
	{9, 5, "Редактор"},
	{16, 5, "Редактор"},
	{20, 5, "Редактор"},
	{9, 4, "Журналист"},
	{16, 4, "Журналист"},
	{20, 4, "Журналист"},
	{9, 3, "Папарацци"},
	{16, 3, "Папарацци"},
	{20, 3, "Папарацци"},
	{9, 2, "Фотограф"},
	{16, 2, "Фотограф"},
	{20, 2, "Фотограф"},
	{9, 1, "Стажер"},
	{16, 1, "Стажер"},
	{20, 1, "Стажер"},
	{8, 5, "Директор"},
	{8, 4, "Зам. директора"},
	{8, 3, "Крупье"},
	{8, 2, "Охранник"},
	{8, 1, "Чипер"},
	{3, 16, "Адмирал"},
	{3, 15, "Вице-адмирал"},
	{3, 14, "Контр-адмирал"},
	{3, 13, "Капитан-лейтенант"},
	{3, 12, "Ст. Лейтенант"},
	{3, 11, "Лейтенант"},
	{3, 10, "Мл. Лейтенант"},
	{3, 9, " Ст. Мичман"},
	{3, 8, "Мичман"},
	{3, 7, "Прапорщик"},
	{3, 6, "Боцман"},
	{3, 5, "Гл. Старшина"},
	{3, 4, "Старшина"},
	{3, 3, "Ст. Матрос"},
	{3, 2, "Матрос"},
	{3, 1, "Юнга"},
	{19, 16, "Генерал"},
	{19, 15, "Полковник"},
	{19, 14, "Подполковник"},
	{19, 13, "Ма"},
	{19, 12, "Капитан"},
	{19, 11, "Старший лейтенант"},
	{19, 10, "Лейтенант"},
	{19, 9, "Младший лейтенант"},
	{19, 8, "Старший прапорщик"},
	{19, 7, "Прапорщик"},
	{19, 6, "Старшина"},
	{19, 5, "Ст. Сержант"},
	{19, 4, "Сержант"},
	{19, 3, "Мл. Сержант"},
	{19, 2, "Ефрейтор"},
	{19, 1, "Рядовой"},
	{2, 8, "Директор"},
	{2, 7, "Зам. директора"},
	{2, 6, "Инспектор"},
	{2, 5, "Начальник секции"},
	{2, 4, "Специальный агент"},
	{2, 3, "Старший агент"},
	{2, 2, "Агент"},
	{2, 1, "Стажёр"},
	{7, 6, "Мэр"},
	{7, 5, "Зам. мэра"},
	{7, 4, "Начальник охраны"},
	{7, 3, "Охранник"},
	{7, 2, "Адвокат"},
	{7, 1, "Секретарь"},
	{1, 15, "Шериф"},
	{1, 14, "Полковник"},
	{1, 13, "Подполковник"},
	{1, 12, "Майор"},
	{1, 11, "Капитан"},
	{1, 10, "Ст. Лейтенант"},
	{1, 9, "Лейтенант"},
	{1, 8, "Мл. Лейтенант"},
	{1, 7, "Ст. Прапорщик"},
	{1, 6, "Прапорщик"},
	{1, 5, "Ст. Сержант"},
	{1, 4, "Сержант"},
	{1, 3, "Мл. Сержант"},
	{1, 2, "Офицер"},
	{1, 1, "Кадет"},
	{21, 15, "Шериф"},
	{21, 14, "Полковник"},
	{21, 13, "Подполковник"},
	{21, 12, "Майор"},
	{21, 11, "Капитан"},
	{21, 10, "Ст. Лейтенант"},
	{21, 9, "Лейтенант"},
	{21, 8, "Мл. Лейтенант"},
	{21, 7, "Ст. Прапорщик"},
	{21, 6, "Прапорщик"},
	{21, 5, "Ст. Сержант"},
	{21, 4, "Сержант"},
	{21, 3, "Мл. Сержант"},
	{21, 2, "Офицер"},
	{21, 1, "Кадет"},
	{10, 15, "Шериф"},
	{10, 14, "Полковник"},
	{10, 13, "Подполковник"},
	{10, 12, "Майор"},
	{10, 11, "Капитан"},
	{10, 10, "Ст. Лейтенант"},
	{10, 9, "Лейтенант"},
	{10, 8, "Мл. Лейтенант"},
	{10, 7, "Ст. Прапорщик"},
	{10, 6, "Прапорщик"},
	{10, 5, "Ст. Сержант"},
	{10, 4, "Сержант"},
	{10, 3, "Мл. Сержант"},
	{10, 2, "Офицер"},
	{10, 1, "Кадет"},
	{4, 8, "Глав. Врач"},
	{4, 7, "Зам.Глав.Врача"},
	{4, 6, "Хирург"},
	{4, 5, "Психолог"},
	{4, 4, "Нарколог"},
	{4, 3, "Мед.брат"},
	{4, 2, "Санитар"},
	{4, 1, "Интерн"},
	{22, 8, "Глав. Врач"},
	{22, 7, "Зам.Глав.Врача"},
	{22, 6, "Хирург"},
	{22, 5, "Психолог"},
	{22, 4, "Нарколог"},
	{22, 3, "Мед.брат"},
	{22, 2, "Санитар"},
	{22, 1, "Интерн"}
};

enum E_STATS_JOB
{
	sjJob,
	sjName[24]
}

static const g_stats_jobs[][E_STATS_JOB] =
{
	{1, "Водитель автобуса"},
	{2, "Механик"},
	{3, "Продавец хотдогов"},
	{4, "Таксист"},
	{5, "Развозчик продуктов"},
	{6, "Тренер"},
	{30, "Прораб"},
	{8, "Инкассатор"},
	{20, "Мусоровоз"}
};

stock Stats_FactionName(targetid, dest[], size = sizeof dest)
{
	strmid(dest, "Нет", 0, 3, size);

	for(new f = 1; f < sizeof g_stats_faction; f++)
	{
		if(PlayerInfo[targetid][pMember] == f || PlayerInfo[targetid][pLeader] == f)
		{
			strmid(dest, g_stats_faction[f], 0, strlen(g_stats_faction[f]), size);

			return 1;
		}
	}

	return 0;
}


stock Stats_RankName(targetid, dest[], size = sizeof dest)
{
	strmid(dest, "Нет", 0, 3, size);

	for(new i = 0; i < sizeof g_stats_ranks; i++)
	{
		if(g_stats_ranks[i][srMember] == PlayerInfo[targetid][pMember] && g_stats_ranks[i][srRank] == PlayerInfo[targetid][pRank])
		{
			strmid(dest, g_stats_ranks[i][srName], 0, strlen(g_stats_ranks[i][srName]), size);

			return 1;
		}
	}

	return 0;
}


stock Stats_JobName(targetid, dest[], size = sizeof dest)
{
	strmid(dest, "Безработный", 0, 11, size);

	for(new i = 0; i < sizeof g_stats_jobs; i++)
	{
		if(g_stats_jobs[i][sjJob] == PlayerInfo[targetid][pJob])
		{
			strmid(dest, g_stats_jobs[i][sjName], 0, strlen(g_stats_jobs[i][sjName]), size);

			return 1;
		}
	}

	return 0;
}


stock Stats_LevelName(targetid, dest[], size = sizeof dest)
{
	dest[0] = EOS;

	switch(PlayerInfo[targetid][pDonateRank])
	{
		case 1: strmid(dest, "SILVER VIP", 0, 10, size);
		case 2: strmid(dest, "BRONZE VIP", 0, 10, size);
		case 3: strmid(dest, "GOLD VIP", 0, 8, size);
	}

	switch(PlayerInfo[targetid][pLevel])
	{
		case 1: strmid(dest, "Новичёк", 0, 7, size);
		case 2, 3: strmid(dest, "Начинающий", 0, 10, size);
		case 4, 5: strmid(dest, "Уверенный", 0, 9, size);
		case 6: strmid(dest, "Постоянный игрок", 0, 16, size);
		default:
		{
			if(PlayerInfo[targetid][pLevel] >= 7)
			{
				strmid(dest, "Освоившийся", 0, 11, size);
			}
		}
	}
}


stock ShowStats(playerid,targetid)
{
	if(IsPlayerConnected(playerid)&&IsPlayerConnected(targetid))
	{
		new atext[32] = "Неизвестно";

		if(PlayerInfo[targetid][pSex] == 1) { atext = "Мужчина"; }

		else if(PlayerInfo[targetid][pSex] == 2) { atext = "Женщина"; }
		new ttext[32];
		new jtext[20];
		new rangz[20];
		new drank[20];

		Stats_FactionName(targetid, ttext);
		Stats_RankName(targetid, rangz);
		Stats_JobName(targetid, jtext);
		Stats_LevelName(targetid, drank);
		static stringus[100];


		{
			Acc_GetString(targetid, pMarriedTo, stringus); // audit mysql

			if(!stringus[0])
			{
				strmid(stringus, "Нет", 0, 3, sizeof stringus);
			}

			new cash = PlayerInfo[targetid][pCash];
			new warrests = PlayerInfo[targetid][pWantedKills];
			new drugs = PlayerInfo[targetid][pDrugs];
			new mats = PlayerInfo[targetid][pMats];
			new wanted = WantedLevel[targetid];
			new level = PlayerInfo[targetid][pLevel];
			new exp = PlayerInfo[targetid][pExp];
			new nxtlevel = PlayerInfo[targetid][pLevel]+1;
			new expamount = nxtlevel*levelexp;
			new pnumber = PlayerInfo[targetid][pPhoneNumber];
			new warns = PlayerInfo[targetid][pWarns];
			new zakon = PlayerInfo[targetid][pLawPoints];
			new narko = PlayerInfo[targetid][pDrugAddiction];
			new chas = PlayerInfo[targetid][pPaydayHad];
			static stringi[256];

			Acc_GetString(targetid, pRegDate, stringi); // audit mysql
			static playerip[256];

			GetPlayerIp(targetid, playerip, sizeof(playerip));
			static coordsstring[1200];
			static const msg[] = "Имя:\t\t\t\t\t%s\n\nУровень:\t\t\t\t%i\nExp:\t\t\t\t\t%i/%i\nДеньги:\t\t\t\t%i\nТелефон:\t\t\t\t%i\nWarns:\t\t\t\t\t%i\nДата регистрации:\t\t\t%s\nЗаконопослушность:\t\t\t%i\nНаркозависимость:\t\t\t%i\nСмертей в розыске:\t\t\t%i\nУровень розыска:\t\t\t%i\nНаркотики:\t\t\t\t%i\nМатериалы:\t\t\t\t%i\nЧасов в игре:\t\t\t\t%i\n\nОрганизация:\t\t\t\t%s\nРанг:\t\t\t\t\t%s\nРабота:\t\t\t\t\t%s\nСтатус:\t\t\t\t\t%s\nЖена/Муж:\t\t\t\t%s\nПол:\t\t\t\t\t%s";

			format(
				coordsstring,
				1000,
				msg,
				PlayerInfo[targetid][pName],
				level,
				exp,
				expamount,
				cash,
				pnumber,
				warns,
				stringi,
				zakon,
				narko,
				warrests,
				wanted,
				drugs,
				mats,
				chas,
				ttext,
				rangz,
				jtext,
				drank,
				stringus,
				atext
			);
			Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Статистика персонажа",coordsstring,"Ок","");
		}
	}
}
