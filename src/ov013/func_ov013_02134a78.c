#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02134ab0(void);

void func_ov013_02134a78(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        func_ov013_02134a14(*(u16 *)(a + 2));
        func_ov013_02134a04(9);
        return;
    }
    if (func_ov013_02134ab0() != 0) return;
    func_ov013_02134a04(9);
}
