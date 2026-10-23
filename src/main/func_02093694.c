#include "types.h"
typedef struct { s32 f[5]; } G;
extern G data_0212ef24;
extern u8 data_0211cde0[];
extern s32 func_020a3f8c();
extern s32 func_0201d63c();
extern void func_02006be8();
extern void func_0201f188();
void func_02093694(void)
{
    u8 buf[0x40];
    if (data_0212ef24.f[1] != 0) {
        func_0201f188();
        data_0212ef24.f[1] = 0;
    }
    func_02006be8(buf, data_0211cde0, func_0201d63c());
    data_0212ef24.f[1] = func_020a3f8c(buf, 9, 0);
}
