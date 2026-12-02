#include "battle_context.h"
#include "battle_action.h"

typedef struct { u8 pad[0x10]; SpriteInstance instance; u16 savedWorldX; u16 savedWorldHeight; u16 savedWorldZ; u8 pad3[2]; u32 unit; u8 facing; } RenderCopyNodeAccess;
typedef struct { u16 x, height, z; } PositionTriple;
typedef struct { void *renderCopies; u8 pad[0x10]; BattleContext *battleContext; } BattleVisualCopyListAccess;

extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *z);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *z, BattleUnitResult *unitResultNode);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void UnitActor_PreloadAnimationsForPairedFade(void *manager, u32 actor);
extern RenderCopyNodeAccess *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UnitActor_CopyRenderInstanceByUnit(u32 unit, void *outInstance);
extern void UnitActor_GetWorldPositionByUnit(u32 unit, u16 *worldXOut, u16 *worldHeightOut, u16 *worldZOut);
extern u8 Unit_GetDirection(u32 a);
extern void UnitActor_SetPositionSourceByUnit(u32 unit, void *positionSource);
extern u32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void Dir_GetDelta(u32 direction, s8 *x, s8 *y);
extern void *List_Append(void *a, void *node);

void BattleVisual_CreateActorRenderCopies(BattleVisualCopyListAccess *visualContext, BattleActionResult *unitLinkContext) {
    u8 tileCoordinates[4];
    s8 directionDelta[2];
    BattleUnitResult *link;
    RenderCopyNodeAccess *renderCopyNode;
    u32 facing;
    void *r2;
    if (unitLinkContext->actingUnit == 0) return;
    Unit_GetTilePosition(unitLinkContext->actingUnit, &tileCoordinates[3], &tileCoordinates[2]);
    link = Battle_GetPrimaryActionUnitList(unitLinkContext);
    goto cond;
body:
    if (link->positionOverrideOriginalUnit != 0) {
        UnitActor_PreloadAnimationsForPairedFade((u8 *)&visualContext->battleContext->actorManager, UnitActor_FindByUnit((u8 *)&visualContext->battleContext->actorManager, link->unit));
        renderCopyNode = Mem_AllocHeap5Tail(0x74);
        MI_CpuFill8(renderCopyNode, 0, 0x74);
        UnitActor_CopyRenderInstanceByUnit(link->positionOverrideOriginalUnit, &renderCopyNode->instance);
        *(PositionTriple *)&renderCopyNode->savedWorldX = *(PositionTriple *)&renderCopyNode->instance.worldX;
        UnitActor_GetWorldPositionByUnit(link->unit, &renderCopyNode->savedWorldX, &renderCopyNode->savedWorldHeight, &renderCopyNode->savedWorldZ);
        renderCopyNode->facing = Unit_GetDirection(link->unit);
        renderCopyNode->unit = link->unit;
        UnitActor_SetPositionSourceByUnit(link->unit, &renderCopyNode->instance);
        Unit_GetTilePosition(link->positionOverrideOriginalUnit, &tileCoordinates[1], &tileCoordinates[0]);
        facing = Dir_FromDelta((s16)(tileCoordinates[3] - tileCoordinates[1]), (s16)(tileCoordinates[3] - tileCoordinates[0]));
        Dir_GetDelta(facing, &directionDelta[1], &directionDelta[0]);
        renderCopyNode->instance.worldX += directionDelta[1] * 8;
        renderCopyNode->instance.worldZ += directionDelta[0] * 8;
        visualContext->renderCopies = List_Append(visualContext->renderCopies, renderCopyNode);
    }
    link = Battle_GetNextActionUnitEntry(unitLinkContext, link);
cond:
    if (link != 0) goto body;
}
