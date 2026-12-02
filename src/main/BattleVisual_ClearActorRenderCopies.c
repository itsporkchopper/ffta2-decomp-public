#include "types.h"

typedef struct ActorRenderCopyNodeAccess { struct ActorRenderCopyNodeAccess *next; u8 pad[0x68]; u32 unit; } ActorRenderCopyNodeAccess;
typedef struct { ActorRenderCopyNodeAccess *renderCopies; } ActorRenderCopyListAccess;

extern ActorRenderCopyNodeAccess *List_Remove(ActorRenderCopyNodeAccess *head, ActorRenderCopyNodeAccess *node);
extern void UnitActor_SetPositionSourceByUnit(u32 unit, u32 positionSource);
extern void Mem_Free(void *ptr);

void BattleVisual_ClearActorRenderCopies(ActorRenderCopyListAccess *visualState)
{
    ActorRenderCopyNodeAccess *copyNode = visualState->renderCopies;
    ActorRenderCopyNodeAccess *nextCopyNode;
    u32 noPositionSource = 0;
    goto cond;
body:
    nextCopyNode = copyNode->next;
    visualState->renderCopies = List_Remove(visualState->renderCopies, copyNode);
    UnitActor_SetPositionSourceByUnit(copyNode->unit, noPositionSource);
    Mem_Free(copyNode);
    copyNode = nextCopyNode;
cond:
    if (copyNode != 0) goto body;
}
