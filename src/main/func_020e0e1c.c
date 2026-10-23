#include "types.h"
typedef struct { u32 pad[5]; u32 *f14; } G;
extern G data_02131644;
extern s32 func_020dea24(u32);
s32 func_020e0e1c(void)
{
    s32 i;
    if (data_02131644.f14 == 0) return 0;
    i = 0;
    goto cond;
body:
    if (func_020dea24(data_02131644.f14[0x23 + i]) != 0) return 0;
    i++;
cond:
    if (i < 6) goto body;
    return 1;
}
