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

extern void *data_ov011_02143dfc;
extern Big *data_ov011_02143df8;
extern Big *func_ov011_02143900(s32);
extern void MenuSprites_UpdateTask(void);
extern void func_ov011_02143958(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void SpriteResource_InitCacheBlocking(void *, void *, void *, void *, void *);
extern void Mem_AllocHeap5Tail(void);
extern void Mem_AllocHeap5(void);
extern void SpriteAnim_InitManager(void *, void *);
extern Obj *Task_Create(void *, void *, s32, s32);

void func_ov011_02143984(Obj *self) {
    Big *p;
    data_ov011_02143dfc = self->w8;
    p = func_ov011_02143900(0x9dc0);
    MI_CpuFill8(p, 0, 0x9dc0);
    SpriteResource_InitCacheBlocking(p, self, func_ov011_02143900, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager((u8 *)p + 0x1ec + 0x3c00, p);
    p->p9db8 = Task_Create(data_ov011_02143dfc, MenuSprites_UpdateTask, 0, 0xaa);
    p->p9db8->w8 = p;
    p->p9dbc = Task_Create(data_ov011_02143dfc, func_ov011_02143958, 0, 0xb5);
    p->p9dbc->w8 = p;
    data_ov011_02143df8 = p;
}
