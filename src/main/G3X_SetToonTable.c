#include "types.h"

extern void MIi_CpuCopy16(u32, u32, u32);

void G3X_SetToonTable(u32 p)
{
    MIi_CpuCopy16(p, 0x4000380, 0x40);
}
