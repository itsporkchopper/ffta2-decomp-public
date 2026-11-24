#include "types.h"
extern u16 gOsReservedTimers;
void func_02008528(u32 n) {
    gOsReservedTimers |= 1 << n;
}
