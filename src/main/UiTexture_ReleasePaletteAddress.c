#include "types.h"
extern s32 UiTexture_GetPaletteHeapId(u32);
extern void Heap_FreeById(s32, s32 *);
void UiTexture_ReleasePaletteAddress(s32 *o, u32 k) {
    s32 r = UiTexture_GetPaletteHeapId(k);
    if (o[0] == -1) {
        return;
    }
    Heap_FreeById(r, o);
    o[0] = -1;
}
