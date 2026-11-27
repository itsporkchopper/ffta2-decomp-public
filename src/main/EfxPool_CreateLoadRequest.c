#include "types.h"

typedef struct N {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
    u32 w4;
    u32 pad8[3];
    u16 h14;
    u8 lo16 : 4;
    u8 hi16 : 4;
    u8 pad17;
    struct N *next;
    struct N *prev;
    u8 b20;
    u8 pad21[3];
    u32 w24;
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
    u32 cnt;
    u8 b290;
    u8 b291;
} G;

extern G data_02128068;
extern u16 gEfxPoolResourceHeapOverrideIds[];
extern s32 EfxPool_BeginResourceLoad(N *);
extern void ResourceHeap_EnsureAllocatedRegion(void);

u32 EfxPool_CreateLoadRequest(u32 a0, u16 a1, u32 a2)
{
    N *n;
    N *nx;
    s32 i;
    u32 v;

    n = data_02128068.free;
    if (n != 0) {
        nx = n->next;
        data_02128068.free = nx;
        if (nx != 0) {
            nx->prev = 0;
        }
        n->prev = data_02128068.last;
        if (data_02128068.last != 0) {
            data_02128068.last->next = n;
        } else {
            data_02128068.first = n;
        }
        data_02128068.last = n;
        n->next = 0;
        v = data_02128068.cnt + 1;
        data_02128068.cnt = v;
        n->mid = v;
        n->h14 = a1;
        n->w4 = 0;
        n->lo16 = 0;
        if (a2 == 0xff) {
            a2 = 1;
        }
        n->b20 = a2;
        n->w24 = a0;
        i = 0;
        goto cond;
    body:
        if (a1 == v) {
            n->w24 = 5;
            ResourceHeap_EnsureAllocatedRegion();
        }
        i++;
    cond:
        v = gEfxPoolResourceHeapOverrideIds[i];
        if (v != 0) goto body;
        if (EfxPool_BeginResourceLoad(n) == 0) {
            n->lo16 = 0;
        } else {
            return *(u32 *)n;
        }
    }
    return 0;
}
