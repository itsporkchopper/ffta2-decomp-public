#include "types.h"
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(u32, s32);
void MenuWidget_SetMessageImageFlag(u32 x)
{
    u32 id;
    if (x >= 0x80) {
        return;
    }
    id = (u16)(x + 0x204);
    if (SaveData_GetFlag(id) != 0) {
        return;
    }
    SaveData_SetFlag(id, 1);
}
