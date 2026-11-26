#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 heapId;
} MenuSpriteCreationTaskAccess;

extern s32 gMenuSpritesContext;
extern void MenuSprites_CreateContextTask(void);
extern MenuSpriteCreationTaskAccess *Task_Create(s32, void *, s32, s32);

void MenuSprites_StartContextCreationTask(s32 heapId) {
    MenuSpriteCreationTaskAccess *task;
    gMenuSpritesContext = 0;
    task = Task_Create(heapId, MenuSprites_CreateContextTask, 0x1000, 0xa8);
    task->heapId = heapId;
}
