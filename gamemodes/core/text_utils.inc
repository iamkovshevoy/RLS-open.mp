// core: text_utils
#if defined _RLS_CORE_TEXT_UTILS_INC
	#endinput
#endif
#define _RLS_CORE_TEXT_UTILS_INC

stock split(const strsrc[], strdest[][], delimiter)
{
	new i, li;
	new aNum;
	new len;

	while(i <= strlen(strsrc)){
		if(strsrc[i]==delimiter || i==strlen(strsrc)){
			len = strmid(strdest[aNum], strsrc, li, i, 128);
			strdest[aNum][len] = 0;
			li = i+1;
			aNum++;
		}
		i++;
	}

	return 1;
}


stock ProxDetector(Float:radi, playerid, string[],col1,col2,col3,col4,col5)
{
	if(!IsPlayerConnected(playerid))
	{
		return 1;
	}

	new Float:oldposx, Float:oldposy, Float:oldposz, src_world = GetPlayerVirtualWorld(playerid);

	GetPlayerPos(playerid, oldposx, oldposy, oldposz);

	foreach (new i : Player)
	{
		if(BigEar[i])
		{
			SendClientMessage(i, col1, "%s", string);

			continue;
		}

		if(GetPlayerVirtualWorld(i) != src_world)
		{
			continue;
		}

		new Float:posx, Float:posy, Float:posz;

		GetPlayerPos(i, posx, posy, posz);

		// the zones are nested cubes: the largest axis distance picks the colour
		new Float:dist = floatabs(oldposx - posx);
		new Float:dy = floatabs(oldposy - posy);
		new Float:dz = floatabs(oldposz - posz);

		if(dy > dist) dist = dy;
		if(dz > dist) dist = dz;

		if(dist >= radi) continue;

		if(dist < radi/16) SendClientMessage(i, col1, "%s", string);

		else if(dist < radi/8) SendClientMessage(i, col2, "%s", string);

		else if(dist < radi/4) SendClientMessage(i, col3, "%s", string);

		else if(dist < radi/2) SendClientMessage(i, col4, "%s", string);

		else SendClientMessage(i, col5, "%s", string);
	}

	return 1;
}


stock ProxDetectorS(Float:radi, playerid, targetid)
{
	// both must be logged in (an unlogged slot holds no real data) and share the interior and the virtual world
	if(IsPlayerConnected(playerid)&&IsPlayerConnected(targetid)&&gPlayerLogged[playerid]==1&&gPlayerLogged[targetid]==1&&GetPlayerInterior(playerid)==GetPlayerInterior(targetid)&&GetPlayerVirtualWorld(playerid)==GetPlayerVirtualWorld(targetid))
	{
		new Float:posx, Float:posy, Float:posz;
		new Float:oldposx, Float:oldposy, Float:oldposz;
		new Float:tempposx, Float:tempposy, Float:tempposz;

		GetPlayerPos(playerid, oldposx, oldposy, oldposz);
		GetPlayerPos(targetid, posx, posy, posz);
		tempposx = (oldposx -posx);
		tempposy = (oldposy -posy);
		tempposz = (oldposz -posz);

		if(((tempposx < radi) && (tempposx > -radi)) && ((tempposy < radi) && (tempposy > -radi)) && ((tempposz < radi) && (tempposz > -radi)))
		{
			return 1;
		}
	}

	return 0;
}


stock Text_HasWebsite(const string[])
{
	for(new i = 0;i<sizeof(WebSites);i++)
	{
		if(strfind(string,WebSites[i],true) != -1)
		{
			return 1;
		}
	}

	return 0;
}


stock IsIP(const str[])
{
	//new stringi[256];
	new str_len = strlen(str);

	for(new cIP[4]; cIP[0] != str_len+1; cIP[0]++)
	{
		switch(str[cIP[0]])
		{
			case '.', ' ', ':', ',', '*', '/', ';', '\\', '|' : continue;
			case '0' .. '9': cIP[1]++;
			default: cIP[1] = 0; // a letter breaks the digit run, so digits spread over a sentence are not counted as one IP
		}
		if(cIP[1] ==1){ cIP[2] = cIP[0];}
		if(cIP[1] >= 8)
		{
			new strx[16];
			new l[4][4];

			cIP[3] = cIP[0]+8;
			strmid(strx,str,cIP[2],cIP[3],16);
			for(new i =strlen(strx);i>8;i--)
			{
				switch(strx[i])
				{
					case '0' .. '9','.', ' ', ':', ',', '*', '/', ';', '\\', '|': continue;
					default: strx[i] =0;
				}
			}
			for(new i =0;i<sizeof(delimiters);i++)
			{
				split(strx,l,delimiters[i]);
				if(strlen(l[0]) == 1 ||strlen(l[1]) == 1 ||strlen(l[2]) == 1 ||strlen(l[3]) == 1)
				{
					continue;
				}
				if(strlen(l[0]) >3 ||strlen(l[1]) >3 ||strlen(l[2]) >3)
				{
					continue;
				}
				else
				{
					return 1;
				}
			}
		}
	}

	return 0;
}
