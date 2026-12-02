#include "battle_context.h"

extern void SpriteFrame_DrawUnscaled(s32 *frameSet, u32 frameId, s32 drawX, s32 drawY, s32 drawZ, s32 flags, s32 e, s32 polygonId, u32 alpha, s32 usePieceDepth, s32 i, u32 j, s32 k);

void BattleVisual_DrawArrowCardInstances(BattleArrowCards *arrowCards)
{
    u16 i;
    s32 polygonId = 0x3f;

    if (arrowCards->frame == 0) return;
    i = 0;
    goto cond;
body:
    {
        BattleArrowCard *card = &arrowCards->cards[i];
        SpriteFrame_DrawUnscaled(arrowCards->frame, card->frameId, card->drawX, card->drawY, card->drawZ, 1, 0, polygonId, card->alpha, 0, 0, card->rotation, 0);
        polygonId--;
        if (polygonId < 0x20) polygonId = 0x3f;
        i++;
    }
cond:
    if (i < arrowCards->cardCount) goto body;
}
