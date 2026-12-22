# Code audit: function names and contents (analysis only, nothing changed)

Scope: 1092 definitions (477 functions, 341 commands, 204 dialog handlers, 70 y_hooks) in `gamemodes/`.

## 1. Can be removed
- `RLS_Random` (core/helpers.inc) - the only function nobody calls. (The other "unused" ones are SA-MP callbacks.)
- 36 redundant `if (IsPlayerConnected(i))` right inside `foreach (new i : Player)` (mostly core/broadcast.inc).
- Unused parameters: `SendTeamMessage(team,..)`, `SendGangMessage(family,..)`, `SendCopsMessage(family,..)` - callers pass a faction/playerid that is ignored. `OnPlayerLogin(password)`, `OnPlayerExitVehicle(vehicleid)`.
- Wrappers with one caller: `Setstat_BizKeyValid`, `Acc_Rename`, `Acc_LoadQuery`, `Auth_IsBcrypt`, `ConnectedPlayers`, `Timer_Narko` - inline or keep only if they carry meaning.
- `public` on helpers that are never timers/callbacks (55): `IsAMedic/IsACop/IsAGang/IsABus/IsAPlane...`, `ABroadCast`, `SendFamilyMessage`, `PlayerToPoint`, `GetClosestPlayer`, `Delgun`, `ShowStats`, `Money/Pay/AdmLog`... `public` adds an AMX table entry and a slower call; `stock` is enough (needs checking against `CallLocalFunction` / `SetTimer` strings, which the scan did).

## 2. Repeats (clone pairs, by shared 6-line windows)
| Group | Functions | Idea |
|---|---|---|
| Gun shop | `Dlg_GunShop{Ak47,M4,Mp5,Pistols,Deagle,Shotgun}` (gun_shop.inc) | one table: weapon, ammo, price, skill + one handler |
| GPS | `Dlg_GpsFun`, `Dlg_GpsJobs`, `Dlg_GpsPlaces`, `Dlg_FactionBases`, `Dlg_TrafficRules` | same "list item -> checkpoint + message" shape as `g_directory` |
| News | `Dlg_NewsMenu{Ls,Sf,Lv}` (270 lines), `Dlg_AdSubmit{Ls,Sf,Lv}`, `Dlg_AdEdit{Ls,Sf}`, `Dlg_AdPrice/SmsPrice/RingPrice{Ls,Sf,Lv}` (~410 lines) | one handler with the newsroom (faction 16/9/20) as parameter + table of prices |
| Car shop | `Dlg_CarShopA..F`, `Dlg_CarSale{A,B,C}` | A/B/C are already tabled; E/F and CarSale remain |
| Training | `Dlg_Lesson{Kickbox,KungFu}`, `Dlg_EndLesson{Kickbox,KungFu}` | table: style id, price, skill field |
| Pickups | hooks `OnPlayerPickUpDynamicPickup@8/@9` (21 shared windows) | merge into one table-driven hook |
| Vehicles | `OnPlayerExitVehicle` <-> `OnPlayerStateChange@2` (21 windows) | common function for "left the driver seat" cleanup |
| Property | `Dlg_BizForSale`/`Dlg_WorkshopForSale`, `changecar`/`changehouse`, `refill`/`repair` | buy/sell/transfer helpers |
| Tuning | `endtune`, `repairdvig`, `next` (taxi), `tupdate` | same reset block of per-player state |
| Reset | `Connect_ResetAccount` <-> `Delgun` | `Delgun` already exists; call it |
| Messages | 60x "Место на карте помечено красной меткой", 46x "[Ошибка] Игрок не найден!", 27x "На складе нет материалов!", 23x "Не достаточно денег!" | `Msg_*` helpers / `#define`s so the text is changed in one place |

## 3. Names
- Style is mixed: 263 `Pascal_Under`, 162 `PascalCase`, 23 other. Systems already moved to the new style use `Prefix_Action` (`Acc_`, `Auth_`, `Disc_`, `Drv_`, `Race_`); older ones do not.
- Poor or misleading: `SavessAkk` (-> `Acc_SaveNow`), `SaveHomeSbizz`, `ISAMAFIA` (-> `IsAMafia`), `repairdvig`, `tupdate`, `endtune`, `next`, `mesto`, `Money`/`Pay`/`AdmLog` (log writers: `Log_Money`...), `SearchingHit`, `Delgun` (-> `Weapons_Reset`), `PrintSBizInfo`.
- Only lower-case names left: `strtok`, `split` (kept: library-style helpers).

## 4. Rewrite candidates (priority)
1. News dialogs (~410 lines -> ~120): biggest saving, three identical copies.
2. Gun shop (6 handlers -> table).
3. Pickup hooks `@7/@9` (170 + 200 lines) - table of teleports like `g_pick_port`.
4. GPS family.
5. `SendTeam/Gang/CopsMessage`: drop dead parameters, `stock`, one `foreach` helper taking a predicate/table of factions.
6. `GetPlayerName` still used 123 times (loops over other ids and written buffers).

## 5. Bugs seen while auditing (not fixed)
- `SendTeamMessage` is `public` without a return value; `SendTeamMessage(1, ...)` caller in members.inc relies on it ignoring `team`.
- `Dlg_AdEditSf` is also used for Las Venturas ("legacy: LV shares the SF dialog") - LV editors edit under SF text.
- `/arrest` picks `GetClosestPlayer` without checking it is not a cop; takes $1 (`Cash_Add(suspect, -1)`) even when the suspect has no money.
