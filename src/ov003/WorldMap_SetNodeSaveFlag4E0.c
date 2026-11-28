#include "types.h"

extern void SaveData_SetFlag(u16);

void WorldMap_SetNodeSaveFlag4E0(s32 a) {
    SaveData_SetFlag(a + 0x4e0);
}
