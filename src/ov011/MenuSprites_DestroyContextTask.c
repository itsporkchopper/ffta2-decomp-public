#include "types.h"

typedef struct {
    u8 pad0[0xc];
    void (*pendingQueueCallback)(s32);
} MenuSpriteDestructionTaskAccess;

typedef struct {
    u8 pad0[0x9db8];
    void *updateTask;
    void *drawTask;
} MenuSpriteTaskHandlesAccess;

extern MenuSpriteTaskHandlesAccess *gMenuSpritesContext;
extern s32 MenuSprites_IsResourceLoadQueueEmpty(void);
extern void SpriteAnim_FreeManager(void *);
extern void SpriteResource_FreeCache(void *);
extern void Task_Kill(void *);
extern void Mem_Free(void *);

void MenuSprites_DestroyContextTask(MenuSpriteDestructionTaskAccess *self) {
    s32 one = 1;
    goto cond;
body:
    self->pendingQueueCallback(one);
cond:
    if (MenuSprites_IsResourceLoadQueueEmpty() == 0) goto body;
    SpriteAnim_FreeManager((u8 *)gMenuSpritesContext + 0x1ec + 0x3c00);
    SpriteResource_FreeCache(gMenuSpritesContext);
    Task_Kill(gMenuSpritesContext->updateTask);
    Task_Kill(gMenuSpritesContext->drawTask);
    Mem_Free(gMenuSpritesContext);
    gMenuSpritesContext = 0;
}
