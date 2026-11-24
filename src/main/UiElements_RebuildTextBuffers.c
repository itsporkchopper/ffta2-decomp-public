#include "types.h"

typedef struct {
    u32 f0 : 32;
    u32 f4;
} Dummy;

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

extern void func_020b03a8(Ent *e);

void UiElements_RebuildTextBuffers(Tab *t)
{
    Ent *e;
    s32 i;

    if (t == 0 || t->fc == 0 || t->list == 0) {
        return;
    }
    i = t->count - 1;
    goto cond;
body:
    e = t->list[i];
    if (e->kind == 3) {
        func_020b03a8(e);
        e->f14 = 0;
    }
    i--;
cond:
    if (i >= 0) goto body;
}
