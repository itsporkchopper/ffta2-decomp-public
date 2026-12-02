#include "types.h"
extern void SaveData_ClearTileFlagCode(u32 x, u32 y);
extern void SaveData_OrTileFlags(u32 orMask, u32 x, u32 y);
void SaveData_SetTileFlagCode(u32 a, u32 x, u32 y) {
    u8 t = a & 0xf;
    SaveData_ClearTileFlagCode(x, y);
    SaveData_OrTileFlags((u8)(t << 3), x, y);
}
