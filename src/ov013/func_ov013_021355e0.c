#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);

void func_ov013_021355e0(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        func_ov013_02134a04(9);
        func_ov013_02134a14(*(u16 *)(a + 2));
        return;
    }
    func_ov013_02134a04(1);
}
