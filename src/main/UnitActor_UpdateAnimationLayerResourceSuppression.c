#include "types.h"

typedef struct { u8 pad[0x10]; u8 *p10; } N;
typedef struct { u8 pad[0xda]; u16 fda; } O;

extern u32 UnitActor_IsBaseOrFlagAnimationId(u32);

#pragma opt_strength_reduction off
void UnitActor_UpdateAnimationLayerResourceSuppression(O *o, N *n, u32 v)
{
    s32 i = 0;
    goto cond;
body:
    *(u16 *)(n->p10 + 0x66 + i * 0x44) &= ~8;
    if (o->fda & 0x400) {
        if (UnitActor_IsBaseOrFlagAnimationId(v) == 0) {
            *(u16 *)(n->p10 + 0x66 + i * 0x44) |= 8;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
}
#pragma opt_strength_reduction reset
