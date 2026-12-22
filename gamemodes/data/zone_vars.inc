// data: zone_vars
#if defined _RLS_DATA_ZONE_VARS_INC
	#endinput
#endif
#define _RLS_DATA_ZONE_VARS_INC

new OnmZONE[1][20];
new ZoneOnBattlem[1];
new ZoneTimerm[1];
new allowedmfactions[] = { 5,6, 14};
new MZSafeTime[1];
new FrakCDm[20];
enum MzoneInfo
{
	mFrakVlad,
	mNapad,
}
new MZInfo[1][MzoneInfo];
//--------------
new OnZONE[120][20];
new ZoneOnBattle[120];
new ZoneTimer[120];
new allowedfactions[] = { 12,13,15,17,18};
new GZSafeTime[120];
enum GzoneInfo
{
	gID,
	Float:gCoords[4],
	gOwnerFaction,
	gAttack,
}
new GZInfo[120][GzoneInfo];
new FrakCD[20];
forward MafiaZone_BattleCheck();

//------------------------------------------------------------------------------------------------------
