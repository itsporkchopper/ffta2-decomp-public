#include "types.h"
extern void SaveData_SetFlag(u32 a, s32 b);
void WorldMap_EnableAreaEntry(u32 n)
{
    SaveData_SetFlag((u16)(n + 0x50), 1);
}
