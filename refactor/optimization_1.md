# Optimization 1
- `#pragma dynamic 6000` removed (default stack 4096 cells). Compiler estimate of max stack: 5176 -> 3384 cells; measured worst call chain from the .asm ~1300 cells.
- Big dialog/query buffers made `static` (all are fully overwritten by format/mysql_format/explicit EOS before use): OnDialogResponse (texts x3, sellgunmessage x2), rulesdialog(g), avtosdacha, rabotadialog, dil, pdddialog, bac, coordsstring, ShowStats (stringi, playerip, stringus, msg), OnPlayerLogin (tmp2, string2, playersip, currentip, strstre), Auth_OnLoginVerify query, Prop_Load (query, names), Prop_Save (names, part, text, escaped), /leaders list, /pdd rules, Auth register rulesdialog.
- 61 loops `for i < MAX_PLAYERS { if(IsPlayerConnected(i))` -> `foreach (new i : Player)`.
- Backups: backups/rls.pwn.preOpt1, preOpt2.

# Optimization 2
- 12 more MAX_PLAYERS loops -> foreach; 2 empty loops removed (backups: preOpt3, preOpt4).
- OnPlayerUpdate (called ~30x/s per player): dropped unused GetPlayerName/GetPlayerIp, GetVehicleParamsEx only when in a vehicle, GetPlayerWeapon once.
- Left alone on purpose: CompVeh / OnVehicleSpawn / UnLockCar-style loops that iterate all slots with stale per-slot data (changing them changes behaviour).

# Unused code removal (backups: rls.pwn.preUnused, auth_bcrypt.inc.preUnused)
Functions removed (35): right ResetPlayerPCash bigstr IsAtGasStation IsBannedWeapon IsAFaggio SetAllPlayerCheckpoint SetAllCopCheckpoint CarRespawn HideHitmansName HideHitmanName LoginMsg SendPoliceMessage SendMafiaMessage CrimInRange ClearAnim SetCamBack SendHitmansMessage IsMonth31 IsMonth29 strvalEx encode_lights GiveMoney ResetMoney IsPlayerInArea CheckPlayerDistanceToVehicle CompVeh IsAtFuelStation GetName IsAMelee GetWeaponModel GetRPName ReverseSpectate TurnPlayerFaceToPlayer Auth_Reset.
Macros removed (35): timersek SPAWN_CARS SPAWN_GAS_MIN/MAX RunOutTime RefuelWait MAX_REASON_STRING SendFormattedText COLOR_CLUB REGISTER_DIALOG14 COLOR_SINIY COLOR_LG COLOR_KHAKI COLOR_IVORY COLOR_GRAD5/7/8 Statuscolor COLOR_BLUEGREEN COLOR_BROW COLOR_LIFE REOWN_TURF GANGAREA_WARNINGS GANGAREA_TAKE TEAM_CYAN COLOR_ADD TEAM_VAGOS_COLOR TEAM_BALLAS_COLOR TEAM_ORANGE_COLOR COLOR_INVIS COLOR_SPEC CG MAX_GUNS COLOR_STROKA AUTH_STORED_SIZE.
Variables removed: gLastDriver, faggio (/clearchat now prints 96 blank lines, same as sizeof(faggio)*16). IPMSG is still declared but unused-looking: kept (used via dialog text arrays).

# Dead globals (backups: rls.pwn.preUnused2, preUnused3)
Removed 6 globals kept alive only by `#pragma unused` (GangColor, gangkillcount, otvetk, otvetp, taketurfbackcount, ret_memcpy) together with their pragmas.
Removed 22 write-only globals and all their assignments: tex tex2 prezerv nick gSpectateType CountOnZone usegruz gruzmats gLastCar JobOffer ConsumingMoney WatchingTV MatsHolding MapIconsShown CallLawyer KickPlayer gPlayerSpawned StartTime Locator afkto Gas Unspec player_NoCheckTimeVeh.
Kept: apic (assigned from CreateDynamicCP, call has side effects).

# Stage: critical fixes + cleanup (this stretch)
- Debug prints (`print("<callback>")`) now under `#if defined __DEBUG`; `printr`/`FixConsole` removed.
- Dialog input validation helpers `Dialog_ReadTarget` / `Dialog_ReadHouse` (dialogs_1.inc).
- Remaining MAX_PLAYERS loops -> foreach; `DelayKick()` replaces every Kick() (300 ms, epoch-guarded).
- Account-name checks (/rename, /setname, /del, unban and nick-change dialogs) are asynchronous (`NameCheck_Begin` / `NameCheck_Done`, admin_5.inc).
- `Cash_Add(playerid, delta)` is the single entry for pCash deltas (312 sites); `%d` -> `%i` in all format strings.
- House styles / tuning bumpers moved to tables (dialogs_1.inc).
- ~170 commented-out code blocks removed (backups/rls.pwn.preDead, backups/cmd_pre_dead).

# Stage: timers + magic 255
- HPCheck/MainSecondTimer/MzCheck/GzCheck fixes (see report); moto race scheduler condition fixed; SaveAccounts(true) before the 04:50 restart.
- 255 sentinels: NO_HOUSE/NO_BUSINESS/NO_WORKSHOP/NO_LOCAL = -1, NO_PLAYER = INVALID_PLAYER_ID. Accounts need sql/006_no_key_sentinels.sql (manual).
- OnPlayerDeath: has_killer guard (killerid is INVALID_PLAYER_ID for non-player deaths).
- Live studio: state (LIVE_*) split from partner (g_live_partner); Live_End on disconnect/death/state change.
