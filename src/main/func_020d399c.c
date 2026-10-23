#include "types.h"
typedef struct { u8 b0; u8 b1; u8 f0 : 1; u8 f1 : 1; } F;
typedef struct { u32 a, b, c, d, e; } G;
extern F data_02128340;
extern G data_021315cc;
extern u8 *func_020672ec(void);
extern void func_0205ec30(u8 *, s32);
extern u32 func_0205d828(u8 *, u32);
void func_020d399c(u32 a, u32 b, u32 c)
{
    u8 *p = func_020672ec();
    if (data_02128340.f0 == 1) {
        func_0205ec30(func_020672ec() + 0x1b8 + 0x9c00, 1);
        data_02128340.f1 = 0;
        return;
    }
    data_021315cc.a = 1;
    data_021315cc.b = a;
    data_021315cc.c = func_0205d828(p + 0x1b8 + 0x9c00, a);
    data_021315cc.d = b;
    data_021315cc.e = c;
}
