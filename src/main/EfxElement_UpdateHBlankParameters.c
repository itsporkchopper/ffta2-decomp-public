#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G gGraphicsHBlankEffectState;
extern u32 Curve_EvaluateChannel(u8 *p, u32 a);
void EfxElement_UpdateHBlankParameters(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x10);
    *(u32 *)(p + 0x1f8) = Curve_EvaluateChannel(q + 0x50, *(u32 *)(p + 0x28));
    *(u32 *)(p + 0x1fc) = Curve_EvaluateChannel(q + 0x60, *(u32 *)(p + 0x28));
    *(u32 *)(p + 0x200) = Curve_EvaluateChannel(q + 0x70, *(u32 *)(p + 0x28));
    gGraphicsHBlankEffectState.f = *(u32 *)(p + 0x1f8);
    gGraphicsHBlankEffectState.e = *(u32 *)(p + 0x1fc);
    gGraphicsHBlankEffectState.d = *(u32 *)(p + 0x200);
}
