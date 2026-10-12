#include "types.h"

typedef struct E {
    u32 used;
    u8 pad4[0x38];
    u32 f3c;
    u8 pad40[8];
    u32 f48;
} E;

typedef struct G {
    u8 pad[0x118];
    E e[4];
} G;

extern G *data_ov006_02136200;

#pragma opt_strength_reduction off
E *func_ov006_02132fc0(void)
{
    s32 i = 0;
    E *e = data_ov006_02136200->e;
    goto cond;
body:
    if (e[i].used == 0) {
        e[i].used = 1;
        data_ov006_02136200->e[i].f3c = 1;
        data_ov006_02136200->e[i].f48 = 0x1f;
        return &data_ov006_02136200->e[i];
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
