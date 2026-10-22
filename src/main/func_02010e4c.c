#include "types.h"
extern u16 data_0212138c;
extern void func_02008e98(void);
void func_02010e4c(u32 a, u32 b) {
    if ((b & 0x3f) == 1) {
        data_0212138c = 1;
    } else {
        func_02008e98();
    }
}
