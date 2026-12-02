#include "types.h"

// linker-alias: gBattleScriptSizeScanProgramPath1 gBattleScriptSizeScanProgramPath0 0x18 .data
// linker-alias: gBattleScriptSizeScanProgramPath2 gBattleScriptSizeScanProgramPath0 0x30 .data

u8 gBattleScriptSizeScanProgramPath0[68] =
    "battle/atprocess.sbn" "\0\0\0\0"
    "battle/btlprocess.sbn" "\0\0\0"
    "battle/dspproc.sbn";
