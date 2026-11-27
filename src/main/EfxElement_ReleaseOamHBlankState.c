#include "types.h"

extern s32 DualScreen3D_IsEnabled(void);
extern void Graphics_SetHBlankEffectsEnabled(s32 a);
extern void func_020f9b58(s32 a);

void EfxElement_ReleaseOamHBlankState(void)
{
    if (DualScreen3D_IsEnabled() == 0) {
        return;
    }
    Graphics_SetHBlankEffectsEnabled(0);
    func_020f9b58(0);
}
