#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinFindAiDestinationByUnitDistanceArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_FindAiDestinationByUnitDistance(UnitAiRuntime *, s32, u8 *);
s32 ScriptBuiltin_FindAiDestinationByUnitDistance(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 *P, *Q;
    s32 X;
    u8 a0[2];
    u8 *r4;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinFindAiDestinationByUnitDistanceArgumentFormat, &X, &P, &Q);
    r4 = 0;
    if (P != 0 && Q != 0) r4 = a0;
    vmView->intResult = Battle_FindAiDestinationByUnitDistance(gBattleCurrentUnitAiRuntime[0], X, r4);
    if (r4 != 0) {
        *P = r4[0];
        *Q = r4[1];
    }
    return 2;
}
