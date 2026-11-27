#include "types.h"
extern void Map_ApplySavedAnimationStates(void);
extern void Map_AreSavedAnimationWaitsSatisfied(void);
extern void Map_SetQuadGroupVisibleAndSaveState(u32 a, u32 b);
s32 EventScript_OpSetQuadVisibilityOrWaitSavedAnimations(u8 *self, u8 *p) {
    if (p[2] == 0xff) {
        Map_ApplySavedAnimationStates();
        *(void **)(self + 0x1c) = (void *)Map_AreSavedAnimationWaitsSatisfied;
        return 0x15;
    }
    Map_SetQuadGroupVisibleAndSaveState(p[2], p[3] != 0);
    return 0x10;
}
