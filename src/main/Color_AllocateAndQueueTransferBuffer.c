#include "types.h"

typedef struct {
    u32 pad[4];
    u16 f10;
    u8 f12;
    u32 f14;
    u32 f18;
    s32 f1c;
    u32 f20;
} S;

extern s32 Heap_AllocById(s32 a, u32 n);
extern void TransferQueue_Push(s32 a, s32 b, u32 c, u32 d);
extern u32 gColorZeroAddressAllocationFallbackRequestStorage;

s32 Color_AllocateAndQueueTransferBuffer(S *s)
{
    if (s->f18 == 0) {
        return 0;
    }
    s->f1c = Heap_AllocById(5, s->f14);
    if (s->f1c == -1) {
        switch (gColorZeroAddressAllocationFallbackRequestStorage) {
        default:
            s->f1c = 0;
            gColorZeroAddressAllocationFallbackRequestStorage = 0;
            break;
        case 0:
            s->f1c = 0x100;
            s->f14 = 0x100;
            break;
        }
    }
    TransferQueue_Push(14, s->f1c, s->f18, s->f14);
    return 1;
}
