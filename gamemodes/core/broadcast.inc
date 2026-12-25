// core: broadcast
#if defined _RLS_CORE_BROADCAST_INC
	#endinput
#endif
#define _RLS_CORE_BROADCAST_INC


stock Broadcast_All(color,const string[])
{
	SendClientMessageToAll(color, "%s", string);

	return 1;
}


stock Broadcast_Admin(color,const string[],level)
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pAdmin] >= level)
		{
			SendClientMessage(i, color, "%s", string);
		}
	}

	return 1;
}


stock Broadcast_Ooc(color,const string[])
{
	foreach (new i : Player)
	{
		if(!gOoc[i])
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock Broadcast_LsNews(color,const string[])
{
	foreach (new i : Player)
	{
		if(!lNews[i])
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock Broadcast_LvNews(color,const string[])
{
	foreach (new i : Player)
	{
		if(!LvNews[i])
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock Broadcast_News(color,const string[])
{
	foreach (new i : Player)
	{
		if(!gNews[i])
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock SendTeamMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(IsAArm(i) || IsAMedic(i) || IsAMayor(i))
		{
			SendClientMessage(i, color, "%s", string);
		}
	}

	return 1;
}


stock SendRadioMessage(member, color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pMember] == member || PlayerInfo[i][pLeader] == member)
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock SendJobMessage(job, color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pJob] == job)
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock SendFamilyMessage(family, color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pMember] == family || PlayerInfo[i][pLeader] == family)
		{
			if(!gFam[i])
			{
				SendClientMessage(i, color, "%s", string);
			}
		}
	}
}


stock SendGangMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pMember] == 12 || PlayerInfo[i][pMember] == 13 || PlayerInfo[i][pMember] == 15 || PlayerInfo[i][pMember] == 17 || PlayerInfo[i][pMember] == 18 )
		{
			if(!gFam[i])
			{
				SendClientMessage(i, color, "%s", string);
			}
		}
	}

	return 1;
}


stock SendCopsMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pMember] == 1 || PlayerInfo[i][pMember] == 2 || PlayerInfo[i][pMember] == 10 || PlayerInfo[i][pMember] == 21 )
		{
			if(!gFam[i])
			{
				SendClientMessage(i, color, "%s", string);
			}
		}
	}

	return 1;
}


stock SendAdminMessage(color, const string[])
{
	foreach (new i : Player)
	{
		if(PlayerInfo[i][pAdmin] >= 1)
		{
			SendClientMessage(i, color, "%s", string);
		}
	}
}


stock PlayerPlayMusic(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		SetTimer("StopMusic", 5000, false);
		PlayerPlaySound(playerid, 1068, 0.0, 0.0, 0.0);
	}
}


public StopMusic()
{
	foreach (new i : Player)
	{
		PlayerPlaySound(i, 1069, 0.0, 0.0, 0.0);
	}
}
