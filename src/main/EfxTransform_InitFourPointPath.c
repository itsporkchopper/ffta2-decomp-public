#include "types.h"
typedef struct { u8 pad[0x1d4]; u8 a[0x11]; struct { u8 f0:1; u8 f1:1; } f1e5; u8 pad2[0x6e]; u8 b[0x11]; struct { u8 f0:1; u8 f1:1; } f265; } D;
typedef struct { u8 pad[0xe0]; D *resource; u8 pad2[0x10]; u16 key; u8 pad3[0x9e]; u32 f194; u32 f198; } S;
extern u32 Curve_EvaluateChannel(u8 *a, u32 b);
extern void Curve_InitAttachedPositionState(u8 *a, u32 b);
extern void EfxTransform_UpdateFourPointPath(S *a, u32 b);
void EfxTransform_InitFourPointPath(S *transform)
{
    D *resource = transform->resource;
    if (resource->f1e5.f1) { transform->f194 = Curve_EvaluateChannel(resource->a, 0); }
    if (resource->f265.f1) { transform->f198 = Curve_EvaluateChannel(resource->b, 0); }
    Curve_InitAttachedPositionState((u8 *)transform + 0xfc, transform->key);
    Curve_InitAttachedPositionState((u8 *)transform + 0x148, transform->key);
    EfxTransform_UpdateFourPointPath(transform, 0);
}
