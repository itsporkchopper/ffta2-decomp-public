#include "types.h"
typedef struct { u8 pad[0xc]; u32 id; } N;
typedef struct { u8 pad[0x104]; N *list; u32 pad2; s32 f10c; void *f110; void *f114; } S;
extern void ItemIconRenderer_ReleaseResource(S *s, u32 id);
extern void Task_Kill(void *p);
extern void PaletteHeap_Free(s32 h);
void ItemIconRenderer_Destroy(S *s)
{
    goto cond;
body:
    ItemIconRenderer_ReleaseResource(s, (u16)s->list->id);
cond:
    if (s->list != 0) goto body;
    if (s->f114 != 0) Task_Kill(s->f114);
    if (s->f110 != 0) Task_Kill(s->f110);
    if (s->f10c == -1) return;
    PaletteHeap_Free(s->f10c);
}
