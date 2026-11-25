#include "types.h"
extern s32 UiTexture_GetPaletteHeapId(u32);
extern void Heap_FreeById(s32, s32 *);
void UiTexture_ReleasePaletteAddress(s32 *paletteAddressSlot, u32 selector) {
    s32 heapId = UiTexture_GetPaletteHeapId(selector);
    if (paletteAddressSlot[0] == -1) {
        return;
    }
    Heap_FreeById(heapId, paletteAddressSlot);
    paletteAddressSlot[0] = -1;
}
