#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_RefreshCurrentUnitStripAndWait(s32 a);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
s32 ScriptBuiltin_RefreshUnitStripAndResumeAnimations(void *vmContext, u32 functionId)
{
    Battle_RefreshCurrentUnitStripAndWait(*(s32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    MenuGraphics_EnableUnitAnimationAdvance();
    return 2;
}
