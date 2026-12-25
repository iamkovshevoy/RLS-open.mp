// core: checkpoint events
#if defined _RLS_CORE_CHECKPOINT_EVENTS_INC
	#endinput
#endif
#define _RLS_CORE_CHECKPOINT_EVENTS_INC

stock Cp_Helicopter(playerid)
{
	if(VertMats[playerid]==1)
	{
		if(vertmatbi >= 10000)//если на складе 100к то
		{
			SendClientMessage(playerid, COLOR_GREY, "Вертолёт загружен");
			SendClientMessage(playerid, COLOR_WHITE,"Отвезите материалы на зону 51");
			VertMats[playerid]=2;
			Cp_Clear(playerid);
			Cp_Set(playerid,334.5107,1994.6956,17.6406,10); // ставим чекпоинт
			return 1;
		}
		vertmatbi += 10000;
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Маты успешно загружены! Компоненты материалов в вертолёте: %i/10000", vertmatbi);
		SendClientMessage(playerid, COLOR_WHITE,"Отвезите материалы на зону 51");
		VertMats[playerid]=2;
		Cp_Clear(playerid);
		Cp_Set(playerid,334.5107,1994.6956,17.6406,10); // ставим чекпоинт
	}
	else if(VertMats[playerid]==2)
	{
		if(armmatbi >= 49999)//если на складе 100к то
		{
			SendClientMessage(playerid, COLOR_GREY, "Склад заполнен!");
			Cp_Clear(playerid);
			return 1;
		}
		vertmatbi -= 10000; // РАзгрузились онуляем маты в вертолёте
		armmatbi += 10000; // добовляем к складу 10000
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Маты успешно доставлены! Компоненты материалов в вертолёте: %i/10000", vertmatbi);
		SendClientMessage(playerid, COLOR_WHITE, "На складе Зоны 51 %i/50000 матов", armmatbi);
		Cp_Clear(playerid);
		MatsArmyCar[playerid]=0;
		VertMats[playerid]=0;
		SaveMaterials();
	}
	//==============[инкассатор]==============

	return -1;
}


stock Cp_Collector(playerid)
{
	if(PlayerToPoint(10.0, playerid,1422.6906,-1715.8539,2.1657))
	{
		SendClientMessage(playerid,COLOR_GREEN,"Отвезите деньги к банкомату!");
		Cp_Clear(playerid);
		new rand = random(sizeof(RandomSpawn));

		Cp_Set(playerid,RandomSpawn[rand][0],RandomSpawn[rand][1],RandomSpawn[rand][2],RandomSpawn[rand][3]);
		PicCP[playerid] = 4;
	}
	if(PlayerToPoint(10.0, playerid,1919.7749,-1760.5482,13.5469))
	{
		SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины и отнесите деньги в банкомат");
		Cp_Clear(playerid);
		SetPlayerAttachedObject(playerid,3,1210,5,0.299999,0.099999,0.000000,0.000000,-83.000000,0.000000,1.000000,1.000000,1.000000);
		carriesCash[playerid] = 1;
		PicCP[playerid] = 0;
	}
	if(PlayerToPoint(10.0, playerid,1361.9775,-1290.5338,13.3604))
	{
		SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины и отнесите деньги в банкомат");
		Cp_Clear(playerid);
		SetPlayerAttachedObject(playerid,3,1210,5,0.299999,0.099999,0.000000,0.000000,-83.000000,0.000000,1.000000,1.000000,1.000000);
		carriesCash[playerid] = 1;
		PicCP[playerid] = 0;
	}
	if(PlayerToPoint(10.0, playerid,1137.8004,-1755.2164,13.5811))
	{
		SendClientMessage(playerid,COLOR_GREEN,"Выйдите из машины и отнесите деньги в банкомат");
		Cp_Clear(playerid);
		SetPlayerAttachedObject(playerid,3,1210,5,0.299999,0.099999,0.000000,0.000000,-83.000000,0.000000,1.000000,1.000000,1.000000);
		carriesCash[playerid] = 1;
		PicCP[playerid] = 0;
	}
	// the haul tables are indexed by "vehicle id - first truck id": the player has to sit in one of those trucks
}


stock Cp_HaulTruckCheck(playerid)
{
	new tmpcar = GetPlayerVehicleID(playerid);

	switch(MatsArmyCar[playerid])
	{
		case 1000:
		{
			if(tmpcar < comptruck[0] || tmpcar - comptruck[0] >= sizeof(comptruck)) return SendClientMessage(playerid, COLOR_GREY, "Вы не в грузовике!");
		}

		case 2525:
		{
			if(tmpcar < benzovoz[0] || tmpcar - benzovoz[0] >= sizeof(benzovoz)) return SendClientMessage(playerid, COLOR_GREY, "Вы не в грузовике!");
		}

		case 20, 21, 24, 25, 31, 35, 100, 101, 102, 103, 104, 150:
		{
			if(tmpcar < matscar[0] || tmpcar - matscar[0] >= sizeof(matscar)) return SendClientMessage(playerid, COLOR_GREY, "Вы не в грузовике!");
		}
	}
	//------------------------------ [  продуктовощ ] ----------

	return -1;
}


stock Cp_HaulFood(playerid)
{
	new tmpcar = GetPlayerVehicleID(playerid);

	if(MatsArmyCar[playerid]==1000)//продукты
	{
		if(PlayerHaul[tmpcar-comptruck[0]][pLoad] >= 5000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Машина заполнена!");
			Cp_Clear(playerid);
			return 1;
		}
		PlayerHaul[tmpcar-comptruck[0]][pLoad] += 5000;// Згрузили грузовик..
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Продукты загружены! Продуктов в машине: %i/5000",PlayerHaul[tmpcar-comptruck[0]][pLoad]);
		Cp_Clear(playerid);
		SendClientMessage(playerid, COLOR_WHITE, "(( Введите: /sellprodz, чтобы начать развозку. Примечание: Нужно быть у бизнеса ))");
	}
	//------------------------------ [  Бензовоз ] ----------
	if(MatsArmyCar[playerid]==2525)//продукты
	{
		if(PlayersHaul[tmpcar-benzovoz[0]][sLoad] >= 5000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Машина заполнена!");
			Cp_Clear(playerid);
			return 1;
		}
		PlayersHaul[tmpcar-benzovoz[0]][sLoad] += 5000;// Згрузили грузовик..
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Продукты загружены! Продуктов в машине: %i/5000",PlayersHaul[tmpcar-benzovoz[0]][sLoad]);
		Cp_Clear(playerid);
		SendClientMessage(playerid, COLOR_WHITE, "(( Введите: /sellbenz, чтобы начать развозку. Примечание: Нужно быть у бизнеса ))");
	}

	return -1;
}

// Unloads the haul truck into a warehouse (store is passed by reference); true = the checkpoint is handled and nothing else may run
stock Haul_Unload(playerid, tmpcar, &store, const name[], bool:reset_cp = false)
{
	if(tmpcar < matscar[0] || tmpcar - matscar[0] >= sizeof(MatHaul))
	{
		return false;
	}

	if(MatHaul[tmpcar - matscar[0]][mLoad] == 0 || store >= 49999)
	{
		SendClientMessage(playerid, COLOR_WHITE, "Склад %s заполнен, либо грузовик пуст!", name);
		Cp_Clear(playerid);

		return true;
	}

	MatHaul[tmpcar - matscar[0]][mLoad] -= 5000;
	store += 5000;
	Cp_Clear(playerid);
	MatsArmyCar[playerid] = 0;
	SendClientMessage(playerid, TEAM_GROVE_COLOR, "Маты успешно доставлены! Компоненты материалов: %i/5000", MatHaul[tmpcar - matscar[0]][mLoad]);
	SendClientMessage(playerid, COLOR_WHITE, "Склад %s: %i/50000", name, store);

	if(reset_cp)
	{
		CP[playerid] = 0;
	}

	SaveMaterials();

	return false;
}


stock Cp_HaulDelivery(playerid)
{
	new string[100];
	new tmpcar = GetPlayerVehicleID(playerid);

	if(CP[playerid]==500)
	{
		SendClientMessage(playerid, COLOR_GREEN, "Вы получили премию, в размере: 600 вирт");
		Cash_Add(playerid, 600);
		Cp_Clear(playerid);
		CP[playerid]= 0;
	}
	else if(MatsArmyCar[playerid]==20)
	{
		if(MatHaul[tmpcar-matscar[0]][mLoad] >= 5000 || armmatbi < 5000)
		{
			SendClientMessage(playerid, COLOR_GREY, "Склад пуст или грузовик полон!");
			Cp_Clear(playerid);
			return 1;
		}
		MatHaul[tmpcar-matscar[0]][mLoad] += 5000;// Згрузили грузовик..
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Материалы успешно загружены! Компоненты материалов: %i/5000", MatHaul[tmpcar-matscar[0]][mLoad]);
		armmatbi -= 5000;// отнимаем со склада загруженные маты
		Cp_Clear(playerid);
		format(string, sizeof(string), "На складе Зоны 51: %i/50000", armmatbi);
		SendClientMessage(playerid, COLOR_WHITE, "Введите: /carm, чтобы начать развозку материалов");
		SaveMaterials();
	}
	else if(MatsArmyCar[playerid]==35)
	{
		if(Haul_Unload(playerid, tmpcar, sfpdmats, "SFPD", true))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==150)
	{
		if(Haul_Unload(playerid, tmpcar, lvpdmats, "LVPD"))
		{
			return 1;
		}
	}
	//=========================[Склады банд]========================================
	else if(MatsArmyCar[playerid]==100)
	{
		if(Haul_Unload(playerid, tmpcar, ballasmatbi, "The Ballas"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==101)
	{
		if(Haul_Unload(playerid, tmpcar, vagosmatbi, "The Vagos"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==102)
	{
		if(Haul_Unload(playerid, tmpcar, groovmatbi, "The Grove"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==103)
	{
		if(Haul_Unload(playerid, tmpcar, aztekmatbi, "The Aztek"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==104)
	{
		if(Haul_Unload(playerid, tmpcar, rifamatbi, "The Rifa"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==31)
	{
		if(Haul_Unload(playerid, tmpcar, lspdmatbi, "LSPD"))
		{
			return 1;
		}
	}
	else if(MatsArmyCar[playerid]==24)
	{
		if(MatHaul[tmpcar-matscar[0]][mLoad] == 0 || fbimats >= 49999)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Склад FBI заполнен либо грузовик пуст!");
			Cp_Clear(playerid);
			return 1;
		}
		MatHaul[tmpcar-matscar[0]][mLoad] -= 5000;//Рзагрузились
		fbimats += 5000;// прибовляем на склад ЛСПД 5к матов
		Cp_Clear(playerid);
		MatsArmyCar[playerid]=0;
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Маты успешно доставлены! Компоненты материалов: %i/5000", MatHaul[tmpcar-matscar[0]][mLoad]);
		SendClientMessage(playerid, COLOR_WHITE, "Склад FBI: %i/50000", fbimats);
		SaveMaterials();
	}
	else if(MatsArmyCar[playerid]==21)
	{
		if(MatHaul[tmpcar-matscar[0]][mLoad] == 0 || armmatsf >= 49999)
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Склад Армии SF заполнен, или грузовик пуст!");
			Cp_Clear(playerid);
			return 1;
		}
		MatHaul[tmpcar-matscar[0]][mLoad] -= 5000;//Рзагрузились
		armmatsf += 5000;// прибовляем на склад ЛСПД 5к матов
		Cp_Clear(playerid);
		MatsArmyCar[playerid]=0;
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Оружие успешно доставлено! Оружие: %i/5000", MatHaul[tmpcar-matscar[0]][mLoad]);
		SendClientMessage(playerid, COLOR_WHITE, "Склад Армии SF: %i/50000", armmatsf);
		SaveMaterials();
	}
	else if(MatsArmyCar[playerid]==25)
	{
		if(MatHaul[tmpcar-matscar[0]][mLoad] == 0 || armmatsf >= 49999)
		{
			SendClientMessage(playerid, COLOR_WHITE, "Склад армии San Fiero заполнен, либо грузовик пуст!");
			Cp_Clear(playerid);
			return 1;
		}
		MatHaul[tmpcar-matscar[0]][mLoad] -= 5000;//Рзагрузились
		armmatsf += 5000;// прибовляем на склад ЛСПД 5к матов
		Cp_Clear(playerid);
		MatsArmyCar[playerid]=0;
		SendClientMessage(playerid, TEAM_GROVE_COLOR, "Оружие успешно доставлено! Оружие: %i/5000", MatHaul[tmpcar-matscar[0]][mLoad]);
		SendClientMessage(playerid, COLOR_WHITE, "Склад Армии Sf: %i/50000", armmatsf);
		SaveMaterials();
	}

	return -1;
}


stock Cp_Prompts(playerid)
{
	if(CP[playerid] == 123)
	{
		Cp_Clear(playerid);
		SendClientMessage(playerid, COLOR_WHITE, "Введите /sloading для загрузки");
		CP[playerid] = 0;
	}
	if(IsPlayerInDynamicCP(playerid, dinamic[playerid]))
	{
		if(showhelp[playerid] == 0) return Dialog_Open(playerid, Dialog:Dlg_HelpShort, DIALOG_STYLE:DIALOG_STYLE_MSGBOX, "Помощь","Здравствуйте, я объясню Вам как играть на этом сервере.\nЧто вам делать, куда идти в данный момент", "Далее >>", "Отмена");
	}

	return -1;
}


stock Cp_Menus(playerid)
{
	if(IsPlayerInDynamicCP(playerid, dinamicash[playerid]))
	{
		static avtosdacha[512];

		format(avtosdacha,sizeof(avtosdacha), "Цена экзамена 500 вирт\nХотите  сдать на права?");
		Dialog_Open(playerid, Dialog:Dlg_DriveExam,DIALOG_STYLE:DIALOG_STYLE_MSGBOX,"Автосдача на права",avtosdacha, "Да", "Нет");
		return 1;
	}
	else if(PicCP[playerid]==2)
	{
		if(useguns[playerid] == 0)
		{
			if(PlayerInfo[playerid][pBusinessKey] != NO_BUSINESS) return	SendClientMessage(playerid, COLOR_GRAD1,"Вы бизнесмен");
			Dialog_Open(
				playerid,
				Dialog:Dlg_JobHireInfo,
				DIALOG_STYLE:DIALOG_STYLE_MSGBOX,
				"Устройство на работу",
				"Посмотреть список доступных работ?",
				"Да",
				"Нет"
			);
			return 1;
		}
	}
	else if(PicCP[playerid]==4)
	{
		new rand = random(sizeof(RandomSpawn));

		Cp_Set(playerid,RandomSpawn[rand][0],RandomSpawn[rand][1],RandomSpawn[rand][2],RandomSpawn[rand][3]);
		return 1;
	}
	else if(CP[playerid] == 50)
	{
		if(PlayerInfo[playerid][pJob] == 20)
		{
			new carid = GetPlayerVehicleID(playerid);

			if(IsATrashTruck(carid))
			{
				Cp_Clear(playerid);
				SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Мусор загружен! Следуйте к следующей точке!");
				GameTextForPlayer(playerid, "~g~+2000$", 5000, 1);
				new rand = random(sizeof(trashRoutes));

				Cp_Set(playerid, trashRoutes[rand][0], trashRoutes[rand][1], trashRoutes[rand][2], 8.0);
				CP[playerid] = 51; trashMoney[playerid] = 2000;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, " * Вы не в мусоровозе!");
			}
		}
	}
	else if(CP[playerid] == 51)
	{
		if(PlayerInfo[playerid][pJob] == 20)
		{
			new carid = GetPlayerVehicleID(playerid);

			if(IsATrashTruck(carid))
			{
				Cp_Clear(playerid);
				SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Мусор загружен! Следуйте к следующей точке!");
				GameTextForPlayer(playerid, "~g~+2000$", 5000, 1);
				new rand = random(sizeof(trashRoutes));

				Cp_Set(playerid, trashRoutes[rand][0], trashRoutes[rand][1], trashRoutes[rand][2], 8.0);
				CP[playerid] = 52; trashMoney[playerid] = 2000;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, " * Вы не в мусоровозе!");
			}
		}
	}
	else if(CP[playerid] == 52)
	{
		if(PlayerInfo[playerid][pJob] == 20)
		{
			new carid = GetPlayerVehicleID(playerid);

			if(IsATrashTruck(carid))
			{
				Cp_Clear(playerid);
				SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Мусор загружен! Следуйте на свалку!");
				Cp_Set(playerid, -1800.2332,-1653.7528,28.8222, 8.0);
				CP[playerid] = 53; trashMoney[playerid] = 2000;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, " * Вы не в мусоровозе!");
			}
		}
	}
	else if(CP[playerid] == 53)
	{
		if(PlayerInfo[playerid][pJob] == 20)
		{
			new carid = GetPlayerVehicleID(playerid);

			if(IsATrashTruck(carid))
			{
				Cp_Clear(playerid);
				SendClientMessage(playerid, COLOR_LIGHTBLUE, " * Верните машину на стоянку мусоровозов в Los Santos!");
				Cp_Set(playerid, 2197.0632,-1977.6503,13.5526, 8.0);
				CP[playerid] = 54; trashMoney[playerid] = 2000;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, " * Вы не в мусоровозе!");
			}
		}
	}
	else if(CP[playerid] == 54)
	{
		if(PlayerInfo[playerid][pJob] == 20)
		{
			new carid = GetPlayerVehicleID(playerid);

			if(IsATrashTruck(carid))
			{
				Cp_Clear(playerid);
				SendClientMessage(playerid, COLOR_LIGHTBLUE, "Введите /mduty, чтобы начать следующий рейс!");
				GameTextForPlayer(playerid, "~g~+8000$", 5000, 1);
				Cash_Add(playerid, 8000);
				CP[playerid] = 0; trashMoney[playerid] = 0;
			}
			else
			{
				SendClientMessage(playerid, COLOR_GREY, "Вы не в мусоровозе!");
			}
		}
	}
	else if(CP[playerid]==0)
	{
		Cp_Clear(playerid);
	}

	return -1;
}


stock Cp_CarrierLoad(playerid)
{
	if(GruzCP[playerid] == 1 && PlayerToPoint(2.0,playerid,600.4599,868.0458,-42.9609))
	{
		Cp_Clear(playerid);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,FORCE_SYNC:1);
		SetPlayerAttachedObject(playerid, 1 , 2358, 1,0.11,0.36,0.0,0.0,90.0);
		ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,FORCE_SYNC:1);
	}
}


stock Cp_JobWorks(playerid)
{
	new string[100];

	if(Works[playerid])
	{
		if(JobCP[playerid] == 1 && IsPlayerInRangeOfPoint(playerid,2.0,2230.3528,-2286.1353,14.3751))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				Cp_Clear(playerid);
				Cp_Set(playerid,2172.4146,-2255.5405,13.3041,1.5);
				ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,FORCE_SYNC:1);
				SetPlayerAttachedObject(playerid, 1 , 2060, 1,0.11,0.36,0.0,0.0,90.0);
				ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,true,false,false,true,1,FORCE_SYNC:1);
				JobCP[playerid] = 2;
				bagCarrySeconds[playerid] = 1;
				usemesh[playerid] = 1;
			}
		}
		if(JobCP[playerid] == 2  && IsPlayerInRangeOfPoint(playerid,2.0,2172.4146,-2255.5405,13.3041))
		{
			if(!IsPlayerInAnyVehicle(playerid))
			{
				if(bagCarrySeconds[playerid] < 10)
				{
					DelayKick(playerid);
					return 1;
				}
				JobAmmount[playerid] ++;
				SendClientMessage(playerid, COLOR_GREEN, "Перенесено мешков: {ffffff}%i",JobAmmount[playerid]);
				Cp_Clear(playerid);
				bagCarrySeconds[playerid] = 0;
				usemesh[playerid] = 0;
				ApplyAnimation(playerid,"CARRY","crry_prtial",4.0,false,false,false,false,1,FORCE_SYNC:0);
				if(IsPlayerAttachedObjectSlotUsed(playerid,1)) RemovePlayerAttachedObject(playerid,1);
				Cp_Set(playerid,2230.3528,-2286.1353,14.3751,1.5);
				JobCP[playerid] = 1;
			}
		}
	}
	else if(CP[playerid] == 500)//грузчиики
	{
		Cash_Add(playerid, 600);
		CP[playerid] = 0;
		format(string, sizeof(string), "~g~+600");
		GameTextForPlayer(playerid, string, 5000, 1);
		Cp_Clear(playerid);
		//new setsweepCP = 30 - SweepCP[playerid];
	}

	else
	{
		switch(gPlayerCheckpointStatus[playerid])
		{
			case CHECKPOINT_HOME:
			{
				PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
				Cp_Clear(playerid);
				gPlayerCheckpointStatus[playerid] = CHECKPOINT_NONE;
				GameTextForPlayer(playerid, "~w~Вы~n~~y~Дома", 5000, 1);
			}
		}
	}

	return -1;
}


stock Cp_OnEnter(playerid)
{
	new ret;

	ret = Cp_Helicopter(playerid);

	if(ret != -1)
	{
		return ret;
	}
	Cp_Collector(playerid);
	ret = Cp_HaulTruckCheck(playerid);

	if(ret != -1)
	{
		return ret;
	}
	ret = Cp_HaulFood(playerid);

	if(ret != -1)
	{
		return ret;
	}
	ret = Cp_HaulDelivery(playerid);

	if(ret != -1)
	{
		return ret;
	}
	ret = Cp_Prompts(playerid);

	if(ret != -1)
	{
		return ret;
	}
	ret = Cp_Menus(playerid);

	if(ret != -1)
	{
		return ret;
	}
	Cp_CarrierLoad(playerid);
	ret = Cp_JobWorks(playerid);

	if(ret != -1)
	{
		return ret;
	}

	return 1;
}


// Driving exam and bus route checkpoints
stock Race_Exams(playerid)
{
	new string[100];

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		if(LessonCar[playerid] == 1)
		{
			if(!Lesson_Step(playerid))
			switch(pLessonCar[playerid])
			{
				case CHECKPOINT_66:
				{
					new Float:health;

					GetVehicleHealth(GetPlayerVehicleID(playerid),health);
					if(health >= 850)
					{
						JobCarTime[playerid] = 0;
						LessonCar[playerid] = 0;
						TakingLesson[playerid] = 0;
						PlayerInfo[playerid][pDriverLicense] = 1;
						Cp_ClearRace(playerid);
						SendClientMessage(playerid, COLOR_GREEN, "Вы успешно сдали на права! Пожалуйста припаркуйте автомобиль!");
					}
					else
					{
						SendClientMessage(playerid, COLOR_GRAD1, "Вы не достаточно хорошо водите, чтобы получить права");
						JobCarTime[playerid] = 0;
						LessonCar[playerid] = 0;
						TakingLesson[playerid] = 0;
					}
				}
			}
		}
		if(AutoBusJob[playerid] == 1)
		{
			if(!Bus_Step(playerid))
			switch(pAutoBusLS[playerid])
			{
				case CHECKPOINT_51:
				{
					AutoBusCheck[playerid]++;
					format(string, sizeof(string), "cost: $%i",AutoBusCheck[playerid] * (30 + random (2)));
					GameTextForPlayer(playerid, string, 5000, 4);
					pAutoBusLS[playerid] = CHECKPOINT_52;
					Cp_SetRace(playerid, CP_TYPE:0,2433.6008,-1460.0776,23.9579,2448.9790,-1440.3479,23.9634, 7.0);
				}
			}
		}
	}
}

// Finishing a bus run: the player is paid and the route ends
stock Bus_FinishRun(playerid)
{
	new carid = GetPlayerVehicleID(playerid);

	if(!IsABus(carid))
	{
		SendClientMessage(playerid, COLOR_GRAD1, "Вы не в автобусе!");

		return 0;
	}

	new earned = TransportMoney[playerid];
	new Float:health;

	Cp_Clear(playerid);
	RaceCP[playerid]++;
	BusCP[playerid]--;
	Label_Free(taxiFareLabel3d[playerid]);
	TransportDuty[playerid] = 0;
	Cp_ClearRace(playerid);
	Cash_Add(playerid, earned);
	TransportValue[playerid] = 0;
	TransportMoney[playerid] = 0;
	SendClientMessage(playerid, COLOR_YELLOW2, "Рейс завершён");
	GetVehicleHealth(carid, health);

	if(health < 600 && PlayerInfo[playerid][pCash] >= 100)
	{
		SendClientMessage(playerid, COLOR_WHITE, "- За ремонт: 100 вирт");
		Cash_Add(playerid, -100);
	}

	SendClientMessage(playerid, COLOR_WHITE, "- Заработок: %i вирт ", earned);
	SendClientMessage(playerid, COLOR_YELLOW2, "Рейс завершён");

	return 1;
}


stock Race_BusLegs(playerid)
{
	if(RaceCP[playerid] == 159 || RaceCP[playerid] == 328)
	{
		Bus_FinishRun(playerid);
	}

	if(RaceCP[playerid] >= 300 && RaceCP[playerid] <= 328)//форт карсон
	{
		new carid = GetPlayerVehicleID(playerid);

		if(IsABus(carid))
		{
			Cp_Clear(playerid); RaceCP[playerid]++; BusCP[playerid]--;
			new setbusCP = 29 - BusCP[playerid];

			{
				Cp_SetRace(
					playerid,
					CP_TYPE:0,
					BusRaceFort[setbusCP][0],
					BusRaceFort[setbusCP][1],
					BusRaceFort[setbusCP][2],
					BusRaceFort[setbusCP+1][0],
					BusRaceFort[setbusCP+1][1],
					BusRaceFort[setbusCP+1][2],
					8.0
				);
			}
		}
		else
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не в автобусе!");
			Cp_ClearRace(playerid); BusCP[playerid] = 0; RaceCP[playerid] = 0;
		}
	}
	if(RaceCP[playerid] >= 110 && RaceCP[playerid] <= 158)//ТУТ
	{
		new carid = GetPlayerVehicleID(playerid);

		if(IsABus(carid))
		{
			Cp_Clear(playerid); RaceCP[playerid]++; BusCP[playerid]--;
			new setbusCP = 48 - BusCP[playerid];

			{
				Cp_SetRace(
					playerid,
					CP_TYPE:0,
					BusRace[setbusCP][0],
					BusRace[setbusCP][1],
					BusRace[setbusCP][2],
					BusRace[setbusCP+1][0],
					BusRace[setbusCP+1][1],
					BusRace[setbusCP+1][2],
					8.0
				);
			}
		}
		else
		{
			SendClientMessage(playerid, COLOR_GRAD1, "Вы не в автобусе!");
			Cp_ClearRace(playerid); BusCP[playerid] = 0; RaceCP[playerid] = 0;
		}
	}

}

// Bike race laps and the finish of the bike race
stock Race_Bikes(playerid)
{
	new tmp2[30];

	if(RaceCP[playerid] >= 50 && RaceCP[playerid] <= 60)
	{
		new leg = (RaceCP[playerid] - 49) % sizeof(velogonka);
		new next_leg = (leg + 1) % sizeof(velogonka);
		RaceCP[playerid] = (RaceCP[playerid] == 60) ? 50 : RaceCP[playerid] + 1;
		Cp_ClearRace(playerid);
		motochet[playerid] += 1;
		Cp_SetRace(
			playerid,
			CP_TYPE:1,
			velogonka[leg][0],
			velogonka[leg][1],
			velogonka[leg][2],
			velogonka[next_leg][0],
			velogonka[next_leg][1],
			velogonka[next_leg][2],
			8.0
		);
		format(tmp2, sizeof(tmp2), "~b~%i/35", motochet[playerid]);
		GameTextForPlayer(playerid, tmp2, 5000, 3);
	}
	if(motochet[playerid] == 35)
	{
		RaceCP[playerid] = 36;
		Cp_SetRace(playerid,CP_TYPE:1,gonka[0][0],gonka[0][1],gonka[0][2],0.0,0.0,0.0,8);
	}
}

// Winners' podium of a race: place 1..3 pays 15000 / 10000 / 5000; returns true when a prize was given
stock Race_Podium(playerid, const name[], &first, &second, &third, racing[], &ending)
{
	new place, prize;
	new text[48];

	if(first == 999)
	{
		first = playerid;
		place = 1;
		prize = 15000;
	}
	else if(second == 999)
	{
		second = playerid;
		place = 2;
		prize = 10000;
	}
	else if(third == 999)
	{
		third = playerid;
		place = 3;
		prize = 5000;
	}
	else
	{
		return false;
	}

	foreach (new i : Player)
	{
		if(racing[i] != 0)
		{
			format(text, sizeof text, "~n~~n~~n~~n~~n~~n~~g~%s finished - %s", name, place == 1 ? "1st" : (place == 2 ? "2nd" : "3d"));
			GameTextForPlayer(i, text, 2500, 3);
			SendClientMessage(playerid, 0x6495EDFF, "Вы выиграли %i вирт!", prize);
			Cash_Add(playerid, prize);
			racing[playerid] = 0;
			ending = 1;

			return true;
		}
	}

	return false;
}


stock Race_MotoFinish(playerid)
{
	if(RaceCP[playerid] != 36)
	{
		return -1;
	}

	RaceCP[playerid] = 0;
	Cp_ClearRace(playerid);
	motochet[playerid] = 0;
	DestroyVehicle(GetPlayerVehicleID(playerid)); // before the teleport, which takes the player out of the vehicle
	Player_Teleport(playerid, 0, 2690.2271, -1700.9700, 10.4215, 45.9013);

	if(Race_Podium(playerid, PlayerInfo[playerid][pName], FirstmotoWinner, SecondmotoWinner, ThirdmotoWinner, Playermoto, EndingmotoRound))
	{
		return 1;
	}

	Playermoto[playerid] = 0; // finished without a prize

	return -1;
}


stock Race_KartLaps(playerid)
{
	new tmp2[30];

	if(RaceCP[playerid] >= 10 && RaceCP[playerid] <= 30)
	{
		new leg = RaceCP[playerid] - 9;

		RaceCP[playerid]++;
		Cp_ClearRace(playerid);
		raceCheckpointsDone[playerid] += 1;
		Cp_SetRace(playerid, CP_TYPE:1, gonka[leg][0], gonka[leg][1], gonka[leg][2], gonka[leg + 1][0], gonka[leg + 1][1], gonka[leg + 1][2], 8.0);
		format(tmp2, sizeof(tmp2), "~b~%i/22", raceCheckpointsDone[playerid]);
		GameTextForPlayer(playerid, tmp2, 5000, 3);
	}
	if(raceCheckpointsDone[playerid] == 22)
	{
		RaceCP[playerid] = 31;
		Cp_SetRace(playerid,CP_TYPE:1,gonka[0][0],gonka[0][1],gonka[0][2],0.0,0.0,0.0,8);
	}
}


stock Race_KartFinish(playerid)
{
	if(RaceCP[playerid] != 31)
	{
		return -1;
	}

	RaceCP[playerid] = 0;
	Cp_ClearRace(playerid);
	SetPlayerInterior(playerid, 3);
	raceCheckpointsDone[playerid] = 0;
	DestroyVehicle(GetPlayerVehicleID(playerid));

	if(Race_Podium(playerid, PlayerInfo[playerid][pName], FirstKartWinner, SecondKartWinner, ThirdKartWinner, PlayerKarting, EndingKartRound))
	{
		return 1;
	}

	PlayerKarting[playerid] = 0;
	RaceCP[playerid] = 0;
	Cp_ClearRace(playerid);
	SetPlayerInterior(playerid, 3);
	raceCheckpointsDone[playerid] = 0;
	SetPlayerPos(playerid, 831.9918, 1.6614, 1004.1797);
	SetPlayerFacingAngle(playerid, 39.0413);
	DestroyVehicle(GetPlayerVehicleID(playerid));

	return 1;
}


stock Cp_OnEnterRace(playerid)
{
	Cp_ClearRace(playerid);
	Race_Exams(playerid);
	Race_BusLegs(playerid);
	Race_Bikes(playerid);

	if(Race_MotoFinish(playerid) == 1)
	{
		return 1;
	}

	Race_KartLaps(playerid);
	Race_KartFinish(playerid);

	return 1;
}
