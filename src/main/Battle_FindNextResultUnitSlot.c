#include "types.h"
#pragma opt_lifetimes off
typedef struct UnitResultNodeView UnitResultNodeView;
extern UnitResultNodeView *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern UnitResultNodeView *Battle_GetNextActionUnitEntry(u32 actionResultNode, UnitResultNodeView *unitResultNode);
extern u32 Battle_ResolveResultNodeIterationUnit(UnitResultNodeView *scanNode, UnitResultNodeView *unitResultNode, u32 positionOverrideWorkspace);
extern s32 Battle_FindUnitSlot(u32 unit);
extern u32 Battle_GetUnitTableEntry(u32 i);
extern s32 Battle_FindNextOccupiedUnitSlot(u32 i);
s32 Battle_FindNextResultUnitSlot(u32 actionResultNode, u32 currentUnitSlot, u32 positionOverrideWorkspace)
{
    u32 unitTableEntry;
    UnitResultNodeView *unitResultNode;
    UnitResultNodeView *previousResultNode;
    UnitResultNodeView *followingResultNode;
    u32 resolvedUnit;
    if (actionResultNode != 0) {
        unitTableEntry = Battle_GetUnitTableEntry(currentUnitSlot);
        previousResultNode = 0;
        unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
        goto cond;
    body:
        resolvedUnit = Battle_ResolveResultNodeIterationUnit(previousResultNode, unitResultNode, positionOverrideWorkspace);
        if (resolvedUnit != 0 && resolvedUnit == unitTableEntry) {
            previousResultNode = unitResultNode;
            followingResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
            goto cond2;
        body2:
            resolvedUnit = Battle_ResolveResultNodeIterationUnit(previousResultNode, followingResultNode, positionOverrideWorkspace);
            if (resolvedUnit != 0) {
                return Battle_FindUnitSlot(resolvedUnit);
            }
            previousResultNode = followingResultNode;
            followingResultNode = Battle_GetNextActionUnitEntry(actionResultNode, followingResultNode);
        cond2:
            if (followingResultNode != 0) goto body2;
            if (followingResultNode == 0) return -1;
        }
        previousResultNode = unitResultNode;
        unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
    cond:
        if (unitResultNode != 0) goto body;
        return -1;
    }
    return Battle_FindNextOccupiedUnitSlot(currentUnitSlot);
}
