#include "types.h"

extern void BattleMenu_CopyChoiceResult(void *);

s32 EventScript_QueryBattleChoiceSixParameter(void)
{
    s32 choiceResult[4];
    s32 choiceResultArgument;
    BattleMenu_CopyChoiceResult(choiceResult);
    choiceResultArgument = choiceResult[1];
    if (choiceResult[0] != 0x10000006) choiceResultArgument = 0;
    return choiceResultArgument;
}
