#include "types.h"

extern void *Curve_EvaluateChannel(void *p, s32 a);
extern void Curve_InitAttachedPositionState(void *p, s32 a);
extern void EfxTransform_UpdateThreePointPath(void *self, s32 a);

typedef struct { u8 pad[0x1e5]; u8 b0 : 1; u8 b1 : 1; } M;
typedef struct { u8 pad0[0xe0]; M *resource; u8 pad1[0x10]; u16 key; u8 pad2[0x9e]; void *r194; } S;

void EfxTransform_InitThreePointPath(S *transform)
{
    M *resource = transform->resource;
    if (resource->b1) {
        transform->r194 = Curve_EvaluateChannel((u8 *)resource + 0x1d4, 0);
    }
    Curve_InitAttachedPositionState((u8 *)transform + 0xfc, transform->key);
    Curve_InitAttachedPositionState((u8 *)transform + 0x148, transform->key);
    EfxTransform_UpdateThreePointPath(transform, 0);
}
