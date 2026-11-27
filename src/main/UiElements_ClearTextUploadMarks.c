#include "types.h"

typedef struct Ent {
    u32 f0;
    u32 f4;
    u32 pad : 19;
    u32 kind : 3;
    u32 rest : 10;
    u8 pad2[8];
    u16 f14;
} Ent;

typedef struct Tab {
    u32 f0;
    Ent **list;
    s32 count;
    u32 fc;
} Tab;

void UiElements_ClearTextUploadMarks(Tab *t)
{
    s32 i;
    Ent *e;

    if (t == 0 || t->fc == 0 || t->list == 0) {
        return;
    }
    i = t->count - 1;
    goto cond;
body:
    e = t->list[i];
    i--;
    if (e->kind == 3) {
        e->f14 = 0;
    }
cond:
    if (i >= 0) goto body;
}
