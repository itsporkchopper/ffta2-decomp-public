#include "types.h"

typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u32 f1c;
    u8 pad20[4];
    u32 f24;
    u32 f28;
    u32 f2c;
} H;

extern void NNSi_FndInitHeapHead(H *h, u32 sig, void *p, u32 a, u32 b);

H *FrmHeap_Init(H *h, u32 a, u32 b)
{
    NNSi_FndInitHeapHead(h, 0x46524d48, (u8 *)h + 0x30, a, b);
    h->f24 = h->f18;
    h->f28 = h->f1c;
    h->f2c = 0;
    return h;
}
