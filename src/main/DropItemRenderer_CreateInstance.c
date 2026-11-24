#include "types.h"
typedef struct { u8 pad[8]; s32 used; s32 id; u8 pad2[0x2c]; } E;
typedef struct { u8 pad[0xe8]; void *list; s32 cnt; } O;
extern E *DropItemRenderer_FindFreeInstance(O *o);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void *List_Prepend(void *list, void *e);
E *DropItemRenderer_CreateInstance(O *o)
{
    E *e = DropItemRenderer_FindFreeInstance(o);
    if (e != 0) {
        MI_CpuFill8(e, 0, 0x38);
        o->cnt++;
        e->id = o->cnt;
        e->used++;
        o->list = List_Prepend(o->list, e);
    }
    return e;
}
