#include "types.h"
typedef struct { u32 k; u32 p[4]; } E;
#pragma opt_propagation off
E *BattleEffect_FindActorPaletteRecord(u8 *a, u32 key)
{
    u8 i = 0; u32 k;
    goto cond;
body:
    k = ((E *)(a + 0x21c))[i].k; if (k == key) return &((E *)(a + 0x21c))[i];
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
