#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_DecayArrowCardsRepeated(s32 n)
{
    s32 i = 0;
    goto cond;
body:
    BattleVisual_DecayArrowCardInstances(&Battle_GetContext()->arrowCards);
    i++;
cond:
    if (i < n) goto body;
}
