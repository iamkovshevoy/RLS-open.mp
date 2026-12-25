// core: weapons
#if defined _RLS_CORE_WEAPONS_INC
	#endinput
#endif
#define _RLS_CORE_WEAPONS_INC

//======================Античит=================================================

//stock GetWeaponNameEx(id, name[], len) return format(name,len, "%s", GunNames[id]);

stock IsAPistol(gunid)
{
	if(gunid >= 22 && gunid <=24)
	{
		return 1;
	}

	return 0;
}


stock IsAGirlsStuff(gunid)
{
	if(gunid >= 10 && gunid <= 15 || gunid == 46)
	{
		return 1;
	}

	return 0;
}


stock IsAGrenade(gunid)
{
	if((gunid >= 16 && gunid <= 18) || gunid == 39)
	{
		return 1;
	}

	return 0;
}


stock IsAShotgun(gunid)
{
	if(gunid >= 25 && gunid <= 27)
	{
		return 1;
	}

	return 0;
}


stock IsAMachineGun(gunid)
{
	if(gunid == 28 || gunid == 29 || gunid == 32)
	{
		return 1;
	}

	return 0;
}


stock IsAnAssault(gunid)
{
	if(gunid == 30 || gunid == 31)
	{
		return 1;
	}

	return 0;
}


stock IsARifle(gunid)
{
	if(gunid == 33 || gunid == 34)
	{
		return 1;
	}

	return 0;
}


stock IsAHeavyAssault(gunid)//базуки
{
	if(gunid >= 35 && gunid <= 37 )
	{
		return 1;
	}

	return 0;
}


stock IsAStuff1(gunid)//Баллончик
{
	if(gunid >= 41 && gunid <= 43 )
	{
		return 1;
	}

	return 0;
}


stock GiveRichGun(playerid,weaponid,ammo)
{
	if(IsAPistol(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot2] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo2] += ammo;
	}
	else if(IsAShotgun(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot3] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo3] += ammo;
	}
	else if(IsAMachineGun(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot4] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo4] += ammo;
	}
	else if(IsAnAssault(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot5] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo5] += ammo;
	}
	else if(IsARifle(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot6] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo6] += ammo;
	}
	else if(IsAHeavyAssault(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot7] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo7] += ammo;
	}
	else if(IsAGrenade(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot8] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo8] += ammo;
	}
	else if(IsAStuff1(weaponid))
	{
		PlayerInfo[playerid][pWeaponSlot9] = weaponid;
		PlayerInfo[playerid][pWeaponSlotAmmo9] += ammo;
	}
	else if(IsAGirlsStuff(weaponid))
	{
	}
	GivePlayerWeapon(playerid,WEAPON:weaponid,ammo);

	return 1;
}
