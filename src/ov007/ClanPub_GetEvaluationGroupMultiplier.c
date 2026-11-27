#include "types.h"

extern u32 ClanPub_ClassifyUnitEvaluationGroupMatch(u32 a, u32 id);

u32 ClanPub_GetEvaluationGroupMultiplier(u32 a, u32 id, s32 flag)
{
    u32 r = 0;
    switch (ClanPub_ClassifyUnitEvaluationGroupMatch(a, id)) {
    case 0:
        r = 0x3f800000;
        break;
    case 1:
        if (flag != 0) {
            r = 0x3f99999a;
        } else {
            r = 0x3f8ccccd;
        }
        break;
    case 2:
        if (flag != 0) {
            r = 0x3f4ccccd;
        } else {
            r = 0x3f666666;
        }
        break;
    }
    return r;
}
