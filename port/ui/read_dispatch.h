/* The dispatch party (gClanPubWindow, ov007) for the one-screen pub and
 * clan views, read from game memory (docs/native/views/clan-travel.md
 * "Dispatch party"). RAM reads only. */
#ifndef PORT_UI_READ_DISPATCH_H
#define PORT_UI_READ_DISPATCH_H

#include <stdint.h>

enum { DISPATCH_ENTRIES = 4, DISPATCH_SLOTS = 6 };

typedef struct {
    int id;                  /* the quest (entry prefix +0) */
    int area_message;        /* 4000 + prefix +2: the destination */
    int size;                /* prefix +3: the party size the row's indicators show */
    int units;               /* prefix +4: slots filled */
    int lead_code;           /* prefix +5: the lead's evaluation code (0-2), which
                              * picks the lead's preview animation */
    uint32_t slot_unit[DISPATCH_SLOTS];  /* prefix +8: Unit*, slot 0 the lead */
    int slot_code[DISPATCH_SLOTS];       /* slot evaluations +0xb */
    int result;              /* entry +0x78 resultCode */
} DispatchEntry;

typedef struct {
    int state;               /* W+0x7c (ClanPubWindow.c states 1-15) */
    unsigned int flags;      /* W+0xa8 */
    int quest;               /* W+0x80 */
    int count;               /* W+0x82 destinations */
    DispatchEntry entries[DISPATCH_ENTRIES];
    int lists;               /* the destination list (content lists W+0x2c8) is up */
    int cursor;              /* its list's selected row */
    int dispatch_row;        /* the Dispatch row (attached text row) exists */
    int dispatch_focus;      /* ... and has the focus (lists +0x2ec bit 2) */
    int header;              /* the entry header (states 3, 10, 11) */
    int header_index;        /* its destination (W+0x83) */
} DispatchSnapshot;

/* 0 unless the dispatch party window is up (scene 2 submode 4 or 6,
 * gClanPubWindow set and its ClanPub_HandleMessage root registered). */
int dispatch_read(DispatchSnapshot *s);

#endif
