#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02136bc8(void *a, void *f, s32 c);
extern void func_ov013_02135aa4(void);
extern u8 data_ov013_0213e6c0[];

s32 func_ov013_02135a60(void)
{
    s32 r;
    func_ov013_02134a04(3);
    r = func_ov013_02136bc8(data_ov013_0213e6c0, func_ov013_02135aa4, 1);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    func_ov013_02134a04(10);
    return 0;
}
