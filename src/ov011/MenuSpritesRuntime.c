#include "types.h"

typedef struct {
    u8 unknown[8];
    u8 *context;
} MenuSpriteUpdateTaskAccess;

typedef struct {
    u8 unknown[8];
    s32 heapId;
} MenuSpriteCreationTaskAccess;

typedef struct {
    u8 unknown[0xc];
    void (*pendingQueueCallback)(s32);
} MenuSpriteDestructionTaskAccess;

typedef struct {
    u8 unknown[0x3dd0];
    s32 resourceLoadQueueStatus;
    u8 unknown3dd4[0x9db8 - 0x3dd4];
    MenuSpriteUpdateTaskAccess *updateTask;
    MenuSpriteUpdateTaskAccess *drawTask;
} MenuSpriteContext;

s32 gMenuSpritesHeapId;
MenuSpriteContext *gMenuSpritesContext;

BOOL MenuSprites_IsResourceLoadQueueEmpty(void);
extern void *Task_Create(u32 heapId, u32 entryPoint, s32 stackByteCount, s16 taskId);

extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void *MenuSprites_AllocFromHeap(s32 signedByteCount) {
    s32 allocationSize, sizeIsNonnegative, heapId;
    heapId = gMenuSpritesHeapId;
    allocationSize = signedByteCount; sizeIsNonnegative = signedByteCount < 0 ? 0 : (allocationSize = signedByteCount, 1);
    if (allocationSize < 0) allocationSize = -allocationSize;
    return Mem_AllocFromHeap(heapId, allocationSize, 4, sizeIsNonnegative);
}

extern void SpriteResource_PurgeUnusedGraphics(void *);
extern void SpriteResource_UpdateLoads(void *);
extern void SpriteAnim_UpdateAll(void *);

void MenuSprites_UpdateTask(MenuSpriteUpdateTaskAccess *task) {
    u8 *contextBytes = task->context;
    SpriteResource_PurgeUnusedGraphics(contextBytes);
    SpriteResource_UpdateLoads(contextBytes);
    SpriteAnim_UpdateAll(contextBytes + 0x1ec + 0x3c00);
}

extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern void SpriteAnim_DrawAll(void *);

void MenuSprites_DrawTaskAnimations(MenuSpriteUpdateTaskAccess *task) {
    u8 *contextBytes = task->context;
    Graphics_SetMapRelativeViewMatrix(0, 0, 0, 0);
    SpriteAnim_DrawAll(contextBytes + 0x1ec + 0x3c00);
}

extern void MI_CpuFill8(void *, s32, s32);
extern void SpriteResource_InitCacheBlocking(void *, void *, void *, void *, void *);
extern void Mem_AllocHeap5Tail(void);
extern void Mem_AllocHeap5(void);
extern void SpriteAnim_InitManager(void *, void *);

void MenuSprites_CreateContextTask(MenuSpriteCreationTaskAccess *task) {
    MenuSpriteContext *context;
    gMenuSpritesHeapId = task->heapId;
    context = MenuSprites_AllocFromHeap(0x9dc0);
    MI_CpuFill8(context, 0, 0x9dc0);
    SpriteResource_InitCacheBlocking(context, task, MenuSprites_AllocFromHeap, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager((u8 *)context + 0x1ec + 0x3c00, context);
    context->updateTask = Task_Create(gMenuSpritesHeapId, (u32)MenuSprites_UpdateTask, 0, 0xaa);
    context->updateTask->context = (u8 *)context;
    context->drawTask = Task_Create(gMenuSpritesHeapId, (u32)MenuSprites_DrawTaskAnimations, 0, 0xb5);
    context->drawTask->context = (u8 *)context;
    gMenuSpritesContext = context;
}

extern void SpriteAnim_FreeManager(void *);
extern void SpriteResource_FreeCache(void *);
extern void Task_Kill(void *);
extern void Mem_Free(void *);

void MenuSprites_DestroyContextTask(MenuSpriteDestructionTaskAccess *task) {
    s32 one = 1;
    goto cond;
body:
    task->pendingQueueCallback(one);
cond:
    if (MenuSprites_IsResourceLoadQueueEmpty() == 0) goto body;
    SpriteAnim_FreeManager((u8 *)gMenuSpritesContext + 0x1ec + 0x3c00);
    SpriteResource_FreeCache(gMenuSpritesContext);
    Task_Kill(gMenuSpritesContext->updateTask);
    Task_Kill(gMenuSpritesContext->drawTask);
    Mem_Free(gMenuSpritesContext);
    gMenuSpritesContext = 0;
}

void MenuSprites_StartContextCreationTask(s32 heapId) {
    MenuSpriteCreationTaskAccess *task;
    gMenuSpritesContext = 0;
    task = Task_Create(heapId, (u32)MenuSprites_CreateContextTask, 0x1000, 0xa8);
    task->heapId = heapId;
}

BOOL MenuSprites_HasContext(void) {
    return gMenuSpritesContext != 0;
}

BOOL MenuSprites_IsContextMissing(void) {
    return gMenuSpritesContext == 0;
}

void *MenuSprites_StartContextDestructionTask(void) {
    return Task_Create(gMenuSpritesHeapId, (u32)MenuSprites_DestroyContextTask, 0x2000, 0xa8);
}

BOOL MenuSprites_IsResourceLoadQueueEmpty(void) {
    return gMenuSpritesContext->resourceLoadQueueStatus == 0;
}

void *MenuSprites_GetAnimationManager(void) {
    return (u8 *)gMenuSpritesContext + 0x1ec + 0x3c00;
}
