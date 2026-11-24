#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u32 f10;
} Blk;

typedef struct {
    u8 pad[0xc];
    u8 list[0x18];
} E;

extern E data_02124224[];
extern Blk *NNS_SndHeapAlloc(u32 a, u32 size, void *fn, u32 z, u32 y);
extern u32 NNS_SndHeapCreate(void *p, u32 size);
extern void NNS_FndAppendListObject(void *list, void *node);
extern void NnsSeqPlayer_DisposeHeap(void);

u32 NNS_SndPlayerCreateHeap(u32 idx, u32 heap, u32 size)
{
    Blk *b;
    u32 r;
    b = NNS_SndHeapAlloc(heap, size + 0x14, (void *)NnsSeqPlayer_DisposeHeap, 0, 0);
    if (b == 0) {
        return 0;
    }
    b->fc = 0;
    b->f10 = idx;
    b->f8 = 0;
    r = NNS_SndHeapCreate((u8 *)b + 0x14, size);
    if (r == 0) {
        return 0;
    }
    b->f8 = r;
    NNS_FndAppendListObject(data_02124224[idx].list, b);
    return 1;
}
