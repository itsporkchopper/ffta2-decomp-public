#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct E { u32 used; u8 pad4[0x38]; u32 f3c; u8 pad40[8]; u32 f48; } E;
typedef struct G { u8 pad[0x118]; E e[4]; } G;
extern G *gWorldMapMiniRuntimeState;

E *WorldMapMini_AllocateEffectSlot(void)
{
    E *e; s32 i = 0;
    goto cond;
body:
    e = gWorldMapMiniRuntimeState->e;
    if (e[i].used == 0) {
        e[i].used = 1;
        gWorldMapMiniRuntimeState->e[i].f3c = 1;
        gWorldMapMiniRuntimeState->e[i].f48 = 0x1f;
        return &gWorldMapMiniRuntimeState->e[i];
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
