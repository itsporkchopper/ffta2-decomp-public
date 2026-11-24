#include "types.h"

typedef struct B { struct B *p; struct B *n; u32 size; } B;
typedef struct { s32 size; B *free; B *used; } H;
typedef struct { s32 def; s32 count; u32 lo; u32 hi; H *heaps; } A;

extern A *gOsHeapInfoByArena[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

#pragma opt_propagation off
s32 OS_CreateHeap(u32 idx, u32 lo, u32 hi)
{
    u32 s;
    A *a;
    H *h;
    s32 i;
    s32 n;

    s = OS_DisableInterrupts();
    a = gOsHeapInfoByArena[idx];
    lo = (lo + 0x1f) & ~0x1f;
    n = a->count;
    hi = hi & ~0x1f;
    i = 0;
    if (n > 0) {
        h = a->heaps;
        do {
            if (h->size < 0) {
                B *b = (B *)lo;
                h->size = hi - lo;
                b->p = 0;
                b->n = 0;
                b->size = h->size;
                h->free = b;
                h->used = 0;
                OS_RestoreInterrupts(s);
                return i;
            }
            i++;
            h++;
        } while (i < n);
    }
    OS_RestoreInterrupts(s);
    return -1;
}
