#include "strings.h"

static const char *const strings[S_COUNT] = {
    [S_OK] = "OK",
    [S_CHOOSE] = "Choose",
    [S_HELD] = "Held",
    [S_EQUIPPED_SHORT] = "Eqp",
    [S_CATEGORY] = "Category",
    [S_WHO_CAN_EQUIP] = "Who can equip",
    [S_STATS] = "Stats",
    [S_GIL_AFTER] = "Gil after",
    [S_MOST] = "Most",
    [S_LV] = "Lv",
    [S_HIT] = "Hit",
    [S_CONFIRM] = "Confirm",
    [S_FORBIDDEN] = "Forbidden",
    [S_SELECT] = "Select",
    [S_CURSOR] = "Cursor",
    [S_UNITS] = "Units",
    [S_TARGET] = "Target",
    [S_EXP] = "EXP",
    [S_PREVIOUS] = "Previous",
    [S_NEXT] = "Next",
    [S_ENTER] = "Enter",
    [S_DELETE] = "Delete",
    [S_DONE] = "Done",
    [S_PREVIOUS_SET] = "Prev. set",
    [S_NEXT_SET] = "Next set",
    [S_SLOT] = "Slot",
    [S_CANCEL_SHORT] = "Back",
    [S_PLACES] = "Places", /* travel: R steps to the next place with a menu */
    [S_PASS] = "Pass",
    [S_ROUND] = "Round",
    [S_BID] = "Bid",
    [S_BONUS] = "Bonus",
    [S_LEVEL_UP] = "Up!",
    [S_MVP] = "MVP",
    [S_FACING] = "Facing",
    [S_OBJECTIVE] = "Objective", /* the start banner draws it as art */
    /* the clan card's labels are tiles on the DS (no message) */
    [S_MEMBERS] = "Members",
    [S_COMPLETED] = "Completed",
    [S_PAGE] = "Page",
    /* settings: gameplay_overlay.m's title, tabs, markers and status lines */
    [S_GAMEPLAY_OPTIONS] = "Gameplay options",
    [S_GROUP_PRESENTATION] = "Presentation",
    [S_GROUP_BATTLE] = "Battle",
    [S_GROUP_PARTY] = "Party",
    [S_GROUP_QUESTS] = "Quests",
    [S_GROUP_SHOPS] = "Shops",
    [S_ON] = "On",
    [S_OFF] = "Off",
    [S_TOGGLE] = "On/Off",
    [S_CLI_ON] = "CLI override on",
    [S_CLI_OFF] = "CLI override off",
    [S_SETTINGS_IDLE] = "Saved options apply the next time you open the app.",
    [S_SETTINGS_SAVED] = "Saved. Reopen the app to apply changes.",
    [S_SETTINGS_FAILED] = "Could not save Settings.plist.",
};

const char *ui_string(UiString id)
{
    return id >= 0 && id < S_COUNT && strings[id] ? strings[id] : "";
}
