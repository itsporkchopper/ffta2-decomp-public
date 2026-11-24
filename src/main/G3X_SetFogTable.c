#include "types.h"

extern void MI_Copy32B(u32, u32);

void G3X_SetFogTable(u32 p)
{
    MI_Copy32B(p, 0x4000360);
}
