#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020672fc(s32 a);
extern void func_020adb38(void);
s32 func_02068ea4(void)
{
    func_020672fc(*(s32 *)(func_020672ec() + 0xc000 + 0x90c));
    func_020adb38();
    return 2;
}
