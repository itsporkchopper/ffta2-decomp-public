#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
void SaveData_OrTileFlags(u8 m, u32 x, u32 y) {
    u8 *p = SaveData_GetTileFlagGridState();
    if (x < 0x10 && y < 0x10) {
        u8 *q = p + 8;
        q[x + y * 16] |= m;
    }
}
