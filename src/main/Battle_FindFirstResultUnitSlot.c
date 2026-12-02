#include "types.h"
typedef struct UnitResultNodeView UnitResultNodeView;
extern UnitResultNodeView *Battle_GetPrimaryActionUnitList(u32 actionResultNode);
extern UnitResultNodeView *Battle_GetNextActionUnitEntry(u32 actionResultNode, UnitResultNodeView *unitResultNode);
extern u32 Battle_ResolveResultNodeIterationUnit(UnitResultNodeView *scanNode, UnitResultNodeView *unitResultNode, u32 positionOverrideWorkspace);
extern s32 Battle_FindUnitSlot(u32 unit);
extern s32 Battle_FindFirstOccupiedUnitSlot(void);
s32 Battle_FindFirstResultUnitSlot(u32 actionResultNode, u32 positionOverrideWorkspace)
{
    UnitResultNodeView *unitResultNode;
    u32 resolvedUnit;
    if (actionResultNode != 0) {
        Battle_GetPrimaryActionUnitList(actionResultNode);
        unitResultNode = Battle_GetPrimaryActionUnitList(actionResultNode);
        goto cond;
    body:
        resolvedUnit = Battle_ResolveResultNodeIterationUnit(0, unitResultNode, positionOverrideWorkspace);
        if (resolvedUnit != 0) {
            return Battle_FindUnitSlot(resolvedUnit);
        }
        unitResultNode = Battle_GetNextActionUnitEntry(actionResultNode, unitResultNode);
    cond:
        if (unitResultNode != 0) goto body;
        return -1;
    }
    return Battle_FindFirstOccupiedUnitSlot();
}
