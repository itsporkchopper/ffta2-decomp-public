#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct E { s8 used; u8 pad[9]; } E;
typedef struct G { u8 pad[0x264]; E e[0x30]; } G;
extern G *data_ov006_02136200;

E *func_ov006_02133534(void)
{
    E *e; s32 i = 0;
    goto cond;
body:
    e = data_ov006_02136200->e;
    if (e[i].used == 0) return &e[i];
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
