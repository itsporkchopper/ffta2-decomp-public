#include "types.h"

extern s32 func_02021c4c(void);
extern void Efx_DrawInstancesByType(u32);
extern void EfxAux_DrawSharedPlaybackLists(void);

void Efx_DrawSceneInstances(void)
{
    if (func_02021c4c() != 0) {
        Efx_DrawInstancesByType(2);
    }
    Efx_DrawInstancesByType(1);
    Efx_DrawInstancesByType(3);
    EfxAux_DrawSharedPlaybackLists();
}
