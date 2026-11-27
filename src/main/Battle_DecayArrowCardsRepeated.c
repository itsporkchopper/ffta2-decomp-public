#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleVisual_DecayArrowCardInstances(u8 *);
void Battle_DecayArrowCardsRepeated(s32 n)
{
    s32 i = 0;
    goto cond;
body:
    BattleVisual_DecayArrowCardInstances(Battle_GetContext() + 0xc5e0);
    i++;
cond:
    if (i < n) goto body;
}
