#include "types.h"
typedef struct { u8 pad[0x26a8]; u32 *xlShadowFrameSet; } A;
extern const u8 gNaXLShadowPath[];
extern u32 File_ReadAllocated(const void *path, u32 *byteCountOut, u32 task, s32 allocateFromHeap5);
extern void SpriteFrame_AllocateTextureStorage(u32 resource, u32 *textureAddressOut);
extern void UnitActorManager_CreateXLShadowFrame(A *actorManager, u32 frameResource, u32 textureAddress, u32 paletteAddress);
extern void SpriteFrame_QueueTextureUploadAndWait(u32 resource, u32 textureAddress, u32 task);
extern void Mem_Free(u32 ptr);
void UnitActorManager_LoadXLShadowTexture(A *actorManager, u32 task, u32 paletteAddress, s32 frameAlreadyCreated)
{
    u32 byteCount, textureAddress;
    u32 frameResource = File_ReadAllocated(gNaXLShadowPath, &byteCount, task, 1);
    if (frameAlreadyCreated == 0) {
        SpriteFrame_AllocateTextureStorage(frameResource, &textureAddress);
        UnitActorManager_CreateXLShadowFrame(actorManager, frameResource, textureAddress, paletteAddress);
    }
    SpriteFrame_QueueTextureUploadAndWait(frameResource, actorManager->xlShadowFrameSet[1], task);
    Mem_Free(frameResource);
}
