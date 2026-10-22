#include "types.h"

extern void func_ov013_02134a04(s32 a);
extern s32 func_ov013_02136c5c(void *f);
extern void func_ov013_02135614(void);

s32 func_ov013_02135d7c(void)
{
    func_ov013_02134a04(3);
    if (func_ov013_02136c5c(func_ov013_02135614) == 2) return 1;
    func_ov013_02134a04(9);
    return 0;
}
