// data: banks
#if defined _RLS_DATA_BANKS_INC
	#endinput
#endif
#define _RLS_DATA_BANKS_INC

enum SavePlayerPosEnum
{
	Float:LastX,
	Float:LastY,
	Float:LastZ
}
//---------------------------------------[ Банки ] -----------------------
enum nInfo
{
	nLcn,
	nYakuza,
	nRm,
};
enum fInfo
{
	fLsnews,
	fSfnews,
	fLvnews,
	fBallas,
	fVagos,
	fGrove,
	fAztek,
	fRifa,
	fKazna,
};
new MafiaBank[1][nInfo];
new FracBank[1][fInfo];

enum bInfo
{
	bOwned,
	bOwner[64],
	bMessage[128],
	bExtortion[MAX_PLAYER_NAME],
	Float:bEntranceX,
	Float:bEntranceY,
	Float:bEntranceZ,
	Float:bExitX,
	Float:bExitY,
	Float:bExitZ,
	bBuyPrice,
	bEntranceCost,
	bTill,
	bLocked,
	bInterior,
	bProducts,
	Text3D: bLabel,
	bTill2,
	bPrice,
	Float:bBarX,
	Float:bBarY,
	Float:bBarZ,
	bMafia,
	bCapture
};
new BizzInfo[16][bInfo];
enum sbInfo
{
	sbOwned,
	sbOwner[64],
	sbMessage[128],
	Float:sbEntranceX,
	Float:sbEntranceY,
	Float:sbEntranceZ,
	sbBuyPrice,
	sbTill,
	sbTill2,
	sbLocked,
	sbProducts,
	sbMafia,
	sbProductPrice,
	Text3D: sbLabel,
};
enum abInfo
{
	abOwned,
	abOwner[64],
	abMessage[128],
	Float:abEntranceX,
	Float:abEntranceY,
	Float:abEntranceZ,
	Float:abExitX,
	Float:abExitY,
	Float:abExitZ,
	abBuyPrice,
	abWorld,
	abLocked,
	abInterior,
	abRent,
	abTill,
	Text3D: abLabel,
	Float:abPicX,
	Float:abPicY,
	Float:abPicZ,
	abSalary,
	abWorkers,
	abVisits,
	abPlaces,
};
new SBizzInfo[8][sbInfo];
new AvtoInfo[3][abInfo];

stock LoadBankMafia()
{
	Store_GetInt("mafia_bank_lcn", MafiaBank[0][nLcn]);
	Store_GetInt("mafia_bank_yakuza", MafiaBank[0][nYakuza]);
	Store_GetInt("mafia_bank_rm", MafiaBank[0][nRm]);

	return 1;
}


public Vehicle_EngineCheck()
{
	foreach (new i : Player)
	{
		if(gPlayerLogged[i] == 1 && GetPlayerState(i) == PLAYER_STATE_DRIVER)
		{
			new vehicleid = GetPlayerVehicleID(i), Float:hp;

			GetVehicleHealth(vehicleid, hp);

			if(hp < 450.0)
			{
				engineStarted[i] = 0;
				GetVehicleParamsEx(vehicleid,vehEngine,vehLights,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
				SetVehicleParamsEx(vehicleid,0,0,vehAlarm,vehDoors,vehBonnet,vehBoot,vehObjective);
			}
		}
	}

	return 1;
}


stock LoadBankFrac()
{
	Store_GetInt("faction_bank_ls_news", FracBank[0][fLsnews]);
	Store_GetInt("faction_bank_sf_news", FracBank[0][fSfnews]);
	Store_GetInt("faction_bank_lv_news", FracBank[0][fLvnews]);
	Store_GetInt("faction_bank_ballas", FracBank[0][fBallas]);
	Store_GetInt("faction_bank_vagos", FracBank[0][fVagos]);
	Store_GetInt("faction_bank_grove", FracBank[0][fGrove]);
	Store_GetInt("faction_bank_aztek", FracBank[0][fAztek]);
	Store_GetInt("faction_bank_rifa", FracBank[0][fRifa]);
	Store_GetInt("faction_bank_treasury", FracBank[0][fKazna]);

	return 1;
}


stock LoadMaterials()
{
	Store_GetInt("mats_army_area51", armmatbi);
	Store_GetInt("mats_army_sf", armmatsf);
	Store_GetInt("mats_rifa", rifamatbi);
	Store_GetInt("mats_ballas", ballasmatbi);
	Store_GetInt("mats_aztek", aztekmatbi);
	Store_GetInt("mats_vagos", vagosmatbi);
	Store_GetInt("mats_grove", groovmatbi);
	Store_GetInt("mats_lspd", lspdmatbi);
	Store_GetInt("mats_fbi", fbimats);
	Store_GetInt("mats_yakuza", yakuzamats);
	Store_GetInt("mats_rm", rmmats);
	Store_GetInt("mats_lcn", lcnmats);
	Store_GetInt("mats_sfpd", sfpdmats);
	Store_GetInt("mats_lvpd", lvpdmats);

	return 1;
}


public SaveBankFrac()
{
#if defined __DEBUG
	print("SaveBankFrac");
#endif
	Store_SetInt("faction_bank_ls_news", FracBank[0][fLsnews]);
	Store_SetInt("faction_bank_sf_news", FracBank[0][fSfnews]);
	Store_SetInt("faction_bank_lv_news", FracBank[0][fLvnews]);
	Store_SetInt("faction_bank_ballas", FracBank[0][fBallas]);
	Store_SetInt("faction_bank_vagos", FracBank[0][fVagos]);
	Store_SetInt("faction_bank_grove", FracBank[0][fGrove]);
	Store_SetInt("faction_bank_aztek", FracBank[0][fAztek]);
	Store_SetInt("faction_bank_rifa", FracBank[0][fRifa]);
	Store_SetInt("faction_bank_treasury", FracBank[0][fKazna]);

	return 1;
}


public SaveBankMafia()
{
#if defined __DEBUG
	print("SaveBankMafia");
#endif
	Store_SetInt("mafia_bank_lcn", MafiaBank[0][nLcn]);
	Store_SetInt("mafia_bank_yakuza", MafiaBank[0][nYakuza]);
	Store_SetInt("mafia_bank_rm", MafiaBank[0][nRm]);

	return 1;
}


stock Encrypt(string[])
{
#if defined __DEBUG
	print("Encrypt");
#endif
	for(new s=0; s < strlen(string); s++)
	{
		string[s] += (3^s) * (s % 15);
		if(string[s] > (0xff))
		{
			string[s] -= 256;
		}
	}

	return 1;
}


stock SaveMaterials()
{
	Store_SetInt("mats_army_area51", armmatbi);
	Store_SetInt("mats_army_sf", armmatsf);
	Store_SetInt("mats_rifa", rifamatbi);
	Store_SetInt("mats_ballas", ballasmatbi);
	Store_SetInt("mats_aztek", aztekmatbi);
	Store_SetInt("mats_vagos", vagosmatbi);
	Store_SetInt("mats_grove", groovmatbi);
	Store_SetInt("mats_lspd", lspdmatbi);
	Store_SetInt("mats_fbi", fbimats);
	Store_SetInt("mats_yakuza", yakuzamats);
	Store_SetInt("mats_rm", rmmats);
	Store_SetInt("mats_lcn", lcnmats);
	Store_SetInt("mats_sfpd", sfpdmats);
	Store_SetInt("mats_lvpd", lvpdmats);

	return 1;
}


public Float:GetDistanceBetweenPlayers(p1,p2)
{
	new Float:x1,Float:y1,Float:z1,Float:x2,Float:y2,Float:z2;

	if(!IsPlayerConnected(p1) || !IsPlayerConnected(p2))
	{
		return -1.00;
	}
	GetPlayerPos(p1,x1,y1,z1);
	GetPlayerPos(p2,x2,y2,z2);

	return floatsqroot(floatpower(floatabs(floatsub(x2,x1)),2)+floatpower(floatabs(floatsub(y2,y1)),2)+floatpower(floatabs(floatsub(z2,z1)),2));
}

new Float:gInviteSpawns[1][4] = {
	{
		222.3489,-8.5845,1002.2109,266.7302}
};
