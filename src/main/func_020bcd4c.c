#include "types.h"
extern u8 *SaveData_GetTileFlagGridState(void);
void func_020bcd4c(u32 a, u8 v) {
    u8 *p = SaveData_GetTileFlagGridState();
    p[a & 7] = v;
}
