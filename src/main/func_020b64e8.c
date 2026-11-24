#include "types.h"

typedef struct {
    u8 pad[5];
    u8 b5;
} P;

extern s32 func_020b517c(void *w, u32 v);
extern P *func_020bcb88(void *w);
extern u32 Unit_GetProperty(void *w, s32 id);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern u32 func_020bc7c4(u32 v);

s32 func_020b64e8(void *w, s32 k, s32 flag, s32 z)
{
    u32 val = 0;
    s32 type = 0;
    s32 r;
    u32 t;

    if (k == 0) {
        return 1;
    }
    switch (k) {
    case 1: type = 1; val = 2; break;
    case 2: type = 1; val = 0x10000; break;
    case 3: type = 1; val = 0x20000; break;
    case 4: type = 1; val = 0x40000; break;
    case 5: type = 1; val = 0x80000; break;
    case 6: type = 2; break;
    case 7: type = 2; val = 1; break;
    case 8: type = 2; val = 2; break;
    case 9: type = 2; val = 3; break;
    case 10: type = 3; val = 0x34; break;
    case 11: type = 4; val = 0x38; break;
    case 12: type = 4; val = 0x48; break;
    default:
        if (k > 12) {
            val = k - 12;
            type = 5;
        }
        break;
    }
    r = 1;
    switch (type) {
    case 1:
        if (flag == 0) return 1;
        if (z != 0) return 1;
        r = func_020b517c(w, val);
        break;
    case 2:
        {
            P *p = func_020bcb88(w);
            if (flag == 0) return 1;
            r = (val == p->b5);
        }
        break;
    case 3:
        t = Unit_GetProperty(w, 6) & 0xff;
        r = (t == 0x9d);
        if (r == 0) r = (t == 0x9e);
        if (r == 0) r = (t == 0x9f);
        if (r == 0) r = (t == 0xa0);
        if (r == 0) r = (t == 0xa1);
        if (r == 0) r = (t == 0xa2);
        break;
    case 4:
        if (flag == 0) return 1;
        r = Unit_TestFlagSafe(w, val);
        break;
    case 5:
        if (flag == 0) return 1;
        r = func_020bc7c4((u8)(s8)val) >= 1;
        break;
    }
    return r;
}
