#include "types.h"

extern u8 *func_020bd270(void);
extern s32 func_020b4e18(void *, s32);
extern void *func_020b98a0(s32);
extern void func_02009650(const void *, void *, s32);
extern void func_020ba740(void *);
extern void func_020b998c(void *);

static inline BOOL zero6(void *t)
{
    return func_020b4e18(t, 6) == 0;
}

static inline BOOL nz4(void *p)
{
    return func_020b4e18(p, 4) != 0;
}

#pragma opt_lifetimes off
void func_02098fec(void)
{
    u8 *r4;
    void *r5;
    r4 = func_020bd270() + 0xaa0;
    if (zero6(r4 + 0x1000)) return;
    if (!nz4(r4 + 0x1000)) return;
    r5 = func_020b98a0(0);
    func_02009650(r4 + 0x1000, r5, 0x11c);
    func_020ba740(r5);
    func_020b998c(r4 + 0x1000);
}
