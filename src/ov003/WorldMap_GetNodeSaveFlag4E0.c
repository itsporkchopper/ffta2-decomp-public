#include "types.h"
extern u32 SaveData_GetFlag(u16 a);
u32 WorldMap_GetNodeSaveFlag4E0(u16 a)
{
    return SaveData_GetFlag(a + 0x4e0);
}
