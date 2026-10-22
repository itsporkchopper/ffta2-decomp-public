#include "types.h"

extern u32 data_ov013_0213d200;
extern u16 data_ov013_0213e57a;
extern u16 data_ov013_0213e578;
extern void func_ov013_02134b14(void);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02136e24(void *f);

s32 func_ov013_02134ab0(void)
{
    s32 r;
    if (data_ov013_0213d200 - 4 <= 2) return 1;
    r = func_ov013_02136e24(func_ov013_02134b14);
    if (r != 2) {
        func_ov013_02134a14(r);
        return 0;
    }
    data_ov013_0213e57a = 0;
    data_ov013_0213e578 = 1;
    return 1;
}
