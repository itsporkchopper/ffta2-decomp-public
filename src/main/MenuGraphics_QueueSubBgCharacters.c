#include "menu_graphics_resource.h"
extern s32 SubBgChar_AllocBytes(u32 heapIndex, u32 sizeBytes);
extern void TransferQueue_Push(u32 a, s32 b, u8 *c, u32 d);
void MenuGraphics_QueueSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex)
{
    if (characters->characterOffset != -1) {
        return;
    }
    characters->characterOffset = SubBgChar_AllocBytes(bgIndex, characters->characterByteCount);
    TransferQueue_Push(bgIndex + 0x14, characters->characterOffset, characters->characterData, characters->characterByteCount);
}
