#include "types.h"

typedef struct B { struct B *p; struct B *n; s32 size; } B;
typedef struct { s32 size; B *free; B *used; } H;
typedef struct { s32 def; s32 count; u32 lo; u32 hi; H *heaps; } A;

extern A *gOsHeapInfoByArena[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern B *OsHeap_ExtractCell(B *, B *);
extern B *OsHeap_AddListFront(B *, B *);

void *OS_AllocFromHeap(u32 arenaIndex, s32 heapIndex, s32 size, u32 block)
{
    A *arenaInfo;
    H *heap;
    B *b;
    u32 savedInterrupts;
    u32 remainingSize;

    savedInterrupts = OS_DisableInterrupts();
    arenaInfo = gOsHeapInfoByArena[arenaIndex];
    if (arenaInfo == 0) {
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    if (heapIndex < 0) {
        heapIndex = arenaInfo->def;
    }
    heap = &arenaInfo->heaps[heapIndex];
    b = heap->free;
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
        OS_RestoreInterrupts(savedInterrupts);
        return 0;
    }
    remainingSize = b->size - size;
    if (remainingSize < 0x40) {
        heap->free = OsHeap_ExtractCell(heap->free, b);
    } else {
        B *nb = (B *)((u8 *)b + size);
        b->size = size;
        nb->size = remainingSize;
        nb->p = b->p;
        nb->n = b->n;
        if (nb->n != 0) {
            nb->n->p = nb;
        }
        if (nb->p != 0) {
            nb->p->n = nb;
        } else {
            heap->free = nb;
        }
    }
    heap->used = OsHeap_AddListFront(heap->used, b);
    OS_RestoreInterrupts(savedInterrupts);
    return (u8 *)b + 0x20;
}
