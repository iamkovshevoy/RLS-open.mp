// core: menu events
#if defined _RLS_CORE_MENU_EVENTS_INC
	#endinput
#endif
#define _RLS_CORE_MENU_EVENTS_INC

enum
{
	SKIN_GRP_BOMJ_0,
	SKIN_GRP_BOMJ_1,
	SKIN_GRP_JOIN_01,
	SKIN_GRP_JOIN_02,
	SKIN_GRP_JOIN_03,
	SKIN_GRP_JOIN_04,
	SKIN_GRP_JOIN_05,
	SKIN_GRP_JOIN_06,
	SKIN_GRP_JOIN_07,
	SKIN_GRP_JOIN_08,
	SKIN_GRP_JOIN_09,
	SKIN_GRP_JOIN_10,
	SKIN_GRP_JOIN_11,
	SKIN_GRP_JOIN_12,
	SKIN_GRP_JOIN_13,
	SKIN_GRP_JOIN_14,
	SKIN_GRP_JOIN_15,
	SKIN_GRP_JOIN_16,
	SKIN_GRP_JOIN_17,
	SKIN_GRP_JOIN_18,
	SKIN_GRP_JOIN_19,
	SKIN_GRP_JOIN_20,
	SKIN_GRP_JOIN_21,
	SKIN_GRP_JOIN_22,
	SKIN_GRP_JOIN_23,
	SKIN_GRP_JOIN_24,
	SKIN_GRP_SHOP_0,
	SKIN_GRP_SHOP_1
}

enum E_SKIN_STEP
{
	skGroup,
	skPlace,
	skNext,
	skSource, // 0 = JoinPed, 1 = Peds
	skIndex,
	skInvite, // 1 = InviteSkin, 0 = ChosenSkin
	skPrice // -1 = no price line
}

static const g_skin_steps[][E_SKIN_STEP] =
{
	// SKIN_GRP_BOMJ_0: newbie menu 1
	{SKIN_GRP_BOMJ_0, 1, 2, 0, 96, 0, -1},
	{SKIN_GRP_BOMJ_0, 2, 3, 0, 97, 0, -1},
	{SKIN_GRP_BOMJ_0, 3, 4, 0, 98, 0, -1},
	{SKIN_GRP_BOMJ_0, 4, 5, 0, 99, 0, -1},
	{SKIN_GRP_BOMJ_0, 5, 6, 0, 100, 0, -1},
	{SKIN_GRP_BOMJ_0, 6, 1, 0, 101, 0, -1},
	// SKIN_GRP_BOMJ_1: newbie menu 2
	{SKIN_GRP_BOMJ_1, 1, 2, 0, 103, 0, -1},
	{SKIN_GRP_BOMJ_1, 2, 1, 0, 104, 0, -1},
	// SKIN_GRP_JOIN_01: faction skin menu, case 1
	{SKIN_GRP_JOIN_01, 1, 2, 0, 0, 1, -1},
	{SKIN_GRP_JOIN_01, 2, 3, 0, 1, 1, -1},
	{SKIN_GRP_JOIN_01, 3, 4, 0, 2, 1, -1},
	{SKIN_GRP_JOIN_01, 4, 5, 0, 3, 1, -1},
	{SKIN_GRP_JOIN_01, 5, 6, 0, 4, 1, -1},
	{SKIN_GRP_JOIN_01, 6, 7, 0, 5, 1, -1},
	{SKIN_GRP_JOIN_01, 7, 8, 0, 6, 1, -1},
	{SKIN_GRP_JOIN_01, 8, 1, 0, 7, 1, -1},
	// SKIN_GRP_JOIN_02: faction skin menu, case 2
	{SKIN_GRP_JOIN_02, 1, 2, 0, 8, 1, -1},
	{SKIN_GRP_JOIN_02, 2, 3, 0, 9, 1, -1},
	{SKIN_GRP_JOIN_02, 3, 4, 0, 10, 1, -1},
	{SKIN_GRP_JOIN_02, 4, 5, 0, 11, 1, -1},
	{SKIN_GRP_JOIN_02, 5, 6, 0, 12, 1, -1},
	{SKIN_GRP_JOIN_02, 6, 1, 0, 13, 1, -1},
	// SKIN_GRP_JOIN_03: faction skin menu, case 3
	{SKIN_GRP_JOIN_03, 1, 2, 0, 91, 1, -1},
	{SKIN_GRP_JOIN_03, 2, 1, 0, 89, 1, -1},
	// SKIN_GRP_JOIN_04: faction skin menu, case 4
	{SKIN_GRP_JOIN_04, 1, 2, 0, 16, 1, -1},
	{SKIN_GRP_JOIN_04, 2, 3, 0, 17, 1, -1},
	{SKIN_GRP_JOIN_04, 3, 4, 0, 18, 1, -1},
	{SKIN_GRP_JOIN_04, 4, 5, 0, 19, 1, -1},
	{SKIN_GRP_JOIN_04, 5, 1, 0, 20, 1, -1},
	// SKIN_GRP_JOIN_05: faction skin menu, case 5
	{SKIN_GRP_JOIN_05, 1, 2, 0, 21, 1, -1},
	{SKIN_GRP_JOIN_05, 2, 3, 0, 22, 1, -1},
	{SKIN_GRP_JOIN_05, 3, 4, 0, 23, 1, -1},
	{SKIN_GRP_JOIN_05, 4, 1, 0, 24, 1, -1},
	// SKIN_GRP_JOIN_06: faction skin menu, case 6
	{SKIN_GRP_JOIN_06, 1, 2, 0, 25, 1, -1},
	{SKIN_GRP_JOIN_06, 2, 3, 0, 26, 1, -1},
	{SKIN_GRP_JOIN_06, 3, 4, 0, 27, 1, -1},
	{SKIN_GRP_JOIN_06, 4, 5, 0, 28, 1, -1},
	{SKIN_GRP_JOIN_06, 5, 6, 0, 124, 1, -1},
	{SKIN_GRP_JOIN_06, 6, 1, 0, 125, 1, -1},
	// SKIN_GRP_JOIN_07: faction skin menu, case 7
	{SKIN_GRP_JOIN_07, 1, 2, 0, 29, 1, -1},
	{SKIN_GRP_JOIN_07, 2, 3, 0, 30, 1, -1},
	{SKIN_GRP_JOIN_07, 3, 4, 0, 31, 1, -1},
	{SKIN_GRP_JOIN_07, 4, 5, 0, 32, 1, -1},
	{SKIN_GRP_JOIN_07, 5, 1, 0, 33, 1, -1},
	// SKIN_GRP_JOIN_08: faction skin menu, case 8
	{SKIN_GRP_JOIN_08, 1, 2, 0, 46, 1, -1},
	{SKIN_GRP_JOIN_08, 2, 3, 0, 47, 1, -1},
	{SKIN_GRP_JOIN_08, 3, 1, 0, 118, 1, -1},
	// SKIN_GRP_JOIN_09: faction skin menu, case 9
	{SKIN_GRP_JOIN_09, 1, 2, 0, 42, 1, -1},
	{SKIN_GRP_JOIN_09, 2, 3, 0, 43, 1, -1},
	{SKIN_GRP_JOIN_09, 3, 4, 0, 44, 1, -1},
	{SKIN_GRP_JOIN_09, 4, 1, 0, 45, 1, -1},
	// SKIN_GRP_JOIN_10: faction skin menu, case 10
	{SKIN_GRP_JOIN_10, 1, 2, 0, 34, 1, -1},
	{SKIN_GRP_JOIN_10, 2, 3, 0, 35, 1, -1},
	{SKIN_GRP_JOIN_10, 3, 4, 0, 36, 1, -1},
	{SKIN_GRP_JOIN_10, 4, 5, 0, 37, 1, -1},
	{SKIN_GRP_JOIN_10, 5, 6, 0, 38, 1, -1},
	{SKIN_GRP_JOIN_10, 6, 7, 0, 39, 1, -1},
	{SKIN_GRP_JOIN_10, 7, 8, 0, 40, 1, -1},
	{SKIN_GRP_JOIN_10, 8, 1, 0, 41, 1, -1},
	// SKIN_GRP_JOIN_11: faction skin menu, case 11
	{SKIN_GRP_JOIN_11, 1, 2, 0, 48, 1, -1},
	{SKIN_GRP_JOIN_11, 2, 3, 0, 49, 1, -1},
	{SKIN_GRP_JOIN_11, 3, 4, 0, 50, 1, -1},
	{SKIN_GRP_JOIN_11, 4, 1, 0, 51, 1, -1},
	// SKIN_GRP_JOIN_12: faction skin menu, case 12
	{SKIN_GRP_JOIN_12, 1, 2, 0, 74, 1, -1},
	{SKIN_GRP_JOIN_12, 2, 3, 0, 75, 1, -1},
	{SKIN_GRP_JOIN_12, 3, 4, 0, 76, 1, -1},
	{SKIN_GRP_JOIN_12, 4, 1, 0, 119, 1, -1},
	// SKIN_GRP_JOIN_13: faction skin menu, case 13
	{SKIN_GRP_JOIN_13, 1, 2, 0, 80, 1, -1},
	{SKIN_GRP_JOIN_13, 2, 3, 0, 81, 1, -1},
	{SKIN_GRP_JOIN_13, 3, 4, 0, 82, 1, -1},
	{SKIN_GRP_JOIN_13, 4, 1, 0, 121, 1, -1},
	// SKIN_GRP_JOIN_14: faction skin menu, case 14
	{SKIN_GRP_JOIN_14, 1, 2, 0, 60, 1, -1},
	{SKIN_GRP_JOIN_14, 2, 3, 0, 61, 1, -1},
	{SKIN_GRP_JOIN_14, 3, 4, 0, 62, 1, -1},
	{SKIN_GRP_JOIN_14, 4, 5, 0, 63, 1, -1},
	{SKIN_GRP_JOIN_14, 5, 1, 0, 64, 1, -1},
	// SKIN_GRP_JOIN_15: faction skin menu, case 15
	{SKIN_GRP_JOIN_15, 1, 2, 0, 65, 1, -1},
	{SKIN_GRP_JOIN_15, 2, 3, 0, 66, 1, -1},
	{SKIN_GRP_JOIN_15, 3, 4, 0, 67, 1, -1},
	{SKIN_GRP_JOIN_15, 4, 5, 0, 68, 1, -1},
	{SKIN_GRP_JOIN_15, 5, 6, 0, 69, 1, -1},
	{SKIN_GRP_JOIN_15, 6, 7, 0, 70, 1, -1},
	{SKIN_GRP_JOIN_15, 7, 1, 0, 122, 1, -1},
	// SKIN_GRP_JOIN_16: faction skin menu, case 16
	{SKIN_GRP_JOIN_16, 1, 2, 0, 85, 1, -1},
	{SKIN_GRP_JOIN_16, 2, 3, 0, 86, 1, -1},
	{SKIN_GRP_JOIN_16, 3, 4, 0, 87, 1, -1},
	{SKIN_GRP_JOIN_16, 4, 1, 0, 88, 1, -1},
	// SKIN_GRP_JOIN_17: faction skin menu, case 17
	{SKIN_GRP_JOIN_17, 1, 2, 0, 71, 1, -1},
	{SKIN_GRP_JOIN_17, 2, 3, 0, 72, 1, -1},
	{SKIN_GRP_JOIN_17, 3, 4, 0, 73, 1, -1},
	{SKIN_GRP_JOIN_17, 4, 1, 0, 123, 1, -1},
	// SKIN_GRP_JOIN_18: faction skin menu, case 18
	{SKIN_GRP_JOIN_18, 1, 2, 0, 77, 1, -1},
	{SKIN_GRP_JOIN_18, 2, 3, 0, 78, 1, -1},
	{SKIN_GRP_JOIN_18, 3, 4, 0, 79, 1, -1},
	{SKIN_GRP_JOIN_18, 4, 1, 0, 120, 1, -1},
	// SKIN_GRP_JOIN_19: faction skin menu, case 19
	{SKIN_GRP_JOIN_19, 1, 2, 0, 91, 1, -1},
	{SKIN_GRP_JOIN_19, 2, 1, 0, 89, 1, -1},
	// SKIN_GRP_JOIN_20: faction skin menu, case 20
	{SKIN_GRP_JOIN_20, 1, 2, 0, 85, 1, -1},
	{SKIN_GRP_JOIN_20, 2, 3, 0, 86, 1, -1},
	{SKIN_GRP_JOIN_20, 3, 4, 0, 87, 1, -1},
	{SKIN_GRP_JOIN_20, 4, 1, 0, 88, 1, -1},
	// SKIN_GRP_JOIN_21: faction skin menu, case 21
	{SKIN_GRP_JOIN_21, 1, 2, 0, 52, 1, -1},
	{SKIN_GRP_JOIN_21, 2, 3, 0, 53, 1, -1},
	{SKIN_GRP_JOIN_21, 3, 4, 0, 54, 1, -1},
	{SKIN_GRP_JOIN_21, 4, 5, 0, 55, 1, -1},
	{SKIN_GRP_JOIN_21, 5, 6, 0, 56, 1, -1},
	{SKIN_GRP_JOIN_21, 6, 7, 0, 57, 1, -1},
	{SKIN_GRP_JOIN_21, 7, 8, 0, 58, 1, -1},
	{SKIN_GRP_JOIN_21, 8, 1, 0, 59, 1, -1},
	// SKIN_GRP_JOIN_22: faction skin menu, case 22
	{SKIN_GRP_JOIN_22, 1, 2, 0, 16, 1, -1},
	{SKIN_GRP_JOIN_22, 2, 3, 0, 17, 1, -1},
	{SKIN_GRP_JOIN_22, 3, 4, 0, 18, 1, -1},
	{SKIN_GRP_JOIN_22, 4, 5, 0, 19, 1, -1},
	{SKIN_GRP_JOIN_22, 5, 1, 0, 20, 1, -1},
	// SKIN_GRP_JOIN_23: faction skin menu, case 23
	{SKIN_GRP_JOIN_23, 1, 2, 0, 105, 1, -1},
	{SKIN_GRP_JOIN_23, 2, 3, 0, 106, 1, -1},
	{SKIN_GRP_JOIN_23, 3, 4, 0, 107, 1, -1},
	{SKIN_GRP_JOIN_23, 4, 5, 0, 108, 1, -1},
	{SKIN_GRP_JOIN_23, 5, 1, 0, 109, 1, -1},
	// SKIN_GRP_JOIN_24: faction skin menu, case 24
	{SKIN_GRP_JOIN_24, 1, 2, 0, 110, 1, -1},
	{SKIN_GRP_JOIN_24, 2, 3, 0, 111, 1, -1},
	{SKIN_GRP_JOIN_24, 3, 4, 0, 112, 1, -1},
	{SKIN_GRP_JOIN_24, 4, 5, 0, 113, 1, -1},
	{SKIN_GRP_JOIN_24, 5, 1, 0, 114, 1, -1},
	{SKIN_GRP_JOIN_24, 6, 6, 0, 115, 1, -1},
	{SKIN_GRP_JOIN_24, 7, 7, 0, 116, 1, -1},
	{SKIN_GRP_JOIN_24, 8, 8, 0, 117, 1, -1},
	// SKIN_GRP_SHOP_0: skin shop (male)
	{SKIN_GRP_SHOP_0, 1, 2, 1, 0, 0, 1000},
	{SKIN_GRP_SHOP_0, 2, 3, 1, 1, 0, 2000000},
	{SKIN_GRP_SHOP_0, 3, 4, 1, 2, 0, 1500000},
	{SKIN_GRP_SHOP_0, 4, 5, 1, 3, 0, 1500000},
	{SKIN_GRP_SHOP_0, 5, 6, 1, 4, 0, 2000000},
	{SKIN_GRP_SHOP_0, 6, 7, 1, 5, 0, 2000000},
	{SKIN_GRP_SHOP_0, 7, 8, 1, 6, 0, 2000000},
	{SKIN_GRP_SHOP_0, 8, 9, 1, 7, 0, 1000},
	{SKIN_GRP_SHOP_0, 9, 10, 1, 8, 0, 2000000},
	{SKIN_GRP_SHOP_0, 10, 11, 1, 9, 0, 1500000},
	{SKIN_GRP_SHOP_0, 11, 12, 1, 10, 0, 1500000},
	{SKIN_GRP_SHOP_0, 12, 13, 1, 11, 0, 2000},
	{SKIN_GRP_SHOP_0, 13, 14, 1, 12, 0, 2000},
	{SKIN_GRP_SHOP_0, 14, 15, 1, 13, 0, 2000},
	{SKIN_GRP_SHOP_0, 15, 16, 1, 14, 0, 3000000},
	{SKIN_GRP_SHOP_0, 16, 17, 1, 15, 0, 2500000},
	{SKIN_GRP_SHOP_0, 17, 18, 1, 16, 0, 2500000},
	{SKIN_GRP_SHOP_0, 18, 19, 1, 17, 0, 2000000},
	{SKIN_GRP_SHOP_0, 19, 20, 1, 18, 0, 2000000},
	{SKIN_GRP_SHOP_0, 20, 21, 1, 19, 0, 2000},
	{SKIN_GRP_SHOP_0, 21, 22, 1, 20, 0, 1500000},
	{SKIN_GRP_SHOP_0, 22, 23, 1, 21, 0, 1600000},
	{SKIN_GRP_SHOP_0, 23, 24, 1, 22, 0, 1700000},
	{SKIN_GRP_SHOP_0, 24, 25, 1, 23, 0, 4000000},
	{SKIN_GRP_SHOP_0, 25, 26, 1, 24, 0, 10000},
	{SKIN_GRP_SHOP_0, 26, 27, 1, 25, 0, 3000000},
	{SKIN_GRP_SHOP_0, 27, 28, 1, 26, 0, 2000000},
	{SKIN_GRP_SHOP_0, 28, 29, 1, 27, 0, 2000000},
	{SKIN_GRP_SHOP_0, 29, 30, 1, 28, 0, 2000000},
	{SKIN_GRP_SHOP_0, 30, 31, 1, 29, 0, 15000},
	{SKIN_GRP_SHOP_0, 31, 32, 1, 30, 0, 100000},
	{SKIN_GRP_SHOP_0, 32, 33, 1, 31, 0, 1000000},
	{SKIN_GRP_SHOP_0, 33, 34, 1, 32, 0, 1500000},
	{SKIN_GRP_SHOP_0, 34, 35, 1, 33, 0, 3000000},
	{SKIN_GRP_SHOP_0, 35, 36, 1, 34, 0, 1500000},
	{SKIN_GRP_SHOP_0, 36, 37, 1, 35, 0, 1500000},
	{SKIN_GRP_SHOP_0, 37, 38, 1, 36, 0, 3500000},
	{SKIN_GRP_SHOP_0, 38, 39, 1, 37, 0, 50000},
	{SKIN_GRP_SHOP_0, 39, 40, 1, 38, 0, 50000},
	{SKIN_GRP_SHOP_0, 40, 41, 1, 39, 0, 50000},
	{SKIN_GRP_SHOP_0, 41, 42, 1, 40, 0, 4000000},
	{SKIN_GRP_SHOP_0, 42, 43, 1, 41, 0, 4000000},
	{SKIN_GRP_SHOP_0, 43, 44, 1, 42, 0, 4000000},
	{SKIN_GRP_SHOP_0, 44, 45, 1, 43, 0, 3500000},
	{SKIN_GRP_SHOP_0, 45, 1, 1, 44, 0, 4000000},
	// SKIN_GRP_SHOP_1: skin shop (female)
	{SKIN_GRP_SHOP_1, 1, 2, 1, 45, 0, 10000},
	{SKIN_GRP_SHOP_1, 2, 3, 1, 45, 0, 10000},
	{SKIN_GRP_SHOP_1, 3, 4, 1, 46, 0, 50000},
	{SKIN_GRP_SHOP_1, 4, 5, 1, 47, 0, 100000},
	{SKIN_GRP_SHOP_1, 5, 6, 1, 48, 0, 100000},
	{SKIN_GRP_SHOP_1, 6, 7, 1, 49, 0, 500000},
	{SKIN_GRP_SHOP_1, 7, 8, 1, 50, 0, 2000000},
	{SKIN_GRP_SHOP_1, 8, 9, 1, 51, 0, 2000000},
	{SKIN_GRP_SHOP_1, 9, 10, 1, 52, 0, 1000000},
	{SKIN_GRP_SHOP_1, 10, 11, 1, 53, 0, 2000000},
	{SKIN_GRP_SHOP_1, 11, 12, 1, 54, 0, 4000000},
	{SKIN_GRP_SHOP_1, 12, 13, 1, 55, 0, 1000000},
	{SKIN_GRP_SHOP_1, 13, 1, 1, 56, 0, 100000}
};

// One press of the "next skin" row: finds the step of this group for the current place, shows the skin and moves to the next place
stock Skin_Step(playerid, group)
{
	for(new i = 0; i < sizeof g_skin_steps; i++)
	{
		if(g_skin_steps[i][skGroup] != group || g_skin_steps[i][skPlace] != SelectCharPlace[playerid])
		{
			continue;
		}

		new skin = g_skin_steps[i][skSource] == 0 ? JoinPed[g_skin_steps[i][skIndex]][0] : Peds[g_skin_steps[i][skIndex]][0];

		SetPlayerSkin(playerid, skin);
		SelectCharPlace[playerid] = g_skin_steps[i][skNext];

		if(g_skin_steps[i][skInvite])
		{
			InviteSkin[playerid] = skin;
		}
		else
		{
			ChosenSkin[playerid] = skin;
		}

		if(g_skin_steps[i][skPrice] >= 0)
		{
			CharPrice[playerid] = g_skin_steps[i][skPrice];
			GameTextForPlayer(playerid, "~g~~n~~n~~n~~n~~n~~n~COST: ~y~%i", 2000, 3, g_skin_steps[i][skPrice]);
		}

		return;
	}
}


stock Menu_SkinShop(playerid, row, Menu:menu, group)
{
	if(PlayerToPoint(3.0,playerid,222.3489,-8.5845,1002.2109))
	{
		switch(row)
		{
			case 0:
			{
				Skin_Step(playerid, group);
				ShowMenuForPlayer(menu,playerid);
			}

			case 1:
			{
				if(PlayerInfo[playerid][pCash] < 	CharPrice[playerid])
				{
					SendClientMessage(playerid, COLOR_GRAD1, "У вас нет столько денег!");
					ShowMenuForPlayer(menu,playerid);
					return 1;
				}
				Cash_Add(playerid, -CharPrice[playerid]);
				if(inZipShop[playerid] == 1)//зип
				{
					SetPlayerInterior(playerid,18);
					SetPlayerVirtualWorld(playerid,0);
					CharPrice[playerid] = 0;
					SetPlayerPos(playerid ,181.1844,-88.0599,1002);
					TogglePlayerControllable(playerid,true);
					PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
					SetCameraBehindPlayer(playerid);
					SelectCharPlace[playerid] = 0;
					SelectCharID[playerid] = 0;
					SelectChar[playerid] = 0;
					SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
					return 1;
				}
				CharPrice[playerid] = 0;
				SetPlayerPos(playerid ,209.4333,-7.9053,1001.2109);
				TogglePlayerControllable(playerid,true);
				SetPlayerVirtualWorld(playerid,0);
				PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
				SetCameraBehindPlayer(playerid);
				SelectCharPlace[playerid] = 0;
				SelectCharID[playerid] = 0;
				SelectChar[playerid] = 0;
				SetPlayerSkin(playerid, PlayerInfo[playerid][pSkin]);
			}

			case 2://exit
			{
				if(inZipShop[playerid] == 1)//зип
				{
					SetPlayerVirtualWorld(playerid,0);
					SetPlayerInterior(playerid,18);
					CharPrice[playerid] = 0;
					TogglePlayerControllable(playerid,true);
					SetCameraBehindPlayer(playerid);
					PlayerInfo[playerid][pSkin] = PlayerInfo[playerid][pSkin];
					SetPlayerPos(playerid ,181.1844,-88.0599,1002);
					SetPlayerSkin(playerid, OldSkin[playerid]);
					PlayerInfo[playerid][pSkin] = OldSkin[playerid];
					SelectCharPlace[playerid] = 0;
					SelectCharID[playerid] = 0;
					SelectChar[playerid] = 0;
					return 1;
				}
				SetPlayerVirtualWorld(playerid,0);
				CharPrice[playerid] = 0;
				TogglePlayerControllable(playerid,true);
				SetCameraBehindPlayer(playerid);
				PlayerInfo[playerid][pSkin] = PlayerInfo[playerid][pSkin];
				SetPlayerPos(playerid ,209.4333,-7.9053,1001.2109);
				SetPlayerSkin(playerid, OldSkin[playerid]);
				PlayerInfo[playerid][pSkin] = OldSkin[playerid];
				SelectCharPlace[playerid] = 0;
				SelectCharID[playerid] = 0;
				SelectChar[playerid] = 0;
			}
		}
	}

	return 1;
}


public OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:Current = GetPlayerMenu(playerid);

	if(Current == bomj[0])
	{
		switch(row)
		{
			case 0:
			{
				Skin_Step(playerid, SKIN_GRP_BOMJ_0);
				ShowMenuForPlayer(bomj[0],playerid);
			}

			case 1:
			{
				PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
				SelectCharPlace[playerid] = 0;
				PlayerInfo[playerid][pTutorial] = 1;
				CharPrice[playerid] = 0;
				SelectCharID[playerid] = 0;
				SelectChar[playerid] = 0;
				PicCP[playerid] = 0;
				PlayerInfo[playerid][pRank] = 0;
				SendClientMessage(playerid, COLOR_WHITE, "Поздравляем Вас с успешной регистрацией!");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: Направляйтесь на работу грузчика/gps - По работе");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: На работе Вы сможете заработать денег на водительские права");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: До работы вы можете доехать на мотороллере");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: А так же до работы Вас может отвести любой таксист бесплатно");
				SendClientMessage(playerid, COLOR_WHITE, "Подсказка: Мы настоятельно рекомендуем вам прочесть 'Помощь'");
				PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
				SpawnPlayer(playerid);
				OnPlayerUpdateRL(playerid);
			}
		}
		return 1;
	}
	else if(Current == bomj[1])
	{
		switch(row)
		{
			case 0:
			{
				Skin_Step(playerid, SKIN_GRP_BOMJ_1);
				ShowMenuForPlayer(bomj[1],playerid);
			}

			case 1:
			{
				PlayerInfo[playerid][pSkin] = ChosenSkin[playerid];
				SelectCharPlace[playerid] = 0;
				PlayerInfo[playerid][pTutorial] = 1;
				CharPrice[playerid] = 0;
				SelectCharID[playerid] = 0;
				SelectChar[playerid] = 0;
				PicCP[playerid] = 0;
				PlayerInfo[playerid][pRank] = 0;
				SendClientMessage(playerid, COLOR_WHITE, "Поздравляем Вас с успешной регистрацией!");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: Направляйтесь на работу грузчика /gps - По работе");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: На работе Вы сможете заработать денег на водительские права");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: До работы вы можете доехать на мотороллере");
				SendClientMessage(playerid, 0x00D900C8, "Подсказка: А так же до работы Вас может отвести любой таксист бесплатно");
				SendClientMessage(playerid, COLOR_WHITE, "Подсказка: Мы настоятельно рекомендуем вам прочесть 'Помощь'");
				PlayerPlaySound(playerid, 1069, 0.0, 0.0, 0.0);
				SpawnPlayer(playerid);
				OnPlayerUpdateRL(playerid);
			}
		}
		return 1;
	}
	else if(Current == ChoseSkin)
	{
		switch(row)
		{
			case 0:
			{
				if(SelectCharID[playerid] >= 1 && SelectCharID[playerid] <= 24)
				{
					Skin_Step(playerid, SKIN_GRP_JOIN_01 + SelectCharID[playerid] - 1);
					ShowMenuForPlayer(ChoseSkin, playerid);
				}
			}

			case 1:
			{
				PlayerInfo[playerid][pModel] = InviteSkin[playerid];
				hasArmyUniform[playerid] = 0;
				SetPlayerVirtualWorld(playerid,0);
				SelectCharPlace[playerid] = 0;
				CharPrice[playerid] = 0;
				SelectCharID[playerid] = 0;
				SelectChar[playerid] = 0;
				PicCP[playerid] = 0;
				SpawnPlayer(playerid);
			}
		}
	}
	else if(Current == skinShopMenu[0])
	{
		Menu_SkinShop(playerid, row, skinShopMenu[0], SKIN_GRP_SHOP_0);
	}
	else if(Current == skinShopMenu[1])
	{
		Menu_SkinShop(playerid, row, skinShopMenu[1], SKIN_GRP_SHOP_1);
	}

	return 1;
}

//--------------------------------------------------------[ При регистрации  закрытие] ----------------------------------------------------------

public OnPlayerExitedMenu(playerid)
{
	new Menu:current = GetPlayerMenu(playerid);

	HideMenuForPlayer(current,playerid);

	return TogglePlayerControllable(playerid,true);
}
