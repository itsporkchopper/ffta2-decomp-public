#include "types.h"
#include "script_vm.h"
extern u32 File_ReadAllocated(void *path, void *byteCountOut, u32 task, s32 allocateFromHeap5);
extern u8 gBattleSpCalcScriptPath[];
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *vmContext, u32 operationCode);
ScriptVm *BattleCalc_LoadSpCalcScriptVm(u32 task)
{
    u32 r0;
    u32 scriptData;
    scriptData = File_ReadAllocated(gBattleSpCalcScriptPath, &r0, task, 1);
    return ScriptVm_Create(scriptData, 0x400, ScriptBuiltin_DispatchGameDataOperations);
}
