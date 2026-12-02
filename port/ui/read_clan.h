/* The clan menu's state for the one-screen Clan hub view, read from game
 * memory (docs/native/views/clan-travel.md "Clan", "Clan menu list",
 * "Clan card"). RAM reads only. */
#ifndef PORT_UI_READ_CLAN_H
#define PORT_UI_READ_CLAN_H

enum { CLAN_CHOICES = 7 };

typedef struct {
    int flow_state;              /* CTRL+0x7c */
    int count;                   /* CTRL+0x84 */
    int enabled[CLAN_CHOICES];   /* per row */
    int code[CLAN_CHOICES];      /* row code: label 17071 + code */
    int cursor;                  /* the choice request's +0xfa */
    int card_shown;              /* the upper-screen clan card is drawn (CARD +0xc == 1, +0x10 == 0) */
    int calendar;
    long gil;
    int cp;
} ClanSnapshot;

/* The clan card (docs/native/views/clan-travel.md "Clan card",
 * MenuGraphicsSubScreenMenuRuntime.c:263-411), read from the save and the
 * game's cached counters. -1 for a count the game has not cached. */
enum { CLAN_NAME = 0x14, CLAN_TALENTS = 4 };
typedef struct {
    unsigned char name[CLAN_NAME];   /* encoded text (substitution 1), when name_length > 0 */
    int name_length;                 /* 0: the game shows message 9154 (no name yet) */
    int title;                       /* 7000 + save +0x2668, or 0 */
    int talent[CLAN_TALENTS];        /* save +0x2664, capped 99 */
    int cp;
    long gil;
    int members, dispatched;         /* roster units / the dispatched counter */
    int areas;                       /* areas held (-1 when table 32 is not loaded) */
    int accepted, completed;         /* accepted counter / save +0x3390 (capped 300) */
    int calendar;
} ClanCard;
void clan_card_read(ClanCard *card);

/* 0 when the clan menu is not at its choice list (scene 2 submode 6, the
 * grid content flow in state 3 or 4 with its choice host, and nothing but
 * the menu's roots up). */
int clan_read(ClanSnapshot *s);

/* The clan menu's sub-screens (docs/native/views/clan-travel.md "Clan rows
 * 2-6"): the privilege and law lists (an indexed message host) and the
 * owned-loot window (an ItemSelect window), while the flow runs their
 * selection host (CTRL+0x7c 6-8, the host at CTRL+0x98). */
typedef enum { CLAN_SUB_NONE, CLAN_SUB_PRIVILEGES, CLAN_SUB_LAWS, CLAN_SUB_LOOT } ClanSubKind;
enum { CLAN_SUB_ROWS = 72, CLAN_LOOT_TABS = 8 };
typedef struct {
    ClanSubKind kind;
    int row_code;                     /* MODEL+0: the clan menu row that opened it */
    int count, selected;              /* rows / the cursor (host +0x85 / +0x86; loot: the tab's) */
    int first;                        /* loot: the tab's first row in view */
    int id[CLAN_SUB_ROWS];            /* privilege / law index (host +0x88), or loot item id */
    int tab_count, tab;               /* loot: +0x374 / +0x376 */
    int tab_category[CLAN_LOOT_TABS]; /* loot: tab label 18100 + category */
} ClanSub;
int clan_sub_read(ClanSub *s);

/* Inventory_GetOwnedCount as a RAM read: the owned count (+3) of the save
 * inventory entry (+0x1c3c, 0x27b x {u16 id, s8 equipped, s8 owned}) holding
 * ITEM. Read, not called, so the view runs no game code (views read
 * only). */
int clan_owned_count(int item);

/* Auction_GetEffectiveAssignmentCode as RAM reads (its group from table
 * 32, the group's flags, else byte var 0xa9 + AREA); -1 while table 32 is
 * not loaded. */
int clan_area_holder(int area);

/* Clan Territory, scene 6 (docs/native/views/remaining.md section 5):
 * the mini map in mode 6, its area under the cursor and the owner shown. */
typedef struct {
    int sel;                 /* gAuctionSelectedAreaId: the last hovered enabled area (the info window's) */
    int hovered;             /* ST+0x24c, 0 none */
    int owner;               /* byte var 0xa9 + sel (0x20 = the player's clan) */
    int info_message;        /* ST+0x5d4: 54000 + owner */
    int cursor_x, cursor_y;  /* the cursor slot (ST+0x2c) +0x40 / +0x44, DS pixels */
} ClanTerritory;
int clan_territory_read(ClanTerritory *t);

/* The row label for row I (MenuWidget_HandleValueChoiceHostMessage.c:97-99). */
int clan_row_message(const ClanSnapshot *s, int i);

#endif
