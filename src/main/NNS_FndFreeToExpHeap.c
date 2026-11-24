#include "types.h"

typedef struct {
    u32 start;
    u32 end;
} Range;

extern void func_0201a9cc(Range *r, u8 *blk);
extern void *ExpHeap_RemoveBlock(void *l, u8 *blk);
extern u32 func_0201add4(void *l, Range *r);

u32 NNS_FndFreeToExpHeap(u8 *h, u8 *p)
{
    Range r;
    u8 *blk = p - 0x10;

    func_0201a9cc(&r, blk);
    ExpHeap_RemoveBlock(h + 0x2c, blk);
    return func_0201add4(h + 0x24, &r);
}
