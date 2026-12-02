#include "types.h"
extern void SaveData_SetFlag(u32 flagIndex, s32 flagValue);
void WorldMap_EnableAreaEntry(u32 n)
{
    SaveData_SetFlag((u16)(n + 0x50), 1);
}
