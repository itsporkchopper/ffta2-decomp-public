#include "types.h"
typedef struct { u32 pad[5]; u32 characterByteCount; u8 *characterData; s32 characterOffset; u32 a:1; u32 b:1; } O;
extern void Mem_FreeAny(u8 *p);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u8 *p);
extern void Mem_FreeThunk(u8 *p);
extern u32 SubBgChar_GetAddress(u32 a, u32 off);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void SubBgChar_FreeAddress(u32 a, s32 b);
void MenuGraphics_ReleaseSubBgCharacters(O *characters, u32 bgIndex, s32 clearVram)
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
    if (characters->a == 1) {
        Mem_FreeAny(characters->characterData);
    } else if (characters->b == 1) {
        MenuGraphics_ReleaseCharacterStagingBuffer(characters->characterData);
    } else {
        Mem_FreeThunk(characters->characterData);
    }
    characters->characterData = 0;
    }
}
