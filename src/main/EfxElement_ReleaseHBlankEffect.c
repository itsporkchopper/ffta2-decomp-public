#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G gGraphicsHBlankEffectState;
extern void G3X_SetHOffset(u32 a);
extern void Graphics_SetHBlankEffectsEnabled(u32 a);
void EfxElement_ReleaseHBlankEffect(void)
{
    gGraphicsHBlankEffectState.f = 0;
    gGraphicsHBlankEffectState.e = 0;
    gGraphicsHBlankEffectState.d = 0;
    G3X_SetHOffset(0);
    Graphics_SetHBlankEffectsEnabled(0);
    gGraphicsHBlankEffectState.c = 0;
}
