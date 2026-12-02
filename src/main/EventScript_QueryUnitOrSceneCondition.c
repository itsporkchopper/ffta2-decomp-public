#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 UnitRoster_FindByProperty(s32, u32);
extern s32 Unit_HasEquippedItem(s32, s32);
extern s32 EventScript_GetSceneCheckResult(void);
extern s32 Battle_CountUnitMatches(u32, s32, s32, s32);

#pragma opt_lifetimes off
s32 EventScript_QueryUnitOrSceneCondition(u32 a, s32 itemId, s32 conditionKind)
{
    s32 (*resolveSelector)(u32) = Unit_ResolveSelector;
    s32 result = 0;
    s32 h;
    s32 bb = itemId;
    s32 koOrFlag0x9Set;
    s32 fl;
    switch (conditionKind) {
    case 0:
        h = resolveSelector(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : result;
        result = 1;
        if (fl != 0) break;
        bb = 1;
        koOrFlag0x9Set = 1;
        if (Unit_TestFlagSafe(h, 1) == 0) {
            if (Unit_TestFlagSafe(h, 9) == 0) koOrFlag0x9Set = 0;
        }
        if (koOrFlag0x9Set == 0) {
            if (Unit_TestFlagSafe(h, 0xb) == 0) bb = 0;
        }
        switch (bb) { default: fl = 1; break; case 0: fl = 0; }
        if (fl != 0) break;
        if (Unit_TestFlagSafe(h, 2) == 0) result = 0;
        break;
    case 1:
        h = resolveSelector(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : result;
        if (fl != 0) { result = 0; break; }
        if (Unit_GetProperty(h, 8) & 8) result = 1;
        else result = 0;
        break;
    case 2:
        h = UnitRoster_FindByProperty(4, a & 0xff);
        if (h == 0) break;
        result = 1;
        fl = (Unit_GetProperty(h, 8) & 0x200) ? result : 0;
        if (fl != 0) result = 0;
        break;
    case 3:
        h = UnitRoster_FindByProperty(6, a & 0xff);
        if (h == 0) break;
        result = 1;
        fl = (Unit_GetProperty(h, 8) & 0x200) ? result : 0;
        if (fl != 0) result = 0;
        break;
    case 4:
        h = resolveSelector(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : result;
        if (fl != 0) { result = 0; break; }
        result = Unit_HasEquippedItem(h, bb);
        break;
    case 5:
        if (EventScript_GetSceneCheckResult() == 1) result = 1;
        break;
    case 6:
        h = (a == 1) ? 2 : 1;
        result = Battle_CountUnitMatches((u16)h & 0xff, 1, 1, 1) <= 0;
        break;
    }
    return result;
}
