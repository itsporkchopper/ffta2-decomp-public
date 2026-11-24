#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, textureByteCount; u8 *textureData; s32 textureOffset; u32 f20; u32 f24; } O;
extern s32 Heap_AllocById(u32 a, u32 b);
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadOBJ(u8 *a, s32 b, u32 c);
extern void Mem_FreeThunk(u8 *p);
void MenuGraphics_UploadSubObjTextures(O *spriteResource)
{
    if (spriteResource->textureOffset != -1) {
        return;
    }
    spriteResource->textureOffset = Heap_AllocById(10, spriteResource->textureByteCount);
    DC_FlushRange(spriteResource->textureData, spriteResource->textureByteCount);
    GXS_LoadOBJ(spriteResource->textureData, spriteResource->textureOffset, spriteResource->textureByteCount);
    if (spriteResource->f24 & 1) {
        return;
    }
    Mem_FreeThunk(spriteResource->textureData);
    spriteResource->textureData = 0;
}
