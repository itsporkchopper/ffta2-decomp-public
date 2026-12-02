/* The world and area maps' state for the one-screen Travel view, read from
 * game memory (docs/native/views/clan-travel.md "RAM anchors", "World
 * map", "Area map"). RAM reads only: no game function is called. */
#ifndef PORT_UI_READ_TRAVEL_H
#define PORT_UI_READ_TRAVEL_H

#include <stdint.h>

#include "read_battle.h"

enum {
    TRAVEL_AREAS = 21,        /* area ids 1..20; 0 is none */
    TRAVEL_JUMPS = 32,
    TRAVEL_NODES = 24,
    TRAVEL_TEXT = 120,        /* bytes kept per text line */
};

typedef enum {
    TRAVEL_NONE,              /* not a state the view designs */
    TRAVEL_WORLD,             /* world map: browse or travel */
    TRAVEL_AREA,              /* area view (zooming in or out, or shown) */
    TRAVEL_HIDDEN,            /* the map is built but shows nothing: WorldMap_Init
                               * before it shows its roots, and the fade out before
                               * WorldMap_Exit; only the status fields are read */
} TravelMode;

typedef struct { int x, y, w, h; } TravelRect;

/* One line of game text read from RAM up to its line end, or empty. */
typedef struct { int length; unsigned char bytes[TRAVEL_TEXT]; } TravelLine;

typedef struct {
    int x, y;                 /* area picture pixels (WorldMapNodeEntry +4, +8) */
    int node;                 /* global node id (+0x18) */
} TravelNode;

/* The quest result popup over the map (docs/native/views/remaining.md
 * section 3: gUiWindowEntryResultSequenceObject +0xac, UiObj 0xe8). */
enum { TRAVEL_RESULT_ITEMS = 4 };
typedef struct {
    int shown;                /* the popup is up and filled (SEQ+0xac, state 3-5) */
    int state;                /* popup +0x7c: 3 jingle, 4 input, 5 closing */
    int quest;                /* +0x84 */
    int gil, ap, cp;          /* +0x9c, +0x9e (shown x10, capped 999), +0xa0 */
    int item_count;
    int item[TRAVEL_RESULT_ITEMS], quantity[TRAVEL_RESULT_ITEMS];   /* +0xa2 + 4i */
    int talent_delta[4];      /* +0xb2 s16[4], the card's talent order */
    int mastered;             /* +0xd8 bit 0: message 45049 */
} TravelResult;

typedef struct {
    TravelMode mode;
    int opacity;              /* MAP+0x8378: 0..31, the area view's fade */
    int scroll_x, scroll_y;   /* MAP+0xec/+0xf0, map pixels */
    int cursor_area;          /* MAP+0x100 (0 = none) */
    int current_area;         /* byte var 0x16 */
    int current_node;         /* byte var 0x15 (global) */
    int ship;                 /* airship line travel (gEventScriptState+0x39) */
    int loading;              /* byte var 0x14 set: the party is in (or entering) an area */
    int cursor_x, cursor_y, cursor_drawn;   /* cursor effect slot: map or area-picture pixels */
    int marker_x, marker_y, marker_drawn;   /* party marker slot */
    int area_enabled[TRAVEL_AREAS];         /* flag 0x50 + area */
    TravelRect area_rect[TRAVEL_AREAS];     /* MAP+0x83a0 */
    int jump_count, jump_index;
    int jump[TRAVEL_JUMPS];   /* MAP+0x8474: the L/R shortcut list, [0] = current area */
    int button_visible;       /* menuButton +0x78 bit 2 */
    /* area view */
    int node_count;
    TravelNode nodes[TRAVEL_NODES];
    int info_node;            /* global id of the node the info panel shows, -1 none */
    int cursor_node;          /* global id of the node under the cursor, -1 none */
    int hidden_revealed[TRAVEL_NODES]; /* per local node: its kakusi picture is drawn in */
    int first_node;           /* the area's first global node id */
    int weather;              /* MAP+0x8398: 0-3 (World_gra layouts 0xc-0xf), -1 none */
    int story;                /* saved event state */
    /* the panels' text, as the game set it (UiText elements) */
    int area_panel_shown;
    TravelLine area_text[3];
    int node_panel_shown;
    TravelLine node_text[4];
    /* status */
    int calendar;             /* 1..240 */
    long gil;
    int cp;
    /* the quest result sequence (gUiWindowEntryResultSequenceObject) */
    int result_sequence;
    TravelResult result;
    /* its dispatch EXP cards (SEQ+0xb0, state 10: EnterEntryResultFlowState.c:140-146) */
    BattleResults exp;
} TravelSnapshot;

/* 0 when the maps are not in a designed state (overlay 3 not loaded, the
 * map not built, a root UiObj the view does not draw is up). */
int travel_read(TravelSnapshot *s);

/* The world map's area element id for area A (gWorldMapAreaElementIds,
 * ov003 0x0213ee44: s8[21]), or -1. */
int travel_area_element(int area);

#endif
