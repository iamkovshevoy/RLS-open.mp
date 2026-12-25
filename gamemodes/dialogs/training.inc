// dialogs: training
#if defined _RLS_DLG_TRAINING_INC
	#endinput
#endif
#define _RLS_DLG_TRAINING_INC

DialogResponse:Dlg_MartialMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_LessonBox,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Урок по изучению Бокса",
				"Введите [ID] обучаемого",
				"Начать",
				"Отмена"
			);
			return 1;
		}
		else if(listitem == 1)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_LessonKungFu,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Урок по изучению Конг - Фу",
				"Введите [ID] обучаемого",
				"Начать",
				"Отмена"
			);
			return 1;
		}
		else	if(listitem == 2)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_LessonKickbox,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Урок по изучению Кик Бокса",
				"Введите [ID] обучаемого",
				"Начать",
				"Отмена"
			);
			return 1;
		}
		else	if(listitem == 3)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_EndLessonBox,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Завершить урок по Боксу",
				"Введите [ID] обучаемого",
				"Завершить",
				"Отмена"
			);
			return 1;
		}
		else	if(listitem == 4)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_EndLessonKungFu,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Завершить урок по Конг ФУ",
				"Введите [ID] обучаемого",
				"Завершить",
				"Отмена"
			);
			return 1;
		}
		else		if(listitem == 5)
		{
			Dialog_Open(
				playerid,
				Dialog:Dlg_EndLessonKickbox,
				DIALOG_STYLE:DIALOG_STYLE_INPUT,
				"Завершить урок по Кик - Боксу",
				"Введите [ID] обучаемого",
				"Завершить",
				"Отмена"
			);
			return 1;
		}
	}
	else
	{
		return 1;
	}


	return 1;
}

// Fighting lessons: 0 = boxing, 1 = kick boxing, 2 = kung fu
enum
{
	TRAIN_BOX,
	TRAIN_KICKBOX,
	TRAIN_KUNGFU
}

enum E_TRAIN
{
	trName[12], // "<lesson> по <name>"
	trSkinMale,
	trSkinFemale, // skin by the sex of the trainer
	trHint[56]
}

static const g_train[][E_TRAIN] =
{
	{"Боксу", 81, 81, "Начните тренировку по Боксу у груши слева"},
	{"Кик Боксу", 80, 80, "Начните тренировку по Кик Боксу на ринге с партнёром"},
	{"Конг Фу", 204, 203, "Начните тренировку по Конг Фу у груши справа"}
};

static Train_SetStyle(playerid, kind, style)
{
	switch(kind)
	{
		case TRAIN_BOX: PlayerInfo[playerid][pBoxStyle] = style;
		case TRAIN_KICKBOX: PlayerInfo[playerid][pKickStyle] = style;
		case TRAIN_KUNGFU: PlayerInfo[playerid][pKungFuStyle] = style;
	}
}

// Reads the student's id from the dialog and checks the trainer and the gym; returns the student or -1
static Train_Student(playerid, const inputtext[])
{
	new student;

	if(!Dialog_ReadTarget(playerid, inputtext, student))
	{
		return -1;
	}

	if(PlayerInfo[playerid][pJob] != 6 || PlayerInfo[playerid][pMember] != 0)
	{
		return -1;
	}

	if(!PlayerToPoint(30.0, student, 768.1588, 6.5715, 1000.7144))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Человек не в спортзале");

		return -1;
	}

	return student;
}

static Train_Start(playerid, response, inputtext[], kind)
{
	if(!response)
	{
		return 1;
	}

	Dialog_Sanitize(inputtext);

	new student = Train_Student(playerid, inputtext);

	if(student == -1)
	{
		return 1;
	}

	new string[96];

	OldSkin[student] = GetPlayerSkin(student);
	SetPlayerSkin(student, PlayerInfo[playerid][pSex] == 1 ? g_train[kind][trSkinMale] : g_train[kind][trSkinFemale]);
	Train_SetStyle(student, TRAIN_BOX, 0);
	Train_SetStyle(student, TRAIN_KICKBOX, 0);
	Train_SetStyle(student, TRAIN_KUNGFU, 0);
	Train_SetStyle(student, kind, 1);
	boxTrainingPoints[student] = 0;
	format(string, sizeof string, "начал урок по %s с %s", g_train[kind][trName], PlayerInfo[student][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);
	SendClientMessage(playerid, COLOR_GREEN, "Вы начали урок по %s с %s", g_train[kind][trName], PlayerInfo[student][pName]);
	SendClientMessage(student, COLOR_GREEN, "%s", g_train[kind][trHint]);

	return 1;
}

static Train_End(playerid, response, inputtext[], kind)
{
	if(!response)
	{
		return 1;
	}

	Dialog_Sanitize(inputtext);

	new student = Train_Student(playerid, inputtext);

	if(student == -1)
	{
		return 1;
	}

	new string[96];

	Train_SetStyle(student, kind, 0);
	SetPlayerSkin(student, PlayerInfo[student][pMember] >= 1 ? PlayerInfo[student][pModel] : PlayerInfo[student][pSkin]);
	SetPlayerFightingStyle(student, FIGHT_STYLE_NORMAL);
	boxTrainingPoints[student] = 0;
	format(string, sizeof string, "завершил урок по %s с %s", g_train[kind][trName], PlayerInfo[student][pName]);
	SetPlayerChatBubble(playerid, string, COLOR_PURPLE, 30.0, 10000);
	SendClientMessage(student, COLOR_LIGHTGREEN, "Тренер завершил с Вами тренировку по %s", g_train[kind][trName]);

	return 1;
}


DialogResponse:Dlg_LessonBox(playerid, response, listitem, inputtext[])
{
	return Train_Start(playerid, response, inputtext, TRAIN_BOX);
}


DialogResponse:Dlg_LessonKickbox(playerid, response, listitem, inputtext[])
{
	return Train_Start(playerid, response, inputtext, TRAIN_KICKBOX);
}


DialogResponse:Dlg_LessonKungFu(playerid, response, listitem, inputtext[])
{
	return Train_Start(playerid, response, inputtext, TRAIN_KUNGFU);
}


DialogResponse:Dlg_EndLessonBox(playerid, response, listitem, inputtext[])
{
	return Train_End(playerid, response, inputtext, TRAIN_BOX);
}


DialogResponse:Dlg_EndLessonKickbox(playerid, response, listitem, inputtext[])
{
	return Train_End(playerid, response, inputtext, TRAIN_KICKBOX);
}


DialogResponse:Dlg_EndLessonKungFu(playerid, response, listitem, inputtext[])
{
	return Train_End(playerid, response, inputtext, TRAIN_KUNGFU);
}


DialogResponse:Dlg_AnimList(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(listitem == 0)
		{
			SetPlayerSpecialAction (playerid, SPECIAL_ACTION:SPECIAL_ACTION_DANCE1); //танец... до 4
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 1)
		{
			SetPlayerSpecialAction (playerid, SPECIAL_ACTION:SPECIAL_ACTION_DANCE2);
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 2)
		{
			SetPlayerSpecialAction (playerid, SPECIAL_ACTION:SPECIAL_ACTION_DANCE3);
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 3)
		{
			SetPlayerSpecialAction (playerid, SPECIAL_ACTION:SPECIAL_ACTION_DANCE4);
			return 1;
		}
		else if(listitem == 4)
		{
			SetPlayerSpecialAction (playerid, SPECIAL_ACTION:SPECIAL_ACTION_HANDSUP); //танец конец
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 5)
		{
			ApplyAnimation(playerid,"SMOKING","M_smklean_loop",4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 6)
		{
			ApplyAnimation(playerid,"PED","fucku",4.0,false,false,false,false,0,FORCE_SYNC:1);
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 7)
		{
			ApplyAnimation(playerid,"INT_OFFICE","OFF_Sit_Crash",4.1,false,true,true,true,1,FORCE_SYNC:1);
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 8)
		{
			ApplyAnimation(playerid,"BEACH","SitnWait_loop_W",4.1,false,true,true,true,1,FORCE_SYNC:1);//лежать
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 9)
		{
			ApplyAnimation(playerid,"BEACH","Lay_Bac_Loop",4.1,false,true,true,true,1,FORCE_SYNC:1); //лежать
			PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
			return 1;
		}
		else if(listitem == 10)
		{
			ApplyAnimation(playerid,"GANGS","hndshkba",4.1,false,true,true,true,1,FORCE_SYNC:1); //Проваливай!
			return 1;
		}
		else if(listitem == 11)
		{
			ApplyAnimation(playerid,"GANGS","smkcig_prtl",4.1,false,true,true,true,1,FORCE_SYNC:1); //Зивать
			SetPlayerChatBubble(playerid,"зевает",COLOR_PURPLE,30.0,10000);
			return 1;
		}
		else  if(listitem == 12)
		{
			ApplyAnimation( playerid, "DANCING", "dnce_M_b", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 13)
		{
			ApplyAnimation( playerid, "DANCING", "dnce_M_a", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 14)
		{
			ApplyAnimation( playerid, "DANCING", "dnce_M_b", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 15)
		{
			ApplyAnimation( playerid, "DANCING", "DAN_Down_A", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 16)
		{
			ApplyAnimation( playerid, "DANCING", "DAN_Left_A", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 17)
		{
			ApplyAnimation( playerid, "DANCING", "DAN_Loop_A", 4.1, true, true, true, true, 0 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 18)
		{
			ApplyAnimation( playerid, "BEACH", "ParkSit_W_Loop", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 19)
		{
			ApplyAnimation( playerid, "DEALER", "DEALER_DEAL", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 20)
		{
			ApplyAnimation( playerid, "DEALER", "DEALER_IDLE_01", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 21)
		{
			ApplyAnimation( playerid, "DEALER", "DEALER_IDLE_03", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 22)
		{
			ApplyAnimation( playerid, "DEALER", "DRUGS_BUY", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 23)
		{
			ApplyAnimation( playerid, "RYDER", "RYD_Die_PT1", 4.1, true, true, true, true, 1 ,FORCE_SYNC:1);
			return 1;
		}
		else if(listitem == 24)
		{
			ApplyAnimation(playerid,"PED","SEAT_down", 4.1, false, false, false, false, 0 ,FORCE_SYNC:1);
			return 1;
		}
	}
	else
	{
		return 1;
	}


	return 1;
}
