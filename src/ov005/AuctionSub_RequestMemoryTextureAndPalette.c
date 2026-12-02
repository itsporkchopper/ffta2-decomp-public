#include "types.h"

typedef struct { s16 a; s16 b; s16 c; s8 d; u8 e; } L;
typedef struct { s16 x; s16 y; s8 z; u8 pad; s16 paletteByteCount; s32 pixelDataByteCount; s32 pad2; u8 data[1]; } AuctionTextureFileView;

extern s32 UiTexture_CreateFromPixelBuffer(L *, void *, s32, s32);
extern u8 UiTexture_AddPaletteFromMemory(s32, void *, s32);

s32 AuctionSub_RequestMemoryTextureAndPalette(AuctionTextureFileView *textureFile, s32 unused, u8 *paletteIndexOut, s32 textureName)
{
    L l;
    s32 texture;
    u8 *pixelData;
    u8 *paletteData;
    l.a = 0;
    l.b = textureFile->x;
    l.c = textureFile->y;
    pixelData = textureFile->data;
    l.d = textureFile->z;
    l.e = 1;
    paletteData = pixelData + textureFile->pixelDataByteCount;
    texture = UiTexture_CreateFromPixelBuffer(&l, pixelData, textureName, 3);
    *paletteIndexOut = UiTexture_AddPaletteFromMemory(texture, paletteData, textureFile->paletteByteCount);
    return texture;
}
