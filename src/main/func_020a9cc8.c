#include "types.h"
extern struct { u16 h0; u16 h2; u8 b4 : 1; } data_021301ec;
s32 func_020a9cc8(void)
{
    if (data_021301ec.b4 == 1) return 1;
    return 0;
}
