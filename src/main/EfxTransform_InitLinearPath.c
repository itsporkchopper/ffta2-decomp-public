#include "types.h"

extern void Curve_InitAttachedPositionState(void *p, s32 a);
extern void EfxTransform_UpdateLinearPath(void *self, s32 a);

typedef struct { u8 pad[0xf4]; u16 key; } S;

void EfxTransform_InitLinearPath(S *transform)
{
    Curve_InitAttachedPositionState((u8 *)transform + 0xfc, transform->key);
    Curve_InitAttachedPositionState((u8 *)transform + 0x148, transform->key);
    EfxTransform_UpdateLinearPath(transform, 0);
}
