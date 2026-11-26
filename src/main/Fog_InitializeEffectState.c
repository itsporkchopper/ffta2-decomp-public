#include "types.h"
extern s32 gActiveFogEffectCount;
extern s32 EfxElement_InitializeCommonState(void *a, s32 b, s32 c);
extern void Fog_UpdateParameters(void *a);
BOOL Fog_InitializeEffectState(void *a, s32 b, s32 c)
{
    gActiveFogEffectCount++;
    if (EfxElement_InitializeCommonState(a, b, c) == 0) {
        return 0;
    }
    Fog_UpdateParameters(a);
    return 1;
}
