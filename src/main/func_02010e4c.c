#include "types.h"
extern u16 data_0212138c;
extern void OS_Terminate(void);
void func_02010e4c(u32 a, u32 b) {
    if ((b & 0x3f) == 1) {
        data_0212138c = 1;
    } else {
        OS_Terminate();
    }
}
