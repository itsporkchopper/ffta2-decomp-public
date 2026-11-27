#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020672fc(s32 a);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
s32 func_02068ea4(void)
{
    func_020672fc(*(s32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    MenuGraphics_EnableUnitAnimationAdvance();
    return 2;
}
