#include "types.h"

typedef struct O {
    u8 pad0[0x278];
    s16 h278;
    u8 pad27a[2];
    void *p27c;
    s32 f280;
    u8 pad284[0x350 - 0x284];
    u32 flag0 : 1;
} O;
extern void Obj_DestroyMessageWindowTextObjects(O *o);
extern void Mem_FreeThunk(void *p);

void Obj_ClearMessageWindowText(O *o)
{
    Obj_DestroyMessageWindowTextObjects(o);
    if (o->p27c == 0) return;
    if (o->flag0) {
        Mem_FreeThunk(o->p27c);
    }
    o->p27c = 0;
    o->h278 = 0;
    o->f280 = 0;
}
