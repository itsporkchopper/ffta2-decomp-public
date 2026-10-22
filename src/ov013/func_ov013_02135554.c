#include "types.h"

extern void func_ov013_0213558c(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern void func_ov013_02135ca4(void);
extern s32 func_ov013_0213706c(void *f, s32 a);

s32 func_ov013_02135554(void)
{
    s32 r;
    func_ov013_02134a04(3);
    r = func_ov013_0213706c(func_ov013_0213558c, 0);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    func_ov013_02135ca4();
    return 0;
}
