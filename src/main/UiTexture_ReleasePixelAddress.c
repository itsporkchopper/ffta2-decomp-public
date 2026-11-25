#include "types.h"
typedef struct { u8 pad[0xc]; u16 fc; u8 pad2[0x2a]; s32 f38; } O;
extern s32 UiTexture_GetPixelHeapId(u32);
extern void Heap_FreeById(s32, s32 *);
extern void UiTexture_ClearTrackedAddress(s32);
void UiTexture_ReleasePixelAddress(O *o, u32 k) {
    s32 r = UiTexture_GetPixelHeapId(k);
    if (o->f38 == -1) {
        return;
    }
    if ((o->fc & 0x100) == 0) {
        Heap_FreeById(r, &o->f38);
    } else {
        UiTexture_ClearTrackedAddress(o->f38);
    }
    o->f38 = -1;
}
