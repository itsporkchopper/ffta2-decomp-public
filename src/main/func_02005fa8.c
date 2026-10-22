#include "types.h"
typedef struct G { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; } G;
extern G data_0211e91c;
extern u8 data_02118888[];
extern u8 data_0211888a[];
extern u8 data_0211888c[];
extern u32 func_0200437c(void);
#pragma opt_propagation off
void func_02005fa8(void)
{
    u32 i = func_0200437c();
    u32 o = i * 6;
    u32 a = *(u16 *)(data_02118888 + o);
    u32 b = *(u16 *)(data_0211888a + o);
    u32 c = *(u16 *)(data_0211888c + o);
    data_0211e91c.f14 = i;
    data_0211e91c.f4 = a << 12;
    data_0211e91c.f18 = b << 12;
    data_0211e91c.f1c = c << 12;
}
