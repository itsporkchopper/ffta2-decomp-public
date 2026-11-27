#include "types.h"
extern void func_020bcd00(u32 x, u32 y);
extern void SaveData_OrTileFlags(u32 m, u32 x, u32 y);
void SaveData_SetTileFlagCode(u32 a, u32 x, u32 y) {
    u8 t = a & 0xf;
    func_020bcd00(x, y);
    SaveData_OrTileFlags((u8)(t << 3), x, y);
}
