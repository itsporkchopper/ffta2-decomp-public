#include "types.h"
typedef struct { s32 f[8]; u16 h20; } G;
extern G data_0212ef38;
u32 func_02093bb8(void)
{
    u32 r = data_0212ef38.h20;
    if (r == 0 || r == 0xffff) r = 0;
    return r;
}
