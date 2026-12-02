#include "types.h"
extern s32 PaletteHeap_AllocExactFit(s32 sizeBytes);
extern s32 PaletteHeap_Alloc(s32 sizeBytes);
s32 PaletteHeap_AllocPreferExactFit(s32 sizeBytes)
{
    s32 r = PaletteHeap_AllocExactFit(sizeBytes);
    if (r != -1) return r;
    return PaletteHeap_Alloc(sizeBytes);
}
