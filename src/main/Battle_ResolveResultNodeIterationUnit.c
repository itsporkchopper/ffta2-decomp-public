#pragma opt_lifetimes off
#include "battle_action.h"
extern s32 Battle_FindPositionOverrideOriginalUnit(u32 positionOverrideWorkspace, u32 replacementUnit);
extern u32 Battle_FindPositionOverrideReplacementUnit(u32 positionOverrideWorkspace, u32 originalUnit);
u32 Battle_ResolveResultNodeIterationUnit(BattleUnitResult *scanNode, BattleUnitResult *unitResultNode, u32 positionOverrideWorkspace)
{
    u32 unit;
    u32 replacementUnit;
    if (unitResultNode->deferredGroupStart) return 0;
    goto cond;
body:
    if (scanNode->deferredGroupStart) return 0;
    scanNode = scanNode->prev;
cond:
    if (scanNode != 0) goto body;
    unit = unitResultNode->unit;
    if (Battle_FindPositionOverrideOriginalUnit(positionOverrideWorkspace, unit) != 0) return unit;
    if (unitResultNode->positionOverrideOriginalUnit != 0) {
        if (Battle_FindPositionOverrideReplacementUnit(positionOverrideWorkspace, unitResultNode->positionOverrideOriginalUnit) != 0) return 0;
        return unitResultNode->positionOverrideOriginalUnit;
    }
    if ((replacementUnit = Battle_FindPositionOverrideReplacementUnit(positionOverrideWorkspace, unit)) != 0) {
        scanNode = unitResultNode->next;
        goto c1;
    l1:
        if (scanNode->unit == replacementUnit) return 0;
        scanNode = scanNode->next;
    c1:
        if (scanNode != 0) goto l1;
        scanNode = unitResultNode->prev;
        goto c2;
    l2:
        if (scanNode->unit == replacementUnit) return 0;
        scanNode = scanNode->prev;
    c2:
        if (scanNode != 0) goto l2;
        return replacementUnit;
    }
    return unitResultNode->unit;
}
