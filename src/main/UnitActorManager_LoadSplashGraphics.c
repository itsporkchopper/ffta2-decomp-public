#include "types.h"
typedef struct { u32 a, b, c; } S;
typedef struct { u8 pad[0x269c]; S *f; } A;
extern const u8 gNaSplashPath[];
extern u32 File_ReadAllocated(const void *a, u32 *b, u32 c, s32 d);
extern void SpriteFrame_AllocateTextureAndPalette(u32 a, u32 *b, u32 *c);
extern void UnitActorManager_CreateSplashFrame(A *o, u32 a, u32 b, u32 c);
extern void SpriteFrame_UploadGraphicsAndWait(u32 a, u32 b, u32 c, u32 d);
extern void Mem_Free(u32 a);

void UnitActorManager_LoadSplashGraphics(A *o, u32 b, s32 c)
{
u32 s8, s4, s0; u32 r = File_ReadAllocated(gNaSplashPath, &s8, b, 1); u32 x, y; if (c == 0) { SpriteFrame_AllocateTextureAndPalette(r, &s4, &s0); UnitActorManager_CreateSplashFrame(o, r, s4, s0); } else { x = o->f->b; y = o->f->c; } SpriteFrame_UploadGraphicsAndWait(r, x, y, b); Mem_Free(r);
}
