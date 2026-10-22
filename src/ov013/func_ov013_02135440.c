#include "types.h"

extern u32 data_ov013_0213d200;
extern u8 data_ov013_0213d220[];
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02138058(void *a, s32 b);

s32 func_ov013_02135440(void)
{
    s32 r;
    if (data_ov013_0213d200 == 6) return 1;
    if (data_ov013_0213d200 != 4) return 0;
    func_ov013_02134a04(6);
    r = func_ov013_02138058(data_ov013_0213d220, 0xd);
    if (r == 0) return 1;
    func_ov013_02134a14(r);
    return 0;
}
