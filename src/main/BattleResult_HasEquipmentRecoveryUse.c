#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u32 pad[10]; u32 lo : 7; u32 equipmentRecoveryUseRecorded : 1; } BattleEquipmentRecoveryResultScanView;
s32 BattleResult_HasEquipmentRecoveryUse(BattleEquipmentRecoveryResultScanView *results, s32 resultCount)
{
    s32 resultIndex = 0;
    goto cond;
body:
    if (results[resultIndex].equipmentRecoveryUseRecorded) return 1;
    resultIndex++;
cond:
    if (resultIndex < resultCount) goto body;
    return 0;
}
#pragma opt_strength_reduction reset
