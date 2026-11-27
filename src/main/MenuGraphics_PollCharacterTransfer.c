#include "types.h"
typedef struct { u32 pad[5]; u32 f14; u8 *characterData; s32 characterOffset; u32 a:1; u32 b:1; } O;
extern void Mem_FreeAny(u8 *p);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u8 *p);
extern void Mem_FreeThunk(u8 *p);
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *a, s32 b);
s32 MenuGraphics_PollCharacterTransfer(O *characters)
{
    if (characters->characterData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(characters->characterData, characters->characterOffset) == 0) {
    if (characters->a == 1) {
        Mem_FreeAny(characters->characterData);
    } else if (characters->b == 1) {
        MenuGraphics_ReleaseCharacterStagingBuffer(characters->characterData);
    } else {
        Mem_FreeThunk(characters->characterData);
    }
    characters->characterData = 0;
        return 1;
    }
    return 0;
}
