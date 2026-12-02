#include "types.h"

// linker-alias: gBattleNaUnitAnimTablePath gBattleAtProcessPath 0x18 .data
// linker-alias: gBattleNaSplashPath gBattleAtProcessPath 0x34 .data
// linker-alias: gBattleNaShadowPath gBattleAtProcessPath 0x48 .data
// linker-alias: gBattleNaXLShadowPath gBattleAtProcessPath 0x5c .data

u8 gBattleAtProcessPath[112] =
    "battle/atprocess.sbn" "\0\0\0\0"
    "char/NaUnitAnimTable.bin" "\0\0\0\0"
    "char/NaSplash.bin" "\0\0\0"
    "char/NaShadow.bin" "\0\0\0"
    "char/NaXLShadow.bin";
