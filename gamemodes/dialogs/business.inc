// dialogs: business
#if defined _RLS_DLG_BUSINESS_INC
	#endinput
#endif
#define _RLS_DLG_BUSINESS_INC

// Goods of the 24/7 store: the price is the business price x the multiplier
static const g_store_mult[] = {1, 2, 3, 4, 5, 6, 7, 8};

DialogResponse:Dlg_Store247Menu(playerid, response, listitem, inputtext[])
{
	if (!response || listitem < 0 || listitem >= sizeof g_store_mult)
	{
		return 1;
	}

	// the store the player stands in
	new h = -1;

	for (new b = 0; b < sizeof(BizzInfo); b++)
	{
		if (PlayerToPoint(3, playerid, BizzInfo[b][bBarX], BizzInfo[b][bBarY], BizzInfo[b][bBarZ]))
		{
			h = b;

			break;
		}
	}

	if (h == -1)
	{
		return 1;
	}

	new price = BizzInfo[h][bPrice] * g_store_mult[listitem];

	if (BizzInfo[h][bProducts] <= 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "Нет продуктов");

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < price)
	{
		SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");

		return 1;
	}

	new house = PlayerInfo[playerid][pHouseKey];

	// medkits are stored in the player's house
	if (listitem == 3 && (house < 0 || house >= sizeof(HouseInfo)))
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
	}

	BizzInfo[h][bTill2] += price;
	BizzInfo[h][bProducts] -= 100;
	Cash_Add(playerid, -price);

	switch (listitem)
	{
		case 0:
		{
			new phone = 1000 + random(8999); // 1000..9999
			PlayerInfo[playerid][pPhoneNumber] = phone;
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили новый номер телефона. Ваш новый номер: %i", phone);
		}
		case 1:
		{
			SendClientMessage(playerid, 0x6495EDFF,"Вы купили телефонную книгу. Теперь вы можете узнать номер любого человека!");
			SendClientMessage(playerid, COLOR_WHITE, "Введите: /number <id/name>.");
		}
		case 2:
		{
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили Справочник /directory!");
			PlayerInfo[playerid][pDirectory] = 1;
		}
		case 3:
		{
			HouseInfo[house][hHealth] += 5;
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили в квартиру 5 аптечек");
		}
		case 4:
		{
			GivePlayerWeapon(playerid, WEAPON:43, 10);
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили фотоаппарат");
		}
		case 5:
		{
			GivePlayerWeapon(playerid, WEAPON:14, 1);
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили цветы");
		}
		case 6:
		{
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили презерватив");
		}
		case 7:
		{
			SendClientMessage(playerid, COLOR_BLUE, "Вы купили перцовый балончик");
		}
	}

	return 1;
}

enum E_PIZZA_ITEM
{
	piItem,
	piMultiplier, // price = business price x multiplier
	piHeal,
	Float:piAnimSpeed,
	piSkillGain, // fighting skills gained
	piBubble[32]
}

static const g_pizza_items[][E_PIZZA_ITEM] =
{
	{0, 1, 20, 4.0, 0, "съела(а) маленькую пиццу"},
	{1, 2, 5, 3.0, 0, "съела(а) пиццу с грибами"},
	{2, 3, 25, 3.0, 0, "съела(а) пиццу с сыром"},
	{3, 4, 30, 4.0, 50, "съела(а) большую пиццу"},
	{4, 5, 35, 4.0, 0, "съела(а) пиццу с ветчиной"},
	{5, 6, 20, 4.0, 0, "съела(а) пиццу с мясом"}
};

DialogResponse:Dlg_PizzaMenu(playerid, response, listitem, inputtext[])
{
	if (!response || listitem < 0 || listitem >= sizeof g_pizza_items)
	{
		return 1;
	}

	// the pizzeria the player stands in
	new h = -1;

	for (new b = 0; b < sizeof(BizzInfo); b++)
	{
		if (PlayerToPoint(3, playerid, BizzInfo[b][bBarX], BizzInfo[b][bBarY], BizzInfo[b][bBarZ]))
		{
			h = b;

			break;
		}
	}

	if (h == -1)
	{
		return 1;
	}

	new price = BizzInfo[h][bPrice] * g_pizza_items[listitem][piMultiplier];
	new Float:health;

	if (BizzInfo[h][bProducts] <= 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "Нет продуктов");

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < price)
	{
		SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");

		return 1;
	}

	GetPlayerHealth(playerid, health);
	SetPlayerHealth(playerid, health + float(g_pizza_items[listitem][piHeal]));
	PlayerInfo[playerid][pHP] += g_pizza_items[listitem][piHeal];
	BizzInfo[h][bTill2] += price;
	BizzInfo[h][bProducts] -= 100;
	Cash_Add(playerid, -price);
	SetPlayerChatBubble(playerid, g_pizza_items[listitem][piBubble], COLOR_PURPLE, 30.0, 10000);
	ApplyAnimation(playerid, "FOOD", "EAT_Burger", g_pizza_items[listitem][piAnimSpeed], false, false, false, false, 0, FORCE_SYNC:1);

	if (g_pizza_items[listitem][piSkillGain] > 0)
	{
		PlayerInfo[playerid][pKungFuSkill] += g_pizza_items[listitem][piSkillGain];
		PlayerInfo[playerid][pBoxSkill] += g_pizza_items[listitem][piSkillGain];
	}

	return 1;
}

enum E_BAR_ITEM
{
	biItem,
	biMultiplier, // price = business price x multiplier
	biHeal,
	bool:biAlcohol,
	biSkillLoss, // fighting skills lost per drink
	biBubble[32]
}

static const g_bar_items[][E_BAR_ITEM] =
{
	{0, 1, 5, false, 0, "выпил(а) воды"},
	{1, 2, 5, false, 0, "выпил(а) соды"},
	{2, 3, 5, false, 0, "выпил(а) кока - колы"},
	{3, 4, 10, true, 50, "выпил(а) бутылку пива"},
	{4, 5, 15, true, 0, "выпил(а) рюмку вина"},
	{5, 6, 20, true, 0, "выпил(а) абсент"}
};

DialogResponse:Dlg_BarMenu(playerid, response, listitem, inputtext[])
{
	if (!response || listitem < 0 || listitem >= sizeof g_bar_items)
	{
		return 1;
	}

	// the bar the player stands at
	new h = -1;

	for (new b = 0; b < sizeof(BizzInfo); b++)
	{
		if (PlayerToPoint(3, playerid, BizzInfo[b][bBarX], BizzInfo[b][bBarY], BizzInfo[b][bBarZ]))
		{
			h = b;

			break;
		}
	}

	if (h == -1)
	{
		return 1;
	}

	new price = BizzInfo[h][bPrice] * g_bar_items[listitem][biMultiplier];
	new Float:health;

	if (BizzInfo[h][bProducts] <= 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "В баре нет напитков");

		return 1;
	}

	if (PlayerInfo[playerid][pCash] < price)
	{
		SendClientMessage(playerid, COLOR_GREY, "У вас нет столько денег на руках!");

		return 1;
	}

	GetPlayerHealth(playerid, health);

	if (g_bar_items[listitem][biAlcohol])
	{
		PlayerDrunk[playerid] += 2;

		if (GetPlayerDrunkLevel(playerid) < 20000)
		{
			SetPlayerDrunkLevel(playerid, GetPlayerDrunkLevel(playerid) + 2000);
		}
	}

	SetPlayerHealth(playerid, health + float(g_bar_items[listitem][biHeal]));
	PlayerInfo[playerid][pHP] += g_bar_items[listitem][biHeal];
	BizzInfo[h][bTill2] += price;
	BizzInfo[h][bProducts] -= 100;
	Cash_Add(playerid, -price);
	SetPlayerChatBubble(playerid, g_bar_items[listitem][biBubble], COLOR_PURPLE, 30.0, 10000);
	ApplyAnimation(playerid, "BAR", "dnk_stndF_loop", 4.1, false, false, false, false, 0, FORCE_SYNC:1);

	if (g_bar_items[listitem][biSkillLoss] > 0)
	{
		PlayerInfo[playerid][pKungFuSkill] -= g_bar_items[listitem][biSkillLoss];
		PlayerInfo[playerid][pBoxSkill] -= g_bar_items[listitem][biSkillLoss];
	}

	return 1;
}

DialogResponse:Dlg_BizTransfer(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pBusinessKey];
		if(!((bouse >= 0 && bouse < sizeof(BizzInfo)) || (bouse >= 100 && bouse - 100 < sizeof(SBizzInfo)))) return SendClientMessage(playerid, COLOR_GREY, "У вас нет бизнеса!");
		if(!strlen(inputtext))return Dialog_Open(playerid, Dialog:Dlg_BizTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод денег на счёт бизнеса",string,"Ok","Отмена");
		new moneys;
		moneys = strval(inputtext);
		if(moneys < 1000 || moneys > 1000000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма 1000, максимальная - $1000000!");
			format(string,sizeof(string), "Введите сумму, которую вы хотите положить на счёт бизнеса");
			Dialog_Open(playerid, Dialog:Dlg_BizTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод денег на счёт бизнеса",string,"Ok","Отмена");
			return 1;
		}
		if(PlayerInfo[playerid][pBank] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
		if(bouse >=100)
		{
			PlayerInfo[playerid][pBank] -= moneys;
			SBizzInfo[bouse-100][sbTill] += moneys;
			SendClientMessage(playerid, 0x6495EDFF, "Вы положили на счёт Вашего бизнеса %i вирт", moneys);
			SetPlayerChatBubble(playerid,"кладёт на счёт бизнеса",COLOR_PURPLE,30.0,10000);
		}
		if(bouse < 100)
		{
			PlayerInfo[playerid][pBank] -= moneys;
			BizzInfo[bouse][bTill] += moneys;
			SendClientMessage(playerid, 0x6495EDFF, "Вы положили на счёт Вашего бизнеса %i вирт", moneys);
			SetPlayerChatBubble(playerid,"кладёт на счёт бизнеса",COLOR_PURPLE,30.0,10000);
		}
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_WorkshopDeposit(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pWorkshopKey];
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopDeposit,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод на счёт мастерской",string,"Ок","Отмена");
		}
		new moneys;
		moneys = strval(inputtext);
		if(moneys < 1 || moneys > 100000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма перевода - 1, максимальная - 100000!");
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopDeposit,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод на счёт мастерской",string,"Ок","Отмена");
			return 1;
		}
		if(PlayerInfo[playerid][pBank] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег на вашем банковском счету!");
		PlayerInfo[playerid][pBank] -= moneys;
		AvtoInfo[bouse][abTill] +=moneys;
		SendClientMessage(playerid, 0x6495EDFF, "Вы положили на счёт автомастерской %i вирт. На счету: %i вирт", moneys,AvtoInfo[bouse][abTill]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_WorkshopWithdraw(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pWorkshopKey];
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWithdraw,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Снять деньги с мастерской",string,"Ок","Отмена");
		}
		new moneys;
		moneys = strval(inputtext);
		if(moneys < 1 || moneys > 100000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма перевода - 1, максимальная - 100000!");
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWithdraw,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Снять деньги с мастерской",string,"Ок","Отмена");
			return 1;
		}
		if(AvtoInfo[bouse][abTill] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "Не достаточно денег!");
		Cash_Add(playerid, moneys);
		AvtoInfo[bouse][abTill] -=moneys;
		SendClientMessage(playerid, 0x6495EDFF, "Вы сняли со счёта автомастерской %i вирт. На счету: %i вирт", moneys,AvtoInfo[bouse][abTill]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_WorkshopWages(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pWorkshopKey];
		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWages,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Зар. плата рабочим",string,"Ок","Отмена");
		}
		new moneys;
		moneys = strval(inputtext);
		if(moneys < 1 || moneys > 5000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Не более 5000!");
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_WorkshopWages,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Зар. плата рабочим",string,"Ок","Отмена");
			return 1;
		}
		AvtoInfo[bouse][abSalary] =moneys;
		SendClientMessage(playerid, 0x6495EDFF, "Зар. плата рабочим %i вирт. На счету: %i вирт", moneys,AvtoInfo[bouse][abTill]);
		return 1;
	}
	else
	{
		return 1;
	}

}

DialogResponse:Dlg_WorkshopSell(playerid, response, listitem, inputtext[])
{
	new string[512];


	if(response)
	{
		
		if(PlayerInfo[playerid][pWorkshopKey] < 0 || PlayerInfo[playerid][pWorkshopKey] >= sizeof(AvtoInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет мастерской!");
		if(strcmp(PlayerInfo[playerid][pName], AvtoInfo[PlayerInfo[playerid][pWorkshopKey]][abOwner], true) == 0)
		{
			new bouse = PlayerInfo[playerid][pWorkshopKey];
			if (!PlayerToPoint(3, playerid,AvtoInfo[bouse][abEntranceX], AvtoInfo[bouse][abEntranceY], AvtoInfo[bouse][abEntranceZ])) return SendClientMessage(playerid, COLOR_GREY, "Вы не у своей автомастерской!");
			AvtoInfo[bouse][abLocked] = 1;
			AvtoInfo[bouse][abOwned] = 0;
			AvtoInfo[bouse][abTill] = 0;
			AvtoInfo[bouse][abSalary] = 100;
			AvtoInfo[bouse][abWorkers] = 0;
			strmid(AvtoInfo[bouse][abOwner], "The State", 0, strlen("The State"), 255);
			PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
			SendClientMessage(playerid, COLOR_YELLOW2, "Автомастерская успешно продана");
			PlayerInfo[playerid][pWorkshopKey] = NO_WORKSHOP;
			Cash_Add(playerid, AvtoInfo[bouse][abRent]);
			format(string, sizeof(string), "Автомастерская: %s\nЦена: %i\nПродаётся",AvtoInfo[bouse][abMessage],AvtoInfo[bouse][abBuyPrice]);
			Update3DTextLabelText(AvtoInfo[bouse][abLabel], COLOR_YELLOW, string);
			AvtoInfo[bouse][abRent] = 0;
			OnPropUpdate();
			OnPlayerUpdateRL(playerid);
			return 1;
		}
		else
		{
			SendClientMessage(playerid, COLOR_GREY, "Вы не владелец автомастерской!");
		}
	}
	else
	{
		return 1;
	}

	return 1;
}

DialogResponse:Dlg_WorkshopForSale(playerid, response, listitem, inputtext[])
{
	new string[512];
	

	if(response)
	{
		
		new Float:oldposx, Float:oldposy, Float:oldposz;
		GetPlayerPos(playerid, oldposx, oldposy, oldposz);
		if(PlayerInfo[playerid][pBusinessKey] != NO_BUSINESS) return SendClientMessage(playerid, COLOR_WHITE, "Вы бизнесмен!");
		if(PlayerInfo[playerid][pMember] != 0) return SendClientMessage(playerid, COLOR_WHITE, "Автомастерские могут покупать только граждане");
		if(PlayerInfo[playerid][pWorkshopKey] != NO_WORKSHOP)return SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть автомастерская!");
		for(new b = 0; b < sizeof(AvtoInfo); b++)
		{
			if(PlayerToPoint(2.0, playerid, AvtoInfo[b][abEntranceX], AvtoInfo[b][abEntranceY], AvtoInfo[b][abEntranceZ]) && AvtoInfo[b][abOwned] == 0)
			{
				if(PlayerInfo[playerid][pBank] > AvtoInfo[b][abBuyPrice])
				{
					PlayerInfo[playerid][pWorkshopKey] = b;
					AvtoInfo[b][abOwned] = 1;
					AvtoInfo[b][abLocked] = 0;
					PlayerInfo[playerid][pJob] = 0;
					
					strmid(AvtoInfo[b][abOwner], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
					PlayerInfo[playerid][pBank] -=AvtoInfo[b][abBuyPrice];
					SendClientMessage(playerid, COLOR_GREEN, "Автомастерская приобретёна");
					SendClientMessage(playerid, COLOR_WHITE, "Помощь: /mm - Команды сервера - Автомастерские");
					format(string,sizeof(string), "Автомастерская:%s\nВладелец:\n %s", AvtoInfo[b][abMessage], AvtoInfo[b][abOwner]);
					Update3DTextLabelText(AvtoInfo[b][abLabel], TEAM_GROVE_COLOR, string);
					OnPropUpdate();
					OnPlayerUpdateRL(playerid);
					return 1;
				}
				else
				{
					SendClientMessage(playerid, COLOR_WHITE, "На Вашем счету в банке нет столько денег!");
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

DialogResponse:Dlg_BizForSale(playerid, response, listitem, inputtext[])
{
	new string[512];
	

	if(response)
	{
		
		new Float:oldposx, Float:oldposy, Float:oldposz;
		GetPlayerPos(playerid, oldposx, oldposy, oldposz);
		if(PlayerInfo[playerid][pBusinessKey] != NO_BUSINESS) return SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть бизнес, введите /sellbiz чтобы его продать.");
		if(PlayerInfo[playerid][pWorkshopKey] != NO_WORKSHOP) return SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть автомастерская!");
		if(PlayerInfo[playerid][pMember] != 0) return SendClientMessage(playerid, COLOR_WHITE, "Бизнесы могут покупать только граждане");
		if(PlayerInfo[playerid][pBusinessLicense] == 0) return SendClientMessage(playerid, COLOR_WHITE, "У Вас нет лицензии на бизнес");
		for(new b = 0; b < sizeof(BizzInfo); b++)
		{
			if(PlayerToPoint(2.0, playerid, BizzInfo[b][bEntranceX], BizzInfo[b][bEntranceY], BizzInfo[b][bEntranceZ]) && BizzInfo[b][bOwned] == 0)
			{
				if(PlayerInfo[playerid][pBank] > BizzInfo[b][bBuyPrice])
				{
					PlayerInfo[playerid][pBusinessKey] = b;
					BizzInfo[b][bOwned] = 1;
					BizzInfo[b][bLocked] = 0;
					BizzInfo[b][bPrice] = 100;
					BizzInfo[b][bTill] = 0;
					BizzInfo[b][bTill2] = 0;
					PlayerInfo[playerid][pJob] = 0;
					BizzInfo[b][bProducts] = 0;
					BizzInfo[b][bEntranceCost] = 100;
					
					strmid(BizzInfo[b][bOwner], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
					PlayerInfo[playerid][pBank] -=BizzInfo[b][bBuyPrice];
					SetPlayerInterior(playerid,BizzInfo[b][bInterior]);
					PlayerInfo[playerid][pInterior] = BizzInfo[b][bInterior];
					SetPlayerPos(playerid,BizzInfo[b][bExitX],BizzInfo[b][bExitY],BizzInfo[b][bExitZ]);
					SetPlayerVirtualWorld(playerid, 0);
					PlayerInfo[playerid][pInterior] = BizzInfo[b][bInterior];
					PlayerInfo[playerid][pLocation] = b+99;
					SendClientMessage(playerid, COLOR_GREEN, "Бизнес приобретён");
					SendClientMessage(playerid, COLOR_WHITE, "Помощь по бизнесу: /mm - Команды сервера - Бизнес");
					format(string,sizeof(string), "%s\nВладелец:\n %s", BizzInfo[b][bMessage], BizzInfo[b][bOwner]);
					Update3DTextLabelText(BizzInfo[b][bLabel], TEAM_GROVE_COLOR, string);
					OnPropUpdate();
					OnPlayerUpdateRL(playerid);
					return 1;
				}
				else
				{
					SendClientMessage(playerid, COLOR_WHITE, "На Вашем счету в банке нет столько денег!");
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
