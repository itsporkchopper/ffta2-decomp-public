#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
u32 func_020bcd68(u32 a) {
    u8 *p = SaveData_GetTileFlagGridState();
    return p[a & 7];
}
