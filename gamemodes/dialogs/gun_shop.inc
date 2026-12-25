// dialogs: gun_shop
#if defined _RLS_DLG_GUN_SHOP_INC
	#endinput
#endif
#define _RLS_DLG_GUN_SHOP_INC

DialogResponse:Dlg_GunBuyConfirm(playerid, response, listitem, inputtext[])
{
	new seller = gunOfferSeller[playerid];
	gunOfferSeller[playerid] = INVALID_PLAYER_ID;

	if(!response)
	{
		return 1;
	}

	if(seller == INVALID_PLAYER_ID || !Auth_SessionOk(seller, gunOfferSession[playerid]))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Предложение устарело");
	}

	new price = gunOfferPrice[playerid], ammo = gunOfferAmmo[playerid];

	if(PlayerInfo[playerid][pCash] < price)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У вас недостаточно денег");
	}

	if(!ProxDetectorS(5.0, seller, playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Продавец отошёл от вас");
	}

	if(PlayerInfo[seller][pMats] < 2 * ammo)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "У продавца не хватает материалов");
	}

	new   msg[128];



	SendClientMessage(seller, 0x6495EDFF, "Вы продали оружие - %s", PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, 0x6495EDFF, "Вы купили оружие у - %s", PlayerInfo[seller][pName]);

	Cash_Add(playerid, -price);
	GivePlayerWeapon(playerid, WEAPON:gunOfferWeapon[playerid], ammo);
	PlayerInfo[seller][pMats] -= 2 * ammo;
	Cash_Add(seller, price);

	format(msg, sizeof msg, "%s сделал оружие из материалов и передал в руки %s", PlayerInfo[seller][pName], PlayerInfo[playerid][pName]);
	ProxDetector(10.0, playerid, msg, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}


DialogResponse:Dlg_GunShopMain(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				new listitems[] = "M4\nAK-47\nMP5";

				Dialog_Open(playerid, Dialog:Dlg_GunShopMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", listitems, "Выбрать", "<< Назад");
				return 1;
			}

			case 1:
			{
				new listitems[] = "Deagle";

				Dialog_Open(playerid, Dialog:Dlg_GunShopSmg, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", listitems, "Выбрать", "<< Назад");
				return 1;
			}

			case 2:
			{
				new listitems[] = "Shotgun";

				Dialog_Open(playerid, Dialog:Dlg_GunShopRifles, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", listitems, "Выбрать", "<< Назад");
				return 1;
			}
		}
	}
	else
	{
		useguns[playerid] = 0;
		return 1;
	}


	return 1;
}

// Shops: 0 = M4, 1 = AK-47, 2 = MP5, 3 = Pistol, 4 = Deagle, 5 = Shotgun. Ammo packs are the same everywhere.
enum
{
	GUN_GROUP_AUTO,
	GUN_GROUP_PISTOLS,
	GUN_GROUP_RIFLES
}

enum E_GUN_SHOP
{
	gsWeapon,
	gsCaption[28],
	gsGroup, // menu the "back" button returns to
	gsPrice[4]
}

static const g_gun_ammo[4] = {50, 100, 250, 500};

static const g_gun_shop[][E_GUN_SHOP] =
{
	{31, "Магазин оружия - (M4)", GUN_GROUP_AUTO, {7500, 10500, 12000, 18500}},
	{30, "Магазин оружия - (AK-47)", GUN_GROUP_AUTO, {7500, 10500, 12000, 18500}},
	{29, "Магазин оружия - (MP5)", GUN_GROUP_AUTO, {6000, 8500, 10000, 14500}},
	{22, "Пистолеты", GUN_GROUP_PISTOLS, {500, 1000, 1500, 3000}},
	{24, "Магазин оружия - (Deagle)", GUN_GROUP_PISTOLS, {4000, 6500, 9500, 13000}},
	{25, "Магазин оружия - (Shotgun)", GUN_GROUP_RIFLES, {4500, 6000, 9500, 11000}}
};

static GunShop_Back(playerid, group)
{
	switch(group)
	{
		case GUN_GROUP_AUTO: Dialog_Open(playerid, Dialog:Dlg_GunShopMenu, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", "M4\nAK-47\nMP5", "Выбрать", "<< Назад");
		case GUN_GROUP_PISTOLS: Dialog_Open(playerid, Dialog:Dlg_GunShopSmg, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", "Deagle", "Выбрать", "<< Назад");
		case GUN_GROUP_RIFLES: Dialog_Open(playerid, Dialog:Dlg_GunShopRifles, DIALOG_STYLE:DIALOG_STYLE_LIST, "Магазин оружия", "Shotgun", "Выбрать", "<< Назад");
	}

	return 1;
}

// Price list shown from the table, so it always matches what is charged
static GunShop_Open(playerid, gun_kind)
{
	new
		dialog[MAX_FUNCTION_NAME],
		list[96];

	switch(gun_kind)
	{
		case 0: dialog = "Dlg_GunShopM4";
		case 1: dialog = "Dlg_GunShopAk47";
		case 2: dialog = "Dlg_GunShopMp5";
		case 3: dialog = "Dlg_GunShopPistols";
		case 4: dialog = "Dlg_GunShopDeagle";
		default: dialog = "Dlg_GunShopShotgun";
	}

	format(list, sizeof list, "%i - $%i\n%i - $%i\n%i - $%i\n%i - $%i",
		g_gun_ammo[0], g_gun_shop[gun_kind][gsPrice][0], g_gun_ammo[1], g_gun_shop[gun_kind][gsPrice][1],
		g_gun_ammo[2], g_gun_shop[gun_kind][gsPrice][2], g_gun_ammo[3], g_gun_shop[gun_kind][gsPrice][3]);

	return Dialog_Open(playerid, dialog, DIALOG_STYLE:DIALOG_STYLE_LIST, g_gun_shop[gun_kind][gsCaption], list, "Выбрать", "<< Назад");
}

static GunShop_Buy(playerid, response, listitem, gun_kind)
{
	useguns[playerid] = 0;

	if(!response)
	{
		return GunShop_Back(playerid, g_gun_shop[gun_kind][gsGroup]);
	}

	if(listitem < 0 || listitem >= sizeof g_gun_ammo)
	{
		return 1;
	}

	new
		money = g_gun_shop[gun_kind][gsPrice][listitem],
		gunname[32];

	if(PlayerInfo[playerid][pCash] < money)
	{
		return SendClientMessage(playerid, COLOR_GREY, "У вас не хватает денег!");
	}

	GetWeaponName(WEAPON:g_gun_shop[gun_kind][gsWeapon], gunname, sizeof gunname);
	GivePlayerWeapon(playerid, WEAPON:g_gun_shop[gun_kind][gsWeapon], g_gun_ammo[listitem]);
	Cash_Add(playerid, -money);
	// the sale is shared between the three mafias (it used to credit the full amount to each)
	MafiaBank[0][nYakuza] += money / 3;
	MafiaBank[0][nRm] += money / 3;
	MafiaBank[0][nLcn] += money - 2 * (money / 3);
	SendClientMessage(playerid, COLOR_WHITE, "Вы купили оружие %s за %i вирт!", gunname, money);

	return GunShop_Open(playerid, gun_kind);
}


DialogResponse:Dlg_GunShopMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GunShopMain,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"Магазин оружия",
			"- Автоматы\n- Пистолеты\n- Винтовки и дробовики",
			"Выбрать",
			"Закрыть"
		);

		return 1;
	}

	if(listitem >= 0 && listitem <= 2)
	{
		GunShop_Open(playerid, listitem);
	}

	return 1;
}


DialogResponse:Dlg_GunShopSmg(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GunShopMain,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"Магазин оружия",
			"- Автоматы\n- Пистолеты\n- Винтовки и дробовики",
			"Выбрать",
			"Закрыть"
		);

		return 1;
	}

	if(listitem == 0)
	{
		GunShop_Open(playerid, 4);
	}

	return 1;
}


DialogResponse:Dlg_GunShopRifles(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		Dialog_Open(
			playerid,
			Dialog:Dlg_GunShopMain,
			DIALOG_STYLE:DIALOG_STYLE_LIST,
			"Магазин оружия",
			"- Автоматы\n- Пистолеты\n- Винтовки и дробовики",
			"Выбрать",
			"Закрыть"
		);

		return 1;
	}

	if(listitem == 0)
	{
		GunShop_Open(playerid, 5);
	}

	return 1;
}


DialogResponse:Dlg_GunShopM4(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 0);
}


DialogResponse:Dlg_GunShopAk47(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 1);
}


DialogResponse:Dlg_GunShopMp5(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 2);
}


DialogResponse:Dlg_GunShopPistols(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 3);
}


DialogResponse:Dlg_GunShopDeagle(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 4);
}


DialogResponse:Dlg_GunShopShotgun(playerid, response, listitem, inputtext[])
{
	return GunShop_Buy(playerid, response, listitem, 5);
}
