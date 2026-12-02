#include "menu_graphics_resource.h"
extern void Mem_FreeAny(u8 *ptr);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u8 *stagingBufferAddress);
extern void Mem_FreeThunk(u8 *ptr);
extern u32 SubBgChar_GetAddress(u32 bgIndex, u32 off);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void SubBgChar_FreeAddress(u32 heapIndex, s32 address);
void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex, s32 clearVram)
{
    u32 byteCount;
    u32 characterAddress;
    if (characters->characterOffset != -1) {
        if (clearVram != 0) {
            byteCount = characters->characterByteCount;
            characterAddress = SubBgChar_GetAddress(bgIndex, characters->characterOffset);
            MI_CpuFill8(characterAddress, 0, byteCount);
        }
        SubBgChar_FreeAddress(bgIndex, characters->characterOffset);
        characters->characterOffset = -1;
    }
    if (characters->characterData != 0) {
    if (characters->allocByCategory == 1) {
        Mem_FreeAny(characters->characterData);
    } else if (characters->allocStagingBuffer == 1) {
        MenuGraphics_ReleaseCharacterStagingBuffer(characters->characterData);
    } else {
        Mem_FreeThunk(characters->characterData);
    }
    characters->characterData = 0;
    }
}
