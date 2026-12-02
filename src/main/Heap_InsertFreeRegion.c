#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 startAddress; u32 sizeBytes; } N;
typedef struct L { N *head; } L;

extern void Pool_FreeEntry(void *pool, N *n);
extern void DList_Remove(N *n, L *l);
extern void DList_Append(N *n, L *l);

#pragma opt_lifetimes off
void Heap_InsertFreeRegion(N *region, L *freeList, void *entryPool)
{
    N *neighbor;
    N *successor;
    N *freeHead;

    freeHead = freeList->head;
    neighbor = freeHead;
    goto c1;
b1:
    if (region->startAddress == neighbor->startAddress + neighbor->sizeBytes) {
        goto f1;
    }
    neighbor = neighbor->next;
c1:
    if (neighbor != 0) goto b1;
f1:
    if (neighbor != 0) {
        neighbor->sizeBytes = neighbor->sizeBytes + region->sizeBytes;
        Pool_FreeEntry(entryPool, region);
        successor = freeList->head;
        goto c2;
b2:
        if (successor->startAddress == neighbor->startAddress + neighbor->sizeBytes) {
            goto f2;
        }
        successor = successor->next;
c2:
        if (successor != 0) goto b2;
f2:
        if (successor == 0) return;
        successor->startAddress = neighbor->startAddress;
        successor->sizeBytes = successor->sizeBytes + neighbor->sizeBytes;
        DList_Remove(neighbor, freeList);
        Pool_FreeEntry(entryPool, neighbor);
        return;
    }
    neighbor = freeHead;
    goto c3;
b3:
    if (neighbor->startAddress == region->startAddress + region->sizeBytes) {
        goto f3;
    }
    neighbor = neighbor->next;
c3:
    if (neighbor != 0) goto b3;
f3:
    if (neighbor != 0) {
        neighbor->startAddress = region->startAddress;
        neighbor->sizeBytes = neighbor->sizeBytes + region->sizeBytes;
        Pool_FreeEntry(entryPool, region);
        return;
    }
    DList_Append(region, freeList);
}
