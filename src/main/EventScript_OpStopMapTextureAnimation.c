#include "types.h"
extern void Map_ResetAndStopTextureAnimation(u32 a);
extern u32 *Map_GetSavedAnimationStateByIndex(u32 a);
s32 EventScript_OpStopMapTextureAnimation(u8 *self, u8 *p) {
    u32 *w;
    Map_ResetAndStopTextureAnimation(p[2]);
    w = Map_GetSavedAnimationStateByIndex(p[2]);
    *w = (*w & ~0x30000) | 0x100000;
    return 0x10;
}
