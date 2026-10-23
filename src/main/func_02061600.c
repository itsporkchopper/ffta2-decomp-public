#include "types.h"

extern s32 func_020ca450(void);
extern s32 func_020ca3f8(u8 *x, u8 *y);
extern s32 func_020ca90c(s32 a, s32 x, s32 y);
extern void func_020a0708(s16 *x, s16 *y);
extern s32 func_020e0cc0(s32 a);

typedef struct W { u8 y, x; s16 cy, cx; } W;

static inline s32 inr(s16 cx, s16 cy, u8 x, u8 y)
{
    s32 l = cx - 0x10, t = cy - 8;
    if (x < l || x > l + 0x20) return 0;
    if (y < t || y > t + 0x10) return 0;
    return 1;
}

s32 func_02061600(s32 r)
{
    W w;

    if (func_020ca450() & 2) {
        if (func_020ca3f8(&w.x, &w.y) != 0) {
            if (func_020ca90c(0, w.x, w.y) == 0) {
                func_020a0708(&w.cx, &w.cy);
                if (inr(w.cx, w.cy, w.x, w.y) != 0) r = 1;
            } else {
                if (func_020e0cc0(3) == 3) r = 2;
            }
        }
    }
    return r;
}
