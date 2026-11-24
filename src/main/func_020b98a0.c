#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern U *UnitRoster_GetArray(void);
extern U *func_020bcaa4(void);
extern U *func_020bcab8(void);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

U *func_020b98a0(s32 arg)
{
    s32 sel = arg;
    U *a = 0;
    s32 six;
    U *b = 0;
    s32 n = 0;

    switch (sel) {
    case 0:
        b = UnitRoster_GetArray();
        n = 0x18;
        break;
    case 1:
        b = func_020bcaa4();
        n = 0xc;
        break;
    case 2:
        a = func_020bcab8();
        six = 6;
        n = six;
        break;
    }
    if (sel == 2) {
        sel = 0;
        goto c1;
    b1:
        if (z6(a)) return a;
        sel++;
        a = (U *)((u8 *)a + 0x14);
    c1:
        if (sel < n) goto b1;
        b = b;
    } else {
        sel = 0;
        goto c2;
    b2:
        if (z6(b)) return b;
        sel++;
        b = (U *)((u8 *)b + 0x11c);
    c2:
        if (sel < n) goto b2;
    }
    return 0;
}
