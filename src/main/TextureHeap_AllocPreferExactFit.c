#include "types.h"
extern s32 TextureHeap_AllocExactFit(s32 a);
extern s32 TextureHeap_Alloc(s32 a);
s32 TextureHeap_AllocPreferExactFit(s32 a)
{
    s32 r = TextureHeap_AllocExactFit(a);
    if (r != -1) return r;
    return TextureHeap_Alloc(a);
}
