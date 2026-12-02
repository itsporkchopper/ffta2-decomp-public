#include "types.h"
extern void SaveData_ClearTileLowFlagBits(u32 x, u32 y);
extern void SaveData_OrTileFlags(u32 orMask, u32 x, u32 y);
void SaveData_SetTileLowFlagBits(u32 a, u32 x, u32 y) {
    SaveData_ClearTileLowFlagBits(x, y);
    SaveData_OrTileFlags((u8)(a & 7), x, y);
}
