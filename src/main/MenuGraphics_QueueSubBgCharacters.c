#include "types.h"
typedef struct { u32 pad[5]; u32 characterByteCount; u8 *characterData; s32 characterOffset; u32 a:1; u32 b:1; } O;
extern s32 SubBgChar_AllocBytes(u32 a, u32 b);
extern void TransferQueue_Push(u32 a, s32 b, u8 *c, u32 d);
void MenuGraphics_QueueSubBgCharacters(O *characters, u32 bgIndex)
{
    if (characters->characterOffset != -1) {
        return;
    }
    characters->characterOffset = SubBgChar_AllocBytes(bgIndex, characters->characterByteCount);
    TransferQueue_Push(bgIndex + 0x14, characters->characterOffset, characters->characterData, characters->characterByteCount);
}
