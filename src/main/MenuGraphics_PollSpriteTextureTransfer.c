#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *textureData; s32 textureOffset; u32 f20; u32 f24; } O;
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *a, s32 b);
extern void Mem_FreeThunk(u8 *p);
s32 MenuGraphics_PollSpriteTextureTransfer(O *spriteResource)
{
    if (spriteResource->textureData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(spriteResource->textureData, spriteResource->textureOffset) == 0) {
        if (!(spriteResource->f24 & 1)) {
            Mem_FreeThunk(spriteResource->textureData);
            spriteResource->textureData = 0;
        }
        return 1;
    }
    return 0;
}
