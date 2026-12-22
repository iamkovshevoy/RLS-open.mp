# mdialog migration
- Whole `OnDialogResponse` (10.5k lines, switch over numeric ids) removed; each case became `DialogResponse:Dlg_<id>` in commands/dialogs_1..8.inc (id = old numeric dialog id).
- Every `ShowPlayerDialog(p, N, ...)` -> `Dialog_Open(p, Dialog:Dlg_N, ...)`; info-only dialogs (no old handler) -> `Dlg_Info`.
- Dynamic ids (faction_5 /editad, general_9 /n) now pass the function name string ("Dlg_5001" ...).
- Dialog_Sanitize(inputtext) at the start of every handler that reads input (same %s / % stripping as before).
- Dropped as dead (never shown anywhere): 200, 5003, 9989, 10008, 10009. Handlers now fire only for the dialog actually shown to that player (old code answered any spoofed id).
- Old debug logging (logs==1 printf per dialog) not kept.
- Backups: backups/rls.pwn.preMdialog, backups/cmd_pre_mdialog/.

# Dialog names
Dlg_<id> renamed to Dlg_<EnglishName> (e.g. 1 AuthLogin, 2934 AdminPin, 3389 MainMenu, 7925.. GunShop*, 6004.. Tune*). The id->name table is in refactor/dialog_names.md.
