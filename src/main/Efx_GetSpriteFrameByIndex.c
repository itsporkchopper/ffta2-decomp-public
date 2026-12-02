#include "types.h"
typedef struct { u8 p[0x6c]; u8 frameRecordFlags; u8 p2[0x80 - 0x6d]; } EfxSpriteFrameRecord;
typedef struct { u8 p0[0x10]; EfxSpriteFrameRecord *frameRecords; u8 p1[0x1c-0x14]; u16 frameRecordCount; u8 p2[2]; s32 logicalFrameCount; } EfxSpriteResource;
extern s32 FX_ModS32();
EfxSpriteFrameRecord *Efx_GetSpriteFrameByIndex(EfxSpriteResource *spriteResource, s32 frameIndex, s32 frameIndexMode) {
    s32 logicalFrameIndex = 0;
    s32 i;
    switch (frameIndexMode) {
    case 0:
        if (frameIndex >= spriteResource->logicalFrameCount) frameIndex = spriteResource->logicalFrameCount - 1;
        break;
    case 1:
        if (frameIndex >= spriteResource->logicalFrameCount) frameIndex = FX_ModS32(frameIndex, spriteResource->logicalFrameCount);
        break;
    case 2:
        if (frameIndex > spriteResource->frameRecordCount) return 0;
        break;
    default:
        goto fin;
    }
    i = 0;
    goto cond;
body:
    if (spriteResource->frameRecords[i].frameRecordFlags & 1) {
        if (logicalFrameIndex == frameIndex) return &spriteResource->frameRecords[i];
        logicalFrameIndex++;
    }
    i++;
cond:
    if (i < ((volatile EfxSpriteResource *)spriteResource)->frameRecordCount) goto body;
    return 0;
fin:
    return 0;
}
