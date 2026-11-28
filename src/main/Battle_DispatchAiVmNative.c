#include "script_vm_native.h"
typedef struct { u8 pad[0x208]; s32 result; } AiScriptVmResultView;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const ScriptVmNativeEntry gBattleAiVmNativeDispatchTable[];
extern void *gBattleCurrentUnitAiRuntime;
extern void Battle_PushAiTileListLevel(void *);
extern void Battle_PopAiTileListLevel(void *);
extern s32 Battle_GetDirectionTowardFilteredUnitOrRandom(void *);
extern s32 Battle_GetAiAbilityEvaluationFlags(void *);
extern s32 ScriptBuiltin_DispatchGameDataOperations(AiScriptVmResultView *, u32);
s32 Battle_DispatchAiVmNative(AiScriptVmResultView *vm, u32 functionId)
{
    s32 status = ScriptVm_DispatchNativeFunction(vm, functionId, gBattleAiVmNativeDispatchTable, 0x2c);
    if (status >= 0) return status;
    switch (functionId) {
    case 5:
    case 6:
        return 2;
    case 0x545:
        Battle_PushAiTileListLevel(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x546:
        Battle_PopAiTileListLevel(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x571:
        vm->result = Battle_GetDirectionTowardFilteredUnitOrRandom(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x563:
        vm->result = Battle_GetAiAbilityEvaluationFlags(gBattleCurrentUnitAiRuntime);
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(vm, functionId);
}
