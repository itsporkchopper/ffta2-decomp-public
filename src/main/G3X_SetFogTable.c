#include "types.h"

extern void MI_Copy32B(u32, u32);

void G3X_SetFogTable(u32 tableAddress)
{
    MI_Copy32B(tableAddress, 0x4000360);
}
