#include "types.h"
typedef struct { u8 pad[8]; s32 used; u8 pad2[0x24]; void *f30; } E;
typedef struct { u8 pad[0xe8]; void *list; } O;
extern void *func_020415ec(void *list, void *e);
extern void func_0201dcb8(void *p);
void func_02103318(O *o, E *e)
{
    if (--e->used > 0) return;
    o->list = func_020415ec(o->list, e);
    e->used = 0;
    if (e->f30 == 0) return;
    func_0201dcb8(e->f30);
    e->f30 = 0;
}
