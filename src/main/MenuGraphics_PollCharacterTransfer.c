#include "menu_graphics_resource.h"
extern void Mem_FreeAny(u8 *ptr);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u8 *stagingBufferAddress);
extern void Mem_FreeThunk(u8 *ptr);
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *sourceBuffer, s32 destination);
s32 MenuGraphics_PollCharacterTransfer(MenuGraphicsCharacterResource *characters)
{
    if (characters->characterData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(characters->characterData, characters->characterOffset) == 0) {
    if (characters->allocByCategory == 1) {
        Mem_FreeAny(characters->characterData);
    } else if (characters->allocStagingBuffer == 1) {
        MenuGraphics_ReleaseCharacterStagingBuffer(characters->characterData);
    } else {
        Mem_FreeThunk(characters->characterData);
    }
    characters->characterData = 0;
        return 1;
    }
    return 0;
}
