#include "types.h"
typedef struct { u8 pad[0x26a8]; u32 *f; } A;
extern const u8 gNaXLShadowPath[];
extern u32 File_ReadAllocated(const void *a, u32 *b, u32 c, s32 d);
extern void SpriteFrame_AllocateTextureStorage(u32 a, u32 *b);
extern void UnitActorManager_CreateXLShadowFrame(A *o, u32 a, u32 b, u32 c);
extern void SpriteFrame_QueueTextureUploadAndWait(u32 a, u32 b, u32 c);
extern void Mem_Free(u32 a);
void UnitActorManager_LoadXLShadowTexture(A *o, u32 b, u32 c, s32 d)
{
    u32 s4, s0;
    u32 r = File_ReadAllocated(gNaXLShadowPath, &s4, b, 1);
    if (d == 0) {
        SpriteFrame_AllocateTextureStorage(r, &s0);
        UnitActorManager_CreateXLShadowFrame(o, r, s0, c);
    }
    SpriteFrame_QueueTextureUploadAndWait(r, o->f[1], b);
    Mem_Free(r);
}
