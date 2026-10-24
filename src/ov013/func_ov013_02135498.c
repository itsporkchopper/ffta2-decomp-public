#pragma opt_propagation off
#include "types.h"

extern u32 data_ov013_0213d200;
extern u8 data_ov013_0213d220[];
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02138074(void *a);
extern s32 func_ov013_021354f0(void);

s32 func_ov013_02135498(void)
{
    s32 r;
    if (data_ov013_0213d200 != 6) return 0;
    func_ov013_02134a04(3);
    r = func_ov013_02138074(data_ov013_0213d220);
    if (r != 0) {
        func_ov013_02134a14(r);
        return 0;
    }
    r = func_ov013_021354f0() == 0 ? 0 : (r = 0, 1);
    return r;
}
