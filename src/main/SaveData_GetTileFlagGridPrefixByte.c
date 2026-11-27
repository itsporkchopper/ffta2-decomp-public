#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
u32 SaveData_GetTileFlagGridPrefixByte(u32 a) {
    u8 *p = SaveData_GetTileFlagGridState();
    return p[a & 7];
}
