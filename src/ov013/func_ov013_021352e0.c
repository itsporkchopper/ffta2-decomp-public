#include "types.h"

extern u32 data_ov013_0213e564;
extern u32 data_ov013_0213e560;
extern u8 data_ov013_0213e5e0[];
extern u8 data_ov013_0213e6a0[];
extern void func_ov013_02135354(void);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_021372c4(void *f, void *a, u32 b, void *c, u32 d, s32 e);

s32 func_ov013_021352e0(void)
{
    s32 r = func_ov013_021372c4(func_ov013_02135354, data_ov013_0213e5e0, (u16)data_ov013_0213e560, data_ov013_0213e6a0, (u16)data_ov013_0213e564, 1);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    return 0;
}
