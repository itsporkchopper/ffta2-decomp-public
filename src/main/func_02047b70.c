#include "types.h"
extern s32 func_0209235c(s16 a, s16 b);
extern s32 func_02011d18(s32 a);
extern u32 func_0201eb88(s32 a);

#pragma opt_propagation off
void func_02047b70(s32 kind, s32 dir, s32 x, s32 y, s8 *dx, s8 *dy)
{
    s32 a, b, c, d1, d2;
    switch (kind) {
    case 0:
    case 3:
        switch (dir) {
        case 1:
            *dx = 1;
            *dy = 0;
            return;
        case 2:
            *dx = -1;
            *dy = 0;
            return;
        default:
            *dx = 1;
            *dy = 0;
            break;
        }
        break;
    case 1:
    case 2:
        switch (dir) {
        case 0:
            *dx = 0;
            *dy = -1;
            return;
        case 3:
            *dx = 0;
            *dy = 1;
            return;
        default:
            *dx = 0;
            *dy = 1;
            break;
        }
        break;
    default:
        break;
    }
    a = func_0209235c(x * 32 + 16, y * 32 + 16);
    b = func_0209235c((x + *dx) * 32 + 16, (y + *dy) * 32 + 16);
    if (b <= 0) {
        { s32 m1 = -1; s32 t = *dx; *dx = t * m1; t = *dy; *dy = t * m1; }
        return;
    }
    d1 = b - a;
    c = func_0209235c((x - *dx) * 32 + 16, (y - *dy) * 32 + 16);
    if (c <= 0) {
        return;
    }
    d2 = c - a;
    if ((d1 < 0 && d2 < 0) || (d1 > 0 && d2 > 0) || d1 == d2) {
        s32 p = func_02011d18(d1);
        s32 q = func_02011d18(d2);
        if (p < q) {
            return;
        }
        if (p > q) {
            { s32 m1 = -1; s32 t = *dx; *dx = t * m1; t = *dy; *dy = t * m1; }
            return;
        }
        if (func_0201eb88(0) % 100 < 50) {
            { s32 m1 = -1; s32 t = *dx; *dx = t * m1; t = *dy; *dy = t * m1; }
        }
    } else {
        if (d1 > d2) {
            return;
        }
        { s32 m1 = -1; s32 t = *dx; *dx = t * m1; t = *dy; *dy = t * m1; }
    }
}
