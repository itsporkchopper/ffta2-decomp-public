#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_02008e98(void);

void func_ov013_02135a40(u8 *a)
{
    if (*(u16 *)(a + 2) != 8) return;
    func_ov013_02134a04(9);
    func_02008e98();
}
