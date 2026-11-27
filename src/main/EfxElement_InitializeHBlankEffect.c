#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G gGraphicsHBlankEffectState;
extern u8 gEfxHBlankIdentityMatrixStorage[];
extern s32 EfxElement_InitializeCommonState(void);
extern void EfxElement_UpdateHBlankParameters(u8 *p);
extern void Graphics_SetHBlankEffectsEnabled(u32 a);
extern void MTX_Identity22_(u8 *p);
BOOL EfxElement_InitializeHBlankEffect(u8 *p)
{
    if (EfxElement_InitializeCommonState() == 0) return 0;
    EfxElement_UpdateHBlankParameters(p);
    gGraphicsHBlankEffectState.f = 0;
    gGraphicsHBlankEffectState.e = 0;
    gGraphicsHBlankEffectState.d = 0;
    Graphics_SetHBlankEffectsEnabled(1);
    gGraphicsHBlankEffectState.c = *(u32 *)(p + 0x10);
    MTX_Identity22_(gEfxHBlankIdentityMatrixStorage);
    return 1;
}
