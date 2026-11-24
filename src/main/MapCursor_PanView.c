#include "types.h"
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern void Map_SetViewPosition(s32 x, s32 y);
void MapCursor_PanView(u8 *cursor, u32 keys) {
    s16 viewX, viewY;
    s16 nextViewX, nextViewY;
    Map_GetViewPosition(&viewX, &viewY);
    nextViewX = viewX;
    nextViewY = viewY;
    if (keys & 0x20) {
        nextViewX = viewX - cursor[2];
        if (*(s16 *)(cursor + 0xa) > nextViewX) nextViewX = *(s16 *)(cursor + 0xa);
    } else if (keys & 0x10) {
        nextViewX = viewX + cursor[2];
        if (*(s16 *)(cursor + 0xe) < nextViewX) nextViewX = *(s16 *)(cursor + 0xe);
    }
    if (keys & 0x40) {
        nextViewY -= cursor[2];
        if (*(s16 *)(cursor + 0xc) > nextViewY) nextViewY = *(s16 *)(cursor + 0xc);
    } else if (keys & 0x80) {
        nextViewY += cursor[2];
        if (*(s16 *)(cursor + 0x10) < nextViewY) nextViewY = *(s16 *)(cursor + 0x10);
    }
    if (viewX == nextViewX && viewY == nextViewY) return;
    Map_SetViewPosition(nextViewX, nextViewY);
}
