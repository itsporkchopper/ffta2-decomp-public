#include "types.h"

typedef struct UnitLinkKeyAccess { u32 pad[4]; u32 unit; } UnitLinkKeyAccess;

extern u32 Battle_GetPrimaryActionUnitList(void *a);
extern u32 Battle_GetNextActionUnitEntry(void *a, void *b);
extern u32 Battle_GetAlternateActionUnitList(void *a);

UnitLinkKeyAccess *BattleVisual_FindUnitLink(void *actionContext, u32 unit, s32 skip) {
    s32 i = 0;
    UnitLinkKeyAccess *link = (UnitLinkKeyAccess *)Battle_GetPrimaryActionUnitList(actionContext);
    goto cond;
body:
    if (i >= skip) {
        if (link->unit == unit) return link;
    }
    link = (UnitLinkKeyAccess *)Battle_GetNextActionUnitEntry(actionContext, link);
    i++;
cond:
    if (link != 0) goto body;
    if (skip != 0) {
        return BattleVisual_FindUnitLink(actionContext, unit, 0);
    }
    link = (UnitLinkKeyAccess *)Battle_GetAlternateActionUnitList(actionContext);
    if (link != 0) {
        if (link->unit == unit) return link;
    }
    return 0;
}
