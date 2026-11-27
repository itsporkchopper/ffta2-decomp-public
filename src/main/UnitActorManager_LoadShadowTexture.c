#include "types.h"
typedef struct { u8 pad[0x26a4]; u32 *f; } A;
extern const u8 gNaShadowPath[];
extern u32 File_ReadAllocated(const void *a, u32 *b, u32 c, s32 d);
extern void SpriteFrame_AllocTextureForResource(u32 a, u32 *b);
extern void UnitActorManager_CreateShadowFrame(A *o, u32 a, u32 b, u32 c);
extern void SpriteFrame_UploadTextureAndWait(u32 a, u32 b, u32 c);
extern void Mem_Free(u32 a);
void UnitActorManager_LoadShadowTexture(A *o, u32 b, u32 c, s32 d)
{
    u32 s4, s0;
    u32 r = File_ReadAllocated(gNaShadowPath, &s4, b, 1);
    if (d == 0) {
        SpriteFrame_AllocTextureForResource(r, &s0);
        UnitActorManager_CreateShadowFrame(o, r, s0, c);
    }
    SpriteFrame_UploadTextureAndWait(r, o->f[1], b);
    Mem_Free(r);
}
