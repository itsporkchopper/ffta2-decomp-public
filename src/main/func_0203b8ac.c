#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern u32 func_0201eb88(u32);
s32 func_0203b8ac(S *s)
{
    u32 n = func_0201eb88(0) % 20 + 1;
    u32 i = 0;
    u32 z = 0;
    goto cond;
body:
    s->f208 = (u16)func_0201eb88(z);
    i++;
cond:
    if (i < n) goto body;
    return 2;
}
