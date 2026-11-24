#include "types.h"
extern u16 data_0211ed2c;
extern void OS_Terminate(void);
void func_02008c18(u32 a, u32 b) {
    u32 t = (b & 0x7f00) << 8 >> 16;
    if (t == 0x10) {
        data_0211ed2c = 1;
        return;
    }
    OS_Terminate();
}
