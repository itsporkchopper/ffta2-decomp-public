#include "types.h"

// linker-alias: gBattleMenuFirstRememberedChoiceDisplayRow gBattleMenuFirstRememberedChoiceValue 0x2 .bss
// linker-alias: gBattleMenuFirstRememberedChoiceDisplayRowResetGap gBattleMenuFirstRememberedChoiceValue 0x3 .bss
// linker-alias: gBattleMenuSecondRememberedChoiceValue gBattleMenuFirstRememberedChoiceValue 0x4 .bss
// linker-alias: gBattleMenuSecondRememberedChoiceDisplayRow gBattleMenuFirstRememberedChoiceValue 0x6 .bss
// linker-alias: gBattleMenuRememberedChoiceResetSuffix gBattleMenuFirstRememberedChoiceValue 0x7 .bss
u8 gBattleMenuFirstRememberedChoiceValue[0x34];
