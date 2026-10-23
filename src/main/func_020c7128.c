#include "types.h"
extern u32 func_0201eb88(u32 a);
extern s32 func_02011d18(s32 a);
typedef struct { u8 pad[0x26]; s16 f26; s16 f28; s16 f2a; } S;

void func_020c7128(S *s, s32 *px, s32 *py)
{
    s32 t, v, sc;
    *px = s->f28;
    *py = s->f2a;
    v = *px;
    sc = s->f26;
    if (v != 0) {
        t = v * sc / 100;
        if (t == 0) {
            if (v > 0) *px = 1; else *px = -1;
        } else {
            *px = t;
        }
    }
    v = *py;
    if (v != 0) {
        t = v * sc / 100;
        if (t == 0) {
            if (v > 0) *py = 1; else *py = -1;
        } else {
            *py = t;
        }
    }
    v = *px;
    if (v > 0) {
        *px = func_0201eb88(0) % func_02011d18(v) + 1;
    } else if (v < 0) {
        *px = -(func_0201eb88(0) % func_02011d18(v)) - 1;
    }
    v = *py;
    if (v > 0) {
        *py = func_0201eb88(0) % func_02011d18(v) + 1;
    } else if (v < 0) {
        *py = -(func_0201eb88(0) % func_02011d18(v)) - 1;
    }
}
