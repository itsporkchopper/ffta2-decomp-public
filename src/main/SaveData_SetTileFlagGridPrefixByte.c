#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
void SaveData_SetTileFlagGridPrefixByte(u32 a, u8 v) {
    u8 *p = SaveData_GetTileFlagGridState();
    p[a & 7] = v;
}
