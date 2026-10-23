#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 f8; } data_02132410;
extern void *func_021143f0(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02108e84(u32 a);
extern void func_021144c8(s32 a, void *p);

void func_0210a298(u32 a)
{
    data_02132410.f8 = (u32)func_021143f0(4, 0xa30 - 4);
    func_02009594((void *)data_02132410.f8, 0, 0xa2c);
    ((u32 *)data_02132410.f8)[1] = 1;
    func_02108e84(a);
    func_021144c8(4, (void *)data_02132410.f8);
    data_02132410.f8 = 0;
}
