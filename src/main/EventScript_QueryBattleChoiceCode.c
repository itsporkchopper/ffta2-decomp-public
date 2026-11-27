#include "types.h"

extern void BattleMenu_CopyChoiceResult(void *);

s32 EventScript_QueryBattleChoiceCode(void)
{
    s32 b[4];
    BattleMenu_CopyChoiceResult(b);
    return b[0];
}
