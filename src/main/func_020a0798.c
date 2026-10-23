#include "types.h"
extern u8 data_0212f014[];
extern void func_020904b4(s32 a);
void func_020a0798(u32 v) {
    data_0212f014[0] = v;
    if (v == 0 || v == 3) {
        func_020904b4(0);
    } else {
        func_020904b4(1);
    }
}
