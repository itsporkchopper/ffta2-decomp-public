#include "types.h"

extern u32 data_ov013_0213d200;
extern u8 data_ov013_0213e4a0[];
extern void func_ov013_021351fc(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_02136fa0(void *f, void *d, s32 a, s32 b, s32 c);

s32 func_ov013_02135198(void)
{
    s32 r;
    if (data_ov013_0213d200 != 4 && data_ov013_0213d200 != 6 && data_ov013_0213d200 != 5) goto go;
    return 1;
go:
    func_ov013_02134a04(3);
    r = func_ov013_02136fa0(func_ov013_021351fc, data_ov013_0213e4a0, 0, 1, 0);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    return 0;
}
