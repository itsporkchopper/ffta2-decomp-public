#include "types.h"

extern s32 func_ov013_021355b0(void);
extern void func_ov013_02134a04(s32 a);

void func_ov013_02135ca4(void)
{
    if (func_ov013_021355b0() != 0) return;
    func_ov013_02134a04(10);
}
