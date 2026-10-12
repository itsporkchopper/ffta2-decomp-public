#include "types.h"

typedef struct G {
    u8 pad[0x264];
} G;

extern G *data_ov006_02136200;

#pragma opt_strength_reduction off
void func_ov006_02133edc(s32 id)
{
    s32 i = 0;
    goto cond;
body:
    {
        s32 off = i * 10;
        u8 *p = (u8 *)data_ov006_02136200 + off;
        i++;
        if (id == *(s16 *)(p + 0x26c)) {
            *(s8 *)(p + 0x264) = 0;
        }
    }
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset
