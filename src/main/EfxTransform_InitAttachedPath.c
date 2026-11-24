#include "types.h"

extern void Curve_InitAttachedPositionState(void *p, s32 a);
extern void EfxTransform_UpdateAttachedPath(void *self, s32 a);

typedef struct { u8 pad[0xf4]; u16 key; } S;

void EfxTransform_InitAttachedPath(S *transform)
{
    Curve_InitAttachedPositionState((u8 *)transform + 0xfc, transform->key);
    EfxTransform_UpdateAttachedPath(transform, 0);
}
