#include "types.h"
extern void func_021031b8(void *);
extern void func_0210325c(void *, u32);
typedef struct { u32 f0; u8 pad[0x124]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d8dac(S *s)
{
    W *w = s->f2d0;
    func_021031b8(w->f128);
    func_0210325c(w->f128, w->f0);
    return 2;
}
