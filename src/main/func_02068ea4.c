#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020672fc(s32 a);
extern void func_020adb38(void);
s32 func_02068ea4(void)
{
    func_020672fc(*(s32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    func_020adb38();
    return 2;
}
