// dialogs: auth
#if defined _RLS_DLG_AUTH_INC
	#endinput
#endif
#define _RLS_DLG_AUTH_INC

DialogResponse:Dlg_ChangeNick(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response==1)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_ChangeNick,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Смена пароля","    Введите Ваш новый пароль к игровому аккаунту     ","Принять","");
		if(!Auth_BeginChange(playerid, inputtext, AUTH_CHANGE_NICK)) return Dialog_Open(playerid, Dialog:Dlg_ChangeNick,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Смена пароля","    Введите Ваш новый пароль к игровому аккаунту (6-64 символа)     ","Принять","");
		return 1;
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_ChangeNick,
			DIALOG_STYLE:DIALOG_STYLE_INPUT,
			"Смена пароля",
			"    Введите Ваш новый пароль к игровому аккаунту     ",
			"Принять",
			""
		);
		return 1;
	}

}


DialogResponse:Dlg_AuthLogin(playerid, response, listitem, inputtext[])
{
	new string[512];

	printf("[auth] login dialog: player %i, response %i", playerid, response); // audit auth trace

	Dialog_Sanitize(inputtext);


	if(response)
	{
		if(!strlen(inputtext))
		{
			format(
				string,
				256,
				"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Этот аккаунт зарегистрирован\n\nЛогин: %s\nВведите пароль:\n______________________________________",
				PlayerInfo[playerid][pName]
			);
			Dialog_Open(playerid, Dialog:Dlg_AuthLogin,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Авторизация",string,"Войти","Отмена");
			return 1;
		}
		if(!Auth_BeginLogin(playerid, inputtext)) return 1;
	}
	else
	{
		DelayKick(playerid);
	}

	return 1;
}


DialogResponse:Dlg_EmailInput(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_EmailInput,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Электронная почта","Введите Ваш действующий E-Mail адрес электронной почты","Далее >>","");
		new email;

		email = strval(inputtext);

		Acc_SetEmail(playerid, inputtext); // audit mysql
		PlayerInfo[playerid][pEmail] = email;
		Encrypt(PlayerInfo[playerid][pEmail]);

		Dialog_Open(
			playerid,
			Dialog:Dlg_InviteInput,
			DIALOG_STYLE:DIALOG_STYLE_INPUT,
			"Приглашение",
			"Введите ник игрока, который пригласил Вас на сервер",
			"Далее >>",
			"Пропуск"
		);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_RegisterRules(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		PEfir[playerid] = 999; Pefir[playerid] = 0;
		static rulesdialogg[1000];

		format(rulesdialogg,sizeof(rulesdialogg), "%s%s%s%s%s%s%s%s%s%s%s%s%s",
			RulesMSGG[0],RulesMSGG[1],RulesMSGG[2],RulesMSGG[3],RulesMSGG[4],RulesMSGG[5],RulesMSGG[6],RulesMSGG[7],RulesMSGG[8],RulesMSGG[9],RulesMSGG[10],RulesMSGG[11],RulesMSGG[12]);
		Dialog_Open(playerid, Dialog:Dlg_ServerRules,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Правила сервера Samp Role Play", rulesdialogg, "Далее >>", "");
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_ServerRules(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_EmailInput,
			DIALOG_STYLE:DIALOG_STYLE_INPUT,
			"Электронная почта",
			"Введите Ваш действующий E-Mail адрес электронной почты",
			"Далее >>",
			""
		);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_AuthRegister(playerid, response, listitem, inputtext[])
{
	new string[512];

	printf("[auth] register dialog: player %i, response %i", playerid, response); // audit auth trace


	Dialog_Sanitize(inputtext);


	if(response)
	{
		if(!strlen(inputtext))
		{
			format(
				string,
				256,
				"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Регистрация нового персонажа\n\nЛогин: %s\nВведите пароль:\n______________________________________",
				PlayerInfo[playerid][pName]
			);
			Dialog_Open(playerid, Dialog:Dlg_AuthRegister,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Регистрация",string,"Готово","Отмена");
			return 1;
		}
		if(!Auth_BeginRegister(playerid, inputtext))
		{
			format(
				string,
				256,
				"{FFFFFF}______________________________________\n\n  Добро пожаловать на Samp Role Play\n       Регистрация нового персонажа\n\nЛогин: %s\nВведите пароль (6-64 символа):\n______________________________________",
				PlayerInfo[playerid][pName]
			);
			Dialog_Open(playerid, Dialog:Dlg_AuthRegister,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Регистрация",string,"Готово","Отмена");
			return 1;
		}
		return 1;
	}
	else
	{
		DelayKick(playerid);
	}


	return 1;
}

// ------------------------------------ [ Парень ] -------------------------------------------------//Язык
DialogResponse:Dlg_LoginSplash(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new rand = random(sizeof(gInviteSpawns));

		SetPlayerPos(playerid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]); // Warp the player
		SetPlayerFacingAngle(playerid, gInviteSpawns[rand][3]);
		SetPlayerCameraPos(playerid,gInviteSpawns[rand][0] + 3, gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		SetPlayerCameraLookAt(playerid,gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		PlayerInfo[playerid][pSex] = 1;//Парень
		PlayerInfo[playerid][pTutorial] = 0;
		PlayerInfo[playerid][pSkin] = 230;
		PlayerInfo[playerid][pModel] = 230;
		PlayerInfo[playerid][pMember] = 0;
		PlayerInfo[playerid][pLeader] = 0;
		PlayerInfo[playerid][pRank] = 1;
		SetPlayerInterior(playerid,5);
		ShowMenuForPlayer(bomj[0],playerid);
		ChosenSkin[playerid] = 230;
		tutorialTime[playerid] = 0;
		gOoc[playerid] = 0; gFam[playerid] = 0;
		TogglePlayerControllable(playerid, false);
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Вверх,вниз' (W,S по умолчанию)");
		SetPlayerSkin(playerid,PlayerInfo[playerid][pSkin]);
		SelectChar[playerid] = 255;
		SelectCharPlace[playerid] = 1;
		PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
		new skin =2 + random(100);

		SetPlayerVirtualWorld(playerid,skin);
		return 1;
	}
	else//------------------------------------ [ Девушкай ] -------------------------------------------------
	{
		new rand = random(sizeof(gInviteSpawns));

		SetPlayerPos(playerid, gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]); // Warp the player
		SetPlayerFacingAngle(playerid, gInviteSpawns[rand][3]);
		SetPlayerCameraPos(playerid,gInviteSpawns[rand][0] + 3, gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		SetPlayerCameraLookAt(playerid,gInviteSpawns[rand][0], gInviteSpawns[rand][1], gInviteSpawns[rand][2]);
		PlayerInfo[playerid][pSex] = 2;
		PlayerInfo[playerid][pTutorial] = 0;
		PlayerInfo[playerid][pSkin] = 90;
		PlayerInfo[playerid][pModel] = 90;
		PlayerInfo[playerid][pMember] = 0;
		PlayerInfo[playerid][pLeader] = 0;
		PlayerInfo[playerid][pRank] = 1;
		ChosenSkin[playerid] = 90;
		SetPlayerInterior(playerid,5);
		ShowMenuForPlayer(bomj[1],playerid);
		tutorialTime[playerid] = 0;
		gOoc[playerid] = 0; gFam[playerid] = 0;
		TogglePlayerControllable(playerid, false);
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Быстрый бег' (пробел по умолчанию)");
		SendClientMessage(playerid, COLOR_REDD, "Используйте клавишу 'Вверх,вниз' (W,S по умолчанию)");
		SetPlayerSkin(playerid,PlayerInfo[playerid][pSkin]);
		SelectChar[playerid] = 255;
		SelectCharPlace[playerid] = 1;
		PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
		new skin =2 + random(100);

		SetPlayerVirtualWorld(playerid,skin);
		return 1;
	}

}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_SecurityKey(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_SecurityKey,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Ключ безопасности","Введите Ваш новый ключ безопасности","Ок","<< Назад");
		if(!Auth_BeginSecretSet(playerid, AUTH_SECRET_IPKEY, inputtext)) return Dialog_Open(playerid, Dialog:Dlg_SecurityKey,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Ключ безопасности","Введите Ваш новый ключ безопасности (4-32 символа)","Ок","<< Назад"); // audit bcrypt
		return 1;
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}

}


DialogResponse:Dlg_ChangePassword(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext)) return  Dialog_Open(playerid, Dialog:Dlg_ChangePassword,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Смена пароля","Чтобы не подвергнуть аккаунт взлому, рекомендуем придумать трудный пароль.\nСодержащий набор букв и цифр","Сменить","<< Назад");
		if(!Auth_BeginChange(playerid, inputtext, AUTH_CHANGE_MENU)) return Dialog_Open(playerid, Dialog:Dlg_ChangePassword,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Смена пароля","Чтобы не подвергнуть аккаунт взлому, рекомендуем придумать трудный пароль.\nСодержащий набор букв и цифр (6-64 символа)","Сменить","<< Назад");
		return 1;
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}

}


DialogResponse:Dlg_SecurityMenu(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(listitem == 0)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_ChangePassword,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Смена пароля",
				"Чтобы не подвергнуть аккаунт взлому, рекомендуем придумать трудный пароль.\nСодержащий набор букв и цифр",
				"Сменить",
				"<< Назад"
			);
			return 1;
		}
		if(listitem == 1)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_InfoOnly,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"INFO",
				"Рекомендуем использовать трудный пароль, содержащий набор букв и цифр.\n- Никогда не разглашайте свой пароль другим людям/знакомым.\n- Не используйте свой пароль на сторонних серверах, это может вызвать взлом вашего аккаунта",
				"Ок",
				""
			);
			return 1;
		}
		if(listitem == 2)
		{
			if(PlayerInfo[playerid][pIpCheck] == 1)
			{
				PlayerInfo[playerid][pIpCheck] = 0;
				SendClientMessage(playerid, COLOR_WHITE, "Проверка по IP адресу отключена");
				return 1;
			}
			PlayerInfo[playerid][pIpCheck] = 1;
			SendClientMessage(playerid, COLOR_WHITE, "Проверка по IP адресу включена!");
			return 1;
		}
		if(listitem == 3)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_SecurityKey,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Ключ безопасности",
				"Введите Ваш новый ключ безопасности",
				"Ок",
				"<< Назад"
			);
			return 1;
		}
		if(listitem == 4)
		{
			//----------
			new vdata = PlayerInfo[playerid][pLastLoginDay];
			new vmes = PlayerInfo[playerid][pLastLoginMonth];
			new vchas = PlayerInfo[playerid][pLastLoginHour];
			new vminute = PlayerInfo[playerid][pLastLoginMinute];

			//-----------
			new mtext[20];

			if(vmes == 1) { mtext = "Январь"; }

			else if(vmes == 2) { mtext = "Февраль"; }

			else if(vmes == 3) { mtext = "Март"; }

			else if(vmes == 4) { mtext = "Апрель"; }

			else if(vmes == 5) { mtext = "Май"; }

			else if(vmes == 6) { mtext = "Июнь"; }

			else if(vmes == 7) { mtext = "Июль"; }

			else if(vmes == 8) { mtext = "Август"; }

			else if(vmes == 9) { mtext = "Сентябрь"; }

			else if(vmes == 10) { mtext = "Октябрь"; }

			else if(vmes == 11) { mtext = "Ноябрь"; }

			else if(vmes == 12) { mtext = "Декабрь"; }
			new playersip[256];

			GetPlayerIp(playerid,playersip,sizeof(playersip));

			{
				Acc_GetString(playerid, pLastIp, string); // audit mysql
				static coordsstring[100];
				new msg[] = "Данная система, позволяет Вам увидеть\nВремя последнего вашего Входа на сервер.\n\nИнформация обновляется при выходе\n\n{FEBC41}---------------------------------------------------\nДата: %i %s\nВремя:  %i:%i\nВаш IP адрес: %s\nПоследний IP адрес: %s\n---------------------------------------------------";

				format(coordsstring, 2000, msg, vdata,mtext,vchas,vminute,playersip,string);
				Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Информация о последнем заходе в игру",coordsstring,"Ок","");
				return 1;
			}
		}
		if(listitem == 5)
		{
			static rulesdialog[1024];

			format(rulesdialog,sizeof(rulesdialog), "%s%s%s%s%s",IPMSG[0],IPMSG[1],IPMSG[2],IPMSG[3],IPMSG[4]);
			Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"INFO",rulesdialog,"Ок","");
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


DialogResponse:Dlg_GameAccess(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				if(PlayerInfo[playerid][pWarns] == 0) return  SendClientMessage(playerid, COLOR_WHITE, "(( На вашем аккаунте нет Варнов ))");
				if(PlayerInfo[playerid][pUnwarns] == 1) return SendClientMessage(playerid, COLOR_WHITE, "(( Вы уже подавали заявку ))");

				PlayerInfo[playerid][pUnwarns] = 1;
				PlayerInfo[playerid][pUnwarnTime] = 0;
				SendClientMessage(playerid, COLOR_GREEN, "(( Варн автоматически снимется через 10 часов игры на сервере ))");

				format(
					string,
					256,
					"- [unwarn] %s подал заявку | ID %i | Лвл: %i | Варны: %i",
					PlayerInfo[playerid][pName],
					playerid,
					PlayerInfo[playerid][pLevel],
					PlayerInfo[playerid][pWarns]
				);
				Broadcast_Admin(COLOR_LIGHTRED,string,1);
				return 1;
			}

			case 1:
			{
				if( unban[playerid] == 1) return 	 SendClientMessage(playerid, COLOR_WHITE, "(( Вы уже подавали заявку ))");
				Dialog_Open(
					playerid,
					Dialog:Dlg_UnbanRequest,
					DIALOG_STYLE:DIALOG_STYLE_INPUT,
					"Подача заявки на снятие бана",
					"Введите имя_фамилия аккаунта ( латиницей), с которого Вы хотите снять бан",
					"Ок",
					"Отмена"
				);
				unban[playerid] = 1;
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


DialogResponse:Dlg_UnbanRequest(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_UnbanRequest,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача заявки на снятие бана","Введите имя_фамилия аккаунта ( латиницей), с которого Вы хотите снять бан","Ок","Отмена");
		NameCheck_Begin(playerid, playerid, inputtext, NAMECHK_UNBAN);

		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_NickChangeRequest(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext)) return Dialog_Open(playerid, Dialog:Dlg_NickChangeRequest,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Подача заявки на смену ника","Ваш ник должен подходить формату Имя_Фамилия\nВ ином случае Вам будет отказано в смене ника","Сменить","Отмена");
		NameCheck_Begin(playerid, playerid, inputtext, NAMECHK_NICKREQ);

		return 1;
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}

}


DialogResponse:Dlg_AdminPin(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(PlayerInfo[playerid][pAdmin] <= 0) return SendClientMessage(playerid, COLOR_GREY, "Вы не администратор!");
		if(!strlen(inputtext))
		{
			Auth_ShowPinDialog(playerid);
			return 1;
		}
		if(g_auth_busy[playerid]) return 1;
		if(!g_acc_pin_hash[playerid][0])
		{
			if(!Auth_BeginSecretSet(playerid, AUTH_SECRET_PIN, inputtext)) Auth_ShowPinDialog(playerid); // audit bcrypt: first PIN of this admin
			return 1;
		}
		Auth_BeginSecretCheck(playerid, AUTH_SECRET_PIN, inputtext); // audit bcrypt: wrong PIN kicks in Auth_OnSecretVerify
		return 1;
	}
	else
	{
		return 1;
	}

}
