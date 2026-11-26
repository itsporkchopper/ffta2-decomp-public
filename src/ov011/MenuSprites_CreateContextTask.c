#include "types.h"

typedef struct {
    u8 pad0[8];
    void *w8;
} Obj;

typedef struct {
    u8 pad0[0x9db8];
    Obj *p9db8;
    Obj *p9dbc;
} Big;

extern void *gMenuSpritesHeapId;
extern Big *gMenuSpritesContext;
extern Big *MenuSprites_AllocFromHeap(s32);
extern void MenuSprites_UpdateTask(void);
extern void MenuSprites_DrawTaskAnimations(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void SpriteResource_InitCacheBlocking(void *, void *, void *, void *, void *);
extern void Mem_AllocHeap5Tail(void);
extern void Mem_AllocHeap5(void);
extern void SpriteAnim_InitManager(void *, void *);
extern Obj *Task_Create(void *, void *, s32, s32);

void MenuSprites_CreateContextTask(Obj *self) {
    Big *p;
    gMenuSpritesHeapId = self->w8;
    p = MenuSprites_AllocFromHeap(0x9dc0);
    MI_CpuFill8(p, 0, 0x9dc0);
    SpriteResource_InitCacheBlocking(p, self, MenuSprites_AllocFromHeap, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager((u8 *)p + 0x1ec + 0x3c00, p);
    p->p9db8 = Task_Create(gMenuSpritesHeapId, MenuSprites_UpdateTask, 0, 0xaa);
    p->p9db8->w8 = p;
    p->p9dbc = Task_Create(gMenuSpritesHeapId, MenuSprites_DrawTaskAnimations, 0, 0xb5);
    p->p9dbc->w8 = p;
    gMenuSpritesContext = p;
}
