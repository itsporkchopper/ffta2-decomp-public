#include "types.h"
extern u32 func_020b4e18(void *a, s32 b);
static inline BOOL tst(void *p) { return (func_020b4e18(p, 8) & 1) != 0; }
void func_0205d654(u8 *o)
{
    u8 *r;
    *(s16 *)(o + 0x34) = 0;
    if (tst(o)) return;
    r = (u8 *)func_020b4e18(o, 1);
    r[9] = 0xff;
    r[8] = 0xff;
}
