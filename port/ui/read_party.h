/* The party menu's state for the one-screen view, read from game memory
 * (docs/native/views/party.md). Reads only, plus the getters party.md
 * section 6 checked write-free (Unit_CalculateDerivedProperty,
 * Unit_GetDataProperty, ItemData_GetRecord). */
#ifndef PORT_UI_READ_PARTY_H
#define PORT_UI_READ_PARTY_H

#include <stdint.h>

#include "item_info.h"

enum {
    PARTY_UNITS = 25,      /* CTX entries[25] */
    PARTY_SLOTS = 5,       /* unit +0x44 equipment u16[5] */
    PARTY_LIST_ROWS = 144, /* banked list rows per bank (0x90) */
    PARTY_BANKS = 8,
    PARTY_JOB_ROWS = 64,
    PARTY_NAME = 20,       /* name entry text, SaveMetadata +0x2c / +0x18 (0x14 bytes) */
};

typedef enum {
    PARTY_NONE,        /* not a state the view designs */
    PARTY_ROSTER,      /* TS 53: the lineup and the unit card */
    PARTY_COMMANDS,    /* TS 11: the unit menu (Obj list window CTX+0xcc) */
    PARTY_SLOTS_VIEW,  /* views 2 / 3 / 20: equipment slots */
    PARTY_CANDIDATES,  /* view 14: the candidate list for one slot */
    PARTY_JOBS,        /* view 6: the job list */
    PARTY_ABILITY_SLOTS, /* views 4 / 5: ability categories */
    PARTY_NOTICE,      /* TS 24-26: a message or confirmation (CTX +0xd0) over the roster or the unit menu */
    PARTY_PREVIEW,     /* view 13: a candidate's ability preview (R) */
} PartySub;

/* Order of the sheet's stats as Unit_CalculateEquipmentStats returns them
 * (out[0..7], main/Unit_CalculateEquipmentStats.c:31-38) and
 * gItemInfoComparisonStats holds them. */
enum { STAT_ATTACK, STAT_DEFENSE, STAT_MAGICK, STAT_RESISTANCE, STAT_MOVE, STAT_JUMP, STAT_EVASION, STAT_SPEED, STAT_COUNT };

typedef struct {
    uint32_t address;          /* Unit* */
    int number, job, race, level, exp;
    int hp, hp_max, mp, mp_max;
    int name_message;          /* property 9; -1 when NAME holds the text */
    unsigned char name[PARTY_NAME + 1];
    int name_length;
    int label_message;         /* unit +0x10, the job label */
    int help_message;          /* unit +0x12 (property 0xd): the unit menu's help line, the job's description */
    int face;                  /* face.pak entry, 0 none */
    int flags;                 /* property 8 */
    int dispatched;            /* property 8 bit 0x200 */
    int sets[2];               /* +0x0e / +0x0f ability groups */
    int r_ability, p_ability;  /* +0x4e / +0x50 */
    int equipment[PARTY_SLOTS];
} PartyUnit;

typedef struct {
    int item, dimmed, changed;
} PartySlotRow;

typedef struct {
    int item, equipped, owned, allowed;
} PartyCandidate;

typedef struct {
    int type, help, hidden, selectable, current, mastered, percent, bar;
    int delta[3];              /* Move, Jump, Evasion */
} PartyJobRow;

typedef struct {
    int id, category, disabled, fixed;
} PartyCategoryRow;

typedef struct {
    PartySub sub;
    int mode;                  /* ENTRY +0: entry mode */
    int task_state, view, flags;
    int count, selected;       /* CTX +0x608 / +0x609 */
    int cursor_on_unit;        /* roster: the map cursor is on the selected unit's tile */
    PartyUnit units[PARTY_UNITS];
    long gil;

    /* the selected unit's sheet */
    int stats_valid;
    int stats[STAT_COUNT];
    int comparison;            /* gItemInfoStatComparison: 0 none, 1 totals, 2 item bonuses, 3 deltas */
    int compare[STAT_COUNT];   /* gItemInfoComparisonStats */
    int detail_view;           /* gItemInfoDetailPanel +0 */
    int sheet_item;            /* gItemInfoState +4 */
    int item_bonus[STAT_COUNT];

    /* the open list (one of the editors) */
    int list_count, list_selected, list_first, list_rows_visible, list_columns;
    PartySlotRow slots[6];
    int slot_last_message;     /* row 5: Optimize / Original Equipment, 0 none */
    PartyCandidate candidates[PARTY_LIST_ROWS];
    int bank, bank_present[PARTY_BANKS], equip_slot;
    PartyJobRow jobs[PARTY_JOB_ROWS];
    PartyCategoryRow categories[5];

    /* Item Info's pages (item_info.h): the permission page (L), over the
     * candidates or the preview, and the preview's abilities */
    int permissions, info_item;
    ItemJob equippers[ITEM_JOBS_MAX];
    int nequippers;
    ItemPreview abilities;

    /* windows the game shows over the state */
    int help_window;           /* gHelpWindowObjectId, -1 none */
    int menu_window;           /* CTX +0xcc */
    int message_window;        /* CTX +0xd0 when TS 24, or the list window's +0x1f4 */
    int list_message;          /* a modal message: list window +0x21c bit 14 / 15, or the notice of TS 24-26 */
} PartySnapshot;

/* 0 when the party menu is not in a designed state (the view declines and
 * the fallback presents it). */
int party_read(PartySnapshot *s);

/* The getters party_read calls (the runtime links the game's; tests stub
 * them). */
uint32_t Unit_CalculateDerivedProperty(uint32_t unit, uint32_t equipment_override, int32_t kind);
uint32_t Unit_GetDataProperty(uint32_t unit, uint32_t property);
uint32_t ItemData_GetRecord(int item);

#endif
