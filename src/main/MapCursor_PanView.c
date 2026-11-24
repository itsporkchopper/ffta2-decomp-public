#include "types.h"
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern void Map_SetViewPosition(s32 x, s32 y);
void MapCursor_PanView(u8 *self, u32 keys) {
    s16 x, y;
    s16 nx, ny;
    Map_GetViewPosition(&x, &y);
    nx = x;
    ny = y;
    if (keys & 0x20) {
        nx = x - self[2];
        if (*(s16 *)(self + 0xa) > nx) nx = *(s16 *)(self + 0xa);
    } else if (keys & 0x10) {
        nx = x + self[2];
        if (*(s16 *)(self + 0xe) < nx) nx = *(s16 *)(self + 0xe);
    }
    if (keys & 0x40) {
        ny -= self[2];
        if (*(s16 *)(self + 0xc) > ny) ny = *(s16 *)(self + 0xc);
    } else if (keys & 0x80) {
        ny += self[2];
        if (*(s16 *)(self + 0x10) < ny) ny = *(s16 *)(self + 0x10);
    }
    if (x == nx && y == ny) return;
    Map_SetViewPosition(nx, ny);
}
