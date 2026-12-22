# Architecture plan: module and file naming

Status: PROPOSAL, nothing is changed yet. Waiting for approval (include order changes, many files).

## What is wrong now

| Problem | Where |
|---|---|
| Commands live in `general_1..29` and `admin_1..5`: the number says nothing, one file mixes unrelated commands (`general_6`: hotdog, home, kiss, fixcar; `general_24`: makeadmin, sethp, colors) | `commands/` |
| Dialog handlers live in `dialogs_1..8` in the order of the old `OnDialogResponse` switch, not by topic | `commands/` |
| `commands/` holds both Pawn.CMD commands, dialog handlers and the command infrastructure (`cmd_core.inc`) | `commands/` |
| Module names describe the implementation, not the job: `auth_bcrypt`, `storage` (a key/value table) | `modules/` |
| `rls.pwn` is 17.8k lines: constants, data enums, timers, callbacks, broadcast helpers, jobs, vehicles, all in one file | `rls.pwn` |
| Include order is implicit (the comments say "needs PlayerInfo") | `rls.pwn` |

## Target tree

```
gamemodes/
  rls.pwn                      only: config macros, #include list (documented order), public callbacks that cannot move
  core/
    config.inc                 NO_HOUSE / LIVE_* / limits and other constants (no includes of data)
    log.inc                    Money/Pay/AdmLog + DEV_LOG helpers
    broadcast.inc              SendFamilyMessage, SendJobMessage, ABroadCast, OOCNews ...
    kick.inc                   DelayKick
    timers.inc                 MainSecondTimer, OtherTimer, HPCheck, CountEx, GzCheck, MzCheck, SurfCheck
  modules/
    accounts.inc               (stays) account row <-> PlayerInfo, Acc_Save diff
    auth.inc                   (was auth_bcrypt.inc) login, registration, PIN, bcrypt
    kv_store.inc               (was storage.inc) key/value table
    properties.inc             (stays) houses, businesses, workshops, petrol stations <-> DB
    player_lookup.inc          (stays)
    live_studio.inc            (new, from rls.pwn) LIVE_* states and Live_* helpers
    speedometer.inc            (new, from rls.pwn) PlayerText speedometer, UpdateSpeedometr, fuel
    workshop.inc / jobs.inc    (new, later phase)
  commands/
    cmd_core.inc               (stays) flags, OnPlayerCommandReceived, SendAdminActionToAdmins
    admin/       players.inc, world.inc, vehicles.inc, accounts.inc, properties.inc, punish.inc, tools.inc
    faction/     police.inc, medic.inc, news.inc, bank.inc, leaders.inc, gangs.inc
    player/      chat.inc, phone.inc, emotes.inc, money.inc, licenses.inc, help.inc, stats.inc
    property/    house.inc, business.inc, workshop.inc, tuning.inc
    vehicle/     car.inc, taxi_bus.inc, rent.inc, fuel.inc
    job/         trucker.inc, mechanic.inc, drugs.inc, hotdog.inc, hitman.inc
  dialogs/
    auth.inc, bank.inc, house.inc, business.inc, car_shop.inc, tuning.inc, licenses.inc, faction.inc, gun_shop.inc, admin.inc, misc.inc
```

Rules for names: lower case, English nouns, one topic per file, a file is at most ~600 lines (split by sub-topic).

## Phases (each phase compiles to 0 errors / 0 warnings and gets a backup before it starts)

1. **Modules rename** (small, no logic change): `auth_bcrypt` -> `auth`, `storage` -> `kv_store`; update the three `#include` lines.
2. **Commands regroup by domain**: every `cmd:` / `alias:` / `flags:` block is classified by a table (command -> domain file) and moved by a script, so no code is edited, only moved. `general_*` and `admin_*` disappear. Static helpers move together with their commands.
3. **Dialogs regroup by topic** into `dialogs/`, `DialogResponse:Dlg_*` blocks moved as they are (names are already English).
4. **Extract from `rls.pwn`** (largest and riskiest): constants -> `core/config.inc`, then helpers/timers/modules in the order of their dependencies. Done in small steps, one compile per step.
5. **Documentation**: `refactor/architecture.md` with the include order and "what depends on what"; update the memory notes.

## Decisions I need

1. Scope: phases 1-3 only (rename and regroup the existing files), or also phase 4 (split `rls.pwn`)?
2. Folder names: English as above, OK? (`commands/player/`, `property/`, `job/` ...)
3. Include order will change (rule: only with your agreement). The new order is documented in `rls.pwn` next to the includes; everything that depends on `PlayerInfo`, the `*Info` arrays and the config stays after them.

## Risks

- Moving `static` functions and `forward` declarations between files can create "symbol used before definition" warnings: they are fixed during the compile loop, no `#pragma` used.
- y_hooks: two `hook` of the same callback in different files collide, so hooks stay in one place per callback.
- Nothing runs on a live server: the result is verified by compilation only, same as before.
