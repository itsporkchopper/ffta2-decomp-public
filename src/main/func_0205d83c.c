#include "types.h"
extern u32 func_020b5424(void *a, s32 b);
void func_0205d83c(u8 *o, u8 *a, u8 *b)
{
    *a = func_020b5424(*(void **)(o + 0xc), 0x2e);
    *b = func_020b5424(*(void **)(o + 0xc), 0x2f);
}
