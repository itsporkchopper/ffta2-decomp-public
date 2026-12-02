#include "types.h"
extern void SaveData_ClearTileFlags(u32 clearMask, u32 x, u32 y);
void SaveData_ClearTileLowFlagBits(u32 x, u32 y) {
    SaveData_ClearTileFlags(7, x, y);
}
