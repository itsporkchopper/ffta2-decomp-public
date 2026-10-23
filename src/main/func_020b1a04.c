#include "types.h"

typedef struct {
    u8 pad[0x78];
    u32 p0 : 10;
    u32 busy : 1;
    s32 id : 8;
    u32 rest : 13;
    u8 pad2[0x44];
} Ent;

extern struct { u32 pad; Ent *e; } data_02130f4c;

Ent *func_020b1a04(void)
{
    Ent *e = data_02130f4c.e;
    s32 i = 0;
    goto cond;
body:
    if (e->busy == 0 && e->id == 0) {
        i++;
        e->id = i;
        return e;
    }
    i++;
    e++;
cond:
    if (i < 0x1c) goto body;
    return 0;
}
