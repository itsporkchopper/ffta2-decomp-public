#include "types.h"
extern s32 EventScript_QueryUnitOrSceneCondition(u16 a, u16 b, u32 c);
s32 EventScript_OpBranchOnUnitOrSceneCondition(u8 *self, u8 *p) {
    if (EventScript_QueryUnitOrSceneCondition(p[2] | (p[3] << 8), p[4] | (p[5] << 8), p[6]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(p[7] | (p[8] << 8));
    }
    return 0x10;
}
