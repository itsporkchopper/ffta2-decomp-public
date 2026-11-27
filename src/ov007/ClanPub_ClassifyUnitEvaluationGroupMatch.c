#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern BOOL ClanPub_UnitMatchesEvaluationGroup(u32 a, u32 key);

u32 ClanPub_ClassifyUnitEvaluationGroupMatch(u32 a, u32 id)
{
    u8 *p = SystemData_GetMenuEntryDefinition(id);
    if (p == 0) {
        return 4;
    }
    if (a == 0) {
        return 4;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(a, p[0x2f])) {
        return 1;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(a, p[0x30])) {
        return 1;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(a, p[0x31])) {
        return 2;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(a, p[0x32])) {
        return 2;
    }
    return 0;
}
