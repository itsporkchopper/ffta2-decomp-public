#include "types.h"

extern s32 data_0212eacc;

u32 func_020860d4(u32 size)
{
    if (size > 0x8000 || data_0212eacc != 0) {
        return 0;
    }
    data_0212eacc = 1;
    return 0x6898000;
}
