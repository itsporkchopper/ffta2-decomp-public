#include "types.h"
extern void SaveData_ClearTileFlags(u32 clearMask, u32 x, u32 y);
void SaveData_ClearTileFlagHighBit(u32 x, u32 y) {
    SaveData_ClearTileFlags(128, x, y);
}
