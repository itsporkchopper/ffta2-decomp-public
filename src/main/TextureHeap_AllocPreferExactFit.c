#include "types.h"
extern s32 TextureHeap_AllocExactFit(s32 sizeBytes);
extern s32 TextureHeap_Alloc(s32 sizeBytes);
s32 TextureHeap_AllocPreferExactFit(s32 sizeBytes)
{
    s32 address = TextureHeap_AllocExactFit(sizeBytes);
    if (address != -1) return address;
    return TextureHeap_Alloc(sizeBytes);
}
