#include "types.h"
typedef struct { u8 pad[0x26a4]; u32 f; } A;
extern void SpriteFrame_GetRuntimeSize(u32 a);
extern u32 Mem_AllocHeap6(void);
extern void SpriteFrame_InitRuntime(u32 r, u32 a, u32 b, u32 c);
void UnitActorManager_CreateShadowFrame(A *o, u32 a, u32 b, u32 c)
{
    SpriteFrame_GetRuntimeSize(a);
    o->f = Mem_AllocHeap6();
    SpriteFrame_InitRuntime(o->f, a, b, c);
}
