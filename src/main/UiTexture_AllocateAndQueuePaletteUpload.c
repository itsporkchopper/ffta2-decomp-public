#include "types.h"
extern s32 UiTexture_GetPaletteHeapId(u32);
extern s32 Heap_AllocById(s32, u32);
extern void GraphicsTransfer_QueuePaletteBuffer(s32, s32, u32, u32);
void UiTexture_AllocateAndQueuePaletteUpload(s32 *o, u32 k, u32 n) {
    s32 r = UiTexture_GetPaletteHeapId(k);
    s32 a;
    if (n == 0) {
        return;
    }
    o[0] = Heap_AllocById(r, (n + 0xf) & ~0xf);
    a = o[0];
    if (a == -1) {
        return;
    }
    GraphicsTransfer_QueuePaletteBuffer(o[1], a, n, 0);
}
