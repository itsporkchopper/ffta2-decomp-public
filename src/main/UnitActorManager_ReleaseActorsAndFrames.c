#include "types.h"
typedef struct { s32 pad[2]; s32 f8; } T;
typedef struct { u8 pad[0x25a0]; u32 f5a0; u32 f5a4; u8 pad2[0x269c - 0x25a8]; T *f69c; u32 f6a0; T *f6a4; T *f6a8; } A;
extern void SpriteFrame_FreeRuntime(T *t);
extern void UnitActor_Release(A *o, u32 v);
u32 UnitActorManager_ReleaseActorsAndFrames(A *o)
{
    if (o->f6a4 != 0) {
        o->f6a4->f8 = -1;
        SpriteFrame_FreeRuntime(o->f6a4);
    }
    if (o->f6a8 != 0) {
        o->f6a8->f8 = -1;
        SpriteFrame_FreeRuntime(o->f6a8);
    }
    SpriteFrame_FreeRuntime(o->f69c);
w:
    if (o->f5a0 != 0) {
        UnitActor_Release(o, o->f5a0);
        goto w;
    }
    return o->f5a4;
}
