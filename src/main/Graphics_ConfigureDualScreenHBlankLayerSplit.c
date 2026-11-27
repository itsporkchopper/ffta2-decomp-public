#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g; } G;
extern G gGraphicsHBlankEffectState;
extern s32 DualScreen3D_IsEnabled(void);
void Graphics_ConfigureDualScreenHBlankLayerSplit(u32 p, u32 a, u32 b)
{
    if (DualScreen3D_IsEnabled() == 0 || p == 0) {
        gGraphicsHBlankEffectState.b = 0;
        return;
    }
    gGraphicsHBlankEffectState.b = 1;
    gGraphicsHBlankEffectState.a = a;
    gGraphicsHBlankEffectState.g = b;
}
