#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);

void func_ov013_02134e5c(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        func_ov013_02134a14(v);
        return;
    }
    func_ov013_02134a04(1);
}
