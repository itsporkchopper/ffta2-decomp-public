#include "unit_data.h"

typedef struct {
    u32 w0;
    u16 h4;
} Rec;



s32 PartyMenu_CompareUnitTypeRows(Rec *a, Rec *b) {
    UnitTypeRequirementRecord *ea = SystemData_GetUnitTypeRequirementRecord(a->h4);
    UnitTypeRequirementRecord *eb = SystemData_GetUnitTypeRequirementRecord(b->h4);
    s32 d = ea->sortOrder - eb->sortOrder;
    if (d == 0) {
        d = a->h4 - b->h4;
    }
    return d;
}
