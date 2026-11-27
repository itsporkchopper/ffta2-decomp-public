#include "types.h"

typedef struct { u8 pad[0x10]; u32 unit; u32 renderSourceUnit; } LinkedUnitAccess;
typedef struct { u8 pad[0x10]; u8 renderCopyPrefix[0x14]; s16 worldX; s16 worldHeight; s16 worldZ; u8 pad2[0x3a]; u16 savedWorldX; u16 savedWorldHeight; u16 savedWorldZ; u8 pad3[2]; u32 unit; u8 facing; } RenderCopyNodeAccess;
typedef struct { u16 x, height, z; } PositionTriple;
typedef struct { void *renderCopies; u8 pad[0x10]; u8 *battleContext; } BattleVisualCopyListAccess;
typedef struct { u8 pad[0x38]; u32 unit; } UnitLinkContextAccess;

extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern LinkedUnitAccess *Battle_GetPrimaryActionUnitList(UnitLinkContextAccess *z);
extern LinkedUnitAccess *Battle_GetNextActionUnitEntry(UnitLinkContextAccess *z, LinkedUnitAccess *e);
extern u32 UnitActor_FindByUnit(void *a, u32 b);
extern void UnitActor_PreloadAnimationsForPairedFade(void *a, u32 b);
extern RenderCopyNodeAccess *Mem_AllocHeap5Tail(u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UnitActor_CopyRenderInstanceByUnit(u32 a, void *b);
extern void UnitActor_GetWorldPositionByUnit(u32 a, u16 *b, u16 *c, u16 *d);
extern u8 Unit_GetDirection(u32 a);
extern void UnitActor_SetPositionSourceByUnit(u32 a, void *b);
extern u32 Dir_FromDelta(s32 a, s32 b);
extern void Dir_GetDelta(u32 a, s8 *b, s8 *c);
extern void *List_Append(void *a, void *b);

void BattleVisual_CreateActorRenderCopies(BattleVisualCopyListAccess *visualContext, UnitLinkContextAccess *unitLinkContext) {
    u8 tileCoordinates[4];
    s8 directionDelta[2];
    LinkedUnitAccess *link;
    RenderCopyNodeAccess *renderCopyNode;
    u32 facing;
    void *r2;
    if (unitLinkContext->unit == 0) return;
    Unit_GetTilePosition(unitLinkContext->unit, &tileCoordinates[3], &tileCoordinates[2]);
    link = Battle_GetPrimaryActionUnitList(unitLinkContext);
    goto cond;
body:
    if (link->renderSourceUnit != 0) {
        UnitActor_PreloadAnimationsForPairedFade(visualContext->battleContext + 0x1b8 + 0x9c00, UnitActor_FindByUnit(visualContext->battleContext + 0x1b8 + 0x9c00, link->unit));
        renderCopyNode = Mem_AllocHeap5Tail(0x74);
        MI_CpuFill8(renderCopyNode, 0, 0x74);
        UnitActor_CopyRenderInstanceByUnit(link->renderSourceUnit, renderCopyNode->renderCopyPrefix);
        *(PositionTriple *)&renderCopyNode->savedWorldX = *(PositionTriple *)&renderCopyNode->worldX;
        UnitActor_GetWorldPositionByUnit(link->unit, &renderCopyNode->savedWorldX, &renderCopyNode->savedWorldHeight, &renderCopyNode->savedWorldZ);
        renderCopyNode->facing = Unit_GetDirection(link->unit);
        renderCopyNode->unit = link->unit;
        UnitActor_SetPositionSourceByUnit(link->unit, renderCopyNode->renderCopyPrefix);
        Unit_GetTilePosition(link->renderSourceUnit, &tileCoordinates[1], &tileCoordinates[0]);
        facing = Dir_FromDelta((s16)(tileCoordinates[3] - tileCoordinates[1]), (s16)(tileCoordinates[3] - tileCoordinates[0]));
        Dir_GetDelta(facing, &directionDelta[1], &directionDelta[0]);
        renderCopyNode->worldX += directionDelta[1] << 3;
        renderCopyNode->worldZ += directionDelta[0] << 3;
        visualContext->renderCopies = List_Append(visualContext->renderCopies, renderCopyNode);
    }
    link = Battle_GetNextActionUnitEntry(unitLinkContext, link);
cond:
    if (link != 0) goto body;
}
