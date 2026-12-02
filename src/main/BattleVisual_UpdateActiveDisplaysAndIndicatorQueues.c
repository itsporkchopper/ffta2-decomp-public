#include "types.h"
typedef struct ActiveIndicatorDisplayPrefixView { struct ActiveIndicatorDisplayPrefixView *next; u8 p[0x10]; float animationTime; float animationEndTime; float animationTimeStep; } ActiveIndicatorDisplayPrefixView;
typedef struct { u8 p[0x6ac]; ActiveIndicatorDisplayPrefixView *activeDisplays; } G;
extern void BattleVisual_ReleaseActiveDisplayNode(G *, ActiveIndicatorDisplayPrefixView *);
extern void BattleVisual_ProcessIndicatorQueues(G *);
void BattleVisual_UpdateActiveDisplaysAndIndicatorQueues(G *displayContext)
{
    ActiveIndicatorDisplayPrefixView *activeDisplay = displayContext->activeDisplays;
    goto cond;
body:
    if (activeDisplay->animationTime < activeDisplay->animationEndTime) activeDisplay->animationTime = activeDisplay->animationTime + activeDisplay->animationTimeStep;
    else BattleVisual_ReleaseActiveDisplayNode(displayContext, activeDisplay);
    activeDisplay = activeDisplay->next;
cond:
    if (activeDisplay != 0) goto body;
    BattleVisual_ProcessIndicatorQueues(displayContext);
}
