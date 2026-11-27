#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_RefreshUnitOrderStripAndWait(u32);
extern void ScriptVm_PushArguments(u32, const void *);
extern u32 ScriptVm_CallFunction(u32, u32, u32);
extern s32 Battle_ActionListHasFlag400StateChangeUnit(u32);
extern void BattleVisual_RunActionListUnitEffectsWithContext(u8 *, u32);
extern const u8 gBattlePostActionScriptArgumentFormat[];
u32 Battle_RunPostActionScriptAndEffects(void)
{
    u32 r;
    Battle_RefreshUnitOrderStripAndWait(*(u32 *)(Battle_GetContext() + 0xc90c));
    ScriptVm_PushArguments(*(u32 *)(Battle_GetContext() + 0xc910), gBattlePostActionScriptArgumentFormat);
    r = ScriptVm_CallFunction(*(u32 *)(Battle_GetContext() + 0xc910), 3, 1);
    if (*(u32 *)(Battle_GetContext() + 0xc91c) != 0) {
        if (Battle_ActionListHasFlag400StateChangeUnit(*(u32 *)(Battle_GetContext() + 0xc91c)) != 0) {
            u8 *b = Battle_GetContext();
            BattleVisual_RunActionListUnitEffectsWithContext(b, *(u32 *)(Battle_GetContext() + 0xc91c));
        }
    }
    return r;
}
