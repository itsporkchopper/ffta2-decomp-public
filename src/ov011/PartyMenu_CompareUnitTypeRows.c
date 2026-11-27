#include "types.h"

typedef struct {
    u32 w0;
    u16 h4;
} Rec;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
} Ent;

extern Ent *SystemData_GetUnitTypeRequirementRecord(u32);

s32 PartyMenu_CompareUnitTypeRows(Rec *a, Rec *b) {
    Ent *ea = SystemData_GetUnitTypeRequirementRecord(a->h4);
    Ent *eb = SystemData_GetUnitTypeRequirementRecord(b->h4);
    s32 d = ea->b2 - eb->b2;
    if (d == 0) {
        d = a->h4 - b->h4;
    }
    return d;
}
