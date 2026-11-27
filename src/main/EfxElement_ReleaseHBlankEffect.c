#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G data_02129960;
extern void G3X_SetHOffset(u32 a);
extern void Graphics_SetHBlankEffectsEnabled(u32 a);
void EfxElement_ReleaseHBlankEffect(void)
{
    data_02129960.f = 0;
    data_02129960.e = 0;
    data_02129960.d = 0;
    G3X_SetHOffset(0);
    Graphics_SetHBlankEffectsEnabled(0);
    data_02129960.c = 0;
}
