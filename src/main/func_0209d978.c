#include "types.h"
extern s32 func_02098f2c(s32 a);
s32 func_0209d978(u8 *self) {
    if (func_02098f2c(1) != 0) {
        *(volatile s32 *)(self + 8) = 1;
        return 0x12;
    }
    return 0x10;
}
