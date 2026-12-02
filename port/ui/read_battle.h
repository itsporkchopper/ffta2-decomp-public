/* The battle's state for the one-screen view, read from game memory
 * (docs/native/views/battle.md, remaining.md section 3). Plain reads, plus the getters the
 * inventory checked write-free (Unit_GetDataProperty, Unit_GetProperty,
 * Unit_TestFlagSafe), reached through battle_unit_data so tests can stand
 * in for them. */
#ifndef PORT_UI_READ_BATTLE_H
#define PORT_UI_READ_BATTLE_H

#include <stdint.h>

#include "textwin.h"

enum { BATTLE_ORDER_MAX = 8, BATTLE_MENU_MAX = 32, BATTLE_TEXT_MAX = 64, BATTLE_ROSTER_MAX = 24, BATTLE_PANEL_MAX = 6 };

typedef enum {
    BATTLE_NONE,     /* not a state the view designs */
    BATTLE_MENU,     /* a command list takes input (root, Action, abilities, ...) */
    BATTLE_TILE,     /* choosing a tile to move to or to aim an ability at */
    BATTLE_CONFIRM,  /* the forecast window over a chosen target */
    BATTLE_WATCH,    /* nothing to choose: AI turns, actions playing out, menus
                        not yet open; the game's face windows and forecast only */
    BATTLE_FREE,     /* the map cursor is the player's outside tile selection
                        (looking around after acting): the unit under it */
    BATTLE_RESULTS,  /* the EXP cards or the loot list after a battle */
    BATTLE_FACING,   /* choosing the actor's facing (after acting, or a
                        direction ability): d-pad, A, B, a tap */
    BATTLE_DEPLOY,   /* the party pick before a battle: the sub display's
                        deployment strip (roster, placed marks, the selected
                        unit) and the map cursor on the placement tiles */
} BattleSub;

/* A UiObj sequence over the battle (gUiWindows slots; battle.md section 1). */
typedef enum {
    BATTLE_SEQ_NONE, BATTLE_SEQ_QUEST_TITLE, BATTLE_SEQ_START_BANNER, BATTLE_SEQ_LAW, BATTLE_SEQ_PRIVILEGE,
    BATTLE_SEQ_CLEAR, BATTLE_SEQ_GAME_OVER, BATTLE_SEQ_UNIT_SUMMARY,
    BATTLE_SEQ_TIMED_START,  /* the timed battle-start banner after the intro (gUiWindows[13]) */
} BattleSequence;

typedef struct {
    uint32_t address;        /* Unit*, 0 = none */
    int name_message;        /* unit +0x0c without bit 15 (property 9) */
    int name_length;         /* the entered name's encoded bytes, for name_message 1 / 0x32e8 */
    unsigned char name[24];
    int job_message;         /* unit +0x10 label (property 0xc), 0 = none */
    int level, hp, hp_max, mp, mp_max;
    int enemy;               /* flags bit 0 */
    int guest;               /* flags bit 2 */
    int face;                /* face.pak entry, 0 = none */
    int atl;                 /* atl.pak entry for the unit image, -1 = none */
    int ko;                  /* status bit 1 */
} BattleUnit;

typedef struct {
    int row;                 /* list row (list window index) */
    int item;                /* rowItemIds value (1-4 root, 5-9 Action, 10+ ability row + 10) */
    int ability;             /* ability id for ability rows, else -1 */
    int cost;                /* MP cost or item count shown, -1 = none */
    int disabled;
    int help;                /* the row's help message (what Y shows), 0 = none */
} BattleMenuRow;

/* One EXP card (remaining.md section 3, UiObj 0x9c). */
typedef struct {
    BattleUnit unit;         /* the unit, live: its level is the new one once applied */
    int gain;                /* card +0x87 */
    int bonus;               /* card +0x88 */
    int bonus_shown;         /* card +0x98 bit 1 clear */
    int mvp;                 /* card +0x98 bit 0 */
    int levels;              /* levels gained (card +0x98 bit 2), from the EXP the gain left */
} BattleResultCard;

enum { BATTLE_CARDS_MAX = 6, BATTLE_LOOT_MAX = 3 };

typedef struct {
    int shown;               /* the EXP panel or the loot list is up */
    int live;                /* A/B (or a tap) closes it now */
    int card_count;
    BattleResultCard cards[BATTLE_CARDS_MAX];
    int loot_count;          /* 0 while the EXP cards are up */
    int loot[BATTLE_LOOT_MAX];   /* item ids (names 11000 + id) */
    int loot_rows;           /* rows revealed so far */
} BattleResults;

/* The EXP panel at PANEL (UiObj 0xb4: the battle growth flow's +0x88, or
 * the map's result sequence +0xb0 after a dispatch) into R; 0 unless its
 * cards are built. */
int battle_exp_panel_read(uint32_t panel, BattleResults *r);
/* view_battle.c's results sheet (the EXP cards two by three, or the loot),
 * centred on the canvas over a dim; *SHEET gets its rectangle. */
void battle_draw_results(Canvas *c, const BattleResults *r, UiRect *sheet);

typedef struct {
    BattleSub sub;
    int player;              /* the actor takes the player's commands (not AI, not a guest) */
    int actor_valid;         /* the actor card is shown (always but in WATCH, where it
                                follows the game's unit face windows) */
    BattleUnit actor;        /* the unit taking its turn (CTX +0xc918), or in WATCH the
                                first shown face window's unit */
    int target_valid;
    BattleUnit target;       /* confirm: the targeted unit; tile: the unit under the
                                cursor; watch: the second shown face window's unit */
    int order_count;
    BattleUnit order[BATTLE_ORDER_MAX];   /* turn order, CTX +0xc380, from the current turn */
    /* objective (the sub display's message line), law, privilege */
    int objective_length;
    unsigned char objective[BATTLE_TEXT_MAX];
    int law;                 /* law index (byte var 0x172), -1 = none shown */
    int law_broken;          /* CTRLW bit 8 */
    int privilege;           /* privilege index, -1 = none shown */
    /* the cursor's tile height in tenths, -1 = not shown */
    int height_tenths;
    /* command list (BATTLE_MENU) */
    int list_type;           /* HOST +0x7e0 bits 8-14 */
    int title_message;       /* the list's title, 0 = none */
    int help_message;        /* the selected row's help text, 0 = none */
    int can_cancel;          /* B backs out (not the root without +0x5ac bit 2) */
    int config_enabled;      /* root: X opens Config (+0x5ac bit 0) */
    int row_count;
    BattleMenuRow rows[BATTLE_MENU_MAX];
    TextWindow list;         /* the list window: row text, cursor, scroll */
    int menu_live;           /* the list takes input (HOST +0x7e0 bit 15, window current);
                                0 while it opens or closes */
    /* the text request window: the ability name banner, -1 kind = none */
    TextWindow banner;
    /* tile selection: the ability aimed (0 = Move) */
    int tile_ability;
    /* forecast (BATTLE_CONFIRM; in WATCH when an AI's forecast is shown) */
    int forecast_shown;
    int hit;                 /* 0-100, -1 = "--" */
    int value;               /* damage (or healing, < 0); 10000 / 10001 = no number */
    int targets_cycle;       /* L/R cycles targets (not established: always 1) */
    int can_back;            /* B returns to tile selection (not a Mix pick) */
    /* every other open Obj window (dialogue, notices, the help window,
     * prompts, the law description): drawn with textwin */
    int window_count;
    TextWindow windows[TEXTWIN_MAX];
    /* a visible UiObj root this view does not redraw (the quest title,
     * game-over art, the unit summary, ...): the game's own UI layer stays
     * in the picture (ViewFrame.keep_ui) */
    int game_layer;
    uint32_t game_layer_handler;   /* the first such root's handler (traces) */
    int help_open;           /* the help window (Y) is one of them */
    int scene_task;          /* the party or config menu runs over the battle */
    BattleSequence sequence;
    int sequence_shown;      /* the sequence's own UiObj root is visible (its art is up) */
    int sequence_waits;      /* the sequence waits for A, B or a tap (command 6) */
    int sequence_law;        /* BATTLE_SEQ_LAW: the law index (window +0xb8) */
    /* BATTLE_SEQ_START_BANNER: the objective it shows (message 0xfffe, the
     * scene's selected ev_msg record), read whether or not the sub
     * display's message line exists yet */
    int banner_objective_length;
    unsigned char banner_objective[BATTLE_TEXT_MAX];
    int clear_variant;       /* BATTLE_SEQ_CLEAR: 0 victory, 1 defeat (window +0xb4) */
    int pair_shown;          /* the script's two-number window (a count against a total) */
    int pair_first, pair_second;
    int gil_shown;           /* the gil window (a gil-cost list) is up */
    long gil;
    int facing_cancel;       /* BATTLE_FACING: B goes back (the Cancel panel not dimmed) */
    /* BATTLE_DEPLOY: the strip's roster (collected units), which are
     * placed (marked), the selected one (-1 none), and the button panels
     * shown (message ids; live = touchable and not dimmed) */
    int roster_count;
    BattleUnit roster[BATTLE_ROSTER_MAX];
    int roster_placed[BATTLE_ROSTER_MAX];
    int roster_selected;
    int roster_idle;         /* the strip is not scrolling (strip state 1): a press moves it */
    int panel_count;
    int panel_message[BATTLE_PANEL_MAX];
    int panel_live[BATTLE_PANEL_MAX];
    /* BATTLE_FREE: the map cursor's tile */
    int cursor_x, cursor_y;
    BattleResults results;
} BattleSnapshot;

/* 1 in a battle (a battle context, or its results after it); 0 otherwise. */
int battle_read(BattleSnapshot *s);

/* A unit's card fields (name, job label, level, HP, face, picture) as
 * the battle cards read them; 0 for no unit or a compact record. */
int battle_read_unit(uint32_t unit, BattleUnit *u);
/* The dispatch party's formation (scene 2, the sub display's unit strip in
 * mode 2, docs/native/views/clan-travel.md "Dispatch party"): the strip's
 * roster, placed marks, selected unit and the script's button panels, as
 * BATTLE_DEPLOY reads them for mode 1. 0 when the strip is not up in that
 * mode. Only the roster_* and panel_* fields are set. */
int battle_read_dispatch_strip(BattleSnapshot *s);

/* Unit_GetDataProperty (write-free per battle.md section 2); the runtime
 * calls the game's, tests supply their own. */
uint32_t battle_unit_data(uint32_t unit, int property);

#endif
