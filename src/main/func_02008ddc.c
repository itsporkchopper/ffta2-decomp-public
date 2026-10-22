#include "types.h"
extern u32 data_0211ed30;
extern u16 data_0211ed34[];
void func_02008ddc(void) {
    s32 i;
    data_0211ed30 = 0;
    for (i = 0; i < 9; i++) {
        data_0211ed34[i] = 0;
    }
}
