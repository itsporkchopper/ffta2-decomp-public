#include "types.h"

extern u16 *func_020cb3bc(void);

s32 func_0207d4b4(void) {
    switch (*func_020cb3bc()) {
    case 0xf: case 0x10: case 0x11: case 0x13: case 0x18:
        return 1;
    default:
        return 0;
    }
}
