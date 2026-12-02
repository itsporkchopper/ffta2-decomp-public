#include "types.h"
extern void SaveData_ClearTileFlags(u32 clearMask, u32 x, u32 y);
void SaveData_ClearTileFlagCode(u32 x, u32 y) {
    SaveData_ClearTileFlags(120, x, y);
}
