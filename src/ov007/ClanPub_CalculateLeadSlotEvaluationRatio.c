#include "entry_data.h"

extern u32 ClanPub_CalculateLeadSlotEvaluationValue(u32 unit, u32 entryId);
extern u32 _ffltu(u32 a);
extern u32 _fdiv(u32 a, u32 b);
extern u16 ClanPub_GetEntryEvaluationScale(MenuEntryDefinition *entryMetadata, u8 *scaleColumn);

u32 ClanPub_CalculateLeadSlotEvaluationRatio(u32 unit, u32 entryId)
{
    u32 ratioBits;
    MenuEntryDefinition *entryDefinition;
    u16 entryEvaluationScale;
    if (unit == 0) {
        return 0;
    }
    if (entryId >= 0x200) {
        return 0;
    }
    ratioBits = _ffltu(ClanPub_CalculateLeadSlotEvaluationValue(unit, entryId));
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) {
        return 0;
    }
    entryEvaluationScale = ClanPub_GetEntryEvaluationScale(entryDefinition, 0);
    if (entryEvaluationScale != 0) {
        ratioBits = _fdiv(ratioBits, _ffltu(entryEvaluationScale));
    }
    return ratioBits;
}
