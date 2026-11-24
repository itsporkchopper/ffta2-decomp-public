#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, textureByteCount; u8 *textureData; s32 textureOffset; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern s32 Heap_AllocById(u32 a, u32 b);
extern void TransferQueue_Push(u32 a, s32 b, u8 *c, u32 d);
void MenuGraphics_QueueSubObjTextures(O *spriteResource)
{
    if (spriteResource->textureOffset != -1) {
        return;
    }
    spriteResource->textureOffset = Heap_AllocById(10, spriteResource->textureByteCount);
    TransferQueue_Push(0x23, spriteResource->textureOffset, spriteResource->textureData, spriteResource->textureByteCount);
}
