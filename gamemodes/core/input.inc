// core: input
#if defined _RLS_CORE_INPUT_REST_INC
	#endinput
#endif
#define _RLS_CORE_INPUT_REST_INC

public OnPlayerUpdate(playerid)
{

	new carid = GetPlayerVehicleID(playerid);

	if(Works[playerid] == true && JobCP[playerid] == 2)
	{
		if(IsPlayerApplyAnimation(playerid, "FALL_back") ||
			IsPlayerApplyAnimation(playerid, "FALL_collapse") ||
			IsPlayerApplyAnimation(playerid, "FALL_fall") ||
			IsPlayerApplyAnimation(playerid, "FALL_front") ||
			IsPlayerApplyAnimation(playerid, "FALL_glide") ||
			IsPlayerApplyAnimation(playerid, "FALL_land") ||
			IsPlayerApplyAnimation(playerid, "FALL_skyDive") ||
			IsPlayerApplyAnimation(playerid, "JUMP_glide") ||
			IsPlayerApplyAnimation(playerid, "JUMP_land") ||
			IsPlayerApplyAnimation(playerid, "JUMP_launch") ||
			IsPlayerApplyAnimation(playerid, "JUMP_launch_R"))
		{
			bagCarrySeconds[playerid] =1;
			if(PlayerToPoint(2.0,playerid,278.7468,1797.6921,17.6406)) return 1;
			SendClientMessage(playerid,COLOR_RED,"Вы уронили мешок!");
			Cp_Clear(playerid);
			ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:1);
			if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
			Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
			JobCP[playerid] = 1;
		}
	}
	iNewPlayerAmmo[playerid] = GetPlayerAmmo(playerid);

	if(iNewPlayerAmmo[playerid] != iPlayerAmmo[playerid])
	{
		OnPlayerAmmoChange(playerid, iNewPlayerAmmo[playerid], iPlayerAmmo[playerid]);
		iPlayerAmmo[playerid] = iNewPlayerAmmo[playerid];
	}

	//	new State = GetPlayerState(playerid);
	if(carid != 0)
	{
		new update_speed = (PlayerInfo[playerid][pAdmin] == 0 && !g_kick_pending[playerid] && !IsAPlane(carid)) ? SpeedVehicle(playerid) : 0;

		if(update_speed > 150)
		{
			GetVehicleParamsEx(carid,vehEngine,vehLights,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
		}

		if(update_speed > 150 && vehEngine == 0)
		{
			SendClientMessage(playerid, COLOR_LIGHTRED, "Вы были кикнуты по подозрению в читерстве");
			SendClientMessage(playerid, COLOR_LIGHTRED, "Удалите чит программу, чтобы продолжить игру на сервере");
			DelayKick(playerid);
		}
	}
	if(!g_kick_pending[playerid] && GetPlayerSpecialAction(playerid) == SPECIAL_ACTION_USEJETPACK)
	{
		PlayerInfo[playerid][pWarns] += 1;
		if(PlayerInfo[playerid][pWarns] >= 3)
		{
			SendClientMessageToAll(COLOR_LIGHTRED, "[Античит]: %s был забанен за использование читов [3 предупреждения]", PlayerInfo[playerid][pName]);
			PlayerInfo[playerid][pMember] = 0;
			PlayerInfo[playerid][pLeader] = 0;
			PlayerInfo[playerid][pLocked] = 1;
			DelayKick(playerid);
			return 1;
		}
		SendClientMessageToAll(COLOR_LIGHTRED, "[Античит]: %s получил Warn за использование читов",PlayerInfo[playerid][pName]);
		PlayerInfo[playerid][pMember] = 0;
		PlayerInfo[playerid][pLeader] = 0;
		DelayKick(playerid);
	}
	if(IsPlayerConnected(playerid))
	{
		PlayerEx[playerid][TickEx]++;
	}
	new vehicleID;

	vehicleID = GetPlayerVehicleID(playerid);
	new WEAPON:heldWeapon = GetPlayerWeapon(playerid);

	if(vehicleID != 0 && (heldWeapon == WEAPON_DEAGLE || heldWeapon == WEAPON_SHOTGSPA || heldWeapon == WEAPON_SAWEDOFF || heldWeapon == WEAPON_MINIGUN || heldWeapon == WEAPON_MP5))
	{//если игрок в тачке и у него в руках десерт игл, обрезы, боевой дробовик или миниган(добавил, потому что глупо смотрится)
		SetPlayerArmedWeapon(playerid,WEAPON:0);//то меняем оружие на кулаки
	}

	return 1;
}


public OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)//Клик меню
{
	if(PlayerInfo[playerid][pAdmin] >= 1)
	{
		new string[300];

		format(
			string,
			sizeof(string),
			"- Статистика персонажа\n- Тп к игроку\n- Тп к себе\n- Бан чата\n- Изменить аккаунт\n- Посадить игрока\n- Следить\n- Уволить"
		);
		Dialog_Open(playerid, Dialog:Dlg_AdminPanel,DIALOG_STYLE:DIALOG_STYLE_LIST,"Админ панель",string,"Ок","Отмена");
		ChosenPlayer[playerid] = clickedplayerid;
	}
	if(PlayerInfo[playerid][pMember]==11)
	{
		if(duty[playerid] ==0) return SendClientMessage(playerid,COLOR_GRAD1,"Вам нужно начать рабочий день в автошколе");
		new listitems[] = "- Водительские права\n- Лицензия на полёты\n- Лицензия на рыбную ловлю\n- Лицензия на вождение водного транспорта\n- Лицензия на оружие\n- Начать урок\n- Завершить урок\n- Лицензия на бизнес\n- Автомобильный номер";

		Dialog_Open(playerid, Dialog:Dlg_GiveLicenses, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выдача лицензий:", listitems, "Ок", "Отмена");
		ChosenPlayer[playerid] = clickedplayerid;
	}

	return 1;
}


public OnPlayerAmmoChange(playerid, newammo, oldammo)
{
	if(newammo < oldammo)
	{
		Shot[playerid]++;
		switch(_:GetPlayerWeapon(playerid))
		{
			case 24: if(Shot[playerid] >= 25 && PlayerInfo[playerid][pDesertEagle] < 100) PlayerInfo[playerid][pDesertEagle]++, Shot[playerid] = 0, SaveAccounts();
			case 23: if(Shot[playerid] >= 25 && PlayerInfo[playerid][pSilencedPistol] < 100) PlayerInfo[playerid][pSilencedPistol]++, Shot[playerid] = 0, SaveAccounts();
			case 25: if(Shot[playerid] >= 50 && PlayerInfo[playerid][pShotgun] < 100) PlayerInfo[playerid][pShotgun]++, Shot[playerid] = 0, SaveAccounts();
			case 29: if(Shot[playerid] >= 50 && PlayerInfo[playerid][pMP5] < 100) PlayerInfo[playerid][pMP5]++, Shot[playerid] = 0, SaveAccounts();
			case 30: if(Shot[playerid] >= 50 && PlayerInfo[playerid][pAK47] < 100) PlayerInfo[playerid][pAK47]++, Shot[playerid] = 0, SaveAccounts();
			case 31: if(Shot[playerid] >= 50 && PlayerInfo[playerid][pM4] < 100) PlayerInfo[playerid][pM4]++, Shot[playerid] = 0, SaveAccounts();
		}
	}

	return true;
}
