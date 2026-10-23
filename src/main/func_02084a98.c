#include "types.h"
typedef struct { u8 pad[8]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } E;
extern E data_0212e4e8[];
extern s32 func_02084844();
s32 func_02084a98(s32 x)
{
    E *e = &data_0212e4e8[func_02084844((u16)(x * 1000))];
    if (e->f8 != 0 || e->f14 != 0) return 1;
    if (e->f8 == 0 && e->f10 == 0 && e->f14 == 0 && e->f1c == 0) return 0;
    return 2;
}
