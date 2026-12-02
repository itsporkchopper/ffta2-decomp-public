#include "battle_context.h"

typedef struct { u8 pad[0x64]; u8 savedPositions[8]; u32 unit; u8 savedFacing; u8 transitionCounter; } RenderCopyTransitionAccess;
#include "battle_action.h"
typedef struct { u8 pad[0xc]; BattleActionResult *actionContext; u8 *f10; BattleContext *battleContext; } BattleVisualTransitionAccess;

extern s32 Ability_UsesTargetModeFour(u32 abilityId);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void Dir_GetDelta(u32 direction, s8 *x, s8 *y);
extern RenderCopyTransitionAccess *BattleVisual_FindActorRenderCopyByUnit(BattleVisualTransitionAccess *copyCursor, u32 unit);
extern u32 UnitActor_FindByUnit(void *actorManager, u32 unit);
extern void UnitActor_QueuePairedFadeTransition(void *manager, u32 referenceActor, u32 secondaryActor, void *savedSecondaryPosition, u32 finalFacing, u32 initialFacing, u32 fadeIn);

#pragma opt_propagation off
void BattleVisual_QueueActorRenderCopyTransition(BattleVisualTransitionAccess *visualContext, u32 referenceUnit, u32 referenceActorUnit, u32 copiedActorUnit, u32 flag, u8 direction) {
    struct { u8 tileCoordinates[4]; s8 directionDelta[2]; } w;
    s32 facing;
    RenderCopyTransitionAccess *copyNode;
    u32 referenceActor, copiedActor;

    if (Ability_UsesTargetModeFour((u16)visualContext->actionContext->descriptor.abilityId)) {
        Unit_GetTilePosition(referenceUnit, &w.tileCoordinates[3], &w.tileCoordinates[2]);
        Unit_GetTilePosition(referenceActorUnit, &w.tileCoordinates[1], &w.tileCoordinates[0]);
        w.tileCoordinates[3] = Unit_GetBattleSlotProperty(referenceUnit, 0x2e);
        w.tileCoordinates[2] = Unit_GetBattleSlotProperty(referenceUnit, 0x2f);
        w.directionDelta[1] = w.tileCoordinates[3] - w.tileCoordinates[1];
        w.directionDelta[0] = w.tileCoordinates[2] - w.tileCoordinates[0];
        facing = Dir_FromDelta(w.directionDelta[1], w.directionDelta[0]);
    } else {
        Dir_GetDelta(direction, &w.directionDelta[1], &w.directionDelta[0]);
        w.directionDelta[1] *= -1;
        w.directionDelta[0] *= -1;
        facing = Dir_FromDelta(w.directionDelta[1], w.directionDelta[0]);
    }
    copyNode = BattleVisual_FindActorRenderCopyByUnit(visualContext, copiedActorUnit);
    if (copyNode == 0) return;
    if (flag != 0) {
        if (copyNode->transitionCounter == 0) goto go;
        return;
    }
    if (copyNode->transitionCounter < 1) return;
go:
    copyNode->transitionCounter = ((volatile RenderCopyTransitionAccess *)copyNode)->transitionCounter + 1;
    referenceActor = UnitActor_FindByUnit((u8 *)&visualContext->battleContext->actorManager, referenceActorUnit);
    copiedActor = UnitActor_FindByUnit((u8 *)&visualContext->battleContext->actorManager, copiedActorUnit);
    UnitActor_QueuePairedFadeTransition((u8 *)&visualContext->battleContext->actorManager, referenceActor, copiedActor, copyNode->savedPositions, copyNode->savedFacing, facing, flag);
}
