#include "types.h"
typedef struct { u8 pad[8]; s32 used; u8 pad2[0x24]; void *f30; } E;
typedef struct { u8 pad[0xe8]; void *list; } O;
extern void *List_Remove(void *list, void *e);
extern void Task_Kill(void *p);
void DropItemRenderer_ReleaseInstance(O *o, E *e)
{
    if (--e->used > 0) return;
    o->list = List_Remove(o->list, e);
    e->used = 0;
    if (e->f30 == 0) return;
    Task_Kill(e->f30);
    e->f30 = 0;
}
