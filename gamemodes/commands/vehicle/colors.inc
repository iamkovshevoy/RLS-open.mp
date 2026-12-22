// commands: vehicle/colors
#if defined _RLS_CMD_VEHICLE_COLORS_INC
	#endinput
#endif
#define _RLS_CMD_VEHICLE_COLORS_INC

// Vehicle colour picker: vcolor1/vcolor2 select which of the two colours the next/previous commands change.
static Colour_Step(playerid, step)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if (vehicleid == 0)
	{
		return 0;
	}

	if (vcolor2[playerid] == 1 && vcolor1[playerid] == 1)
	{
		scolor[playerid] = (scolor[playerid] + step + 256) % 256;
	}
	else if (vcolor1[playerid] == 0 && vcolor2[playerid] == 0)
	{
		scolor1[playerid] = (scolor1[playerid] + step + 256) % 256;
	}
	else
	{
		return 0;
	}

	ChangeVehicleColours(vehicleid, scolor[playerid], scolor1[playerid]);

	return 1;
}

cmd:changecolorss(playerid, params[])
{
	if (vcolor1[playerid] == 0)
	{
		vcolor2[playerid] = 1;
		vcolor1[playerid] = 1;
	}
	else if (vcolor2[playerid] == 1)
	{
		vcolor1[playerid] = 0;
		vcolor2[playerid] = 0;
	}

	return 1;
}

cmd:selestcolorhh(playerid, params[])
{
	return Colour_Step(playerid, 1);
}

cmd:selestcolorhhss(playerid, params[])
{
	return Colour_Step(playerid, -1);
}
