#include "types.h"

extern struct { u8 pad[0x2bc]; s32 f2bc; } gGraphicsCurrentScreenFadeValues;
extern void MI_CpuFill8(void *p, u32 v, u32 n);

void Graphics_InitializeFadeState(void)
{
    MI_CpuFill8(&gGraphicsCurrentScreenFadeValues, 0, 0x2d8);
    gGraphicsCurrentScreenFadeValues.f2bc = -1;
}
