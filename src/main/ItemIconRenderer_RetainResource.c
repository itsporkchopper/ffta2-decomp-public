#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; s32 id; s32 f10; s32 f14; } E;
typedef struct { u8 pad[0x100]; void *l100; void *l104; } S;
extern E *List_FindByKey(void *l, u32 id);
extern E *ItemIconRenderer_FindFreeResource(S *s);
extern void *List_Append(void *l, E *e);
s32 ItemIconRenderer_RetainResource(S *s, u32 id)
{
    E *e = List_FindByKey(s->l104, id);
    if (e != 0) {
        e->cnt++;
        return 1;
    }
    e = List_FindByKey(s->l100, id);
    if (e != 0) {
        e->cnt++;
        return 1;
    }
    if (id == 0) return 0;
    e = ItemIconRenderer_FindFreeResource(s);
    if (e == 0) return 0;
    e->cnt++;
    e->id = id;
    e->f10 = 0x1f;
    e->f14 = 0x1f;
    s->l100 = List_Append(s->l100, e);
    return 1;
}
