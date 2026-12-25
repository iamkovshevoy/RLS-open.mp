// dialogs: house
#if defined _RLS_DLG_HOUSE_INC
	#endinput
#endif
#define _RLS_DLG_HOUSE_INC

DialogResponse:Dlg_HouseExit(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		for(new i = 0; i < sizeof(HouseInfo); i++)
		{
			if(PlayerToPoint(3, playerid,HouseInfo[i][hExitX], HouseInfo[i][hExitY], HouseInfo[i][hExitZ]))
			{
				if(GetPlayerVirtualWorld(playerid) == i+50)
				{
					SetPlayerInterior(playerid,0);
					SetPlayerVirtualWorld(playerid,0);
					SetPlayerPos(playerid,HouseInfo[i][hEntranceX],HouseInfo[i][hEntranceY],HouseInfo[i][hEntranceZ]);
					PlayerInfo[playerid][pInterior] = 0;
					PlayerInfo[playerid][pLocation] = NO_LOCAL;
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


DialogResponse:Dlg_DoorEnterA(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Player_Teleport(playerid, 7, 302.3128, -140.9305, 1004.0625, 318.5262, 15);
		return 1;
	}
	else
	{
		Player_Teleport(playerid, 0, 2278.3853, 2460.9187, 38.6837, 357.9236);
		return 1;
	}

}


DialogResponse:Dlg_DoorEnterB(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Player_Teleport(playerid, 7, 302.3128, -140.9305, 1004.0625, 318.5262, 15);
		return 1;
	}
	else
	{
		Player_Teleport(playerid, 0, 2294.0447, 2468.8052, 10.8203, 90.8629);
		return 1;
	}

}


DialogResponse:Dlg_RentTransfer(playerid, response, listitem, inputtext[])
{
	new string[512];

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new bouse = PlayerInfo[playerid][pWorkshopKey];

		if(!strlen(inputtext))// если оставляет пустую строку, выводим ему опять окно
		{
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_RentTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод на счёт аренды",string,"Ок","Отмена");
		}
		new moneys;

		moneys = strval(inputtext);

		if(moneys < 1 || moneys > 50000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Минимальная сумма перевода - 1, максимальная - 100000!");
			format(string,sizeof(string), "        Введите сумму    ");
			Dialog_Open(playerid, Dialog:Dlg_RentTransfer,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Перевод на счёт аренды",string,"Ок","Отмена");
			return 1;
		}
		if(AvtoInfo[bouse][abRent] >= 50000) return	SendClientMessage(playerid, COLOR_GRAD1, "Пополнение счёта аренды больше не возможно!");
		if(PlayerInfo[playerid][pBank] < moneys) return	SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег на вашем банковском счету!");
		PlayerInfo[playerid][pBank] -= moneys;
		AvtoInfo[bouse][abRent] +=moneys;
		SendClientMessage(playerid, 0x6495EDFF, "Вы положили на счёт аренды %i вирт. На счету аренды: %i вирт", moneys,AvtoInfo[bouse][abRent]);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_HouseInfo(playerid, response, listitem, inputtext[])
{
	new house = PlayerInfo[playerid][pHouseKey];

	if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
	if(response)
	{
		if(listitem == 0)
		{
			if(HouseInfo[house][hLock] == 1)
			{
				HouseInfo[house][hLock] = 0;
				GameTextForPlayer(playerid, "~g~Unlocked", 5000, 6);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return 1;
			}
			if(HouseInfo[house][hLock] == 0)
			{
				HouseInfo[house][hLock] = 1;
				GameTextForPlayer(playerid, "~r~Locked", 5000, 6);
				PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
				return 1;
			}
		}
		else if(listitem == 1)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_PropertySale,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Продажа имущества",
				"Внимание! Вы собираетесь продать Квартиру\n\nПродать Квартиру?",
				"Да",
				"Нет"
			);
		}
		else if(listitem == 6)
		{
			Dialog_Open(playerid, Dialog:Dlg_BuildFinished,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Завершение постройки","Завершить постройку?","Да","");
		}
		else { return 1; }
	}


	return 1;
}


DialogResponse:Dlg_BuildFinished(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new house = PlayerInfo[playerid][pHouseKey];

		if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
		if(HouseInfo[house][hCondition] < 3) return SendClientMessage(playerid, COLOR_WHITE, "Постройка еще не завершена!");
		if(HouseInfo[house][hStyle] <=0) return SendClientMessage(playerid, COLOR_WHITE, "Постройка не начиналась!");
		SetPlayerInterior(playerid,0);
		SetPlayerVirtualWorld(playerid, 0);
		SetPlayerPos(playerid,HouseInfo[house][hEntranceX],HouseInfo[house][hEntranceY],HouseInfo[house][hEntranceZ]);
		HouseInfo[house][hCondition] = 0;
		HouseInfo[house][hMats] = 0;
		if(HouseInfo[house][hStyle] == 1)
		{
			HouseInfo[house][hInt] = 4;
			HouseInfo[house][hExitX] = -261.9759;
			HouseInfo[house][hExitY]= 1456.8844;
			HouseInfo[house][hExitZ] = 1084.3672;
			HouseInfo[house][hStyle] = 0 ;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 2)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 6;
			HouseInfo[house][hExitX] = 234.1571;
			HouseInfo[house][hExitY]= 1064.9569;
			HouseInfo[house][hExitZ] = 1084.2104;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 3)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 5;
			HouseInfo[house][hExitX] = 140.9131;
			HouseInfo[house][hExitY]= 1367.9713;
			HouseInfo[house][hExitZ] = 1083.8621;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 4)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 5;
			HouseInfo[house][hExitX] = 22.7783;
			HouseInfo[house][hExitY]= 1404.9600;
			HouseInfo[house][hExitZ] = 1084.4297;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 5)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 10;
			HouseInfo[house][hExitX] = 23.8334;
			HouseInfo[house][hExitY]= 1340.4812;
			HouseInfo[house][hExitZ] =1084.3750;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 6)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 4;
			HouseInfo[house][hExitX] = 261.0654;
			HouseInfo[house][hExitY]= 1284.2991;
			HouseInfo[house][hExitZ] =1080.2578;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 7)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 2;
			HouseInfo[house][hExitX] = 491.0190;
			HouseInfo[house][hExitY]= 1399.0691;
			HouseInfo[house][hExitZ] =1080.2578;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 8)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 2;
			HouseInfo[house][hExitX] = 225.9761;
			HouseInfo[house][hExitY]= 1239.9126;
			HouseInfo[house][hExitZ] =1082.1406;
			return 1;
		}
		if(HouseInfo[house][hStyle] == 9)
		{
			HouseInfo[house][hStyle] = 0 ;
			HouseInfo[house][hInt] = 10;
			HouseInfo[house][hExitX] = 2261.3103;
			HouseInfo[house][hExitY]= -1136.4467;
			HouseInfo[house][hExitZ] =1050.6328;
			return 1;
		}
	}


	return 1;
}


DialogResponse:Dlg_PropertySale(playerid, response, listitem, inputtext[])
{

	new house = PlayerInfo[playerid][pHouseKey];

	if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
	if(response)
	{
		for(new h = 0; h < sizeof(HouseInfo); h++)
		{
			HouseInfo[house][hHealth] = 0;
			HouseInfo[house][hLock] = 1;
			HouseInfo[house][hOwned] = 0;
			HouseInfo[house][hVehicleColor1] = -1;
			HouseInfo[house][hVehicleColor2] = -1;
			HouseInfo[house][hStyle] = 0;
			HouseInfo[house][hCondition] = 0;
			DestroyVehicle(caridhouse[playerid]);

			strmid(HouseInfo[house][hOwner], "The State", 0, strlen("The State"), 255);
			Cash_Add(playerid, HouseInfo[house][hValue]);
			new refund = House_RefundTakings(playerid, house);
			HouseInfo[house][hTakings] = 0;
			SendClientMessage(playerid, COLOR_LIGHTGREEN, "Ваш чек");
			SendClientMessage(playerid, COLOR_WHITE, "- Квартира продана за %i вирт", HouseInfo[house][hValue]);
			SendClientMessage(playerid, COLOR_WHITE, "- Возвращено с домашнего счёта: %i вирт", refund);
			SendClientMessage(playerid, COLOR_WHITE, "- Выручка: %i", PlayerInfo[playerid][pCash]);
			SendClientMessage(playerid, COLOR_LIGHTGREEN, "Ваш чек");
			PlayerInfo[playerid][pHouseKey] = NO_HOUSE;
			SetPlayerInterior(playerid,0);
			SetPlayerVirtualWorld(playerid, 0);
			SetPlayerPos(playerid,HouseInfo[house][hEntranceX],HouseInfo[house][hEntranceY],HouseInfo[house][hEntranceZ]);
			PlayerInfo[playerid][pInterior] = 0;
			BuyHouse();
			OnPropUpdate();
			OnPlayerUpdateRL(playerid);
			return 1;
		}
	}
	else
	{
		return 1;
	}

	return 1;
}


DialogResponse:Dlg_DressingRoomB(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Works[playerid] == true) return SendClientMessage(playerid,COLOR_GRAD1,"Вы уже устроились");
		Works[playerid] = true; JobAmmount[playerid] = 0; JobCP[playerid] = 1;

		if(PlayerInfo[playerid][pJob] == 30)
		{
			SetPlayerSkin(playerid, 27);
			SendClientMessage(playerid, COLOR_LIGHTBLUE, "Вы прораб. Давайте контракты на работу грузчикам");
			SendClientMessage(playerid, COLOR_LIGHTBLUE, "/gcontracts [id] - дать контракт");
			SendClientMessage(playerid, COLOR_LIGHTBLUE, "/gpayday [id] - выдать зарплату");
		}
		else
		{

			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			new skin = random(2);

			if(skin == 1)
				SetPlayerSkin(playerid,260);
			else
				SetPlayerSkin(playerid,16);
			SendClientMessage(playerid,COLOR_GREEN,"Отправляйтесь носить мешки!");
			PicCP[playerid] = 0;
		}
	}
	else
	{
		if(Works[playerid] == false) return SendClientMessage(playerid,COLOR_GRAD1,"Вы не устроены на работу");
		if(JobAmmount[playerid] != 0) return SendClientMessage(playerid,0xFFFFFFFF,"Вы должны получить зарплату в офисе");
		SendClientMessage(playerid,COLOR_GREEN,"Рабочий день завершён!");
		Works[playerid] = false; JobAmmount[playerid] = 0; JobCP[playerid] = 0; Employer[playerid] = 999;
		SetPlayerSkin(playerid,PlayerInfo[playerid][pSkin]);
		Cp_Clear(playerid);
		PicCP[playerid] = 1;
		bagCarrySeconds[playerid] = 999;
		usemesh[playerid] = 0;
		ProrabID[playerid] = INVALID_PLAYER_ID;
		Prorab[playerid] = INVALID_PLAYER_ID;
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_HouseBuildInterior(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0: Dialog_Open(playerid, Dialog:Dlg_BuildStyleWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Деревянный стиль","Введите номер Вашего дома", "Ок", "Отмена");
			case 1:	Dialog_Open(playerid, Dialog:Dlg_BuildStyleMarble, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Мрамор","Введите номер Вашего дома", "Ок", "Отмена");
			case 2: Dialog_Open(playerid, Dialog:Dlg_BuildStylePalace, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Дворец","Введите номер Вашего дома", "Ок", "Отмена");
			case 3: Dialog_Open(playerid, Dialog:Dlg_BuildStylePlain, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный","Введите номер Вашего дома", "Ок", "Отмена");
			case 4:	Dialog_Open(playerid, Dialog:Dlg_BuildStylePlainWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычное дерево","Введите номер Вашего дома", "Ок", "Отмена");
			case 5:	Dialog_Open(playerid, Dialog:Dlg_BuildStylePlain2, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный инт","Введите номер Вашего дома", "Ок", "Отмена");
			case 6:	Dialog_Open(playerid, Dialog:Dlg_BuildStyleRedWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Красное дерево","Введите номер Вашего дома", "Ок", "Отмена");
			case 7: Dialog_Open(playerid, Dialog:Dlg_BuildStylePlain3, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный инт 3","Введите номер Вашего дома", "Ок", "Отмена");
			case 8:	Dialog_Open(playerid, Dialog:Dlg_BuildStylePoor, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Бомж стиль","Введите номер Вашего дома", "Ок", "Отмена");
		}

	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_HouseBuyInterior(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:	Dialog_Open(playerid, Dialog:Dlg_BuyStyleWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Деревянный стиль","Введите номер Вашего дома", "Ок", "Отмена");
			case 1:	Dialog_Open(playerid, Dialog:Dlg_BuyStyleMarble, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Мрамор","Введите номер Вашего дома", "Ок", "Отмена");
			case 2: Dialog_Open(playerid, Dialog:Dlg_BuyStylePalace, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Дворец","Введите номер Вашего дома", "Ок", "Отмена");
			case 3:	Dialog_Open(playerid, Dialog:Dlg_BuyStylePlain, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный стиль","Введите номер Вашего дома", "Ок", "Отмена");
			case 4:	Dialog_Open(playerid, Dialog:Dlg_BuyStylePlainWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычное дерево","Введите номер Вашего дома", "Ок", "Отмена");
			case 5: Dialog_Open(playerid, Dialog:Dlg_BuyStylePlain2, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный стиль - 2","Введите номер Вашего дома", "Ок", "Отмена");
			case 6:	Dialog_Open(playerid, Dialog:Dlg_BuyStyleRedWood, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Красное дерево","Введите номер Вашего дома", "Ок", "Отмена");
			case 7: Dialog_Open(playerid, Dialog:Dlg_BuyStylePlain3, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Обычный стиль - 3","Введите номер Вашего дома", "Ок", "Отмена");
			case 8: Dialog_Open(playerid, Dialog:Dlg_BuyStylePoor, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Дешевый стиль стиль","Введите номер Вашего дома", "Ок", "Отмена");
		}

	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_BuildStyleWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 0);
	}

	return 1;
}


DialogResponse:Dlg_BuildStyleMarble(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 1);
	}

	return 1;
}


DialogResponse:Dlg_BuildStylePalace(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 2);
	}

	return 1;
}


DialogResponse:Dlg_BuildStylePlain(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 3);
	}

	return 1;
}


DialogResponse:Dlg_BuildStylePlainWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 4);
	}

	return 1;
}


DialogResponse:Dlg_BuildStylePlain2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 5);
	}

	return 1;
}


DialogResponse:Dlg_BuildStyleRedWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 6);
	}

	return 1;
}

// audit mdialog: dialog handlers moved out of OnDialogResponse (dialog N -> Dlg_N)
DialogResponse:Dlg_BuildStylePlain3(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 7);
	}

	return 1;
}


DialogResponse:Dlg_BuildStylePoor(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_OrderStyle(playerid, inputtext, 8);
	}

	return 1;
}


DialogResponse:Dlg_BuyStyleWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 0);
	}

	return 1;
}


DialogResponse:Dlg_BuyStyleMarble(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 1);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePalace(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 2);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePlain(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 3);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePlainWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 4);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePlain2(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 5);
	}

	return 1;
}


DialogResponse:Dlg_BuyStyleRedWood(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 6);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePlain3(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 7);
	}

	return 1;
}


DialogResponse:Dlg_BuyStylePoor(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		House_ApplyInterior(playerid, inputtext, 8);
	}

	return 1;
}


DialogResponse:Dlg_DoorEnterC(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		for(new i = 0; i < sizeof(BizzInfo); i++)
		{
			if(PlayerToPoint(3, playerid,BizzInfo[i][bEntranceX], BizzInfo[i][bEntranceY], BizzInfo[i][bEntranceZ]))
			{
				if(PlayerInfo[playerid][pCash] < BizzInfo[i][bEntranceCost])
				{
					SendClientMessage(playerid, COLOR_GRAD1,"У вас нет столько денег");
					return 1;
				}
				Cash_Add(playerid, -(BizzInfo[i][bEntranceCost]));
				BizzInfo[i][bTill2] += BizzInfo[i][bEntranceCost];
				SetPlayerInterior(playerid,BizzInfo[i][bInterior]);
				SetPlayerPos(playerid,BizzInfo[i][bExitX],BizzInfo[i][bExitY],BizzInfo[i][bExitZ]);
				PlayerInfo[playerid][pInterior] = BizzInfo[i][bInterior];
				SetPlayerVirtualWorld(playerid,0);
				OnPlayerUpdateRL(playerid);
				enterbiz[playerid] = 1;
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


DialogResponse:Dlg_HouseOccupied(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		for(new i = 0; i < sizeof(HouseInfo); i++)
		{
			if(PlayerToPoint(3, playerid,HouseInfo[i][hEntranceX], HouseInfo[i][hEntranceY], HouseInfo[i][hEntranceZ]))
			{
				if(PlayerInfo[playerid][pHouseKey] == i || HouseInfo[i][hLock] == 0)
				{
					SetPlayerInterior(playerid,HouseInfo[i][hInt]);
					SetPlayerVirtualWorld(playerid,i+50);
					SetPlayerPos(playerid,HouseInfo[i][hExitX],HouseInfo[i][hExitY],HouseInfo[i][hExitZ]);
					PlayerInfo[playerid][pInterior] = HouseInfo[i][hInt];
					PlayerInfo[playerid][pLocation] = i;
					return 1;
				}
				else
				{
					GameTextForPlayer(playerid, "~r~Locked", 5000, 1);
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


DialogResponse:Dlg_FlatForSale(playerid, response, listitem, inputtext[])
{


	if(response)
	{
		if(IsPlayerConnected(playerid))
		{

			new Float:oldposx, Float:oldposy, Float:oldposz;

			GetPlayerPos(playerid, oldposx, oldposy, oldposz);
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				if(PlayerToPoint(2.0, playerid, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ]) && HouseInfo[h][hOwned] == 0)
				{
					if(PlayerInfo[playerid][pHouseKey] != NO_HOUSE && strcmp(PlayerInfo[playerid][pName], HouseInfo[PlayerInfo[playerid][pHouseKey]][hOwner], true) == 0)
					{
						SendClientMessage(playerid, COLOR_LIGHTGREEN, "У вас уже есть квартира...");
						SendClientMessage(playerid, COLOR_WHITE, "(( /hmenu - [3] Продать квартиру ))");
						return 1;
					}
					if(PlayerInfo[playerid][pCash] < HouseInfo[h][hValue]) return	SendClientMessage(playerid, COLOR_WHITE, "У вас нет столько денег на руках!");
					PlayerInfo[playerid][pHouseKey] = h;
					HouseInfo[h][hOwned] = 1;
					HouseInfo[h][hHealth] = 0;
					HouseInfo[h][hTakings] = HOUSE_START_TAKINGS;

					strmid(HouseInfo[h][hOwner], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
					Cash_Add(playerid, -(HouseInfo[h][hValue]));
					SetPlayerInterior(playerid,HouseInfo[h][hInt]);
					SetPlayerPos(playerid,HouseInfo[h][hExitX],HouseInfo[h][hExitY],HouseInfo[h][hExitZ]);
					PlayerInfo[playerid][pInterior] = HouseInfo[h][hInt];
					PlayerInfo[playerid][pLocation] = h;
					SetPlayerVirtualWorld(playerid,h+50);
					SendClientMessage(playerid, COLOR_LIGHTGREEN, "Ваш чек");
					SendClientMessage(playerid, COLOR_WHITE, "- Вы приобрели квартиру за %i вирт", HouseInfo[h][hValue]);
					SendClientMessage(playerid, COLOR_WHITE, "- У Вас осталось: %i вирт", PlayerInfo[playerid][pCash]);
					SendClientMessage(playerid, COLOR_WHITE, "- Единое меню дома: /hmenu");
					SendClientMessage(playerid, COLOR_WHITE, "- Не забудьте пополнить Домашний счёт");
					SendClientMessage(playerid, COLOR_LIGHTGREEN, "Ваш чек");
					if(PlayerInfo[playerid][pCarModel] == 0)
					{
						PlayerInfo[playerid][pCarModel] = 462;
					}
					OnPropUpdate();
					new house = PlayerInfo[playerid][pHouseKey];

					if(house < 0 || house >= sizeof(HouseInfo)) return SendClientMessage(playerid, COLOR_GREY, "У вас нет дома");
					caridhouse[playerid] = CreateVehicle(PlayerInfo[playerid][pCarModel], HouseInfo[house][hCarX], HouseInfo[house][hCarY], HouseInfo[house][hCarZ], HouseInfo[house][hCarAngle], PlayerInfo[playerid][pCarColor], HouseInfo[house][hVehicleColor2],3600);
					LockCar(caridhouse[playerid]);
					createdcar ++;
					BuyHouse();
					OnPlayerUpdateRL(playerid);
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


DialogResponse:Dlg_ColorMenu(playerid, response, listitem, inputtext[])
{
	if(response == 1)
	{
		switch(listitem)
		{
			case 0: SetPlayerColor(playerid, TEAM_HIT_COLOR);
			case 1: SetPlayerColor(playerid,0x089401FF);
			case 2: SetPlayerColor(playerid,0x56FB4EFF);
			case 3: SetPlayerColor(playerid,0x49E789FF);
			case 4: SetPlayerColor(playerid,0x2A9170FF);
			case 5: SetPlayerColor(playerid,0x9ED201FF);
			case 6: SetPlayerColor(playerid,0x279B1EFF);
			case 7: SetPlayerColor(playerid,0x51964DFF);
			case 8: SetPlayerColor(playerid,0xFF0606FF);
			case 9: SetPlayerColor(playerid,0xF68F67FF);
			case 10: SetPlayerColor(playerid,0xF45000FF);
			case 11: SetPlayerColor(playerid,0xBE8A01FF);
			case 12: SetPlayerColor(playerid,0xB30000FF);
			case 13: SetPlayerColor(playerid,0x954F4FFF);
			case 14: SetPlayerColor(playerid,0xE7961DFF);
			case 15: SetPlayerColor(playerid,0xE6284EFF);
			case 16: SetPlayerColor(playerid,0xFF9DB6FF);
			case 17: SetPlayerColor(playerid,0x110CE7FF);
			case 18: SetPlayerColor(playerid,0x0CD7E7FF);
			case 19: SetPlayerColor(playerid,0x139BECFF);
			case 20: SetPlayerColor(playerid,0x2C9197FF);
			case 21:  SetPlayerColor(playerid,0x114D71FF);
			case 22: SetPlayerColor(playerid,0x8813E7FF);
			case 23: SetPlayerColor(playerid,0xB313E7FF);
			case 24: SetPlayerColor(playerid,0x758C9DFF);
			case 25: SetPlayerColor(playerid,0xFFDE24FF);
			case 26: SetPlayerColor(playerid,0xFFEE8AFF);
			case 27: SetPlayerColor(playerid,0xDDB201FF);
			case 28: SetPlayerColor(playerid,0xDDA701FF);
			case 29: SetPlayerColor(playerid,0xB0B000FF);
			case 30: SetPlayerColor(playerid,0x868484FF);
			case 31: SetPlayerColor(playerid,0xB8B6B6FF);
			case 32: SetPlayerColor(playerid,0x333333FF);
			case 33: SetPlayerColor(playerid,0xFAFAFAFF);
		}
	}
	else
	{
		return 1;
	}


	return 1;
}
