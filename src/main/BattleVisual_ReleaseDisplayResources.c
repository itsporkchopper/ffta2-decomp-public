#include "types.h"

typedef struct N { struct N *next; s32 f4, f8, fc, f10; } N;
typedef struct { u8 pad[0x2e4]; struct { s32 a[0x100]; s32 f400, f404; } x; } T;
typedef struct { u8 pad[0x6ac]; s32 f6ac; s32 f6b0, f6b4; N *f6b8; s32 f6bc[8]; s32 f6dc; s32 f6e0; s32 f6e4; s32 f6e8; } S;

extern void BattleVisual_ReleaseActiveDisplayNode(S *s, s32 x);
extern void Heap_FreeById(s32 a, void *b);
extern void Mem_Free(s32 a);

void BattleVisual_ReleaseDisplayResources(S *s)
{
    N *n;
    u32 i;
    s32 x;

    goto c1;
b1:
    BattleVisual_ReleaseActiveDisplayNode(s, x);
c1:
    x = s->f6ac;
    if (x != 0) goto b1;
    n = s->f6b8;
    goto c2;
b2:
    Heap_FreeById(8, &n->f10);
    n = n->next;
c2:
    if (n != 0) goto b2;
    i = 0;
    goto c3;
b3:
    Mem_Free(s->f6bc[i]);
    i++;
c3:
    if (i < 8) goto b3;
    Heap_FreeById(8, &s->f6e0);
    Heap_FreeById(9, &((T *)s)->x.f400);
    Heap_FreeById(9, &((T *)s)->x.f404);
}
