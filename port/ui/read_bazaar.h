/* The bazaar (shop lobby choice 3, ov008) for the one-screen Commerce view,
 * read from game memory (docs/native/views/remaining.md section 1). RAM
 * reads only: no game function is called. */
#ifndef PORT_UI_READ_BAZAAR_H
#define PORT_UI_READ_BAZAAR_H

enum {
    BAZAAR_GROUPS_MAX = 106,   /* R+0x334 groups */
    BAZAAR_GRADES = 5,         /* indicator groups (grades) per recipe group */
    BAZAAR_SLOTS = 3,
    BAZAAR_CATEGORIES = 8,     /* item selector category lists */
    BAZAAR_LOOT_MAX = 0xcc,
};

typedef enum {
    BAZAAR_NONE,
    BAZAAR_LIST,       /* recipe-group list (R+0 == 0), or between list and picker */
    BAZAAR_PICK,       /* ingredient picker: the item selector is up */
    BAZAAR_RECEIPT,    /* after a trade: the item-available notice and Item Info */
} BazaarSub;

typedef struct {
    int group;                     /* group id (name 24000 + id, help 53000 + id) */
    int dimmed;                    /* the group traded last (R+0x18bc) */
    int grade[BAZAAR_GRADES];      /* indicator state 0-4 per grade (Shop_DrawRecipeGroupRow) */
} BazaarGroup;

typedef struct {
    int item, owned, rank_marks;
    int dimmed;                    /* row flags bit 0 */
    int chosen;                    /* row flags bit 1 */
} BazaarLoot;

typedef struct {
    BazaarSub sub;
    /* the group list */
    int count, selected;           /* R+0x1714, R+0x1715 */
    BazaarGroup groups[BAZAAR_GROUPS_MAX];
    int may_leave;                 /* R+0x18b2 */
    /* the preview (gShopRecipePreviewSelection) */
    int slot_count, slot;          /* P+0x11, P+0x12 (-1 none) */
    int slot_label[BAZAAR_SLOTS];  /* P+0x34 message ids (0 none) */
    int chosen[BAZAAR_SLOTS];      /* P+0 loot per slot (0 none) */
    int slot_mask[BAZAAR_SLOTS];   /* P+0xd: bit g-1 = a grade-g recipe uses that loot */
    int matched_item;              /* P+8 */
    int matched_grade;             /* P+0x13 (1-5, 0 none) */
    int result_message;            /* P+0x40: no match: group name; ????; the item's name */
    /* the item selector (picker) */
    int input_off;                 /* selector +0x80 bit 5: a prompt has the keys */
    int category_count, category;  /* +0x374, +0x376 */
    int category_code[BAZAAR_CATEGORIES];
    int loot_count, loot_selected; /* the current category's list */
    BazaarLoot loot[BAZAAR_LOOT_MAX];
    /* the receipt */
    int receipt_item;              /* gItemInfoState +4 */
    int receipt_page;              /* gItemInfoState +0x28: 0 item, 1 job grid */
} BazaarSnapshot;

/* 0 unless the bazaar block is live and only its own UI roots are up. */
int bazaar_read(BazaarSnapshot *s);

#endif
