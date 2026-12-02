#pragma opt_lifetimes off
#include "types.h"
typedef struct BattleIndicatorQueueEntry { struct BattleIndicatorQueueEntry *next; u32 previousEntryAddress; u32 inUseCount; s32 indicatorKind; u8 indicatorKindByte, animationVariantId; u16 numericValue; s16 startDelayCountdown; u8 displayKey; u8 p17; u16 positionX, positionY, f1c; } BattleIndicatorQueueEntry;
typedef struct ActiveIndicatorDisplayPrefixView { struct ActiveIndicatorDisplayPrefixView *next; u8 p[8]; s32 displayKind; u32 displayInstanceAddress; float animationTime; float animationEndTime; float animationTimeStep; } ActiveIndicatorDisplayPrefixView;
typedef struct { u8 p[0x20]; s16 positionX, positionY, f24; u8 p26[0xa]; u8 displayKey; } NumericIndicatorPositionPrefixView;
typedef struct { u8 p[0x6ac]; ActiveIndicatorDisplayPrefixView *activeDisplays; BattleIndicatorQueueEntry *numericIndicatorQueue; BattleIndicatorQueueEntry *resourceIndicatorQueue; u8 p2[0x26]; s16 resourceSpacingCountdown; } IndicatorQueueContextPrefixView;
extern u32 BattleVisual_FindUnusedDisplayInstanceSlot(IndicatorQueueContextPrefixView *);
extern void *BattleVisual_FindActiveNumericDisplayByKey(IndicatorQueueContextPrefixView *, u32);
extern void *BattleVisual_FindActiveNegativeKindDisplayByKey(IndicatorQueueContextPrefixView *, u32);
extern void BattleVisual_CalculateDisplayOverlapOffset(IndicatorQueueContextPrefixView *, void *, u32, s16 *);
extern NumericIndicatorPositionPrefixView *BattleVisual_CreateNumericDisplayInstance(IndicatorQueueContextPrefixView *, u32, u32, u32);
extern BOOL BattleVisual_CreatePositionedResourceDisplay(IndicatorQueueContextPrefixView *, u32, void *, u32);
extern BattleIndicatorQueueEntry *List_Remove(BattleIndicatorQueueEntry *, BattleIndicatorQueueEntry *);
typedef struct { u16 positionX, positionY; } IndicatorPositionPairBits;
void BattleVisual_ProcessIndicatorQueues(IndicatorQueueContextPrefixView *displayContext)
{
    s16 overlapOffset[3];
    u32 zero;
    u32 z2;
    u32 one;
    s16 *overlapOffsetOut;
    BattleIndicatorQueueEntry *queueEntry;
    NumericIndicatorPositionPrefixView *createdNumericDisplay;
    float eligibleDisplayOrdinal;
    float targetAnimationTimeStep;
    float animationTimeStepIncrement;
    ActiveIndicatorDisplayPrefixView *activeDisplay;
    zero = 0;
    queueEntry = displayContext->numericIndicatorQueue;
    overlapOffsetOut = overlapOffset;
    one = 1;
    goto c0;
b0:
    if (BattleVisual_FindUnusedDisplayInstanceSlot(displayContext) != 0) {
        if (BattleVisual_FindActiveNumericDisplayByKey(displayContext, queueEntry->displayKey) == 0) {
            BattleVisual_CalculateDisplayOverlapOffset(displayContext, &queueEntry->positionX, queueEntry->displayKey, overlapOffsetOut);
            createdNumericDisplay = BattleVisual_CreateNumericDisplayInstance(displayContext, queueEntry->numericValue, (queueEntry->indicatorKindByte == 1) ? one : zero, queueEntry->animationVariantId);
            if (createdNumericDisplay != 0) {
                createdNumericDisplay->displayKey = queueEntry->displayKey;
                *(IndicatorPositionPairBits *)&createdNumericDisplay->positionX = *(IndicatorPositionPairBits *)&queueEntry->positionX;
                createdNumericDisplay->f24 = queueEntry->f1c;
                createdNumericDisplay->positionX = createdNumericDisplay->positionX + overlapOffset[0];
                createdNumericDisplay->positionY = createdNumericDisplay->positionY + overlapOffset[1];
                queueEntry->inUseCount = 0;
                displayContext->numericIndicatorQueue = List_Remove(displayContext->numericIndicatorQueue, queueEntry);
            }
        }
    }
    queueEntry = queueEntry->next;
c0:
    if (queueEntry != 0) goto b0;
    if (displayContext->resourceSpacingCountdown > 0) displayContext->resourceSpacingCountdown = displayContext->resourceSpacingCountdown - 1;
    if (displayContext->resourceIndicatorQueue == 0) displayContext->resourceSpacingCountdown = 0;
    zero = 0;
    queueEntry = displayContext->resourceIndicatorQueue;
    goto c1;
b1:
    {
        BattleIndicatorQueueEntry *nextQueueEntry = queueEntry->next;
        if (queueEntry->startDelayCountdown > 0) {
            queueEntry->startDelayCountdown = queueEntry->startDelayCountdown - 1;
        } else if ((queueEntry->indicatorKind >= 2 && displayContext->resourceSpacingCountdown > 0)) {
        } else if (BattleVisual_FindActiveNegativeKindDisplayByKey(displayContext, queueEntry->displayKey) != 0) {
        } else if (BattleVisual_CreatePositionedResourceDisplay(displayContext, queueEntry->indicatorKindByte, &queueEntry->positionX, queueEntry->displayKey) != 0) {
            queueEntry->inUseCount = zero;
            displayContext->resourceIndicatorQueue = List_Remove(displayContext->resourceIndicatorQueue, queueEntry);
            if (queueEntry->indicatorKind >= 2) {
                if (queueEntry->next != 0) {
                    if (queueEntry->next->displayKey == queueEntry->displayKey) displayContext->resourceSpacingCountdown = 30;
                }
            }
        }
        queueEntry = nextQueueEntry;
    }
c1:
    if (queueEntry != 0) goto b1;
    activeDisplay = displayContext->activeDisplays;
    eligibleDisplayOrdinal = 0.0f;
    goto c2;
b2:
    if (activeDisplay->animationTime < activeDisplay->animationEndTime) {
        if (activeDisplay->displayKind != 3 && activeDisplay->displayKind != 6) {
            if (activeDisplay->displayKind >= 2) targetAnimationTimeStep = 0.016666668f + 0.07083334f * (eligibleDisplayOrdinal / 2.0f);
            else targetAnimationTimeStep = 0.016666668f + 0.033333335f * (eligibleDisplayOrdinal / 2.0f);
            if (targetAnimationTimeStep > activeDisplay->animationTimeStep) {
                animationTimeStepIncrement = (targetAnimationTimeStep - activeDisplay->animationTimeStep) / 4.0f;
                if (animationTimeStepIncrement < 0.0016666667f) animationTimeStepIncrement = 0.0016666667f;
                activeDisplay->animationTimeStep = activeDisplay->animationTimeStep + animationTimeStepIncrement;
                if (targetAnimationTimeStep < activeDisplay->animationTimeStep) activeDisplay->animationTimeStep = targetAnimationTimeStep;
            }
            eligibleDisplayOrdinal += 1.0f;
        }
    }
    activeDisplay = activeDisplay->next;
c2:
    if (activeDisplay != 0) goto b2;
}
