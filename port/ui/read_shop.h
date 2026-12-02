/* The shop's state for the one-screen view, read from game memory
 * (docs/native/views/shop.md). Reads only, plus getters the inventory
 * checked write-free. */
#ifndef PORT_UI_READ_SHOP_H
#define PORT_UI_READ_SHOP_H

#include "item_info.h"

enum { SHOP_ROWS_MAX = 256, SHOP_CATEGORIES = 8 };

typedef enum {
    SHOP_NONE,       /* not a state the view designs */
    SHOP_LIST,       /* Buy or Sell list */
    SHOP_QUANTITY,   /* the quantity editor over the list */
} ShopSub;

typedef struct {
    int item, price, equipped, held, dimmed, limited;
    int rank_marks;                    /* Sell Loot: 0-3 (extended record rank 3/4/5) */
} ShopRow;

typedef struct {
    ShopSub sub;
    int selling;                       /* LIST+4: 0 Buy, 1 Sell */
    int loot;                          /* Sell Loot (lobby choice 4): rows are loot, category a loot category */
    int loot_mode;                     /* SELL+0: 0 browse, 2 editor opening, 1 editing, 3 closing / selling */
    int category;                      /* LIST+0xa10 */
    int category_hidden[SHOP_CATEGORIES];
    int count, selected;               /* LIST+0xa08, +0xa09 */
    ShopRow rows[SHOP_ROWS_MAX];
    long gil;
    int quantity, quantity_max;        /* in the editor */
    int permissions;                   /* Item Info shows the permission page */
    ItemJob jobs[ITEM_JOBS_MAX];       /* filled while it does */
    int njobs;
    /* the ability preview (R): ItemMenu_RebuildAbilityPreview's buffer
     * (ItemMenuAbilityPreviewRuntime.c:374-407, shop.md "Ability preview") */
    int preview;
    ItemPreview preview_abilities;
    int modal;                         /* an error or notice window is open over the list */
    /* the selected item's sheet (ItemDataRecord, include/item_data.h) */
    int type, element, two_handed;
    int stat[8];                       /* move, jump, evasion, speed, attack, defense, magick, resistance */
    int abilities[3];
} ShopSnapshot;

/* 0 when the shop is not in a designed state. */
int shop_read(ShopSnapshot *s);
/* 2: a list window is open, 1: a message or framed window, 0: none. */
int shop_open_windows(void);

#endif
