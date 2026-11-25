#include "types.h"

typedef struct {
    u16 f0;
    u8 p2[0x806];
    u16 f8;
    u16 fa;
    u16 fc;
    u16 fe;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u16 f1c;
} B;

extern s32 WirelessDriver_CheckAllowedStates(s32 a, s32 b, s32 c);
extern s32 func_ov013_0213668c(void);
extern s32 func_ov013_021366ec(void);
extern void MIi_CpuClearFast(s32 v, void *dst, u32 n);
extern u32 MATH_CountPopulation(u16 a);
extern void func_ov013_02136778(u32 a, void *cb, void *p);
extern s32 func_ov013_0213732c(void *cb, void *p, void *q, u32 d, u32 e, u32 f, u32 g);
extern void func_ov013_02137abc(void);
extern void func_ov013_02137b94(void);
extern void func_ov013_02137cc0(void);

#pragma opt_strength_reduction off
s32 func_ov013_021374d8(B *p, u32 b, u32 c, u32 d, s32 e)
{
    s32 r;
    s32 slot;
    u32 x;
    s32 i;
    B *s;
    u8 *q;
    s32 ok;

    ok = 1;
    r = WirelessDriver_CheckAllowedStates(2, 9, 10);
    if (r != 0) {
        return r;
    }
    if (p == 0) {
        return 6;
    }
    if (b >= 0x10) {
        return 6;
    }
    if (c == 0) {
        return 6;
    }
    slot = func_ov013_0213668c();
    if (slot == 0) {
        ok = func_ov013_021366ec();
    }
    MIi_CpuClearFast(0, p, 0x820);
    p->f8 = 0;
    p->fa = 0;
    p->fc = 0;
    p->f10 = d;
    p->f16 = b;
    p->fe = 0;
    p->f18 = e != 0;
    p->fe = c | (1 << slot);
    x = MATH_CountPopulation(c | (1 << slot));
    p->f12 = x;
    p->f14 = d * x;
    if (p->f14 > 0x1fc) {
        p->fe = 0;
        return 6;
    }
    p->f14 = p->f14 + 4;
    p->f1c = 1;
    if (slot == 0) {
        slot = ok | 1;
        for (i = 0; i < 4; i++) {
            *(u16 *)((u8 *)p + i * 0x200) = p->fe & slot;
        }
        func_ov013_02136778(b, func_ov013_02137b94, p);
        q = (u8 *)p;
        s = p;
        for (i = 0; i < (s->f18 == 1 ? 2 : 1); i++) {
            s->f8 = (s->f8 + 1) & 3;
            r = func_ov013_0213732c(func_ov013_02137abc, p, q, s->f14, (u16)(s->fe & ok), s->f16, 1);
            if (r == 7) {
                *(u16 *)((u8 *)p + i * 2 + 0x800) = 0xffff;
                s->fa = (s->fa + 1) & 3;
            } else if (r != 0 && r != 2) {
                s->f1c = 5;
                return 1;
            }
            q += 0x200;
        }
    } else {
        p->fa = 3;
        func_ov013_02136778(b, func_ov013_02137cc0, p);
    }
    return 0;
}
#pragma opt_strength_reduction reset
