#include "types.h"

extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02134e34(void);
extern void func_ov013_02135ca4(void);

void func_ov013_02134e04(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        func_ov013_02134a14(v);
        func_ov013_02135ca4();
        return;
    }
    if (func_ov013_02134e34() != 0) return;
    func_ov013_02135ca4();
}
