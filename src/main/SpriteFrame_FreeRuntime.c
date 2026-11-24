#include "types.h"
extern void TextureHeap_Free(s32);
extern void PaletteHeap_Free(s32);
extern void Mem_Free(void *);
void SpriteFrame_FreeRuntime(s32 *frameSet)
{
    if (frameSet == 0) return;
    if (frameSet[1] != -1) TextureHeap_Free(frameSet[1]);
    if (frameSet[2] != -1) PaletteHeap_Free(frameSet[2]);
    Mem_Free(frameSet);
}
