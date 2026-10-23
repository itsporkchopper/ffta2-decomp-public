#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
typedef struct { u32 b0 : 1; } F;
extern G data_0212ef14;
extern F data_0212ef1c;
extern void *func_0201f134(s32, s32, s32, s32);
extern void func_02009594(void *, s32, s32);
void func_0209247c(void)
{
    data_0212ef14.f4 = (u32)func_0201f134(6, 0x1000, 4, 0);
    func_02009594((void *)data_0212ef14.f4, 0xff, 0x1000);
    data_0212ef14.f0 = 0;
    data_0212ef1c.b0 = 0;
}
