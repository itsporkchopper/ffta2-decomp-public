#include "types.h"

typedef struct { u8 pad[0x13c]; u8 *t; } G;
extern G *data_ov003_0213f0a0;
extern s32 func_020d0c50(u32 a);
extern s32 func_020d0bf8(u16 a);

BOOL func_ov003_021388c0(void)
{
    s32 i;
    u8 *p = data_ov003_0213f0a0->t + func_020d0c50(0x16) * 8;
    i = p[1];
    goto test;
body:
    if (func_020d0bf8(i + 0x58d) != 0) {
        return 1;
    }
    i++;
test:
    if (i <= p[2]) goto body;
    return 0;
}
