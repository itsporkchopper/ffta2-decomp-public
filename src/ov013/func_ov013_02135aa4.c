#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02136734(void *f);
extern void func_ov013_02135a40(void);

void func_ov013_02135aa4(u8 *a)
{
    s32 r;
    r = *(u16 *)(a + 2);
    if (r != 0) {
        func_ov013_02134a14(r);
        func_ov013_02134a04(10);
        return;
    }
    r = func_ov013_02136734(func_ov013_02135a40);
    if (r != 0) {
        func_ov013_02134a14(r);
        func_ov013_02134a04(10);
        return;
    }
    func_ov013_02134a04(1);
}
