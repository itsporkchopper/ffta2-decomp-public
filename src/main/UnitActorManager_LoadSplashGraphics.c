#include "types.h"
typedef struct { u32 a, textureAddress, paletteAddress; } S;
typedef struct { u8 pad[0x269c]; S *splashFrameSet; } A;
extern const u8 gNaSplashPath[];
extern u32 File_ReadAllocated(const void *path, u32 *byteCountOut, u32 task, s32 allocateFromHeap5);
extern void SpriteFrame_AllocateTextureAndPalette(u32 resource, u32 *textureAddressOut, u32 *paletteAddressOut);
extern void UnitActorManager_CreateSplashFrame(A *unitActorManager, u32 frameResource, u32 textureAddress, u32 paletteAddress);
extern void SpriteFrame_UploadGraphicsAndWait(u32 resource, u32 textureAddress, u32 paletteAddress, u32 task);
extern void Mem_Free(u32 ptr);

void UnitActorManager_LoadSplashGraphics(A *actorManager, u32 task, s32 frameAlreadyCreated)
{
u32 byteCount, textureAddress, paletteAddress; u32 frameResource = File_ReadAllocated(gNaSplashPath, &byteCount, task, 1); u32 x, y; if (frameAlreadyCreated == 0) { SpriteFrame_AllocateTextureAndPalette(frameResource, &textureAddress, &paletteAddress); UnitActorManager_CreateSplashFrame(actorManager, frameResource, textureAddress, paletteAddress); } else { x = actorManager->splashFrameSet->textureAddress; y = actorManager->splashFrameSet->paletteAddress; } SpriteFrame_UploadGraphicsAndWait(frameResource, x, y, task); Mem_Free(frameResource);
}
