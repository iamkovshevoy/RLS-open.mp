// dialogs: gps
#if defined _RLS_DLG_GPS_INC
	#endinput
#endif
#define _RLS_DLG_GPS_INC

DialogResponse:Dlg_MainMenu(playerid, response, listitem, inputtext[])
{
	new string[512];


	for(new h = 0; h < sizeof(BizzInfo); h++)
	{
		new cena = BizzInfo[h][bPrice];
		new cena2 = BizzInfo[h][bPrice] * 2;
		new cena3 = BizzInfo[h][bPrice] * 3;
		new cena4 = BizzInfo[h][bPrice] * 4;
		new cena5 = BizzInfo[h][bPrice] * 5;
		new cena6 = BizzInfo[h][bPrice] * 6;

		if(response)
		{
			if(listitem == 0)
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0) return SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena) return SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					SetPlayerHealth(playerid, health + 20.0);
					PlayerInfo[playerid][pHP] +=20;
					BizzInfo[h][bTill2] +=cena;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena));
					format(string,sizeof(string), "съела(а) бургер");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,FORCE_SYNC:1);
					return 1;
				}
			}
			else if(listitem == 1)////////////////////////////////////////////////////////////////
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0) return	SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena2) return     SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					SetPlayerHealth(playerid, health + 5.0);
					PlayerInfo[playerid][pHP] +=5;
					BizzInfo[h][bTill2] += cena2;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena2));
					format(string,sizeof(string), "съела(а) рыбный суп");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0,FORCE_SYNC:1);
					return 1;
				}
			}
			else if(listitem == 2)
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0) return		SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena3) return   SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					BizzInfo[h][bTill2] += cena3;
					SetPlayerHealth(playerid, health + 25.0);
					PlayerInfo[playerid][pHP] +=25;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena3));
					format(string,sizeof(string), "съела(а) большой бургер");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 3.0, false, false, false, false, 0,FORCE_SYNC:1);
					return 1;
				}
			}
			else if(listitem == 3)
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0) return SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena4) return    SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					SetPlayerHealth(playerid, health + 30.0);
					PlayerInfo[playerid][pHP] +=30;
					BizzInfo[h][bTill2] += cena4;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena4));
					format(string,sizeof(string), "съела(а) котлеты");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,FORCE_SYNC:1);
					PlayerInfo[playerid][pKungFuSkill] +=50;
					PlayerInfo[playerid][pBoxSkill] += 50;
					return 1;
				}
			}
			else if(listitem == 4)////
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0)return SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena5) return    SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					SetPlayerHealth(playerid, health + 35.0);
					PlayerInfo[playerid][pHP] +=35;
					BizzInfo[h][bTill2] += cena5;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena5));
					format(string,sizeof(string), "съела(а) пельмени");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,FORCE_SYNC:1);
					return 1;
				}
			}
			else if(listitem == 5)
			{
				new Float:health;

				GetPlayerHealth(playerid,health);
				if(PlayerToPoint(3, playerid,BizzInfo[h][bBarX], BizzInfo[h][bBarY], BizzInfo[h][bBarZ]))
				{
					if(BizzInfo[h][bProducts] <= 0)return SendClientMessage(playerid, COLOR_GREY,"Нет продуктов");
					if(PlayerInfo[playerid][pCash] < cena6) return    SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");
					BizzInfo[h][bTill2] += cena6;
					SetPlayerHealth(playerid, health + 20.0);
					PlayerInfo[playerid][pHP] +=20;
					BizzInfo[h][bProducts]-=100;
					Cash_Add(playerid, -(cena6));
					format(string,sizeof(string), "съела(а) гамбургер");
					SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
					ApplyAnimation(playerid, "FOOD", "EAT_Burger", 4.0, false, false, false, false, 0,FORCE_SYNC:1);
					return 1;
				}
			}
		}
		else
		{
			return 1;
		}
	}


	return 1;
}


DialogResponse:Dlg_ServicePick(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(listitem == 0)
		{
			if(Taxi_OnDuty() < 1)
			{
				SendClientMessage(playerid, COLOR_GREY, "Нет таксистов поблизости");
				SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
				return 1;
			}
			format(string, sizeof(string), "Диспетчер: Человек нуждается в такси! {FFFFFF}( Введите: /use taxi, чтобы принять вызов )");
			SendJobMessage(4, COLOR_RED, string);
			SendClientMessage(playerid, 0x6495EDFF, "Вы вызвали таксиста, ждите его на этом месте.");
			TaxiCall = playerid;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
			return 1;
		}
		else if(listitem == 1)
		{ // Медики
			if(Medics_Online() < 1)
			{
				SendClientMessage(playerid, COLOR_GREY, "В данный момент нет медиков на дежурстве!");
				SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
				return 1;
			}
			format(string, sizeof(string), "Диспетчер: Человек нуждается в медицинской помощи! {FFFFFF}( Введите: /use medic, чтобы принять вызов )");
			SendRadioMessage(4, COLOR_RED, string);
			SendRadioMessage(22, COLOR_RED, string);
			SendClientMessage(playerid, 0x6495EDFF, "Ваш запрос на медицинскую помощь послан. Ждите ответа.");
			MedicCall = playerid;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
			return 1;
		}
		else if(listitem == 2)
		{ // механики
			if(Mechanics_OnDuty() < 1)
			{
				SendClientMessage(playerid, COLOR_GREY, "В данный момент нет механиков на дежурстве!");
				SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
				return 1;
			}
			format(string, sizeof(string), "Диспетчер: Человек нуждается в помощи механика. {FFFFFF}( Введите: /use mechanic, чтобы принять вызов )");
			SendJobMessage(2, COLOR_RED, string);
			SendClientMessage(playerid, 0x6495EDFF, "Ваш запрос на вызов механика послан. Ждите ответа.");
			MechanicCall = playerid;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
			return 1;
		}
		else if(listitem == 3)
		{ //
			if(Police_Online(playerid) < 1)
			{
				SendClientMessage(playerid, COLOR_GREY, "В данный момент нет патрульных на дежурстве!");
				SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
				return 1;
			}
			format(string, sizeof(string), "Диспетчер: Человек нуждается в помощи полицейских. {FFFFFF}( Введите: /use police, чтобы принять вызов )");
			SendRadioMessage(1, COLOR_RED, string);
			SendRadioMessage(10, COLOR_RED, string);
			SendRadioMessage(21, COLOR_RED, string);
			SendClientMessage(playerid, 0x6495EDFF, "Ваш запрос на вызов полиции послан. Ждите ответа.");
			PoliceCall = playerid;
			SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
			return 1;
		}
	}
	else
	{
		SetPlayerSpecialAction(playerid,SPECIAL_ACTION:SPECIAL_ACTION_STOPUSECELLPHONE);
	}

	return 1;

}

enum E_DIRECTORY
{
	drItem,
	drColor,
	drHeader[32],
	drMember, // -1 = any
	drMember2,
	drRank,
	drJob,
	drText[32]
}

static const g_directory[][E_DIRECTORY] =
{
	{0, COLOR_YELLOW2, "Адвокаты Online:", 7, -1, 2, -1, "Адвокат: %s Тел: %i"},
	{2, COLOR_YELLOW2, "Крупье:", 8, -1, 3, -1, "Крупье: %s"},
	{1, COLOR_YELLOW2, "Таксисты:", -1, -1, -1, 4, "Таксист: %s Тел: %i"},
	{4, 0x6495EDFF, "Инструкторы Online:", 11, -1, -1, -1, "Инструктор: %s Тел: %i"},
	{5, COLOR_YELLOW2, "Механики:", -1, -1, -1, 2, " %s Тел: %i"},
	{6, COLOR_YELLOW2, "Медики:", 4, 22, -1, -1, "- %s Тел: %i"},
	{7, COLOR_YELLOW2, "Развозчики продуктов:", -1, -1, -1, 5, "- %s Тел: %i"},
	{8, COLOR_YELLOW2, "Тренеры:", -1, -1, -1, 6, "- %s Тел: %i"},
	{9, COLOR_YELLOW2, "Развозчики строй-материалов:", -1, -1, -1, 7, "- %s Тел: %i"}
};

// Lists the online players who match a directory row (profession or faction) with their phone numbers
stock Directory_Show(playerid, item)
{
	for(new r = 0; r < sizeof g_directory; r++)
	{
		if(g_directory[r][drItem] != item)
		{
			continue;
		}

		SendClientMessage(playerid, g_directory[r][drColor], "%s", g_directory[r][drHeader]);

		foreach (new i : Player)
		{
			if(g_directory[r][drMember] != -1 && PlayerInfo[i][pMember] != g_directory[r][drMember] && PlayerInfo[i][pMember] != g_directory[r][drMember2])
			{
				continue;
			}

			if(g_directory[r][drRank] != -1 && PlayerInfo[i][pRank] != g_directory[r][drRank])
			{
				continue;
			}

			if(g_directory[r][drJob] != -1 && PlayerInfo[i][pJob] != g_directory[r][drJob])
			{
				continue;
			}

			SendClientMessage(playerid, COLOR_WHITE, g_directory[r][drText], PlayerInfo[i][pName], PlayerInfo[i][pPhoneNumber]);
		}

		return true;
	}

	return false;
}

static const g_directory_leaders[][24] =
{
	"",
	"LSPD",
	"ФБР",
	"Армия: Авианосец",
	"МЧС Сан Фиерро",
	"LCN",
	"Yakuza",
	"Мэрия",
	"Casino Rich",
	"SF News",
	"SFPD",
	"Инструкторы",
	"The Ballas ",
	"The Vagos",
	"Русская мафия",
	"The Grove",
	"LS News",
	"The Aztecas",
	"The Rifa",
	"Армия: Зона 51",
	"LV News",
	"LVPD",
	"МЧС Лос Сантос",
	"Хитман",
	"Street Rasers"
};

DialogResponse:Dlg_DirectoryMenu(playerid, response, listitem, inputtext[])
{

	if(response)
	{
		Directory_Show(playerid, listitem);
		if(listitem == 3)
		{
			if(IsPlayerConnected(playerid))
			{
				SendClientMessage(playerid, COLOR_NEWS, "Лидеры онлайн:");
				foreach (new i : Player)
				{
					if(PlayerInfo[i][pLeader]>0)
					{
						SendClientMessage(
							playerid,
							0xF5DEB3AA,
							"%s: %s | Тел: %i",
							g_directory_leaders[PlayerInfo[i][pLeader] < sizeof g_directory_leaders ? PlayerInfo[i][pLeader] : 0],
							PlayerInfo[i][pName],
							PlayerInfo[i][pPhoneNumber]
						);
					}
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


DialogResponse:Dlg_GpsMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_GpsPlaces,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				" Важные места",
				"[1] Автошкола\n[2] Банк Лос Сантос\n[3] Мэрия\n[4] Полицейский участок Лос Сантоса\n[5] Аэропорт Лос Сантоса\n[6] Аэропорт Сан Фиерро\n[7] Аэропорт Лас Вентураса\n[8] Заброшенный аэропорт Лас Вентураса\n[9] Церковь\n[10] Банк Сан Фиерро",
				"Выбрать",
				"<< Назад"
			);
			return 1;
		}
		else if(listitem == 1)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_GpsJobs,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				" Работы",
				"[1] Автопарк\n[2] Таксопарк\n[3] Стоянка машин ХотДогов\n[4] Склад продуктов\n[5] Нефтезавод\n[6] Работа грузчика\n[7] Развозчик материалов\n[8] Транспорт инкассаторов\n[9] Транспорт водителя мусоровоза",
				"Выбрать",
				"<< Назад"
			);
			return 1;
		}
		else if(listitem == 2)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_GpsFun,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				" Развлечения",
				"[1] Автомастерская ЛС \n[2] Автомастерская СФ\n[3] Автомастерская ЛВ\n[4] Лоурайдер Тюнинг ЛС \n[5] Архангелы Тюнинг СФ\n[6] Аренда автомобилей Los Santos\n[7] Аренда автомобилей San Fiero\n[8] Клуб Alhambra\n[9] Клуб Pig Pen\n[10] Бар Grove SG\n[11] Бар Мисти\n[12] Клуб Jizzy\n[13] Магазин одежды VicTim\n[14] Магазин одежды ZIP\n[15] PainBall\n[16] Казино Rich\n[17] Стадион Лос Сантос",
				"Выбрать",
				"<< Назад"
			);
			return 1;
		}
		else if(listitem == 3)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_TrafficRules,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				" Автосалоны",
				"[1] Автосалон Nope класс\n[2] Автосалон B класс\n[3] Автосалон A класс",
				"Выбрать",
				"Отмена"
			);
			return 1;
		}
		else if(listitem == 4)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_FactionBases,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				"Базы организаций",
				"[1] ЛСПД\n[2] FBI\n[3] Армия: Авианосец\n[4] Больница СФ\n[5] Мафия ЛКН\n[6] Мафия Якудза\n[7] Мэрия\n[8] SF NEWS\n[9] SFPD\n[10] Инструкторы\n[11] The Vagos\n[12] The Ballas\n[13] Grove\n[14] LS NEWS\n[15] The Aztec\n[16] The Rifa\n[17] Зона 51\n[18] LV NEWS\n[19] LVPD",
				"Выбрать",
				"<< Назад"
			);
			return 1;
		}
		else if(listitem == 5)
		{
			Cp_Clear(playerid);
			CP[playerid] = 0;
			RaceCP[playerid] = 0;
			SendClientMessage(playerid, COLOR_WHITE, "GPS навигатор отключен!");
			return 1;
		}
	}
	else
	{
		return 1;
	}


	return 1;
}

static const g_gps_places[][E_GPS_POINT] =
{
	{-2041.6616, -66.7263, 35.1752, 8.0},
	{1416.6509, -1702.3141, 13.5395, 8.0},
	{1481.1857, -1740.9348, 13.5495, 8.0},
	{1543.2719, -1675.7290, 13.5561, 8.0},
	{1961.2634, -2180.2473, 13.5485, 8.0},
	{-1550.6180, -435.7130, 6.0201, 8.0},
	{1710.4557, 1606.2389, 9.9910, 8.0},
	{422.8590, 2527.7798, 16.5847, 8.0},
	{-1982.3140, 1123.5830, 53.1354, 8.0},
	{-2172.0627, 252.1688, 35.3385, 6.0}
};

DialogResponse:Dlg_GpsPlaces(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GpsMenu,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"GPS",
			"[1] Важные места\n[2] По работе\n[3] Развлечения\n[4] Автосалоны\n[5] Базы организаций\n[6] Отключить GPS",
			"Выбрать",
			"Отмена"
		);

		return 1;
	}

	return Gps_Mark(playerid, g_gps_places, sizeof g_gps_places, listitem);
}

static const g_gps_jobs[][E_GPS_POINT] =
{
	{1630.7157, -1149.9851, 24.0703, 8.0},
	{1104.8860, -1748.8555, 13.4085, 8.0},
	{-2427.2231, 732.2500, 35.0223, 6.0},
	{-10.8757, -351.7802, 5.4297, 6.0},
	{-1030.2722, -592.2138, 32.0078, 6.0},
	{2137.8918, -2280.1104, 20.6719, 3.0},
	{-2023.9069, 156.7265, 28.8359, 3.0},
	{1369.5736, -1649.6173, 13.3828, 3.0},
	{2184.6113, -1979.2255, 14.1002, 3.0}
};

DialogResponse:Dlg_GpsJobs(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GpsMenu,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"GPS",
			"[1] Важные места\n[2] По работе\n[3] Развлечения\n[4] Автосалоны\n[5] Базы организаций\n[6] Отключить GPS",
			"Выбрать",
			"Отмена"
		);

		return 1;
	}

	return Gps_Mark(playerid, g_gps_jobs, sizeof g_gps_jobs, listitem);
}

static const g_gps_fun[][E_GPS_POINT] =
{
	{854.578308, -605.198913, 18.421875, 8.0},
	{-1799.849975, 1200.251831, 25.119400, 8.0},
	{1658.667602, 2200.350830, 10.820300, 8.0},
	{2644.8711, -2021.4669, 13.5008, 8.0},
	{-2709.6108, 217.8326, 4.1645, 8.0},
	{561.4229, -1289.9385, 17.2272, 8.0},
	{-1969.0474, 294.3907, 35.1751, 8.0},
	{1826.4421, -1682.3143, 13.3828, 8.0},
	{2420.8242, -1225.3940, 25.1059, 8.0},
	{2306.4519, -1650.8062, 14.4761, 8.0},
	{-2242.7446, -88.2558, 35.3203, 8.0},
	{-2623.9155, 1410.4711, 7.0938, 8.0},
	{454.3557, -1499.3176, 30.8917, 8.0},
	{-1882.5100, 866.3918, 35.1719, 8.0},
	{523.9487, -1812.9863, 6.5781, 8.0},
	{1657.5237, 2257.9949, 10.8203, 6.0},
	{2695.5076, -1704.6638, 11.8438, 6.0}
};

DialogResponse:Dlg_GpsFun(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GpsMenu,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"GPS",
			"[1] Важные места\n[2] По работе\n[3] Развлечения\n[4] Автосалоны\n[5] Базы организаций\n[6] Отключить GPS",
			"Выбрать",
			"Отмена"
		);

		return 1;
	}

	return Gps_Mark(playerid, g_gps_fun, sizeof g_gps_fun, listitem);
}
