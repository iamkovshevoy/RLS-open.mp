// dialogs: armory
#if defined _RLS_DLG_ARMORY_INC
	#endinput
#endif
#define _RLS_DLG_ARMORY_INC

DialogResponse:Dlg_MaskMenu(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(Masked[playerid]==0)
		{
			if(listitem == 0)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 153);
				Masked[playerid] = 1;
			}
			if(listitem == 1)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 280);
				Masked[playerid] = 1;
			}
			if(listitem == 2)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 164);
				Masked[playerid] = 1;
			}
			if(listitem == 3)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 285);
				Masked[playerid] = 1;
			}
			if(listitem == 4)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 70);
				Masked[playerid] = 1;
			}
			if(listitem == 5)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 123);
				Masked[playerid] = 1;
			}
			if(listitem == 6)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 60);
				Masked[playerid] = 1;
			}
			if(listitem == 7)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 109);
				Masked[playerid] = 1;
			}
			if(listitem == 8)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 106);
				Masked[playerid] = 1;
			}
			if(listitem == 9)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 104);
				Masked[playerid] = 1;
			}
			if(listitem == 10)
			{
				ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				SetPlayerSkin(playerid, 115);
				Masked[playerid] = 1;
			}
		}
		else
		{
			ProxDetector(12.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
			new model = PlayerInfo[playerid][pSkin];

			SetPlayerSkin(playerid, model);
			Masked[playerid] = 0;
		}
	}

	return 1;

}


DialogResponse:Dlg_TakeDrugs(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if(!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if(!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас все наркотики", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pDrugs] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали наркотики у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_TakeWeapons(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if(!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if(!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас оружие", PlayerInfo[playerid][pName]);
		Weapons_Reset(idd);
		ResetPlayerWeapons(idd);
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали оружие у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_TakeMaterials(playerid, response, listitem, inputtext[])
{

	Dialog_Sanitize(inputtext);

	if(response)
	{
		new idd;

		if(!Dialog_ReadTarget(playerid, inputtext, idd, 8.0)) return 1;
		if(!IsACop(playerid) && !(PlayerInfo[playerid][pMember] == 11 && PlayerInfo[playerid][pRank] >= 4)) return 1;


		SendClientMessage(idd, 0x6495EDFF, "%s забрал у вас материалы", PlayerInfo[playerid][pName]);
		PlayerInfo[idd][pMats] = 0;
		SendClientMessage(playerid, 0x6495EDFF, "Вы забрали материалы у %s.",PlayerInfo[idd][pName]);
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_YakuzaArmory(playerid, response, listitem, inputtext[])
{
	new gun, ammo;
	new string[512];
	new gunname[32];

	if(response)
	{
		if(listitem == 0)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //дигл
			gun = 24; ammo = 50;
			yakuzamats -= 70;
		}
		else if(listitem == 1)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //шотган
			gun = 25; ammo = 15;
			yakuzamats -= 50;
		}
		else if(listitem == 2)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //riфл
			gun = 33; ammo = 10;
			yakuzamats -= 100;
		}
		else if(listitem == 3)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");//m4
			gun = 31; ammo = 100;
			yakuzamats -= 500;
		}
		else if(listitem == 4)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //ak47
			gun = 30; ammo = 100;
			yakuzamats -= 500;
		}
		else if(listitem == 5)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //mp5
			gun = 29; ammo = 200;
			yakuzamats -= 400;
		}
		else if(listitem == 6)
		{
			if(yakuzamats <= 50)return SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!"); //sdpistol
			gun = 23; ammo = 100; yakuzamats -= 100;
		}

		GetWeaponName(WEAPON:gun, gunname, sizeof(gunname));
		GivePlayerWeapon(playerid, WEAPON:gun, ammo);
		SendClientMessage(playerid, 0x6495EDFF, "Вы взяли оружие со склада");

		format(string, sizeof(string), "%s взял(а) оружие со склада", PlayerInfo[playerid][pName]);
		ProxDetector(20.0, playerid, string,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SaveMaterials();
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_LcnArmory(playerid, response, listitem, inputtext[])
{
	new gun, ammo;
	new string[512];
	new gunname[32];

	if(response)
	{
		if(listitem == 0)
		{
			if(lcnmats <= 50) return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 24; ammo = 50; lcnmats -= 70;
		}
		else if(listitem == 1)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 25; ammo = 15; lcnmats -= 50;
		}
		else if(listitem == 2)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 33; ammo = 10; lcnmats -= 100;
		}
		else if(listitem == 3)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 31; ammo = 100; lcnmats -= 500;
		}
		else if(listitem == 4)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 30; ammo = 100; lcnmats -= 500;
		}
		else if(listitem == 5)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 29; ammo = 200; lcnmats -= 400;
		}
		else if(listitem == 6)
		{
			if(lcnmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 23; ammo = 100; lcnmats -= 100;
		}

		GetWeaponName(WEAPON:gun, gunname, sizeof(gunname));
		GivePlayerWeapon(playerid, WEAPON:gun, ammo);
		SendClientMessage(playerid, 0x6495EDFF, "Вы взяли оружие со склада");

		format(string, sizeof(string), "%s взял(а) оружие со склада", PlayerInfo[playerid][pName]);
		ProxDetector(20.0, playerid, string,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SaveMaterials();
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_RussianMafiaArmory(playerid, response, listitem, inputtext[])
{
	new gun, ammo;
	new string[512];
	new gunname[32];

	if(response)
	{
		if(listitem == 0)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 24; ammo = 50; rmmats -= 70;
		}
		else if(listitem == 1)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 25; ammo = 15; rmmats -= 50;
		}
		else if(listitem == 2)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 33; ammo = 10; rmmats -= 100;
		}
		else if(listitem == 3)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 31; ammo = 100; rmmats -= 500;
		}
		else if(listitem == 4)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 30; ammo = 100; rmmats -= 500;
		}
		else if(listitem == 5)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 29; ammo = 200; rmmats -= 400;
		}
		else if(listitem == 6)
		{
			if(rmmats <= 50)  return  SendClientMessage(playerid,COLOR_GRAD1,"На складе нет материалов!");
			gun = 23; ammo = 100; rmmats -= 100;
		}

		GetWeaponName(WEAPON:gun, gunname, sizeof(gunname));
		GivePlayerWeapon(playerid, WEAPON:gun, ammo);
		SendClientMessage(playerid, 0x6495EDFF, "Вы взяли оружие со склада");

		format(string, sizeof(string), "%s взял(а) оружие со склада", PlayerInfo[playerid][pName]);
		ProxDetector(20.0, playerid, string,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SaveMaterials();
		return 1;
	}
	else
	{
		return 1;
	}

}


DialogResponse:Dlg_ContractView(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(Works[playerid] == true)
		{
			SendClientMessage(playerid, COLOR_RED, "Вы уже работаете сами на себя");
			SendClientMessage(playerid, COLOR_RED, "Получите зарплату и вернитесь к прорабу");
			return 1;
		}
		if(ProrabID[playerid] != 999)
		{
			SendClientMessage(playerid, COLOR_RED, "Вы уже работаете на прораба");
			return 1;
		}

		SendClientMessage(playerid, COLOR_LIGHTBLUE, "Теперь вы работаете на прораба");
		SendClientMessage(playerid, COLOR_LIGHTBLUE, "Переоденьтесь и начинайте работу");
		ProrabID[playerid] = Prorab[playerid];
	}

	return 1;


}


DialogResponse:Dlg_CameraPick(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			SetPlayerFacingAngle(playerid, 181.6046);
			SetPlayerCameraPos(playerid,338.6618,1573.9758,29.3534);
			SetPlayerCameraLookAt(playerid,338.6618,1573.9758,29.3534);
			TogglePlayerControllable(playerid, false);
			return 1;
		}
		else if(listitem == 1)
		{
			SetPlayerFacingAngle(playerid, 170.0947);
			SetPlayerCameraPos(playerid,-61.5420,1612.7935,24.2544);
			SetPlayerCameraLookAt(playerid,-61.5420,1612.7935,24.2544);
			TogglePlayerControllable(playerid, false);
			return 1;
		}
		else if(listitem == 2)
		{
			SetPlayerFacingAngle(playerid, 115.7203);
			SetPlayerCameraPos(playerid,121.2786,1942.5219,29.0367);
			SetPlayerCameraLookAt(playerid,121.2786,1942.5219,29.0367);
			TogglePlayerControllable(playerid, false);
			return 1;
		}
		else if(listitem == 3)
		{
			SetPlayerFacingAngle(playerid, 319.3263);
			SetPlayerCameraPos(playerid,277.4582,2024.3215,26.3999);
			SetPlayerCameraLookAt(playerid,277.4582,2024.3215,26.3999);
			TogglePlayerControllable(playerid, false);
			return 1;
		}
		SendClientMessage(playerid, COLOR_LIGHTRED, "/cameraoff - отключить камеру.");
		SetPlayerVirtualWorld(playerid, 0);
	}
	else
	{
		return 1;
	}


	return 1;
}


DialogResponse:Dlg_ActionMenu(playerid, response, listitem, inputtext[])
{
	new string[512];

	if(response)
	{
		if(listitem == 0)
		{
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				if(HouseInfo[h][hOwned] == 1)
				{
					HouseInfo[h][hOwned] = 0;
					SendClientMessage(playerid, COLOR_GRAD1, "Все дома проданы");
					strmid(HouseInfo[h][hOwner], "The State", 0, strlen("The State"), 255);
					BuyHouse();
				}
			}
			return 1;
		}
		else if(listitem == 1)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_HouseBuyInterior,
				DIALOG_STYLE:DIALOG_STYLE_LIST,
				"Интерьер",
				"Деревянный\nМрамор\nДворец\nОбычный стиль\nОбычное дерево\nОбычный инт\nКрасное деверо\nОбычный3\nБомж стиль",
				"Ок",
				"закрыть"
			);
			return 1;
		}
		else if(listitem == 2)
		{
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				if(HouseInfo[h][hValue] <= 300000)
				{
					HouseInfo[h][hClass] = 0;
				}
				if(HouseInfo[h][hValue] >= 500000)
				{
					HouseInfo[h][hClass] = 1;
				}
				if(HouseInfo[h][hValue] >= 2000000)
				{
					HouseInfo[h][hClass] = 2;
				}
				if(HouseInfo[h][hValue] >= 3000000)
				{
					HouseInfo[h][hClass] = 3;
				}
				if(HouseInfo[h][hValue] > 5000000)
				{
					HouseInfo[h][hClass] = 4;
				}
				SendClientMessage(playerid, COLOR_GRAD1, "По классам дома распределены");
			}
		}
		else if(listitem == 3)
		{
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				new cens = HouseInfo[h][hClass];

				if(cens == 0 )//Бомж стиль
				{
					HouseInfo[h][hInt] = 10;
					HouseInfo[h][hExitX] = 2261.3103;
					HouseInfo[h][hExitY]= -1136.4467;
					HouseInfo[h][hExitZ] =1050.6328;
				}
				if(cens == 1 )
				{
					HouseInfo[h][hInt] = 2;
					HouseInfo[h][hExitX] = 225.9761;
					HouseInfo[h][hExitY]= 1239.9126;
					HouseInfo[h][hExitZ] =1082.1406;
				}
				if(cens == 2 )
				{
					HouseInfo[h][hInt] = 10;
					HouseInfo[h][hExitX] = 23.8334;
					HouseInfo[h][hExitY]= 1340.4812;
					HouseInfo[h][hExitZ] =1084.3750;
				}
				if(cens == 3 )
				{
					HouseInfo[h][hInt] = 4;
					HouseInfo[h][hExitX] = -261.9759;
					HouseInfo[h][hExitY]= 1456.8844;
					HouseInfo[h][hExitZ] = 1084.3672;
				}
				if(cens == 4 )
				{
					HouseInfo[h][hInt] = 2;
					HouseInfo[h][hExitX] = 491.0190;
					HouseInfo[h][hExitY]= 1399.0691;
					HouseInfo[h][hExitZ] =1080.2578;
				}
				SendClientMessage(playerid, COLOR_GRAD1, "По интерьерам дома распределены");
			}
		}
		else if(listitem == 4)
		{
			for(new i = 0; i < sizeof(BizzInfo); i++)
			{
				if(BizzInfo[i][bOwned] == 1)
				{
					BizzInfo[i][bOwned] = 0;
					SendClientMessage(playerid, COLOR_GRAD1, "Все бизы проданы");
					strmid(BizzInfo[i][bOwner], "The State", 0, strlen("The State"), 255);
					BizzInfo[i][bTill] = 0;
					BizzInfo[i][bTill2] = 0;
					format(string, sizeof(string), "Цена: %i\nБизнес продаётся",BizzInfo[i][bBuyPrice]);
					Update3DTextLabelText(BizzInfo[i][bLabel], COLOR_YELLOW, string);
				}
			}
			for(new i = 0; i < sizeof(SBizzInfo); i++)
			{
				if(SBizzInfo[i][sbOwned] == 1)
				{
					SBizzInfo[i][sbOwned] = 0;
					SendClientMessage(playerid, COLOR_GRAD1, "Все бизы проданы");
					strmid(SBizzInfo[i][sbOwner], "The State", 0, strlen("The State"), 255);
					SBizzInfo[i][sbTill] = 0;
					SBizzInfo[i][sbTill2] = 0;
					format(string, sizeof(string), "Цена: %i\nБизнес продаётся",SBizzInfo[i][sbBuyPrice]);
					Update3DTextLabelText(SBizzInfo[i][sbLabel], COLOR_YELLOW, string);
				}
			}
		}
		else if(listitem == 5)
		{
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				if(HouseInfo[h][hValue] <=90000)
				{
					HouseInfo[h][hValue] = 150000;
					SendClientMessage(playerid, COLOR_GRAD1, "Выполнено!");
				}
			}
		}
		else if(listitem == 6)
		{
			for(new h = 0; h < sizeof(HouseInfo); h++)
			{
				if(h >=599)
				{
					HouseInfo[h][hValue] = 2000000;
					HouseInfo[h][hClass] = 2;
					SendClientMessage(playerid, COLOR_GRAD1, "Выполнено!");
				}
			}
		}
	}

	return 1;

}


DialogResponse:Dlg_WeaponDelivery(playerid, response, listitem, inputtext[])
{

	if(response)
	{
		if(PlayerInfo[playerid][pMember] == 19 || proverkaforma[playerid] == 1)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433) return    SendClientMessage(playerid,COLOR_GREY,"Вы не в матовозе!");
			switch(listitem)
			{
				case 0:
				{
					SendClientMessage(playerid,COLOR_GREEN,"Встаньте на красный маркер, чтобы заполнить грузовик материалами!");
					Cp_Set(playerid,335.9255,1994.7932,17.6406,8.0);
					MatsArmyCar[playerid]=20;
					return 1;
				}

				case 1:
				{
					if(!PlayerToPoint(10.0,playerid,334.9307,1962.9658,17.6406)) return		SendClientMessage(playerid,COLOR_GREY,"Вы не у разгрузочной зоны!");
					new tmpcar = GetPlayerVehicleID(playerid);

					if(tmpcar < matscar[0] || tmpcar - matscar[0] >= sizeof(matscar)) return SendClientMessage(playerid, COLOR_GRAD1, "Вы не в грузовике!");
					if(MatHaul[tmpcar-matscar[0]][mLoad] <= 0) return SendClientMessage(playerid, COLOR_GRAD1, "В матовозе нет оружия!");
					armmatbi += MatHaul[tmpcar-matscar[0]][mLoad];//
					MatHaul[tmpcar-matscar[0]][mLoad] =0;
					SendClientMessage(playerid, TEAM_GROVE_COLOR, "Оружие выгружено! В грузовике: %i/5000", MatHaul[tmpcar-matscar[0]][mLoad]);
					SaveMaterials();
					return 1;
				}

				case 2:
				{
					Cp_Set(playerid,-1601.8774,309.4032,7.1875,6.0);
					SendClientMessage(playerid, COLOR_WHITE, "Метка на карте указана в виде красного маркера");
					MatsArmyCar[playerid]=21;
					return 1;
				}

				case 3:
				{
					Cp_Set(playerid,1529.6000,-1691.2000,13.3828,6.0);
					MatsArmyCar[playerid]=31;//ЛСПД
					return 1;
				}

				case 4:
				{
					Cp_Set(playerid,-2497.7634,-679.8572,139.3203,6.0);
					MatsArmyCar[playerid]=24;
					return 1;
				}//fbi

				case 5:
				{
					Cp_Set(playerid,-1607.2913,683.5955,-5.2422,6.0);
					MatsArmyCar[playerid]=35;
					return 1;
				}//sfpd

				case 6:
				{
					new listitems[] = "- Разгрузка The Ballas\n- Разгрузка The Vagos\n- Разгрузка The Grove\n- Разгрузка The Aztek\n- Разгрузка The Rifa";

					Dialog_Open(
						playerid,
						Dialog:Dlg_GangMatsDelivery,
						DIALOG_STYLE:DIALOG_STYLE_LIST,
						"Развозка материалов бандам",
						listitems,
						"Выбрать",
						"Отмена"
					);
					return 1;
				}

				case 7:
				{
					Cp_Set(playerid,2292.0837,2458.9941,10.8203,6.0);
					MatsArmyCar[playerid]=150;//lvpd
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


DialogResponse:Dlg_GangMatsDelivery(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(PlayerInfo[playerid][pMember] == 19 || proverkaforma[playerid] == 1)
		{
			if(GetVehicleModel(GetPlayerVehicleID(playerid)) != 433) return     SendClientMessage(playerid,COLOR_GREY,"Вы не в матовозе!");
			switch(listitem)
			{
				case 0:
				{
					Cp_Set(playerid,2645.9717,-2005.8618,13.3828,6.0);
					MatsArmyCar[playerid]=100;
					return 1;
				}

				case 1:
				{
					Cp_Set(playerid,2795.7639,-1619.4196,10.9219,6.0);
					MatsArmyCar[playerid]=101;	return 1;
				}

				case 2:
				{
					Cp_Set(playerid,2489.2656,-1670.0692,13.3359,6.0);
					MatsArmyCar[playerid]=102;
					return 1;
				}

				case 3:
				{
					Cp_Set(playerid,1715.4744,-2112.1699,13.3828,6.0);
					MatsArmyCar[playerid]=103;
					return 1;
				}

				case 4:
				{
					Cp_Set(playerid,2176.5503,-1803.5483,13.3692,6.0);
					MatsArmyCar[playerid]=104;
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
