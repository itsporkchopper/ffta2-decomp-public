#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_RefreshCurrentUnitStripAndWait(s32 yieldContext);
extern void MenuGraphics_EnableUnitAnimationAdvance(void);
s32 ScriptBuiltin_RefreshUnitStripAndResumeAnimations(void *vmContext, u32 functionId)
{
    Battle_RefreshCurrentUnitStripAndWait((s32)Battle_GetContext()->task);
    MenuGraphics_EnableUnitAnimationAdvance();
    return 2;
}
