/* The pub's quest lists for the one-screen Clan hub view, read from game
 * memory (docs/native/views/clan-travel.md "Pub list", "Quest lists").
 * RAM reads only. */
#ifndef PORT_UI_READ_PUB_H
#define PORT_UI_READ_PUB_H

enum { PUB_TABS = 3, PUB_ROWS = 64 };

typedef struct {
    int quest;                /* quest (entry) id, or the rumor / notice id */
    int message;              /* the row's name: 6000 + quest, 8000 + rumor, 10000 + notice */
    int rank, days;           /* days 0: the game draws a dash (quests only) */
    int is_new;               /* flag 0x2e0 + quest */
    int unread;               /* notices: flag 0x204 + id clear (element 0x17 shown) */
    int image_rect, image_palette;   /* notices: element 0x16's style, -1 none */
} PubRow;

typedef struct {
    int choice;               /* DATA+0: the pub choice 0-4 (label 17001 + choice);
                               * the clan menu: its row code (label 17071 + code) */
    int clan;                 /* read from the clan menu's flow, not the pub's */
    int preset;               /* the list host's preset (+0x84) */
    int sort_view;            /* the preset's sort view under host +0x85: 1..6, 0 none */
    int tab_count, tab;       /* workspace record count / selected record */
    int tab_type[PUB_TABS];   /* record content selector (tab label by type) */
    int count, first, selected;   /* the selected tab's rows */
    PubRow rows[PUB_ROWS];
    int calendar;
    long gil;
    int cp;
} PubSnapshot;

/* 0 when the pub is not showing a list the view designs (scene 2
 * submode 4, the timed entry flow in state 9 or 10 with its list host, or
 * 19-20 with a line over the list; nothing but the list's roots up). */
int pub_read(PubSnapshot *s);
/* The same for the clan menu's lists (scene 2 submode 6, its flow in
 * states 6-8 with a list selection host at CTRL+0x98: the Quest List and
 * Clan Primer rows, presets 2 and 5). */
int clan_list_read(PubSnapshot *s);

/* The pub's other states (docs/native/views/clan-travel.md "Pub
 * greeting / choice", "Detail pages", "Fee / deficit outcome"), told
 * apart by the timed entry flow's state (WIN+0x7c) and the roots up. */
typedef enum {
    PUB_NONE,       /* not a pub state the view designs */
    PUB_TALK,       /* the room with the pub's text windows: an event before
                     * the flow, the greeting and pub menu, the fee and
                     * outcome lines, leaving (flow states 1-8, 14-25) */
    PUB_LIST,       /* the quest list (state 9, and 10 while it closes) */
    PUB_SHEET,      /* a quest's detail pages and the accept question
                     * (states 11-13, the composite menu up) */
    PUB_HOLD,       /* nothing of the pub's to draw yet: the composite being
                     * built (state 11 before its roots register) */
} PubMode;

enum { PUB_SEGMENTS = 64, PUB_TEXTS = 40, PUB_TEXT = 120 };

typedef struct {
    int id, x, y;             /* element id and DS position (pub_clan layout 2) */
    int length;
    unsigned char bytes[PUB_TEXT];   /* encoded, up to the first line end */
} PubText;

typedef struct {
    int row;                  /* the clan menu's row the sheet opened from (its
                               * model +0: 0 Quest List, 1 Quest Report, 3 Clan
                               * Primer), -1 in the pub */
    int kind;                 /* composite +0x84: the content selector (record type:
                               * 0 rumor, 7 notice, else a quest list's) */
    int title;                /* rumors and notices: 8000 / 10000 + id */
    int cp;                   /* the fee is clan points (record type 4, a trial) */
    int scroll, visible;      /* page 0's string list: first row shown (UiList
                               * +0xa6) and rows the DS shows (+0x3f4) */
    int quest, rank, days, is_new;
    int page, page_count;     /* composite +0x88 / +0x89 */
    int segment_count;        /* page 0: the briefing's rows (ContentLists +0x1d6) */
    PubText segments[PUB_SEGMENTS];
    int text_count;           /* the other pages: visible text elements of the content lists */
    PubText texts[PUB_TEXTS];
    int talents[4];           /* quest record +0x1c: talent thresholds */
    int reward_count;         /* page 3: the reward rows (content lists +0x308, +0x2f4) */
    int reward_message[5], reward_kind[5], reward_value[5];   /* kind 0 the gil row, 1 an item */
    int reward_gil;           /* quest record +0x4c */
    int preview_count;        /* page 4: dispatch previews (content lists +0x309, +0x314 x 0x20) */
    int preview_area[4];      /* 4000 + messageOffset: the destination */
    int preview_slots[4], preview_units[4];   /* indicatorCount, unitCount */
    int dispatch;             /* record type 2 with +0x2a set: dispatchable */
} PubSheet;

PubMode pub_mode(void);

/* MenuWidget_GetEntryRequiredAmount as RAM reads (the quest's fee, x100 or
 * x10 for trials, capped 9999; with APPLY the clan title's discount from
 * table 12 and half while the current area is the player's). Read, not
 * called, so the view runs no game code (views read only). */
unsigned int pub_fee(int quest, int apply);
/* 0 unless pub_mode() is PUB_SHEET. */
int pub_sheet_read(PubSheet *s);
/* The clan menu's detail pages (its flow in states 9-10 or 18-19, the
 * composite at CTRL+0x9c), or 0. */
int clan_sheet_read(PubSheet *s);
/* The clan menu between its designed states: entering or leaving (no
 * flow), or a list or sheet being made or closed (only their roots up). */
int clan_hold(void);
/* The pub choice (DATA+0, label 17001 + choice), or -1. */
int pub_choice(void);

/* The list header art per content selector (pub_clan layout 0 elements
 * 0x0b-0x0e: gMenuWidgetListImagePresets, ov007/MenuWidgetVisibilityPresets.c:39-50):
 * the fee column's rect (12 FEE, 0x46 CP) or -1 when hidden, and whether
 * RANK and DAYS show. */
int pub_fee_header_rect(int type);
int pub_has_columns(int type);

/* The tab label for content selector TYPE (ov007/MenuWidgetDisplayRecordData.c:67). */
int pub_tab_message(int type);
/* The sort view's name (ov007/MenuWidget_UpdateIndexedTextPanel.c:18-27). */
int pub_sort_message(int view);

#endif
