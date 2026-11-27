#include "types.h"
extern u32 *func_020bca7c(void);
s32 EventScript_OpSetSecondarySaveBitFourteen(u8 *self, u8 *cmd) {
    u32 *p = func_020bca7c();
    *p |= 0x4000;
    return 0x10;
}
