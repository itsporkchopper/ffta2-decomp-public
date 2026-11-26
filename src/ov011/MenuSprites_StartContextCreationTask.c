#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
} Obj;

extern s32 gMenuSpritesContext;
extern void MenuSprites_CreateContextTask(void);
extern Obj *Task_Create(s32, void *, s32, s32);

void MenuSprites_StartContextCreationTask(s32 arg) {
    Obj *o;
    gMenuSpritesContext = 0;
    o = Task_Create(arg, MenuSprites_CreateContextTask, 0x1000, 0xa8);
    o->w8 = arg;
}
