/* The one-screen UI's own words: labels the game has no message for.
 * Everything else comes from the game's message tables. This is the one
 * flagged table the design requires (spec section 3); keep it short. */
#ifndef PORT_UI_STRINGS_H
#define PORT_UI_STRINGS_H

typedef enum {
    S_OK, S_CHOOSE, S_HELD, S_EQUIPPED_SHORT, S_CATEGORY, S_WHO_CAN_EQUIP, S_STATS, S_GIL_AFTER, S_MOST,
    /* battle (the sub display's FORBIDDEN and the forecast's labels are art) */
    S_LV, S_HIT, S_CONFIRM, S_FORBIDDEN, S_SELECT, S_CURSOR, S_UNITS, S_TARGET,
    S_EXP, S_PREVIOUS, S_NEXT, /* party */
    S_ENTER, S_DELETE, S_DONE, S_PREVIOUS_SET, S_NEXT_SET, S_SLOT, S_CANCEL_SHORT,
    S_PLACES,
    S_PASS, S_ROUND, S_BID, /* auction (the DS draws these as art) */
    S_BONUS, S_LEVEL_UP, S_MVP, /* battle results */
    S_FACING, S_OBJECTIVE,
    S_MEMBERS, S_COMPLETED, S_PAGE, /* clan card and quest sheet */
    /* settings (port/ui/settings.c; the AppKit panel's words) */
    S_GAMEPLAY_OPTIONS, S_GROUP_PRESENTATION, S_GROUP_BATTLE, S_GROUP_PARTY, S_GROUP_QUESTS, S_GROUP_SHOPS,
    S_ON, S_OFF, S_TOGGLE, S_CLI_ON, S_CLI_OFF, S_SETTINGS_IDLE, S_SETTINGS_SAVED, S_SETTINGS_FAILED,
    S_COUNT,
} UiString;

const char *ui_string(UiString id);

/* Game messages the UI uses as labels (group * 1000 + index; found in the
 * English JD_message tables, docs/formats/text.md). */
enum {
    M_ATTACK = 9131, M_DEFENSE = 9132, M_MAGICK = 9133, M_RESISTANCE = 9134,
    M_MOVE = 9135, M_JUMP = 9136, M_EVASION = 9137, M_SPEED = 9138,
    M_ABILITIES = 8017, M_GIL = 18014, M_BUY = 24107, M_SELL = 24108, M_CANCEL = 9182,
};

#endif
