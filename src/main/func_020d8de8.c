#include "types.h"
extern u32 func_021032c4(void *);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x208]; u32 f208; u8 pad2[0xc4]; W *f2d0; } S;
s32 func_020d8de8(S *s)
{
    s->f208 = func_021032c4(s->f2d0->f128);
    return 2;
}
