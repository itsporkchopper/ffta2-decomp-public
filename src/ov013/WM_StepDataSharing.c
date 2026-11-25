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
extern s32 func_ov013_0213732c(void *cb, void *p, void *q, u32 d, u32 e, u32 f, u32 g);
extern void MIi_CpuCopy16(void *src, void *dst, u32 n);
extern void func_ov013_02137e80(B *p, s32 v);
extern void func_ov013_02137db4(B *p, s32 v, void *q);
extern void func_ov013_02137abc(void);

#pragma opt_lifetimes off
s32 func_ov013_02137774(B *p, void *a, void *b)
{
    u32 ok;
    s32 st;
    s32 r;
    s32 fl;
    s32 slot;
    s32 idx;
    s32 t;
    u8 *q;
    s32 ret;

    r = WirelessDriver_CheckAllowedStates(2, 9, 10);
    if (r != 0) {
        return r;
    }
    if (p == 0) {
        return 6;
    }
    if (a == 0) {
        return 6;
    }
    if (b == 0) {
        return 6;
    }
    slot = func_ov013_0213668c();
    if (slot == 0) {
        ok = func_ov013_021366ec();
    }
    st = p->f1c;
    if (st == 5) {
        return 1;
    }
    if (st != 1 && st != 4) {
        return 3;
    }
    ret = 5;
    if (slot == 0) {
        fl = slot = 0;
        if (st == 4) {
            p->f1c = 1;
            idx = (p->f8 + 3) & 3;
            r = func_ov013_0213732c(func_ov013_02137abc, p, (u8 *)p + (idx << 9), p->f14, (u16)(p->fe & ok), p->f16, 1);
            if (r == 7) {
                *(u16 *)((u8 *)p + idx * 2 + 0x800) = 0xffff;
                p->fa = (p->fa + 1) & 3;
            } else if (r != 0 && r != 2) {
                p->f1c = 5;
                return 1;
            }
        }
        if (p->fc != p->fa) {
            idx = p->fc << 9;
            *(u16 *)((u8 *)p + idx) |= 1;
            MIi_CpuCopy16((u8 *)p + (p->fc << 9), b, 0x200);
            slot = 1;
            ret = 0;
            p->f1a = *(u16 *)((u8 *)p + p->fc * 2 + 0x800);
            p->fc = (p->fc + 1) & 3;
            if (p->f18 == 0 && ok != 0 && *(u16 *)((u8 *)p + (p->f8 << 9)) == 1) {
                fl = slot;
            } else {
                fl = 0;
            }
        }
        func_ov013_02137e80(p, 0);
        if (slot != 0) {
            func_ov013_02137db4(p, 0, a);
            if (p->f18 == 0) {
                func_ov013_02137e80(p, fl);
            }
        }
    } else {
        t = 0;
        if (st == 4) {
            t = 1;
            p->f1c = 1;
        } else if (p->fc != p->f8) {
            idx = p->fc << 9;
            r = *(u16 *)((u8 *)p + idx);
            if (!(r & 1)) {
                *(u16 *)((u8 *)p + idx) = r | 1;
            } else {
                MIi_CpuCopy16((u8 *)p + idx, b, 0x200);
                t = 1;
                ret = 0;
                p->f1a = *(u16 *)((u8 *)p + p->fc * 2 + 0x800);
                p->fc = (p->fc + 1) & 3;
            }
        }
        if (t != 0) {
            q = (u8 *)p + (p->fa << 9);
            MIi_CpuCopy16(a, q + 0x20, p->f10);
            r = func_ov013_0213732c(func_ov013_02137abc, p, q + 0x20, p->f10, p->fe, p->f16, 1);
            p->fa = (p->fa + 1) & 3;
            if (r != 2 && r != 0) {
                p->f1c = 5;
                ret = 1;
            }
        }
    }
    return ret;
}
#pragma opt_lifetimes reset
