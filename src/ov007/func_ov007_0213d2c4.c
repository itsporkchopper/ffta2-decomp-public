#include "types.h"
extern u8 func_ov007_0213bc58(u32 a);
void func_ov007_0213d2c4(u8 *a, u8 *b)
{
    if (a == 0 || b == 0) return;
    b[0] = a[0x88];
    b[1] = func_ov007_0213bc58(*(u32 *)(a + 0xec));
}
