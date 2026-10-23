#include "types.h"
extern u32 func_02113fd4(u32 n);
extern void func_02009594(u32 a, u32 b, u32 c);
extern u32 data_02132eb4[];
extern u32 data_02132ef8[];
void func_02114000(u32 n)
{
    s32 i = 0;
    s32 z = 0;
    goto cond;
body:
    if (i != 3) {
        data_02132eb4[i] = z;
        data_02132ef8[i] = z;
    }
    i++;
cond:
    if (i < 0x11) goto body;
    data_02132eb4[0x15] = n;
    data_02132eb4[4] = func_02113fd4((n * 0x14 + 0x1f) & ~0x1f);
    func_02009594(data_02132eb4[4], 0, data_02132eb4[0x15] * 0x14);
}
