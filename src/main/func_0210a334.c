#include "types.h"

extern struct { u32 f0; u32 f4_unused; u32 f8; } data_02132410;
extern void *func_021143f0(s32 a, s32 b);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_02108e84(u32 a);
extern void func_021144c8(s32 a, void *p);
extern void func_02106b80(u32 a, s32 b);
extern void func_02106ae0(u32 a, s32 b);

void func_0210a334(u32 a)
{
    func_02106b80(a, 1);
    data_02132410.f8 = (u32)func_021143f0(4, 0xa30 - 4);
    func_02009594((void *)data_02132410.f8, 0, 0xa2c);
    ((u32 *)data_02132410.f8)[1] = 2;
    func_02108e84(a);
    func_021144c8(4, (void *)data_02132410.f8);
    data_02132410.f8 = 0;
    func_02106ae0(a, 1);
}
