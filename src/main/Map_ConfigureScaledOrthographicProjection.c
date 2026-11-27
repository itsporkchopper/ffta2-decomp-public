#include "types.h"
extern struct { u8 p[0x30]; s32 f30; } *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 _s32_div_f(s32, s32);
extern void G3i_OrthoW_(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Map_ConfigureScaledOrthographicProjection(s32 a)
{
    s32 d = 0x1000;
    s32 x, y;
    *(vu32 *)0x4000440 = 0;
    if (Map_IsInitialized() != 0) {
        if (gMapControl->f30 != 0) d = gMapControl->f30;
    }
    x = _s32_div_f(0xc0000, d);
    y = _s32_div_f(0x100000, d);
    G3i_OrthoW_(0x60, -(x - 0x60), 0x80, -(y - 0x80), 0, 0x80000, 0x1000, 1, a);
}
