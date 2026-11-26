#include "types.h"

typedef struct G {
    u8 pad0[0x57c];
    u32 f57c[16];
    s32 f5bc;
} G;

extern G *data_ov006_02136200;
extern void Obj_DestroyById(void *);

#pragma opt_strength_reduction off
void WorldMapMini_DestroyDetailTextObjects(void)
{
    s32 i = 0;
    G *g;
    goto cond;
body:
    Obj_DestroyById(&g->f57c[i]);
    i++;
cond:
    g = data_ov006_02136200;
    if (i < g->f5bc) goto body;
    g->f5bc = 0;
}
#pragma opt_strength_reduction reset
