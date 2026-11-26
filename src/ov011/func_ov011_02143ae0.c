#include "types.h"

typedef struct {
    u8 pad0[8];
    s32 w8;
} Obj;

extern s32 gMenuSpritesContext;
extern void func_ov011_02143984(void);
extern Obj *Task_Create(s32, void *, s32, s32);

void func_ov011_02143ae0(s32 arg) {
    Obj *o;
    gMenuSpritesContext = 0;
    o = Task_Create(arg, func_ov011_02143984, 0x1000, 0xa8);
    o->w8 = arg;
}
