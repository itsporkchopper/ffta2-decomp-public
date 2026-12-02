#include "types.h"

// linker-alias: gBattleCalcHitChanceProgramPath gBattleCalcEffectOperationProgramPath 0x18 .data
// linker-alias: gBattleCalcTargetEligibilityProgramPath gBattleCalcEffectOperationProgramPath 0x30 .data
// linker-alias: gBattleCalcTMixCalcProgramPath gBattleCalcEffectOperationProgramPath 0x48 .data
// linker-alias: gBattleCalcValueQueryProgramPath gBattleCalcEffectOperationProgramPath 0x64 .data

u8 gBattleCalcEffectOperationProgramPath[124] =
    "battle/calc/e_calc.sbn" "\0\0"
    "battle/calc/h_calc.sbn" "\0\0"
    "battle/calc/t_calc.sbn" "\0\0"
    "battle/calc/t_mix_calc.sbn" "\0\0"
    "battle/calc/v_calc.sbn";
