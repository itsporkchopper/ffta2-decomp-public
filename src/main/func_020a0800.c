#include "types.h"
extern u8 data_0212f034[];
void func_020a0800(s32 a, s32 b) {
    *(s32 *)(data_0212f034 + 4) = a;
    *(s32 *)(data_0212f034 + 8) = b;
}
