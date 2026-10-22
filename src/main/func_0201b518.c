#include "types.h"

extern void func_02009ae4(u32 a);

void func_0201b518(u8 **p)
{
    if (p[0] == 0) {
        return;
    }
    func_02009ae4(p[0][0x3c]);
}
