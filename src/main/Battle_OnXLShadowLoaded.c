#include "types.h"
extern void SpriteFrame_AllocateTextureStorage(void *a, s32 *b);
extern void SpriteFrame_QueueTextureUploadAndWait(void *a, s32 b, void *c);
extern void UnitActorManager_CreateXLShadowFrame(void *a, void *b, s32 c, s32 d);
extern void Mem_Free(void *p);
typedef struct { u8 pad[0xc]; void (*yield)(s32); } M;
typedef struct { u8 pad[0x14]; void *data; u8 pad2[0xc]; u8 *battleContext; } O;
void Battle_OnXLShadowLoaded(O *request, M *task)
{
    u8 *battleContext;
    void *spriteResource;
    s32 textureAddress;
    s32 *w;
    spriteResource = request->data;
    battleContext = request->battleContext;
    SpriteFrame_AllocateTextureStorage(spriteResource, &textureAddress);
    SpriteFrame_QueueTextureUploadAndWait(spriteResource, textureAddress, task);
    for (;;) {
        w = *(s32 **)(battleContext + 0xc454);
        if (w != 0) break;
        task->yield(1);
    }
    UnitActorManager_CreateXLShadowFrame(battleContext + 0x9db8, spriteResource, textureAddress, w[2]);
    Mem_Free(request->data);
    request->data = 0;
}
