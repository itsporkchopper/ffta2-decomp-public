#include "types.h"

typedef struct H {
    u32 slotIndex : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 handle;
    u32 w4;
    u32 instance;
    u32 pad[2];
    u16 h14;
    u8 b16;
    u8 b17;
    struct N *next;
    struct N *prev;
    u32 pad2[2];
} N;

typedef struct {
    N entries[16];
    N *first;
    N *last;
    N *free;
} G;

extern G data_02128068;
extern s32 EfxPool_TryReleaseEntry(N *);

static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->slotIndex >= 16) {
        n = 0;
    } else {
        n = &data_02128068.entries[h->slotIndex];
        if (n->handle != w) {
            n = 0;
        }
    }
    return n;
}

u32 EfxPool_RequestRelease(u32 handle)
{
    N *entry;

    if (handle == 0) {
        return 0;
    }
    entry = find(handle);
    if (entry == 0) {
        return 0;
    }
    if (EfxPool_TryReleaseEntry(entry) == 1) {
        if (entry->prev != 0) {
            entry->prev->next = entry->next;
        } else {
            data_02128068.first = entry->next;
        }
        if (entry->next != 0) {
            entry->next->prev = entry->prev;
        } else {
            data_02128068.last = entry->prev;
        }
        entry->prev = 0;
        entry->next = data_02128068.free;
        if (data_02128068.free != 0) {
            data_02128068.free->prev = entry;
        }
        entry->handle &= 0xf000003f;
        entry->instance = 0;
        data_02128068.free = entry;
    }
    return 1;
}
