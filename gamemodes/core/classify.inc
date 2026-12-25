// core: classify
#if defined _RLS_CORE_CLASSIFY_INC
	#endinput
#endif
#define _RLS_CORE_CLASSIFY_INC

stock IsTaxExempt(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];
		new job = PlayerInfo[playerid][pJob];
		new krish = PlayerInfo[playerid][pRacketFaction];

		if(member==13 || member==15 || member==12 || member==17 || member==18|| member==5|| member==6 || member==14 )
		{
			return 1;
		}
		if(leader==13 || leader==15 || leader==12 || leader==17|| leader==18 || leader==5 || leader==6 || leader==14)
		{
			return 1;
		}
		if(member==0 && job == 0)
		{
			return 1;
		}
		if(member==0 && krish > 0)
		{
			return 1;
		}
	}

	return 0;
}


stock IsAMafia(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==5 || member==6 || member==14 )
		{
			return 1;
		}
		if(leader==5|| leader==6 || leader==14)
		{
			return 1;
		}
	}

	return 0;
}


stock IsAGang(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==12 || member==13 || member==15 || member==17 || member==18  )
		{
			return 1;
		}
		if(leader==12 || leader==13 || leader==15 || leader==17 || leader==18)
		{
			return 1;
		}
	}

	return 0;
}


stock IsAMedic(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==4 || member==22)
		{
			return 1;
		}
		else if(leader==4 || leader==22)
		{
			return 1;
		}
	}

	return 0;
}


stock IsAMayor(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==7)
		{
			return 1;
		}
		else if(leader==7)
		{
			return 1;
		}
	}

	return 0;
}


stock IsACop(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==1 || member==2 || member==21 || member==10)
		{
			return 1;
		}
		else if(leader==21 || leader==2 || leader == 10 || leader == 1)
		{
			return 1;
		}
	}

	return 0;
}


stock IsAArm(playerid)
{
	if(IsPlayerConnected(playerid))
	{
		new leader = PlayerInfo[playerid][pLeader];
		new member = PlayerInfo[playerid][pMember];

		if(member==3 || member==19 || member==1 || member==2 || member==21 || member==10)
		{
			return 1;
		}
		else if(leader==3 || leader==19)
		{
			return 1;
		}
	}

	return 0;
}


stock IsInAntiDm(playerid)
{
#if defined __DEBUG
	print("IsAAntidm");
#endif
	if(PlayerToPoint(50.0,playerid,1154.7134,-1767.9990,16.5938)
		||PlayerToPoint(40.0,playerid,829.0444,5.0235,1004.1870)
		||PlayerToPoint(40.0,playerid,1480.9207,-1747.6909,15.3086)// антидм
		||PlayerToPoint(10.0,playerid,263.6395,78.5962,1001.0391)
		||PlayerToPoint(10.0,playerid,-2031.7778,-117.3789,1035.1719)){return 1;}

	return 0;
}


stock IsATerra(playerid)
{
#if defined __DEBUG
	print("IsATerra");
#endif
	if(PlayerToPoint(50.0,playerid,2651.4746,-2004.3387,13.3828)// баллас
		|| PlayerToPoint(50.0,playerid,2774.2703,-1622.6263,10.9219) // вагос
		||PlayerToPoint(50.0,playerid,2492.7532,-1676.3687,13.3380) // грув
		||PlayerToPoint(50.0,playerid,1713.9735,-2114.5122,13.3828) // ацтек
		||PlayerToPoint(50.0,playerid,2184.1218,-1803.6334,13.3693) // рифа
		||PlayerToPoint(50.0,playerid,-61.2984,1364.5847,1080.2109) // база баллас
		||PlayerToPoint(50.0,playerid,303.6300,309.2500,999.1484)// база вагос
		||PlayerToPoint(50.0,playerid,2496.0129,-1708.9232,1014.7422)// база грув
		||PlayerToPoint(50.0,playerid,-49.7558,1400.3553,1084.4297) // база ацтек
		||PlayerToPoint(50.0,playerid,-223.8400,1410.5100,27.7734)){return 1;} //// база рифов

	return 0;
}


stock IsABankomat(playerid)
{
#if defined __DEBUG
	print("IsABankomat");
#endif

	if(PlayerToPoint(3.0,playerid,-1676.34570312,434.01806641,7.08183193) || PlayerToPoint(3.0,playerid,-818.55200195,1567.63708496,27.01933098) ||
		PlayerToPoint(3.0,playerid,-2421.45410156,958.35540771,45.18632126) || PlayerToPoint(3.0,playerid,2174.20336914,1402.93469238,10.96464443) ||
		PlayerToPoint(3.0,playerid,-2621.31445312,1415.23510742,6.88521862) || PlayerToPoint(3.0,playerid,1587.30920410,2218.34838867,10.96464443) ||
		PlayerToPoint(3.0,playerid,-2452.32275391,2252.62988281,4.87058449) || PlayerToPoint(3.0,playerid,2187.36035156,2478.89160156,11.14433193) ||
		PlayerToPoint(3.0,playerid,-1282.38098145,2715.18652344,50.16842651) || PlayerToPoint(3.0,playerid,-2033.32604980,159.50723267,28.94120598) ||
		PlayerToPoint(3.0,playerid,91.92106628,1180.56555176,18.56620598) || PlayerToPoint(3.0,playerid,2236.16186523,-1665.79772949,15.27980804) ||
		PlayerToPoint(3.0,playerid,847.58093262,-1799.19348145,13.71945286) || PlayerToPoint(3.0,playerid,1367.56359863,-1290.13696289,13.44901943) ||
		PlayerToPoint(3.0,playerid,-78.74282837,-1171.64892578,1.95329499) || PlayerToPoint(3.0,playerid,1142.44287109,-1763.92932129,13.59816360) ||
		PlayerToPoint(3.0,playerid,-1551.53637695,-2737.33691406,48.64560318) ||
		PlayerToPoint(3.0,playerid,661.71307373,-576.21777344,16.25428581) ||
		PlayerToPoint(3.0,playerid,557.32824707,-1294.28137207,17.24994087) ||
		PlayerToPoint(3.0,playerid,-2035.70605469,-102.35491180,35.07402039) ||
		PlayerToPoint(3.0,playerid,1919.78381348,-1766.21813965,13.44901943)){return 1;}

	return 0;
}


stock IsAHotDog(playerid)
{
#if defined __DEBUG
	print("IsAHotDog");
#endif
	if(PlayerToPoint(2.0,playerid,1144.0961,-1756.7357,13.6432)
		||PlayerToPoint(2.0,playerid,1413.1958,-1718.1736,13.5469)
		||PlayerToPoint(2.0,playerid,1143.9006,-1754.3907,13.6145)
		||PlayerToPoint(2.0,playerid,1477.0962,-1674.0988,14.0469)
		||PlayerToPoint(2.0,playerid,1471.0443,-1674.0376,14.0469)
		||PlayerToPoint(2.0,playerid,2181.1267,-2268.9629,13.4554)){return 1;}

	return 0;
}


public IsAFoods(playerid)
{
#if defined __DEBUG
	print("IsAFoods");
#endif
	if(IsPlayerInRangeOfPoint(playerid, 2, -2420.219, 984.578, 44.297)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2420.180, 985.945, 44.297)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2225.203, -1153.422, 1025.906)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2576.703, -1284.430, 1061.094)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2155.906, 1606.773, 1000.055)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2209.906, 1607.195, 1000.055)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2222.203, 1606.773, 1000.055)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 495.969, -24.320, 1000.734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 501.828, -1.430, 1000.734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 373.828, -178.141, 1000.734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 330.680, 178.500, 1020.070)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 331.922, 178.500, 1020.070)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 350.906, 206.086, 1008.477)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 361.563, 158.617, 1008.477)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 371.594, 178.453, 1020.070)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 374.891, 188.977, 1008.477)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2155.844, 1607.875, 1000.063)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2202.453, 1617.008, 1000.063)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2209.242, 1621.211, 1000.063)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2222.367, 1602.641, 1000.063)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 500.563, -1.367, 1000.734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 379.039, -178.883, 1000.734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2480.86,-1959.27,12.9609)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1634.11,-2237.53,12.8906)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2139.52,-1161.48,23.3594)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2153.23,-1016.15,62.2344)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -1350.12,493.859,10.5859)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2229.19,286.414,34.7031)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1659.46,1722.86,10.2188)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2647.7,1129.66,10.2188)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2845.73,1295.05,10.7891)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1398.84,2222.61,10.4219)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -1455.12,2591.66,55.2344)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -76.0312,1227.99,19.125)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 662.43,-552.164,15.7109)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -253.742,2599.76,62.2422)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2271.73,-76.4609,25.9609)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1789.21,-1369.27,15.1641)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1729.79,-1943.05,12.9453)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2060.12,-1897.64,12.9297)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1928.73,-1772.45,12.9453)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2325.98,-1645.13,14.2109)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2352.18,-1357.16,23.7734)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1154.73,-1460.89,15.1562)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -1350.12,492.289,10.5859)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2118.97,-423.648,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2118.62,-422.414,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2097.27,-398.336,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2092.09,-490.055,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2063.27,-490.055,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2005.65,-490.055,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2034.46,-490.055,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2068.56,-398.336,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2039.85,-398.336,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -2011.14,-398.336,34.7266)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -1980.79,142.664,27.0703)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2319.99,2532.85,10.2188)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1520.15,1055.27,10.00)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2503.14,1243.7,10.2188)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 2085.77,2071.36,10.4531)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -862.828,1536.61,21.9844)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -14.7031,1175.36,18.9531)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, -253.742,2597.95,62.2422)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 201.016,-107.617,0.898438)) return 1;

	else if(IsPlayerInRangeOfPoint(playerid, 2, 1277.84,372.516,18.9531)) return 1;

	else return 0;
}


stock IsABus(carid)
{
	if(carid==bus[0]
		||carid==bus[1]
		||carid==bus[3]
		||carid==bus[4]
		||carid==bus[5]
		||carid==bus[6]
		||carid==bus[7]
		||carid==bus[8]
		||carid==bus[9]
		||carid==bus[10]
		||carid==bus[11]
		||carid==bus[12]
		||carid==bus[13]
		||carid==bus[14]
		||carid==bus[15]
		||carid==bus[16]
		||carid==bus[17]
		||carid==bus[18]
		||carid==bus[19]
		||carid==bus[20]
		||carid==bus[21]
		||carid==bus[22]
		||carid==bus[23]
		||carid==bus[24])
	{
		return 1;
	}

	return 0;
}


stock IsABoat(carid)
{
	new m = GetVehicleModel(carid);

	if(m==472
		||m==473
		||m==493
		||m==595
		||m==484
		||m==430
		||m==453
		||m==452
		||m==446
		||m==454)
	{
		return 1;}

	return 0;
}


stock IsAPlane(carid)
{
	new m = GetVehicleModel(carid);

	if(m==592
		||m==577
		||m==511
		||m==512
		||m==593
		||m==520
		||m==553
		||m==476
		||m==519
		||m==460
		||m==513
		||m==548
		||m==417
		||m==487
		||m==488
		||m==497
		||m==563
		||m==447
		||m==469){return 1;}

	return 0;
}


stock IsAMatsCar(carid)
{
	if(carid == matscar[0]
		||carid == matscar[1]
		||	carid == matscar[2])
	{
		return 1;
	}

	return 0;
}


stock IsAHit(playerid)
{
	if(PlayerInfo[playerid][pMember] == FACTION_HITMAN || PlayerInfo[playerid][pLeader] == FACTION_HITMAN)
	{
		return true;
	}

	return false;
}


stock IsAnAmbulance(carid)
{
	if(carid >= ambu[0] && carid <= ambu[14] || carid == medmav || carid >= medicsls[0] && carid <= medicsls[5])
	{
		return 1;
	}

	return 0;
}


stock IsCategoryBVehicle(carid)//Лицензии категории B
{
	new m = GetVehicleModel(carid);

	if((m>=400&&m<=405)
		||((m>=409&&m<=426)&& m!=414 && m!=417 && m!=425)
		||m==429
		||m==434
		||m==403
		||m==406
		||m==407
		||m==432
		||m==408
		||m==414
		||m==423
		||m==428
		||m==431
		||m==433
		||m==437
		||m==443
		||m==444
		||m==455
		||m==456
		||m==486
		||m==498
		||m==499
		||m==508
		||m==514
		||m==515
		||m==524
		||m==525
		||m==537
		||m==552
		||m==556
		||m==557
		||m==573
		||m==578
		||m==583
		||m==588
		||m==601
		||m==609
		||m==427
		||m==531
		||m==539
		||m==544
		||m==564
		||m==441
		||m==461
		||m==463
		||m==468
		||m==471
		||m==521
		||m==522
		||m==523
		||m==586
		||m==581
		||m==436
		||m==438
		||m==439
		||m==440
		||m==442
		||m==445
		||m==449
		||m==451
		||m==458
		||m==459
		||m==466
		||m==467
		||m==468
		||m==470
		||m==474
		||m==475)
	{
		return 1;
	}
	else if(m==477
		||m==478
		||m==479
		||m==480
		||m==482
		||m==483
		||m==485
		||((m>=489 && m<=496) && m!=493)
		||m==500
		||(m>=502&&m<=507)
		||m==516
		||m==517
		||m==518
		||(m>=526&&m<=530)
		||(m>=533&&m<=536)
		||((m>=540&&m<=551) && m!=544 && m!=548)
		||m==554
		||m==555
		||(m>=558&&m<=562)
		||(m>=565&&m<=568))
	{
		return 1;
	}
	else if(m==572
		||m==574
		||m==575
		||m==576
		||m==579
		||m==580
		||m==582
		||m==585
		||m==587
		||m==589
		||m==596
		||m==597
		||m==598
		||m==599
		||m==600
		||(m>=602 && m<=605))
	{
		return 1;
	}

	return 0;
}


stock IsATrashTruck(carid)
{
	if(carid >= trashTrucks[0] && carid <= trashTrucks[1]) return 1;

	return 0;
}
