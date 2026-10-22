#include "types.h"

typedef struct {
    u8 p0[0x808];
    u16 f8;
    u8 pa[4];
    u16 fe;
    u16 f10;
    u8 p12[6];
    u16 f18;
} B;

extern u32 func_ov013_02138028(B *b, u32 v, u32 base, u32 n);
extern void func_020093e0(void *src, void *dst, u32 n);
extern void func_020093b8(s32 v, void *dst, u32 n);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32 v);

#pragma opt_common_subs off
void func_ov013_02137db4(B *b, u32 s, void *q)
{
    u16 bit;
    u32 fe;
    s32 h;
    void *r;
    u32 old;

    bit = 1 << s;
    fe = b->fe;
    if (!(fe & bit)) {
        return;
    }
    h = b->f8;
    if (!(*(u16 *)((u8 *)b + (h << 9)) & bit)) {
        if (b->f18 != 1) {
            return;
        }
        h = (h + 1) & 3;
        if (!(*(u16 *)((u8 *)b + (h << 9)) & bit)) {
            return;
        }
    }
    r = (void *)func_ov013_02138028(b, fe, (u32)b + (h << 9) + 4, s);
    if (q != 0) {
        func_020093e0(q, r, b->f10);
    } else {
        func_020093b8(0, r, b->f10);
    }
    old = func_02008b2c();
    *(u16 *)((u8 *)b + (h << 9)) &= ~bit;
    *(u16 *)((u8 *)b + 2 + (h << 9)) |= bit;
    func_02008b40(old);
}
#pragma opt_common_subs reset
