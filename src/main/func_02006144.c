#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern s32 data_0211b984;
extern void func_020091fc(s32 h);
extern void func_02003cd4(u32 a);
void func_02006144(void)
{
    if (data_0211b984 != -1) {
        func_020091fc(data_0211b984);
    }
    func_02003cd4(data_0211e91c.f14);
    data_0211e91c.f1c = 0;
    data_0211e91c.f18 = 0;
    data_0211e91c.f4 = 0;
    data_0211e91c.f14 = 0;
}
