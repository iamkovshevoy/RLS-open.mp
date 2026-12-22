// data: session_vars
#if defined _RLS_DATA_SESSION_VARS_INC
	#endinput
#endif
#define _RLS_DATA_SESSION_VARS_INC

new bool:g_auth_busy[MAX_PLAYERS]; // audit bcrypt: password operation in progress
new g_auth_session[MAX_PLAYERS]; // audit bcrypt: connection id, guards async callbacks
new gOoc[MAX_PLAYERS];
new gNews[MAX_PLAYERS];
new lNews[MAX_PLAYERS];
new LvNews[MAX_PLAYERS];
new gFam[MAX_PLAYERS];
new BigEar[MAX_PLAYERS];
new CellTime[MAX_PLAYERS];
new SafeTime[MAX_PLAYERS];
new PhoneOnline[MAX_PLAYERS];
new gDice[MAX_PLAYERS];
new Mobile[MAX_PLAYERS];
new Tel[MAX_PLAYERS];

