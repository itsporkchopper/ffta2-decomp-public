#include "types.h"

extern void func_ov013_02134e04(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02137468(void *f);

s32 func_ov013_02134dd4(void)
{
    s32 r;
    func_ov013_02134a04(3);
    r = func_ov013_02137468(func_ov013_02134e04);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    return 0;
}
