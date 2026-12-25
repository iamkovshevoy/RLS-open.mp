// core: helpers
#if defined _RLS_CORE_HELPERS_INC
	#endinput
#endif
#define _RLS_CORE_HELPERS_INC

// Moves a player to an interior point: interior, optional virtual world (-1 = unchanged), position and facing angle
stock Player_Teleport(playerid, interior, Float:x, Float:y, Float:z, Float:angle, virtual_world = -1)
{
	SetPlayerInterior(playerid, interior);

	if(virtual_world != -1)
	{
		SetPlayerVirtualWorld(playerid, virtual_world);
	}

	SetPlayerPos(playerid, x, y, z);
	SetPlayerFacingAngle(playerid, angle);
}


stock maxPlayerID;


forward SurfGuard_Check();

stock GetClosestPlayer(p1)
{
	new x,Float:dis,Float:dis2,player;

	player = -1;
	dis = 99999.99;
	foreach (x : Player)
	{
		if(x != p1)
		{
			dis2 = GetDistanceBetweenPlayers(x,p1);

			if(dis2 < dis && dis2 != -1.00)
			{
				dis = dis2;
				player = x;
			}
		}
	}

	return player;
}


stock IsPlayerApplyAnimation(playerid, const animation[])
{
	if(!GetPlayerAnimationIndex(playerid)) return 0;
	else
	{
		new animlib[32], animname[32];

		GetAnimationName(GetPlayerAnimationIndex(playerid), animlib, sizeof(animlib), animname, sizeof(animname));
		if(!strcmp(animname, animation, true)) return 1;
	}

	return 0;
}

strtok(const string[], &index)
{
	new length = strlen(string);

	while((index < length) && (string[index] <= ' '))
	{
		index++;
	}
	new offset = index;
	new result[20];

	while((index < length) && (string[index] > ' ') && ((index - offset) < (sizeof(result) - 1)))
	{
		result[index - offset] = string[index];
		index++;
	}
	result[index - offset] = EOS;

	return result;
}

forward ProxDetectorS(Float:radi, playerid, targetid);


// same cube test as PlayerToPoint, but on an already known position
stock bool:Pos_InBox(Float:radi, Float:px, Float:py, Float:pz, Float:x, Float:y, Float:z)
{
	new Float:dx = px - x, Float:dy = py - y, Float:dz = pz - z;

	return (dx < radi && dx > -radi && dy < radi && dy > -radi && dz < radi && dz > -radi);
}


stock ClearMarriage(playerid)
{
	if(IsPlayerConnected(playerid))
	{

		Acc_SetStr(PlayerInfo[playerid][pName], "married_to", "");
		Acc_SetInt(PlayerInfo[playerid][pName], "married", 0);
	}

	return 1;
}

// Name of a player or "None" for an invalid / disconnected id
stock PN(playerid)
{
	new name[MAX_PLAYER_NAME + 1];

	if(playerid < 0 || playerid >= MAX_PLAYERS || !IsPlayerConnected(playerid))
	{
		strcat(name, "None");
	}
	else
	{
		strcat(name, PlayerInfo[playerid][pName]);
	}

	return name;
}

forward Player_InRect( playerid, Float:min_x, Float:min_y, Float:max_x, Float:max_y );
stock Name(playerid) {  return PlayerInfo[playerid][pName]; }


stock PlayerToPoint(Float:radi, playerid, Float:x, Float:y, Float:z)
{
	if(IsPlayerConnected(playerid))
	{
		new Float:oldposx, Float:oldposy, Float:oldposz;
		new Float:tempposx, Float:tempposy, Float:tempposz;

		GetPlayerPos(playerid, oldposx, oldposy, oldposz);
		tempposx = (oldposx -x);
		tempposy = (oldposy -y);
		tempposz = (oldposz -z);

		if(((tempposx < radi) && (tempposx > -radi)) && ((tempposy < radi) && (tempposy > -radi)) && ((tempposz < radi) && (tempposz > -radi)))
		{
			return 1;
		}
	}

	return 0;
}


stock Cash_Get(playerid)
{
	return PlayerInfo[playerid][pCash];
}


stock Weapons_Reset(playerid)
{
	PlayerInfo[playerid][pWeaponSlot2] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot3] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot4] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot5] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot6] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot7] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlot8] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo2] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo3] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo4] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo5] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo6] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo7] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo8] = 0;//Оружие слот 2
	PlayerInfo[playerid][pWeaponSlotAmmo9] = 0;//Оружие слот 2
	ResetPlayerWeapons(playerid);

	return 1;
}

// Money Anticheat
UnLockCar(carid)
{
	foreach (new i : Player)
	{
		gCarLock[carid] = 0;
		GetVehicleParamsEx(carid,vehEngine,vehLights,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
		SetVehicleParamsEx(carid,vehEngine,vehLights,vehAlarm,VEHICLE_PARAMS_OFF,vehBonnet,vehBoot,vehObjective);
		SetVehicleParamsForPlayer(carid,i,0,0);
	}
}


public Menus_Create()
{
#if defined __DEBUG
	print("Menu");
#endif
	ChoseSkin = CreateMenu("Skin", 1, 50.0, 160.0, 90.0);
	AddMenuItem(ChoseSkin,0,">> Next");
	AddMenuItem(ChoseSkin,0,"Done");

	bomj[0] = CreateMenu("Victim", 1, 50.0, 160.0, 90.0);
	AddMenuItem(bomj[0] ,0,">> Next");
	AddMenuItem(bomj[0] ,0,"Save");

	bomj[1] = CreateMenu("Victim", 1, 50.0, 160.0, 90.0);
	AddMenuItem(bomj[1] ,0,">> Next>");
	AddMenuItem(bomj[1] ,0,"Save");

	skinShopMenu[0] = CreateMenu("BuySkin", 1, 50.0, 160.0, 140.0);//М
	AddMenuItem(skinShopMenu[0],0,">> Next");
	AddMenuItem(skinShopMenu[0],0,"Buy");
	AddMenuItem(skinShopMenu[0],0,"Exit");

	skinShopMenu[1] = CreateMenu("BuySkin", 1, 50.0, 160.0, 140.0);//Ж
	AddMenuItem(skinShopMenu[1],0,">> Next");
	AddMenuItem(skinShopMenu[1],0,"Buy");
	AddMenuItem(skinShopMenu[1],0,"Exit");

}
SetPosInFrontOfPlayer(playerid,giveplayerid,Float:distance)
{
	new Float:x,Float:y,Float:z,Float:a;

	GetPlayerPos(playerid, x, y,z);
	GetPlayerFacingAngle(playerid, a);
	x += (distance * floatsin(-a, degrees));
	y += (distance * floatcos(-a, degrees));
	SetPlayerPos(giveplayerid,x,y,z);
	SetPlayerFacingAngle(giveplayerid,a);
}
GetXYInFrontOfPlayer(playerid, &Float:x, &Float:y, Float:distance)
{
	new Float:a;

	GetPlayerPos(playerid, x, y, a);
	if(IsPlayerInAnyVehicle(playerid)) GetVehicleZAngle(GetPlayerVehicleID(playerid), a);
	else GetPlayerFacingAngle(playerid, a);
	x += (distance * floatsin(-a, degrees));
	y += (distance * floatcos(-a, degrees));

	return 1;
}
forward Speedometer_Update(playerid);

new WebSites[][] ={".ws",".ru",".tk",".com","www.",".org",".net",".cc",".рф",".by",".biz",".su",".info"};
new delimiters[]={'.', ' ', ',', '*', '/', ';', '\\', '|'};

//Advancing spectated player to next valid player: BACKWARDS
stock ConnectedPlayers()
{
	return Iter_Count(Player);
}
forward StartLoading(playerid);
public StartLoading(playerid)
{
	loadtimer[playerid] = 0;

	if(!IsPlayerConnected(playerid))
	{
		return 1;
	}

	TogglePlayerControllable(playerid, true);
	new tmpcar = GetPlayerVehicleID(playerid);

	// the player may have left the van during the 7 seconds
	if(tmpcar < mater[0] || tmpcar > mater[5] || GetVehicleModel(tmpcar) != 499)
	{
		return 1;
	}
	new string[100];

	//		new nearveh = GetNearestVehicle(playerid);
	new Float:X,Float:Y,Float:Z;

	//	 new vehicle = GetPlayerVehicleID(playerid);
	GetVehiclePos(GetPlayerVehicleID(playerid), X, Y, Z);
	GetXYInFrontOfPlayer(playerid, X, Y, -4.5);
	SetVehicleParamsEx(GetPlayerVehicleID(playerid),VEHICLE_PARAMS_OFF,VEHICLE_PARAMS_OFF,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
	avtopick[tmpcar] = _:CreateDynamicPickup(19197, 23, X, Y, Z+0.5, 0);
	format(string, sizeof(string), "%i/5000",Mater[tmpcar-mater[0]][zLoad]);
	JobText1[tmpcar] = Create3DTextLabel(string,COLOR_YELLOW,X,Y,Z+0.3,40.0,0,true);
	SendClientMessage(playerid, TEAM_GROVE_COLOR, "В Фургоне: %i/5000", Mater[tmpcar-mater[0]][zLoad]);
	SendClientMessage(playerid, COLOR_WHITE, "Заполните фургон строительными материалами...");
	Cp_Clear(playerid);
	startjob[tmpcar] = 1;
	usemats[playerid] = 1;
	RemovePlayerFromVehicleRich(playerid);
	GruzCP[playerid] = 1;
	CP[playerid] = 0;

	return 1;
}
forward ChangeName(playerid);
stock ChangeName(playerid)
{

	new string[256];
	new key = PlayerInfo[playerid][pHouseKey];

	// the old name has to be read before the house owner is compared with it (it used to be an empty string here)

	if(key >= 0 && key < sizeof(HouseInfo) && strcmp(PlayerInfo[playerid][pName], HouseInfo[key][hOwner], true) == 0)
	{
		strmid(HouseInfo[key][hOwner], changenam, 0, strlen(changenam), 255);
	}
	key = PlayerInfo[playerid][pBusinessKey];
	if(key != NO_BUSINESS)
	{
		if(key >= 100)
		{
			key -= 100;

			if(key < sizeof(SBizzInfo))
			{
				strmid(SBizzInfo[key][sbOwner], changenam, 0, strlen(changenam), 255);
			}
		}
		else if(key >= 0 && key < sizeof(BizzInfo))
		{
			strmid(BizzInfo[key][bOwner], changenam, 0, strlen(changenam), 255);
		}
		OnPropUpdate();
	}
	SetPlayerName(playerid, changenam);
	GetPlayerName(playerid, PlayerInfo[playerid][pName], MAX_PLAYER_NAME + 1);
	mysql_format(g_sql, string, sizeof(string), "UPDATE `"ACC_TABLE"` SET `name` = '%e' WHERE `id` = %i", changenam, g_acc_id[playerid]); // audit mysql: rename account
	mysql_tquery(g_sql, string);
	SendClientMessageToAll(COLOR_LIGHTRED, " << %s сменил имя на %s >>",PlayerInfo[playerid][pName],changenam);
	Dialog_Open(playerid, Dialog:Dlg_ChangeNick,DIALOG_STYLE:DIALOG_STYLE_INPUT,"Смена пароля","    Введите Ваш новый пароль     ","Принять","");
	PlayerInfo[playerid][pIpCheck] = 0;

	return 1;
}
Convert(number)
{
	new hours = 0, mins = 0, secs = 0, string[100];
	hours = floatround(number / 3600);
	mins = floatround((number / 60) - (hours * 60));
	secs = floatround(number - ((hours * 3600) + (mins * 60)));

	if(hours > 0)
	{
		format(string, 100, "%i:%02im:%02is", hours, mins, secs);
	}
	else
	{
		format(string, 100, "%i:%02i", mins, secs);
	}

	return string;
}

forward Afk_Count();
stock Hit_Search(playerid)
{

	new searchhit = 0;

	foreach (new i : Player)
	{
		if(searchhit == 0)
		{
			if(PlayerInfo[i][pBounty] > 0 && GotHit[i] == 0 && PlayerInfo[i][pMember] != 23)
			{
				searchhit = 1;
				hitfound = 1;
				legacyHitId = i;
				foreach (new k : Player)
				{
					if(PlayerInfo[k][pMember] == 23 || PlayerInfo[k][pLeader] == 23)
					{
						SendClientMessage(k, COLOR_WHITE, "|__________________ Новости агентства ____________________|");
						SendClientMessage(k, COLOR_DBLUE, "*** Входящее сообщение: Доступна новая цель. ***");
						SendClientMessage(k, COLOR_DBLUE, "Персона: %s   ID: %i   Сумма: $%i", PlayerInfo[i][pName], i, PlayerInfo[i][pBounty]);
						SendClientMessage(k, COLOR_YELLOW, "Используйте givehit id, чтобы выдать заказ наемнику.");
						SendClientMessage(k, COLOR_WHITE, "|________________________________________________________|");
					}
				}
				return 0;
			}
		}
	}
	if(searchhit == 0)
	{
		SendClientMessage(playerid, COLOR_GREY, "   Нету доступных контрактов!");
	}

	return 0;
}


stock Skill_BarText(Slashes,Points)
{
	new SlashesAndPoints[160];
	new Slash[2] = "|";
	new Point[2] = "'";

	for(new i = 0; i < Slashes; i++) strcat(SlashesAndPoints, Slash);
	for(new i = 0; i < Points; i++) strcat(SlashesAndPoints, Point);

	return SlashesAndPoints;
}


stock SetPlayerSkills(playerid)
{
	if(PlayerInfo[playerid][pSilencedPistol] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, 0);
	if(PlayerInfo[playerid][pDesertEagle] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, 0);
	if(PlayerInfo[playerid][pShotgun] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, 0);
	if(PlayerInfo[playerid][pMP5] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, 0);
	if(PlayerInfo[playerid][pAK47] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, 0);
	if(PlayerInfo[playerid][pM4] >= 100) SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 999); else SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, 0);

	return true;
}

// ---- Module layout (see refactor/architecture.md) ----
// core/      shared game logic moved out of this file: broadcasts, classifiers, timers, zones, races ...
// modules/   data layer and auth (MySQL accounts, properties, key/value store, bcrypt auth)
// commands/  Pawn.CMD commands grouped by domain (shared.inc holds helpers used by several domains)
// dialogs/   mdialog handlers grouped by topic (shared.inc holds helpers used by several topics)
// Order matters: core -> modules/auth -> commands -> dialogs. Do not reorder without a compile check.

// Every bought house gets this sum on its account for free, so it is never paid out (otherwise buying and selling a house would give money)
#define HOUSE_START_TAKINGS (100)

// The house is being sold: gives the owner the money they put on the house account, returns the paid sum
stock House_RefundTakings(playerid, house)
{
	new refund = HouseInfo[house][hTakings] - HOUSE_START_TAKINGS;

	if(refund <= 0)
	{
		return 0;
	}

	HouseInfo[house][hTakings] = HOUSE_START_TAKINGS;
	Cash_Add(playerid, refund);

	return refund;
}

// The hitman left the server or the Agency: the target can be given to another hitman
stock Hit_Release(hitman)
{
	new target = GoChase[hitman];
	GoChase[hitman] = 999;

	if(target < 0 || target >= MAX_PLAYERS || GotHit[target] == 0 || GetChased[target] != hitman)
	{
		return 0;
	}

	GetChased[target] = 999;
	GotHit[target] = 0;

	return 1;
}

// An open contract: the player has a bounty, is not chased yet and is not from the Agency
stock bool:Hit_IsOpen(target)
{
	return PlayerInfo[target][pBounty] > 0 && GotHit[target] == 0 && PlayerInfo[target][pMember] != FACTION_HITMAN && PlayerInfo[target][pLeader] != FACTION_HITMAN;
}

// Gives the contract to the hitman (Givehit in /portable, /takecontract); both ids are checked by the caller
stock Hit_Assign(hitman, target)
{
	GoChase[hitman] = target;
	GetChased[target] = hitman;
	GotHit[target] = 1;

	return 1;
}
