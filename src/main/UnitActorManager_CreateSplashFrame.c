#include "types.h"
typedef struct { u8 pad[0x269c]; u32 f; } A;
extern void SpriteFrame_GetRuntimeSize(u32 a);
extern u32 Mem_AllocHeap6(void);
extern void SpriteFrame_InitRuntime(u32 r, u32 a, u32 b, u32 c);
void UnitActorManager_CreateSplashFrame(A *o, u32 a, u32 b, u32 c)
{
    u32 r;
    SpriteFrame_GetRuntimeSize(a);
    r = Mem_AllocHeap6();
    SpriteFrame_InitRuntime(r, a, b, c);
    o->f = r;
}
