#include "types.h"

extern void func_ov013_02134a04(s32 a);

void func_ov013_02135614(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        func_ov013_02134a04(10);
        return;
    }
    func_ov013_02134a04(0);
}
