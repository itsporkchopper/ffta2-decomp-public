#include "types.h"

extern u8 gBattleCalcEffectOperationProgramPath[];
extern u8 gBattleCalcHitChanceProgramPath[];
extern u8 gBattleCalcTMixCalcProgramPath[];
extern u8 gBattleCalcTargetEligibilityProgramPath[];
extern u8 gBattleCalcValueQueryProgramPath[];

const u8 *gBattleCalcProgramPaths[5] = {
    gBattleCalcEffectOperationProgramPath,
    gBattleCalcHitChanceProgramPath,
    gBattleCalcTargetEligibilityProgramPath,
    gBattleCalcTMixCalcProgramPath,
    gBattleCalcValueQueryProgramPath,
};
