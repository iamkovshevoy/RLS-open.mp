// dialogs: licenses
#if defined _RLS_DLG_LICENSES_INC
	#endinput
#endif
#define _RLS_DLG_LICENSES_INC

DialogResponse:Dlg_DriveExam(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(PlayerInfo[playerid][pDriverLicense] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "У Вас уже есть права!");
		if(PlayerInfo[playerid][pCash] < 500) return  SendClientMessage(playerid, COLOR_GREY, "Не достаточно денег!");
		SendClientMessage(playerid, COLOR_GREEN, "Автосдача начата, выйдите на улицу и сядьте в автомобиль.");
		Cash_Add(playerid, -(500));
		LessonCar[playerid] = 1;
		TakingLesson[playerid] = 1;
		Cp_SetRace(playerid, CP_TYPE:1, -2077.2729,-92.4760,34.1641,-2077.2729,-92.4760,35.1641, 6.0);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_LawyerServices(playerid, response, listitem, inputtext[])
{
	new string[512];

	// both buttons are payment options (cash / bank), so the lawyer must still be there for either
	if (!IsPlayerConnected(FreeOffer[playerid]))
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
	}

	// the offer was made while the player was in jail; the sentence may be over (or changed to an admin jail) by the time he answers
	if (PlayerInfo[playerid][pJailed] != 1)
	{
		FreeOffer[playerid] = 999;

		return SendClientMessage(playerid, COLOR_GREY, "Вы уже не в тюрьме!");
	}

	if(response)
	{
		if(PlayerInfo[playerid][pCash] < FreePrice[playerid])
		{
			SendClientMessage(FreeOffer[playerid], COLOR_GREY, "У этого человека нет столько денег на руках!");
			SendClientMessage(playerid, COLOR_GREY, "У Вас нет столько денег!");
			return 1;
		}
		Cash_Add(FreeOffer[playerid], FreePrice[playerid]);
		Cash_Add(playerid, -(FreePrice[playerid]));
		SendClientMessage(playerid, 0x6495EDFF, "Адвокат %s выпустил вас  за %i вирт!",PlayerInfo[FreeOffer[playerid]][pName], FreePrice[playerid]);
		SendClientMessage(FreeOffer[playerid], 0x6495EDFF, "Вы выпустили %s за %i вирт!",PlayerInfo[playerid][pName], FreePrice[playerid]);
		Player_Teleport(playerid, 0, 1553.4962, -1675.2714, 16.1953, 95.0636);
		PlayerInfo[playerid][pJailTime] = 0;
		PlayerInfo[playerid][pJailed] = 0;
		format(string, sizeof(string), "~g~Freedom");
		WantedLevel[playerid] = 0;
		WantedTime[playerid] = 0;
		PlayerInfo[playerid][pWantedStars] = 0;
		WantedPoints[playerid] = 0;
		SetPlayerWantedLevel(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		GameTextForPlayer(playerid, string, 5000, 1);
		return 1;
	}
	else
	{
		if(PlayerInfo[playerid][pBank] < FreePrice[playerid])
		{
			SendClientMessage(FreeOffer[playerid], COLOR_GREY, "У этого человека нет столько денег в банке!");
			SendClientMessage(playerid, COLOR_GREY, "У Вас нет столько денег!");
			return 1;
		}
		Cash_Add(FreeOffer[playerid], FreePrice[playerid]);
		PlayerInfo[playerid][pBank] -=FreePrice[playerid];
		SendClientMessage(playerid, 0x6495EDFF, "Адвокат %s выпустил вас  за %i вирт!",PlayerInfo[FreeOffer[playerid]][pName], FreePrice[playerid]);
		SendClientMessage(FreeOffer[playerid], 0x6495EDFF, "Вы выпустили %s за %i вирт!",PlayerInfo[playerid][pName], FreePrice[playerid]);
		Player_Teleport(playerid, 0, 1553.4962, -1675.2714, 16.1953, 95.0636);
		PlayerInfo[playerid][pJailTime] = 0;
		PlayerInfo[playerid][pJailed] = 0;
		format(string, sizeof(string), "~g~Freedom");
		WantedLevel[playerid] = 0;
		WantedTime[playerid] = 0;
		PlayerInfo[playerid][pWantedStars] = 0;
		WantedPoints[playerid] = 0;
		SetPlayerWantedLevel(playerid, 0);
		SetPlayerVirtualWorld(playerid, 0);
		GameTextForPlayer(playerid, string, 5000, 1);
		return 1;
	}

}

DialogResponse:Dlg_GiveLicenses(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new Float:PX,Float:PY,Float:PZ,Float:X,Float:Y,Float:Z,Float:Angle; GetPlayerPos(playerid,X,Y,Z); GetPlayerFacingAngle(playerid,Angle); GetPlayerPos(ChosenPlayer[playerid],PX,PY,PZ);
		if (!IsPlayerConnected(ChosenPlayer[playerid]))
		{
			return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
		}

		if(listitem == 0)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pDriverLicense] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть вод. права!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали водительские права %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pDriverLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам водительские права");
			return 1;
		}
		else if(listitem == 1)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pFlyLicense] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть эта лицензия!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали права на воздух %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pFlyLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам права на воздушный транспорт");
			return 1;
		}
		else if(listitem == 2)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pFishLicense] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть эта лицензия!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали лицензию на рыбу %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pFishLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам лицензию на рыбную ловлю");
		}
		else if(listitem == 3)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pBoatLicense] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть эта лицензия!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали лицензию на лодки %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pBoatLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам лицензию на лодки");
			return 1;
		}
		else if(listitem == 4)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pGunLicense] == 1) return	SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть эта лицензия!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали лицензию на оружие %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pGunLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам лицензию на оружие");
			return 1;
		}
		else  if(listitem == 5)
		{
			if(TakingLesson[ChosenPlayer[playerid]] == 1) return SendClientMessage(playerid, COLOR_GRAD1, "Вы уже начинали с этим игроком урок!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы начали урок у   %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			TakingLesson[ChosenPlayer[playerid]] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор начал с Вами урок по вождению");
			return 1;
		}
		else if(listitem == 6)
		{
			if(TakingLesson[ChosenPlayer[playerid]] == 0) return	SendClientMessage(playerid, COLOR_GRAD1, "Вы не начинали урок с этим игроком!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы завершили урок у   %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			TakingLesson[ChosenPlayer[playerid]] = 0;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор завершил с Вами урок по вождению");
			return 1;
		}
		else  if(listitem == 7)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pBusinessLicense] == 1) return	SendClientMessage(playerid, COLOR_GRAD1, "У данного игрока уже есть эта лицензия!");
			SendClientMessage(playerid, 0x6495EDFF, "Вы выдали лицензию на бизнес %s.",PlayerInfo[ChosenPlayer[playerid]][pName]);
			PlayerInfo[ChosenPlayer[playerid]][pBusinessLicense] = 1;
			SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Инструктор выдал вам лицензию на бизнес");
			return 1;
		}
		else if(listitem == 8)
		{
			if(PlayerInfo[playerid][pRank] < 3) return SendClientMessage(playerid, COLOR_GRAD1, "Вам нужен 3 ранг");

			if(plateConsent[ChosenPlayer[playerid]] ==0)
			{
				new invite[256];
				format(invite,sizeof(invite), "Инструктор %s предлагает вам установить новый автомобильный номер\n- Вы согласны?", PlayerInfo[playerid][pName]);
				Dialog_Open(ChosenPlayer[playerid], Dialog:Dlg_PlateConsent,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Соглашение",invite, "Да", "Нет");
				SendClientMessage(playerid, 0x6495EDFF, "Человек должен подтвердить установку номера");
				return 1;
			}
			Dialog_Open(playerid, Dialog:Dlg_PlateIssue,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Выдача автомобильного номера","Номер автомобиля:","Ок","Отмена");
			return 1;
		}
	}
	else
	{
		return 1;
	}

	return 1;
}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_TakeLicenses(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:	Dialog_Open(playerid, Dialog:Dlg_TakeDriveLicense, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать водительские права","Введите [ID] человека", "Отобрать", "Отмена");
			case 1:	Dialog_Open(playerid, Dialog:Dlg_TakeFlyLicense, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать лицензию на полёты","Введите [ID] человека", "Отобрать", "Отмена");
			case 2: Dialog_Open(playerid, Dialog:Dlg_TakeFishLicense, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать лицензию на рыбную ловлю","Введите [ID] человека", "Отобрать", "Отмена");
			case 3:	Dialog_Open(playerid, Dialog:Dlg_TakeBoatLicense, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать лицензию на вождение водного транспорта","Введите [ID] человека", "Отобрать", "Отмена");
			case 4:	Dialog_Open(playerid, Dialog:Dlg_TakeGunLicense, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать лицензию на оружие","Введите [ID] человека", "Отобрать", "Отмена");
			case 5:	Dialog_Open(playerid, Dialog:Dlg_TakeDrugs, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать наркотики","Введите [ID] человека", "Отобрать", "Отмена");
			case 6:	Dialog_Open(playerid, Dialog:Dlg_TakeWeapons, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать оружие","Введите [ID] человека", "Отобрать", "Отмена");
			case 7: Dialog_Open(playerid, Dialog:Dlg_TakeMaterials, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Отобрать материалы","Введите [ID] человека", "Отобрать", "Отмена");
		}
	}
	else
	{
		return 1;
	}


	return 1;
}

DialogResponse:Dlg_TakeDriveLicense(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if (!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас водительские права.", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pDriverLicense] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали водительские права у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_TakeFlyLicense(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if (!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас лицензию на полёты", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pFlyLicense] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали лицензию на полёты у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_TakeFishLicense(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if (!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас лицензию на рыбную ловлю", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pBoatLicense] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали лицензию на рыбную ловлю у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_TakeBoatLicense(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if (!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас лицензию на водный транспорт", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pFishLicense] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали лицензию на водный транспорт у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_TakeGunLicense(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if (!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if (!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас лицензию на оружие", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pGunLicense] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали лицензию на оружие у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}

static const g_gps_salons[][E_GPS_POINT] =
{
	{556.5834, -1256.2211, 17.0623, 8.0},
	{-1971.3259, 293.6445, 35.1719, 8.0},
	{-1640.1090, 1202.9150, 7.2340, 8.0},
	{-1624.7413, 152.8099, 3.5547, 8.0}
};

DialogResponse:Dlg_TrafficRules(playerid, response, listitem, inputtext[])
{
	if (!response)
	{
		return 1;
	}

	return Gps_Mark(playerid, g_gps_salons, sizeof g_gps_salons, listitem);
}
