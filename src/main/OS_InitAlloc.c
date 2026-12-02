#include "types.h"

typedef struct B { struct B *p; struct B *n; u32 size; } B;
typedef struct { s32 size; B *free; B *used; } H;
typedef struct { s32 def; s32 count; u32 lo; u32 hi; H *heaps; } A;

extern A *gOsHeapInfoByArena[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 OS_InitAlloc(u32 idx, A *a, u32 hi, s32 count)
{
    u32 s;
    s32 heapIndex;
    s32 bytes;

    s = OS_DisableInterrupts();
    gOsHeapInfoByArena[idx] = a;
    a->heaps = (H *)((u8 *)a + 0x14);
    bytes = count * 12;
    a->count = count;
    for (heapIndex = 0; heapIndex < a->count; heapIndex++) {
        H *h = &a->heaps[heapIndex];
        h->size = -1;
        h->used = 0;
        h->free = 0;
    }
    a->def = -1;
    a->lo = ((u32)a->heaps + bytes + 0x1f) & ~0x1f;
    a->hi = hi & ~0x1f;
    OS_RestoreInterrupts(s);
    return a->lo;
}
