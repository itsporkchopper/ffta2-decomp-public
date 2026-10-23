#include "types.h"
extern void func_02027e44(s32);
typedef struct { u8 pad[0x110]; s32 f110; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d980c(S *s)
{
    func_02027e44(s->f2d0->f110);
    return 2;
}
