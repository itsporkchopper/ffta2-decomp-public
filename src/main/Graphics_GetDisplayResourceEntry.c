#include "types.h"
typedef struct { u8 pad[8]; u32 off; u32 n; } H;
void *Graphics_GetDisplayResourceEntry(u8 *entryResourceAddress, u32 entryIndex)
{
    u8 *entryOffsetTable;
    if (((u32 *)entryResourceAddress)[3] <= entryIndex) return 0;
    entryOffsetTable = entryResourceAddress + ((u32 *)entryResourceAddress)[2];
    return entryOffsetTable + *(u16 *)(entryOffsetTable + entryIndex * 2);
}
