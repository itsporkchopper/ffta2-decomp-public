#include "types.h"
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern void func_0208a5f0(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void Map_SetViewPosition(s32 x, s32 y);
void func_0209fe7c(u8 *self) {
    s16 x, y, a, b, c;
    s32 cx, cy, dx, dy, sx, sy;
    u32 tx = self[6];
    u32 ty = self[8];
    Map_GetViewPosition(&x, &y);
    func_0208a5f0(&a, &b, &c, tx, ty);
    cx = x;
    cy = y;
    if (a < x + 0x30) {
        cx = (s16)(a - 0x30);
    } else if (a > x + 0xd0) {
        cx = (s16)(a - 0xd0);
    }
    if (b < y + 0x38) {
        cy = (s16)(b - 0x38);
    } else if (b > y + 0x88) {
        cy = (s16)(b - 0x88);
    }
    dy = cy - y;
    dx = cx - x;
    if (dx != 0 || dy != 0) {
        sx = dx / 8;
        sy = dy / 8;
        if (dx != 0 && sx == 0) sx = dx / (dx >= 0 ? dx : -dx);
        if (dy != 0 && sy == 0) sy = dy / (dy >= 0 ? dy : -dy);
        cx = (s16)(x + sx);
        cy = (s16)(y + sy);
    }
    if (cx == x && cy == y) return;
    Map_SetViewPosition(cx, cy);
}
