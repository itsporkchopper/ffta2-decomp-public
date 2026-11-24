#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern U *UnitRoster_GetArray(void);
extern U *BattleSlot_GetArray(void);
extern U *BattleSlot_GetProperty(U *q, u32 n);
extern s32 func_020b95c0(U *a, U *b);
extern u16 func_020b92f4(U *u);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL nz4(U *u)
{
    return Unit_GetProperty(u, 4) != 0;
}

void func_020b96c0(U *u, s32 flag)
{
    u16 buf[0x2a];
    s32 r;
    U *pp;
    s32 k;
    U *p;
    s32 i;
    u8 *q;
    s32 cnt;
    s32 found;
    u16 v;

    cnt = 0;
    found = 0;
    if (z6(u)) return;
    if (nz4(u)) return;
    if (u->fc & 0x8000) return;
    MI_CpuFill8(buf, 0, 0x54);
    p = UnitRoster_GetArray();
    i = 0;
    goto c1;
b1:
    r = func_020b95c0(u, p);
    if (r == 1) {
        found = 1;
    } else if (r == 0) {
        buf[cnt] = Unit_GetProperty(p, 9);
        cnt++;
    }
    i++;
    p = (U *)((u8 *)p + 0x11c);
c1:
    if (i < 0x18) goto b1;
    if (flag != 0) {
        q = (u8 *)BattleSlot_GetArray();
        i = 0;
        goto c2;
    b2:
        pp = BattleSlot_GetProperty((U *)q, 0x4a);
        r = func_020b95c0(u, pp);
        if (r == 1) {
            found = 1;
        } else if (r == 0) {
            buf[cnt] = Unit_GetProperty(pp, 9);
            cnt++;
        }
        i++;
        q += 0x48;
    c2:
        if (i < 0x12) goto b2;
    }
    if (found == 0) return;
    k = 0;
    goto c3;
b3:
    v = func_020b92f4(u);
    found = 0;
    i = 0;
    goto c4;
b4:
    if (v == buf[i]) {
        found = 1;
        goto e4;
    }
    i++;
c4:
    if (i < cnt) goto b4;
e4:
    if (found == 0) {
        u->fc = v;
        return;
    }
    k++;
c3:
    if (k < 0x2a) goto b3;
    u->fc = func_020b92f4(u);
}
