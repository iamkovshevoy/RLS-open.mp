// core: player state helpers
#if defined _RLS_CORE_PLAYER_STATE_INC
	#endinput
#endif
#define _RLS_CORE_PLAYER_STATE_INC

public SetPlayerCriminal(playerid,declare,const reason[])
{
#if defined __DEBUG
	print("SetPlayerCriminal");
#endif
	if(IsPlayerConnected(playerid))
	{
		PlayerInfo[playerid][pCrimes] += 1;

		new turner[MAX_PLAYER_NAME];
		new turnmes[128];
		new points = WantedPoints[playerid];

		strmid(PlayerCrime[playerid][pAccusedof], reason, 0, strlen(reason), 255);

		if(declare == NO_PLAYER)
		{
			format(turner, sizeof(turner), "Неизвестный");
			strmid(PlayerCrime[playerid][pVictim], turner, 0, strlen(turner), 255);
		}
		else
		{
			if(IsPlayerConnected(declare))
			{
				strmid(PlayerCrime[playerid][pVictim], PlayerInfo[declare][pName], 0, strlen(PlayerInfo[declare][pName]), 255);
				strmid(PlayerCrime[declare][pBplayer], PlayerInfo[playerid][pName], 0, strlen(PlayerInfo[playerid][pName]), 255);
				strmid(PlayerCrime[declare][pAccusing], reason, 0, strlen(reason), 255);
			}
		}
		if(!IsACop(playerid) || !IsAArm(playerid))
		{
			if(PlayerInfo[playerid][pWantedStars] <=6)
			{
				format(turnmes, sizeof(turnmes), "Вы совершили преступление: [ %s ]. Сообщает: %s.",reason,turner);
				WantedLevel[playerid] += 1;
				SetPlayerWantedLevel(playerid, WantedLevel[playerid]);
				PlayerInfo[playerid][pWantedStars] +=1;
				SendClientMessage(playerid, COLOR_LIGHTRED, "%s", turnmes);
			}
			if(points > 0)
			{
				new yesno;

				if(points == 1) { WantedLevel[playerid] = 1; yesno = 1; WantedTime[playerid] = 300; }

				else if(points == 2) { WantedLevel[playerid] = 2; yesno = 1; WantedTime[playerid] = 600; }

				else if(points == 3) { WantedLevel[playerid] = 3; yesno = 1; WantedTime[playerid] = 900; }

				else if(points == 4) { WantedLevel[playerid] = 4; yesno = 1; WantedTime[playerid] = 1200; }

				else if(points == 5) { WantedLevel[playerid] = 5; yesno = 1; WantedTime[playerid] = 1500; }

				else if(points >= 6) { WantedLevel[playerid] = 6; yesno = 1; WantedTime[playerid] = 1800; }
				if(WantedLevel[playerid] >= 1){		  }
				if(yesno)
				{
					SendClientMessage(playerid, COLOR_YELLOW, "Ваш уровень розыска: %i", WantedLevel[playerid]);
					SetPlayerWantedLevel(playerid, WantedLevel[playerid]);
					foreach (new i : Player)
					{
						if(PlayerInfo[i][pMember] == 1 ||PlayerInfo[i][pLeader] == 1 || PlayerInfo[i][pMember] == 10 ||PlayerInfo[i][pLeader] == 10 || PlayerInfo[i][pMember] == 2 ||PlayerInfo[i][pLeader] == 2 || PlayerInfo[i][pMember] == 3 || PlayerInfo[i][pLeader] == 3 || PlayerInfo[i][pMember] == 19 || PlayerInfo[i][pLeader] == 19 || PlayerInfo[i][pMember] == 21 || PlayerInfo[i][pLeader] == 21)
						{
							format(
								cbjstore,
								sizeof(turnmes),
								"Рация: Сообщает: %s. Преступление: %s. Подозреваемый: %s",
								turner,
								reason,
								PlayerInfo[playerid][pName]
							);
							SendClientMessage(i, 0xFEBC41AA, "%s", cbjstore);
						}
					}
				}
			}
		}
	}

	return 1;
}

//---------------------------------------------------------
public SetPlayerToTeamColor(playerid)//ЦВЕТА Фракциям
{
#if defined __DEBUG
	print("SetPlayerToTeamColor");
#endif
	switch(PlayerInfo[playerid][pMember])
	{
		case 0:	SetPlayerColor(playerid, TEAM_HIT_COLOR);
		case 1: SetPlayerColor(playerid, COLOR_DBLUE);
		case 2: SetPlayerColor(playerid, 0x313131AA);
		case 3: SetPlayerColor(playerid, COLOR_GREEN);
		case 4: SetPlayerColor(playerid, 0xA52A2AFF);
		case 5: SetPlayerColor(playerid, 0xDDA701FF);
		case 6: SetPlayerColor(playerid, COLOR_REDD);
		case 7: SetPlayerColor(playerid, 0x114D71FF);
		case 8: SetPlayerColor(playerid, 0xB313E7FF);
		case 9: SetPlayerColor(playerid, 0xFF830000);
		case 10: SetPlayerColor(playerid, COLOR_DBLUE);
		case 11: SetPlayerColor(playerid, 0x139BECFF);
		case 12: SetPlayerColor(playerid, 0x8813E7FF);
		case 13: SetPlayerColor(playerid, 0xDBD604AA);
		case 14: SetPlayerColor(playerid, COLOR_GRAD1);
		case 15: SetPlayerColor(playerid, 0x009F00AA);
		case 16: SetPlayerColor(playerid, 0x40848BAA);
		case 17: SetPlayerColor(playerid, TEAM_AZTECAS_COLOR);
		case 18: SetPlayerColor(playerid, 0x83BFBFAA);
		case 19: SetPlayerColor(playerid, COLOR_GREEN);
		case 20: SetPlayerColor(playerid, 0xE6284EFF);
		case 21: SetPlayerColor(playerid, COLOR_DBLUE);
		case 22: SetPlayerColor(playerid, COLOR_ISPOLZUY);
	}

	return 1;
}
