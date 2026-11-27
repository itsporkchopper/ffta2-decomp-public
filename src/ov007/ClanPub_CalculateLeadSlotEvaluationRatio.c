#include "types.h"

extern u32 ClanPub_CalculateLeadSlotEvaluationValue(u32 a, u32 id);
extern u32 _ffltu(u32 a);
extern u32 _fdiv(u32 a, u32 b);
extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *a, u8 *b);

u32 ClanPub_CalculateLeadSlotEvaluationRatio(u32 a, u32 id)
{
    u32 r;
    u8 *p;
    u16 t;
    if (a == 0) {
        return 0;
    }
    if (id >= 0x200) {
        return 0;
    }
    r = _ffltu(ClanPub_CalculateLeadSlotEvaluationValue(a, id));
    p = SystemData_GetMenuEntryDefinition(id);
    if (p == 0) {
        return 0;
    }
    t = ClanPub_GetEntryEvaluationScale(p, 0);
    if (t != 0) {
        r = _fdiv(r, _ffltu(t));
    }
    return r;
}
