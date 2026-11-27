#include "types.h"

typedef struct O { u8 pad[0x18]; u16 f18; u16 pad2; u32 f1c, f20, f24, f28, f2c; } O;
extern void TransferQueue_Push(s32 a, s32 b, u32 c, u32 d);

s32 EfxElement_QueueBg3ResourceUploads(O *o)
{
    if (o == 0) return 0;
    if (o->f18 == 8) {
        if (o->f20 != 0) {
            TransferQueue_Push(0xf, 0, o->f20, 0x200);
        }
        if (o->f28 != 0) {
            TransferQueue_Push(0xd, 0, o->f28, o->f1c);
        }
    } else if (o->f18 == 0x18) {
        if (o->f2c != 0) {
            TransferQueue_Push(0xd, 0, o->f2c, o->f1c);
        }
    }
    return 1;
}
