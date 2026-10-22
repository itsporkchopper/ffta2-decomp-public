#include "types.h"

extern u32 data_021277f0[];
extern u8 data_021277e7;

extern void func_02009b4c(u32 a, u32 b, u32 c, u32 d);
extern void func_02009c10(u32 a, u32 b);
extern void func_0200c470(u32 *h);

void func_02020928(void)
{
    u32 b;
    func_02009b4c(3, 0, 1, 0);
    func_02009c10(3, 0);
    b = 0;
    data_021277e7 = b;
    if (data_021277f0[3] & 0x10) b = 1;
    if (b != 0) {
        func_0200c470(data_021277f0);
    }
}
