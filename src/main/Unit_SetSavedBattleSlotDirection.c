#include "types.h"
extern u8 *func_020bca7c(void);
void Unit_SetSavedBattleSlotDirection(u32 i, u8 v) {
    u8 *p = func_020bca7c() + 0x15d8;
    if (i >= 0x12) i = 0x11;
    p[i] = v;
}
