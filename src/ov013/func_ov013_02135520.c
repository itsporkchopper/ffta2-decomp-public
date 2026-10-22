#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern void func_ov013_02135cc0(void);
extern s32 func_ov013_02135554(void);

void func_ov013_02135520(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        func_ov013_02134a14(v);
        func_ov013_02135cc0();
        return;
    }
    if (func_ov013_02135554() != 0) return;
    func_ov013_02134a04(9);
}
