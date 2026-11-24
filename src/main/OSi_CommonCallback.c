#include "types.h"
extern u16 OSi_IsResetOccurred;
extern void OS_Terminate(void);
void OSi_CommonCallback(u32 a, u32 b) {
    u32 t = (b & 0x7f00) << 8 >> 16;
    if (t == 0x10) {
        OSi_IsResetOccurred = 1;
        return;
    }
    OS_Terminate();
}
