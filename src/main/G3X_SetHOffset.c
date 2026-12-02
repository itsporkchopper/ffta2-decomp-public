#include "types.h"

void G3X_SetHOffset(u32 hOffset)
{
    *(vu32 *)0x4000010 = hOffset;
}
