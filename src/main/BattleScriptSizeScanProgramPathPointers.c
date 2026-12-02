#include "types.h"

extern u8 gBattleCalcEffectOperationProgramPath[];
extern u8 gBattleCalcHitChanceProgramPath[];
extern u8 gBattleCalcTMixCalcProgramPath[];
extern u8 gBattleCalcTargetEligibilityProgramPath[];
extern u8 gBattleCalcValueQueryProgramPath[];
extern u8 gBattleScriptSizeScanProgramPath0[];
extern u8 gBattleScriptSizeScanProgramPath1[];
extern u8 gBattleScriptSizeScanProgramPath2[];

const u8 *gBattleScriptProgramPathTable[3] = {
    gBattleScriptSizeScanProgramPath0,
    gBattleScriptSizeScanProgramPath1,
    gBattleScriptSizeScanProgramPath2,
};
