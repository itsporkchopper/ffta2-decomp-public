#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
u32 SaveData_GetTileFlagsAtPosition(u32 x, u32 y) {
    u8 *p = SaveData_GetTileFlagGridState();
    if (x >= 0x10) return 0;
    if (y >= 0x10) return 0;
    return (p + (x + y * 16))[8];
}
