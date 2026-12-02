#include "types.h"
typedef struct { u8 pad[0x26a4]; u32 shadowFrameSet; } A;
extern u32 SpriteFrame_GetRuntimeSize(u32 resource);
extern u32 Mem_AllocHeap6(s32 sizeBytes);
extern void SpriteFrame_InitRuntime(u32 frameSet, u32 resource, u32 textureAddress, u32 paletteAddress);
void UnitActorManager_CreateShadowFrame(A *actorManager, u32 frameResource, u32 textureAddress, u32 paletteAddress)
{
    actorManager->shadowFrameSet = Mem_AllocHeap6(SpriteFrame_GetRuntimeSize(frameResource));
    SpriteFrame_InitRuntime(actorManager->shadowFrameSet, frameResource, textureAddress, paletteAddress);
}
