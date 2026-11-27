#include "types.h"
extern void SpriteFrame_AllocateTextureAndPalette(void *a, s32 *b, s32 *c);
extern void SpriteFrame_UploadGraphicsAndWait(void *a, s32 b, s32 c, s32 d);
extern void UnitActorManager_CreateSplashFrame(void *a, void *b, s32 c, s32 d);
extern void Mem_Free(void *p);
typedef struct { u8 pad[0x14]; void *data; u8 pad2[0xc]; u8 *battleContext; } O;
void Battle_OnSplashLoaded(O *request, s32 task)
{
    u8 *battleContext;
    void *spriteResource;
    s32 textureAddress, paletteAddress;
    spriteResource = request->data;
    battleContext = request->battleContext;
    SpriteFrame_AllocateTextureAndPalette(spriteResource, &textureAddress, &paletteAddress);
    SpriteFrame_UploadGraphicsAndWait(spriteResource, textureAddress, paletteAddress, task);
    UnitActorManager_CreateSplashFrame(battleContext + 0x9db8, spriteResource, textureAddress, paletteAddress);
    Mem_Free(request->data);
    request->data = 0;
}
