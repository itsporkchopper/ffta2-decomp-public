#include "types.h"

extern u8 data_0212ef60;
extern s32 func_02084a98(s32 a);
extern void func_02084af8(s32 a, s32 b, s32 c);
extern s32 func_02084a08(void);
extern s32 func_020bd260(void);
extern void func_020af900(u16 a);
extern s32 func_020afa64(void);
extern void func_02084d38(s32 a);

s32 func_0209570c(void)
{
    switch (data_0212ef60) {
    case 0:
        if (func_02084a98(0xf) == 0) {
            func_02084af8(5, 0xf, 1);
            data_0212ef60 = 1;
        } else {
            data_0212ef60 = 2;
        }
        break;
    case 1:
        if (func_02084a08() != 0) {
            data_0212ef60 = 2;
        }
        break;
    case 2:
        func_020af900(func_020bd260() + 0x298 + 0x3800);
        data_0212ef60 = 3;
        break;
    case 3:
        if (func_020afa64() == 2) {
            func_02084d38(0xf);
            data_0212ef60 = 4;
            return 1;
        }
        break;
    }
    return 0;
}
