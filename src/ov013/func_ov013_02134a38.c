#include "types.h"

extern u8 data_ov013_0213e580[];
extern void func_ov013_02134a78(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02136c9c(void *f, void *d);

s32 func_ov013_02134a38(void)
{
    s32 r;
    func_ov013_02134a04(3);
    r = func_ov013_02136c9c(func_ov013_02134a78, data_ov013_0213e580);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    func_ov013_02134a04(9);
    return 0;
}
