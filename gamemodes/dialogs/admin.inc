// dialogs: admin
#if defined _RLS_DLG_ADMIN_INC
	#endinput
#endif
#define _RLS_DLG_ADMIN_INC

DialogResponse:Dlg_AdminReport(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		while(strfind(inputtext,"%",true)!=-1)
		{
			strdel(inputtext,strfind(inputtext,"%",true),strfind(inputtext,"%",true)+2);
		}
		if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:Dlg_AdminReport,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Жалоба администрации","Вы собираетесь отправить жалобу администрации сервера.\nЖалобу сформулируйте чётко и ясно!","Ок","<< Назад");

		SendClientMessage(playerid, COLOR_WHITE, "Жалоба: %s",(inputtext));
		SendClientMessage(playerid, COLOR_LIGHTRED,"Ваша жалоба была отправлена администрации сервера");
		format(string, sizeof(string), "Жалоба от %s[%i]: %s", PlayerInfo[playerid][pName], playerid, (inputtext));
		Broadcast_Admin(0xA85400AA,string,1);
		return 1;
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}

}


DialogResponse:Dlg_ControlPanel(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(listitem == 0)
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_RentTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод на счёт аренды",string,"Ок","Отмена");
			return 1;
		}
		else if(listitem == 1)
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopDeposit,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Пополнить счёт автомастерской",string,"Ок","Отмена");
			return 1;
		}
		else if(listitem == 2)
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWithdraw,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Снять деньги с автомастерской",string,"Ок","Отмена");
			return 1;
		}
		else if(listitem == 3)
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWages,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Зар. плата рабочим",string,"Ок","Отмена");
			return 1;
		}
	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_AdminPanel(playerid, response, listitem, inputtext[])
{

	if(response)
	{
		new Float:PX,Float:PY,Float:PZ,Float:X,Float:Y,Float:Z,Float:Angle; GetPlayerPos(playerid,X,Y,Z); GetPlayerFacingAngle(playerid,Angle); GetPlayerPos(ChosenPlayer[playerid],PX,PY,PZ);

		if(!IsPlayerConnected(ChosenPlayer[playerid]))
		{
			return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
		}

		if(listitem == 0)
		{
			ShowStats(playerid,ChosenPlayer[playerid]);
		}
		new Float:plocx,Float:plocy,Float:plocz;
		new Float:xx,Float:yy,Float:zz;

		GetPlayerPos(playerid, plocx, plocy, plocz);
		GetPlayerPos(ChosenPlayer[playerid], xx, yy, zz);
		if(listitem == 1)//Тп к игроку
		{
			if(PlayerInfo[playerid][pAdmin] >=3)
			{
				SetPlayerPos(playerid,xx,yy+2, zz);
				SetPlayerVirtualWorld(playerid, GetPlayerVirtualWorld(ChosenPlayer[playerid]));
				SetPlayerInterior(playerid, GetPlayerInterior(ChosenPlayer[playerid]));
			}
		}
		if(listitem == 2)// Тп к себе
		{
			if(PlayerInfo[playerid][pAdmin] >=2)
			{
				SetPlayerPos(ChosenPlayer[playerid],plocx,plocy+2, plocz);
				SendClientMessage(ChosenPlayer[playerid], COLOR_WHITE, "Вы были телепортированы администратором Samp Role Play");
				return 1;
			}
		}
		if(listitem == 3)
		{
			if(PlayerInfo[ChosenPlayer[playerid]][pMuted] == 0)
			{
				SendClientMessageToAll(
					COLOR_LIGHTRED,
					"%s получил бан чата от администратора %s ",
					PlayerInfo[ChosenPlayer[playerid]][pName],
					PlayerInfo[playerid][pName]
				);
				PlayerInfo[ChosenPlayer[playerid]][pMuteTime] = 300;
				PlayerInfo[ChosenPlayer[playerid]][pMuted] = 1;
				return 1;
			}
			else
			{
				SendClientMessageToAll(
					COLOR_LIGHTRED,
					"Администратор %s снял бан чата у %s ",
					PlayerInfo[playerid][pName],
					PlayerInfo[ChosenPlayer[playerid]][pName]
				);
				PlayerInfo[ChosenPlayer[playerid]][pMuteTime] = 0;
				PlayerInfo[ChosenPlayer[playerid]][pMuted] = 0;
				return 1;
			}
		}
		if(listitem == 4)
		{
			if(PlayerInfo[playerid][pAdmin] >=5)
			{
			}
		}
		if(listitem == 5)
		{
			SendClientMessage(playerid, COLOR_LIGHTRED, "Вы посадили %s в тюрьму на 1 минуту", PlayerInfo[ChosenPlayer[playerid]][pName]);
			Weapons_Reset(ChosenPlayer[playerid]);
			ResetPlayerWeapons(ChosenPlayer[playerid]);
			WantedPoints[ChosenPlayer[playerid]] = 0;
			SetPlayerInterior(ChosenPlayer[playerid], 6);
			SetPlayerPos(ChosenPlayer[playerid],264.1425,77.4712,1001.0391);
			SetPlayerFacingAngle(ChosenPlayer[playerid], 263.0160);
			PlayerInfo[ChosenPlayer[playerid]][pJailed] = 1;
			PlayerInfo[ChosenPlayer[playerid]][pJailTime] = 60;
			return 1;
		}
		if(listitem == 6)
		{
			if(PlayerInfo[playerid][pAdmin] >=3)
			{
				StartSpectate(playerid, ChosenPlayer[playerid]);
			}
		}
		if(listitem == 7)
		{
			if(PlayerInfo[playerid][pAdmin] >=3)
			{
				if(PlayerInfo[ChosenPlayer[playerid]][pMember] > 0)
				{
					SendClientMessage(ChosenPlayer[playerid], 0x6495EDFF, "Вы уволены из организации администратором %s", PlayerInfo[playerid][pName]);
					SendClientMessage(playerid, 0x6495EDFF, "Вы выгнали %s из организации", PlayerInfo[ChosenPlayer[playerid]][pName]);
					PlayerInfo[ChosenPlayer[playerid]][pMember] = 0;
					PlayerInfo[ChosenPlayer[playerid]][pLeader] = 0;
					PlayerInfo[ChosenPlayer[playerid]][pRank] = 0;
					SetPlayerArmour(ChosenPlayer[playerid],0);
					SpawnPlayer(ChosenPlayer[playerid]);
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


DialogResponse:Dlg_NoticeWarning(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext))
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_NoticeWarning,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Внимание!",
				"Ваш IP адрес сменился, Введите Ваш ключ безопасности",
				"Ок",
				"Отмена"
			);
			SetPlayerInterior(playerid,0);
			SetPlayerFacingAngle(playerid, 266.9181);
			SetPlayerCameraPos(playerid,-1856.5886,875.8010,198.8736); //Камера вход
			SetPlayerCameraLookAt(playerid,-1856.5886,875.8010,198.8736);
			TogglePlayerControllable(playerid, false);
			gPlayerLogged[playerid] = 0;
			return 1;
		}
		if(g_auth_busy[playerid]) return 1;
		if(!Auth_BeginSecretCheck(playerid, AUTH_SECRET_IPKEY, inputtext)) // audit bcrypt: the key is checked against its bcrypt hash
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_InfoOnly,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Ошибка",
				"{FF6347}Вы были кикнуты с сервера\nПричина: 'Ключ безопасности не задан'\nВведите '/q', чтобы выйти",
				"Ок",
				""
			);
			DelayKick(playerid);
		}
		return 1;
	}
	else
	{
		return 1;
	}

}

enum E_ADMIN_TELE
{
	tlItem,
	Float:tlX,
	Float:tlY,
	Float:tlZ,
	tlInterior,
	tlWorld,
	bool:tlResetInt, // PlayerInfo[pInterior] = 0
	bool:tlBang // message ends with "!"
}

static const g_admin_tele[][E_ADMIN_TELE] =
{
	{0, 1153.4485, -1773.5287, 33.6328, 0, 0, true, false},
	{1, 1510.1595, -848.2604, 65.5188, 0, 0, true, false},
	{2, -2026.0707, 179.2475, 28.8359, 0, 0, true, false},
	{3, 1797.3173, 839.3347, 10.6719, 0, 0, true, false},
	{4, -2509.9580, -614.2937, 132.5625, 0, 0, true, false},
	{5, 2182.6470, -2276.5984, 13.5337, 0, 0, true, true},
	{6, 2201.7083, -1697.3547, 13.6818, 0, 0, true, false},
	{7, -2042.7015, -92.3698, 35.1718, 0, 0, true, false},
	{8, -1077.7568, -2305.7173, 52.3192, 0, 0, true, true},
	{9, 1249.2120, -1819.5248, 13.4101, 0, 0, true, false},
	{10, 1483.4178, -1743.8053, 13.5469, 0, 0, true, false},
	{11, 1420.9441, -1724.0057, 30.7422, 0, 0, true, true},
	{12, 82.1025, 1920.3364, 17.6807, 0, 0, true, true},
	{13, 1672.6022, 2262.3828, 10.8203, 0, 0, true, true},
	{14, 1359.0708, -1278.9153, 13.3582, 0, 0, true, true},
	{15, -1336.3948, 466.9529, 7.1875, 0, 0, true, true},
	{16, 320.1389, 1952.5820, 17.6406, 0, 0, true, true},
	{17, 1630.3284, -1150.3087, 24.0703, 0, 0, true, true},
	{18, 1959.5488, -2180.7593, 13.5469, 0, 0, true, true},
	{19, 2424.8781738281, -769.12707519531, 1421.9255371094, 0, 0, true, true},
	{20, 1450.6117, -2467.6792, 13.5547, 0, 0, true, true},
	{21, 519.5347, -1814.1448, 6.5781, 0, 0, true, true}
};

// Admin teleport list: rows of the table; returns true when the list item was a table row
stock AdminTeleport_Go(playerid, listitem)
{
	for(new i = 0; i < sizeof g_admin_tele; i++)
	{
		if(g_admin_tele[i][tlItem] != listitem)
		{
			continue;
		}

		if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		{
			SetVehiclePos(GetPlayerVehicleID(playerid), g_admin_tele[i][tlX], g_admin_tele[i][tlY], g_admin_tele[i][tlZ]);

			return true;
		}

		SetPlayerPos(playerid, g_admin_tele[i][tlX], g_admin_tele[i][tlY], g_admin_tele[i][tlZ]);
		SendClientMessage(playerid, COLOR_WHITE, g_admin_tele[i][tlBang] ? "Вы были телепортированы!" : "Вы были телепортированы");
		SetPlayerInterior(playerid, g_admin_tele[i][tlInterior]);
		SetPlayerVirtualWorld(playerid, g_admin_tele[i][tlWorld]);

		if(g_admin_tele[i][tlResetInt])
		{
			PlayerInfo[playerid][pInterior] = 0;
		}

		return true;
	}

	return false;
}


DialogResponse:Dlg_TeleportList(playerid, response, listitem, inputtext[])
{
	new string[512];


	if(response)
	{
		if(AdminTeleport_Go(playerid, listitem))
		{
			return 1;
		}

		switch(listitem)
		{
			case 22:
			{
				if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
				{
					new tmpcar = GetPlayerVehicleID(playerid);

					SetVehiclePos(tmpcar, 2695.5076,-1704.6638,11.8438);
				}
				else
				{
					SetPlayerPos(playerid, 2695.5076,-1704.6638,11.8438);
				}
				SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы!");
				SetPlayerInterior(playerid,0);
				SetPlayerVirtualWorld(playerid,0);
				PlayerInfo[playerid][pInterior] = 0;
				format(string, sizeof(string), "%s -> Велогонка", PlayerInfo[playerid][pName]);
				return 1;
			}

			case 23:
			{
				SetPlayerPos(playerid, 265.0579,78.0565,1004.6830);
				SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы!");
				SetPlayerInterior(playerid,6);
				return 1;
			}

			case 24:
			{
				SetPlayerPos(playerid, -219.1858,1410.8696,30.5167);
				SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы!");
				SetPlayerInterior(playerid,18);
				SetPlayerVirtualWorld(playerid, 1);
				return 1;
			}
		}
	}
	else
	{
		return 1;
	}

	return 1;
}
