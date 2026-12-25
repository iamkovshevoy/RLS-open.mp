// core: pickups
#if defined _RLS_CORE_PICKUPS_INC
	#endinput
#endif
#define _RLS_CORE_PICKUPS_INC


// Entrances (workshops, businesses, houses) and drug withdrawal of one player. A return only ends this player's check.
static const g_house_class_names[][8] = {"Nope", "D", "C", "B", "A"};

// House class 0..3 -> Nope, D, C, B; anything else is shown as A
static House_ClassIndex(h)
{
	new cls = HouseInfo[h][hClass];

	return (cls >= 0 && cls < 4) ? cls : 4;
}


stock Pickups_Withdrawal(i)
{
	if(startnarko[i] == 1)
	{
		if(PlayerInfo[i][pDrugAddiction] >=1000)
		{
			if(send[i] == 0)
			{
				SendClientMessage(i, COLOR_REDD, "У Вас началась ломка");
				SendClientMessage(i, COLOR_WHITE, "Принять дозу: /usedrugs | Вызвать скорую: /c ");
				send[i] = 1;
			}
			ApplyAnimation(i, "CRACK", "crckdeth1", 4.0, true, false, false, false, 0);
			send[i] = 1;
		}
	}
}


stock Pickups_Workshops(i, Float:oldposx, Float:oldposy, Float:oldposz)
{
	new enters[256];

	for(new b = 0; b < sizeof(AvtoInfo); b++)
	{
		if(Pos_InBox(1, oldposx, oldposy, oldposz, AvtoInfo[b][abEntranceX], AvtoInfo[b][abEntranceY], AvtoInfo[b][abEntranceZ]))
		{
			if(AvtoInfo[b][abOwned] == 0)
			{
				format(enters,sizeof(enters), "Желаете купить автомастерскую?");
				Dialog_Open(i, Dialog:Dlg_WorkshopForSale,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Автомастерская продаётся", enters, "Да", "Нет");
				return 1;
			}
			if(AvtoInfo[b][abLocked] == 1) return SendClientMessage(i, COLOR_GRAD1, "Мастерская закрыта");
			if(PlayerInfo[i][pWorkshopKey] == b)
			{
				SetPlayerInterior(i,AvtoInfo[b][abInterior]);
				SetPlayerPos(i,AvtoInfo[b][abExitX],AvtoInfo[b][abExitY],AvtoInfo[b][abExitZ]);
				PlayerInfo[i][pInterior] = AvtoInfo[b][abInterior];
				SetPlayerVirtualWorld(i,AvtoInfo[b][abWorld]);
				SetPlayerFacingAngle(i, 172.8032);
				return 1;
			}
			if(PlayerInfo[i][pJob] == 2)
			{
				AvtoInfo[b][abWorkers] +=1;
				SetPlayerSkin(i,50);
				SetPlayerInterior(i,AvtoInfo[b][abInterior]);
				SetPlayerPos(i,AvtoInfo[b][abExitX],AvtoInfo[b][abExitY],AvtoInfo[b][abExitZ]);
				PlayerInfo[i][pInterior] = AvtoInfo[b][abInterior];
				SetPlayerVirtualWorld(i,AvtoInfo[b][abWorld]);
				SetPlayerFacingAngle(i, 172.8032);
				mechanicJob[i] = b;
				SendClientMessage(i, COLOR_GREEN, "Вы успешно устроились рабочим в автомастерскую %s",AvtoInfo[b][abMessage]);
				SendClientMessage(i, COLOR_WHITE, "Ознакомиться с командами можно в личном меню /mm - Команды сервера");
				SetPlayerAttachedObject( i, 0, 18635, 13, 0.304796, -0.039264, -0.031113, 68.492210, 5.960988, 348.503082, 0.935466, 0.962277, 0.779303 ); //
				return 1;
			}
		}
	}

	return -1;
}


stock Pickups_Businesses(i, Float:oldposx, Float:oldposy, Float:oldposz)
{
	new enters[256];

	for(new b = 0; b < sizeof(BizzInfo); b++)
	{
		if(Pos_InBox(1, oldposx, oldposy, oldposz, BizzInfo[b][bEntranceX], BizzInfo[b][bEntranceY], BizzInfo[b][bEntranceZ]))
		{
			if(BizzInfo[b][bOwned] == 0)
			{
				format(enters,sizeof(enters), "Желаете купить данный бизнес?");
				Dialog_Open(i, Dialog:Dlg_BizForSale,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Бизнес продаётся", enters, "Да", "Нет");
				return 1;
			}
			if(PlayerInfo[i][pBusinessKey] == NO_BUSINESS)
			{
			}
			if(b == 0 || b == 1 || b == 2|| b == 3 ||b == 4 || b == 5 || b == 6)
			{
				if(enterbiz[i] == 0)
				{
					if(BizzInfo[b][bLocked] == 1) return	SendClientMessage(i, COLOR_GRAD1, "Бизнес закрыт");
					format(enters,sizeof(enters), "Желаете войти за %i вирт?",BizzInfo[b][bEntranceCost]);
					Dialog_Open(i, Dialog:Dlg_DoorEnterC,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Вход", enters, "Да", "Нет");
					return 1;
				}
				else
				{
					SetPlayerInterior(i,BizzInfo[b][bInterior]);
					SetPlayerPos(i,BizzInfo[b][bExitX],BizzInfo[b][bExitY],BizzInfo[b][bExitZ]);
					PlayerInfo[i][pInterior] = BizzInfo[b][bInterior];
					SetPlayerVirtualWorld(i,0);
				}
				if(PlayerInfo[i][pBusinessKey] == b)
				{
					if(BizzInfo[b][bLocked] == 1) return SendClientMessage(i, COLOR_GRAD1, "Бизнес закрыт");
					SetPlayerInterior(i,BizzInfo[b][bInterior]);
					SetPlayerPos(i,BizzInfo[b][bExitX],BizzInfo[b][bExitY],BizzInfo[b][bExitZ]);
					PlayerInfo[i][pInterior] = BizzInfo[b][bInterior];
					SetPlayerVirtualWorld(i,0);
					return 1;
				}
			}
			else
			{
				SetPlayerInterior(i,BizzInfo[b][bInterior]);
				SetPlayerPos(i,BizzInfo[b][bExitX],BizzInfo[b][bExitY],BizzInfo[b][bExitZ]);
				PlayerInfo[i][pInterior] = BizzInfo[b][bInterior];
				SetPlayerVirtualWorld(i,0);
			}
		}
	}

	return -1;
}


stock Pickups_Houses(i, Float:oldposx, Float:oldposy, Float:oldposz)
{
	new string[128];

	for(new h = 0; h < sizeof(HouseInfo); h++)
	{
		if(Pos_InBox(0.5, oldposx, oldposy, oldposz, HouseInfo[h][hEntranceX], HouseInfo[h][hEntranceY], HouseInfo[h][hEntranceZ]))
		{
			if(HouseInfo[h][hOwned] == 1)
			{

				new ttextt[32];

				if(Acc_FindOnline(HouseInfo[h][hOwner]) != INVALID_PLAYER_ID) { ttextt = "[{22ff00}Online{F2EEF0}]"; }
				else { ttextt = "[{ff001c}Offline{F2EEF0}]"; }


				new cls = House_ClassIndex(h);

				format(
					string,
					sizeof(string),
					"{F2EEF0}Владелец: {639BE4}%s{F2EEF0}  %s\n{EAEDF0}Класс: {A4F91C}%s\n{F5F7F1}Номер дома: %i",
					HouseInfo[h][hOwner],
					ttextt,
					g_house_class_names[cls],
					h
				);
				Dialog_Open(i, Dialog:Dlg_HouseOccupied,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Дом занят",string,"Войти","Отмена");
				return 1;

			}
			else
			{
				format(string, sizeof(string), "Цена: %i\nКласс: %s\nНомер дома: %i", HouseInfo[h][hValue], g_house_class_names[House_ClassIndex(h)], h);
				Dialog_Open(i, Dialog:Dlg_FlatForSale,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Квартира продается",string,"Купить","Отмена");
				return 1;
			}
		}
	}

	return -1;
}


stock Pickups_CheckPlayer(i)
{
	new ret;
	new Float:oldposx, Float:oldposy, Float:oldposz;

	Pickups_Withdrawal(i);
	GetPlayerPos(i, oldposx, oldposy, oldposz);
	// every entrance is in the main world: players inside houses and other worlds skip the ~700 entrance checks
	if(oldposx!=0.0 && oldposy!=0.0 && oldposz!=0.0 && GetPlayerVirtualWorld(i) == 0)
	{
		ret = Pickups_Workshops(i, oldposx, oldposy, oldposz);

		if(ret != -1)
		{
			return ret;
		}
		ret = Pickups_Businesses(i, oldposx, oldposy, oldposz);

		if(ret != -1)
		{
			return ret;
		}
		ret = Pickups_Houses(i, oldposx, oldposy, oldposz);

		if(ret != -1)
		{
			return ret;
		}
	}

	return 1;
}


public CustomPickups()
{
	foreach (new i : Player)
	{
		Pickups_CheckPlayer(i);
	}

	return 1;
}
