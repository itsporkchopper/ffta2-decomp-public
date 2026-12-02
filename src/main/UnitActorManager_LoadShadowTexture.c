#include "types.h"
typedef struct { u8 pad[0x26a4]; u32 *shadowFrameSet; } A;
extern const u8 gNaShadowPath[];
extern u32 File_ReadAllocated(const void *path, u32 *byteCountOut, u32 task, s32 allocateFromHeap5);
extern void SpriteFrame_AllocTextureForResource(u32 resource, u32 *out);
extern void UnitActorManager_CreateShadowFrame(A *actorManager, u32 frameResource, u32 textureAddress, u32 paletteAddress);
extern void SpriteFrame_UploadTextureAndWait(u32 resource, u32 textureAddress, u32 task);
extern void Mem_Free(u32 ptr);
void UnitActorManager_LoadShadowTexture(A *actorManager, u32 task, u32 paletteAddress, s32 frameAlreadyCreated)
{
    u32 byteCount, textureAddress;
    u32 frameResource = File_ReadAllocated(gNaShadowPath, &byteCount, task, 1);
    if (frameAlreadyCreated == 0) {
        SpriteFrame_AllocTextureForResource(frameResource, &textureAddress);
        UnitActorManager_CreateShadowFrame(actorManager, frameResource, textureAddress, paletteAddress);
    }
    SpriteFrame_UploadTextureAndWait(frameResource, actorManager->shadowFrameSet[1], task);
    Mem_Free(frameResource);
}
