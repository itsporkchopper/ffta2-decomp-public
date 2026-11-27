#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x26]; s32 f34; s32 f38; u8 pad3[0x40]; u32 f7c; s32 f80; } O;
extern s32 UiTexture_GetPixelHeapId(u32);
extern s32 Heap_AllocById(s32, u32);
extern s32 UiTexture_ReserveSharedPixelPoolSlot(u32);
extern void GraphicsTransfer_QueueBuffer(u32, s32, u32, u32);
void UiTexture_AllocateAndQueuePixelUpload(O *o, u32 k, u32 n) {
    s32 r = UiTexture_GetPixelHeapId(k);
    u32 s;
    s32 d;
    u32 src;
    if (n == 0) {
        return;
    }
    if ((o->fc & 0x100) == 0) {
        r = Heap_AllocById(r, n);
    } else {
        r = UiTexture_ReserveSharedPixelPoolSlot(n);
    }
    o->f38 = r;
    d = ((volatile O *)o)->f38;
    if (d == -1) {
        return;
    }
    src = o->f34;
    for (;;) {
        if (n > 0x2000) {
            s = 0x2000;
            n -= 0x2000;
        } else {
            s = n;
            n = 0;
        }
        GraphicsTransfer_QueueBuffer(src, d, s, 0);
        if (n == 0) {
            o->f7c = src;
            o->f80 = d;
            return;
        }
        src += s;
        d += s;
    }
}
