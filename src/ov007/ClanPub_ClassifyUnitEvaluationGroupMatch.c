#include "entry_data.h"

extern BOOL ClanPub_UnitMatchesEvaluationGroup(u32 unit, u32 key);

u32 ClanPub_ClassifyUnitEvaluationGroupMatch(u32 unit, u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 4;
    }
    if (unit == 0) {
        return 4;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(unit, entryDefinition->evaluationGroupIds[0])) {
        return 1;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(unit, entryDefinition->evaluationGroupIds[1])) {
        return 1;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(unit, entryDefinition->evaluationGroupIds[2])) {
        return 2;
    }
    if (ClanPub_UnitMatchesEvaluationGroup(unit, entryDefinition->evaluationGroupIds[3])) {
        return 2;
    }
    return 0;
}
