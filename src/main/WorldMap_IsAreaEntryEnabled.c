#include "types.h"
extern s32 SaveData_GetFlag(u32 a);
s32 WorldMap_IsAreaEntryEnabled(u32 areaId)
{
    return SaveData_GetFlag((u16)(areaId + 0x50));
}
