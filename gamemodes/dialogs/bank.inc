// dialogs: bank
#if defined _RLS_DLG_BANK_INC
	#endinput
#endif
#define _RLS_DLG_BANK_INC

DialogResponse:Dlg_BankMenu(playerid, response, listitem, inputtext[])
{
	new string[512];


	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				format(string,sizeof(string), "Баланс вашего счёта: %i вирт\nВведите нужную вам сумму", PlayerInfo[playerid][pBank]);
				Dialog_Open(playerid, Dialog:Dlg_BankWithdraw,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Снятие со счёта",string,"Ок","<< Назад");
				return 1;
			}

			case 1:
			{
				format(string,sizeof(string), "Баланс вашего счёта: %i вирт\nВведите нужную вам сумму", PlayerInfo[playerid][pBank]);
				Dialog_Open(playerid, Dialog:Dlg_BankDeposit,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Положить на счёт",string,"Ок","<< Назад");
				return 1;
			}

			case 2:
			{
				format(string, sizeof(string), "- Имя: %s\n- Счёт в банке: %i вирт", PlayerInfo[playerid][pName], PlayerInfo[playerid][pBank]);
				Dialog_Open(playerid, Dialog:Dlg_BankInfo, DIALOG_STYLE:DIALOG_STYLE_LIST, "Информация", string, "Выбрать", "<< Назад");
				return 1;
			}

			case 3:
			{
				if(PlayerInfo[playerid][pBusinessKey] == NO_BUSINESS) return SendClientMessage(playerid, COLOR_GREY, "Вы не бизнесмен!");
				Dialog_Open(
					playerid,
					Dialog:Dlg_BizTransfer,
					DIALOG_STYLE:DIALOG_STYLE_INPUT,
					"Перевод на счёт бизнеса",
					"Введите сумму, которую вы хотите перевести",
					"Ok",
					"Отмена"
				);
				return 1;
			}

			case 4:
			{
				if(PlayerInfo[playerid][pHouseCash] <=0) return	SendClientMessage(playerid, COLOR_GRAD1, "Нет денег за ваш дом");
				if(!PlayerToPoint(10.0,playerid,2307.6211,-15.7828,26.7496)) return SendClientMessage(playerid, COLOR_WHITE, "Вы не в банке");
				Cash_Add(playerid, PlayerInfo[playerid][pHouseCash]);
				SendClientMessage(playerid, COLOR_WHITE, "Вам возвращены %i вирт за ваш дом", PlayerInfo[playerid][pHouseCash]);
				PlayerInfo[playerid][pHouseCash] = 0;
				PlayerInfo[playerid][pText] = 0;
				return 1;
			}
		}
	}
	else
	{
		GameTextForPlayer(playerid, "~g~Good Luck", 1000, 1);
		return 1;
	}

	return 1;
}


DialogResponse:Dlg_BankDeposit(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new summa;

		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "Баланс вашего счёта: %i вирт.\nВведите нужную вам сумму", PlayerInfo[playerid][pBank]);
			Dialog_Open(playerid, Dialog:Dlg_BankDeposit,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Положить на счёт",string,"Ок","Отмена");
			return 1;
		}
		summa = strval(inputtext);

		if(PlayerInfo[playerid][pCash] < summa) return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
		if(summa < 1 || summa > 1000000) { SendClientMessage(playerid, COLOR_GREY, "Нельзя положить больше 1000000 вирт!"); return 1; }
		Cash_Add(playerid, -(summa));
		SendClientMessage(playerid, COLOR_YELLOW2, "Возьмите пожалуйста Ваш чек");
		PlayerInfo[playerid][pBank] += summa;
		SendClientMessage(playerid, COLOR_WHITE, "Положено на счёт: %i вирт",summa);
		SendClientMessage(playerid, COLOR_GRAD6, "");
		SendClientMessage(playerid, COLOR_WHITE, "Новый баланс: %i вирт", PlayerInfo[playerid][pBank]);
		SendClientMessage(playerid, COLOR_YELLOW2, "Возьмите пожалуйста Ваш чек");
		return 1;
	}
	else
	{
		new listitems[] = "[1] Снять со счёта\n[2] Положить на счёт\n[3] Информация о клиенте\n[4] Перевести на счёт бизнеса\n[5] Забрать деньги за дом";

		Dialog_Open(playerid, Dialog:Dlg_BankMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Банковские услуги", listitems, "Выбрать", "Закрыть");
		return 1;
	}

}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_BankInfo(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			new listitems[] = "[1] Снять со счёта\n[2] Положить на счёт\n[3] Информация\n[4] Пополнить счёт бизнеса\n[5] Забрать деньги за дом";

			Dialog_Open(playerid, Dialog:Dlg_BankMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Банковские услуги", listitems, "Выбрать", "Закрыть");
			return 1;
		}
	}
	else
	{
		new listitems[] = "[1] Снять со счёта\n[2] Положить на счёт\n[3] Информация\n[4] Пополнить счёт бизнеса\n[5] Забрать деньги за дом";

		Dialog_Open(playerid, Dialog:Dlg_BankMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Банковские услуги", listitems, "Выбрать", "Закрыть");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_BankWithdraw(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new summa;

		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "Баланс вашего счёта: %i вирт\nВведите нужную вам сумму", PlayerInfo[playerid][pBank]);
			Dialog_Open(playerid, Dialog:Dlg_BankWithdraw,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Снятие со счёта",string,"Ок","<< Назад");
			return 1;
		}
		summa = strval(inputtext);

		if(PlayerInfo[playerid][pBank] < summa) return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
		if(summa < 1 || summa > 1000000) { SendClientMessage(playerid, COLOR_GREY, "Нельзя снять более 1000000!"); return 1; }
		Cash_Add(playerid, summa);
		SendClientMessage(playerid, COLOR_YELLOW2, "Возьмите пожалуйста Ваш чек");
		PlayerInfo[playerid][pBank] -= summa;
		SendClientMessage(playerid, COLOR_GRAD4, "Снято со счёта: %i вирт",summa);
		SendClientMessage(playerid, COLOR_GRAD6, "");
		SendClientMessage(playerid, 0xFEBC41AA, "Новый баланс: %i вирт", PlayerInfo[playerid][pBank]);
		SendClientMessage(playerid, COLOR_YELLOW2, "Возьмите пожалуйста Ваш чек");
		return 1;
	}
	else
	{
		new listitems[] = "[1] Снять со счёта\n[2] Положить на счёт\n[3] Информация\n[4] Пополнить счёт бизнеса\n[5] Забрать деньги за дом";

		Dialog_Open(playerid, Dialog:Dlg_BankMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Банковские услуги", listitems, "Выбрать", "Закрыть");
		return 1;
	}

}


DialogResponse:Dlg_PaymentTerminal(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				format(string,sizeof(string), "Баланс вашего счёта: %i вирт", PlayerInfo[playerid][pBank]);
				Dialog_Open(
					playerid,
					Dialog:Dlg_AtmList,
					DIALOG_STYLE:DIALOG_STYLE_LIST,
					string,
					" - 500$\n - 1000$\n - 5000$\n - 10000$\n - 20000$\n - 50000$\n - 100000$",
					"Ок",
					"<< Назад"
				);
				return 1;
			}

			case 1:
			{

				format(string,sizeof(string), "{FFFFFF}Чек:\nКлиент: %s\n\tБаланс: %i вирт",PlayerInfo[playerid][pName], PlayerInfo[playerid][pBank]);
				Dialog_Open(playerid, Dialog:Dlg_AtmBox,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Банкомат",string,"<< Назад","");
				return 1;
			}

			case 2:
			{
				if(PlayerInfo[playerid][pHouseKey] == NO_HOUSE) return SendClientMessage(playerid, COLOR_GREY, "Вы не имеете недвижимость");
				new house = PlayerInfo[playerid][pHouseKey];

				format(
					string,
					sizeof(string),
					"Квартирный счёт: %i вирт\nВведите сумму, которую вы хотите положить на счёт вашей квартиры",
					HouseInfo[house][hTakings]
				);
				Dialog_Open(playerid, Dialog:Dlg_FlatBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Квартирный счёт",string,"Ок","Отмена");
				return 1;
			}

			case 3:
			{
				format(
					string,
					sizeof(string),
					"На счету вашего телефона: %i вирт\nВведите сумму, которую вы хотите положить на телефон",
					PlayerInfo[playerid][pPhoneBalance]
				);
				Dialog_Open(playerid, Dialog:Dlg_TelecomBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Samp Telecom",string,"Ок","Отмена");
				return 1;
			}

			case 4:
			{
				format(string,sizeof(string), "- LS NEWS [ %i вирт]\n- SF NEWS [ %i  вирт]\n- LV NEWS [ %i вирт]",addd[0],addd[1],addd[2]);
				Dialog_Open(playerid, Dialog:Dlg_NewsStationMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выберите новости", string, "Далее >>", "<< Назад");
				return 1;
			}

			case 5: Dialog_Open(playerid, Dialog:Dlg_AdBoard,DIALOG_STYLE:0,"Объявления:",ChatText,"Ок","<< Назад");
			case 6:
			{
				static rulesdialog[1024];

				format(
					rulesdialog,
					sizeof(rulesdialog),
					"%s%s%s%s%s%s%s%s",
					ReklMSG[0],
					ReklMSG[1],
					ReklMSG[2],
					ReklMSG[3],
					ReklMSG[4],
					ReklMSG[5],
					ReklMSG[6],
					ReklMSG[7]
				);
				Dialog_Open(playerid, Dialog:Dlg_InfoOnly,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Банкомат: Объявления",rulesdialog,"Ок","");
			}
		}
	}
	else
	{
		GameTextForPlayer(playerid, "~g~Good Luck", 1000, 1);
		return 1;
	}

	return 1;
}


DialogResponse:Dlg_AtmList(playerid, response, listitem, inputtext[])
{
	new money;
	new string[512];

	if(response)
	{
		if(listitem == 0) { money = 500; }

		else if(listitem == 1) { money = 1000; }

		else if(listitem == 2) { money = 5000; }

		else if(listitem == 3) { money = 10000; }

		else if(listitem == 4) { money = 20000; }

		else if(listitem == 5) { money = 50000; }

		else if(listitem == 6) { money = 100000; }
		if(money > PlayerInfo[playerid][pBank])
		{
			Dialog_Open(playerid, Dialog:Dlg_InfoOnly, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Банкомат", "На вашем счету недостаточно денег!", "<< Назад", "");
			return 1;
		}
		Cash_Add(playerid, money);
		PlayerInfo[playerid][pBank] = PlayerInfo[playerid][pBank]-money;
		SendClientMessage(playerid, 0x6495EDFF, "Вы сняли со счёта: %i вирт. Остаток: %i вирт", money,PlayerInfo[playerid][pBank]);
		format(string, sizeof(string), "~b~+%i", money);
		GameTextForPlayer(playerid, string, 3000, 1);
		return 1;
	}
	else
	{
		new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

		Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");
		return 1;
	}

}


DialogResponse:Dlg_AtmBox(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new listitems[] = "- Снять наличные\n- Баланс\n- Домашний счёт\n- Оплата сотовой связи\n- Подать объявление\n- Отправить объявления по банкоматам\n- INFO";

		Dialog_Open(playerid, Dialog:Dlg_PaymentTerminal, DIALOG_STYLE:DIALOG_STYLE_LIST, "Терминал приёма платежей", listitems, "Далее >>", "Выход");
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_TelecomBill(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(
				string,
				sizeof(string),
				"На счету вашего телефона: %i вирт\nВведите сумму, которую вы хотите положить на телефон",
				PlayerInfo[playerid][pPhoneBalance]
			);
			Dialog_Open(playerid, Dialog:Dlg_TelecomBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Samp Telecom",string,"Ок","Отмена");
			return 1;
		}
		new moneys;

		moneys = strval(inputtext);

		if(moneys < 1 || moneys > 15000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма - 1, максимальная - 15000!");
			format(
				string,
				sizeof(string),
				"На счету вашего телефона: %i вирт\nВведите сумму, которую вы хотите положить на телефон",
				PlayerInfo[playerid][pPhoneBalance]
			);
			Dialog_Open(playerid, Dialog:Dlg_TelecomBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Приём платежей",string,"Ок","Отмена");
			return 1;
		}
		if(PlayerInfo[playerid][pCash] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
		if(PlayerInfo[playerid][pPhoneBalance] >= 5000) return	SendClientMessage(playerid, COLOR_GRAD1, "Ваш баланс более 5000 вирт, платёж не возможен!");
		Cash_Add(playerid, -(moneys));
		PlayerInfo[playerid][pPhoneBalance] +=moneys;
		SendClientMessage(playerid, COLOR_YELLOW2, "Пожалуйста возьми Ваш чек");
		SendClientMessage(playerid, COLOR_WHITE, "- Сумма к оплате %i вирт", moneys);
		SendClientMessage(playerid, COLOR_WHITE, "- Ваш запрос принят, ожидайте поступления денежных средств");
		SendClientMessage(playerid, COLOR_YELLOW2, "Пожалуйста возьми Ваш чек");
		SendClientMessage(playerid, COLOR_YELLOW, "SMS: Ваш баланс пополнен на сумму %i вирт. Отправитель: Samp Telecom", moneys);
		format(string,sizeof(string), "кладёт на счёт телефона");
		SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_FlatBill(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pHouseKey];

		if(bouse < 0 || bouse >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "Введите сумму, которую вы хотите положить на счёт квартиры");
			Dialog_Open(playerid, Dialog:Dlg_FlatBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Квартирный счёт",string,"Ок","Отмена");
			return 1;
		}
		new moneys;

		moneys = strval(inputtext);

		if(moneys < 1 || moneys > 100000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма перевода - 1, максимальная - 100000!");
			format(string,sizeof(string), "Введите сумму, которую вы хотите положить на счёт квартиры");
			Dialog_Open(playerid, Dialog:Dlg_FlatBill,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Квартирный счёт",string,"Ок","Отмена");
			return 1;
		}
		if(PlayerInfo[playerid][pBank] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег на вашем банковском счету!");
		PlayerInfo[playerid][pBank] -= moneys;
		HouseInfo[bouse][hTakings] +=moneys;
		SendClientMessage(playerid, 0x6495EDFF, "Вы положили на счёт Вашей квартиры %i вирт. Квартирный счёт: %i вирт", moneys,HouseInfo[bouse][hTakings]);
		format(string,sizeof(string), "кладёт на счёт квартиры");
		SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_MoneyTransfer(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(!IsPlayerConnected(TranPlayer[playerid]))
	{
		if(response)
		{
			SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Игрок не найден!");
		}

		return 1;
	}

	if(response)
	{
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "Введите сумму которую вы хотите передать\n%s'у.", PlayerInfo[TranPlayer[playerid]][pName]);
			Dialog_Open(playerid, Dialog:Dlg_MoneyTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Денежный перевод",string,"Ок","Cancel");
			return 1;
		}
		new moneys;

		moneys = strval(inputtext);

		if(moneys < 1 || moneys > 100000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма перевода: 1, Максимальная: 100000!");
			format(string,sizeof(string), "Введите сумму которую вы хотите передать\n%s'у.", PlayerInfo[TranPlayer[playerid]][pName]);
			Dialog_Open(playerid, Dialog:Dlg_MoneyTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Денежный перевод",string,"Ок","Cancel");
			return 1;
		}
		if(PlayerInfo[playerid][pBank] < moneys) return SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
		if(IsPlayerConnected(TranPlayer[playerid]))
		{
			PlayerInfo[playerid][pBank] -= moneys;
			PlayerInfo[TranPlayer[playerid]][pBank] += moneys;
			SendClientMessage(
				TranPlayer[playerid],
				COLOR_YELLOW,
				"SMS: %s перевёл вам сумму %i вирт на ваш банковский счёт. Отправитель: Банк Штата",
				PlayerInfo[playerid][pName],
				moneys
			);
			SendClientMessage(playerid, COLOR_YELLOW2, "Вы перевели игроку %s сумму %i вирт", PlayerInfo[TranPlayer[playerid]][pName], moneys);
			format(string,sizeof(string), "переводит деньги");
			SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
			format(
				string,
				sizeof(string),
				"[BANK]- [1] Nick %s Peredal = %i | [2] Nick: %s Poluchil =%i",
				PlayerInfo[playerid][pName],
				moneys,
				PlayerInfo[TranPlayer[playerid]][pName],
				moneys
			);
			Log_Pay(string);
			TranPlayer[playerid] = 999; // reset after the log line: it still needs the receiver
			return 1;
		}
		else
		{
			Dialog_Open(playerid, Dialog:Dlg_MoneyTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Неверный ID/Ник игрока","Введите ID/Ник игрока","Ок","Cancel");
			return 1;
		}
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_MoneyDump(playerid, response, listitem, inputtext[])
{
	Dialog_Sanitize(inputtext);

	if(response)//Если нажал на Левую кнопку
	{
		new moneys;

		moneys = strval(inputtext);

		if(moneys > 999999999 || moneys < 0) return  SendClientMessage(playerid, COLOR_RED, "Неверная сумма");
		if(PlayerInfo[playerid][pCash] < moneys) return   SendClientMessage(playerid, COLOR_GRAD1, "У Вас нет столько денег");
		Cash_Add(playerid, -(moneys));
		return 1;
	}
	else
	{
		new listitems[] = "{D1DBD0}[1] Команды сервера\n{FEBC41}[2] Статистика персонажа\n{D1DBD0}[3] Репорт\n{D1DBD0}[4] Правила\n{D1DBD0}[5] Настройки\n{D1DBD0}[6] Слив денег\n{D1DBD0}[7] Безопасность\n{D1DBD0}[8] Доступ к игре\n{D1DBD0}[9] Донат";

		Dialog_Open(playerid, Dialog:Dlg_PersonalMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Личное меню", listitems, "Выбрать", "Отмена");
		return 1;
	}

}
