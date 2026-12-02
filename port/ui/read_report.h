/* The clan menu's Quest Report grid (clan menu row 1) for the one-screen
 * clan view, read from game memory (docs/native/views/clan-travel.md
 * "Quest-result grid"; include/menu_widget_grid.h). RAM reads only. */
#ifndef PORT_UI_READ_REPORT_H
#define PORT_UI_READ_REPORT_H

enum { REPORT_COLS = 20, REPORT_CELLS = 400, REPORT_REWARDS = 3, REPORT_EMPTY = 0xffff };

typedef struct {
    int state;                    /* CTRL+0x7c: 12-17 (CLF:347-362) */
    int ready;                    /* GRID+0x80 bit 0 */
    int quest[REPORT_CELLS];      /* cell quest id, REPORT_EMPTY none (index = col + row * 20) */
    int mask[REPORT_CELLS];       /* neighbour bits 0-7 (connectors) */
    int flags[REPORT_CELLS];      /* bits 0-3 display code, 5 flag 0x2e0 + id, 6 repeatable */
    int selected;                 /* GRID+0x704 */
    int scroll_x, scroll_y;       /* GRID+0x706 / +0x708 */
    int help_open;                /* GRID+0x728: the Help window */
    int rank;                     /* the selected quest's rank (table 11 +2), 0 none */
    int strip_quest;              /* the item list's quest (ITEM+0x84), REPORT_EMPTY none */
    int reward_count;             /* ITEM+0x86 */
    int reward_message[REPORT_REWARDS], reward_item[REPORT_REWARDS];
} ReportSnapshot;

/* 0 unless the clan menu shows its Quest Report grid (scene 2 submode 6,
 * the flow's model on row 1 / kind 3, CTRL+0x7c 12-17, the grid (kind 10)
 * at CTRL+0xa0 and only its roots up). */
int report_read(ReportSnapshot *s);

/* Display code (cell flags bits 0-3) to the variant 1-5
 * (MenuWidgetItemAndGridVariantData.c:29), 0 for empty (11) or unknown. */
int report_variant(int code);

#endif
