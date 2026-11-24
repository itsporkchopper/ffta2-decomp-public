#include "types.h"
extern void func_020a24f8(s32);
extern void func_020a2738(s32);
extern void Mem_Free(void *);
void SpriteFrame_FreeRuntime(s32 *frameSet)
{
    if (frameSet == 0) return;
    if (frameSet[1] != -1) func_020a24f8(frameSet[1]);
    if (frameSet[2] != -1) func_020a2738(frameSet[2]);
    Mem_Free(frameSet);
}
