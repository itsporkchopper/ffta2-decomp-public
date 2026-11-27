#include "types.h"
typedef struct { u32 pad[5]; u32 characterByteCount; u8 *characterData; s32 characterOffset; u32 a:1; u32 b:1; } O;
extern void Mem_FreeAny(u8 *p);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u8 *p);
extern void Mem_FreeThunk(u8 *p);
extern s32 SubBgChar_AllocBytes(u32 a, u32 b);
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadBG0Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG1Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG2Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG3Char(u8 *a, s32 b, u32 c);
void MenuGraphics_UploadSubBgCharacters(O *characters, u32 bgIndex)
{
    if (characters->characterOffset != -1) {
        return;
    }
    characters->characterOffset = SubBgChar_AllocBytes(bgIndex, characters->characterByteCount);
    DC_FlushRange(characters->characterData, characters->characterByteCount);
    switch (bgIndex) {
    case 0:
        GXS_LoadBG0Char(characters->characterData, characters->characterOffset, characters->characterByteCount);
        break;
    case 1:
        GXS_LoadBG1Char(characters->characterData, characters->characterOffset, characters->characterByteCount);
        break;
    case 2:
        GXS_LoadBG2Char(characters->characterData, characters->characterOffset, characters->characterByteCount);
        break;
    case 3:
        GXS_LoadBG3Char(characters->characterData, characters->characterOffset, characters->characterByteCount);
        break;
    }
    if (characters->a == 1) {
        Mem_FreeAny(characters->characterData);
    } else if (characters->b == 1) {
        MenuGraphics_ReleaseCharacterStagingBuffer(characters->characterData);
    } else {
        Mem_FreeThunk(characters->characterData);
    }
    characters->characterData = 0;
}
