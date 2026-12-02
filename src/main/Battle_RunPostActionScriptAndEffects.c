#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_RefreshUnitOrderStripAndWait(u32);
extern s32 Battle_ActionListHasFlag400StateChangeUnit(u32);
extern void BattleVisual_RunActionListUnitEffectsWithContext(u8 *, u32);
extern const u8 gBattlePostActionScriptArgumentFormat[];
u32 Battle_RunPostActionScriptAndEffects(void)
{
    u32 postActionScriptResult;
    Battle_RefreshUnitOrderStripAndWait((u32)Battle_GetContext()->task);
    ScriptVm_PushArguments(Battle_GetContext()->battleScriptVm, gBattlePostActionScriptArgumentFormat);
    postActionScriptResult = ScriptVm_CallFunction(Battle_GetContext()->battleScriptVm, 3, 1);
    if (Battle_GetContext()->currentActionList != 0) {
        if (Battle_ActionListHasFlag400StateChangeUnit(Battle_GetContext()->currentActionList) != 0) {
            u8 *battleContext = (u8 *)Battle_GetContext();
            BattleVisual_RunActionListUnitEffectsWithContext(battleContext, Battle_GetContext()->currentActionList);
        }
    }
    return postActionScriptResult;
}
