#include "types.h"
extern s32 PaletteHeap_AllocExactFit(s32 a);
extern s32 PaletteHeap_Alloc(s32 a);
s32 PaletteHeap_AllocPreferExactFit(s32 a)
{
    s32 r = PaletteHeap_AllocExactFit(a);
    if (r != -1) return r;
    return PaletteHeap_Alloc(a);
}
