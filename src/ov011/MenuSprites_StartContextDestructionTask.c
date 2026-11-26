#include "types.h"

extern s32 gMenuSpritesHeapId;
extern void MenuSprites_DestroyContextTask(void);
extern void *Task_Create(s32, void *, s32, s32);

void *MenuSprites_StartContextDestructionTask(void) {
    return Task_Create(gMenuSpritesHeapId, MenuSprites_DestroyContextTask, 0x2000, 0xa8);
}
