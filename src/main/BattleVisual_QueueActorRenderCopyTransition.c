#include "types.h"

typedef struct { u8 pad[0x64]; u8 f64[8]; u32 unit; u8 savedFacing; u8 transitionCounter; } RenderCopyTransitionAccess;
typedef struct { u8 pad[0x1c]; u32 f1c; } Q;
typedef struct { u8 pad[0xc]; Q *f0c; u8 *f10; u8 *battleContext; } BattleVisualTransitionAccess;

extern s32 Ability_UsesTargetModeFour(u32 v);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
extern s32 Dir_FromDelta(s32 a, s32 b);
extern void Dir_GetDelta(u32 a, s8 *b, s8 *c);
extern RenderCopyTransitionAccess *BattleVisual_FindActorRenderCopyByUnit(BattleVisualTransitionAccess *o, u32 v);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void UnitActor_QueuePairedFadeTransition(void *a, u32 b, u32 c, void *d, u32 e, u32 f, u32 g);

#pragma opt_propagation off
void BattleVisual_QueueActorRenderCopyTransition(BattleVisualTransitionAccess *visualContext, u32 referenceUnit, u32 referenceActorUnit, u32 copiedActorUnit, u32 flag, u8 dir) {
    struct { u8 c4[4]; s8 directionDelta[2]; } w;
    s32 facing;
    RenderCopyTransitionAccess *copyNode;
    u32 referenceActor, copiedActor;

    if (Ability_UsesTargetModeFour((u16)visualContext->f0c->f1c)) {
        Unit_GetTilePosition(referenceUnit, &w.c4[3], &w.c4[2]);
        Unit_GetTilePosition(referenceActorUnit, &w.c4[1], &w.c4[0]);
        w.c4[3] = Unit_GetBattleSlotProperty(referenceUnit, 0x2e);
        w.c4[2] = Unit_GetBattleSlotProperty(referenceUnit, 0x2f);
        w.directionDelta[1] = w.c4[3] - w.c4[1];
        w.directionDelta[0] = w.c4[2] - w.c4[0];
        facing = Dir_FromDelta(w.directionDelta[1], w.directionDelta[0]);
    } else {
        Dir_GetDelta(dir, &w.directionDelta[1], &w.directionDelta[0]);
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
    referenceActor = UnitActor_FindByUnit(visualContext->battleContext + 0x1b8 + 0x9c00, referenceActorUnit);
    copiedActor = UnitActor_FindByUnit(visualContext->battleContext + 0x1b8 + 0x9c00, copiedActorUnit);
    UnitActor_QueuePairedFadeTransition(visualContext->battleContext + 0x1b8 + 0x9c00, referenceActor, copiedActor, copyNode->f64, copyNode->savedFacing, facing, flag);
}
