#include "types.h"
extern u32 File_ReadAllocated(void *a, void *b, u32 c, s32 d);
extern u32 func_0203a7b8(u32 a, u32 b, void *c);
extern u8 data_0211c4ac[];
extern u8 func_020cceb0[];
u32 func_02066934(u32 a)
{
    u32 r0;
    u32 t;
    t = File_ReadAllocated(data_0211c4ac, &r0, a, 1);
    return func_0203a7b8(t, 0x400, func_020cceb0);
}
