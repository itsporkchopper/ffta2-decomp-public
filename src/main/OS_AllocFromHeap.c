#include "types.h"

typedef struct B { struct B *p; struct B *n; s32 size; } B;
typedef struct { s32 size; B *free; B *used; } H;
typedef struct { s32 def; s32 count; u32 lo; u32 hi; H *heaps; } A;

extern A *gOsHeapInfoByArena[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern B *OsHeap_ExtractCell(B *, B *);
extern B *OsHeap_AddListFront(B *, B *);

void *OS_AllocFromHeap(u32 idx, s32 hd, s32 size, u32 block)
{
    A *a;
    H *h;
    B *b;
    u32 s;
    u32 rem;

    s = OS_DisableInterrupts();
    a = gOsHeapInfoByArena[idx];
    if (a == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    if (hd < 0) {
        hd = a->def;
    }
    h = &a->heaps[hd];
    b = h->free;
    size = (size + 0x3f) & ~0x1f;
    if (b != 0) {
        do {
            if (size <= b->size) {
                break;
            }
            b = b->n;
        } while (b != 0);
    }
    if (b == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    rem = b->size - size;
    if (rem < 0x40) {
        h->free = OsHeap_ExtractCell(h->free, b);
    } else {
        B *nb = (B *)((u8 *)b + size);
        b->size = size;
        nb->size = rem;
        nb->p = b->p;
        nb->n = b->n;
        if (nb->n != 0) {
            nb->n->p = nb;
        }
        if (nb->p != 0) {
            nb->p->n = nb;
        } else {
            h->free = nb;
        }
    }
    h->used = OsHeap_AddListFront(h->used, b);
    OS_RestoreInterrupts(s);
    return (u8 *)b + 0x20;
}
