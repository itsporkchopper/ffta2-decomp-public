#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G data_02129960;
extern u8 data_02129984[];
extern s32 EfxElement_InitializeCommonState(void);
extern void EfxElement_UpdateHBlankParameters(u8 *p);
extern void Graphics_SetHBlankEffectsEnabled(u32 a);
extern void MTX_Identity22_(u8 *p);
BOOL EfxElement_InitializeHBlankEffect(u8 *p)
{
    if (EfxElement_InitializeCommonState() == 0) return 0;
    EfxElement_UpdateHBlankParameters(p);
    data_02129960.f = 0;
    data_02129960.e = 0;
    data_02129960.d = 0;
    Graphics_SetHBlankEffectsEnabled(1);
    data_02129960.c = *(u32 *)(p + 0x10);
    MTX_Identity22_(data_02129984);
    return 1;
}
