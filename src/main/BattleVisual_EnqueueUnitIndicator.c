#include "types.h"
typedef struct ActiveIndicatorEnqueueView { struct ActiveIndicatorEnqueueView *next; u8 p[0x10]; float animationTime; float animationEndTime; u8 p2[0x14]; u8 displayKey; } ActiveIndicatorEnqueueView;
typedef struct BattleIndicatorQueueEntry { struct BattleIndicatorQueueEntry *next; u32 previousEntryAddress; u32 inUseCount; u32 indicatorKind; u8 indicatorKindByte, animationVariantId; u16 numericValue; s16 startDelayCountdown; u8 displayKey; u8 p17; u16 positionXBits, positionYBits, f1c; } BattleIndicatorQueueEntry;
typedef struct { u8 p[0x6ac]; ActiveIndicatorEnqueueView *activeDisplays; BattleIndicatorQueueEntry *numericIndicatorQueue; BattleIndicatorQueueEntry *resourceIndicatorQueue; } IndicatorEnqueueContextPrefixView;
extern BattleIndicatorQueueEntry *BattleVisual_AcquireIndicatorQueueEntry(IndicatorEnqueueContextPrefixView *);
extern BattleIndicatorQueueEntry *List_Append(BattleIndicatorQueueEntry *, BattleIndicatorQueueEntry *);
extern s32 abs(s32);
#pragma opt_propagation off
typedef struct { u16 positionXBits, positionYBits; } IndicatorPositionPairBits;
void BattleVisual_EnqueueUnitIndicator(IndicatorEnqueueContextPrefixView *displayContext, u16 *positionWords, u32 numericValue, u32 indicatorKind, u8 animationVariantId, u8 displayKey)
{
    BattleIndicatorQueueEntry *queueEntry;
    BattleIndicatorQueueEntry *queuedEntry;
    u32 matchingQueuedIndicatorCount;
    ActiveIndicatorEnqueueView *activeDisplay;
    s32 activeDisplayDelay;
    queueEntry = BattleVisual_AcquireIndicatorQueueEntry(displayContext);
    *(IndicatorPositionPairBits *)&queueEntry->positionXBits = *(IndicatorPositionPairBits *)positionWords;
    queueEntry->f1c = positionWords[2];
    queueEntry->animationVariantId = animationVariantId;
    queueEntry->indicatorKindByte = indicatorKind;
    queueEntry->startDelayCountdown = matchingQueuedIndicatorCount = 0;
    queueEntry->numericValue = numericValue;
    queueEntry->displayKey = displayKey;
    queueEntry->indicatorKind = indicatorKind;
    queueEntry->inUseCount = queueEntry->inUseCount + 1;
    if (indicatorKind <= 1) {
        displayContext->numericIndicatorQueue = List_Append(displayContext->numericIndicatorQueue, queueEntry);
        return;
    }
    activeDisplay = displayContext->activeDisplays;
    goto c1;
b1:
    if (activeDisplay->displayKey == displayKey) {
        if (activeDisplay->animationEndTime - activeDisplay->animationTime <= 0) activeDisplayDelay = 0;
        else activeDisplayDelay = abs((s32)(activeDisplay->animationEndTime / (activeDisplay->animationEndTime - activeDisplay->animationTime)) >> 2);
        if (activeDisplayDelay > queueEntry->startDelayCountdown) queueEntry->startDelayCountdown = activeDisplayDelay;
    }
    activeDisplay = activeDisplay->next;
c1:
    if (activeDisplay != 0) goto b1;
    queuedEntry = displayContext->resourceIndicatorQueue;
    goto c2;
b2:
    if (queuedEntry->displayKey == displayKey) {
        if ((s32)queuedEntry->indicatorKind >= 2) matchingQueuedIndicatorCount++;
    }
    queuedEntry = queuedEntry->next;
c2:
    if (queuedEntry != 0) goto b2;
    if (matchingQueuedIndicatorCount != 0) {
        s32 queuedDisplayDelay = matchingQueuedIndicatorCount * 16 + (matchingQueuedIndicatorCount - 1) * 8;
        if (queueEntry->startDelayCountdown < queuedDisplayDelay) queueEntry->startDelayCountdown = queuedDisplayDelay;
    }
    displayContext->resourceIndicatorQueue = List_Append(displayContext->resourceIndicatorQueue, queueEntry);
}
