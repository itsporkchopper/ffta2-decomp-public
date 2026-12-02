#include "menu_graphics_resource.h"
extern s32 GraphicsTransferQueue_ContainsTransfer(u8 *sourceBuffer, s32 destination);
extern void Mem_FreeThunk(u8 *ptr);
s32 MenuGraphics_PollSpriteTextureTransfer(MenuGraphicsSpriteResource *spriteResource)
{
    if (spriteResource->textureData == 0) {
        return 1;
    }
    if (GraphicsTransferQueue_ContainsTransfer(spriteResource->textureData, spriteResource->textureOffset) == 0) {
        if (!(spriteResource->flags & 1)) {
            Mem_FreeThunk(spriteResource->textureData);
            spriteResource->textureData = 0;
        }
        return 1;
    }
    return 0;
}
