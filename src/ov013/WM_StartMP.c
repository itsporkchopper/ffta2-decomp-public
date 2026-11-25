#include "types.h"

typedef struct { u32 f0; u16 f4; u16 f6; u32 f8; u32 fc; } T;

extern void MIi_CpuClear32(s32 v, void *dst, u32 n);
extern s32 func_ov013_02137154(s32 a, u32 b, s32 c, u32 d, u16 e, void *f);

s32 func_ov013_021372c4(s32 a, u32 b, s32 c, u32 d, u16 e, u16 f)
{
    T t;

    MIi_CpuClear32(0, &t, 0x10);
    t.f0 = 3;
    t.f4 = f;
    t.f6 = f;
    return func_ov013_02137154(a, b, c, d, e, &t);
}
