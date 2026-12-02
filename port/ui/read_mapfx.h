/* The world and area map's effect sprites (the map cursor, the party
 * marker, place and node markers) read from game memory for the travel
 * view (docs/native/views/clan-travel.md "Map markers"). RAM reads only;
 * efx_art.h has their art. */
#ifndef PORT_UI_READ_MAPFX_H
#define PORT_UI_READ_MAPFX_H

enum { MAPFX_MAX = 64 };

typedef enum { MAPFX_CURSOR, MAPFX_MARKER, MAPFX_PLACE, MAPFX_NODE, MAPFX_NODE_STATE } MapFxKind;

typedef struct {
    MapFxKind kind;
    int x, y;            /* the slot's position (+4 / +8): map pixels on the world
                          * map, area-picture pixels in the area view */
    int dx, dy;          /* the element's local draw position (+0x238): effect
                          * units in fx12 (4096 = one unit = 100 pixels), y up */
    int sprite;          /* element resource +0x130 */
    int sequence;        /* element resource +0x131, 0 none */
    int playback[4];     /* the sequence playback state (element +0x259: entry,
                          * progress, last frame entry, end mode) */
    int frame;           /* without a sequence: the frame index
                          * (EfxElement_DrawSpriteResource.c:79-87) */
    int loop;            /* resource flags bit 3: the frame index wraps, else
                          * it stops at the last frame */
    int mirror;          /* the slot's horizontal multiplier (+0x54) is -1 */
} MapSprite;

/* The sprite elements of the map's effect slots that play and draw
 * (slot +0x50): the cursor and marker slots (MAP+0x1bc, +0x1c0), and on
 * the world map (AREA == 0) the listed place slots (MAP+0x254, count
 * +0x2d4), in the area view the area and node-state slots (MAP+0x1c4,
 * +0x204, 16 each). Returns the count (at most MAX). */
int mapfx_read(int area, MapSprite *out, int max);

#endif
