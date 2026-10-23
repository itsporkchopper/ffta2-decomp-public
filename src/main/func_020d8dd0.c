#include "types.h"
extern void func_02103204(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d8dd0(S *s)
{
    func_02103204(s->f2d0->f128);
    return 2;
}
