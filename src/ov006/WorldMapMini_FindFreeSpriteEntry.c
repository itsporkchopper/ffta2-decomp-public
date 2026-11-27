#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct E { s8 used; u8 pad[9]; } E;
typedef struct G { u8 pad[0x264]; E e[0x30]; } G;
extern G *gWorldMapMiniRuntimeState;

E *WorldMapMini_FindFreeSpriteEntry(void)
{
    s32 i = 0;
    goto cond;
body:
    if (gWorldMapMiniRuntimeState->e[i].used == 0) return &gWorldMapMiniRuntimeState->e[i];
    i++;
cond:
    if (i < 0x30) goto body;
    return 0;
}
