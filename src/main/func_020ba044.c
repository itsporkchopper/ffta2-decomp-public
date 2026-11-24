#include "types.h"

extern u32 Unit_GetProperty(void *u, u32 n);
extern u8 *UnitRoster_GetArray(void);
extern u8 *func_020bcaa4(void);
extern u8 *func_020bcab8(void);

static inline BOOL z6(void *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

u32 func_020ba044(u8 *u)
{
    u8 *p;
    s32 i;

    if (z6(u)) return 0;
    p = UnitRoster_GetArray();
    i = 0;
    goto c1;
b1:
    if (u == p) return (i + 1) << 16;
    i++;
    p += 0x11c;
c1:
    if (i < 0x18) goto b1;
    p = func_020bcaa4();
    i = 0;
    goto c2;
b2:
    if (u == p) return ((i + 1) << 16) | 0x1000000;
    i++;
    p += 0x11c;
c2:
    if (i < 0xc) goto b2;
    p = func_020bcab8();
    i = 0;
    goto c3;
b3:
    if (u == p) return ((i + 1) << 16) | 0x4000000;
    i++;
    p += 0x14;
c3:
    if (i < 6) goto b3;
    return 0;
}
