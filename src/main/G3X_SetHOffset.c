#include "types.h"

void G3X_SetHOffset(u32 v)
{
    *(vu32 *)0x4000010 = v;
}
