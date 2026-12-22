// Поздравляю с выигрышем!
// Чистый мод RLS, разработчик и создатель Rustam Rich.
// Начало написания мода: Март 2011.
// Связь с создателем: VK - vk.com/rustam_zhe
// Паблик в VK: vk.com/rustam_rich_public
// Скайп: therealrichzhe

#define STRONG_TAGS

#include <open.mp>
#include <streamer>
#include <sscanf2>
#include "modules/player_lookup.inc"
#include <Pawn.CMD>
#include <samp_bcrypt>
#include <a_mysql>
#include <YSI_Coding\y_hooks>
#include <YSI_Data\y_iterate>
#include <mdialog>
#include <Pawn.RakNet>
#include <rakcheat>
#include <rustext>
#include "data/constants.inc"
#include "data/forwards.inc"
#include "data/runtime_vars.inc"
#include "modules/kv_store.inc" // audit mysql: needs only g_sql
#include "data/session_vars.inc"
#include "data/live_studio.inc"
#include "data/world_vars.inc"
#include "data/banks.inc"
#include "data/race_tables.inc"
#include "data/texts.inc"
#include "data/player_info.inc"
#include "modules/accounts.inc" // audit mysql: needs PlayerInfo, so it is included right after it

enum hInfo
{
	Float:hEntranceX,
	Float:hEntranceY,
	Float:hEntranceZ,
	Float:hExitX,
	Float:hExitY,
	Float:hExitZ,
	Float:hCarX,
	Float:hCarY,
	Float:hCarZ,
	Float:hCarAngle,
	hOwner[MAX_PLAYER_NAME + 1], // +1 for the end of the string
	hValue,
	hHealth,
	hInt,
	hLock,
	hOwned,
	hTakings,
	hClass,
	hVehicleColor1,
	hVehicleColor2,
	hPickup,
	hMapIcon,
	hMats,
	hStyle,
	hCondition
};

new HouseInfo[690][hInfo];
#include "modules/properties.inc" // audit mysql: needs the four *Info arrays, so it is included right after them
#include "data/job_tables.inc"
main()
{
	print("Samp Role Play");
	print("Rustam_Rich");
	print("Year: 2011");
}
#include "core/vehicle_money_helpers.inc"
#include "data/zone_vars.inc"
#include "core/helpers.inc"
#include "core/broadcast.inc"
#include "core/checkpoints.inc"
#include "core/classify.inc"
#include "core/info.inc"
#include "core/log.inc"
#include "core/pickups.inc"
#include "core/races.inc"
#include "core/spectate.inc"
#include "core/speedometer.inc"
#include "core/text_utils.inc"
#include "core/salary.inc"
#include "core/timers.inc"
#include "core/vehicle_utils.inc"
#include "core/routes.inc"
#include "core/weapons.inc"
#include "core/zones.inc"
#include "core/duty.inc"
#include "core/gamemode.inc"
#include "core/chat.inc"
#include "core/key_events.inc"
#include "core/input.inc"
#include "core/connect.inc"
#include "core/spawn.inc"
#include "core/death.inc"
#include "core/entry.inc"
#include "core/player_state.inc"
#include "core/vehicle_events.inc"
#include "core/checkpoint_events.inc"
#include "core/object_events.inc"
#include "core/pickup_events.inc"
#include "core/menu_events.inc"
#include "core/world_init.inc"
#include "modules/auth.inc"
#include "commands/cmd_core.inc"
#include "commands/shared.inc"
#include "commands/admin/accounts.inc"
#include "commands/admin/events.inc"
#include "commands/admin/players.inc"
#include "commands/admin/properties.inc"
#include "commands/admin/punish.inc"
#include "commands/admin/server.inc"
#include "commands/admin/teleport.inc"
#include "commands/admin/tools.inc"
#include "commands/admin/vehicles.inc"
#include "commands/faction/bank.inc"
#include "commands/faction/gangs.inc"
#include "commands/faction/medic.inc"
#include "commands/faction/members.inc"
#include "commands/faction/news.inc"
#include "commands/faction/police.inc"
#include "commands/job/drugs.inc"
#include "commands/job/hitman.inc"
#include "commands/job/hotdog.inc"
#include "commands/job/materials.inc"
#include "commands/job/taxi.inc"
#include "commands/player/chat.inc"
#include "commands/player/emotes.inc"
#include "commands/player/fighting.inc"
#include "commands/player/help.inc"
#include "commands/player/licenses.inc"
#include "commands/player/money.inc"
#include "commands/player/phone.inc"
#include "commands/player/social.inc"
#include "commands/player/stats.inc"
#include "commands/property/business.inc"
#include "commands/property/house.inc"
#include "commands/property/tuning.inc"
#include "commands/vehicle/car.inc"
#include "commands/vehicle/colors.inc"
#include "commands/vehicle/service.inc"
#include "commands/vehicle/trade.inc"
#include "dialogs/shared.inc"
#include "dialogs/admin.inc"
#include "dialogs/armory.inc"
#include "dialogs/auth.inc"
#include "dialogs/bank.inc"
#include "dialogs/business.inc"
#include "dialogs/car_shop.inc"
#include "dialogs/commands_list.inc"
#include "dialogs/faction.inc"
#include "dialogs/hitman.inc"
#include "dialogs/gps.inc"
#include "dialogs/gun_shop.inc"
#include "dialogs/help.inc"
#include "dialogs/house.inc"
#include "dialogs/licenses.inc"
#include "dialogs/news_ads.inc"
#include "dialogs/player_menu.inc"
#include "dialogs/training.inc"
#include "dialogs/tuning.inc"

