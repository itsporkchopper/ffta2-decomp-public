#include "types.h"
extern void SaveData_ClearTileFlags(u32 m, u32 x, u32 y);
void func_020bcc68(u32 x, u32 y) {
    SaveData_ClearTileFlags(128, x, y);
}
