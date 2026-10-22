#include "types.h"

extern u32 data_ov013_0213d200;
extern u32 data_ov013_0213e564;
extern u32 data_ov013_0213e560;
extern u8 data_ov013_0213e5e0[];
extern u8 data_ov013_0213e6a0[];
extern void func_ov013_02134c74(void);
extern void func_ov013_02134a04(s32 a);
extern void func_ov013_02134a14(s32 a);
extern s32 func_ov013_021372c4(void *f, void *a, u32 b, void *c, u32 d, s32 e);

s32 func_ov013_02134bd4(void)
{
    s32 r;
    if (data_ov013_0213d200 != 4 && data_ov013_0213d200 != 6 && data_ov013_0213d200 != 5) goto go;
    return 1;
go:
    func_ov013_02134a04(4);
    r = func_ov013_021372c4(func_ov013_02134c74, data_ov013_0213e5e0, (u16)data_ov013_0213e560, data_ov013_0213e6a0, (u16)data_ov013_0213e564, 1);
    if (r == 2) return 1;
    func_ov013_02134a14(r);
    return 0;
}
