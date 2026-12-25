// core: chat and command text
#if defined _RLS_CORE_CHAT_INC
	#endinput
#endif
#define _RLS_CORE_CHAT_INC

public OnPlayerCommandText(playerid, cmdtext[])
{
	// The only non-Pawn.CMD command left: the USSD balance request cannot be a function PlayerInfo[playerid][pName].
	if(gPlayerLogged[playerid] == 0)
	{
		return 1;
	}

	if(strcmp(cmdtext, "/*100#", true) != 0)
	{
		return 0;
	}

	new

		text[96];

	SendClientMessage(playerid, COLOR_LIGHTGREEN, "==[ Мобильный баланс ] ==");
	SendClientMessage(playerid, COLOR_WHITE, "- Баланс %i вирт", PlayerInfo[playerid][pPhoneBalance]);
	SendClientMessage(playerid, COLOR_WHITE, "- Пополнить баланс можно в любом банкомате");
	SendClientMessage(playerid, COLOR_LIGHTGREEN, "==[ Мобильный баланс ] ==");
	format(text, sizeof text, "%s достаёт мобильник", PlayerInfo[playerid][pName]);
	ProxDetector(5.0, playerid, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}

// OnPlayerText (common part)
hook OnPlayerText@0(playerid, text[])
{
#if defined __DEBUG
	print("OnPlayerText");
#endif
	// chat of a player who has not logged in yet is dropped: his PlayerInfo slot is not loaded
	if(gPlayerLogged[playerid] == 0)
	{
		return Y_HOOKS_BREAK_RETURN_0;
	}
	// 	new string[256];

	return 1;
}

// Text_Filter
hook OnPlayerText@1(playerid, text[])
{

	new string[156];
	new ip[16];

	GetPlayerIp(playerid,ip,sizeof(ip));

	if(IsIP(text) || Text_HasWebsite(text))
	{
		PlayerInfo[playerid][pMuteTime] = 10800;
		PlayerInfo[playerid][pMuted] = 1;
		format(string, sizeof(string), "%s: %s",PlayerInfo[playerid][pName],text);
		Broadcast_Admin(COLOR_LIGHTRED,string,1);
		format(string, sizeof(string), "- ID: %i | IP: [%s]",playerid,ip);
		Broadcast_Admin(COLOR_LIGHTRED,string,1);
		SendClientMessage(playerid, COLOR_LIGHTRED, "[Security] Вы получили бан чата на 3 часа /mm - репорт");
		SetPlayerChatBubble(playerid,"заткнут(а)",COLOR_PURPLE,30.0,10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}

// Text_Pc
hook OnPlayerText@2(playerid, text[])
{

	new tmp[256];
	new string[156];
	new giveplayerid;

	if(ConnectedToPC[playerid] == 255)
	{
		new idx;

		tmp = strtok(text, idx);

		if((strcmp("Contracts", tmp, true, strlen(tmp)) == 0) && (strlen(tmp) == strlen("contracts")))
		{
			if(PlayerInfo[playerid][pRank] < 2)
			{
				SendClientMessage(playerid, COLOR_GREY, "  Хитман 2 или выше рангом может просматривать контракты!");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			Hit_Search(playerid);
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else if((strcmp("Givehit", tmp, true, strlen(tmp)) == 0) && (strlen(tmp) == strlen("givehit")))
		{
			if(PlayerInfo[playerid][pRank] < 4)
			{
				SendClientMessage(playerid, COLOR_GREY, "   Выдавать заказы можно только с 4 ранга!");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			if(hitfound == 0)
			{
				SendClientMessage(playerid, COLOR_GREY, "   В данный момент заказов нет !");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			tmp = strtok(text, idx);

			if(!strlen(tmp))
			{
				SendClientMessage(playerid, COLOR_GRAD1, "  Использование: Givehit [playerid/PartOfName]");
				return Y_HOOKS_BREAK_RETURN_0;
			}
			giveplayerid = Player_FromText(tmp);

			if(IsPlayerConnected(giveplayerid))
			{
				if(giveplayerid != INVALID_PLAYER_ID)
				{
					if(PlayerInfo[giveplayerid][pMember] != 23)
					{
						SendClientMessage(playerid, COLOR_GREY, "   Этот игрок не хитман !");
						return Y_HOOKS_BREAK_RETURN_0;
					}
					if(GoChase[giveplayerid] < 999)
					{
						SendClientMessage(playerid, COLOR_GREY, "   Этот хитман уже заключил контракт!");
						return Y_HOOKS_BREAK_RETURN_0;
					}
					if(IsPlayerConnected(legacyHitId) && Hit_IsOpen(legacyHitId) && IsPlayerConnected(giveplayerid))
					{
						format(
							string,
							sizeof(string),
							"* Хитман %s, оформил заказ %s для убийства. %s(ID:%i), плата: $%i.",
							PlayerInfo[playerid][pName],
							PlayerInfo[giveplayerid][pName],
							PlayerInfo[legacyHitId][pName],
							legacyHitId,
							PlayerInfo[legacyHitId][pBounty]
						);
						SendFamilyMessage(FACTION_HITMAN, COLOR_YELLOW, string);
						Hit_Assign(giveplayerid, legacyHitId);
						legacyHitId = 0;
						hitfound = 0;
						return Y_HOOKS_BREAK_RETURN_0;
					}
					else
					{
						SendClientMessage(playerid, COLOR_GREY, "   Этого игрока нет онлайн !");
						return Y_HOOKS_BREAK_RETURN_0;
					}
				}
				return Y_HOOKS_BREAK_RETURN_0;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, "   Хитман не онлайн,либо он не хитман !");
				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
		else if((strcmp("Ranks", tmp, true, strlen(tmp)) == 0) && (strlen(tmp) == strlen("ranks")))
		{
			SendClientMessage(playerid, COLOR_WHITE, "|__________________ Ранги агентства __________________|");
			foreach (new i : Player)
			{
				if(PlayerInfo[i][pMember] == 23||PlayerInfo[i][pLeader] == 23)
				{
					SendClientMessage(playerid, COLOR_GREY, "* %s: Ранг %i", PlayerInfo[i][pName],PlayerInfo[i][pRank]);
				}
			}
		}
		else if((strcmp("logout", tmp, true, strlen(tmp)) == 0) && (strlen(tmp) == strlen("Logout")))
		{
			SendClientMessage(playerid, COLOR_LIGHTBLUE, "* Вы закрыли свой ноутбук и отсоединились от агентства.");
			ConnectedToPC[playerid] = 0;
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			SendClientMessage(playerid, COLOR_WHITE, "|___ Агенство ___|");
			SendClientMessage(playerid, COLOR_YELLOW2, "| - Contracts");
			SendClientMessage(playerid, COLOR_YELLOW2, "| - Givehit");
			SendClientMessage(playerid, COLOR_YELLOW2, "| - Help");
			SendClientMessage(playerid, COLOR_YELLOW2, "| - Ranks");
			SendClientMessage(playerid, COLOR_YELLOW2, "| - Logout");
			SendClientMessage(playerid, COLOR_YELLOW2, "|");
			SendClientMessage(playerid, COLOR_WHITE, "|______________|00:00|");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}

// Text_LivePhone
hook OnPlayerText@3(playerid, text[])
{

	new string[156];

	if(TalkingLive[playerid] == LIVE_PHONE)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		format(string, sizeof(string), "< SF News > [Тел.] %s: %s", PlayerInfo[playerid][pName], text);
		Broadcast_News(COLOR_GREEN, string);
		Flood[playerid] = 4;
	}
	if(TalkingLivels[playerid] == LIVE_PHONE)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		format(string, sizeof(string), "< LS News > [Тел.] %s: %s", PlayerInfo[playerid][pName], text);
		Broadcast_LsNews(0x00D3F6AA, string);
		Flood[playerid] = 4;
	}
	if(TalkingLivelv[playerid] == LIVE_PHONE)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		format(string, sizeof(string), "< LV News > [Тел.] %s: %s", PlayerInfo[playerid][pName], text);
		Broadcast_LvNews(TEAM_CYAN_COLOR, string);
		Flood[playerid] = 4;
	}

	return 1;
}

// Text_LiveAir
hook OnPlayerText@4(playerid, text[])
{

	new string[156];

	if(TalkingLive[playerid] == LIVE_ONAIR)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		if(PlayerInfo[playerid][pMember] == 9)
		{
			format(string, sizeof(string), "< SF News > Ведущий %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_News(COLOR_GREEN, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			format(string, sizeof(string), "< SF News > Гость %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_News(COLOR_GREEN, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	if(TalkingLivels[playerid] == LIVE_ONAIR)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		if(PlayerInfo[playerid][pMember] == 16)
		{
			format(string, sizeof(string), "< LS News > Ведущий %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LsNews(0x00D3F6AA, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			format(string, sizeof(string), "< LS News > Гость %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LsNews(0x00D3F6AA, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}
	//============

	//==============
	if(TalkingLivelv[playerid] == LIVE_ONAIR)
	{
		if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
		if(PlayerInfo[playerid][pMember] == 20)
		{
			format(string, sizeof(string), "< LV News > Ведущий %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LvNews(TEAM_CYAN_COLOR, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
		else
		{
			format(string, sizeof(string), "< LV News > Гость %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LvNews(TEAM_CYAN_COLOR, string);
			Flood[playerid] = 4;
			return Y_HOOKS_BREAK_RETURN_0;
		}
	}

	return 1;
}

// Text_Phone
hook OnPlayerText@5(playerid, text[])
{

	new tmp[256];
	new string[156];

	if(Tel[playerid] == 1)
	{
		new idx;

		tmp = strtok(text, idx);
		format(string, sizeof(string), "[Телефон] %s: %s", PlayerInfo[playerid][pName], text);
		ProxDetector(20.0, playerid, string,COLOR_FADE1,COLOR_FADE2,COLOR_FADE3,COLOR_FADE4,COLOR_FADE5);
		Flood[playerid] = 4;
		return Y_HOOKS_BREAK_RETURN_0;
	}
	if(Mobile[playerid] != NO_PLAYER)
	{
		new idx;

		tmp = strtok(text, idx);
		format(string, sizeof(string), "[Телефон] %s: %s", PlayerInfo[playerid][pName], text);
		ProxDetector(20.0, playerid, string,COLOR_FADE1,COLOR_FADE2,COLOR_FADE3,COLOR_FADE4,COLOR_FADE5);
		Flood[playerid] = 4;
	}
	if(IsPlayerConnected(Mobile[playerid]))
	{
		if(Mobile[Mobile[playerid]] == playerid)
		{
			SendClientMessage(Mobile[playerid], COLOR_YELLOW,"%s", string);
		}
		else
		{
			SendClientMessage(playerid, COLOR_GRAD1,"На второй линии ни кого нет");
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}

// Text_Efir
hook OnPlayerText@6(playerid, text[])
{

	new string[156];

	if(PEfir[playerid] != 255)
	{
		if(PlayerInfo[playerid][pMember] == 9 || PlayerInfo[playerid][pLeader] == 9)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!");return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< SF News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_News(COLOR_GREEN, string);
			Flood[playerid] = 4;
		}
		if(PlayerInfo[playerid][pMember] == 20 || PlayerInfo[playerid][pLeader] == 20)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< LV News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LvNews(TEAM_CYAN_COLOR, string);
			Flood[playerid] = 4;
		}
		if(PlayerInfo[playerid][pMember] == 16 || PlayerInfo[playerid][pLeader] == 16)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< LS News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LsNews(0x00D3F6AA, string);
			Flood[playerid] = 4;
		}
		if(Pefir[playerid] == 1)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< SF News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_News(COLOR_GREEN, string);
			Flood[playerid] = 4;
		}
		if(Pefir[playerid] == 2)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< LS News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LsNews(0x008080AA, string);
			Flood[playerid] = 4;
		}
		if(Pefir[playerid] == 3)
		{
			if(PlayerInfo[playerid][pMuted] == 1) { SendClientMessage(playerid, TEAM_CYAN_COLOR, "У Вас бан чата!"); return Y_HOOKS_BREAK_RETURN_0; }
			format(string, sizeof(string), "< LV News > %s: %s", PlayerInfo[playerid][pName], text);
			Broadcast_LvNews(TEAM_CYAN_COLOR, string);
			Flood[playerid] = 4;
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}

// Text_Gestures
hook OnPlayerText@7(playerid, text[])
{

	new string[156];

	if(strcmp(text, "привет", true) == 0 || strcmp(text, "ку", true) == 0 || strcmp(text, "хай", true) == 0|| strcmp(text, "q", true) == 0 || strcmp(text, "re", true) == 0 || strcmp(text, "ghbdtn", true) == 0)
	{
		//new suspect = GetClosestPlayer(playerid);
		//new giveplayer[MAX_PLAYER_NAME];
		switch(PlayerInfo[playerid][pMember])
		{
			case 13:
			{
				format(string,sizeof(string), "показал(a) распальцовку Los Santos Vagos Gang");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) распальцовку Los Santos Vagos Gang", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 15:
			{
				format(string,sizeof(string), "показал(a) распальцовку Grove Street Gang");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) распальцовку Grove Street Gang", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 17:
			{
				format(string,sizeof(string), "показал(a) распальцовку Varios Los Aztecas Gang");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) распальцовку Varios Los Aztecas Gang", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 12:
			{
				format(string,sizeof(string), "показал(a) распальцовку The Ballas Gang");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) распальцовку The Ballas Gang", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 18:
			{
				format(string,sizeof(string), "показал(a) распальцовку The Rifa Gang");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) распальцовку The Rifa Gang", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GHANDS","gsign1LH",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 6:
			{
				format(string,sizeof(string), "показал(a) татуировку Yakuza's Family");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) татуировку Yakuza's Family", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GANGS","prtial_hndshk_01",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 5:
			{
				format(string,sizeof(string), "показал(a) татуировку La Cosa Nostra's Family");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) татуировку La Cosa Nostra's Family", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GANGS","prtial_hndshk_01",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}

			case 14:
			{
				format(string,sizeof(string), "показал(a) наколку 'Золотые купола'");
				SetPlayerChatBubble(playerid,string,COLOR_PURPLE,30.0,10000);
				format(string, sizeof(string), "%s показал(a) наколку 'Золотые купола'", PlayerInfo[playerid][pName]);
				ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
				ApplyAnimation(playerid,"GANGS","prtial_hndshk_01",4.0,false,false,false,false,0,FORCE_SYNC:1);
				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
	}
	if(strcmp(text, "эй", true) == 0 || strcmp(text, "э", true) == 0 || strcmp(text, "эй бля", true) == 0|| strcmp(text, "блять", true) == 0 || strcmp(text, "Блядь", true) == 0 || strcmp(text, "мля", true) == 0)
	{
		SetPlayerChatBubble(playerid,"возмущается",COLOR_PURPLE,30.0,10000);
		ApplyAnimation(playerid,"PED","fucku",4.0,false,false,false,false,0,FORCE_SYNC:1);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	if(strcmp(text, "мда", true) == 0 || strcmp(text, "идиот", true) == 0 || strcmp(text, "сука", true) == 0 || strcmp(text, "пидр", true) == 0 )
	{
		SetPlayerChatBubble(playerid, "Facepalm", COLOR_PURPLE, 30.0, 10000);
		ApplyAnimation(playerid,"MISC","plyr_shkhead",4.0,false,false,false,false,0,FORCE_SYNC:1);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, "*102#", true) == 0)
	{
		SendClientMessage(playerid, COLOR_LIGHTGREEN, "==[ Мобильный баланс ] ==");
		SendClientMessage(playerid, COLOR_WHITE, "- Баланс %i вирт",PlayerInfo[playerid][pPhoneBalance]);
		SendClientMessage(playerid, COLOR_WHITE, "- Пополнить баланс можно в любом банкомате");
		SendClientMessage(playerid, COLOR_LIGHTGREEN, "==[ Мобильный баланс ] ==");
		format(string, sizeof(string), "%s достаёт мобильник", PlayerInfo[playerid][pName]);
		ProxDetector(5.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, "xD", true) == 0 || strcmp(text, "xd", true) == 0 || strcmp(text, ":В", true) == 0 || strcmp(text, ":в", true) == 0 )
	{
		format(string, sizeof(string), "%s смеётся", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid, "смеётся", COLOR_PURPLE, 30.0, 10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, "здравия", true) == 0)
	{
		format(string, sizeof(string), "%s отдал честь", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid,"отдал честь",COLOR_PURPLE,30.0,10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, "чВ", true) == 0 || strcmp(text, "хД", true) == 0 || strcmp(text, "хд", true) == 0 || strcmp(text, "xDD", true) == 0)
	{
		format(string, sizeof(string), "%s валяется от смеха", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid,"валяется от смеха",COLOR_PURPLE,30.0,10000);
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		{
			ApplyAnimation(playerid,"FINALE","FIN_Land_Die",4.1,false,true,true,true,1,FORCE_SYNC:1);
			clearanim[playerid] = 30;
		}
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, ")", true) == 0 || strcmp(text, "))", true) == 0)
	{
		format(string, sizeof(string), "%s улыбается", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid,"улыбается",COLOR_PURPLE,30.0,10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, ":D", true) == 0)
	{
		format(string, sizeof(string), "%s хохочет во весь голос", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid,"хохочет во весь голос",COLOR_PURPLE,30.0,10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}
	else if(strcmp(text, "(", true) == 0 || strcmp(text, "((", true) == 0)
	{
		format(string, sizeof(string), "%s грустит", PlayerInfo[playerid][pName]);
		ProxDetector(30.0, playerid, string, COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE,COLOR_PURPLE);
		SetPlayerChatBubble(playerid,"грустит",COLOR_PURPLE,30.0,10000);
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}

// Text_Chat
hook OnPlayerText@8(playerid, text[])
{

	new string[156];

	if(realchat)
	{
		if(PlayerInfo[playerid][pMuted] == 1)
		{
			SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас бан чата! До снятия: %i секунд(ы)",PlayerInfo[playerid][pMuteTime]);
			return Y_HOOKS_BREAK_RETURN_0;
		}
		if(gagged[playerid] == 1)
		{
			SendClientMessage(playerid, COLOR_LIGHTRED, "У Вас кляп, вы не можете говорить!");
			return Y_HOOKS_BREAK_RETURN_0;
		}
		if(PlayerInfo[playerid][pLevel] <= 2)
		{
			new succ;

			for(new i; i<strlen(text) && i<sizeof(PText[]); i++)
			{
				if(PText[playerid][i] == text[i]) succ++;
			}
			if(succ == strlen(text))
			{
				SendClientMessage(playerid,COLOR_LIGHTRED,"Не флуди!");

				return Y_HOOKS_BREAK_RETURN_0;
			}
		}
		strmid(PText[playerid],text,0,strlen(text),sizeof(PText[]));
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		{
			ApplyAnimation(playerid,"PED","IDLE_CHAT",4.1,false,true,true,true,1,FORCE_SYNC:1);
			clearanim[playerid] = 7;
		}
		format(string, sizeof(string), "- %s: %s", PlayerInfo[playerid][pName], text);
		SetPlayerChatBubble(playerid, text, 0x6495EDFF, 20.0, 10000);
		ProxDetector(20.0, playerid, string,COLOR_FADE1,COLOR_FADE2,COLOR_FADE3,COLOR_FADE4,COLOR_FADE5);
		Flood[playerid] = 4;
		return Y_HOOKS_BREAK_RETURN_0;
	}

	return 1;
}
