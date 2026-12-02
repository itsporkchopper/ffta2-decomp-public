#include "battle_context.h"

extern void MI_CpuCopy8(void *src, void *dst, u32 n);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void BattleVisual_DecayArrowCardInstances(BattleArrowCards *arrowCards)
{
    s32 i = 0;
    goto c1;
b1:
    {
        BattleArrowCard *card = &arrowCards->cards[i];
        i++;
        if (card->alpha != 0) card->alpha--;
    }
c1:
    if (i < arrowCards->cardCount) goto b1;
    i = 0;
    goto c2;
b2:
    {
        BattleArrowCard *card = &arrowCards->cards[i];
        if (card->alpha != 0) { i++; goto c2; }
        if (arrowCards->cardCount - i != 0) MI_CpuCopy8(card + 1, card, (arrowCards->cardCount - i) * sizeof(*card));
        arrowCards->cardCount--;
    }
c2:
    if (i < arrowCards->cardCount) goto b2;
}
