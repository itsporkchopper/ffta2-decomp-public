#include "battle_context.h"
#include "map_projection.h"

void BattleVisual_AppendProjectedArrowCard(BattleArrowCards *arrowCards, s32 worldX, s32 worldHeight, s32 worldZ, u32 alpha, u16 rotation, u8 orientationIndex)
{
    BattleArrowCard *card;
    s32 i;
    s16 worldPosition[3];

    if (arrowCards->cardCount + 1 > BATTLE_ARROW_CARD_COUNT) return;
    worldPosition[1] = (s16)worldHeight;
    worldPosition[2] = (s16)worldZ;
    worldPosition[0] = (s16)worldX;
    card = &arrowCards->cards[arrowCards->cardCount];
    Map_ProjectWorldPositionVector(card->projectedPosition, worldPosition);
    i = 0;
    goto cond;
body:
    if (card->drawZ == arrowCards->cards[i].drawZ) {
        card->drawZ++;
        i = 0;
    }
    i++;
cond:
    if (i < arrowCards->cardCount) goto body;
    arrowCards->cardCount++;
    card->rotation = rotation;
#ifdef __MWERKS__
    /* Preserve the byte load from the ARM9 alpha argument word. */
    card->alpha = *(const u8 *)&alpha;
#else
    card->alpha = (u8)alpha;
#endif
    card->frameId = orientationIndex;
}
