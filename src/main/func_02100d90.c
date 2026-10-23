#include "types.h"

extern u8 data_02131ce0;

void func_02100d90(s32 a, s32 b)
{
    u8 v;
    if (b != 0) {
        v = 2;
    } else {
        v = 4;
    }
    data_02131ce0 = v;
}
