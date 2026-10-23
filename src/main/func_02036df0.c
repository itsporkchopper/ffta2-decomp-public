#include "types.h"

typedef struct {
    u8 pad0[0xa0];
    u8 a0, a1, a2, a3;
    u16 a4, a6, a8, aa;
    u8 pad2[4];
    u32 b0, b4, b8, bc;
    u8 c0, c1;
} N;

extern u32 data_0211bfb8;
extern s32 func_02002cc0(s32, s32);
extern s32 func_020a1768(s32, s32);
extern void func_020a169c(u32, s32, s32, s32);
extern void func_020a1670(u32, u32, s32, s32);
extern u8 func_020301b4(u16);

#pragma opt_strength_reduction off
s32 func_02036df0(N *n) {
    u32 s;
    u32 sz;
    s32 r;
    s32 i;
    if (n->b0 == 0) return 0;
    s = n->a2 << 1;
    if (func_02002cc0(s, 4) != 0) {
        s += 4 - func_02002cc0(s, 4);
    }
    n->bc = func_020a1768(3, s);
    r = n->bc;
    if (r == -1) return 0;
    func_020a169c(n->b4, r, s, 1);
    n->b4 = 0;
    if (n->a0 != 8) {
        sz = n->a4 * n->a6;
        n->b8 = func_020a1768(data_0211bfb8, sz);
        r = n->b8;
        if (r == -1) return 0;
        if (sz >= 0x4000) {
            i = 1;
            goto cond;
        body:
            func_020a1670(n->b0 + (i << 12), n->b8 + (i << 12), 0x1000, 0);
            i++;
        cond:
            if (i < (s32)(sz >> 12)) goto body;
            func_020a1670(n->b0, n->b8, 0x1000, 1);
        } else {
            func_020a1670(n->b0, r, sz, 1);
        }
        n->b0 = 0;
    }
    n->c0 = func_020301b4(n->a4);
    n->c1 = func_020301b4(n->a6);
    return 1;
}
