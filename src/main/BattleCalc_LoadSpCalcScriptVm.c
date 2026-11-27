#include "types.h"
extern u32 File_ReadAllocated(void *a, void *b, u32 c, s32 d);
extern u32 ScriptVm_Create(u32 a, u32 b, void *c);
extern u8 gBattleSpCalcScriptPath[];
extern u8 ScriptBuiltin_DispatchGameDataOperations[];
u32 BattleCalc_LoadSpCalcScriptVm(u32 a)
{
    u32 r0;
    u32 t;
    t = File_ReadAllocated(gBattleSpCalcScriptPath, &r0, a, 1);
    return ScriptVm_Create(t, 0x400, ScriptBuiltin_DispatchGameDataOperations);
}
