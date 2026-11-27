#include "types.h"

extern void MI_CpuFill8(void *p, s32 a, s32 b);

void MenuGraphics_ClearKeyedVisualState(void *p)
{
    MI_CpuFill8(p, 0, 0xbc);
}
