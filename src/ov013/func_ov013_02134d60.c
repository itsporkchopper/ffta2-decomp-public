#include "types.h"

extern u8 data_ov013_0213d220[];
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02138058(void *a, s32 b);

s32 func_ov013_02134d60(void)
{
    s32 r;
    func_ov013_02134a04(6);
    r = func_ov013_02138058(data_ov013_0213d220, 0xd);
    if (r == 0) return 1;
    func_ov013_02134a14(r);
    return 0;
}
