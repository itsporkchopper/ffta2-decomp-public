#include "types.h"
extern u16 gOsReservedTimers;
void OSi_SetTimerReserved(u32 n) {
    gOsReservedTimers |= 1 << n;
}
