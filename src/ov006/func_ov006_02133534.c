#include "types.h"

typedef struct E {
    s8 used;
    u8 pad[9];
} E;

typedef struct G {
    u8 pad[0x264];
    E e[0x30];
} G;

extern G *data_ov006_02136200;

#pragma opt_strength_reduction off
E *func_ov006_02133534(void)
{
    E *e = data_ov006_02136200->e;
    s32 i = 0;
    goto cond;
body:
    if (e[i].used == 0) {
        return &e[i];
    }
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
