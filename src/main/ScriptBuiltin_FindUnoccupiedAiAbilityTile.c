#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinFindUnoccupiedAiAbilityTileArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_FindUnoccupiedAiAbilityTile(UnitAiRuntime *, u16, s32, u8 *);
s32 ScriptBuiltin_FindUnoccupiedAiAbilityTile(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    s32 A, B;
    s32 *C, *D;
    u8 a0[2];
    u8 *r5;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindUnoccupiedAiAbilityTileArgumentFormat, &A, &B, &C, &D);
    r5 = 0;
    if (C != 0 && D != 0) r5 = a0;
    vmView->intResult = Battle_FindUnoccupiedAiAbilityTile(battleCurrentUnitAiRuntime, A, B, r5);
    if (r5 != 0) {
        *C = r5[0];
        *D = r5[1];
    }
    return 2;
}
