// commands: player/help
#if defined _RLS_CMD_PLAYER_HELP_INC
	#endinput
#endif
#define _RLS_CMD_PLAYER_HELP_INC

cmd:viphelp(playerid, params[])
{
	if (PlayerInfo[playerid][pDonateRank] < 1 && PlayerInfo[playerid][pAdmin] < 1)
	{
		return SendClientMessage(playerid, COLOR_WHITE, "(( Вы не имеете VIP аккаунта! /mm - Донат ))");
	}


	SendClientMessage(playerid, COLOR_YELLOW, "Донат счётчик: %i/10000000 вирт", PlayerInfo[playerid][pDonateScore]);
	SendClientMessage(playerid, COLOR_NEWS, "SILVER: /togphone - вкл/выкл. телефон!");
	SendClientMessage(playerid, COLOR_NEWS, "BRONZE: /admins - админы Он-Лайн!");
	SendClientMessage(playerid, COLOR_NEWS, "GOLD: /vipuninvite - уволиться из организации");

	return 1;
}

cmd:spawnchange(playerid, params[])
{
	if (PlayerInfo[playerid][pHouseKey] == NO_HOUSE)
	{
		return 1;
	}

	if (!SpawnChange[playerid])
	{
		SpawnChange[playerid] = 1;

		return SendClientMessage(playerid, COLOR_GREY, "Теперь вы будете возрождаться дома!");
	}

	SpawnChange[playerid] = 0;
	SendClientMessage(playerid, COLOR_WHITE, "Теперь вы будете возрождаться в обычном месте!");

	if (PlayerInfo[playerid][pMember] == 11 && SchoolSpawn[playerid] == 1)
	{
		SchoolSpawn[playerid] = 0;
		SendClientMessage(playerid, COLOR_GREY, "Теперь вы будете возрождаться в автошколе!");
	}

	return 1;
}

// audit cmd-migration: general commands, batch 9 - menus, fighting styles, services
cmd:help(playerid, params[])
{
	return SendClientMessage(playerid, COLOR_WHITE, "Введите: /mm");
}

alias:service("c")
cmd:service(playerid, params[])
{
	new
		
		string[64];

	format(string, sizeof string, "%s достаёт мобильник", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, string, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);
	SetPlayerSpecialAction(playerid, SPECIAL_ACTION:SPECIAL_ACTION_USECELLPHONE);

	return Dialog_Open(playerid, Dialog:Dlg_ServicePick, DIALOG_STYLE:DIALOG_STYLE_LIST, "Выберите сервис", "- Вызвать Таксиста \n- Вызвать Медицинскую помощь \n- Вызвать Механика\n- Вызвать Полицию", "Выбор", "Отмена");
}

cmd:pdd(playerid, params[])
{
	static rules[2148];

	new
		
		text[96];

	rules[0] = EOS;
	for (new i; i < sizeof pdddialogMSG; i++)
	{
		strcat(rules, pdddialogMSG[i], sizeof rules);
	}

	Dialog_Open(playerid, Dialog:Dlg_TrafficRules, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Правила дорожного движения", rules, "Ок", "");
	
	format(text, sizeof text, "%s читает Правила Дорожного Движения.", PlayerInfo[playerid][pName]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE, COLOR_PURPLE);

	return 1;
}
