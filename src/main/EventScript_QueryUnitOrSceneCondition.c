#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 Unit_TestFlagSafe(s32, s32);
extern s32 UnitRoster_FindByProperty(s32, u32);
extern s32 Unit_HasEquippedItem(s32, s32);
extern s32 EventScript_GetSceneCheckResult(void);
extern s32 Battle_CountUnitMatches(u32, s32, s32, s32);

#pragma opt_lifetimes off
s32 EventScript_QueryUnitOrSceneCondition(u32 a, s32 b, s32 c)
{
    s32 (*g)(u32) = Unit_ResolveSelector;
    s32 r = 0;
    s32 h;
    s32 bb = b;
    s32 v7;
    s32 fl;
    switch (c) {
    case 0:
        h = g(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : r;
        r = 1;
        if (fl != 0) break;
        bb = 1;
        v7 = 1;
        if (Unit_TestFlagSafe(h, 1) == 0) {
            if (Unit_TestFlagSafe(h, 9) == 0) v7 = 0;
        }
        if (v7 == 0) {
            if (Unit_TestFlagSafe(h, 0xb) == 0) bb = 0;
        }
        switch (bb) { default: fl = 1; break; case 0: fl = 0; }
        if (fl != 0) break;
        if (Unit_TestFlagSafe(h, 2) == 0) r = 0;
        break;
    case 1:
        h = g(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : r;
        if (fl != 0) { r = 0; break; }
        if (Unit_GetProperty(h, 8) & 8) r = 1;
        else r = 0;
        break;
    case 2:
        h = UnitRoster_FindByProperty(4, a & 0xff);
        if (h == 0) break;
        r = 1;
        fl = (Unit_GetProperty(h, 8) & 0x200) ? r : 0;
        if (fl != 0) r = 0;
        break;
    case 3:
        h = UnitRoster_FindByProperty(6, a & 0xff);
        if (h == 0) break;
        r = 1;
        fl = (Unit_GetProperty(h, 8) & 0x200) ? r : 0;
        if (fl != 0) r = 0;
        break;
    case 4:
        h = g(a & 0xff);
        fl = (Unit_GetProperty(h, 6) == 0) ? 1 : r;
        if (fl != 0) { r = 0; break; }
        r = Unit_HasEquippedItem(h, bb);
        break;
    case 5:
        if (EventScript_GetSceneCheckResult() == 1) r = 1;
        break;
    case 6:
        h = (a == 1) ? 2 : 1;
        r = Battle_CountUnitMatches((u16)h & 0xff, 1, 1, 1) <= 0;
        break;
    }
    return r;
}
