#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 p0[9];
    u8 f9;
} X;

extern u32 Unit_GetProperty(void *u, u32 n);
extern u8 *BattleSlot_GetProperty(void *p, u32 n);
extern u8 *BattleSlot_GetArray(void);
extern u8 *UnitRoster_GetArray(void);

static inline BOOL z6(void *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL tm(void *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

void func_020ba740(X *x)
{
    u8 *u;
    s32 id;
    s32 i;
    u32 D;
    u32 found;
    u8 *p;

    if (tm(x, 1)) {
        x->f9 = 0;
        id = 1;
        goto c1;
    b1:
        D = (u32)BattleSlot_GetArray();
        found = 0;
        i = 0;
        goto c2;
    b2:
        u = BattleSlot_GetProperty((u8 *)D, 0x4a);
        if (!z6(u)) {
            if (tm(u, 1)) {
                if (u[9] == id) {
                    found = 1;
                    goto e2;
                }
            }
        }
        i++;
        D += 0x48;
    c2:
        if (i < 0x12) goto b2;
    e2:
        if (found == 0) {
            x->f9 = id;
            return;
        }
        id++;
    c1:
        if (id < 0xc) goto b1;
        x->f9 = 0xc;
    } else {
        if (tm(x, 4)) {
            x->f9 = 0;
            return;
        }
        x->f9 = 0;
        D = 1;
        goto c3;
    b3:
        found = 0;
        u = UnitRoster_GetArray();
        id = 0;
        goto c4;
    b4:
        if (!z6(u)) {
            if (u[9] == D) {
                found = 1;
                goto e4;
            }
        }
        id++;
        u += 0x11c;
    c4:
        if (id < 0x18) goto b4;
    e4:
        if (found == 0) {
            x->f9 = D;
            return;
        }
        D = (u8)(D + 1);
    c3:
        if (D <= 0x18) goto b3;
    }
}
