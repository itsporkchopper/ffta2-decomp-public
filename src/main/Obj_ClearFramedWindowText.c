#include "types.h"

typedef struct O {
    u8 pad0[0x278];
    s16 h278;
    u8 pad27a[2];
    void *p27c;
    s32 f280;
    u8 pad284[4];
    s32 f288;
    u8 pad28c[0x350 - 0x28c];
    u32 flag0 : 1;
} O;
extern void Obj_DestroyFramedWindowTextObjects(O *o);
extern void Mem_FreeThunk(void *p);

void Obj_ClearFramedWindowText(O *o)
{
    Obj_DestroyFramedWindowTextObjects(o);
    if (o->p27c != 0) {
        if (o->flag0) {
            Mem_FreeThunk(o->p27c);
        }
        o->p27c = 0;
        o->h278 = 0;
        o->f280 = 0;
    }
    o->f288 = 6;
}
