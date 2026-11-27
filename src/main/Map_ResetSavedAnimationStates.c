#include "types.h"
typedef struct { u32 pad : 19; u32 f : 1; } W;
extern u8 *func_020bca7c(void);
extern W *Map_GetSavedAnimationStateByIndex(s32 i);
extern void MI_CpuFill8(void *, u32, u32);
void Map_ResetSavedAnimationStates(void) {
    s32 i;
    MI_CpuFill8(func_020bca7c() + 0x14d0, 0, 0x100);
    i = 0;
    goto cond;
body:
    Map_GetSavedAnimationStateByIndex(i)->f = 1;
    i++;
cond:
    if (i < 0x40) goto body;
}
