#include "types.h"

extern u32 ClanPub_CalculateBaseSlotEvaluationValue(u32 a);
extern u32 ClanPub_GetEvaluationGroupMultiplier(u32 a, u32 id, s32 flag);
extern u32 _fmul(u32 a, u32 b);
extern u32 _ffixu(u32 a);

u32 ClanPub_CalculateMemberSlotEvaluationValue(u32 a, u32 id)
{
    u32 t;
    if (a == 0) {
        return 0;
    }
    if (id >= 0x200) {
        return 0;
    }
    t = ClanPub_CalculateBaseSlotEvaluationValue(a);
    return _ffixu(_fmul(t, ClanPub_GetEvaluationGroupMultiplier(a, id, 0)));
}
