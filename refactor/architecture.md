# Architecture (after the regrouping)

Nothing was rewritten: functions, commands and dialog handlers were moved as they are. The set of `public` / `stock` / `cmd:` / `DialogResponse:` / `hook` definitions is identical before and after (checked by sorting and hashing the definition lines). Build: 0 errors, 0 warnings, stack estimate 2747 cells (unchanged). Not tested on a live server.

## Tree

```
gamemodes/
  rls.pwn                 only the library includes and the ordered include list of the rest (about 100 lines)
  data/                   constants, forward declarations, global variables, enums and tables (moved verbatim, same order)
    constants forwards runtime_vars session_vars live_studio world_vars banks race_tables texts player_info job_tables zone_vars
  core/                   logic moved out of rls.pwn (all included after the data it uses)
    gamemode.inc          OnGameModeInit/Exit, RCON callbacks, SaveAccounts, property loaders
    connect.inc           OnPlayerConnect / OnPlayerDisconnect (Connect_*, Disc_*)
    entry.inc             login / registration follow-up (Login_*), Player_EnterGame
    spawn.inc             SetPlayerWeapons, Spawn_*, SetPlayerSpawn, OnPlayerSpawn
    death.inc             OnPlayerDeath hooks
    player_state.inc      SetPlayerCriminal (wanted level) and related state
    input.inc             OnPlayerUpdate / ClickPlayer / AmmoChange
    chat.inc              OnPlayerCommandText, OnPlayerText hooks
    key_events.inc        OnPlayerKeyStateChange hooks
    vehicle_events.inc    vehicle and player-state callbacks
    checkpoint_events.inc Cp_OnEnter, Cp_OnEnterRace and their parts
    pickup_events.inc     OnPlayerPickUpDynamicPickup hooks
    menu_events.inc       OnPlayerSelectedMenuRow (skin shops)
    object_events.inc     object callbacks
    world_init.inc        CreateVehicles, CreateObjects
    duty.inc              Police_Online / Medics_Online / Taxi_OnDuty / Mechanics_OnDuty
    salary.inc            g_salary[faction][rank] + Salary_Get (PayDay used 189 copy-pasted if-blocks)
    routes.inc            table-driven checkpoint routes: g_lesson_route / g_bus_route + Lesson_Step / Bus_Step
    vehicle_money_helpers.inc  DollarScoreUpdate, PJ, SuperGt, GetXYInBackOfPlayer ...
    helpers.inc           GetClosestPlayer, Weapons_Reset, Player_Teleport, ChangeName, small utilities
    broadcast.inc         chat/radio/team/admin broadcast helpers, music
    checkpoints.inc       streamer checkpoints: Cp_Set / Cp_SetRace / Cp_Clear / Cp_ClearRace + global map icon; Cp_OnEnter(Race) are the old OnPlayerEnter(Race)Checkpoint bodies
    classify.inc          IsACop / IsAMedic / IsAGang / vehicle-type and faction classifiers
    info.inc              ShowStats, PrintBizInfo, PrintSBizInfo, PrintAvtoInfo
    log.inc               Log_Money / Log_Pay / Log_Admin (scriptfiles/logs/logi)
    pickups.inc           Pickups_CheckPlayer, CustomPickups
    races.inc             paintball, car race, moto race
    spectate.inc          Start/Stop/AdvanceSpectate
    speedometer.inc       SpeedVehicle, UpdateSpeedometr, Speedo_Stop, SurfGuard_Off
    text_utils.inc        CheckString, IsIP, split, ProxDetector(S)
    timers.inc            OtherTimer, Timer_Second (Timer_*), Health_Check, Afk_Count, PayDay (Pay_*)
    vehicle_utils.inc     lock / unlock, nearest vehicle, vehicle removal helpers
    weapons.inc           weapon classes, GiveRichGun
    zones.inc             gang zones, Load/SaveGZ, Gz/MzCheck, gang / mafia names
  modules/
    kv_store.inc          (was storage.inc) key/value table + gang zones table
    accounts.inc          account row <-> PlayerInfo, Acc_Save diff
    properties.inc        houses, businesses, workshops
    auth.inc              (was auth_bcrypt.inc) login, registration, PIN, bcrypt
    player_lookup.inc
  commands/
    cmd_core.inc          Pawn.CMD flags, permissions, SendAdminActionToAdmins
    shared.inc            helpers used by commands of several domains (statics made global here)
    admin/    accounts events players properties punish server teleport tools vehicles
    faction/  bank gangs medic members news police
    job/      drugs hitman hotdog materials taxi
    player/   chat emotes fighting help licenses money phone social stats
    property/ business house tuning
    vehicle/  car colors service trade
  dialogs/
    shared.inc            helpers used by several dialogs
    admin armory auth bank business car_shop commands_list faction gps gun_shop help hitman house licenses news_ads player_menu training tuning
```

## Include order (rls.pwn)

The data files were cut out of the old `rls.pwn` at the same places, so the effective order is unchanged; the compiler output (code size 2369612, data size 43625732, stack 2747 cells) is byte-for-byte the same as before the move.

1. libraries (`open.mp`, streamer, sscanf2, `modules/player_lookup.inc`, Pawn.CMD, samp_bcrypt, a_mysql, y_hooks, y_iterate, mdialog, Pawn.RakNet, rakcheat)
2. `modules/kv_store.inc` (needs `g_sql`), `modules/accounts.inc` (needs `PlayerInfo`), `modules/properties.inc` (needs the `*Info` arrays), all included in the middle of the data section
3. `core/*.inc`, then `modules/auth.inc`, `commands/cmd_core.inc`, `commands/shared.inc`, `commands/<domain>/*.inc`, `dialogs/shared.inc`, `dialogs/*.inc`

Per-file `static` is file-local in Pawn, so a `static` helper used by several domain files lives in `shared.inc` without `static` (names were already unique).

## Where things went (old name -> new place)

- `modules/storage.inc` -> `modules/kv_store.inc`; `modules/auth_bcrypt.inc` -> `modules/auth.inc` (include guards renamed too)
- `commands/admin_1..5`, `faction_1..5`, `general_1..29` -> `commands/<domain>/*.inc` by command name (table: `refactor/commands_map.md`)
- `commands/dialogs_1..8` -> `dialogs/*.inc` by dialog name
- many functions of `rls.pwn` -> `core/*.inc` (rls.pwn: 17.8k -> 13.4k lines)

Older notes in `refactor/*.md` still use the old file names (`general_N`, `dialogs_N`, `admin_N`); use the map above.

## Not done / next

- the big handlers (`Cp_OnEnterRace` ~2k lines, `OnPlayerPickUpDynamicPickup` ~1.3k, `OnPlayerStateChange`, `OnPlayerKeyStateChange`, `PayDay` ~1.2k) are good candidates for table-driven rewrites
- `commands/vehicle/car.inc` (1.8k lines), `dialogs/help.inc` (2.3k), `dialogs/faction.inc` (1.9k) are the largest files and could be split by sub-topic

## Pickups and checkpoints

- All pickups are `CreateDynamicPickup` (handler `OnPlayerPickUpDynamicPickup`); ids start from 1.
- Checkpoints: one dynamic CP and one dynamic race CP per player (`core/checkpoints.inc`), with a `MAPICON_GLOBAL_CHECKPOINT` icon so the target is on the radar at any distance. Disconnect cleanup is in the single `OnPlayerDisconnect` hook of `modules/auth.inc`. Not tested on a live server.

## Table-driven handlers

- `Cp_OnEnterRace`: driving-lesson and city-bus routes are rows in `core/routes.inc` (about 1.6k lines of `case CHECKPOINT_n` removed); moto race and kart race step chains are loops over `velogonka[]` / `gonka[]`. `world_events.inc` went from 4.5k to 2.9k lines.
- Behaviour notes: the lesson steps no longer show an empty game text (the string was never filled); bus stop CHECKPOINT_51 used `30 + random(2)` for the fare preview while all others used `32 + random(2)`, now unified to 32.
- Still bespoke: `OnPlayerPickUpDynamicPickup` (1.3k lines, mixed logic), `OnPlayerStateChange`, `OnPlayerKeyStateChange`, `PayDay`.
- `PayDay`: 189 salary `if` blocks (faction x rank) replaced with one `Salary_Get` call and `core/salary.inc` (1182 -> about 690 lines in `core/timers.inc` PayDay). The few non-table salary rules (range bonuses, resets for rank 0, empty treasury/arsenal) stay in `PayDay`.

## Big callbacks split into `hook`s (no behaviour change)

`OnPlayerKeyStateChange` (15 hooks, `core/key_events.inc`), `OnPlayerText` (9, `core/chat.inc`), `OnPlayerStateChange` (9, `core/vehicle_events.inc`), `OnPlayerPickUpDynamicPickup` (10, `core/pickup_events.inc`), `OnGameModeInit` (9, `core/gamemode.inc`) and `OnPlayerDeath` (9, `core/death.inc`) are no longer one `public`: each subsystem is its own y_hooks `hook On...@N(...)` (the `@N` suffix is needed for several hooks of one callback in one file), in the original order, each with a `// <part>` comment. Hooks run in declared order. An early `return 0/1` of the old code became `return Y_HOOKS_BREAK_RETURN_0;` / `return Y_HOOKS_BREAK_RETURN_1;` (YSI names for `~0` / `~1`: stops the chain with that value); falling off the end is `return 1` (continue). Shared locals are recomputed at the top of each hook that needs them (`caridi`, `has_killer`, `sendername`, `ip`). 

## Own publics split into functions

`SetPlayerSpawn` (`core/lifecycle.inc`, 10 `Spawn_*`), `MainSecondTimer` (`core/timers.inc`, 17 `Timer_*`) and `PayDay` (`core/timers.inc`, 9 `Pay_*`) are timer/own publics, not server callbacks, so they are not hooks: the body was cut at statement boundaries into `stock` functions called in the same order. In `SetPlayerSpawn` the early `return 1` paths use the `-1 = fell through` protocol; the other two have no early returns. Shared per-player values (`house`, `bouse`, `checks` by reference, `narko_time`, `hour/minute/second`) are passed as arguments; scratch buffers (`string`, `sendername`) are declared in each function and always written before being read.

## Large core files split by topic (pure move, code size unchanged: 2362220 bytes before and after)

| Old file | New files |
|---|---|
| `core/world_events.inc` (2875 lines) | `core/checkpoint_events.inc` (`Cp_OnEnter`, `Cp_OnEnterRace`), `core/object_events.inc`, `core/pickup_events.inc` (the `OnPlayerPickUpDynamicPickup@N` hooks), `core/menu_events.inc` (`OnPlayerSelectedMenuRow`, `OnPlayerExitedMenu`) |
| `core/lifecycle.inc` (1925 lines) | `core/connect.inc` (connect/disconnect), `core/spawn.inc` (`SetPlayerWeapons`, `Spawn_*`, `SetPlayerSpawn`, `OnPlayerSpawn`), `core/death.inc` (`OnPlayerDeath@N` hooks), `core/entry.inc` (`OnPlayerRequestClass`, `Player_EnterGame`, `Auth_ShowEntry`, register/login), `core/player_state.inc` (`SetPlayerCriminal`, `SetPlayerToTeamColor`) |
| `core/input.inc` (1558 lines) | `core/chat.inc` (`OnPlayerCommandText`, `OnPlayerText@N`), `core/key_events.inc` (`OnPlayerKeyStateChange@N`), `core/input.inc` (`OnPlayerUpdate`, click, ammo) |

All hooks of one callback stay together in one file in their original order. `rls.pwn` includes the new files in the place of the old one.

Update: the first four of the list below have since been reduced (see the next section).

Still large (bespoke logic, not split further): `OnPlayerSelectedMenuRow` (~600 lines), `State_DriverMain` hook (~580), `Pickup_Interiors` hook (~540), `Cp_OnEnter` (~520), `Dlg_TeleportList` (~480), `CreateVehicles` (~465).

## Large functions reduced (tables and helpers)

| Function | Before | Now | How |
|---|---|---|---|
| `OnPlayerSelectedMenuRow` | 605 lines | ~100 | 183 "next skin" `if` chains -> table `g_skin_steps` + `Skin_Step()`; faction skin switch -> computed group; two skin shop menus -> one `Menu_SkinShop()` |
| `State_DriverMain` hook | 582 | ~330 | 28 "faction/job only vehicle" blocks -> runtime table `g_veh_access` (filled by `VehAccess_Init()` at the end of `CreateVehicles`), checked by `VehAccess_Check()` |
| pickup / spawn / checkpoint code | - | -124 x 4 lines | `SetPlayerInterior/Pos/FacingAngle[/VirtualWorld]` runs -> `Player_Teleport()` (`core/helpers.inc`) |
| `Dlg_TeleportList` | 484 | ~110 | 22 identical cases -> table `g_admin_tele` + `AdminTeleport_Go()` |
| `CreateVehicles`, `CreateObjects` | 465 / 296 | short | split into `Vehicles_Part01..08`, `Objects_Part01..04` |
| `OnPlayerPickUpDynamicPickup` hooks | one 540-line hook | 3 more hooks | long hooks cut at plain top-level statements |

Behaviour changes made on purpose: skin shop now charges `CharPrice` for every skin (before, skins with a price missing from the `else if` list were free); the no-op `Cash_Add(-0)` after `CharPrice = 0` was removed; Interior/VirtualWorld may be set before the position instead of after it inside `Player_Teleport`; the dead `format(string, ...)` lines in `Dlg_TeleportList` were dropped.

### `Cp_OnEnter` (core/checkpoint_events.inc)

520 lines -> a ~60-line dispatcher over 9 functions (`Cp_Helicopter`, `Cp_Collector`, `Cp_HaulTruckCheck`, `Cp_HaulFood`, `Cp_HaulDelivery`, `Cp_Prompts`, `Cp_Menus`, `Cp_CarrierLoad`, `Cp_JobWorks`), each returning `-1` when the original code fell through. Eight identical "unload the haul truck into warehouse X" branches became one `Haul_Unload(playerid, tmpcar, &store, name, reset_cp)` (the warehouse variable is passed by reference). `Haul_Unload` also checks that the vehicle is inside the `matscar` range (the old code indexed `MatHaul` without a check). Remaining branches with a different shape (army depot 20, FBI 24, 21, 25) are unchanged.

### `ShowStats` (core/info.inc)

394 -> ~60 lines. The `if/else` chains for faction name, rank (23 blocks, 223 lines), job and level title became tables `g_stats_faction`, `g_stats_ranks`, `g_stats_jobs` with `Stats_FactionName / Stats_RankName / Stats_JobName / Stats_LevelName`. Behaviour fixes: rank blocks for factions 1, 16, 18, 20 tested `PlayerInfo[playerid]` (the viewer) instead of `targetid`, so the rank showed wrongly when looking at another player; now always the target. Unreachable `level >= 22 -> "Дед"` branch dropped (it was shadowed by `level >= 8`).

### `Dlg_HelpMenu` (dialogs/help.inc) and a guard bug

`Dlg_HelpMenu`: 354 -> 208 lines. Each of the 17 pages built its text with 5-9 `format(str,...)+strcat` pairs; now one `Dialog_Open` with a multi-line literal (`\` continuation, the compiler drops the leading blanks of the next line; Pawn has no adjacent-literal concatenation).

**Bug found:** `dialogs/help.inc` and `dialogs/faction.inc` had the include-guard header duplicated (`#define` then a second `#if defined ... #endinput`), so the whole file was skipped by the compiler: all help dialogs and the faction dialogs in them were missing from the build. Duplicate header removed; code size grew by ~37 KB because the code is now actually compiled. No other `.inc` has a doubled guard (checked all).

### `Dlg_CommandSearch` (dialogs/commands_list.inc)

321 -> ~20 lines: 77 `else if(!strcmp(...))` branches became table `g_cmd_help` (command, text) and one loop. Same match rule (case-insensitive exact match, first hit); `/bizwithdraw ` keeps its trailing space from the original (it can never match after `Dialog_Sanitize`, was already dead).

### `Pickup_Interiors` (core/pickup_events.inc)

34 identical "pickup -> teleport" branches (28 plain, 6 police-only doors with the "Дверь заперта!" message, 2 of them also clearing `jailKeys`) moved to a table `g_pick_port` (filled lazily on the first pickup event by `PickPort_Init()`, because pickup ids are runtime values) and handled by `PickPort_Use()` at the top of the hook. Chains whose first `if` was removed were repaired so no `else` attaches to another chain. Branches with real logic (dialogs, gun purchase, cash, skin shops) stay in the hook.

### Audit of include guards and dead code

Checked all 100+ `.inc` files: every file is included, guard names are unique, only `dialogs/help.inc` and `dialogs/faction.inc` had the doubled guard (fixed earlier). All 204 `DialogResponse:` handlers and 341 `cmd:` commands are present in the compiled AMX; every `Dialog_Open` target has a handler (5 handlers are opened by name from `commands/faction/news.inc`, not dead). Removed: unused `GetPlayerID()` (core/helpers.inc) and a 43-line commented-out business block in `PayDay` (core/timers.inc). Strict search found no other unused stocks, publics or globals; `#if defined` conditions refer only to `__DEBUG`.

### Function length census (after the large-function pass)

1033 functions, 36 113 lines in total. Distribution: 857 are <= 50 lines, 125 are 51-100, 26 are 101-150, 22 are 151-300, 3 are over 300.

Over 300 lines: `Setstat_Apply` (commands/admin/players.inc, 356), `Cp_OnEnterRace` (core/checkpoint_events.inc, 342), the `State_DriverMain` hook (core/vehicle_events.inc, 332).
151-300 (top): `Family_Title` 262 and `Dept_Title` 189 (commands/faction/members.inc), `Dlg_CarShopB/C/A` 255/172/161, `OnPlayerConnect` 247, `OnPlayerLogin` 219, `Dlg_HelpMenu` 209 (long text pages), `Spawn_Faction` 206, `Dlg_ServerCommands` 205, `Dlg_DirectoryMenu` 202, two pickup hooks 200/172, `Dlg_BarMenu` 178, `Dlg_Store247Menu` 172, `Dlg_TuneWheels` 162, `Pickups_CheckPlayer` 161, `OnPlayerDisconnect` 161, a chat hook 160, `Dlg_FactionBases` 159, `Dlg_MessagePick` 153, `Dlg_ActionMenu` 151.

### Player name in `PlayerInfo[playerid][pName]`; `Setstat_Apply`

New runtime-only field `pName` (end of `pInfo`, not in the account column table, never saved). It is read once in `hook OnPlayerConnect@0` (core/connect.inc, declared before the auth hook) and re-read after the rename in `core/helpers.inc`. It is not cleared on disconnect, so late timers still see the last nickname instead of an empty string. 250 local `new name[MAX_PLAYER_NAME]; GetPlayerName(...)` pairs were removed and their uses now read `PlayerInfo[x][pName]` directly (265 uses with `playerid`, 92 `targetid`, a few `killerid/seller/suspect/doctor`). Non-`playerid` ids were converted only where a validity check (`IsPlayerConnected`, `!= INVALID_PLAYER_ID`, `has_killer`) precedes the use in the same function; the rest (loops over `i`, array-indexed ids, buffers that are written to) still use `GetPlayerName` (152 calls left). Backup of the whole tree before this step: `backups/pre_name/`.

`Setstat_Apply`: 356 -> 135 lines. 22 "set a field within [min, max]" stats became table `g_setstat`; the special cases (house/business/workshop keys, faction + rank, garage colours, marriage) stay in the `switch`.

### `Cp_OnEnterRace` (core/checkpoint_events.inc)

342 -> 14-line dispatcher over `Race_Exams`, `Race_BusLegs` (+ `Bus_FinishRun`), `Race_Bikes`, `Race_MotoFinish`, `Race_KartLaps`, `Race_KartFinish`. The two copy-pasted bus-finish blocks (route ends 159 and 328) are one `Bus_FinishRun()`; the bike and kart podium code (3 places x 2 races, 6 near-identical blocks) is one `Race_Podium(playerid, name, &first, &second, &third, racing[], &ending)`. Fix: the "Заработок" line of the bus finish printed the earnings after they were reset to 0 (always "0 вирт"); it now prints the amount that was paid. Duplicate `Label_Free` call dropped.

### `State_DriverMain` hook (core/vehicle_events.inc)

332 -> ~25 lines: the body of "player became a driver" is cut into `Drv_Special` (mats car, Hydra, Hunter, tank), `Drv_Licence`, `Drv_Rent` (rental + `VehAccess_Check` + taxi), `Drv_Craft` (boats, planes, category B), `Drv_Incos` (collector vans), `Drv_Trucks` (CNN, compressor, materials, fuel) and `Drv_Bus` (buses, army). Order is unchanged; early returns propagate through the `-1` protocol. Pure move, no logic change.

### `Family_Title` / `Dept_Title` (commands/faction/members.inc)

262 + 189 lines of nested `switch (faction) / switch (rank)` -> one table `g_titles` (dept flag, faction, rank, template; rank 0 = the faction's default) and `Title_Find()`; the two old functions are kept as one-line wrappers so the callers did not change. Same results as before (unknown rank -> faction default, unknown faction -> no message).

### `Dlg_CarShopA/B/C` (dialogs/car_shop.inc)

Three showroom dialogs had 81 identical "if model == X: check cash, say the name, take the price" branches (255 + 172 + 161 lines). They are now one table `g_carshop` (showroom, model, price, message) with `CarShop_Charge()`. A model missing from the table is now refused with a message (before it was let through for free).

### `OnPlayerConnect` (core/connect.inc)

247 -> ~20 lines: `Connect_ResetState` (offers, flags), `Connect_Textdraws` (speedometer/status/km/fuel player textdraws), `Connect_Counters` (active players, gang zones), `Connect_ResetJobs` and `Connect_ResetAccount` (default `PlayerInfo` values), then the logo, spectating mode and `Auth_ShowEntry`. Pure move, same order. `pName` is not touched by the reset (it is set by `hook OnPlayerConnect@0` before).

### `OnPlayerLogin` (core/entry.inc)

219 -> ~30 lines: `Login_CheckIp` (IP-bound account check, the only early exit), `Login_Bind`, `Login_HouseCar` (spawns the house vehicle), `Login_NewAccount` (first-login defaults), `Login_Welcome` (ban check, anti-cash-cheat, welcome text) and `Login_Notices` (donation, leader removal, invitation bonus, IP-protection hint, sold house/business). Pure move, same order; the nickname buffer was replaced by `PlayerInfo[playerid][pName]`.

### `Spawn_Faction` (core/spawn.inc)

206 -> ~45 lines: the 24 per-faction spawn cases are the table `g_spawn_faction` (interior, position, optional angle, virtual world, saved `pInt`, army uniform skin); the few side effects (news flags of factions 9/16/20, attached object of 18) are a small `switch` after the teleport. Behaviour unchanged.

### `Dlg_ServerCommands` (dialogs/commands_list.inc)

205 -> ~35 lines: the pure text pages (general, chats, phone, house, car, business x2, workshop) are the table `g_cmd_lines` printed by `CmdPage_Show()`; the job line of the "work" page is the table `g_cmd_jobs`; the faction chain and the leader page moved verbatim into `Cmds_Faction()` and `Cmds_Leader()`. Output unchanged.

### `Dlg_DirectoryMenu` (dialogs/gps.inc)

202 -> 31 lines: the nine "who is online with this profession / faction" lists are the table `g_directory` (header, faction, rank, job, line template) shown by `Directory_Show()`; the leaders list uses the table `g_directory_leaders` instead of a 24-branch `if` chain, and names come from `PlayerInfo[][pName]`. Output unchanged (the croupier line has no phone number, as before).

### Function length census, second pass

1010 functions, 32 880 lines (was 1033 / 36 113). <= 50 lines: 847; 51-100: 125; 101-150: 26; 151-200: 11; over 200: 1 (`Dlg_HelpMenu`, 209 lines of help text pages). Next largest: pickup hooks @9 (200) and @7 (170), `Dlg_BarMenu` 178, `Dlg_Store247Menu` 170, `Dlg_TuneWheels` 162, `Pickups_CheckPlayer` 161, `OnPlayerDisconnect` 161, chat hook @7 160, `Dlg_FactionBases` 159, `Dlg_MessagePick` 151, `Dlg_ActionMenu` 151.

### `Dlg_BarMenu` (dialogs/business.inc)

178 -> ~65 lines: the six drinks are the table `g_bar_items` (price multiplier, healing, alcohol flag, fighting-skill loss, chat bubble). The old code ran the whole menu inside a loop over every business and repeated each drink six times; now the bar the player stands at is found once. Notes: the old `if(_:GetPlayerHealth(...) < 100)` before the drunk effect was always true (the native returns a bool), so the drunk level is now raised unconditionally (below 20000), the same result; the skill loss of the third alcoholic drink (50 to boxing and kung fu) is kept as it was.

### `Dlg_Store247Menu` (dialogs/business.inc)

170 -> ~85 lines: the store is found once, product/cash checks, till, stock and payment are done once for all eight goods (price = business price x `g_store_mult[item]`), then a `switch` applies the effect. Fixed: the eighth good (pepper spray) checked and credited the till with price x8 but charged the player x7; it now charges x8. Observed, not changed: goods 3 (5 first-aid kits), 6 and 8 only print a message, no item is given.

### `Dlg_PizzaMenu` (dialogs/business.inc)

146 -> ~60 lines: six dishes in the table `g_pizza_items` (price multiplier, healing, animation speed, fighting-skill gain, chat bubble); the pizzeria is found once, then one shared sequence (checks, healing, till, stock, payment, bubble, animation). Same effects as before (the +50 fighting skills stay on the fourth dish only).

### `Dlg_TuneWheels` (dialogs/tuning.inc)

161 -> ~30 lines: the 16 wheel sets (identical code but price and model) are the table `g_tune_wheels` (price, model). Same message, order and "back to the install menu" branch. The other tune dialogs (`Dlg_TuneSpoilers`, `Dlg_TuneColors`, `Dlg_TuneNitro`, `Dlg_TunePaintjob`) have the same shape for part of their cases and can reuse the `E_TUNE_PART` enum.

### `Dlg_TuneSpoilers` (dialogs/tuning.inc)

149 -> ~40 lines: 14 spoilers in the table `g_tune_spoilers` (price, model, the only car model it fits or 0). Order of checks as before: money first, then "your car does not support this" (6 spoilers).

### `Pickups_CheckPlayer` (core/pickups.inc)

161 -> 31 lines: `Pickups_Withdrawal` (drug withdrawal), `Pickups_Workshops`, `Pickups_Businesses`, `Pickups_Houses`; early returns propagate through the `-1` protocol, the player position is passed on. The ten-branch house class chains (occupied / for sale) became one `format` with the table `g_house_class_names` and `House_ClassIndex()` (class 0..3 = Nope, D, C, B; anything else = A, as before).

### `OnPlayerDisconnect` (core/connect.inc)

161 -> ~15 lines: `Disc_Vehicles` (mechanic label, house car), `Disc_Jobs` (workshop workers, skin of the unfinished skin selection...), `Disc_Places`, `Disc_Hunted` (bounty hunter told that the target left), `Disc_Reset`, `Disc_AdminLeave`, `Disc_Cleanup` (textdraws, flags, skills) and `Disc_Transport` (taxi fare paid out). The three copies of "workshop 0/1/2 workers -1" and "workshop 0/1/2 place = 255" are bounds-checked indexed code; dead locals (IP, date, time) and the `pHealth = pHealth` no-op were removed. Order of actions unchanged.

### News dialogs (dialogs/news_ads.inc)

826 -> 513 lines. The three newsrooms (LS/SF/LV) no longer have three copies of each handler: table `g_newsroom` (faction, SMS number, tag, handler suffix, colour, caption) and `g_news_price` (ring / SMS / ad price: limit, caption, prompt, message), shared `News_Menu`, `News_PriceDialog`, `News_OpenPrice`, `News_AdSubmit`, `News_AdEdit`. The 17 `Dlg_*` names stay as 3-line wrappers because other files open them by name. Behaviour changes: price dialogs also check that the player is the leader of that newsroom; the editor text uses the editor's own newsroom (LV no longer signs as SF); `/editad` target is checked (the old code read `PlayerInfo[501]`); messages "вошёл(а)/вышел(а)" unified; the empty-input path of the LV SMS price no longer opens the dialog twice.

### Gun shop (dialogs/gun_shop.inc)

452 -> ~230 lines: six identical purchase handlers (M4, AK-47, MP5, Pistol, Deagle, Shotgun) are the table `g_gun_shop` (weapon, caption, back-menu group, four prices) plus `g_gun_ammo`; shared `GunShop_Buy`, `GunShop_Open`, `GunShop_Back`. The price list is built from the table, so it always matches the price charged (after a purchase the old code re-opened the list with lower, stale prices: M4 "$5000" while charging $7500). `listitem` is range-checked (the old code gave a weapon with 0 ammo for 0 money on an unexpected item) and `useguns` is cleared on every path.

### Pickup hooks @7/@8/@9 (core/pickup_events.inc)

`@7` 170 -> ~50 lines: `Armoury_Take` + table `g_armoury` (FBI/LSPD/SFPD/LVPD: faction, up to three weapons, texts; stock accessors `Armoury_Stock/TakeStock`), `Pick_GangMats`, `Pick_Mushroom`, `Pick_JobCash`. `@8/@9`: the two skin booths share `Skinshop_Enter(playerid, sex)` with the tables `g_skinshop` (men/women) and `g_faction_skin` (24 `else if` rows -> one array); `@9` lost 14 plain teleports (Rifa, Vagos, Groove, Aztec, bank, Ballas, warehouse) to the door table `g_pick_port` (capacity 40 -> 64). `@9` 200 -> ~70 lines.

### GPS dialogs (dialogs/gps.inc, faction.inc, licenses.inc, core/checkpoints.inc)

`Dlg_GpsPlaces`, `Dlg_GpsJobs`, `Dlg_GpsFun`, `Dlg_FactionBases`, `Dlg_TrafficRules`: 93+77+149+159+41 lines -> five tables of points (`g_gps_places/jobs/fun/bases/salons`) and the shared `Gps_Mark()` + `E_GPS_POINT` in core/checkpoints.inc. The "back" button of all four menu pages now returns to the full six-item GPS menu (two pages used a menu without "[6] Disable GPS").

### Fighting lessons (dialogs/training.inc)

Six handlers (start/end of boxing, kick boxing, kung fu) -> `Train_Start`, `Train_End`, `Train_Student`, table `g_train`. 404 -> 348 lines.

### Cleanup pass

- 37 redundant `IsPlayerConnected(i)` inside `foreach (new i : Player)` removed (broadcast, races, timers, ...).
- `SendTeamMessage`, `SendGangMessage`, `SendCopsMessage`: dead first parameter dropped (5 callers updated), now `stock` with `return 1`.
- 52 helpers that were `public` without being timers/callbacks/string-referenced are `stock` now (`IsAMedic`, `IsACop`, `IsAPlane`, `PlayerToPoint`, `ABroadCast`, ...); all 40 names used in `SetTimer/CallLocalFunction` strings were verified to be still in the AMX.
- Renamed: `SavessAkk` -> `Acc_SaveNow`, `ISAMAFIA` -> `IsAMafia`, `Delgun` -> `Weapons_Reset`. `Connect_ResetAccount` now calls `Weapons_Reset` instead of its own copy of the 15 weapon-slot resets.
- `RLS_Random` (unused) removed. Whole-tree backup before the pass: `backups/pre_cleanup/`.

### Follow-ups: GetPlayerName, ad board, gun shop income

- `GetPlayerName` 123 -> 21 calls (2 are the intended reads in connect/helpers, the rest read another player's name through an expression that is not validated locally: `Mobile[i]`, `ChosenPlayer[...]`, `TranPlayer[...]`, `targetid` in punish/gangs...). Replaced calls use `PlayerInfo[id][pName]`; the script only converted a call when the id is `playerid`, a `foreach` variable, a value checked by `IsPlayerConnected`/`Use_Valid`/`Dialog_ReadTarget`, or the argument of a `Pay_*` helper called from the PayDay `foreach`.
- `Dlg_AdSubmit` (ad board at the ATM): no more `format` onto itself (now `strcat` into `ChatText`), the board is cleared when full instead of silently dropping new ads (the player was still charged), an empty text is rejected, cash is re-checked, and the board is shown once to the author instead of once per poster; the dialog said "1000" while charging 5000 - text fixed to 5000.
- Gun shop: income is split between the three mafias (`money / 3`, remainder to LCN) instead of crediting the full price to each.

### The last GetPlayerName calls

123 -> 3 (connect and the rename helper, which fill `pName`, plus a comment). The remaining 16 were converted by hand and each now has a guard: `CMD_ShowBanInfo`, `Mafia_Announce`, `StartSpectate`, the hit-contract text in the chat, `Dlg_AdminPanel`, `Dlg_GiveLicenses`, the plate dialog in car_shop, `Dlg_MoneyTransfer`, `Dlg_LawyerServices` (`IsPlayerConnected` of the other side, "[Ошибка] Игрок не найден!" instead of acting on an empty name). `PN()` now returns `"None"` for an invalid/disconnected id and the stored name otherwise.

### `/arrest` and `OtherTimer`

- `/arrest` (commands/faction/police.inc): refuses cops/armed forces and already jailed players as suspects; the symbolic $1 fee is taken only when the suspect has the money.
- `OtherTimer` (core/timers.inc) 86 -> ~30 lines: the "mph" speedometer branch was dead code (`gSpeedo` is never set to 2) and was removed together with its `TelePos` bookkeeping (the array stays, other files still reset it). The phone part is `Phone_Tick()`: a call whose other side left or has an out-of-range id is ended instead of counting forever.
- `Disc_Phone` (core/connect.inc, called from `OnPlayerDisconnect`): the other party of a call is hung up when a player leaves, so the stale `Mobile[]` id is not inherited by the next player who gets that slot.

### Column and field names

DB columns are snake_case without the type prefix (`sql/rls_schema.sql` is the only schema file; the old `001-006` files moved to `sql/legacy/`, the old database layout is not supported). Pawn enum members are global symbols, so they keep a per-structure prefix (`p`, `h`, `b`, `sb`, `ab`) - without it `owner`, `locked`, `entrance_x` of four structures would collide - but are now spelled consistently (`hEntranceX`, `abExitX`, `abPicX`, `pFuelCar`) and the unclear ones were renamed: `picX`->`abPicX`, `picY`->`abPicY`, `picZ`->`abPicZ`, `pInt`->`pInterior`, `pLocal`->`pLocation`, `pRp`->`pRespect`, `pMobile`->`pPhoneBalance`, `pCar`->`pCarModel`, `pChar`->`pSkin`.

Old column -> new column:

| old | new |
|---|---|
| pLevel | level |
| pHouseKey | house_key |
| pBusinessKey | business_key |
| pAdmin | admin_level |
| pText | text |
| pHP | hp |
| pIpCheck | ip_check |
| pDirectory | directory |
| pCar | car_model |
| pDonateScore | donate_score |
| pDonateMoney | donate_money |
| pDonateRank | donate_rank |
| pReg | reg_state |
| pSex | sex |
| pMuted | muted |
| pCrimes | crimes |
| pExp | exp |
| pCash | cash |
| pPayCheck | pay_check |
| pJailed | jailed |
| pCheatWarns | cheat_warns |
| pJailTime | jail_time |
| pMats | mats |
| pDrugs | drugs |
| pLeader | leader |
| pMember | faction |
| pRank | faction_rank |
| pJob | job |
| pDriverLicense | driver_license |
| pBusinessLicense | business_license |
| pFlyLicense | fly_license |
| pBoatLicense | boat_license |
| pFishLicense | fish_license |
| pGunLicense | gun_license |
| pWeaponSlot2 | weapon_slot_2 |
| pWeaponSlot3 | weapon_slot_3 |
| pWeaponSlot4 | weapon_slot_4 |
| pWeaponSlot5 | weapon_slot_5 |
| pWeaponSlot6 | weapon_slot_6 |
| pWeaponSlot7 | weapon_slot_7 |
| pWeaponSlot8 | weapon_slot_8 |
| pWeaponSlot9 | weapon_slot_9 |
| pWeaponSlotAmmo2 | weapon_slot_ammo_2 |
| pWeaponSlotAmmo3 | weapon_slot_ammo_3 |
| pWeaponSlotAmmo4 | weapon_slot_ammo_4 |
| pWeaponSlotAmmo5 | weapon_slot_ammo_5 |
| pWeaponSlotAmmo6 | weapon_slot_ammo_6 |
| pWeaponSlotAmmo7 | weapon_slot_ammo_7 |
| pWeaponSlotAmmo8 | weapon_slot_ammo_8 |
| pWeaponSlotAmmo9 | weapon_slot_ammo_9 |
| pSilencedPistol | silenced_pistol |
| pDesertEagle | desert_eagle |
| pShotgun | shotgun |
| pMP5 | mp5 |
| pAK47 | ak47 |
| pM4 | m4 |
| pChar | skin |
| pInt | interior |
| pLocal | location |
| pModel | model |
| pPhoneNumber | phone_number |
| pPaydayHad | payday_had |
| pWarns | warns |
| pUnwarns | unwarns |
| pUnwarnTime | unwarn_time |
| pFuel | fuel |
| pMarried | married |
| pDrugMoney | drug_money |
| pMushrooms | mushrooms |
| pMuteTime | mute_time |
| pMobile | phone_balance |
| pBank | bank |
| pLocked | locked |
| pRacketFaction | racket_faction |
| pRacketUsed | racket_used |
| pDebt | debt |
| pBoxSkill | box_skill |
| pKungFuSkill | kung_fu_skill |
| pKickboxSkill | kickbox_skill |
| pRp | respect |
| pLawPoints | law_points |
| pEngineHealth | engine_health |
| pCarWheels | car_wheels |
| pCarPaintjob | car_paintjob |
| pSpoiler | spoiler |
| pCarBumper1 | car_bumper_1 |
| pCarBumper2 | car_bumper_2 |
| pCarColor | car_color |
| pCarNitro | car_nitro |
| pCarHydraulics | car_hydraulics |
| pWorkshopKey | workshop_key |
| pJailPlace | jail_place |
| pMilitaryId | military_id |
| pPhoneCall | phone_call |
| pWantedStars | wanted_stars |
| pHouseCash | house_cash |
| pRobberyCooldown | robbery_cooldown |
| pDrugAddiction | drug_addiction |
| pLastLoginDay | last_login_day |
| pLastLoginMonth | last_login_month |
| pLastLoginHour | last_login_hour |
| pLastLoginMinute | last_login_minute |
| pFuelcar | car_fuel |
| pHealth | health |
| pDrugsType | drugs_type |
| pMarriedTo | married_to |
| pCarNumber | car_number |
| pRegDate | reg_date |
| pRegIp | reg_ip |
| pBoundIp | bound_ip |
| pLastIp | last_ip |
| hEntrancex | entrance_x |
| hEntrancey | entrance_y |
| hEntrancez | entrance_z |
| hExitx | exit_x |
| hExity | exit_y |
| hExitz | exit_z |
| hOwner | owner |
| hValue | value |
| hHealth | health |
| hInt | interior |
| hLock | locked |
| hOwned | owned |
| hTakings | takings |
| hVehicleColor1 | vehicle_color_1 |
| hVehicleColor2 | vehicle_color_2 |
| hClass | house_class |
| hCarX | car_x |
| hCarY | car_y |
| hCarZ | car_z |
| hCarAngle | car_angle |
| hMats | mats |
| hStyle | style |
| hCondition | house_condition |
| bOwned | owned |
| bOwner | owner |
| bMessage | message |
| bExtortion | extortion |
| bEntranceX | entrance_x |
| bEntranceY | entrance_y |
| bEntranceZ | entrance_z |
| bExitX | exit_x |
| bExitY | exit_y |
| bExitZ | exit_z |
| bBuyPrice | buy_price |
| bEntranceCost | entrance_cost |
| bTill | till |
| bLocked | locked |
| bInterior | interior |
| bProducts | products |
| bTill2 | till_2 |
| bPrice | price |
| bBarX | bar_x |
| bBarY | bar_y |
| bBarZ | bar_z |
| bMafia | mafia |
| sbOwned | owned |
| sbOwner | owner |
| sbMessage | message |
| sbEntranceX | entrance_x |
| sbEntranceY | entrance_y |
| sbEntranceZ | entrance_z |
| sbBuyPrice | buy_price |
| sbTill | till |
| sbLocked | locked |
| sbProducts | products |
| sbProductPrice | product_price |
| sbTill2 | till_2 |
| sbMafia | mafia |
| abOwned | owned |
| abOwner | owner |
| abMessage | message |
| abEntranceX | entrance_x |
| abEntranceY | entrance_y |
| abEntranceZ | entrance_z |
| aExitX | exit_x |
| aExitY | exit_y |
| aExitZ | exit_z |
| abBuyPrice | buy_price |
| abWorld | world |
| abLocked | locked |
| abInterior | interior |
| abRent | rent |
| abTill | till |
| picX | pic_x |
| picY | pic_y |
| picZ | pic_z |
| abSalary | salary |
| abWorkers | workers |
| abVisits | visits |
| abPlaces | places |

### Function names

42 helpers got `Module_Verb` names (same style as `Cash_Add`, `Prop_Load`); callbacks, command names and widely used `IsA*` predicates are unchanged. Timer strings in `SetTimer/CallLocalFunction` were renamed together with the functions (all 34 names still resolve to a `public`). Dead `forward PD()` and `forward PaintBall()` removed. Backup: `backups/pre_funcnames/`.

| old | new | old | new |
|---|---|---|---|
| LSNews / LVNews | Broadcast_LsNews / Broadcast_LvNews | OOCNews / OOCOff | Broadcast_News / Broadcast_Ooc |
| ABroadCast / BroadCast | Broadcast_Admin / Broadcast_All | AddsOn / Ddchat | Ads_Enable / Dchat_Enable |
| GzCheck / MzCheck | GangZone_BattleCheck / MafiaZone_BattleCheck | HPCheck / CheckStatus | Health_Check / Vehicle_EngineCheck |
| CountEx | Afk_Count | Menu | Menus_Create |
| Money / Pay / AdmLog | Log_Money / Log_Pay / Log_Admin | SurfCheck | SurfGuard_Check |
| SyncUp / DollarScoreUpdate | Timer_Sync / Score_UpdateAll | ToDevelopSkills | Skill_BarText |
| UpdateSpeedometr | Speedometer_Update | PlayerToKvadrat | Player_InRect |
| ReturnUser | Player_FromText | GetGZColorF | GangZone_ColorOf |
| SearchingHit | Hit_Search | AnRepairVehicle | Vehicle_Repair |
| GivePlayerPPCash | Cash_GiveVisual | GetSRVMoney | Cash_Get |
| CompVehDel | CarMods_Reset | CheckString | Text_HasWebsite |
| FixHour | Time_ShiftHour | MainSecondTimer / ReklamaTimer | Timer_Second / Timer_Advert |
| IsAAntidm | IsInAntiDm | InitLockDoors | Vehicle_InitLocks |
| SaveHomeSbizz | Prop_SaveNow | LoadProperty / LoadBizz / LoadSBizz / LoadAvto | Prop_LoadHouses / Prop_LoadBusinesses / Prop_LoadShops / Prop_LoadWorkshops |
| gateactClose | Gate_CloseMedic | | |

### Keys of `server_values`

The keys (column `name`) are snake_case with a group prefix: `faction_bank_*` (ls_news, sf_news, lv_news, ballas, vagos, grove, aztek, rifa, treasury), `mafia_bank_*` (lcn, yakuza, rm), `mats_*` (army_area51, army_sf, lspd, sfpd, lvpd, fbi, yakuza, rm, lcn, rifa, ballas, aztek, vagos, grove). Changed in `Store_GetInt/SetInt` calls (`data/banks.inc`, 52 places) and in the `server_values` seed of `sql/rls_schema.sql`. Four seed rows that no code reads were dropped: `ArmMats`, `secondsklad51`, `serverrating`, `ocenplayers`. Pawn variables (`armmatbi`, `FracBank`, ...) are unchanged.

### Unused code removed

Functions `GiveArmour`, `UnlockVehicle` and the forward `IsPlayerInZone`; write-only globals `TelePos`, `RingTone`, `numplayers`, `FirstSpawn`, `gActivePlayers`, `gLog`, `gLogin`, `gPlayerLogTries`, `gSpeedo`, `LessonStat` with all their assignments; defines `ADMIN_SPEC_TYPE_*`, `GasMax`, `MAX_STRING`; the field `pRobberyCooldown` and the column `robbery_cooldown` (schema `sql/rls_schema.sql` updated). Backup: `backups/pre_unused/`.

### Auth fixes found on the first live runs

- `samp_bcrypt` 0.4.2 passes custom arguments to its callbacks in different positions for `bcrypt_hash` and `bcrypt_verify`: no custom arguments are used any more (`Bc_Remember` keeps session/account/kind per player, callbacks are `(playerid, hashid)` / `(playerid, bool:success)`).
- The account lookup runs from `OnPlayerConnect` in `core/connect.inc` (after all hooks): from a hook it ran with an empty `pName` and every returning player saw the registration.
- `pTutorial` was never saved (lost in the file -> MySQL migration, the old file stored `Tutorial`): every login repeated the sex/skin selection. New column `tutorial`.

### Anti bunny-hop removed, more saved fields

The bunny-hop check (`BunnyHoppingTime`/`BunnyHoppingPunTime`: forced fall animation on repeated sprint+jump) is removed from `core/key_events.inc`, `core/timers.inc`, `core/connect.inc` and `data/runtime_vars.inc`. Ten `PlayerInfo` fields that were never persisted got columns: `bounty`, `wanted_kills`, `fbi_gun_time`, `area51_gun_time`, `lspd_gun_time`, `air_gun_time`, `drug_time`, `box_style`, `kung_fu_style`, `kick_style` (`sql/rls_schema.sql`, `g_acc_cols`). Backup: `backups/pre_bhop/`.

### Spelling pass over string literals

169 fixes in player-visible texts (only inside string literals, whole words): typos (`зарегестрирован`, `интеръер`, `тренеровку`, `боегого`, `ни кто`, `По мимо`, `Инкосатор`, ...) and Latin letters mixed into Russian words (`Cултан`, `баланc`, `Пасcажир`, ...). Command names, identifiers and gang rank nicknames were left alone. Backup: `backups/pre_spell/`.

### Debug tools module (removed)

`commands/debug.inc` (`/dbg...` test commands) was removed together with its include; the build needs no `__DEBUG_TOOLS` argument. Copy: `backups/preNoDebug/debug.inc`.

### Bug hunt (static scan)

- `core/entry.inc` `Login_HouseCar`: `Fuell[caridhouse[createdcar]]` indexed a `[MAX_PLAYERS]` array with a vehicle id (out of bounds, wrong slot) -> `caridhouse[playerid]`.
- `commands/vehicle/car.inc` `Use_Car`: the buyer paid even if the seller had already sold or lost the car (a second buyer got a moped for money); now the seller's car and both houses are re-checked on accept.
- `core/connect.inc`: new `Disc_Offers`, pending offers made by a leaving player are cleared so a new player in the same slot cannot be accepted by a stale `/use`.
- `core/text_utils.inc` `ProxDetectorS`: both players must be logged in and share interior and virtual world (money/items could be handed to an unlogged slot and vanished; players in identical interiors of different houses counted as "near").
- `core/chat.inc`: `ip[15]` -> `ip[16]` (the last IP character was cut). `/pay` message said $99999 for a 100000 limit.
Backups: `backups/*.preFuel, .preUseCar, .preOffers, .preProx, .preIp`.

- `core/timers.inc` `Timer_Taze`: after the taze/cuff window the player was unfrozen EVERY second for 14 s, which undid handcuffs and other freezes applied meanwhile; now one release at the end, and only when not cuffed. Backup: `backups/timers.inc.preTaze`.
- Checked and clean: timers/`CallLocalFunction`/`mysql_tquery` callbacks exist and their format strings match the public signatures; no `strval(inputtext)` amounts used unchecked; arrays indexed by vehicle id have enough size; `/arrest` time bounded.

### Bug hunt, second pass

- `core/death.inc` (hitman contract): the bounty was paid to the victim and the message printed an empty victim name -> paid to the killer, victim name filled (unused `name` removed). The `HitPlayer` payout used `GivePlayerMoney` (HUD only, nothing saved) -> `Cash_Add`.
- `commands/vehicle/car.inc` (`/use drugs`): the dealer was credited with `GivePlayerMoney` only (never saved) -> `Cash_Add`.
- `commands/faction/gangs.inc` (`/gpayday`): paid `bagCarrySeconds * 350`; that value is 999 for a worker who never carried (idle worker in uniform = 349650 $) and 0 right after a delivery. Now pays the delivered bags (`JobAmmount`) and resets it, refusing 0 bags.
Backups: `backups/death.inc.preBounty`, `car.inc.preDrug`, `gangs.inc.preBags`.

### Bug hunt, third pass

- `commands/job/drugs.inc` `/usedrugs`: the "once per 30 seconds" message had no cooldown (`pDrugTime` was never set); now set to 30 after use. Fighting skills could go negative (`-= 50` from 0), now clamped at 0.
- `commands/vehicle/car.inc` `/use zone`: a civilian could accept a gang zone (owner became faction 0) and the seller's faction was not re-checked; now the buyer must be a gang member and the seller still in the offering faction.
- `commands/vehicle/car.inc` `/use hotdog`: the buyer paid from any distance; now seller must be within 8 m.
- `dialogs/licenses.inc` `Dlg_LawyerServices`: the lawyer deal (payment + teleport to the prison exit) did not re-check that the player is still jailed (state 1).
Backups: `backups/drugs.inc.preCd`, `car.inc.preZone`, `licenses.inc.preFree`.

### Bug hunt, fourth pass

- `commands/faction/medic.inc`: `/narkozav` could push `pDrugAddiction` below 0 (`-= 500`), now clamped; the heal offer dialog now re-checks that the doctor is still near.
- `commands/faction/members.inc`: `/uninvite` and `/giverank` let a member fire or re-rank a colleague of the same or higher rank; non-leaders are now limited to lower ranks.
- Dead features found, not changed: `/hinvite`, `/unhinvite` and `/newcontract` open `Dlg_InfoOnly` (an empty handler; the original had no handler for those dialog ids either), and `IsPlayerHitmanLeader` is never set to 1.
Backups: `backups/medic.inc.preAddict`, `members.inc.preRank`.

### Bug hunt, fifth pass

- `dialogs/bank.inc`: the empty-input branch of the deposit/withdraw/phone/flat-bill/transfer dialogs re-opened the dialog and then went on with an amount of 0 (extra error message, second dialog); now returns. `Dlg_MoneyTransfer` logged the receiver after resetting `TranPlayer[playerid]` to 999 (`PlayerInfo[999]`); the log line now comes first. That dialog is never opened anywhere in the project (dead code, `TranPlayer` is only ever reset).
Backup: `backups/bank.inc.preEmpty`.

### Faction radio `/r` restored

Comparison with the original `rls.pwn` showed that `/r` was lost in the command migration: the original had two `/radio` handlers (car radio and faction radio with the `/r` alias) and only the first was moved. `cmd:r` is back in `commands/faction/members.inc`, rank titles are rows with `ttDept` 2 in `g_titles` (factions 1, 2, 3, 4, 7, 10, 19, 21, 22). `/radio` stays the car radio. Differences from the original: SFPD also shows the "передал сообщение по рации" line, a rank without a title gets the lowest one, other factions get a message instead of silence.
Backup: `backups/members.inc.preRadio`.

## Review fixes (all of the review report)

- Bus fare: the passenger branch required the taxi duty and could never run; it now depends on `AutoBusJob` / `AutoBusMoney`, and the driver gets exactly the fare. A passenger without money is put out of the vehicle, not kicked from the server.
- `GetPlayerVehicleID` is 0 on `PLAYER_STATE_ONFOOT`: `g_last_vehicle[]` (core/vehicle_events.inc) keeps the last vehicle for taxi / lesson respawn, race vehicle removal and the mechanic label. Leaving the taxi ends the shift.
- Weapons are no longer reset when a player leaves a vehicle (a leftover of the removed anticheat).
- Races and paintball: participants are counted at the start (`Race_Count`), cancel and end handle every participant (`Race_Release`) and nobody else; the paintball prize goes to the winner once; kills are reset per match.
- Mafia keys: `GetClosestPlayer()` may return -1; distance is checked for all three mafias.
- `/numbercar` works on the player's own car; an instructor needs the consent of the client on the answer too.
- 24/7 medkits are stored in `hHealth`; `hOwner` is `MAX_PLAYER_NAME + 1`.
- `SetPlayerCriminal` gives one wanted level and one star per crime (`/suspect` gave two stars).
- Texts follow the code: rent 2000, loader 50 per bag, showroom prices = `g_carshop`, armoury wait "up to 30 seconds" (`Health_Check` resets it).
- API: `CreateVehicle` instead of `AddStaticVehicle(Ex)` at runtime, weapon skill 999, readable game text time in the gym.

### House account on sale

`House_RefundTakings()` (core/helpers.inc) pays the owner `hTakings` above the free starting `HOUSE_START_TAKINGS` (100) when the house is sold to the state (`Dlg_PropertySale`) or to a player (`/use house`). Admin sales (`/asellhouse`, sell all) pay nothing, as before. Backup: `backups/preHouseRefund`.

### Hitman agency: /hinvite, /unhinvite, /newcontract

- New `dialogs/hitman.inc`: `Dlg_HitmanInvite`, `Dlg_HitmanUninvite`, `Dlg_ContractTarget` -> `Dlg_ContractAmount`. They reuse the code of the older commands: `Faction_Invite`, `Faction_Dismiss` (commands/faction/members.inc), `Contract_Place` (commands/job/hitman.inc).
- Rights come from the faction (`FACTION_HITMAN` = 23): leader or rank 12, plus the rcon admin for `/unhinvite`. `IsPlayerHitmanLeader` was never set.
- Fixed: the payout in `core/death.inc` checked the faction of the victim instead of the killer; agency messages went to faction 8; the cop limit of a contract was inverted; `Hit_Release()` frees the target when the hitman leaves the server or the Agency.
- `/takecontract` (view from rank 2, take from rank 4, as in `/portable`) and `/mystats` use the same contracts (`pBounty`, `GoChase`, `GetChased`, `GotHit`) through `Hit_IsOpen` / `Hit_Assign`. The second, never filled set of arrays (`PlayerValue`, `PlayerHit`, `HitPlayer`, `KillerID`, `IsPlayerHitman*`...) was removed; `pHitmanKills` (column `hitman_kills`, INT) counts the contracts done. Backup: `backups/preTakeContract`.
- Backup: `backups/preHitman`.
