#include "types.h"
typedef struct { u8 pad[8]; s32 cnt; u32 id; s32 f10; } E;
typedef struct { u8 pad[0x100]; void *l100; void *l104; } S;
extern E *List_FindByKey(void *l, u32 id);
extern void *List_Remove(void *l, E *e);
extern void TextureHeap_Free(s32 h);
void ItemIconRenderer_ReleaseResource(S *s, u32 id)
{
    E *e = List_FindByKey(s->l100, id);
    if (e != 0) {
        e->cnt--;
        return;
    }
    e = List_FindByKey(s->l104, id);
    e->cnt--;
    if (e->cnt > 0) return;
    s->l104 = List_Remove(s->l104, e);
    if (e->f10 == -1) return;
    TextureHeap_Free(e->f10);
}
