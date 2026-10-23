#include "types.h"
typedef struct { s32 f[5]; } G;
extern G data_0212ef24;
extern u8 data_0211cd4c[], data_0211cd68[], data_0211cd84[], data_0211cda0[], data_0211cdc0[];
extern s32 func_020a3f8c();
extern s32 func_0201d63c();
extern void func_02006be8();
void func_02093570(void)
{
    u8 buf[0x40];
    data_0212ef24.f[0] = func_020a3f8c(data_0211cd4c, 9, 1);
    func_02006be8(buf, data_0211cd68, func_0201d63c());
    data_0212ef24.f[1] = func_020a3f8c(buf, 9, 1);
    data_0212ef24.f[2] = func_020a3f8c(data_0211cd84, 9, 1);
    data_0212ef24.f[3] = func_020a3f8c(data_0211cda0, 9, 1);
    data_0212ef24.f[4] = func_020a3f8c(data_0211cdc0, 9, 1);
}
