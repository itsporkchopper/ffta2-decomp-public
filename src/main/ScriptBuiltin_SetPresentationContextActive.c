#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinSetPresentationContextActiveArgumentFormat[];
extern void BattleVisual_BeginPresentationContext(s32, s32, s32);
extern void BattleVisual_EndPresentationContext(s32, s32, s32, s32, s32);
s32 ScriptBuiltin_SetPresentationContextActive(void *vmContext, u32 functionId)
{
    s32 a, active;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetPresentationContextActiveArgumentFormat, &active);
    if (active != 0) {
        BattleVisual_BeginPresentationContext((s32)Battle_GetContext(), 0, (s32)Battle_GetContext()->task);
    } else {
        BattleVisual_EndPresentationContext((s32)Battle_GetContext(), (s32)Battle_GetContext()->task, 0, 0, 0);
    }
    return 2;
}
