#include "types.h"

typedef struct O {
    u32 id;
    s16 h4;
    u8 b6, b7, b8, b9, ba;
} O;

extern s32 func_02060b98(u32 id);
extern s32 func_020635d0(u32 id, s32 b);
extern s32 func_020b4e18(u32 id, s32 b);
extern s32 func_020d0c50(s32 a);

static inline s32 chk(u32 id, s32 m)
{
    return (func_020b4e18(id, 8) & m) != 0;
}

s32 func_02060f18(O *o)
{
    s32 r4, r5;
    u32 id;
    s32 y, x, w;

    r4 = func_02060b98(o->id);
    r5 = 0;
    if (o->b6 != 0) r5++;
    if (o->b7 != 0) r5--;
    if (func_020635d0(o->id, 0x23) != 0) r5--;
    if (r5 > 0) r4 = (s16)(r4 * 2);
    else if (r5 < 0) r4 = r4 >> 1;

    if (r4 != 0) {
        id = o->id;
        x = 0;
        y = 1;
        w = 0;
        if (!chk(id, 1)) {
            if (!chk(id, 4)) w = 1;
        }
        if (w != 0) {
            if (!chk(id, 0x20)) x = 1;
        }
        if (x == 0) {
            if (func_020b4e18(id, 4) != 2) y = 0;
        }
        if (y != 0) {
            switch (func_020d0c50(0x171)) {
            case 0xb: r4 = (s16)(r4 + 2); break;
            case 0xc: r4 = (s16)(r4 + 4); break;
            case 0xd: r4 = (s16)(r4 + 6); break;
            case 0xe: r4 = (s16)(r4 + 8); break;
            case 0xf: r4 = (s16)(r4 + 10); break;
            }
        }
    }
    return r4;
}
