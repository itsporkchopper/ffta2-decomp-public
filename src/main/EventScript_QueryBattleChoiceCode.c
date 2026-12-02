#include "types.h"

extern void BattleMenu_CopyChoiceResult(void *);

s32 EventScript_QueryBattleChoiceCode(void)
{
    s32 choiceResult[4];
    BattleMenu_CopyChoiceResult(choiceResult);
    return choiceResult[0];
}
