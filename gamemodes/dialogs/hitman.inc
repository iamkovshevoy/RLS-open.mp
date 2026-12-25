// dialogs: hitman agency (/hinvite, /unhinvite, /newcontract)
#if defined _RLS_DLG_HITMAN_INC
	#endinput
#endif
#define _RLS_DLG_HITMAN_INC

// Target chosen in the first step of /newcontract; the account id shows that the slot still belongs to the same player
static g_contract_target[MAX_PLAYERS];
static g_contract_account[MAX_PLAYERS];

#define HIT_LIST_ROWS (20)

// Players shown to the hitman by /takecontract, one per list row, with their account ids
static g_hit_list[MAX_PLAYERS][HIT_LIST_ROWS];
static g_hit_list_account[MAX_PLAYERS][HIT_LIST_ROWS];
static g_hit_list_count[MAX_PLAYERS];

stock Hit_ShowContracts(playerid)
{
	static list[HIT_LIST_ROWS * 64];

	new line[64], count;

	list[0] = EOS;

	foreach (new i : Player)
	{
		if(count >= HIT_LIST_ROWS)
		{
			break;
		}

		if(i == playerid || gPlayerLogged[i] != 1 || !Hit_IsOpen(i))
		{
			continue;
		}

		format(line, sizeof line, "%s [%i] - $%i\n", PlayerInfo[i][pName], i, PlayerInfo[i][pBounty]);
		strcat(list, line, sizeof list);
		g_hit_list[playerid][count] = i;
		g_hit_list_account[playerid][count] = g_acc_id[i];
		count++;
	}

	g_hit_list_count[playerid] = count;

	if(count == 0)
	{
		return SendClientMessage(playerid, COLOR_GREY, "   Нет доступных контрактов!");
	}

	return Dialog_Open(playerid, Dialog:Dlg_ContractTake, DIALOG_STYLE:DIALOG_STYLE_LIST, "Контракты", list, "Взять", "Отмена");
}


DialogResponse:Dlg_ContractTake(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	if(listitem < 0 || listitem >= g_hit_list_count[playerid] || !IsAHit(playerid))
	{
		return 1;
	}

	// the same rank as for "Givehit" in /portable
	if(PlayerInfo[playerid][pRank] < 4)
	{
		return SendClientMessage(playerid, COLOR_GREY, "   Брать заказы можно только с 4 ранга!");
	}

	if(GoChase[playerid] < 999)
	{
		return SendClientMessage(playerid, COLOR_GREY, "   У вас уже есть контракт! /mystats");
	}

	new target = g_hit_list[playerid][listitem];

	if(!IsPlayerConnected(target) || g_acc_id[target] != g_hit_list_account[playerid][listitem] || !Hit_IsOpen(target))
	{
		return SendClientMessage(playerid, COLOR_GREY, "   Этот контракт уже недоступен!");
	}

	new string[144];

	Hit_Assign(playerid, target);
	format(
		string,
		sizeof string,
		"* Хитман %s взял контракт на %s [%i], плата: $%i.",
		PlayerInfo[playerid][pName],
		PlayerInfo[target][pName],
		target,
		PlayerInfo[target][pBounty]
	);
	SendFamilyMessage(FACTION_HITMAN, COLOR_YELLOW, string);

	return 1;
}


DialogResponse:Dlg_HitmanInvite(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	new targetid;

	if(!Dialog_ReadTarget(playerid, inputtext, targetid))
	{
		return 1;
	}

	if(!Hitman_CanInvite(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не руководитель Агентства!");
	}

	return Faction_Invite(playerid, targetid);
}


DialogResponse:Dlg_HitmanUninvite(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	new targetid;

	if(!Dialog_ReadTarget(playerid, inputtext, targetid))
	{
		return 1;
	}

	if(!Hitman_CanUninvite(playerid))
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Вы не руководитель Агентства!");
	}

	if(targetid == playerid)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали свой ID");
	}

	if(PlayerInfo[targetid][pMember] != FACTION_HITMAN)
	{
		return SendClientMessage(playerid, COLOR_GRAD1, "Этот человек не состоит в Агентстве!");
	}

	if(PlayerInfo[targetid][pLeader] >= 1)
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Вы указали ID лидера");
	}

	// the same rule as in /uninvite; the leader and the rcon admin can fire anyone
	if(!IsPlayerAdmin(playerid) && PlayerInfo[playerid][pLeader] != FACTION_HITMAN && PlayerInfo[targetid][pRank] >= PlayerInfo[playerid][pRank])
	{
		return SendClientMessage(playerid, COLOR_GREY, "Нельзя уволить сотрудника равного или старшего ранга");
	}

	return Faction_Dismiss(playerid, targetid);
}


DialogResponse:Dlg_ContractTarget(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	new targetid;

	if(!Dialog_ReadTarget(playerid, inputtext, targetid))
	{
		return 1;
	}

	g_contract_target[playerid] = targetid;
	g_contract_account[playerid] = g_acc_id[targetid];

	new text[128];

	format(text, sizeof text, "Цель: %s [%i]\nВведите сумму контракта: от $1000 до $100000", PlayerInfo[targetid][pName], targetid);
	Dialog_Open(playerid, Dialog:Dlg_ContractAmount, DIALOG_STYLE:DIALOG_STYLE_INPUT, "Новый контракт", text, "Заказать", "Отмена");

	return 1;
}


DialogResponse:Dlg_ContractAmount(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		return 1;
	}

	new targetid = g_contract_target[playerid];

	if(!IsPlayerConnected(targetid) || g_acc_id[targetid] != g_contract_account[playerid])
	{
		return SendClientMessage(playerid, COLOR_GREY, "[Ошибка] Этот игрок уже вышел с сервера!");
	}

	return Contract_Place(playerid, targetid, strval(inputtext));
}
